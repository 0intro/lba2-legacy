#include <stddef.h>
#include <stdint.h>
#include <x87.h>
#include <mmx.h>
#include <system/adeline.h>
#include <system/chooser.h>
#include <polygon/poly.h>
#include <polygon/filler.h>
#include <polygon/clipperz.h>

/*
 * A clipper: at dst the point where the edge from last to cur, across
 * the plane Z = zclip, meets it, cur, last, dst and zclip ClipperZ's
 * ESI, EBX, EDI and EBP in the assembly.
 */
typedef void	Func_ClipZ(STRUC_CLIPVERTEX *cur, STRUC_CLIPVERTEX *last, STRUC_CLIPVERTEX *dst, S32 zclip);

static Func_ClipZ	Clipping_Z, Clipping_ZFPU, Clipping_ZMMX, Init_Clip;

/* polyclip.asm's data, in its order */
Func_ClipZ	*Clip_Funct = Init_Clip;	/* the clipper of the CPU, which its first call sets */
static U32	Precalc_Offset[16] = {	/* the offset of each vertex of a list */
	0, 20, 40, 60, 80, 100, 120, 140,
	160, 180, 200, 220, 240, 260, 280, 300,
};

/* whether z lies off the half space flag selects: Z >= zclip for 0, Z <= zclip otherwise */
static int
outside(S32 z, S32 zclip, S32 flag)
{
	if (flag == 0)
		return z < zclip;
	return z > zclip;
}

/*
 * ClipperZ is polyclip.asm ClipperZ, Sutherland and Hodgman's clipping:
 * the polygon of the nbvertex vertices of src cut by the plane Z = zclip
 * to the half space flag selects, into dst, and the number of its
 * vertices. For each vertex in turn, the edge to it from the one before,
 * the first's from the last, gives the point Clip_Funct puts on the
 * plane where it crosses it, then the vertex where it lies inside.
 */
U32
ClipperZ(STRUC_CLIPVERTEX dst[], STRUC_CLIPVERTEX src[], U32 nbvertex, S32 zclip, S32 flag)
{
	STRUC_CLIPVERTEX *p, *last, *end;
	U32 n;
	int out;

	/*
	 * FIXED: LBA2.DOS and LBA2.EXE read the last vertex's offset from
	 * Precalc_Offset[nbvertex-1], before the table where nbvertex is 0
	 * and past it above 16, and then run through memory to that vertex.
	 * The assembly and the C return 0 for those.
	 */
	if (nbvertex - 1 >= sizeof Precalc_Offset / sizeof Precalc_Offset[0])
		return 0;
	end = (STRUC_CLIPVERTEX*)((U8*)src + Precalc_Offset[nbvertex-1]);
	last = end;
	out = outside(last->V_Z0, zclip, flag);
	n = 0;
	for (p = src;; p++) {
		if (outside(p->V_Z0, zclip, flag)) {
			if (!out) {
				Clip_Funct(p, last, dst++, zclip);
				n++;
				out = 1;
			}
		} else {
			if (out) {
				Clip_Funct(p, last, dst++, zclip);
				n++;
			}
			*dst++ = *p;
			n++;
			out = 0;
		}
		last = p;
		if (p == end)
			break;
	}
	return n;
}

/*
 * edx:eax / d, as LongIDiv divides. FIXED: LBA2.DOS and LBA2.EXE divide
 * by idiv, which faults where the quotient takes more than 32 bits, as
 * Z's differences that wrap can make it. The assembly, through LongIDiv,
 * and the C keep its low 32 bits.
 */
static U32
idiv(int64_t n, S32 d)
{
	return (U32)(uint64_t)(n / d);
}

/* last's value and the difference d to cur's times the factor f, 8.24, as imul and the shifts give it */
static U32
lerp(U32 last, U32 d, U32 f)
{
	return last + (U32)((uint64_t)((int64_t)(S32)d * (S32)f) >> 24);
}

/*
 * Clipping_Z is polyclip.asm Clipping_Z: the point at zclip, each value
 * last's and its difference to cur's times the factor of the edge in
 * 8.24: zclip less last's Z, over cur's Z less last's Z.
 */
