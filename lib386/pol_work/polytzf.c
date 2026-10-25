#include <stdint.h>
#include <x87.h>
#include <system/adeline.h>
#include <svga/logphys.h>
#include <polygon/poly.h>
#include <polygon/filler.h>

/*
 * polytzf.asm's fillers of a texture in perspective in the fog: the
 * texture as polytexz.asm's, in sections of 32 pixels, Z in perspective
 * too, through its own perspective's routines, and each section's texels
 * through the fog's line of the CLUT at its Z, from PtrCLUTFog's 13th
 * line on. Their assembly first reads the bytes of each long line, to
 * load them into the cache, and the C leaves those reads out.
 */

S32	Fill_Cur_ZBufOverW;	/* Z over Z, as U and V over it, at the section's start */
S32	Fill_Next_ZBufOverW;
S32	Fill_Next_ZBuf;

FUNC_PERSP_INIT	*Fill_Init_PerspectiveFog = Choose_InitFog;
FUNC_PERSP_LOOP	*Fill_Loop_PerspectiveFog = Choose_LoopFog;

/* the lines' steps SetScreenPitch patches */
U32	patch_Fill_VLTextureZFog1 = SIZE_VIDEOLINE;
U32	patch_Fill_VLTextureZFog2 = SIZE_VIDEOLINE;
U32	patch_Fill_VLTextureZFog3 = SIZE_VIDEOLINE;

/*
 * The CLUT, the texture, the Z buffer, the screen and Z's slope, which
 * each triangle's first filler patches in: Z's fraction in the high
 * byte and its integer's low word (DecZBuf, IntZBuf), the sites of the
 * loop that follows a hidden pixel (2).
 */
U8	*patch_Filler_TextureZFogSmooth_PtrCLUT = (U8*)0x12345678;
U32	patch_Filler_TextureZFogSmooth_RepMask = 0x12345678;

U8	*patch_Filler_TextureZFogSmoothZBuf_PtrCLUT = (U8*)0x12345678;
U32	patch_Filler_TextureZFogSmoothZBuf_RepMask = 0x12345678;
U32	patch_Filler_TextureZFogSmoothZBuf_RepMask2 = 0x12345678;
U8	*patch_Filler_TextureZFogSmoothZBuf_PtrMap = (U8*)0x12345678;
U8	*patch_Filler_TextureZFogSmoothZBuf_PtrLog = (U8*)0x12345678;
U16	*patch_Filler_TextureZFogSmoothZBuf_PtrZBuffer = (U16*)0x12345678;
U16	*patch_Filler_TextureZFogSmoothZBuf_PtrZBuffer1 = (U16*)0x12345678;
U16	*patch_Filler_TextureZFogSmoothZBuf_PtrZBuffer2 = (U16*)0x12345678;
U32	patch_Filler_TextureZFogSmoothZBuf_DecZBuf = 0x12345678;
U32	patch_Filler_TextureZFogSmoothZBuf_DecZBuf2 = 0x12345678;
U32	patch_Filler_TextureZFogSmoothZBuf_IntZBuf = 0x12345678;
U32	patch_Filler_TextureZFogSmoothZBuf_IntZBuf2 = 0x12345678;

U8	*patch_Filler_TextureZFogSmoothNZW_PtrCLUT = (U8*)0x12345678;
U32	patch_Filler_TextureZFogSmoothNZW_RepMask = 0x12345678;
U32	patch_Filler_TextureZFogSmoothNZW_RepMask2 = 0x12345678;
U8	*patch_Filler_TextureZFogSmoothNZW_PtrMap = (U8*)0x12345678;
U8	*patch_Filler_TextureZFogSmoothNZW_PtrLog = (U8*)0x12345678;
U16	*patch_Filler_TextureZFogSmoothNZW_PtrZBuffer = (U16*)0x12345678;
U16	*patch_Filler_TextureZFogSmoothNZW_PtrZBuffer2 = (U16*)0x12345678;
U32	patch_Filler_TextureZFogSmoothNZW_DecZBuf = 0x12345678;
U32	patch_Filler_TextureZFogSmoothNZW_DecZBuf2 = 0x12345678;
U32	patch_Filler_TextureZFogSmoothNZW_IntZBuf = 0x12345678;
U32	patch_Filler_TextureZFogSmoothNZW_IntZBuf2 = 0x12345678;

