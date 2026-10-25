#include <stdint.h>
#include <x87.h>
#include <system/adeline.h>
#include <svga/logphys.h>
#include <polygon/poly.h>
#include <polygon/filler.h>
#include <polygon/fillstep.h>

/*
 * polytexz.asm's fillers of a texture in perspective: U and V exact at
 * the start of each section of PERSP_VALUE pixels, U/W and V/W stepped
 * along the line and divided by W, and stepped evenly within it, the
 * texture as polytext.asm's. Fill_Init_Perspective and
 * Fill_Loop_Perspective divide from integers or on the 387, as
 * Fill_UseFPU chooses at their first call. A section's U and V are 8.8
 * in one long, U's carry out of its word running into V. Filler_TextureZ
 * makes the next section's values current after a line's last section
 * of PERSP_VALUE pixels, the others after a section another follows.
 * Their assembly first reads the bytes of each long line, to load them
 * into the cache, and the C leaves those reads out.
 */

FUNC_PERSP_INIT	*Fill_Init_Perspective = Choose_Init;
FUNC_PERSP_LOOP	*Fill_Loop_Perspective = Choose_Loop;

/* the lines' steps SetScreenPitch patches */
U32	patch_Fill_VLTextureZ1 = SIZE_VIDEOLINE;
U32	patch_Fill_VLTextureZ2 = SIZE_VIDEOLINE;
U32	patch_Fill_VLTextureZ3 = SIZE_VIDEOLINE;
U32	patch_Fill_VLTextureZ4 = SIZE_VIDEOLINE;
U32	patch_Fill_VLTextureZ5 = SIZE_VIDEOLINE;
U32	patch_Fill_VLTextureZ6 = SIZE_VIDEOLINE;
U32	patch_Fill_VLTextureZ7 = SIZE_VIDEOLINE;
U32	patch_Fill_VLTextureZ8 = SIZE_VIDEOLINE;
U32	patch_Fill_VLTextureZ9 = SIZE_VIDEOLINE;
U32	patch_Fill_VLTextureZ10 = SIZE_VIDEOLINE;
U32	patch_Fill_VLTextureZ11 = SIZE_VIDEOLINE;
U32	patch_Fill_VLTextureZ12 = SIZE_VIDEOLINE;
U32	patch_Fill_VLTextureZ13 = SIZE_VIDEOLINE;
U32	patch_Fill_VLTextureZ14 = SIZE_VIDEOLINE;
U32	patch_Fill_VLTextureZ15 = SIZE_VIDEOLINE;
U32	patch_Fill_VLTextureZ16 = SIZE_VIDEOLINE;
U32	patch_Fill_VLTextureZ17 = SIZE_VIDEOLINE;
U32	patch_Fill_VLTextureZ18 = SIZE_VIDEOLINE;

/*
 * The texture, the CLUT, the Z buffer, the screen and Z's slope, which
 * each triangle's first filler patches in: Z's fraction and integer
 * (DecZBuf, IntZBuf), the sites of the loop that follows a hidden pixel
 * (2) or a texel 0 (1).
 */
U8	*patch_Filler_TextureZFlat_PtrCLUT = (U8*)0x12345678;
U32	patch_Filler_TextureZFlat_RepMask = 0x12345678;

U8	*patch_Filler_TextureZFlatChromaKey_PtrCLUT = (U8*)0x12345678;
U32	patch_Filler_TextureZFlatChromaKey_RepMask = 0x12345678;
U32	patch_Filler_TextureZFlatChromaKey_RepMask1 = 0x12345678;

U32	patch_Filler_TextureZFog_RepMask = 0x12345678;

U32	patch_Filler_TextureZChromaKeyFog_RepMask = 0x12345678;

U16	*patch_Filler_TextureZZBuf_PtrZBuffer = (U16*)0x12345678;
U16	*patch_Filler_TextureZZBuf_PtrZBuffer1 = (U16*)0x12345678;
U8	*patch_Filler_TextureZZBuf_PtrLog = (U8*)0x12345678;
U8	*patch_Filler_TextureZZBuf_PtrMap = (U8*)0x12345678;
U32	patch_Filler_TextureZZBuf_IntZBuf = 0x12345678;
U32	patch_Filler_TextureZZBuf_DecZBuf = 0x12345678;
U32	patch_Filler_TextureZZBuf_RepMask = 0x12345678;

U16	*patch_Filler_TextureZChromaKeyZBuf_PtrZBuffer = (U16*)0x12345678;
U16	*patch_Filler_TextureZChromaKeyZBuf_PtrZBuffer1 = (U16*)0x12345678;
U8	*patch_Filler_TextureZChromaKeyZBuf_PtrLog = (U8*)0x12345678;
U8	*patch_Filler_TextureZChromaKeyZBuf_PtrMap = (U8*)0x12345678;
U32	patch_Filler_TextureZChromaKeyZBuf_IntZBuf = 0x12345678;
U32	patch_Filler_TextureZChromaKeyZBuf_DecZBuf = 0x12345678;
U32	patch_Filler_TextureZChromaKeyZBuf_RepMask = 0x12345678;

U16	*patch_Filler_TextureZFlatZBuf_PtrZBuffer = (U16*)0x12345678;
U16	*patch_Filler_TextureZFlatZBuf_PtrZBuffer1 = (U16*)0x12345678;
U16	*patch_Filler_TextureZFlatZBuf_PtrZBuffer2 = (U16*)0x12345678;
U8	*patch_Filler_TextureZFlatZBuf_PtrLog = (U8*)0x12345678;
U8	*patch_Filler_TextureZFlatZBuf_PtrMap = (U8*)0x12345678;
U32	patch_Filler_TextureZFlatZBuf_IntZBuf = 0x12345678;
U32	patch_Filler_TextureZFlatZBuf_IntZBuf2 = 0x12345678;
U32	patch_Filler_TextureZFlatZBuf_DecZBuf = 0x12345678;
U32	patch_Filler_TextureZFlatZBuf_DecZBuf2 = 0x12345678;
U32	patch_Filler_TextureZFlatZBuf_RepMask = 0x12345678;
U32	patch_Filler_TextureZFlatZBuf_RepMask2 = 0x12345678;
U8	*patch_Filler_TextureZFlatZBuf_PtrCLUT = (U8*)0x12345678;

U16	*patch_Filler_TextureZFlatChromaKeyZBuf_PtrZBuffer = (U16*)0x12345678;
U16	*patch_Filler_TextureZFlatChromaKeyZBuf_PtrZBuffer1 = (U16*)0x12345678;
U8	*patch_Filler_TextureZFlatChromaKeyZBuf_PtrLog = (U8*)0x12345678;
U8	*patch_Filler_TextureZFlatChromaKeyZBuf_PtrMap = (U8*)0x12345678;
U32	patch_Filler_TextureZFlatChromaKeyZBuf_IntZBuf = 0x12345678;
U32	patch_Filler_TextureZFlatChromaKeyZBuf_DecZBuf = 0x12345678;
U32	patch_Filler_TextureZFlatChromaKeyZBuf_RepMask = 0x12345678;
U8	*patch_Filler_TextureZFlatChromaKeyZBuf_PtrCLUT = (U8*)0x12345678;

U16	*patch_Filler_TextureZFogZBuf_PtrZBuffer = (U16*)0x12345678;
U16	*patch_Filler_TextureZFogZBuf_PtrZBuffer1 = (U16*)0x12345678;
U16	*patch_Filler_TextureZFogZBuf_PtrZBuffer2 = (U16*)0x12345678;
U8	*patch_Filler_TextureZFogZBuf_PtrLog = (U8*)0x12345678;
U8	*patch_Filler_TextureZFogZBuf_PtrMap = (U8*)0x12345678;
U32	patch_Filler_TextureZFogZBuf_IntZBuf = 0x12345678;
U32	patch_Filler_TextureZFogZBuf_IntZBuf2 = 0x12345678;
U32	patch_Filler_TextureZFogZBuf_DecZBuf = 0x12345678;
U32	patch_Filler_TextureZFogZBuf_DecZBuf2 = 0x12345678;
U32	patch_Filler_TextureZFogZBuf_RepMask = 0x12345678;
U32	patch_Filler_TextureZFogZBuf_RepMask2 = 0x12345678;

U16	*patch_Filler_TextureZChromaKeyFogZBuf_PtrZBuffer = (U16*)0x12345678;
U16	*patch_Filler_TextureZChromaKeyFogZBuf_PtrZBuffer1 = (U16*)0x12345678;
U8	*patch_Filler_TextureZChromaKeyFogZBuf_PtrLog = (U8*)0x12345678;
U8	*patch_Filler_TextureZChromaKeyFogZBuf_PtrMap = (U8*)0x12345678;
U32	patch_Filler_TextureZChromaKeyFogZBuf_IntZBuf = 0x12345678;
U32	patch_Filler_TextureZChromaKeyFogZBuf_DecZBuf = 0x12345678;
U32	patch_Filler_TextureZChromaKeyFogZBuf_RepMask = 0x12345678;

U16	*patch_Filler_TextureZNZW_PtrZBuffer = (U16*)0x12345678;
U8	*patch_Filler_TextureZNZW_PtrLog = (U8*)0x12345678;
U8	*patch_Filler_TextureZNZW_PtrMap = (U8*)0x12345678;
U32	patch_Filler_TextureZNZW_IntZBuf = 0x12345678;
U32	patch_Filler_TextureZNZW_DecZBuf = 0x12345678;
U32	patch_Filler_TextureZNZW_RepMask = 0x12345678;

U16	*patch_Filler_TextureZChromaKeyNZW_PtrZBuffer = (U16*)0x12345678;
U8	*patch_Filler_TextureZChromaKeyNZW_PtrLog = (U8*)0x12345678;
U8	*patch_Filler_TextureZChromaKeyNZW_PtrMap = (U8*)0x12345678;
U32	patch_Filler_TextureZChromaKeyNZW_IntZBuf = 0x12345678;
U32	patch_Filler_TextureZChromaKeyNZW_DecZBuf = 0x12345678;
U32	patch_Filler_TextureZChromaKeyNZW_RepMask = 0x12345678;