static void
Clipping_Z(STRUC_CLIPVERTEX *cur, STRUC_CLIPVERTEX *last, STRUC_CLIPVERTEX *dst, S32 zclip)
{
	U32 dz, d, f;

	dz = (U32)cur->V_Z0 - (U32)last->V_Z0;
	d = (U32)last->V_Z0 - (U32)zclip;
	dst->V_Z0 = zclip;
	f = 0 - idiv((int64_t)(S32)d * (1<<24), (S32)dz);
	dst->V_X0 = (S32)lerp((U32)last->V_X0, (U32)cur->V_X0 - (U32)last->V_X0, f);
	dst->V_Y0 = (S32)lerp((U32)last->V_Y0, (U32)cur->V_Y0 - (U32)last->V_Y0, f);
	dst->V_MapU = (U16)lerp(last->V_MapU, (U32)cur->V_MapU - last->V_MapU, f);
	dst->V_MapV = (U16)lerp(last->V_MapV, (U32)cur->V_MapV - last->V_MapV, f);
	dst->V_Light = (U16)lerp(last->V_Light, (U32)cur->V_Light - last->V_Light, f);
}

/*
 * Clipping_ZFPU is polyclip.asm Clipping_ZFPU: Clipping_Z on the 387,
 * rounding toward 0 under Status_Int, the factor a quotient of the
 * 387's, then the rounding to the nearest of Status_Float.
 */
static void
Clipping_ZFPU(STRUC_CLIPVERTEX *cur, STRUC_CLIPVERTEX *last, STRUC_CLIPVERTEX *dst, S32 zclip)
{
	S32 lastz, dz, dc, lastx, dx, lasty, dy, lastu, du, lastv, dv, lastl, dl, u, v;

	fldcw(&Status_Int);
	lastz = last->V_Z0;
	dz = (S32)((U32)cur->V_Z0 - (U32)lastz);
	dc = (S32)((U32)zclip - (U32)lastz);
	dst->V_Z0 = zclip;
	fild32(&dc);
	fild32(&dz);
	fdivp(1);
	dx = (S32)((U32)cur->V_X0 - (U32)last->V_X0);
	lastx = last->V_X0;
	dy = (S32)((U32)cur->V_Y0 - (U32)last->V_Y0);
	lasty = last->V_Y0;
	du = (S32)cur->V_MapU - (S32)last->V_MapU;
	lastu = last->V_MapU;
	dv = (S32)cur->V_MapV - (S32)last->V_MapV;
	lastv = last->V_MapV;
	dl = (S32)cur->V_Light - (S32)last->V_Light;
	lastl = last->V_Light;
	fild32(&lastx);
	fild32(&dx);
	fild32(&lasty);
	fild32(&dy);
	fxch(2);
	fmulst(4);
	fild32(&lastu);
	fild32(&du);
	fxch(4);
	fmulst(6);
	fxch(2);
	faddp(5);
	fxch(3);
	fmulst(5);
	fxch(1);
	faddp(2);
	fild32(&dv);
	fild32(&lastv);
	fxch(5);
	fistp32(&dst->V_X0);
	fmulst(5);
	fxch(1);
	faddp(3);
	fxch(1);
	fistp32(&dst->V_Y0);
	fild32(&dl);
	fild32(&lastl);
	fxch(2);
	faddp(4);
	fmulp(4);
	fxch(1);
	fistp32(&u);
	faddp(2);
	fistp32(&v);
	fistp16((int16_t*)&dst->V_Light);
	dst->V_MapU = (U16)u;
	dst->V_MapV = (U16)v;
	fldcw(&Status_Float);
}

/* Clipping_ZMMX is polyclip.asm Clipping_ZMMX: the MMX registers left for the 387, then Clipping_ZFPU */
static void
Clipping_ZMMX(STRUC_CLIPVERTEX *cur, STRUC_CLIPVERTEX *last, STRUC_CLIPVERTEX *dst, S32 zclip)
{
	emms();
	Clipping_ZFPU(cur, last, dst, zclip);
}

/* Init_Clip is polyclip.asm Init_Clip: Clip_Funct set to its form for the CPU, then called */
static void
Init_Clip(STRUC_CLIPVERTEX *cur, STRUC_CLIPVERTEX *last, STRUC_CLIPVERTEX *dst, S32 zclip)
{
	Chooser_RtnI = (VOID_FUNC*)Clipping_Z;
	Chooser_RtnF = (VOID_FUNC*)Clipping_ZFPU;
	Chooser_RtnM = (VOID_FUNC*)Clipping_ZMMX;
	Clip_Funct = (Func_ClipZ*)Chooser();
	Clip_Funct(cur, last, dst, zclip);
}