enum
{
	Section = 32,	/* the pixels of a section */
	Sectionshift = 5,
};

/*
 * A value at a long line's first pixel: x moved by the slope s times
 * 0xffff less xmin's fraction, as the fillers start the lines of more
 * than 32 pixels.
 */
static U32
linestart(U32 x, U32 xmin, U32 s)
{
	return x + (U32)((uint64_t)((int64_t)(S32)((xmin & 0xffff) ^ 0xffff) * (S32)s) >> 16);
}

/* the screen's offset of p, from Log, as the fillers of the Z buffer address both by it */
static U32
logoff(const U8 *p)
{
	return (U32)(p - (U8*)Log);
}

/* the texel's index at U and V 8.8 in one long: V's integer in the high byte, U's in the low */
static U32
texel(U32 uv)
{
	return (uv >> 16 & 0xff00) | (uv >> 8 & 0xff);
}

/*
 * A line's perspective at its first pixel: Fill_Cur_W, and U/W and V/W
 * from u and v, moved for a long line, through
 * Fill_Init_PerspectiveFog, n the line's pixels.
 */
static void
lineinit(U32 u, U32 v, U32 xmin, U32 n, Wstack *ws)
{
	U32 ul, vl;

	Fill_Cur_W = Fill_CurWMin;
	ul = u;
	vl = v;
	if (n > Section) {
		Fill_Cur_W = (S32)linestart((U32)Fill_CurWMin, xmin, (U32)Fill_W_XSlope);
		ul = linestart(u, xmin, (U32)Fill_MapU_XSlope);
		vl = linestart(v, xmin, (U32)Fill_MapV_XSlope);
	}
	Fill_Init_PerspectiveFog(ul, vl, n, ws);
}

/*
 * A section's U and V 8.8 in one long, V's in the high word, once
 * Fill_Loop_PerspectiveFog found the next section's, and in *inc their
 * steps from a pixel to the next, a 32nd of the way, n the line's pixels
 * left.
 */
static U32
section(U32 n, Wstack *ws, U32 *inc)
{
	U32 du, dv;

	Fill_Loop_PerspectiveFog(n, ws);
	du = (U32)((S32)((U32)Fill_Next_MapU - (U32)Fill_Cur_MapU) >> Sectionshift);
	dv = (U32)((S32)((U32)Fill_Next_MapV - (U32)Fill_Cur_MapV) >> Sectionshift);
	*inc = (du & 0xffff) | dv << 16;
	return ((U32)Fill_Cur_MapU & 0xffff) | (U32)Fill_Cur_MapV << 16;
}

/*
 * The fog's line at the section's Z, Fill_CurZBuf's integer: 4096 times
 * the levels past Fill_ScaledFogNear by Fill_Fog_Factor, 0 nearer.
 */
static U32
fogline(void)
{
	U32 z;

	z = ((U32)Fill_CurZBuf >> 8) - Fill_ScaledFogNear;
	if ((S32)z < 0)
		return 0;
	return z * Fill_Fog_Factor >> 8 & 0xf000;
}

/*
 * Z 24.8 turned 8 bits right, its fraction in the high byte, stepped by
 * dec and in as add and adc on one register step it: the integer's
 * carry runs into the fraction.
 */
static U32
zturn(U32 z, U32 dec, U32 in)
{
	U32 s;

	s = z + dec;
	return s + in + (s < dec);
}