U16	*patch_Filler_TextureZFlatNZW_PtrZBuffer = (U16*)0x12345678;
U16	*patch_Filler_TextureZFlatNZW_PtrZBuffer2 = (U16*)0x12345678;
U8	*patch_Filler_TextureZFlatNZW_PtrLog = (U8*)0x12345678;
U8	*patch_Filler_TextureZFlatNZW_PtrMap = (U8*)0x12345678;
U32	patch_Filler_TextureZFlatNZW_IntZBuf = 0x12345678;
U32	patch_Filler_TextureZFlatNZW_IntZBuf2 = 0x12345678;
U32	patch_Filler_TextureZFlatNZW_DecZBuf = 0x12345678;
U32	patch_Filler_TextureZFlatNZW_DecZBuf2 = 0x12345678;
U32	patch_Filler_TextureZFlatNZW_RepMask = 0x12345678;
U32	patch_Filler_TextureZFlatNZW_RepMask2 = 0x12345678;
U8	*patch_Filler_TextureZFlatNZW_PtrCLUT = (U8*)0x12345678;

U16	*patch_Filler_TextureZFlatChromaKeyNZW_PtrZBuffer = (U16*)0x12345678;
U8	*patch_Filler_TextureZFlatChromaKeyNZW_PtrLog = (U8*)0x12345678;
U8	*patch_Filler_TextureZFlatChromaKeyNZW_PtrMap = (U8*)0x12345678;
U32	patch_Filler_TextureZFlatChromaKeyNZW_IntZBuf = 0x12345678;
U32	patch_Filler_TextureZFlatChromaKeyNZW_DecZBuf = 0x12345678;
U32	patch_Filler_TextureZFlatChromaKeyNZW_RepMask = 0x12345678;
U8	*patch_Filler_TextureZFlatChromaKeyNZW_PtrCLUT = (U8*)0x12345678;

U16	*patch_Filler_TextureZFogNZW_PtrZBuffer = (U16*)0x12345678;
U16	*patch_Filler_TextureZFogNZW_PtrZBuffer2 = (U16*)0x12345678;
U8	*patch_Filler_TextureZFogNZW_PtrLog = (U8*)0x12345678;
U8	*patch_Filler_TextureZFogNZW_PtrMap = (U8*)0x12345678;
U32	patch_Filler_TextureZFogNZW_IntZBuf = 0x12345678;
U32	patch_Filler_TextureZFogNZW_IntZBuf2 = 0x12345678;
U32	patch_Filler_TextureZFogNZW_DecZBuf = 0x12345678;
U32	patch_Filler_TextureZFogNZW_DecZBuf2 = 0x12345678;
U32	patch_Filler_TextureZFogNZW_RepMask = 0x12345678;
U32	patch_Filler_TextureZFogNZW_RepMask2 = 0x12345678;

U16	*patch_Filler_TextureZChromaKeyFogNZW_PtrZBuffer = (U16*)0x12345678;
U8	*patch_Filler_TextureZChromaKeyFogNZW_PtrLog = (U8*)0x12345678;
U8	*patch_Filler_TextureZChromaKeyFogNZW_PtrMap = (U8*)0x12345678;
U32	patch_Filler_TextureZChromaKeyFogNZW_IntZBuf = 0x12345678;
U32	patch_Filler_TextureZChromaKeyFogNZW_DecZBuf = 0x12345678;
U32	patch_Filler_TextureZChromaKeyFogNZW_RepMask = 0x12345678;

/*
 * A value at a long line's first pixel: x moved by the slope s times
 * 0xffff less xmin's fraction, as the fillers start the lines of more
 * than 16 pixels.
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
 * from u and v, moved for a long line, through Fill_Init_Perspective, n
 * the line's pixels.
 */
static void
lineinit(U32 u, U32 v, U32 xmin, U32 n, Wstack *ws)
{
	U32 ul, vl;

	Fill_Cur_W = Fill_CurWMin;
	ul = u;
	vl = v;
	if (n > 16) {
		Fill_Cur_W = (S32)linestart((U32)Fill_CurWMin, xmin, (U32)Fill_W_XSlope);
		ul = linestart(u, xmin, (U32)Fill_MapU_XSlope);
		vl = linestart(v, xmin, (U32)Fill_MapV_XSlope);
	}
	Fill_Init_Perspective(ul, vl, n, ws);
}

/*
 * A section's U and V 8.8 in one long, V's in the high word, once
 * Fill_Loop_Perspective found the next section's, and in *inc their
 * steps from a pixel to the next, a PERSP_VALUEth of the way, n the
 * line's pixels left.
 */
static U32
section(U32 n, Wstack *ws, U32 *inc)
{
	U32 du, dv;

	Fill_Loop_Perspective(n, ws);
	du = (U32)((S32)((U32)Fill_Next_MapU - (U32)Fill_Cur_MapU) >> PERSP_SHIFT);
	dv = (U32)((S32)((U32)Fill_Next_MapV - (U32)Fill_Cur_MapV) >> PERSP_SHIFT);
	*inc = (du & 0xffff) | dv << 16;
	return ((U32)Fill_Cur_MapU & 0xffff) | (U32)Fill_Cur_MapV << 16;
}

/* the next section's values made the current's */
static void
nextsection(void)
{
	Fill_Cur_MapU = Fill_Next_MapU;
	Fill_Cur_MapV = Fill_Next_MapV;
	Fill_Cur_MapUOverW = Fill_Next_MapUOverW;
	Fill_Cur_MapVOverW = Fill_Next_MapVOverW;
	Fill_Cur_W = Fill_Next_W;
}

/*
 * Choose_Init is polytexz.asm Choose_Init: Fill_Init_Perspective set to
 * Init_PerspFPU where Fill_UseFPU says, to Init_PerspINT otherwise, then
 * called.
 */
void
Choose_Init(U32 uw, U32 vw, U32 n, Wstack *ws)
{
	Fill_Init_Perspective = Init_PerspINT;
	if (Fill_UseFPU == TRUE)
		Fill_Init_Perspective = Init_PerspFPU;
	Fill_Init_Perspective(uw, vw, n, ws);
}

/* Choose_Loop is polytexz.asm Choose_Loop: the same of Fill_Loop_Perspective */
void
Choose_Loop(U32 n, Wstack *ws)
{
	Fill_Loop_Perspective = Loop_PerspINT;
	if (Fill_UseFPU == TRUE)
		Fill_Loop_Perspective = Loop_PerspFPU;
	Fill_Loop_Perspective(n, ws);
}

/* W as the perspective divides by it: 2 for 0, 1 and -1 */
static S32
wvalid(S32 w)
{
	if (w == 0 || w == -1 || w == 1)
		return 2;
	return w;
}

/* U/W or V/W times q, 0xffffffff/W, 24 bits down: U or V */
static S32
persp(U32 x, S32 q)
{
	return (S32)(U32)((uint64_t)((int64_t)(S32)x * q) >> 24);
}

/*
 * Init_PerspINT is polytexz.asm Init_PerspINT: Fill_Cur_MapU and
 * Fill_Cur_MapV at a line's first pixel from U/W and V/W, divided by
 * Fill_Cur_W as wvalid takes it.
 */
void
Init_PerspINT(U32 uw, U32 vw, U32 n, Wstack *ws)
{
	S32 q;

	(void)n;
	(void)ws;
	q = (S32)((int64_t)0xffffffff / wvalid(Fill_Cur_W));
	Fill_Cur_MapUOverW = (S32)uw;
	Fill_Cur_MapVOverW = (S32)vw;
	Fill_Cur_MapU = persp(uw, q);
	Fill_Cur_MapV = persp(vw, q);
}

/*
 * Loop_PerspINT is polytexz.asm Loop_PerspINT: the next section's W, U/W
 * and V/W, the current's stepped PERSP_VALUE pixels on, and its U and V.
 */
void
Loop_PerspINT(U32 n, Wstack *ws)
{
	S32 q;

	(void)n;
	(void)ws;
	Fill_Next_W = wvalid((S32)((U32)Fill_Cur_W + ((U32)Fill_W_XSlope << PERSP_SHIFT)));
	q = (S32)((int64_t)0xffffffff / Fill_Next_W);
	Fill_Next_MapUOverW = (S32)(((U32)Fill_MapU_XSlope << PERSP_SHIFT) + (U32)Fill_Cur_MapUOverW);
	Fill_Next_MapU = persp((U32)Fill_Next_MapUOverW, q);
	Fill_Next_MapVOverW = (S32)(((U32)Fill_MapV_XSlope << PERSP_SHIFT) + (U32)Fill_Cur_MapVOverW);
	Fill_Next_MapV = persp((U32)Fill_Next_MapVOverW, q);
}

/*
 * Init_PerspFPU is polytexz.asm Init_PerspFPU: Init_PerspINT's on the
 * 387, by 256/W, Fill_Cur_W made 2 where wvalid says, the Ws at the ends
 * of the line's sections in ws, as the assembly lays them on its stack,
 * the first of which becomes Fill_Cur_W, its 256/W left on the 387 for
 * Loop_PerspFPU.
 */
void
Init_PerspFPU(U32 uw, U32 vw, U32 n, Wstack *ws)
{
	S32 w, d;
	U32 i, m;

	w = wvalid(Fill_Cur_W);
	Fill_Cur_W = w;
	fild32(&Fill_Cur_W);
	Fill_Cur_MapUOverW = (S32)uw;
	d = (S32)((U32)Fill_W_XSlope << PERSP_SHIFT);
	Fill_Cur_MapVOverW = (S32)vw;
	fdivr32(&F_256);
	m = (n + PERSP_VALUE - 1) >> PERSP_SHIFT;
	for (i = 0; i < m; i++) {
		w = wvalid((S32)((U32)w + (U32)d));
		ws->w[i] = w;
	}
	Fill_Cur_W = ws->w[0];
	ws->i = 1;
	fild32(&Fill_Cur_MapUOverW);
	fild32(&Fill_Cur_MapVOverW);
	fxch(1);
	fmulst(2);
	fild32(&Fill_Cur_W);
	fxch(2);
	fmulp(3);
	fistp32(&Fill_Cur_MapU);
	fxch(1);
	fistp32(&Fill_Cur_MapV);
	fdivr32(&F_256);
}

/*
 * Loop_PerspFPU is polytexz.asm Loop_PerspFPU: Loop_PerspINT's on the
 * 387, by the 256/W it holds, then, where more than a section is left,
 * the next W from ws, its 256/W left on the 387.
 */
void
Loop_PerspFPU(U32 n, Wstack *ws)
{
	Fill_Next_MapUOverW = (S32)(((U32)Fill_MapU_XSlope << PERSP_SHIFT) + (U32)Fill_Cur_MapUOverW);
	Fill_Next_MapVOverW = (S32)(((U32)Fill_MapV_XSlope << PERSP_SHIFT) + (U32)Fill_Cur_MapVOverW);
	fild32(&Fill_Next_MapUOverW);
	fild32(&Fill_Next_MapVOverW);
	fxch(1);
	fmulst(2);
	fxch(1);
	fmulp(2);
	fistp32(&Fill_Next_MapU);
	fistp32(&Fill_Next_MapV);
	if (n > PERSP_VALUE) {
		fild32(&ws->w[ws->i]);
		Fill_Next_W = ws->w[ws->i++];
		fdivr32(&F_256);
	}
}