/* the next section's values made the current's, Z's too */
static void
nextsection(void)
{
	Fill_Cur_MapU = Fill_Next_MapU;
	Fill_Cur_MapV = Fill_Next_MapV;
	Fill_Cur_MapUOverW = Fill_Next_MapUOverW;
	Fill_Cur_MapVOverW = Fill_Next_MapVOverW;
	Fill_Cur_W = Fill_Next_W;
	Fill_CurZBuf = Fill_Next_ZBuf;
	Fill_Cur_ZBufOverW = Fill_Next_ZBufOverW;
}

/*
 * Choose_InitFog is polytzf.asm Choose_Init: Fill_Init_PerspectiveFog,
 * polytzf.asm's Fill_Init_Perspective, set to Init_PerspFPUFog where
 * Fill_UseFPU says, to Init_PerspINTFog otherwise, then called.
 */
void
Choose_InitFog(U32 uw, U32 vw, U32 n, Wstack *ws)
{
	Fill_Init_PerspectiveFog = Init_PerspINTFog;
	if (Fill_UseFPU == TRUE)
		Fill_Init_PerspectiveFog = Init_PerspFPUFog;
	Fill_Init_PerspectiveFog(uw, vw, n, ws);
}

/* Choose_LoopFog is polytzf.asm Choose_Loop: the same of Fill_Loop_PerspectiveFog */
void
Choose_LoopFog(U32 n, Wstack *ws)
{
	Fill_Loop_PerspectiveFog = Loop_PerspINTFog;
	if (Fill_UseFPU == TRUE)
		Fill_Loop_PerspectiveFog = Loop_PerspFPUFog;
	Fill_Loop_PerspectiveFog(n, ws);
}

/* W as the perspective divides by it: 2 for 0, 1 and -1 */
static S32
wvalid(S32 w)
{
	if (w == 0 || w == -1 || w == 1)
		return 2;
	return w;
}

/* x times q, 0xffffffff/W, shifted down by s: U, V or Z */
static S32
persp(U32 x, S32 q, int s)
{
	return (S32)(U32)((uint64_t)((int64_t)(S32)x * q) >> s);
}

/*
 * Init_PerspINTFog is polytzf.asm Init_PerspINT: polytexz.asm's, and Z at
 * the line's first pixel from Fill_CurZBufMin, Z over Z.
 */
void
Init_PerspINTFog(U32 uw, U32 vw, U32 n, Wstack *ws)
{
	S32 q;

	(void)n;
	(void)ws;
	q = (S32)((int64_t)0xffffffff / wvalid(Fill_Cur_W));
	Fill_Cur_MapUOverW = (S32)uw;
	Fill_Cur_MapVOverW = (S32)vw;
	Fill_Cur_MapU = persp(uw, q, 24);
	Fill_Cur_MapV = persp(vw, q, 24);
	Fill_Cur_ZBufOverW = Fill_CurZBufMin;
	Fill_CurZBuf = persp((U32)Fill_CurZBufMin, q, 16);
}

/*
 * Loop_PerspINTFog is polytzf.asm Loop_PerspINT: polytexz.asm's of 32
 * pixels, Z's too.
 */
void
Loop_PerspINTFog(U32 n, Wstack *ws)
{
	S32 q;

	(void)n;
	(void)ws;
	Fill_Next_W = wvalid((S32)((U32)Fill_Cur_W + ((U32)Fill_W_XSlope << Sectionshift)));
	q = (S32)((int64_t)0xffffffff / Fill_Next_W);
	Fill_Next_ZBufOverW = (S32)(((U32)Fill_ZBuf_XSlope << Sectionshift) + (U32)Fill_Cur_ZBufOverW);
	Fill_Next_ZBuf = persp((U32)Fill_Next_ZBufOverW, q, 16);
	Fill_Next_MapUOverW = (S32)(((U32)Fill_MapU_XSlope << Sectionshift) + (U32)Fill_Cur_MapUOverW);
	Fill_Next_MapU = persp((U32)Fill_Next_MapUOverW, q, 24);
	Fill_Next_MapVOverW = (S32)(((U32)Fill_MapV_XSlope << Sectionshift) + (U32)Fill_Cur_MapVOverW);
	Fill_Next_MapV = persp((U32)Fill_Next_MapVOverW, q, 24);
}

/*
 * Init_PerspFPUFog is polytzf.asm Init_PerspFPU: polytexz.asm's of 32
 * pixels, Z's too, 256 times.
 */
void
Init_PerspFPUFog(U32 uw, U32 vw, U32 n, Wstack *ws)
{
	S32 w, d;
	U32 i, m;

	w = wvalid(Fill_Cur_W);
	Fill_Cur_W = w;
	fild32(&Fill_Cur_W);
	Fill_Cur_MapUOverW = (S32)uw;
	d = (S32)((U32)Fill_W_XSlope << Sectionshift);
	Fill_Cur_MapVOverW = (S32)vw;
	fdivr32(&F_256);
	m = (n + Section - 1) >> Sectionshift;
	for (i = 0; i < m; i++) {
		w = wvalid((S32)((U32)w + (U32)d));
		ws->w[i] = w;
	}
	Fill_Cur_W = ws->w[0];
	ws->i = 1;
	Fill_Cur_ZBufOverW = Fill_CurZBufMin;
	fild32(&Fill_Cur_MapUOverW);
	fild32(&Fill_Cur_MapVOverW);
	fild32(&Fill_CurZBufMin);
	fxch(2);
	fmulst(3);
	fild32(&Fill_Cur_W);
	fxch(2);
	fmulst(4);
	fxch(1);
	fistp32(&Fill_Cur_MapU);
	fxch(2);
	fmulp(3);
	fxch(1);
	fistp32(&Fill_Cur_MapV);
	fxch(1);
	fmul32(&F_256);
	fistp32(&Fill_CurZBuf);
	fdivr32(&F_256);
}

/*
 * Loop_PerspFPUFog is polytzf.asm Loop_PerspFPU: polytexz.asm's of 32
 * pixels, Z's too.
 */
void
Loop_PerspFPUFog(U32 n, Wstack *ws)
{
	Fill_Next_MapUOverW = (S32)(((U32)Fill_MapU_XSlope << Sectionshift) + (U32)Fill_Cur_MapUOverW);
	Fill_Next_MapVOverW = (S32)(((U32)Fill_MapV_XSlope << Sectionshift) + (U32)Fill_Cur_MapVOverW);
	Fill_Next_ZBufOverW = (S32)(((U32)Fill_ZBuf_XSlope << Sectionshift) + (U32)Fill_Cur_ZBufOverW);
	fild32(&Fill_Next_MapUOverW);
	fild32(&Fill_Next_MapVOverW);
	fild32(&Fill_Next_ZBufOverW);
	fxch(2);
	fmulst(3);
	fxch(1);
	fmulst(3);
	fxch(1);
	fistp32(&Fill_Next_MapU);
	fxch(1);
	fmulp(2);
	fistp32(&Fill_Next_MapV);
	fmul32(&F_256);
	fistp32(&Fill_Next_ZBuf);
	if (n > Section) {
		fild32(&ws->w[ws->i]);
		Fill_Next_W = ws->w[ws->i++];
		fdivr32(&F_256);
	}
}

/*
 * Filler_TextureZFogSmooth is polytzf.asm Filler_TextureZFogSmooth: each
 * pixel the CLUT's byte of the texel in the section's line of the fog.
 */