/* Filler_TextureZ is polytexz.asm Filler_TextureZ: each pixel the texel */
void
Filler_TextureZ(U32 nblines, U32 xmin, U32 xmax)
{
	Wstack ws;
	U8 *line, *p, *map;
	U32 n, u, v, uv, inc, t, mask, k;
	S32 w;

	n = nblines + 1;
	Fill_CurY = (S32)((U32)Fill_CurY + n);
	line = Fill_CurOffLine;
	u = (U32)Fill_CurMapUMin;
	v = (U32)Fill_CurMapVMin;
	if (Fill_Patch == 1) {
		Fill_Patch = 0;
		goto enter;
	}
	do {
		line += patch_Fill_VLTextureZ1;
		xmin += (U32)Fill_LeftSlope;
		xmax += (U32)Fill_RightSlope;
		u += (U32)Fill_MapU_LeftSlope;
		v += (U32)Fill_MapV_LeftSlope;
		Fill_CurWMin = (S32)((U32)Fill_CurWMin + (U32)Fill_W_LeftSlope);
	enter:
		w = (S32)(xmax >> 16) - (S32)(xmin >> 16);
		if (w <= 0)
			continue;
		p = line + (xmin >> 16);
		lineinit(u, v, xmin, (U32)w, &ws);
		for (;;) {
			uv = section((U32)w, &ws, &inc);
			mask = (U32)RepMask;
			map = PtrMap;
			t = texel(uv) & mask;
			if (w < PERSP_VALUE) {
				do {
					*p++ = map[t];
					uv += inc;
					t = texel(uv) & mask;
				} while (--w != 0);
				break;
			}
			for (k = 0; k < PERSP_VALUE; k++) {
				p[k] = map[t];
				uv += inc;
				t = texel(uv) & mask;
			}
			p += PERSP_VALUE;
			nextsection();
			w -= PERSP_VALUE;
			if (w <= 0)
				break;
		}
	} while (--n != 0);
	Fill_CurXMin = xmin;
	Fill_CurXMax = xmax;
	Fill_CurOffLine = line;
	Fill_CurMapUMin = (S32)u;
	Fill_CurMapVMin = (S32)v;
}

/*
 * Filler_TextureZFlat is polytexz.asm Filler_TextureZFlat: each pixel
 * the CLUT's byte of the texel in Fill_Color's line.
 */
void
Filler_TextureZFlat(U32 nblines, U32 xmin, U32 xmax)
{
	Wstack ws;
	U8 *line, *p, *map;
	U32 n, u, v, uv, inc, t, k;
	S32 w;
	U8 c;

	n = nblines + 1;
	Fill_CurY = (S32)((U32)Fill_CurY + n);
	line = Fill_CurOffLine;
	u = (U32)Fill_CurMapUMin;
	v = (U32)Fill_CurMapVMin;
	if (Fill_Patch == 1) {
		Fill_Patch = 0;
		patch_Filler_TextureZFlat_PtrCLUT = (U8*)Fill_Color;
		patch_Filler_TextureZFlat_RepMask = (U32)RepMask;
		goto enter;
	}
	do {
		line += patch_Fill_VLTextureZ2;
		xmin += (U32)Fill_LeftSlope;
		xmax += (U32)Fill_RightSlope;
		u += (U32)Fill_MapU_LeftSlope;
		v += (U32)Fill_MapV_LeftSlope;
		Fill_CurWMin = (S32)((U32)Fill_CurWMin + (U32)Fill_W_LeftSlope);
	enter:
		w = (S32)(xmax >> 16) - (S32)(xmin >> 16);
		if (w <= 0)
			continue;
		p = line + (xmin >> 16);
		lineinit(u, v, xmin, (U32)w, &ws);
		for (;;) {
			uv = section((U32)w, &ws, &inc);
			map = PtrMap;
			t = texel(uv) & (U32)RepMask;
			k = w < PERSP_VALUE ? (U32)w : PERSP_VALUE;
			do {
				c = map[t];
				uv += inc;
				*p++ = patch_Filler_TextureZFlat_PtrCLUT[c];
				t = texel(uv) & patch_Filler_TextureZFlat_RepMask;
			} while (--k != 0);
			if (w <= PERSP_VALUE)
				break;
			nextsection();
			w -= PERSP_VALUE;
		}
	} while (--n != 0);
	Fill_CurXMin = xmin;
	Fill_CurXMax = xmax;
	Fill_CurOffLine = line;
	Fill_CurMapUMin = (S32)u;
	Fill_CurMapVMin = (S32)v;
}

/*
 * Filler_TextureZChromaKey is polytexz.asm Filler_TextureZChromaKey:
 * Filler_TextureZ, the texels 0 left out.
 */
void
Filler_TextureZChromaKey(U32 nblines, U32 xmin, U32 xmax)
{
	Wstack ws;
	U8 *line, *p, *map;
	U32 n, u, v, uv, inc, t, mask, k;
	S32 w;
	U8 c;

	n = nblines + 1;
	Fill_CurY = (S32)((U32)Fill_CurY + n);
	line = Fill_CurOffLine;
	u = (U32)Fill_CurMapUMin;
	v = (U32)Fill_CurMapVMin;
	if (Fill_Patch == 1) {
		Fill_Patch = 0;
		goto enter;
	}
	do {
		line += patch_Fill_VLTextureZ3;
		xmin += (U32)Fill_LeftSlope;
		xmax += (U32)Fill_RightSlope;
		u += (U32)Fill_MapU_LeftSlope;
		v += (U32)Fill_MapV_LeftSlope;
		Fill_CurWMin = (S32)((U32)Fill_CurWMin + (U32)Fill_W_LeftSlope);
	enter:
		w = (S32)(xmax >> 16) - (S32)(xmin >> 16);
		if (w <= 0)
			continue;
		p = line + (xmin >> 16);
		lineinit(u, v, xmin, (U32)w, &ws);
		for (;;) {
			uv = section((U32)w, &ws, &inc);
			mask = (U32)RepMask;
			map = PtrMap;
			t = texel(uv) & mask;
			k = w < PERSP_VALUE ? (U32)w : PERSP_VALUE;
			do {
				c = map[t];
				uv += inc;
				if (c != 0)
					*p = c;
				p++;
				t = texel(uv) & mask;
			} while (--k != 0);
			if (w <= PERSP_VALUE)
				break;
			nextsection();
			w -= PERSP_VALUE;
		}
	} while (--n != 0);
	Fill_CurXMin = xmin;
	Fill_CurXMax = xmax;
	Fill_CurOffLine = line;
	Fill_CurMapUMin = (S32)u;
	Fill_CurMapVMin = (S32)v;
}

/*
 * Filler_TextureZFlatChromaKey is polytexz.asm
 * Filler_TextureZFlatChromaKey: Filler_TextureZFlat, the texels 0 left
 * out.
 */
void
Filler_TextureZFlatChromaKey(U32 nblines, U32 xmin, U32 xmax)
{
	Wstack ws;
	U8 *line, *p, *map;
	U32 n, u, v, uv, inc, t, k;
	S32 w;
	U8 c;

	n = nblines + 1;
	Fill_CurY = (S32)((U32)Fill_CurY + n);
	line = Fill_CurOffLine;
	u = (U32)Fill_CurMapUMin;
	v = (U32)Fill_CurMapVMin;
	if (Fill_Patch == 1) {
		Fill_Patch = 0;
		patch_Filler_TextureZFlatChromaKey_PtrCLUT = (U8*)Fill_Color;
		patch_Filler_TextureZFlatChromaKey_RepMask = (U32)RepMask;
		patch_Filler_TextureZFlatChromaKey_RepMask1 = (U32)RepMask;
		goto enter;
	}
	do {
		line += patch_Fill_VLTextureZ4;
		xmin += (U32)Fill_LeftSlope;
		xmax += (U32)Fill_RightSlope;
		u += (U32)Fill_MapU_LeftSlope;
		v += (U32)Fill_MapV_LeftSlope;
		Fill_CurWMin = (S32)((U32)Fill_CurWMin + (U32)Fill_W_LeftSlope);
	enter:
		w = (S32)(xmax >> 16) - (S32)(xmin >> 16);
		if (w <= 0)
			continue;
		p = line + (xmin >> 16);
		lineinit(u, v, xmin, (U32)w, &ws);
		for (;;) {
			uv = section((U32)w, &ws, &inc);
			map = PtrMap;
			t = texel(uv) & (U32)RepMask;
			k = w < PERSP_VALUE ? (U32)w : PERSP_VALUE;
			do {
				c = map[t];
				uv += inc;
				if (c != 0) {
					*p = patch_Filler_TextureZFlatChromaKey_PtrCLUT[c];
					t = texel(uv) & patch_Filler_TextureZFlatChromaKey_RepMask;
				} else
					t = texel(uv) & patch_Filler_TextureZFlatChromaKey_RepMask1;
				p++;
			} while (--k != 0);
			if (w <= PERSP_VALUE)
				break;
			nextsection();
			w -= PERSP_VALUE;
		}
	} while (--n != 0);
	Fill_CurXMin = xmin;
	Fill_CurXMax = xmax;
	Fill_CurOffLine = line;
	Fill_CurMapUMin = (S32)u;
	Fill_CurMapVMin = (S32)v;
}

/*
 * Filler_TextureZFog is polytexz.asm Filler_TextureZFog:
 * Filler_TextureZ's texels through Fill_Logical_Palette.
 */
void
Filler_TextureZFog(U32 nblines, U32 xmin, U32 xmax)
{
	Wstack ws;
	U8 *line, *p, *map;
	U32 n, u, v, uv, inc, t, k;
	S32 w;
	U8 c;

	n = nblines + 1;
	Fill_CurY = (S32)((U32)Fill_CurY + n);
	line = Fill_CurOffLine;
	u = (U32)Fill_CurMapUMin;
	v = (U32)Fill_CurMapVMin;
	if (Fill_Patch == 1) {
		Fill_Patch = 0;
		patch_Filler_TextureZFog_RepMask = (U32)RepMask;
		goto enter;
	}
	do {
		line += patch_Fill_VLTextureZ5;
		xmin += (U32)Fill_LeftSlope;
		xmax += (U32)Fill_RightSlope;
		u += (U32)Fill_MapU_LeftSlope;
		v += (U32)Fill_MapV_LeftSlope;
		Fill_CurWMin = (S32)((U32)Fill_CurWMin + (U32)Fill_W_LeftSlope);
	enter:
		w = (S32)(xmax >> 16) - (S32)(xmin >> 16);
		if (w <= 0)
			continue;
		p = line + (xmin >> 16);
		lineinit(u, v, xmin, (U32)w, &ws);
		for (;;) {
			uv = section((U32)w, &ws, &inc);
			map = PtrMap;
			t = texel(uv) & (U32)RepMask;
			k = w < PERSP_VALUE ? (U32)w : PERSP_VALUE;
			do {
				c = map[t];
				uv += inc;
				*p++ = Fill_Logical_Palette[c];
				t = texel(uv) & patch_Filler_TextureZFog_RepMask;
			} while (--k != 0);
			if (w <= PERSP_VALUE)
				break;
			nextsection();
			w -= PERSP_VALUE;
		}
	} while (--n != 0);
	Fill_CurXMin = xmin;
	Fill_CurXMax = xmax;
	Fill_CurOffLine = line;
	Fill_CurMapUMin = (S32)u;
	Fill_CurMapVMin = (S32)v;
}

/*
 * Filler_TextureZChromaKeyFog is polytexz.asm
 * Filler_TextureZChromaKeyFog: Filler_TextureZFog, the texels 0 left
 * out.
 */
void
Filler_TextureZChromaKeyFog(U32 nblines, U32 xmin, U32 xmax)
{
	Wstack ws;
	U8 *line, *p, *map;
	U32 n, u, v, uv, inc, t, k;
	S32 w;
	U8 c;

	n = nblines + 1;
	Fill_CurY = (S32)((U32)Fill_CurY + n);
	line = Fill_CurOffLine;
	u = (U32)Fill_CurMapUMin;
	v = (U32)Fill_CurMapVMin;
	if (Fill_Patch == 1) {
		Fill_Patch = 0;
		patch_Filler_TextureZChromaKeyFog_RepMask = (U32)RepMask;
		goto enter;
	}
	do {
		line += patch_Fill_VLTextureZ6;
		xmin += (U32)Fill_LeftSlope;
		xmax += (U32)Fill_RightSlope;
		u += (U32)Fill_MapU_LeftSlope;
		v += (U32)Fill_MapV_LeftSlope;
		Fill_CurWMin = (S32)((U32)Fill_CurWMin + (U32)Fill_W_LeftSlope);
	enter:
		w = (S32)(xmax >> 16) - (S32)(xmin >> 16);
		if (w <= 0)
			continue;
		p = line + (xmin >> 16);
		lineinit(u, v, xmin, (U32)w, &ws);
		for (;;) {
			uv = section((U32)w, &ws, &inc);
			map = PtrMap;
			t = texel(uv) & (U32)RepMask;
			k = w < PERSP_VALUE ? (U32)w : PERSP_VALUE;
			do {
				c = map[t];
				uv += inc;
				if (c != 0)
					*p = Fill_Logical_Palette[c];
				p++;
				t = texel(uv) & patch_Filler_TextureZChromaKeyFog_RepMask;
			} while (--k != 0);
			if (w <= PERSP_VALUE)
				break;
			nextsection();
			w -= PERSP_VALUE;
		}
	} while (--n != 0);
	Fill_CurXMin = xmin;
	Fill_CurXMax = xmax;
	Fill_CurOffLine = line;
	Fill_CurMapUMin = (S32)u;
	Fill_CurMapVMin = (S32)v;
}

/*
 * Filler_TextureZZBuf is polytexz.asm Filler_TextureZZBuf:
 * Filler_TextureZ where the Z buffer holds Z or farther, Z written
 * there, Z 24.8 along the line from Fill_CurZBuf, which carries it
 * from a section to the next.
 */
void
Filler_TextureZZBuf(U32 nblines, U32 xmin, U32 xmax)
{
	Wstack ws;
	U8 *line;
	U32 n, u, v, uv, inc, t, off, zi, zf, k;
	S32 w;

	n = nblines + 1;
	Fill_CurY = (S32)((U32)Fill_CurY + n);
	line = Fill_CurOffLine;
	u = (U32)Fill_CurMapUMin;
	v = (U32)Fill_CurMapVMin;
	if (Fill_Patch == 1) {
		Fill_Patch = 0;
		patch_Filler_TextureZZBuf_PtrZBuffer = PtrZBuffer;
		patch_Filler_TextureZZBuf_PtrZBuffer1 = PtrZBuffer;
		patch_Filler_TextureZZBuf_PtrLog = Log;
		patch_Filler_TextureZZBuf_PtrMap = PtrMap;
		patch_Filler_TextureZZBuf_IntZBuf = (U32)Fill_ZBuf_XSlope >> 8;
		patch_Filler_TextureZZBuf_DecZBuf = (U32)Fill_ZBuf_XSlope << 24;
		patch_Filler_TextureZZBuf_RepMask = (U32)RepMask;
		Fill_CurZBuf = Fill_CurZBufMin;
		goto enter;
	}
	do {
		line += patch_Fill_VLTextureZ7;
		xmin += (U32)Fill_LeftSlope;
		xmax += (U32)Fill_RightSlope;
		u += (U32)Fill_MapU_LeftSlope;
		v += (U32)Fill_MapV_LeftSlope;
		Fill_CurWMin = (S32)((U32)Fill_CurWMin + (U32)Fill_W_LeftSlope);
		Fill_CurZBufMin = (S32)((U32)Fill_CurZBufMin + (U32)Fill_ZBuf_LeftSlope);
		Fill_CurZBuf = Fill_CurZBufMin;
	enter:
		w = (S32)(xmax >> 16) - (S32)(xmin >> 16);
		if (w <= 0)
			continue;
		off = logoff(line + (xmin >> 16));
		lineinit(u, v, xmin, (U32)w, &ws);
		for (;;) {
			uv = section((U32)w, &ws, &inc);
			t = texel(uv) & (U32)RepMask;
			zf = (U32)Fill_CurZBuf << 24;
			zi = (U32)Fill_CurZBuf >> 8;
			k = w < PERSP_VALUE ? (U32)w : PERSP_VALUE;
			do {
				if (patch_Filler_TextureZZBuf_PtrZBuffer[off] >= (U16)zi) {
					patch_Filler_TextureZZBuf_PtrZBuffer1[off] = (U16)zi;
					patch_Filler_TextureZZBuf_PtrLog[off] = patch_Filler_TextureZZBuf_PtrMap[t];
				}
				uv += inc;
				off++;
				zstep(&zi, &zf, patch_Filler_TextureZZBuf_IntZBuf, patch_Filler_TextureZZBuf_DecZBuf);
				t = texel(uv) & patch_Filler_TextureZZBuf_RepMask;
			} while (--k != 0);
			if (w <= PERSP_VALUE)
				break;
			Fill_CurZBuf = (S32)(zf >> 24 | zi << 8);
			nextsection();
			w -= PERSP_VALUE;
		}
	} while (--n != 0);
	Fill_CurXMin = xmin;
	Fill_CurXMax = xmax;
	Fill_CurOffLine = line;
	Fill_CurMapUMin = (S32)u;
	Fill_CurMapVMin = (S32)v;
}

/*
 * Filler_TextureZChromaKeyZBuf is polytexz.asm
 * Filler_TextureZChromaKeyZBuf: Filler_TextureZZBuf, the texels 0 left
 * out.
 */
void
Filler_TextureZChromaKeyZBuf(U32 nblines, U32 xmin, U32 xmax)
{
	Wstack ws;
	U8 *line;
	U32 n, u, v, uv, inc, t, off, zi, zf, k;
	S32 w;
	U8 c;

	n = nblines + 1;
	Fill_CurY = (S32)((U32)Fill_CurY + n);
	line = Fill_CurOffLine;
	u = (U32)Fill_CurMapUMin;
	v = (U32)Fill_CurMapVMin;
	if (Fill_Patch == 1) {
		Fill_Patch = 0;
		patch_Filler_TextureZChromaKeyZBuf_PtrZBuffer = PtrZBuffer;
		patch_Filler_TextureZChromaKeyZBuf_PtrZBuffer1 = PtrZBuffer;
		patch_Filler_TextureZChromaKeyZBuf_PtrLog = Log;
		patch_Filler_TextureZChromaKeyZBuf_PtrMap = PtrMap;
		patch_Filler_TextureZChromaKeyZBuf_IntZBuf = (U32)Fill_ZBuf_XSlope >> 8;
		patch_Filler_TextureZChromaKeyZBuf_DecZBuf = (U32)Fill_ZBuf_XSlope << 24;
		patch_Filler_TextureZChromaKeyZBuf_RepMask = (U32)RepMask;
		Fill_CurZBuf = Fill_CurZBufMin;
		goto enter;
	}
	do {
		line += patch_Fill_VLTextureZ8;
		xmin += (U32)Fill_LeftSlope;
		xmax += (U32)Fill_RightSlope;
		u += (U32)Fill_MapU_LeftSlope;
		v += (U32)Fill_MapV_LeftSlope;
		Fill_CurWMin = (S32)((U32)Fill_CurWMin + (U32)Fill_W_LeftSlope);
		Fill_CurZBufMin = (S32)((U32)Fill_CurZBufMin + (U32)Fill_ZBuf_LeftSlope);
		Fill_CurZBuf = Fill_CurZBufMin;
	enter:
		w = (S32)(xmax >> 16) - (S32)(xmin >> 16);
		if (w <= 0)
			continue;
		off = logoff(line + (xmin >> 16));
		lineinit(u, v, xmin, (U32)w, &ws);
		for (;;) {
			uv = section((U32)w, &ws, &inc);
			t = texel(uv) & (U32)RepMask;
			zf = (U32)Fill_CurZBuf << 24;
			zi = (U32)Fill_CurZBuf >> 8;
			k = w < PERSP_VALUE ? (U32)w : PERSP_VALUE;
			do {
				c = patch_Filler_TextureZChromaKeyZBuf_PtrMap[t];
				if (c != 0 && patch_Filler_TextureZChromaKeyZBuf_PtrZBuffer[off] >= (U16)zi) {
					patch_Filler_TextureZChromaKeyZBuf_PtrZBuffer1[off] = (U16)zi;
					patch_Filler_TextureZChromaKeyZBuf_PtrLog[off] = c;
				}
				uv += inc;
				off++;
				zstep(&zi, &zf, patch_Filler_TextureZChromaKeyZBuf_IntZBuf, patch_Filler_TextureZChromaKeyZBuf_DecZBuf);
				t = texel(uv) & patch_Filler_TextureZChromaKeyZBuf_RepMask;
			} while (--k != 0);
			if (w <= PERSP_VALUE)
				break;
			Fill_CurZBuf = (S32)(zf >> 24 | zi << 8);
			nextsection();
			w -= PERSP_VALUE;
		}
	} while (--n != 0);
	Fill_CurXMin = xmin;
	Fill_CurXMax = xmax;
	Fill_CurOffLine = line;
	Fill_CurMapUMin = (S32)u;
	Fill_CurMapVMin = (S32)v;
}