void
Filler_TextureZFogSmooth(U32 nblines, U32 xmin, U32 xmax)
{
	Wstack ws;
	U8 *line, *p, *map;
	U32 n, u, v, uv, inc, t, fog, k;
	S32 w;

	n = nblines + 1;
	Fill_CurY = (S32)((U32)Fill_CurY + n);
	line = Fill_CurOffLine;
	u = (U32)Fill_CurMapUMin;
	v = (U32)Fill_CurMapVMin;
	if (Fill_Patch == 1) {
		Fill_Patch = 0;
		patch_Filler_TextureZFogSmooth_PtrCLUT = PtrCLUTFog + 12*256;
		patch_Filler_TextureZFogSmooth_RepMask = (U32)RepMask;
		goto enter;
	}
	do {
		line += patch_Fill_VLTextureZFog1;
		xmin += (U32)Fill_LeftSlope;
		xmax += (U32)Fill_RightSlope;
		u += (U32)Fill_MapU_LeftSlope;
		v += (U32)Fill_MapV_LeftSlope;
		Fill_CurWMin = (S32)((U32)Fill_CurWMin + (U32)Fill_W_LeftSlope);
		Fill_CurZBufMin = (S32)((U32)Fill_CurZBufMin + (U32)Fill_ZBuf_LeftSlope);
	enter:
		w = (S32)(xmax >> 16) - (S32)(xmin >> 16);
		if (w <= 0)
			continue;
		p = line + (xmin >> 16);
		lineinit(u, v, xmin, (U32)w, &ws);
		for (;;) {
			uv = section((U32)w, &ws, &inc);
			k = w < Section ? (U32)w : Section;
			t = texel(uv) & (U32)RepMask;
			fog = fogline();
			map = PtrMap;
			do {
				fog = (fog & ~0xffu) | map[t];
				uv += inc;
				*p++ = patch_Filler_TextureZFogSmooth_PtrCLUT[fog];
				t = texel(uv) & patch_Filler_TextureZFogSmooth_RepMask;
			} while (--k != 0);
			if (w <= Section)
				break;
			nextsection();
			w -= Section;
		}
	} while (--n != 0);
	Fill_CurXMin = xmin;
	Fill_CurXMax = xmax;
	Fill_CurOffLine = line;
	Fill_CurMapUMin = (S32)u;
	Fill_CurMapVMin = (S32)v;
}

/*
 * Filler_TextureZFogSmoothZBuf is polytzf.asm
 * Filler_TextureZFogSmoothZBuf: Filler_TextureZFogSmooth where the Z
 * buffer holds Z or farther, Z written there, Z's integer and its
 * fraction in one long, the fraction in the high byte, its integer's
 * carry running into it, a pixel's Z buffer read at the site of the
 * loop the pixel before chose, the shown's and the hidden's after a
 * shown pixel, the hidden's after a hidden one.
 */