/*
 * Filler_TextureZFlatZBuf is polytexz.asm Filler_TextureZFlatZBuf:
 * Filler_TextureZFlat where the Z buffer holds Z or farther, Z written
 * there, as Filler_TextureZZBuf, a pixel's Z buffer read at the site
 * of the loop the pixel before chose, the shown's or the hidden's.
 */
void
Filler_TextureZFlatZBuf(U32 nblines, U32 xmin, U32 xmax)
{
	Wstack ws;
	U8 *line;
	U16 *zb;
	U32 n, u, v, uv, inc, t, off, zi, zf, k;
	S32 w;
	U8 c;

	n = nblines + 1;
	Fill_CurY = (S32)((U32)Fill_CurY + n);
	line = Fill_CurOffLine;
	u = (U32)Fill_CurMapUMin;
	v = (U32)Fill_CurMapVMin;
	if (Fill_Patch == 1) {
		Fill_Patch = 0;
		patch_Filler_TextureZFlatZBuf_PtrZBuffer = PtrZBuffer;
		patch_Filler_TextureZFlatZBuf_PtrZBuffer1 = PtrZBuffer;
		patch_Filler_TextureZFlatZBuf_PtrZBuffer2 = PtrZBuffer;
		patch_Filler_TextureZFlatZBuf_PtrLog = Log;
		patch_Filler_TextureZFlatZBuf_PtrMap = PtrMap;
		patch_Filler_TextureZFlatZBuf_IntZBuf = (U32)Fill_ZBuf_XSlope >> 8;
		patch_Filler_TextureZFlatZBuf_IntZBuf2 = (U32)Fill_ZBuf_XSlope >> 8;
		patch_Filler_TextureZFlatZBuf_DecZBuf = (U32)Fill_ZBuf_XSlope << 24;
		patch_Filler_TextureZFlatZBuf_DecZBuf2 = (U32)Fill_ZBuf_XSlope << 24;
		patch_Filler_TextureZFlatZBuf_RepMask = (U32)RepMask;
		patch_Filler_TextureZFlatZBuf_RepMask2 = (U32)RepMask;
		Fill_CurZBuf = Fill_CurZBufMin;
		patch_Filler_TextureZFlatZBuf_PtrCLUT = (U8*)Fill_Color;
		goto enter;
	}
	do {
		line += patch_Fill_VLTextureZ9;
		xmin += (U32)Fill_LeftSlope;
		xmax += (U32)Fill_RightSlope;
		u += (U32)Fill_MapU_LeftSlope;
		v += (U32)Fill_MapV_LeftSlope;
		Fill_CurWMin = (S32)((U32)Fill_CurWMin + (U32)Fill_W_LeftSlope);
		Fill_CurZBufMin = (S32)((U32)Fill_CurZBufMin + (U32)Fill_ZBuf_LeftSlope);
		Fill_CurZBuf = Fill_CurZBufMin;
	enter:
		w = (S32)(xmax >> 16) - (S32)(xmin >> 16);
		if (w <= 0)
			continue;
		off = logoff(line + (xmin >> 16));
		lineinit(u, v, xmin, (U32)w, &ws);
		for (;;) {
			uv = section((U32)w, &ws, &inc);
			t = texel(uv) & (U32)RepMask;
			zf = (U32)Fill_CurZBuf << 24;
			zi = (U32)Fill_CurZBuf >> 8;
			k = w < PERSP_VALUE ? (U32)w : PERSP_VALUE;
			zb = patch_Filler_TextureZFlatZBuf_PtrZBuffer;
			do {
				if (zb[off] >= (U16)zi) {
					c = patch_Filler_TextureZFlatZBuf_PtrMap[t];
					uv += inc;
					patch_Filler_TextureZFlatZBuf_PtrZBuffer1[off] = (U16)zi;
					patch_Filler_TextureZFlatZBuf_PtrLog[off] = patch_Filler_TextureZFlatZBuf_PtrCLUT[c];
					off++;
					zstep(&zi, &zf, patch_Filler_TextureZFlatZBuf_IntZBuf, patch_Filler_TextureZFlatZBuf_DecZBuf);
					t = texel(uv) & patch_Filler_TextureZFlatZBuf_RepMask;
					zb = patch_Filler_TextureZFlatZBuf_PtrZBuffer;
				} else {
					uv += inc;
					off++;
					zstep(&zi, &zf, patch_Filler_TextureZFlatZBuf_IntZBuf2, patch_Filler_TextureZFlatZBuf_DecZBuf2);
					t = texel(uv) & patch_Filler_TextureZFlatZBuf_RepMask2;
					zb = patch_Filler_TextureZFlatZBuf_PtrZBuffer2;
				}
			} while (--k != 0);
			if (w <= PERSP_VALUE)
				break;
			Fill_CurZBuf = (S32)(zf >> 24 | zi << 8);
			nextsection();
			w -= PERSP_VALUE;
		}
	} while (--n != 0);
	Fill_CurXMin = xmin;
	Fill_CurXMax = xmax;
	Fill_CurOffLine = line;
	Fill_CurMapUMin = (S32)u;
	Fill_CurMapVMin = (S32)v;
}

/*
 * Filler_TextureZFlatChromaKeyZBuf is polytexz.asm
 * Filler_TextureZFlatChromaKeyZBuf: Filler_TextureZFlatZBuf in one
 * loop, the texels 0 left out.
 */
void
Filler_TextureZFlatChromaKeyZBuf(U32 nblines, U32 xmin, U32 xmax)
{
	Wstack ws;
	U8 *line;
	U32 n, u, v, uv, inc, t, off, zi, zf, k;
	S32 w;
	U8 c;

	n = nblines + 1;
	Fill_CurY = (S32)((U32)Fill_CurY + n);
	line = Fill_CurOffLine;
	u = (U32)Fill_CurMapUMin;
	v = (U32)Fill_CurMapVMin;
	if (Fill_Patch == 1) {
		Fill_Patch = 0;
		patch_Filler_TextureZFlatChromaKeyZBuf_PtrZBuffer = PtrZBuffer;
		patch_Filler_TextureZFlatChromaKeyZBuf_PtrZBuffer1 = PtrZBuffer;
		patch_Filler_TextureZFlatChromaKeyZBuf_PtrLog = Log;
		patch_Filler_TextureZFlatChromaKeyZBuf_PtrMap = PtrMap;
		patch_Filler_TextureZFlatChromaKeyZBuf_IntZBuf = (U32)Fill_ZBuf_XSlope >> 8;
		patch_Filler_TextureZFlatChromaKeyZBuf_DecZBuf = (U32)Fill_ZBuf_XSlope << 24;
		patch_Filler_TextureZFlatChromaKeyZBuf_RepMask = (U32)RepMask;
		Fill_CurZBuf = Fill_CurZBufMin;
		patch_Filler_TextureZFlatChromaKeyZBuf_PtrCLUT = (U8*)Fill_Color;
		goto enter;
	}
	do {
		line += patch_Fill_VLTextureZ10;
		xmin += (U32)Fill_LeftSlope;
		xmax += (U32)Fill_RightSlope;
		u += (U32)Fill_MapU_LeftSlope;
		v += (U32)Fill_MapV_LeftSlope;
		Fill_CurWMin = (S32)((U32)Fill_CurWMin + (U32)Fill_W_LeftSlope);
		Fill_CurZBufMin = (S32)((U32)Fill_CurZBufMin + (U32)Fill_ZBuf_LeftSlope);
		Fill_CurZBuf = Fill_CurZBufMin;
	enter:
		w = (S32)(xmax >> 16) - (S32)(xmin >> 16);
		if (w <= 0)
			continue;
		off = logoff(line + (xmin >> 16));
		lineinit(u, v, xmin, (U32)w, &ws);
		for (;;) {
			uv = section((U32)w, &ws, &inc);
			t = texel(uv) & (U32)RepMask;
			zf = (U32)Fill_CurZBuf << 24;
			zi = (U32)Fill_CurZBuf >> 8;
			k = w < PERSP_VALUE ? (U32)w : PERSP_VALUE;
			do {
				c = patch_Filler_TextureZFlatChromaKeyZBuf_PtrMap[t];
				uv += inc;
				if (c != 0 && patch_Filler_TextureZFlatChromaKeyZBuf_PtrZBuffer[off] >= (U16)zi) {
					patch_Filler_TextureZFlatChromaKeyZBuf_PtrZBuffer1[off] = (U16)zi;
					patch_Filler_TextureZFlatChromaKeyZBuf_PtrLog[off] = patch_Filler_TextureZFlatChromaKeyZBuf_PtrCLUT[c];
				}
				off++;
				zstep(&zi, &zf, patch_Filler_TextureZFlatChromaKeyZBuf_IntZBuf, patch_Filler_TextureZFlatChromaKeyZBuf_DecZBuf);
				t = texel(uv) & patch_Filler_TextureZFlatChromaKeyZBuf_RepMask;
			} while (--k != 0);
			if (w <= PERSP_VALUE)
				break;
			Fill_CurZBuf = (S32)(zf >> 24 | zi << 8);
			nextsection();
			w -= PERSP_VALUE;
		}
	} while (--n != 0);
	Fill_CurXMin = xmin;
	Fill_CurXMax = xmax;
	Fill_CurOffLine = line;
	Fill_CurMapUMin = (S32)u;
	Fill_CurMapVMin = (S32)v;
}

/*
 * Filler_TextureZFogZBuf is polytexz.asm Filler_TextureZFogZBuf:
 * Filler_TextureZFlatZBuf's loops, the texels through
 * Fill_Logical_Palette.
 */
void
Filler_TextureZFogZBuf(U32 nblines, U32 xmin, U32 xmax)
{
	Wstack ws;
	U8 *line;
	U16 *zb;
	U32 n, u, v, uv, inc, t, off, zi, zf, k;
	S32 w;
	U8 c;

	n = nblines + 1;
	Fill_CurY = (S32)((U32)Fill_CurY + n);
	line = Fill_CurOffLine;
	u = (U32)Fill_CurMapUMin;
	v = (U32)Fill_CurMapVMin;
	if (Fill_Patch == 1) {
		Fill_Patch = 0;
		patch_Filler_TextureZFogZBuf_PtrZBuffer = PtrZBuffer;
		patch_Filler_TextureZFogZBuf_PtrZBuffer1 = PtrZBuffer;
		patch_Filler_TextureZFogZBuf_PtrZBuffer2 = PtrZBuffer;
		patch_Filler_TextureZFogZBuf_PtrLog = Log;
		patch_Filler_TextureZFogZBuf_PtrMap = PtrMap;
		patch_Filler_TextureZFogZBuf_IntZBuf = (U32)Fill_ZBuf_XSlope >> 8;
		patch_Filler_TextureZFogZBuf_IntZBuf2 = (U32)Fill_ZBuf_XSlope >> 8;
		patch_Filler_TextureZFogZBuf_DecZBuf = (U32)Fill_ZBuf_XSlope << 24;
		patch_Filler_TextureZFogZBuf_DecZBuf2 = (U32)Fill_ZBuf_XSlope << 24;
		patch_Filler_TextureZFogZBuf_RepMask = (U32)RepMask;
		patch_Filler_TextureZFogZBuf_RepMask2 = (U32)RepMask;
		Fill_CurZBuf = Fill_CurZBufMin;
		goto enter;
	}
	do {
		line += patch_Fill_VLTextureZ11;
		xmin += (U32)Fill_LeftSlope;
		xmax += (U32)Fill_RightSlope;
		u += (U32)Fill_MapU_LeftSlope;
		v += (U32)Fill_MapV_LeftSlope;
		Fill_CurWMin = (S32)((U32)Fill_CurWMin + (U32)Fill_W_LeftSlope);
		Fill_CurZBufMin = (S32)((U32)Fill_CurZBufMin + (U32)Fill_ZBuf_LeftSlope);
		Fill_CurZBuf = Fill_CurZBufMin;
	enter:
		w = (S32)(xmax >> 16) - (S32)(xmin >> 16);
		if (w <= 0)
			continue;
		off = logoff(line + (xmin >> 16));
		lineinit(u, v, xmin, (U32)w, &ws);
		for (;;) {
			uv = section((U32)w, &ws, &inc);
			t = texel(uv) & (U32)RepMask;
			zf = (U32)Fill_CurZBuf << 24;
			zi = (U32)Fill_CurZBuf >> 8;
			k = w < PERSP_VALUE ? (U32)w : PERSP_VALUE;
			zb = patch_Filler_TextureZFogZBuf_PtrZBuffer;
			do {
				if (zb[off] >= (U16)zi) {
					c = patch_Filler_TextureZFogZBuf_PtrMap[t];
					uv += inc;
					patch_Filler_TextureZFogZBuf_PtrZBuffer1[off] = (U16)zi;
					patch_Filler_TextureZFogZBuf_PtrLog[off] = Fill_Logical_Palette[c];
					off++;
					zstep(&zi, &zf, patch_Filler_TextureZFogZBuf_IntZBuf, patch_Filler_TextureZFogZBuf_DecZBuf);
					t = texel(uv) & patch_Filler_TextureZFogZBuf_RepMask;
					zb = patch_Filler_TextureZFogZBuf_PtrZBuffer;
				} else {
					uv += inc;
					off++;
					zstep(&zi, &zf, patch_Filler_TextureZFogZBuf_IntZBuf2, patch_Filler_TextureZFogZBuf_DecZBuf2);
					t = texel(uv) & patch_Filler_TextureZFogZBuf_RepMask2;
					zb = patch_Filler_TextureZFogZBuf_PtrZBuffer2;
				}
			} while (--k != 0);
			if (w <= PERSP_VALUE)
				break;
			Fill_CurZBuf = (S32)(zf >> 24 | zi << 8);
			nextsection();
			w -= PERSP_VALUE;
		}
	} while (--n != 0);
	Fill_CurXMin = xmin;
	Fill_CurXMax = xmax;
	Fill_CurOffLine = line;
	Fill_CurMapUMin = (S32)u;
	Fill_CurMapVMin = (S32)v;
}

/*
 * Filler_TextureZChromaKeyFogZBuf is polytexz.asm
 * Filler_TextureZChromaKeyFogZBuf: Filler_TextureZFogZBuf in one loop,
 * the texels 0 left out.
 */
void
Filler_TextureZChromaKeyFogZBuf(U32 nblines, U32 xmin, U32 xmax)
{
	Wstack ws;
	U8 *line;
	U32 n, u, v, uv, inc, t, off, zi, zf, k;
	S32 w;
	U8 c;

	n = nblines + 1;
	Fill_CurY = (S32)((U32)Fill_CurY + n);
	line = Fill_CurOffLine;
	u = (U32)Fill_CurMapUMin;
	v = (U32)Fill_CurMapVMin;
	if (Fill_Patch == 1) {
		Fill_Patch = 0;
		patch_Filler_TextureZChromaKeyFogZBuf_PtrZBuffer = PtrZBuffer;
		patch_Filler_TextureZChromaKeyFogZBuf_PtrZBuffer1 = PtrZBuffer;
		patch_Filler_TextureZChromaKeyFogZBuf_PtrLog = Log;
		patch_Filler_TextureZChromaKeyFogZBuf_PtrMap = PtrMap;
		patch_Filler_TextureZChromaKeyFogZBuf_IntZBuf = (U32)Fill_ZBuf_XSlope >> 8;
		patch_Filler_TextureZChromaKeyFogZBuf_DecZBuf = (U32)Fill_ZBuf_XSlope << 24;
		patch_Filler_TextureZChromaKeyFogZBuf_RepMask = (U32)RepMask;
		Fill_CurZBuf = Fill_CurZBufMin;
		goto enter;
	}
	do {
		line += patch_Fill_VLTextureZ12;
		xmin += (U32)Fill_LeftSlope;
		xmax += (U32)Fill_RightSlope;
		u += (U32)Fill_MapU_LeftSlope;
		v += (U32)Fill_MapV_LeftSlope;
		Fill_CurWMin = (S32)((U32)Fill_CurWMin + (U32)Fill_W_LeftSlope);
		Fill_CurZBufMin = (S32)((U32)Fill_CurZBufMin + (U32)Fill_ZBuf_LeftSlope);
		Fill_CurZBuf = Fill_CurZBufMin;
	enter:
		w = (S32)(xmax >> 16) - (S32)(xmin >> 16);
		if (w <= 0)
			continue;
		off = logoff(line + (xmin >> 16));
		lineinit(u, v, xmin, (U32)w, &ws);
		for (;;) {
			uv = section((U32)w, &ws, &inc);
			t = texel(uv) & (U32)RepMask;
			zf = (U32)Fill_CurZBuf << 24;
			zi = (U32)Fill_CurZBuf >> 8;
			k = w < PERSP_VALUE ? (U32)w : PERSP_VALUE;
			do {
				c = patch_Filler_TextureZChromaKeyFogZBuf_PtrMap[t];
				uv += inc;
				if (c != 0 && patch_Filler_TextureZChromaKeyFogZBuf_PtrZBuffer[off] >= (U16)zi) {
					patch_Filler_TextureZChromaKeyFogZBuf_PtrZBuffer1[off] = (U16)zi;
					patch_Filler_TextureZChromaKeyFogZBuf_PtrLog[off] = Fill_Logical_Palette[c];
				}
				off++;
				zstep(&zi, &zf, patch_Filler_TextureZChromaKeyFogZBuf_IntZBuf, patch_Filler_TextureZChromaKeyFogZBuf_DecZBuf);
				t = texel(uv) & patch_Filler_TextureZChromaKeyFogZBuf_RepMask;
			} while (--k != 0);
			if (w <= PERSP_VALUE)
				break;
			Fill_CurZBuf = (S32)(zf >> 24 | zi << 8);
			nextsection();
			w -= PERSP_VALUE;
		}
	} while (--n != 0);
	Fill_CurXMin = xmin;
	Fill_CurXMax = xmax;
	Fill_CurOffLine = line;
	Fill_CurMapUMin = (S32)u;
	Fill_CurMapVMin = (S32)v;
}

/*
 * Filler_TextureZNZW is polytexz.asm Filler_TextureZNZW:
 * Filler_TextureZZBuf, the Z buffer read alone.
 */
void
Filler_TextureZNZW(U32 nblines, U32 xmin, U32 xmax)
{
	Wstack ws;
	U8 *line;
	U32 n, u, v, uv, inc, t, off, zi, zf, k;
	S32 w;

	n = nblines + 1;
	Fill_CurY = (S32)((U32)Fill_CurY + n);
	line = Fill_CurOffLine;
	u = (U32)Fill_CurMapUMin;
	v = (U32)Fill_CurMapVMin;
	if (Fill_Patch == 1) {
		Fill_Patch = 0;
		patch_Filler_TextureZNZW_PtrZBuffer = PtrZBuffer;
		patch_Filler_TextureZNZW_PtrLog = Log;
		patch_Filler_TextureZNZW_PtrMap = PtrMap;
		patch_Filler_TextureZNZW_IntZBuf = (U32)Fill_ZBuf_XSlope >> 8;
		patch_Filler_TextureZNZW_DecZBuf = (U32)Fill_ZBuf_XSlope << 24;
		patch_Filler_TextureZNZW_RepMask = (U32)RepMask;
		Fill_CurZBuf = Fill_CurZBufMin;
		goto enter;
	}
	do {
		line += patch_Fill_VLTextureZ13;
		xmin += (U32)Fill_LeftSlope;
		xmax += (U32)Fill_RightSlope;
		u += (U32)Fill_MapU_LeftSlope;
		v += (U32)Fill_MapV_LeftSlope;
		Fill_CurWMin = (S32)((U32)Fill_CurWMin + (U32)Fill_W_LeftSlope);
		Fill_CurZBufMin = (S32)((U32)Fill_CurZBufMin + (U32)Fill_ZBuf_LeftSlope);
		Fill_CurZBuf = Fill_CurZBufMin;
	enter:
		w = (S32)(xmax >> 16) - (S32)(xmin >> 16);
		if (w <= 0)
			continue;
		off = logoff(line + (xmin >> 16));
		lineinit(u, v, xmin, (U32)w, &ws);
		for (;;) {
			uv = section((U32)w, &ws, &inc);
			t = texel(uv) & (U32)RepMask;
			zf = (U32)Fill_CurZBuf << 24;
			zi = (U32)Fill_CurZBuf >> 8;
			k = w < PERSP_VALUE ? (U32)w : PERSP_VALUE;
			do {
				if (patch_Filler_TextureZNZW_PtrZBuffer[off] >= (U16)zi)
					patch_Filler_TextureZNZW_PtrLog[off] = patch_Filler_TextureZNZW_PtrMap[t];
				uv += inc;
				off++;
				zstep(&zi, &zf, patch_Filler_TextureZNZW_IntZBuf, patch_Filler_TextureZNZW_DecZBuf);
				t = texel(uv) & patch_Filler_TextureZNZW_RepMask;
			} while (--k != 0);
			if (w <= PERSP_VALUE)
				break;
			Fill_CurZBuf = (S32)(zf >> 24 | zi << 8);
			nextsection();
			w -= PERSP_VALUE;
		}
	} while (--n != 0);
	Fill_CurXMin = xmin;
	Fill_CurXMax = xmax;
	Fill_CurOffLine = line;
	Fill_CurMapUMin = (S32)u;
	Fill_CurMapVMin = (S32)v;
}