void
Filler_TextureZFogSmoothZBuf(U32 nblines, U32 xmin, U32 xmax)
{
	Wstack ws;
	U8 *line, *p;
	U32 n, u, v, uv, inc, t, off, fog, z, k;
	S32 w;
	int shown;

	n = nblines + 1;
	Fill_CurY = (S32)((U32)Fill_CurY + n);
	line = Fill_CurOffLine;
	u = (U32)Fill_CurMapUMin;
	v = (U32)Fill_CurMapVMin;
	if (Fill_Patch == 1) {
		Fill_Patch = 0;
		patch_Filler_TextureZFogSmoothZBuf_PtrCLUT = PtrCLUTFog + 12*256;
		patch_Filler_TextureZFogSmoothZBuf_RepMask = (U32)RepMask;
		patch_Filler_TextureZFogSmoothZBuf_RepMask2 = (U32)RepMask;
		patch_Filler_TextureZFogSmoothZBuf_PtrMap = PtrMap;
		patch_Filler_TextureZFogSmoothZBuf_PtrLog = Log;
		patch_Filler_TextureZFogSmoothZBuf_PtrZBuffer = PtrZBuffer;
		patch_Filler_TextureZFogSmoothZBuf_PtrZBuffer1 = PtrZBuffer;
		patch_Filler_TextureZFogSmoothZBuf_PtrZBuffer2 = PtrZBuffer;
		patch_Filler_TextureZFogSmoothZBuf_DecZBuf = (U32)Fill_ZBuf_XSlope << 24;
		patch_Filler_TextureZFogSmoothZBuf_DecZBuf2 = (U32)Fill_ZBuf_XSlope << 24;
		patch_Filler_TextureZFogSmoothZBuf_IntZBuf = (U32)Fill_ZBuf_XSlope >> 8 & 0xffff;
		patch_Filler_TextureZFogSmoothZBuf_IntZBuf2 = (U32)Fill_ZBuf_XSlope >> 8 & 0xffff;
		goto enter;
	}
	do {
		line += patch_Fill_VLTextureZFog2;
		xmin += (U32)Fill_LeftSlope;
		xmax += (U32)Fill_RightSlope;
		u += (U32)Fill_MapU_LeftSlope;
		v += (U32)Fill_MapV_LeftSlope;
		Fill_CurWMin = (S32)((U32)Fill_CurWMin + (U32)Fill_W_LeftSlope);
		Fill_CurZBufMin = (S32)((U32)Fill_CurZBufMin + (U32)Fill_ZBuf_LeftSlope);
	enter:
		w = (S32)(xmax >> 16) - (S32)(xmin >> 16);
		if (w <= 0)
			continue;
		p = line + (xmin >> 16);
		lineinit(u, v, xmin, (U32)w, &ws);
		for (;;) {
			uv = section((U32)w, &ws, &inc);
			t = texel(uv) & (U32)RepMask;
			off = logoff(p);
			k = w < Section ? (U32)w : Section;
			fog = fogline();
			z = (U32)Fill_CurZBuf>>8 | (U32)Fill_CurZBuf<<24;
			shown = 1;
			do {
				if ((shown && patch_Filler_TextureZFogSmoothZBuf_PtrZBuffer[off] >= (U16)z)
				|| patch_Filler_TextureZFogSmoothZBuf_PtrZBuffer2[off] >= (U16)z) {
					patch_Filler_TextureZFogSmoothZBuf_PtrZBuffer1[off] = (U16)z;
					fog = (fog & ~0xffu) | patch_Filler_TextureZFogSmoothZBuf_PtrMap[t];
					uv += inc;
					patch_Filler_TextureZFogSmoothZBuf_PtrLog[off] = patch_Filler_TextureZFogSmoothZBuf_PtrCLUT[fog];
					t = texel(uv) & patch_Filler_TextureZFogSmoothZBuf_RepMask;
					z = zturn(z, patch_Filler_TextureZFogSmoothZBuf_DecZBuf, patch_Filler_TextureZFogSmoothZBuf_IntZBuf);
					shown = 1;
				} else {
					uv += inc;
					z = zturn(z, patch_Filler_TextureZFogSmoothZBuf_DecZBuf2, patch_Filler_TextureZFogSmoothZBuf_IntZBuf2);
					t = texel(uv) & patch_Filler_TextureZFogSmoothZBuf_RepMask2;
					shown = 0;
				}
				off++;
				p++;
			} while (--k != 0);
			if (w <= Section)
				break;
			nextsection();
			w -= Section;
		}
	} while (--n != 0);
	Fill_CurXMin = xmin;
	Fill_CurXMax = xmax;
	Fill_CurOffLine = line;
	Fill_CurMapUMin = (S32)u;
	Fill_CurMapVMin = (S32)v;
}

/*
 * Filler_TextureZFogSmoothNZW is polytzf.asm Filler_TextureZFogSmoothNZW:
 * Filler_TextureZFogSmoothZBuf, the Z buffer read alone, at the site of
 * the loop the pixel before chose.
 */
void
Filler_TextureZFogSmoothNZW(U32 nblines, U32 xmin, U32 xmax)
{
	Wstack ws;
	U8 *line, *p;
	U32 n, u, v, uv, inc, t, off, fog, z, k;
	S32 w;
	int shown;

	n = nblines + 1;
	Fill_CurY = (S32)((U32)Fill_CurY + n);
	line = Fill_CurOffLine;
	u = (U32)Fill_CurMapUMin;
	v = (U32)Fill_CurMapVMin;
	if (Fill_Patch == 1) {
		Fill_Patch = 0;
		patch_Filler_TextureZFogSmoothNZW_PtrCLUT = PtrCLUTFog + 12*256;
		patch_Filler_TextureZFogSmoothNZW_RepMask = (U32)RepMask;
		patch_Filler_TextureZFogSmoothNZW_RepMask2 = (U32)RepMask;
		patch_Filler_TextureZFogSmoothNZW_PtrMap = PtrMap;
		patch_Filler_TextureZFogSmoothNZW_PtrLog = Log;
		patch_Filler_TextureZFogSmoothNZW_PtrZBuffer = PtrZBuffer;
		patch_Filler_TextureZFogSmoothNZW_PtrZBuffer2 = PtrZBuffer;
		patch_Filler_TextureZFogSmoothNZW_DecZBuf = (U32)Fill_ZBuf_XSlope << 24;
		patch_Filler_TextureZFogSmoothNZW_DecZBuf2 = (U32)Fill_ZBuf_XSlope << 24;
		patch_Filler_TextureZFogSmoothNZW_IntZBuf = (U32)Fill_ZBuf_XSlope >> 8 & 0xffff;
		patch_Filler_TextureZFogSmoothNZW_IntZBuf2 = (U32)Fill_ZBuf_XSlope >> 8 & 0xffff;
		goto enter;
	}
	do {
		line += patch_Fill_VLTextureZFog3;
		xmin += (U32)Fill_LeftSlope;
		xmax += (U32)Fill_RightSlope;
		u += (U32)Fill_MapU_LeftSlope;
		v += (U32)Fill_MapV_LeftSlope;
		Fill_CurWMin = (S32)((U32)Fill_CurWMin + (U32)Fill_W_LeftSlope);
		Fill_CurZBufMin = (S32)((U32)Fill_CurZBufMin + (U32)Fill_ZBuf_LeftSlope);
	enter:
		w = (S32)(xmax >> 16) - (S32)(xmin >> 16);
		if (w <= 0)
			continue;
		p = line + (xmin >> 16);
		lineinit(u, v, xmin, (U32)w, &ws);
		for (;;) {
			uv = section((U32)w, &ws, &inc);
			t = texel(uv) & (U32)RepMask;
			off = logoff(p);
			k = w < Section ? (U32)w : Section;
			fog = fogline();
			z = (U32)Fill_CurZBuf>>8 | (U32)Fill_CurZBuf<<24;
			shown = 1;
			do {
				if (shown ? patch_Filler_TextureZFogSmoothNZW_PtrZBuffer[off] >= (U16)z
				: patch_Filler_TextureZFogSmoothNZW_PtrZBuffer2[off] >= (U16)z) {
					fog = (fog & ~0xffu) | patch_Filler_TextureZFogSmoothNZW_PtrMap[t];
					uv += inc;
					patch_Filler_TextureZFogSmoothNZW_PtrLog[off] = patch_Filler_TextureZFogSmoothNZW_PtrCLUT[fog];
					t = texel(uv) & patch_Filler_TextureZFogSmoothNZW_RepMask;
					z = zturn(z, patch_Filler_TextureZFogSmoothNZW_DecZBuf, patch_Filler_TextureZFogSmoothNZW_IntZBuf);
					shown = 1;
				} else {
					uv += inc;
					z = zturn(z, patch_Filler_TextureZFogSmoothNZW_DecZBuf2, patch_Filler_TextureZFogSmoothNZW_IntZBuf2);
					t = texel(uv) & patch_Filler_TextureZFogSmoothNZW_RepMask2;
					shown = 0;
				}
				off++;
				p++;
			} while (--k != 0);
			if (w <= Section)
				break;
			nextsection();
			w -= Section;
		}
	} while (--n != 0);
	Fill_CurXMin = xmin;
	Fill_CurXMax = xmax;
	Fill_CurOffLine = line;
	Fill_CurMapUMin = (S32)u;
	Fill_CurMapVMin = (S32)v;
}