/*
 * Filler_TextureZChromaKeyNZW is polytexz.asm
 * Filler_TextureZChromaKeyNZW: Filler_TextureZChromaKeyZBuf, the Z
 * buffer read alone.
 */
void
Filler_TextureZChromaKeyNZW(U32 nblines, U32 xmin, U32 xmax)
{
	Wstack ws;
	U8 *line;
	U32 n, u, v, uv, inc, t, off, zi, zf, k;
	S32 w;
	U8 c;

	n = nblines + 1;
	Fill_CurY = (S32)((U32)Fill_CurY + n);
	line = Fill_CurOffLine;
	u = (U32)Fill_CurMapUMin;
	v = (U32)Fill_CurMapVMin;
	if (Fill_Patch == 1) {
		Fill_Patch = 0;
		patch_Filler_TextureZChromaKeyNZW_PtrZBuffer = PtrZBuffer;
		patch_Filler_TextureZChromaKeyNZW_PtrLog = Log;
		patch_Filler_TextureZChromaKeyNZW_PtrMap = PtrMap;
		patch_Filler_TextureZChromaKeyNZW_IntZBuf = (U32)Fill_ZBuf_XSlope >> 8;
		patch_Filler_TextureZChromaKeyNZW_DecZBuf = (U32)Fill_ZBuf_XSlope << 24;
		patch_Filler_TextureZChromaKeyNZW_RepMask = (U32)RepMask;
		Fill_CurZBuf = Fill_CurZBufMin;
		goto enter;
	}
	do {
		line += patch_Fill_VLTextureZ14;
		xmin += (U32)Fill_LeftSlope;
		xmax += (U32)Fill_RightSlope;
		u += (U32)Fill_MapU_LeftSlope;
		v += (U32)Fill_MapV_LeftSlope;
		Fill_CurWMin = (S32)((U32)Fill_CurWMin + (U32)Fill_W_LeftSlope);
		Fill_CurZBufMin = (S32)((U32)Fill_CurZBufMin + (U32)Fill_ZBuf_LeftSlope);
		Fill_CurZBuf = Fill_CurZBufMin;
	enter:
		w = (S32)(xmax >> 16) - (S32)(xmin >> 16);
		if (w <= 0)
			continue;
		off = logoff(line + (xmin >> 16));
		lineinit(u, v, xmin, (U32)w, &ws);
		for (;;) {
			uv = section((U32)w, &ws, &inc);
			t = texel(uv) & (U32)RepMask;
			zf = (U32)Fill_CurZBuf << 24;
			zi = (U32)Fill_CurZBuf >> 8;
			k = w < PERSP_VALUE ? (U32)w : PERSP_VALUE;
			do {
				c = patch_Filler_TextureZChromaKeyNZW_PtrMap[t];
				if (c != 0 && patch_Filler_TextureZChromaKeyNZW_PtrZBuffer[off] >= (U16)zi)
					patch_Filler_TextureZChromaKeyNZW_PtrLog[off] = c;
				uv += inc;
				off++;
				zstep(&zi, &zf, patch_Filler_TextureZChromaKeyNZW_IntZBuf, patch_Filler_TextureZChromaKeyNZW_DecZBuf);
				t = texel(uv) & patch_Filler_TextureZChromaKeyNZW_RepMask;
			} while (--k != 0);
			if (w <= PERSP_VALUE)
				break;
			Fill_CurZBuf = (S32)(zf >> 24 | zi << 8);
			nextsection();
			w -= PERSP_VALUE;
		}
	} while (--n != 0);
	Fill_CurXMin = xmin;
	Fill_CurXMax = xmax;
	Fill_CurOffLine = line;
	Fill_CurMapUMin = (S32)u;
	Fill_CurMapVMin = (S32)v;
}

/*
 * Filler_TextureZFlatNZW is polytexz.asm Filler_TextureZFlatNZW:
 * Filler_TextureZFlatZBuf, the Z buffer read alone.
 */
void
Filler_TextureZFlatNZW(U32 nblines, U32 xmin, U32 xmax)
{
	Wstack ws;
	U8 *line;
	U16 *zb;
	U32 n, u, v, uv, inc, t, off, zi, zf, k;
	S32 w;
	U8 c;

	n = nblines + 1;
	Fill_CurY = (S32)((U32)Fill_CurY + n);
	line = Fill_CurOffLine;
	u = (U32)Fill_CurMapUMin;
	v = (U32)Fill_CurMapVMin;
	if (Fill_Patch == 1) {
		Fill_Patch = 0;
		patch_Filler_TextureZFlatNZW_PtrZBuffer = PtrZBuffer;
		patch_Filler_TextureZFlatNZW_PtrZBuffer2 = PtrZBuffer;
		patch_Filler_TextureZFlatNZW_PtrLog = Log;
		patch_Filler_TextureZFlatNZW_PtrMap = PtrMap;
		patch_Filler_TextureZFlatNZW_IntZBuf = (U32)Fill_ZBuf_XSlope >> 8;
		patch_Filler_TextureZFlatNZW_IntZBuf2 = (U32)Fill_ZBuf_XSlope >> 8;
		patch_Filler_TextureZFlatNZW_DecZBuf = (U32)Fill_ZBuf_XSlope << 24;
		patch_Filler_TextureZFlatNZW_DecZBuf2 = (U32)Fill_ZBuf_XSlope << 24;
		patch_Filler_TextureZFlatNZW_RepMask = (U32)RepMask;
		patch_Filler_TextureZFlatNZW_RepMask2 = (U32)RepMask;
		Fill_CurZBuf = Fill_CurZBufMin;
		patch_Filler_TextureZFlatNZW_PtrCLUT = (U8*)Fill_Color;
		goto enter;
	}
	do {
		line += patch_Fill_VLTextureZ15;
		xmin += (U32)Fill_LeftSlope;
		xmax += (U32)Fill_RightSlope;
		u += (U32)Fill_MapU_LeftSlope;
		v += (U32)Fill_MapV_LeftSlope;
		Fill_CurWMin = (S32)((U32)Fill_CurWMin + (U32)Fill_W_LeftSlope);
		Fill_CurZBufMin = (S32)((U32)Fill_CurZBufMin + (U32)Fill_ZBuf_LeftSlope);
		Fill_CurZBuf = Fill_CurZBufMin;
	enter:
		w = (S32)(xmax >> 16) - (S32)(xmin >> 16);
		if (w <= 0)
			continue;
		off = logoff(line + (xmin >> 16));
		lineinit(u, v, xmin, (U32)w, &ws);
		for (;;) {
			uv = section((U32)w, &ws, &inc);
			t = texel(uv) & (U32)RepMask;
			zf = (U32)Fill_CurZBuf << 24;
			zi = (U32)Fill_CurZBuf >> 8;
			k = w < PERSP_VALUE ? (U32)w : PERSP_VALUE;
			zb = patch_Filler_TextureZFlatNZW_PtrZBuffer;
			do {
				if (zb[off] >= (U16)zi) {
					c = patch_Filler_TextureZFlatNZW_PtrMap[t];
					uv += inc;
					patch_Filler_TextureZFlatNZW_PtrLog[off] = patch_Filler_TextureZFlatNZW_PtrCLUT[c];
					off++;
					zstep(&zi, &zf, patch_Filler_TextureZFlatNZW_IntZBuf, patch_Filler_TextureZFlatNZW_DecZBuf);
					t = texel(uv) & patch_Filler_TextureZFlatNZW_RepMask;
					zb = patch_Filler_TextureZFlatNZW_PtrZBuffer;
				} else {
					uv += inc;
					off++;
					zstep(&zi, &zf, patch_Filler_TextureZFlatNZW_IntZBuf2, patch_Filler_TextureZFlatNZW_DecZBuf2);
					t = texel(uv) & patch_Filler_TextureZFlatNZW_RepMask2;
					zb = patch_Filler_TextureZFlatNZW_PtrZBuffer2;
				}
			} while (--k != 0);
			if (w <= PERSP_VALUE)
				break;
			Fill_CurZBuf = (S32)(zf >> 24 | zi << 8);
			nextsection();
			w -= PERSP_VALUE;
		}
	} while (--n != 0);
	Fill_CurXMin = xmin;
	Fill_CurXMax = xmax;
	Fill_CurOffLine = line;
	Fill_CurMapUMin = (S32)u;
	Fill_CurMapVMin = (S32)v;
}

/*
 * Filler_TextureZFlatChromaKeyNZW is polytexz.asm
 * Filler_TextureZFlatChromaKeyNZW: Filler_TextureZFlatChromaKeyZBuf,
 * the Z buffer read alone.
 */
void
Filler_TextureZFlatChromaKeyNZW(U32 nblines, U32 xmin, U32 xmax)
{
	Wstack ws;
	U8 *line;
	U32 n, u, v, uv, inc, t, off, zi, zf, k;
	S32 w;
	U8 c;

	n = nblines + 1;
	Fill_CurY = (S32)((U32)Fill_CurY + n);
	line = Fill_CurOffLine;
	u = (U32)Fill_CurMapUMin;
	v = (U32)Fill_CurMapVMin;
	if (Fill_Patch == 1) {
		Fill_Patch = 0;
		patch_Filler_TextureZFlatChromaKeyNZW_PtrZBuffer = PtrZBuffer;
		patch_Filler_TextureZFlatChromaKeyNZW_PtrLog = Log;
		patch_Filler_TextureZFlatChromaKeyNZW_PtrMap = PtrMap;
		patch_Filler_TextureZFlatChromaKeyNZW_IntZBuf = (U32)Fill_ZBuf_XSlope >> 8;
		patch_Filler_TextureZFlatChromaKeyNZW_DecZBuf = (U32)Fill_ZBuf_XSlope << 24;
		patch_Filler_TextureZFlatChromaKeyNZW_RepMask = (U32)RepMask;
		Fill_CurZBuf = Fill_CurZBufMin;
		patch_Filler_TextureZFlatChromaKeyNZW_PtrCLUT = (U8*)Fill_Color;
		goto enter;
	}
	do {
		line += patch_Fill_VLTextureZ16;
		xmin += (U32)Fill_LeftSlope;
		xmax += (U32)Fill_RightSlope;
		u += (U32)Fill_MapU_LeftSlope;
		v += (U32)Fill_MapV_LeftSlope;
		Fill_CurWMin = (S32)((U32)Fill_CurWMin + (U32)Fill_W_LeftSlope);
		Fill_CurZBufMin = (S32)((U32)Fill_CurZBufMin + (U32)Fill_ZBuf_LeftSlope);
		Fill_CurZBuf = Fill_CurZBufMin;
	enter:
		w = (S32)(xmax >> 16) - (S32)(xmin >> 16);
		if (w <= 0)
			continue;
		off = logoff(line + (xmin >> 16));
		lineinit(u, v, xmin, (U32)w, &ws);
		for (;;) {
			uv = section((U32)w, &ws, &inc);
			t = texel(uv) & (U32)RepMask;
			zf = (U32)Fill_CurZBuf << 24;
			zi = (U32)Fill_CurZBuf >> 8;
			k = w < PERSP_VALUE ? (U32)w : PERSP_VALUE;
			do {
				c = patch_Filler_TextureZFlatChromaKeyNZW_PtrMap[t];
				uv += inc;
				if (c != 0 && patch_Filler_TextureZFlatChromaKeyNZW_PtrZBuffer[off] >= (U16)zi)
					patch_Filler_TextureZFlatChromaKeyNZW_PtrLog[off] = patch_Filler_TextureZFlatChromaKeyNZW_PtrCLUT[c];
				off++;
				zstep(&zi, &zf, patch_Filler_TextureZFlatChromaKeyNZW_IntZBuf, patch_Filler_TextureZFlatChromaKeyNZW_DecZBuf);
				t = texel(uv) & patch_Filler_TextureZFlatChromaKeyNZW_RepMask;
			} while (--k != 0);
			if (w <= PERSP_VALUE)
				break;
			Fill_CurZBuf = (S32)(zf >> 24 | zi << 8);
			nextsection();
			w -= PERSP_VALUE;
		}
	} while (--n != 0);
	Fill_CurXMin = xmin;
	Fill_CurXMax = xmax;
	Fill_CurOffLine = line;
	Fill_CurMapUMin = (S32)u;
	Fill_CurMapVMin = (S32)v;
}

/*
 * Filler_TextureZFogNZW is polytexz.asm Filler_TextureZFogNZW:
 * Filler_TextureZFogZBuf, the Z buffer read alone.
 */
void
Filler_TextureZFogNZW(U32 nblines, U32 xmin, U32 xmax)
{
	Wstack ws;
	U8 *line;
	U16 *zb;
	U32 n, u, v, uv, inc, t, off, zi, zf, k;
	S32 w;
	U8 c;

	n = nblines + 1;
	Fill_CurY = (S32)((U32)Fill_CurY + n);
	line = Fill_CurOffLine;
	u = (U32)Fill_CurMapUMin;
	v = (U32)Fill_CurMapVMin;
	if (Fill_Patch == 1) {
		Fill_Patch = 0;
		patch_Filler_TextureZFogNZW_PtrZBuffer = PtrZBuffer;
		patch_Filler_TextureZFogNZW_PtrZBuffer2 = PtrZBuffer;
		patch_Filler_TextureZFogNZW_PtrLog = Log;
		patch_Filler_TextureZFogNZW_PtrMap = PtrMap;
		patch_Filler_TextureZFogNZW_IntZBuf = (U32)Fill_ZBuf_XSlope >> 8;
		patch_Filler_TextureZFogNZW_IntZBuf2 = (U32)Fill_ZBuf_XSlope >> 8;
		patch_Filler_TextureZFogNZW_DecZBuf = (U32)Fill_ZBuf_XSlope << 24;
		patch_Filler_TextureZFogNZW_DecZBuf2 = (U32)Fill_ZBuf_XSlope << 24;
		patch_Filler_TextureZFogNZW_RepMask = (U32)RepMask;
		patch_Filler_TextureZFogNZW_RepMask2 = (U32)RepMask;
		Fill_CurZBuf = Fill_CurZBufMin;
		goto enter;
	}
	do {
		line += patch_Fill_VLTextureZ17;
		xmin += (U32)Fill_LeftSlope;
		xmax += (U32)Fill_RightSlope;
		u += (U32)Fill_MapU_LeftSlope;
		v += (U32)Fill_MapV_LeftSlope;
		Fill_CurWMin = (S32)((U32)Fill_CurWMin + (U32)Fill_W_LeftSlope);
		Fill_CurZBufMin = (S32)((U32)Fill_CurZBufMin + (U32)Fill_ZBuf_LeftSlope);
		Fill_CurZBuf = Fill_CurZBufMin;
	enter:
		w = (S32)(xmax >> 16) - (S32)(xmin >> 16);
		if (w <= 0)
			continue;
		off = logoff(line + (xmin >> 16));
		lineinit(u, v, xmin, (U32)w, &ws);
		for (;;) {
			uv = section((U32)w, &ws, &inc);
			t = texel(uv) & (U32)RepMask;
			zf = (U32)Fill_CurZBuf << 24;
			zi = (U32)Fill_CurZBuf >> 8;
			k = w < PERSP_VALUE ? (U32)w : PERSP_VALUE;
			zb = patch_Filler_TextureZFogNZW_PtrZBuffer;
			do {
				if (zb[off] >= (U16)zi) {
					c = patch_Filler_TextureZFogNZW_PtrMap[t];
					uv += inc;
					patch_Filler_TextureZFogNZW_PtrLog[off] = Fill_Logical_Palette[c];
					off++;
					zstep(&zi, &zf, patch_Filler_TextureZFogNZW_IntZBuf, patch_Filler_TextureZFogNZW_DecZBuf);
					t = texel(uv) & patch_Filler_TextureZFogNZW_RepMask;
					zb = patch_Filler_TextureZFogNZW_PtrZBuffer;
				} else {
					uv += inc;
					off++;
					zstep(&zi, &zf, patch_Filler_TextureZFogNZW_IntZBuf2, patch_Filler_TextureZFogNZW_DecZBuf2);
					t = texel(uv) & patch_Filler_TextureZFogNZW_RepMask2;
					zb = patch_Filler_TextureZFogNZW_PtrZBuffer2;
				}
			} while (--k != 0);
			if (w <= PERSP_VALUE)
				break;
			Fill_CurZBuf = (S32)(zf >> 24 | zi << 8);
			nextsection();
			w -= PERSP_VALUE;
		}
	} while (--n != 0);
	Fill_CurXMin = xmin;
	Fill_CurXMax = xmax;
	Fill_CurOffLine = line;
	Fill_CurMapUMin = (S32)u;
	Fill_CurMapVMin = (S32)v;
}

/*
 * Filler_TextureZChromaKeyFogNZW is polytexz.asm
 * Filler_TextureZChromaKeyFogNZW: Filler_TextureZChromaKeyFogZBuf, the
 * Z buffer read alone.
 */
void
Filler_TextureZChromaKeyFogNZW(U32 nblines, U32 xmin, U32 xmax)
{
	Wstack ws;
	U8 *line;
	U32 n, u, v, uv, inc, t, off, zi, zf, k;
	S32 w;
	U8 c;

	n = nblines + 1;
	Fill_CurY = (S32)((U32)Fill_CurY + n);
	line = Fill_CurOffLine;
	u = (U32)Fill_CurMapUMin;
	v = (U32)Fill_CurMapVMin;
	if (Fill_Patch == 1) {
		Fill_Patch = 0;
		patch_Filler_TextureZChromaKeyFogNZW_PtrZBuffer = PtrZBuffer;
		patch_Filler_TextureZChromaKeyFogNZW_PtrLog = Log;
		patch_Filler_TextureZChromaKeyFogNZW_PtrMap = PtrMap;
		patch_Filler_TextureZChromaKeyFogNZW_IntZBuf = (U32)Fill_ZBuf_XSlope >> 8;
		patch_Filler_TextureZChromaKeyFogNZW_DecZBuf = (U32)Fill_ZBuf_XSlope << 24;
		patch_Filler_TextureZChromaKeyFogNZW_RepMask = (U32)RepMask;
		Fill_CurZBuf = Fill_CurZBufMin;
		goto enter;
	}
	do {
		line += patch_Fill_VLTextureZ18;
		xmin += (U32)Fill_LeftSlope;
		xmax += (U32)Fill_RightSlope;
		u += (U32)Fill_MapU_LeftSlope;
		v += (U32)Fill_MapV_LeftSlope;
		Fill_CurWMin = (S32)((U32)Fill_CurWMin + (U32)Fill_W_LeftSlope);
		Fill_CurZBufMin = (S32)((U32)Fill_CurZBufMin + (U32)Fill_ZBuf_LeftSlope);
		Fill_CurZBuf = Fill_CurZBufMin;
	enter:
		w = (S32)(xmax >> 16) - (S32)(xmin >> 16);
		if (w <= 0)
			continue;
		off = logoff(line + (xmin >> 16));
		lineinit(u, v, xmin, (U32)w, &ws);
		for (;;) {
			uv = section((U32)w, &ws, &inc);
			t = texel(uv) & (U32)RepMask;
			zf = (U32)Fill_CurZBuf << 24;
			zi = (U32)Fill_CurZBuf >> 8;
			k = w < PERSP_VALUE ? (U32)w : PERSP_VALUE;
			do {
				c = patch_Filler_TextureZChromaKeyFogNZW_PtrMap[t];
				uv += inc;
				if (c != 0 && patch_Filler_TextureZChromaKeyFogNZW_PtrZBuffer[off] >= (U16)zi)
					patch_Filler_TextureZChromaKeyFogNZW_PtrLog[off] = Fill_Logical_Palette[c];
				off++;
				zstep(&zi, &zf, patch_Filler_TextureZChromaKeyFogNZW_IntZBuf, patch_Filler_TextureZChromaKeyFogNZW_DecZBuf);
				t = texel(uv) & patch_Filler_TextureZChromaKeyFogNZW_RepMask;
			} while (--k != 0);
			if (w <= PERSP_VALUE)
				break;
			Fill_CurZBuf = (S32)(zf >> 24 | zi << 8);
			nextsection();
			w -= PERSP_VALUE;
		}
	} while (--n != 0);
	Fill_CurXMin = xmin;
	Fill_CurXMax = xmax;
	Fill_CurOffLine = line;
	Fill_CurMapUMin = (S32)u;
	Fill_CurMapVMin = (S32)v;
}
