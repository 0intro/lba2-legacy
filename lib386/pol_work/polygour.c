#include <stdint.h>
#include <system/adeline.h>
#include <svga/logphys.h>
#include <polygon/poly.h>
#include <polygon/filler.h>
#include <polygon/fillstep.h>

/*
 * polygour.asm's fillers of light, Gouraud's and dithered: the color's
 * index 8.16 from Fill_CurGouraudMin, by Fill_Gouraud_LeftSlope down
 * and Fill_Gouraud_XSlope across. Their assembly first reads the bytes
 * of each long line, to load them into the cache, and the C leaves
 * those reads out.
 */

/* the lines' steps SetScreenPitch patches */
U32	patch_Fill_VLGouraud1 = SIZE_VIDEOLINE;
U32	patch_Fill_VLGouraud2 = SIZE_VIDEOLINE;
U32	patch_Fill_VLGouraud3 = SIZE_VIDEOLINE;
U32	patch_Fill_VLGouraud4 = SIZE_VIDEOLINE;
U32	patch_Fill_VLGouraud5 = SIZE_VIDEOLINE;
U32	patch_Fill_VLGouraud6 = SIZE_VIDEOLINE;
U32	patch_Fill_VLGouraud7 = SIZE_VIDEOLINE;
U32	patch_Fill_VLGouraud8 = SIZE_VIDEOLINE;
U32	patch_Fill_VLGouraud9 = SIZE_VIDEOLINE;
U32	patch_Fill_VLGouraud10 = SIZE_VIDEOLINE;
U32	patch_Fill_VLGouraud11 = SIZE_VIDEOLINE;
U32	patch_Fill_VLGouraud12 = SIZE_VIDEOLINE;
U32	patch_Fill_VLGouraud13 = SIZE_VIDEOLINE;
U32	patch_Fill_VLGouraud14 = SIZE_VIDEOLINE;
U32	patch_Fill_VLGouraud15 = SIZE_VIDEOLINE;
U32	patch_Fill_VLGouraud16 = SIZE_VIDEOLINE;
U32	patch_Fill_VLGouraud17 = SIZE_VIDEOLINE;
U32	patch_Fill_VLGouraud18 = SIZE_VIDEOLINE;

/*
 * The slopes, the CLUT, the Z buffer and the screen, which each
 * triangle's first filler patches in: the light's slope's fraction
 * (DecGour) or its 8.8 (AddGour), Z's slope's (DecZBuf, IntZBuf), both
 * in one long (DecZBuf_AddGour), the second pixel of a pair one on (_1).
 */
U32	patch_Filler_GouraudZBuf_DecGour = 0x12345678;
U32	patch_Filler_GouraudZBuf_DecZBuf = 0x12345678;
U32	patch_Filler_GouraudZBuf_IntZBuf = 0x12345678;
U16	*patch_Filler_GouraudZBuf_PtrZBuffer = (U16*)0x12345678;
U8	*patch_Filler_GouraudZBuf_PtrLog = (U8*)0x12345678;
U16	*patch_Filler_GouraudZBuf_PtrZBuffer1 = (U16*)0x12345678;

U32	patch_Filler_DitherZBuf_AddGour = 0x12345678;
U32	patch_Filler_DitherZBuf_AddGour1 = 0x12345678;
U32	patch_Filler_DitherZBuf_AddGour2 = 0x12345678;
U32	patch_Filler_DitherZBuf_AddGour3 = 0x12345678;
U16	*patch_Filler_DitherZBuf_PtrZBuffer = (U16*)0x12345678;
U16	*patch_Filler_DitherZBuf_PtrZBuffer1 = (U16*)0x12345678;
U16	*patch_Filler_DitherZBuf_PtrZBuffer2 = (U16*)0x12345678;
U16	*patch_Filler_DitherZBuf_PtrZBuffer3 = (U16*)0x12345678;
U16	*patch_Filler_DitherZBuf_PtrZBuffer4 = (U16*)0x12345678;
U16	*patch_Filler_DitherZBuf_PtrZBuffer5 = (U16*)0x12345678;
U8	*patch_Filler_DitherZBuf_PtrLog = (U8*)0x12345678;
U8	*patch_Filler_DitherZBuf_PtrLog2 = (U8*)0x12345678;
U8	*patch_Filler_DitherZBuf_PtrLog4 = (U8*)0x12345678;
U16	*patch_Filler_DitherZBuf_PtrZBuffer_1 = (U16*)0x12345678;
U16	*patch_Filler_DitherZBuf_PtrZBuffer1_1 = (U16*)0x12345678;
U16	*patch_Filler_DitherZBuf_PtrZBuffer2_1 = (U16*)0x12345678;
U16	*patch_Filler_DitherZBuf_PtrZBuffer3_1 = (U16*)0x12345678;
U8	*patch_Filler_DitherZBuf_PtrLog_1 = (U8*)0x12345678;
U8	*patch_Filler_DitherZBuf_PtrLog2_1 = (U8*)0x12345678;
U32	patch_Filler_DitherZBuf_IntZBuf = 0x12345678;
U32	patch_Filler_DitherZBuf_IntZBuf1 = 0x12345678;
U32	patch_Filler_DitherZBuf_IntZBuf2 = 0x12345678;
U32	patch_Filler_DitherZBuf_IntZBuf3 = 0x12345678;
U32	patch_Filler_DitherZBuf_DecZBuf = 0x12345678;
U32	patch_Filler_DitherZBuf_DecZBuf1 = 0x12345678;
U32	patch_Filler_DitherZBuf_DecZBuf2 = 0x12345678;
U32	patch_Filler_DitherZBuf_DecZBuf3 = 0x12345678;

U16	*patch_Filler_GouraudTableZBuf_PtrZBuffer = (U16*)0x12345678;
U16	*patch_Filler_GouraudTableZBuf_PtrZBuffer1 = (U16*)0x12345678;
U8	*patch_Filler_GouraudTableZBuf_PtrLog = (U8*)0x12345678;
U32	patch_Filler_GouraudTableZBuf_AddGour = 0x12345678;
U32	patch_Filler_GouraudTableZBuf_IntZBuf = 0x12345678;
U32	patch_Filler_GouraudTableZBuf_DecZBuf = 0x12345678;

U16	*patch_Filler_DitherTableZBuf_PtrZBuffer = (U16*)0x12345678;
U16	*patch_Filler_DitherTableZBuf_PtrZBuffer1 = (U16*)0x12345678;
U16	*patch_Filler_DitherTableZBuf_PtrZBuffer2 = (U16*)0x12345678;
U16	*patch_Filler_DitherTableZBuf_PtrZBuffer3 = (U16*)0x12345678;
U16	*patch_Filler_DitherTableZBuf_PtrZBuffer4 = (U16*)0x12345678;
U16	*patch_Filler_DitherTableZBuf_PtrZBuffer5 = (U16*)0x12345678;
U8	*patch_Filler_DitherTableZBuf_PtrLog = (U8*)0x12345678;
U16	*patch_Filler_DitherTableZBuf_PtrZBuffer_1 = (U16*)0x12345678;
U16	*patch_Filler_DitherTableZBuf_PtrZBuffer1_1 = (U16*)0x12345678;
U16	*patch_Filler_DitherTableZBuf_PtrZBuffer2_1 = (U16*)0x12345678;
U8	*patch_Filler_DitherTableZBuf_PtrLog2 = (U8*)0x12345678;
U8	*patch_Filler_DitherTableZBuf_PtrLog4 = (U8*)0x12345678;
U8	*patch_Filler_DitherTableZBuf_PtrLog_1 = (U8*)0x12345678;
U16	*patch_Filler_DitherTableZBuf_PtrZBuffer3_1 = (U16*)0x12345678;
U8	*patch_Filler_DitherTableZBuf_PtrLog2_1 = (U8*)0x12345678;
U32	patch_Filler_DitherTableZBuf_AddGour = 0x12345678;
U32	patch_Filler_DitherTableZBuf_AddGour1 = 0x12345678;
U32	patch_Filler_DitherTableZBuf_AddGour2 = 0x12345678;
U32	patch_Filler_DitherTableZBuf_AddGour3 = 0x12345678;
U32	patch_Filler_DitherTableZBuf_IntZBuf = 0x12345678;
U32	patch_Filler_DitherTableZBuf_IntZBuf1 = 0x12345678;
U32	patch_Filler_DitherTableZBuf_IntZBuf2 = 0x12345678;
U32	patch_Filler_DitherTableZBuf_IntZBuf3 = 0x12345678;
U32	patch_Filler_DitherTableZBuf_DecZBuf = 0x12345678;
U32	patch_Filler_DitherTableZBuf_DecZBuf1 = 0x12345678;
U32	patch_Filler_DitherTableZBuf_DecZBuf2 = 0x12345678;
U32	patch_Filler_DitherTableZBuf_DecZBuf3 = 0x12345678;
U8	*patch_Filler_DitherTableZBuf_PtrColor = (U8*)0x12345678;
U8	*patch_Filler_DitherTableZBuf_PtrColor1 = (U8*)0x12345678;
U8	*patch_Filler_DitherTableZBuf_PtrColor2 = (U8*)0x12345678;
U8	*patch_Filler_DitherTableZBuf_PtrColor3 = (U8*)0x12345678;
U8	*patch_Filler_DitherTableZBuf_PtrColor4 = (U8*)0x12345678;

U16	*patch_Filler_GouraudFogZBuf_PtrZBuffer = (U16*)0x12345678;
U16	*patch_Filler_GouraudFogZBuf_PtrZBuffer1 = (U16*)0x12345678;
U8	*patch_Filler_GouraudFogZBuf_PtrLog = (U8*)0x12345678;
U8	patch_Filler_GouraudFogZBuf_IntGour = 0x12;
U32	patch_Filler_GouraudFogZBuf_DecGour = 0x12345678;
U32	patch_Filler_GouraudFogZBuf_IntZBuf = 0x12345678;
U32	patch_Filler_GouraudFogZBuf_DecZBuf = 0x12345678;

U32	patch_Filler_DitherFogZBuf_DecZBuf_AddGour = 0x12345678;
U32	patch_Filler_DitherFogZBuf_DecZBuf_AddGour1 = 0x12345678;
U32	patch_Filler_DitherFogZBuf_DecZBuf_AddGour2 = 0x12345678;
U32	patch_Filler_DitherFogZBuf_DecZBuf_AddGour3 = 0x12345678;
U8	*patch_Filler_DitherFogZBuf_PtrLog = (U8*)0x12345678;
U8	*patch_Filler_DitherFogZBuf_PtrLog2 = (U8*)0x12345678;
U8	*patch_Filler_DitherFogZBuf_PtrLog4 = (U8*)0x12345678;
U8	*patch_Filler_DitherFogZBuf_PtrLog_1 = (U8*)0x12345678;
U8	*patch_Filler_DitherFogZBuf_PtrLog2_1 = (U8*)0x12345678;
U32	patch_Filler_DitherFogZBuf_IntZBuf = 0x12345678;
U32	patch_Filler_DitherFogZBuf_IntZBuf1 = 0x12345678;
U32	patch_Filler_DitherFogZBuf_IntZBuf2 = 0x12345678;
U32	patch_Filler_DitherFogZBuf_IntZBuf3 = 0x12345678;

U32	patch_Filler_GouraudNZW_DecGour = 0x12345678;
U32	patch_Filler_GouraudNZW_DecZBuf = 0x12345678;
U32	patch_Filler_GouraudNZW_IntZBuf = 0x12345678;
U16	*patch_Filler_GouraudNZW_PtrZBuffer = (U16*)0x12345678;
U8	*patch_Filler_GouraudNZW_PtrLog = (U8*)0x12345678;

U32	patch_Filler_DitherNZW_AddGour = 0x12345678;
U32	patch_Filler_DitherNZW_AddGour1 = 0x12345678;
U32	patch_Filler_DitherNZW_AddGour2 = 0x12345678;
U32	patch_Filler_DitherNZW_AddGour3 = 0x12345678;
U16	*patch_Filler_DitherNZW_PtrZBuffer = (U16*)0x12345678;
U16	*patch_Filler_DitherNZW_PtrZBuffer1 = (U16*)0x12345678;
U16	*patch_Filler_DitherNZW_PtrZBuffer2 = (U16*)0x12345678;
U16	*patch_Filler_DitherNZW_PtrZBuffer3 = (U16*)0x12345678;
U16	*patch_Filler_DitherNZW_PtrZBuffer4 = (U16*)0x12345678;
U8	*patch_Filler_DitherNZW_PtrLog = (U8*)0x12345678;
U8	*patch_Filler_DitherNZW_PtrLog2 = (U8*)0x12345678;
U8	*patch_Filler_DitherNZW_PtrLog4 = (U8*)0x12345678;
U8	*patch_Filler_DitherNZW_PtrLog_1 = (U8*)0x12345678;
U8	*patch_Filler_DitherNZW_PtrLog2_1 = (U8*)0x12345678;
U32	patch_Filler_DitherNZW_IntZBuf = 0x12345678;
U32	patch_Filler_DitherNZW_IntZBuf1 = 0x12345678;
U32	patch_Filler_DitherNZW_IntZBuf2 = 0x12345678;
U32	patch_Filler_DitherNZW_IntZBuf3 = 0x12345678;
U32	patch_Filler_DitherNZW_DecZBuf = 0x12345678;
U32	patch_Filler_DitherNZW_DecZBuf1 = 0x12345678;
U32	patch_Filler_DitherNZW_DecZBuf2 = 0x12345678;
U32	patch_Filler_DitherNZW_DecZBuf3 = 0x12345678;

U16	*patch_Filler_GouraudTableNZW_PtrZBuffer = (U16*)0x12345678;
U8	*patch_Filler_GouraudTableNZW_PtrLog = (U8*)0x12345678;
U32	patch_Filler_GouraudTableNZW_AddGour = 0x12345678;
U32	patch_Filler_GouraudTableNZW_IntZBuf = 0x12345678;
U32	patch_Filler_GouraudTableNZW_DecZBuf = 0x12345678;

U16	*patch_Filler_DitherTableNZW_PtrZBuffer = (U16*)0x12345678;
U16	*patch_Filler_DitherTableNZW_PtrZBuffer1 = (U16*)0x12345678;
U16	*patch_Filler_DitherTableNZW_PtrZBuffer2 = (U16*)0x12345678;
U16	*patch_Filler_DitherTableNZW_PtrZBuffer3 = (U16*)0x12345678;
U16	*patch_Filler_DitherTableNZW_PtrZBuffer4 = (U16*)0x12345678;
U8	*patch_Filler_DitherTableNZW_PtrLog = (U8*)0x12345678;
U8	*patch_Filler_DitherTableNZW_PtrLog2 = (U8*)0x12345678;
U8	*patch_Filler_DitherTableNZW_PtrLog4 = (U8*)0x12345678;
U8	*patch_Filler_DitherTableNZW_PtrLog_1 = (U8*)0x12345678;
U8	*patch_Filler_DitherTableNZW_PtrLog2_1 = (U8*)0x12345678;
U32	patch_Filler_DitherTableNZW_AddGour = 0x12345678;
U32	patch_Filler_DitherTableNZW_AddGour1 = 0x12345678;
U32	patch_Filler_DitherTableNZW_AddGour2 = 0x12345678;
U32	patch_Filler_DitherTableNZW_AddGour3 = 0x12345678;
U32	patch_Filler_DitherTableNZW_IntZBuf = 0x12345678;
U32	patch_Filler_DitherTableNZW_IntZBuf1 = 0x12345678;
U32	patch_Filler_DitherTableNZW_IntZBuf2 = 0x12345678;
U32	patch_Filler_DitherTableNZW_IntZBuf3 = 0x12345678;
U32	patch_Filler_DitherTableNZW_DecZBuf = 0x12345678;
U32	patch_Filler_DitherTableNZW_DecZBuf1 = 0x12345678;
U32	patch_Filler_DitherTableNZW_DecZBuf2 = 0x12345678;
U32	patch_Filler_DitherTableNZW_DecZBuf3 = 0x12345678;
U8	*patch_Filler_DitherTableNZW_PtrColor = (U8*)0x12345678;
U8	*patch_Filler_DitherTableNZW_PtrColor1 = (U8*)0x12345678;
U8	*patch_Filler_DitherTableNZW_PtrColor2 = (U8*)0x12345678;
U8	*patch_Filler_DitherTableNZW_PtrColor3 = (U8*)0x12345678;
U8	*patch_Filler_DitherTableNZW_PtrColor4 = (U8*)0x12345678;

U16	*patch_Filler_GouraudFogNZW_PtrZBuffer = (U16*)0x12345678;
U8	*patch_Filler_GouraudFogNZW_PtrLog = (U8*)0x12345678;
U8	patch_Filler_GouraudFogNZW_IntGour = 0x12;
U32	patch_Filler_GouraudFogNZW_DecGour = 0x12345678;
U32	patch_Filler_GouraudFogNZW_IntZBuf = 0x12345678;
U32	patch_Filler_GouraudFogNZW_DecZBuf = 0x12345678;

U32	patch_Filler_DitherFogNZW_DecZBuf_AddGour = 0x12345678;
U32	patch_Filler_DitherFogNZW_DecZBuf_AddGour1 = 0x12345678;
U32	patch_Filler_DitherFogNZW_DecZBuf_AddGour2 = 0x12345678;
U32	patch_Filler_DitherFogNZW_DecZBuf_AddGour3 = 0x12345678;
U8	*patch_Filler_DitherFogNZW_PtrLog = (U8*)0x12345678;
U8	*patch_Filler_DitherFogNZW_PtrLog2 = (U8*)0x12345678;
U8	*patch_Filler_DitherFogNZW_PtrLog4 = (U8*)0x12345678;
U8	*patch_Filler_DitherFogNZW_PtrLog_1 = (U8*)0x12345678;
U8	*patch_Filler_DitherFogNZW_PtrLog2_1 = (U8*)0x12345678;
U32	patch_Filler_DitherFogNZW_IntZBuf = 0x12345678;
U32	patch_Filler_DitherFogNZW_IntZBuf1 = 0x12345678;
U32	patch_Filler_DitherFogNZW_IntZBuf2 = 0x12345678;
U32	patch_Filler_DitherFogNZW_IntZBuf3 = 0x12345678;

/*
 * The light at a long line's first pixel: g moved by the slope s times
 * 0xffff less xmin's fraction, as the fillers start the lines of more
 * than 16 pixels.
 */
static U32
gourstart(U32 g, U32 xmin, U32 s)
{
	return g + (U32)((uint64_t)((int64_t)(S32)((xmin & 0xffff) ^ 0xffff) * (S32)s) >> 16);
}

/* the screen's offset of p, from Log, as the fillers of the Z buffer address both by it */
static U32
logoff(const U8 *p)
{
	return (U32)(p - (U8*)Log);
}

/* a dithered pixel's index: the byte a holds plus the 8.8 light d, its integer the color */
static U32
dither(U32 a, U32 d)
{
	return (a & 0xff) + d;
}

/* rol al, cl: a's low byte turned by the pairs left */
static U32
rolal(U32 a, U32 n)
{
	return (a & ~0xffu) | rol8((U8)a, n);
}

/*
 * Filler_Gouraud is polygour.asm Filler_Gouraud: each pixel the color
 * the light's integer gives, a line's light from Fill_CurGouraudMin,
 * corrected on a long line.
 */
void
Filler_Gouraud(U32 nblines, U32 xmin, U32 xmax)
{
	U8 *line, *p;
	U32 n, g, gl, f, sf;
	S32 w;
	U8 c, cs;

	n = nblines + 1;
	Fill_CurY = (S32)((U32)Fill_CurY + n);
	line = Fill_CurOffLine;
	g = (U32)Fill_CurGouraudMin;
	if (Fill_Patch == 1) {
		Fill_Patch = 0;
		goto enter;
	}
	do {
		line += patch_Fill_VLGouraud1;
		xmin += (U32)Fill_LeftSlope;
		xmax += (U32)Fill_RightSlope;
		g += (U32)Fill_Gouraud_LeftSlope;
	enter:
		w = (S32)(xmax >> 16) - (S32)(xmin >> 16);
		if (w <= 0)
			continue;
		p = line + (xmin >> 16);
		gl = g;
		if (w > 16)
			gl = gourstart(g, xmin, (U32)Fill_Gouraud_XSlope);
		sf = (U32)Fill_Gouraud_XSlope << 16;
		cs = (U8)((U32)Fill_Gouraud_XSlope >> 16);
		c = (U8)(gl >> 16);
		f = gl << 16;
		do {
			*p++ = c;
			c = adc8(c, cs, &f, sf);
		} while (--w != 0);
	} while (--n != 0);
	Fill_CurXMin = xmin;
	Fill_CurXMax = xmax;
	Fill_CurOffLine = line;
	Fill_CurGouraudMin = (S32)g;
}

/*
 * Filler_Dither is polygour.asm Filler_Dither: each pixel the integer of
 * the light 8.8 plus the byte left of the pixel before, which turns by
 * the pairs left at each pair, an odd pixel last.
 */
void
Filler_Dither(U32 nblines, U32 xmin, U32 xmax)
{
	U8 *line, *p;
	U32 n, g, a, d, s, k;
	S32 w;

	n = nblines + 1;
	Fill_CurY = (S32)((U32)Fill_CurY + n);
	line = Fill_CurOffLine;
	g = (U32)Fill_CurGouraudMin;
	if (Fill_Patch == 1) {
		Fill_Patch = 0;
		goto enter;
	}
	do {
		line += patch_Fill_VLGouraud2;
		xmin += (U32)Fill_LeftSlope;
		xmax += (U32)Fill_RightSlope;
		g += (U32)Fill_Gouraud_LeftSlope;
	enter:
		w = (S32)(xmax >> 16) - (S32)(xmin >> 16);
		if (w <= 0)
			continue;
		p = line + (xmin >> 16);
		d = (U32)((S32)g >> 8);
		s = (U32)(Fill_Gouraud_XSlope >> 8);
		a = d;
		k = (U32)w >> 1;
		if (w & 1) {
			if (k == 0)
				goto one;
			a = rolal(a, k);
		}
		do {
			a = dither(a, d);
			d += s;
			p[0] = (U8)(a >> 8);
			a = dither(a, d);
			d += s;
			p[1] = (U8)(a >> 8);
			p += 2;
			a = rolal(a, k);
		} while (--k != 0);
		if ((w & 1) == 0)
			continue;
	one:
		a = dither(a, d);
		*p = (U8)(a >> 8);
	} while (--n != 0);
	Fill_CurXMin = xmin;
	Fill_CurXMax = xmax;
	Fill_CurOffLine = line;
	Fill_CurGouraudMin = (S32)g;
}

/*
 * Filler_GouraudTable is polygour.asm Filler_GouraudTable: each pixel
 * the byte of Fill_Color, a line of the CLUT, at the light's integer
 * times 256.
 */
void
Filler_GouraudTable(U32 nblines, U32 xmin, U32 xmax)
{
	U8 *line, *p, *clut;
	U32 n, g, gl, s;
	S32 w;

	n = nblines + 1;
	Fill_CurY = (S32)((U32)Fill_CurY + n);
	line = Fill_CurOffLine;
	g = (U32)Fill_CurGouraudMin;
	if (Fill_Patch == 1) {
		Fill_Patch = 0;
		goto enter;
	}
	do {
		line += patch_Fill_VLGouraud3;
		xmin += (U32)Fill_LeftSlope;
		xmax += (U32)Fill_RightSlope;
		g += (U32)Fill_Gouraud_LeftSlope;
	enter:
		w = (S32)(xmax >> 16) - (S32)(xmin >> 16);
		if (w <= 0)
			continue;
		p = line + (xmin >> 16);
		s = (U32)Fill_Gouraud_XSlope;
		gl = g;
		if (w > 16)
			gl = gourstart(g, xmin, s);
		clut = (U8*)Fill_Color;
		do {
			*p++ = clut[gl>>8 & 0xff00];
			gl += s;
		} while (--w != 0);
	} while (--n != 0);
	Fill_CurXMin = xmin;
	Fill_CurXMax = xmax;
	Fill_CurOffLine = line;
	Fill_CurGouraudMin = (S32)g;
}

/*
 * Filler_DitherTable is polygour.asm Filler_DitherTable: Filler_Dither's
 * light through the CLUT of Fill_Color, a pixel's index one pixel ahead
 * of its light, the first turn of an odd line's on the first pixel's.
 */
void
Filler_DitherTable(U32 nblines, U32 xmin, U32 xmax)
{
	U8 *line, *p, *clut;
	U32 n, g, a, b, d, s, k;
	S32 w;

	n = nblines + 1;
	Fill_CurY = (S32)((U32)Fill_CurY + n);
	line = Fill_CurOffLine;
	g = (U32)Fill_CurGouraudMin;
	if (Fill_Patch == 1) {
		Fill_Patch = 0;
		goto enter;
	}
	do {
		line += patch_Fill_VLGouraud4;
		xmin += (U32)Fill_LeftSlope;
		xmax += (U32)Fill_RightSlope;
		g += (U32)Fill_Gouraud_LeftSlope;
	enter:
		w = (S32)(xmax >> 16) - (S32)(xmin >> 16);
		if (w <= 0)
			continue;
		p = line + (xmin >> 16);
		d = (U32)((S32)g >> 8);
		s = (U32)(Fill_Gouraud_XSlope >> 8);
		clut = (U8*)Fill_Color;
		a = dither(d, d);
		k = (U32)w >> 1;
		if (w & 1) {
			if (k == 0)
				goto one;
			a = rolal(a, k);
		}
		do {
			b = a & 0xff00;
			d += s;
			a = dither(a, d);
			d += s;
			p[0] = clut[b];
			b = a & 0xff00;
			a = rolal(a & 0xff, k) + d;
			p[1] = clut[b];
			p += 2;
		} while (--k != 0);
		if ((w & 1) == 0)
			continue;
	one:
		*p = clut[a & 0xff00];
	} while (--n != 0);
	Fill_CurXMin = xmin;
	Fill_CurXMax = xmax;
	Fill_CurOffLine = line;
	Fill_CurGouraudMin = (S32)g;
}

/* Filler_GouraudFog is polygour.asm Filler_GouraudFog: Filler_Gouraud's colors through Fill_Logical_Palette */
void
Filler_GouraudFog(U32 nblines, U32 xmin, U32 xmax)
{
	U8 *line, *p;
	U32 n, g, gl, f, sf;
	S32 w;
	U8 c, cs;

	n = nblines + 1;
	Fill_CurY = (S32)((U32)Fill_CurY + n);
	line = Fill_CurOffLine;
	g = (U32)Fill_CurGouraudMin;
	if (Fill_Patch == 1) {
		Fill_Patch = 0;
		goto enter;
	}
	do {
		line += patch_Fill_VLGouraud5;
		xmin += (U32)Fill_LeftSlope;
		xmax += (U32)Fill_RightSlope;
		g += (U32)Fill_Gouraud_LeftSlope;
	enter:
		w = (S32)(xmax >> 16) - (S32)(xmin >> 16);
		if (w <= 0)
			continue;
		p = line + (xmin >> 16);
		gl = g;
		if (w > 16)
			gl = gourstart(g, xmin, (U32)Fill_Gouraud_XSlope);
		sf = (U32)Fill_Gouraud_XSlope << 16;
		cs = (U8)((U32)Fill_Gouraud_XSlope >> 16);
		c = (U8)(gl >> 16);
		f = gl << 16;
		do {
			*p++ = Fill_Logical_Palette[c];
			c = adc8(c, cs, &f, sf);
		} while (--w != 0);
	} while (--n != 0);
	Fill_CurXMin = xmin;
	Fill_CurXMax = xmax;
	Fill_CurOffLine = line;
	Fill_CurGouraudMin = (S32)g;
}

/* Filler_DitherFog is polygour.asm Filler_DitherFog: Filler_Dither's colors through Fill_Logical_Palette */
void
Filler_DitherFog(U32 nblines, U32 xmin, U32 xmax)
{
	U8 *line, *p;
	U32 n, g, a, d, s, k;
	S32 w;

	n = nblines + 1;
	Fill_CurY = (S32)((U32)Fill_CurY + n);
	line = Fill_CurOffLine;
	g = (U32)Fill_CurGouraudMin;
	if (Fill_Patch == 1) {
		Fill_Patch = 0;
		goto enter;
	}
	do {
		line += patch_Fill_VLGouraud6;
		xmin += (U32)Fill_LeftSlope;
		xmax += (U32)Fill_RightSlope;
		g += (U32)Fill_Gouraud_LeftSlope;
	enter:
		w = (S32)(xmax >> 16) - (S32)(xmin >> 16);
		if (w <= 0)
			continue;
		p = line + (xmin >> 16);
		d = (U32)((S32)g >> 8);
		s = (U32)(Fill_Gouraud_XSlope >> 8);
		a = d;
		k = (U32)w >> 1;
		if (w & 1) {
			if (k == 0)
				goto one;
			a = rolal(a, k);
		}
		do {
			a = dither(a, d);
			d += s;
			p[0] = Fill_Logical_Palette[(U8)(a >> 8)];
			a = dither(a, d);
			d += s;
			p[1] = Fill_Logical_Palette[(U8)(a >> 8)];
			p += 2;
			a = rolal(a, k);
		} while (--k != 0);
		if ((w & 1) == 0)
			continue;
	one:
		a = dither(a, d);
		*p = Fill_Logical_Palette[(U8)(a >> 8)];
	} while (--n != 0);
	Fill_CurXMin = xmin;
	Fill_CurXMax = xmax;
	Fill_CurOffLine = line;
	Fill_CurGouraudMin = (S32)g;
}

/*
 * Filler_GouraudZBuf is polygour.asm Filler_GouraudZBuf: Filler_Gouraud
 * where the Z buffer holds Z or farther, Z written there, Z from
 * Fill_CurZBufMin, 24.8, by Fill_ZBuf_LeftSlope down and the patched
 * Fill_ZBuf_XSlope across.
 */
void
Filler_GouraudZBuf(U32 nblines, U32 xmin, U32 xmax)
{
	U8 *line;
	U32 n, g, gl, f, off, z, zf;
	S32 w;
	U8 c, cs;

	n = nblines + 1;
	Fill_CurY = (S32)((U32)Fill_CurY + n);
	line = Fill_CurOffLine;
	g = (U32)Fill_CurGouraudMin;
	if (Fill_Patch == 1) {
		Fill_Patch = 0;
		patch_Filler_GouraudZBuf_DecGour = (U32)Fill_Gouraud_XSlope << 16;
		patch_Filler_GouraudZBuf_DecZBuf = (U32)Fill_ZBuf_XSlope << 24;
		patch_Filler_GouraudZBuf_IntZBuf = (U32)Fill_ZBuf_XSlope >> 8;
		patch_Filler_GouraudZBuf_PtrZBuffer = PtrZBuffer;
		patch_Filler_GouraudZBuf_PtrLog = Log;
		patch_Filler_GouraudZBuf_PtrZBuffer1 = PtrZBuffer;
		goto enter;
	}
	do {
		line += patch_Fill_VLGouraud7;
		xmin += (U32)Fill_LeftSlope;
		xmax += (U32)Fill_RightSlope;
		g += (U32)Fill_Gouraud_LeftSlope;
		Fill_CurZBufMin = (S32)((U32)Fill_CurZBufMin + (U32)Fill_ZBuf_LeftSlope);
	enter:
		w = (S32)(xmax >> 16) - (S32)(xmin >> 16);
		if (w <= 0)
			continue;
		gl = g;
		if (w > 16)
			gl = gourstart(g, xmin, (U32)Fill_Gouraud_XSlope);
		cs = (U8)((U32)Fill_Gouraud_XSlope >> 16);
		z = (U32)Fill_CurZBufMin >> 8;
		zf = (U32)Fill_CurZBufMin << 24;
		off = logoff(line + (xmin >> 16));
		c = (U8)(gl >> 16);
		f = gl << 16;
		do {
			if (patch_Filler_GouraudZBuf_PtrZBuffer[off] >= (U16)z) {
				patch_Filler_GouraudZBuf_PtrZBuffer1[off] = (U16)z;
				patch_Filler_GouraudZBuf_PtrLog[off] = c;
			}
			c = adc8(c, cs, &f, patch_Filler_GouraudZBuf_DecGour);
			zstep(&z, &zf, patch_Filler_GouraudZBuf_IntZBuf, patch_Filler_GouraudZBuf_DecZBuf);
			off++;
		} while (--w != 0);
	} while (--n != 0);
	Fill_CurXMin = xmin;
	Fill_CurXMax = xmax;
	Fill_CurOffLine = line;
	Fill_CurGouraudMin = (S32)g;
}

/*
 * Filler_DitherZBuf is polygour.asm Filler_DitherZBuf: Filler_Dither
 * where the Z buffer holds Z or farther, as Filler_GouraudZBuf, each
 * pair's sites of its loop, the even lines' or the odd ones'.
 */
void
Filler_DitherZBuf(U32 nblines, U32 xmin, U32 xmax)
{
	U8 *line;
	U32 n, g, a, d, k, off, z, zf;
	S32 w;

	n = nblines + 1;
	Fill_CurY = (S32)((U32)Fill_CurY + n);
	line = Fill_CurOffLine;
	g = (U32)Fill_CurGouraudMin;
	if (Fill_Patch == 1) {
		Fill_Patch = 0;
		patch_Filler_DitherZBuf_AddGour = (U32)(Fill_Gouraud_XSlope >> 8);
		patch_Filler_DitherZBuf_AddGour1 = (U32)(Fill_Gouraud_XSlope >> 8);
		patch_Filler_DitherZBuf_AddGour2 = (U32)(Fill_Gouraud_XSlope >> 8);
		patch_Filler_DitherZBuf_AddGour3 = (U32)(Fill_Gouraud_XSlope >> 8);
		patch_Filler_DitherZBuf_PtrZBuffer = PtrZBuffer;
		patch_Filler_DitherZBuf_PtrZBuffer1 = PtrZBuffer;
		patch_Filler_DitherZBuf_PtrZBuffer2 = PtrZBuffer;
		patch_Filler_DitherZBuf_PtrZBuffer3 = PtrZBuffer;
		patch_Filler_DitherZBuf_PtrZBuffer4 = PtrZBuffer;
		patch_Filler_DitherZBuf_PtrZBuffer5 = PtrZBuffer;
		patch_Filler_DitherZBuf_PtrLog = Log;
		patch_Filler_DitherZBuf_PtrLog2 = Log;
		patch_Filler_DitherZBuf_PtrLog4 = Log;
		patch_Filler_DitherZBuf_PtrZBuffer_1 = PtrZBuffer + 1;
		patch_Filler_DitherZBuf_PtrZBuffer1_1 = PtrZBuffer + 1;
		patch_Filler_DitherZBuf_PtrZBuffer2_1 = PtrZBuffer + 1;
		patch_Filler_DitherZBuf_PtrZBuffer3_1 = PtrZBuffer + 1;
		patch_Filler_DitherZBuf_PtrLog_1 = (U8*)Log + 1;
		patch_Filler_DitherZBuf_PtrLog2_1 = (U8*)Log + 1;
		patch_Filler_DitherZBuf_IntZBuf = (U32)Fill_ZBuf_XSlope >> 8;
		patch_Filler_DitherZBuf_IntZBuf1 = (U32)Fill_ZBuf_XSlope >> 8;
		patch_Filler_DitherZBuf_IntZBuf2 = (U32)Fill_ZBuf_XSlope >> 8;
		patch_Filler_DitherZBuf_IntZBuf3 = (U32)Fill_ZBuf_XSlope >> 8;
		patch_Filler_DitherZBuf_DecZBuf = (U32)Fill_ZBuf_XSlope << 24;
		patch_Filler_DitherZBuf_DecZBuf1 = (U32)Fill_ZBuf_XSlope << 24;
		patch_Filler_DitherZBuf_DecZBuf2 = (U32)Fill_ZBuf_XSlope << 24;
		patch_Filler_DitherZBuf_DecZBuf3 = (U32)Fill_ZBuf_XSlope << 24;
		goto enter;
	}
	do {
		line += patch_Fill_VLGouraud8;
		xmin += (U32)Fill_LeftSlope;
		xmax += (U32)Fill_RightSlope;
		g += (U32)Fill_Gouraud_LeftSlope;
		Fill_CurZBufMin = (S32)((U32)Fill_CurZBufMin + (U32)Fill_ZBuf_LeftSlope);
	enter:
		w = (S32)(xmax >> 16) - (S32)(xmin >> 16);
		if (w <= 0)
			continue;
		z = (U32)Fill_CurZBufMin >> 8;
		zf = (U32)Fill_CurZBufMin << 24;
		off = logoff(line + (xmin >> 16));
		d = (U32)((S32)g >> 8);
		a = d;
		k = (U32)w >> 1;
		if ((w & 1) == 0)
			goto even;
		if (k == 0)
			goto one;
		a = rolal(a, k);
		do {
			a = dither(a, d);
			d += patch_Filler_DitherZBuf_AddGour;
			if (patch_Filler_DitherZBuf_PtrZBuffer[off] >= (U16)z) {
				patch_Filler_DitherZBuf_PtrZBuffer1[off] = (U16)z;
				patch_Filler_DitherZBuf_PtrLog[off] = (U8)(a >> 8);
			}
			a &= 0xff;
			zstep(&z, &zf, patch_Filler_DitherZBuf_IntZBuf, patch_Filler_DitherZBuf_DecZBuf);
			a += d;
			if (patch_Filler_DitherZBuf_PtrZBuffer_1[off] >= (U16)z) {
				patch_Filler_DitherZBuf_PtrZBuffer1_1[off] = (U16)z;
				patch_Filler_DitherZBuf_PtrLog_1[off] = (U8)(a >> 8);
			}
			d += patch_Filler_DitherZBuf_AddGour1;
			zstep(&z, &zf, patch_Filler_DitherZBuf_IntZBuf1, patch_Filler_DitherZBuf_DecZBuf1);
			off += 2;
			a = rolal(a, k);
		} while (--k != 0);
	one:
		if (patch_Filler_DitherZBuf_PtrZBuffer4[off] >= (U16)z) {
			patch_Filler_DitherZBuf_PtrZBuffer5[off] = (U16)z;
			a = dither(a, d);
			patch_Filler_DitherZBuf_PtrLog4[off] = (U8)(a >> 8);
		}
		continue;
	even:
		do {
			a = dither(a, d);
			d += patch_Filler_DitherZBuf_AddGour2;
			if (patch_Filler_DitherZBuf_PtrZBuffer2[off] >= (U16)z) {
				patch_Filler_DitherZBuf_PtrZBuffer3[off] = (U16)z;
				patch_Filler_DitherZBuf_PtrLog2[off] = (U8)(a >> 8);
			}
			a &= 0xff;
			zstep(&z, &zf, patch_Filler_DitherZBuf_IntZBuf2, patch_Filler_DitherZBuf_DecZBuf2);
			a += d;
			if (patch_Filler_DitherZBuf_PtrZBuffer2_1[off] >= (U16)z) {
				patch_Filler_DitherZBuf_PtrZBuffer3_1[off] = (U16)z;
				patch_Filler_DitherZBuf_PtrLog2_1[off] = (U8)(a >> 8);
			}
			d += patch_Filler_DitherZBuf_AddGour3;
			zstep(&z, &zf, patch_Filler_DitherZBuf_IntZBuf3, patch_Filler_DitherZBuf_DecZBuf3);
			off += 2;
			a = rolal(a, k);
		} while (--k != 0);
	} while (--n != 0);
	Fill_CurXMin = xmin;
	Fill_CurXMax = xmax;
	Fill_CurOffLine = line;
	Fill_CurGouraudMin = (S32)g;
}

/*
 * Filler_GouraudTableZBuf is polygour.asm Filler_GouraudTableZBuf:
 * Filler_GouraudTable where the Z buffer holds Z or farther, as
 * Filler_GouraudZBuf.
 */
void
Filler_GouraudTableZBuf(U32 nblines, U32 xmin, U32 xmax)
{
	U8 *line, *clut;
	U32 n, g, gl, off, z, zf;
	S32 w;

	n = nblines + 1;
	Fill_CurY = (S32)((U32)Fill_CurY + n);
	line = Fill_CurOffLine;
	g = (U32)Fill_CurGouraudMin;
	if (Fill_Patch == 1) {
		Fill_Patch = 0;
		patch_Filler_GouraudTableZBuf_PtrZBuffer = PtrZBuffer;
		patch_Filler_GouraudTableZBuf_PtrZBuffer1 = PtrZBuffer;
		patch_Filler_GouraudTableZBuf_PtrLog = Log;
		patch_Filler_GouraudTableZBuf_AddGour = (U32)Fill_Gouraud_XSlope;
		patch_Filler_GouraudTableZBuf_IntZBuf = (U32)Fill_ZBuf_XSlope >> 8;
		patch_Filler_GouraudTableZBuf_DecZBuf = (U32)Fill_ZBuf_XSlope << 24;
		goto enter;
	}
	do {
		line += patch_Fill_VLGouraud9;
		xmin += (U32)Fill_LeftSlope;
		xmax += (U32)Fill_RightSlope;
		g += (U32)Fill_Gouraud_LeftSlope;
		Fill_CurZBufMin = (S32)((U32)Fill_CurZBufMin + (U32)Fill_ZBuf_LeftSlope);
	enter:
		w = (S32)(xmax >> 16) - (S32)(xmin >> 16);
		if (w <= 0)
			continue;
		gl = g;
		if (w > 16)
			gl = gourstart(g, xmin, (U32)Fill_Gouraud_XSlope);
		clut = (U8*)Fill_Color;
		z = (U32)Fill_CurZBufMin >> 8;
		zf = (U32)Fill_CurZBufMin << 24;
		off = logoff(line + (xmin >> 16));
		do {
			if (patch_Filler_GouraudTableZBuf_PtrZBuffer[off] >= (U16)z) {
				patch_Filler_GouraudTableZBuf_PtrZBuffer1[off] = (U16)z;
				patch_Filler_GouraudTableZBuf_PtrLog[off] = clut[gl>>8 & 0xff00];
			}
			gl += patch_Filler_GouraudTableZBuf_AddGour;
			zstep(&z, &zf, patch_Filler_GouraudTableZBuf_IntZBuf, patch_Filler_GouraudTableZBuf_DecZBuf);
			off++;
		} while (--w != 0);
	} while (--n != 0);
	Fill_CurXMin = xmin;
	Fill_CurXMax = xmax;
	Fill_CurOffLine = line;
	Fill_CurGouraudMin = (S32)g;
}

/*
 * Filler_DitherTableZBuf is polygour.asm Filler_DitherTableZBuf:
 * Filler_DitherTable where the Z buffer holds Z or farther, the CLUT
 * patched, each pair's sites of its loop, the even lines' or the odd
 * ones'.
 */
void
Filler_DitherTableZBuf(U32 nblines, U32 xmin, U32 xmax)
{
	U8 *line;
	U32 n, g, a, b, d, k, off, z, zf;
	S32 w;

	n = nblines + 1;
	Fill_CurY = (S32)((U32)Fill_CurY + n);
	line = Fill_CurOffLine;
	g = (U32)Fill_CurGouraudMin;
	if (Fill_Patch == 1) {
		Fill_Patch = 0;
		patch_Filler_DitherTableZBuf_PtrZBuffer = PtrZBuffer;
		patch_Filler_DitherTableZBuf_PtrZBuffer1 = PtrZBuffer;
		patch_Filler_DitherTableZBuf_PtrZBuffer2 = PtrZBuffer;
		patch_Filler_DitherTableZBuf_PtrZBuffer3 = PtrZBuffer;
		patch_Filler_DitherTableZBuf_PtrZBuffer4 = PtrZBuffer;
		patch_Filler_DitherTableZBuf_PtrZBuffer5 = PtrZBuffer;
		patch_Filler_DitherTableZBuf_PtrLog = Log;
		patch_Filler_DitherTableZBuf_PtrZBuffer_1 = PtrZBuffer + 1;
		patch_Filler_DitherTableZBuf_PtrZBuffer1_1 = PtrZBuffer + 1;
		patch_Filler_DitherTableZBuf_PtrZBuffer2_1 = PtrZBuffer + 1;
		patch_Filler_DitherTableZBuf_PtrLog2 = Log;
		patch_Filler_DitherTableZBuf_PtrLog4 = Log;
		patch_Filler_DitherTableZBuf_PtrLog_1 = (U8*)Log + 1;
		patch_Filler_DitherTableZBuf_PtrZBuffer3_1 = PtrZBuffer + 1;
		patch_Filler_DitherTableZBuf_PtrLog2_1 = (U8*)Log + 1;
		patch_Filler_DitherTableZBuf_AddGour = (U32)(Fill_Gouraud_XSlope >> 8);
		patch_Filler_DitherTableZBuf_AddGour1 = (U32)(Fill_Gouraud_XSlope >> 8);
		patch_Filler_DitherTableZBuf_AddGour2 = (U32)(Fill_Gouraud_XSlope >> 8);
		patch_Filler_DitherTableZBuf_AddGour3 = (U32)(Fill_Gouraud_XSlope >> 8);
		patch_Filler_DitherTableZBuf_IntZBuf = (U32)Fill_ZBuf_XSlope >> 8;
		patch_Filler_DitherTableZBuf_IntZBuf1 = (U32)Fill_ZBuf_XSlope >> 8;
		patch_Filler_DitherTableZBuf_IntZBuf2 = (U32)Fill_ZBuf_XSlope >> 8;
		patch_Filler_DitherTableZBuf_IntZBuf3 = (U32)Fill_ZBuf_XSlope >> 8;
		patch_Filler_DitherTableZBuf_DecZBuf = (U32)Fill_ZBuf_XSlope << 24;
		patch_Filler_DitherTableZBuf_DecZBuf1 = (U32)Fill_ZBuf_XSlope << 24;
		patch_Filler_DitherTableZBuf_DecZBuf2 = (U32)Fill_ZBuf_XSlope << 24;
		patch_Filler_DitherTableZBuf_DecZBuf3 = (U32)Fill_ZBuf_XSlope << 24;
		patch_Filler_DitherTableZBuf_PtrColor = (U8*)Fill_Color;
		patch_Filler_DitherTableZBuf_PtrColor1 = (U8*)Fill_Color;
		patch_Filler_DitherTableZBuf_PtrColor2 = (U8*)Fill_Color;
		patch_Filler_DitherTableZBuf_PtrColor3 = (U8*)Fill_Color;
		patch_Filler_DitherTableZBuf_PtrColor4 = (U8*)Fill_Color;
		goto enter;
	}
	do {
		line += patch_Fill_VLGouraud10;
		xmin += (U32)Fill_LeftSlope;
		xmax += (U32)Fill_RightSlope;
		g += (U32)Fill_Gouraud_LeftSlope;
		Fill_CurZBufMin = (S32)((U32)Fill_CurZBufMin + (U32)Fill_ZBuf_LeftSlope);
	enter:
		w = (S32)(xmax >> 16) - (S32)(xmin >> 16);
		if (w <= 0)
			continue;
		off = logoff(line + (xmin >> 16));
		d = (U32)((S32)g >> 8);
		z = (U32)Fill_CurZBufMin >> 8;
		zf = (U32)Fill_CurZBufMin << 24;
		a = dither(d, d);
		b = a & 0xff00;
		k = (U32)w >> 1;
		if ((w & 1) == 0)
			goto even;
		if (k == 0)
			goto one;
		a = rolal(a, k);
		do {
			if (patch_Filler_DitherTableZBuf_PtrZBuffer[off] >= (U16)z) {
				patch_Filler_DitherTableZBuf_PtrZBuffer1[off] = (U16)z;
				patch_Filler_DitherTableZBuf_PtrLog[off] = patch_Filler_DitherTableZBuf_PtrColor[b];
			}
			d += patch_Filler_DitherTableZBuf_AddGour;
			a = dither(a, d);
			zstep(&z, &zf, patch_Filler_DitherTableZBuf_IntZBuf, patch_Filler_DitherTableZBuf_DecZBuf);
			b = a & 0xff00;
			if (patch_Filler_DitherTableZBuf_PtrZBuffer_1[off] >= (U16)z) {
				patch_Filler_DitherTableZBuf_PtrZBuffer1_1[off] = (U16)z;
				patch_Filler_DitherTableZBuf_PtrLog_1[off] = patch_Filler_DitherTableZBuf_PtrColor1[b];
			}
			d += patch_Filler_DitherTableZBuf_AddGour1;
			a = dither(a, d);
			zstep(&z, &zf, patch_Filler_DitherTableZBuf_IntZBuf1, patch_Filler_DitherTableZBuf_DecZBuf1);
			b = a & 0xff00;
			off += 2;
			a = rolal(a, k);
		} while (--k != 0);
	one:
		if (patch_Filler_DitherTableZBuf_PtrZBuffer4[off] >= (U16)z) {
			patch_Filler_DitherTableZBuf_PtrZBuffer5[off] = (U16)z;
			patch_Filler_DitherTableZBuf_PtrLog4[off] = patch_Filler_DitherTableZBuf_PtrColor4[b];
		}
		continue;
	even:
		do {
			if (patch_Filler_DitherTableZBuf_PtrZBuffer2[off] >= (U16)z) {
				patch_Filler_DitherTableZBuf_PtrZBuffer3[off] = (U16)z;
				patch_Filler_DitherTableZBuf_PtrLog2[off] = patch_Filler_DitherTableZBuf_PtrColor2[b];
			}
			d += patch_Filler_DitherTableZBuf_AddGour2;
			a = dither(a, d);
			zstep(&z, &zf, patch_Filler_DitherTableZBuf_IntZBuf2, patch_Filler_DitherTableZBuf_DecZBuf2);
			b = a & 0xff00;
			if (patch_Filler_DitherTableZBuf_PtrZBuffer2_1[off] >= (U16)z) {
				patch_Filler_DitherTableZBuf_PtrZBuffer3_1[off] = (U16)z;
				patch_Filler_DitherTableZBuf_PtrLog2_1[off] = patch_Filler_DitherTableZBuf_PtrColor3[b];
			}
			d += patch_Filler_DitherTableZBuf_AddGour3;
			a = dither(a, d);
			zstep(&z, &zf, patch_Filler_DitherTableZBuf_IntZBuf3, patch_Filler_DitherTableZBuf_DecZBuf3);
			b = a & 0xff00;
			off += 2;
			a = rolal(a, k);
		} while (--k != 0);
	} while (--n != 0);
	Fill_CurXMin = xmin;
	Fill_CurXMax = xmax;
	Fill_CurOffLine = line;
	Fill_CurGouraudMin = (S32)g;
}

/*
 * Filler_GouraudFogZBuf is polygour.asm Filler_GouraudFogZBuf:
 * Filler_GouraudFog where the Z buffer holds Z or farther, the light's
 * slope patched.
 */
void
Filler_GouraudFogZBuf(U32 nblines, U32 xmin, U32 xmax)
{
	U8 *line;
	U32 n, g, gl, f, off, z, zf;
	S32 w;
	U8 c;

	n = nblines + 1;
	Fill_CurY = (S32)((U32)Fill_CurY + n);
	line = Fill_CurOffLine;
	g = (U32)Fill_CurGouraudMin;
	if (Fill_Patch == 1) {
		Fill_Patch = 0;
		patch_Filler_GouraudFogZBuf_PtrZBuffer = PtrZBuffer;
		patch_Filler_GouraudFogZBuf_PtrZBuffer1 = PtrZBuffer;
		patch_Filler_GouraudFogZBuf_PtrLog = Log;
		patch_Filler_GouraudFogZBuf_IntGour = (U8)((U32)Fill_Gouraud_XSlope >> 16);
		patch_Filler_GouraudFogZBuf_DecGour = (U32)Fill_Gouraud_XSlope << 16;
		patch_Filler_GouraudFogZBuf_IntZBuf = (U32)Fill_ZBuf_XSlope >> 8;
		patch_Filler_GouraudFogZBuf_DecZBuf = (U32)Fill_ZBuf_XSlope << 24;
		goto enter;
	}
	do {
		line += patch_Fill_VLGouraud11;
		xmin += (U32)Fill_LeftSlope;
		xmax += (U32)Fill_RightSlope;
		g += (U32)Fill_Gouraud_LeftSlope;
		Fill_CurZBufMin = (S32)((U32)Fill_CurZBufMin + (U32)Fill_ZBuf_LeftSlope);
	enter:
		w = (S32)(xmax >> 16) - (S32)(xmin >> 16);
		if (w <= 0)
			continue;
		gl = g;
		if (w > 16)
			gl = gourstart(g, xmin, (U32)Fill_Gouraud_XSlope);
		zf = (U32)Fill_CurZBufMin << 24;
		off = logoff(line + (xmin >> 16));
		z = (U32)Fill_CurZBufMin >> 8;
		c = (U8)(gl >> 16);
		f = gl << 16;
		do {
			if (patch_Filler_GouraudFogZBuf_PtrZBuffer[off] >= (U16)z) {
				patch_Filler_GouraudFogZBuf_PtrZBuffer1[off] = (U16)z;
				patch_Filler_GouraudFogZBuf_PtrLog[off] = Fill_Logical_Palette[c];
			}
			off++;
			c = adc8(c, patch_Filler_GouraudFogZBuf_IntGour, &f, patch_Filler_GouraudFogZBuf_DecGour);
			zstep(&z, &zf, patch_Filler_GouraudFogZBuf_IntZBuf, patch_Filler_GouraudFogZBuf_DecZBuf);
		} while (--w != 0);
	} while (--n != 0);
	Fill_CurXMin = xmin;
	Fill_CurXMax = xmax;
	Fill_CurOffLine = line;
	Fill_CurGouraudMin = (S32)g;
}

/*
 * Filler_DitherFogZBuf is polygour.asm Filler_DitherFogZBuf:
 * Filler_DitherFog where the Z buffer holds Z or farther, the light 8.8
 * and Z's fraction stepped in one long, the light's carry running into
 * the bits between them, a pixel's index kept to the next where it is
 * hidden.
 */
void
Filler_DitherFogZBuf(U32 nblines, U32 xmin, U32 xmax)
{
	U8 *line;
	U32 n, g, a, m, t, k, off, z;
	S32 w;
	U16 *zb;
	U8 c;

	n = nblines + 1;
	Fill_CurY = (S32)((U32)Fill_CurY + n);
	line = Fill_CurOffLine;
	g = (U32)Fill_CurGouraudMin;
	if (Fill_Patch == 1) {
		Fill_Patch = 0;
		t = ((U32)(Fill_Gouraud_XSlope >> 8) & 0xffff) | (U32)Fill_ZBuf_XSlope << 24;
		patch_Filler_DitherFogZBuf_DecZBuf_AddGour = t;
		patch_Filler_DitherFogZBuf_DecZBuf_AddGour1 = t;
		patch_Filler_DitherFogZBuf_DecZBuf_AddGour2 = t;
		patch_Filler_DitherFogZBuf_DecZBuf_AddGour3 = t;
		patch_Filler_DitherFogZBuf_PtrLog = Log;
		patch_Filler_DitherFogZBuf_PtrLog2 = Log;
		patch_Filler_DitherFogZBuf_PtrLog4 = Log;
		patch_Filler_DitherFogZBuf_PtrLog_1 = (U8*)Log + 1;
		patch_Filler_DitherFogZBuf_PtrLog2_1 = (U8*)Log + 1;
		patch_Filler_DitherFogZBuf_IntZBuf = (U32)Fill_ZBuf_XSlope >> 8;
		patch_Filler_DitherFogZBuf_IntZBuf1 = (U32)Fill_ZBuf_XSlope >> 8;
		patch_Filler_DitherFogZBuf_IntZBuf2 = (U32)Fill_ZBuf_XSlope >> 8;
		patch_Filler_DitherFogZBuf_IntZBuf3 = (U32)Fill_ZBuf_XSlope >> 8;
		goto enter;
	}
	do {
		line += patch_Fill_VLGouraud12;
		xmin += (U32)Fill_LeftSlope;
		xmax += (U32)Fill_RightSlope;
		g += (U32)Fill_Gouraud_LeftSlope;
		Fill_CurZBufMin = (S32)((U32)Fill_CurZBufMin + (U32)Fill_ZBuf_LeftSlope);
	enter:
		w = (S32)(xmax >> 16) - (S32)(xmin >> 16);
		if (w <= 0)
			continue;
		z = (U32)Fill_CurZBufMin >> 8;
		off = logoff(line + (xmin >> 16));
		m = (g >> 8 & 0xffff) | (U32)Fill_CurZBufMin << 24;
		zb = PtrZBuffer;
		a = (g >> 8 & 0xff) + m;
		c = (U8)(a >> 8);
		k = (U32)w >> 1;
		if ((w & 1) == 0)
			goto even;
		if (k == 0)
			goto one;
		a = rolal(a, k);
		do {
			if (zb[off] >= (U16)z) {
				zb[off] = (U16)z;
				c = Fill_Logical_Palette[c];
				patch_Filler_DitherFogZBuf_PtrLog[off] = c;
			}
			a &= 0xff;
			t = m + patch_Filler_DitherFogZBuf_DecZBuf_AddGour;
			z += patch_Filler_DitherFogZBuf_IntZBuf + (t < m);
			m = t;
			a += m;
			c = (U8)(a >> 8);
			if (zb[off+1] >= (U16)z) {
				zb[off+1] = (U16)z;
				c = Fill_Logical_Palette[c];
				patch_Filler_DitherFogZBuf_PtrLog_1[off] = c;
			}
			a &= 0xff;
			t = m + patch_Filler_DitherFogZBuf_DecZBuf_AddGour1;
			z += patch_Filler_DitherFogZBuf_IntZBuf1 + (t < m);
			m = t;
			a += m;
			off += 2;
			c = (U8)(a >> 8);
			a = rolal(a, k);
		} while (--k != 0);
	one:
		if (zb[off] >= (U16)z) {
			zb[off] = (U16)z;
			c = Fill_Logical_Palette[c];
			patch_Filler_DitherFogZBuf_PtrLog4[off] = c;
		}
		continue;
	even:
		do {
			if (zb[off] >= (U16)z) {
				zb[off] = (U16)z;
				c = Fill_Logical_Palette[c];
				patch_Filler_DitherFogZBuf_PtrLog2[off] = c;
			}
			a &= 0xff;
			t = m + patch_Filler_DitherFogZBuf_DecZBuf_AddGour2;
			z += patch_Filler_DitherFogZBuf_IntZBuf2 + (t < m);
			m = t;
			a += m;
			c = (U8)(a >> 8);
			if (zb[off+1] >= (U16)z) {
				zb[off+1] = (U16)z;
				c = Fill_Logical_Palette[c];
				patch_Filler_DitherFogZBuf_PtrLog2_1[off] = c;
			}
			a &= 0xff;
			t = m + patch_Filler_DitherFogZBuf_DecZBuf_AddGour3;
			z += patch_Filler_DitherFogZBuf_IntZBuf3 + (t < m);
			m = t;
			a += m;
			off += 2;
			c = (U8)(a >> 8);
			a = rolal(a, k);
		} while (--k != 0);
	} while (--n != 0);
	Fill_CurXMin = xmin;
	Fill_CurXMax = xmax;
	Fill_CurOffLine = line;
	Fill_CurGouraudMin = (S32)g;
}

/* Filler_GouraudNZW is polygour.asm Filler_GouraudNZW: Filler_GouraudZBuf, the Z buffer read alone */
void
Filler_GouraudNZW(U32 nblines, U32 xmin, U32 xmax)
{
	U8 *line;
	U32 n, g, gl, f, off, z, zf;
	S32 w;
	U8 c, cs;

	n = nblines + 1;
	Fill_CurY = (S32)((U32)Fill_CurY + n);
	line = Fill_CurOffLine;
	g = (U32)Fill_CurGouraudMin;
	if (Fill_Patch == 1) {
		Fill_Patch = 0;
		patch_Filler_GouraudNZW_DecGour = (U32)Fill_Gouraud_XSlope << 16;
		patch_Filler_GouraudNZW_DecZBuf = (U32)Fill_ZBuf_XSlope << 24;
		patch_Filler_GouraudNZW_IntZBuf = (U32)Fill_ZBuf_XSlope >> 8;
		patch_Filler_GouraudNZW_PtrZBuffer = PtrZBuffer;
		patch_Filler_GouraudNZW_PtrLog = Log;
		goto enter;
	}
	do {
		line += patch_Fill_VLGouraud13;
		xmin += (U32)Fill_LeftSlope;
		xmax += (U32)Fill_RightSlope;
		g += (U32)Fill_Gouraud_LeftSlope;
		Fill_CurZBufMin = (S32)((U32)Fill_CurZBufMin + (U32)Fill_ZBuf_LeftSlope);
	enter:
		w = (S32)(xmax >> 16) - (S32)(xmin >> 16);
		if (w <= 0)
			continue;
		gl = g;
		if (w > 16)
			gl = gourstart(g, xmin, (U32)Fill_Gouraud_XSlope);
		cs = (U8)((U32)Fill_Gouraud_XSlope >> 16);
		z = (U32)Fill_CurZBufMin >> 8;
		zf = (U32)Fill_CurZBufMin << 24;
		off = logoff(line + (xmin >> 16));
		c = (U8)(gl >> 16);
		f = gl << 16;
		do {
			if (patch_Filler_GouraudNZW_PtrZBuffer[off] >= (U16)z)
				patch_Filler_GouraudNZW_PtrLog[off] = c;
			c = adc8(c, cs, &f, patch_Filler_GouraudNZW_DecGour);
			zstep(&z, &zf, patch_Filler_GouraudNZW_IntZBuf, patch_Filler_GouraudNZW_DecZBuf);
			off++;
		} while (--w != 0);
	} while (--n != 0);
	Fill_CurXMin = xmin;
	Fill_CurXMax = xmax;
	Fill_CurOffLine = line;
	Fill_CurGouraudMin = (S32)g;
}

/*
 * Filler_DitherNZW is polygour.asm Filler_DitherNZW: Filler_DitherZBuf,
 * the Z buffer read alone, which the assembly patches at the first
 * pixel of each pair for the second too, so that the second shows where
 * the first's Z would.
 */
void
Filler_DitherNZW(U32 nblines, U32 xmin, U32 xmax)
{
	U8 *line;
	U32 n, g, a, d, k, off, z, zf;
	S32 w;

	n = nblines + 1;
	Fill_CurY = (S32)((U32)Fill_CurY + n);
	line = Fill_CurOffLine;
	g = (U32)Fill_CurGouraudMin;
	if (Fill_Patch == 1) {
		Fill_Patch = 0;
		patch_Filler_DitherNZW_AddGour = (U32)(Fill_Gouraud_XSlope >> 8);
		patch_Filler_DitherNZW_AddGour1 = (U32)(Fill_Gouraud_XSlope >> 8);
		patch_Filler_DitherNZW_AddGour2 = (U32)(Fill_Gouraud_XSlope >> 8);
		patch_Filler_DitherNZW_AddGour3 = (U32)(Fill_Gouraud_XSlope >> 8);
		patch_Filler_DitherNZW_PtrZBuffer = PtrZBuffer;
		patch_Filler_DitherNZW_PtrZBuffer1 = PtrZBuffer;
		patch_Filler_DitherNZW_PtrZBuffer2 = PtrZBuffer;
		patch_Filler_DitherNZW_PtrZBuffer3 = PtrZBuffer;
		patch_Filler_DitherNZW_PtrZBuffer4 = PtrZBuffer;
		patch_Filler_DitherNZW_PtrLog = Log;
		patch_Filler_DitherNZW_PtrLog2 = Log;
		patch_Filler_DitherNZW_PtrLog4 = Log;
		patch_Filler_DitherNZW_PtrLog_1 = (U8*)Log + 1;
		patch_Filler_DitherNZW_PtrLog2_1 = (U8*)Log + 1;
		patch_Filler_DitherNZW_IntZBuf = (U32)Fill_ZBuf_XSlope >> 8;
		patch_Filler_DitherNZW_IntZBuf1 = (U32)Fill_ZBuf_XSlope >> 8;
		patch_Filler_DitherNZW_IntZBuf2 = (U32)Fill_ZBuf_XSlope >> 8;
		patch_Filler_DitherNZW_IntZBuf3 = (U32)Fill_ZBuf_XSlope >> 8;
		patch_Filler_DitherNZW_DecZBuf = (U32)Fill_ZBuf_XSlope << 24;
		patch_Filler_DitherNZW_DecZBuf1 = (U32)Fill_ZBuf_XSlope << 24;
		patch_Filler_DitherNZW_DecZBuf2 = (U32)Fill_ZBuf_XSlope << 24;
		patch_Filler_DitherNZW_DecZBuf3 = (U32)Fill_ZBuf_XSlope << 24;
		goto enter;
	}
	do {
		line += patch_Fill_VLGouraud14;
		xmin += (U32)Fill_LeftSlope;
		xmax += (U32)Fill_RightSlope;
		g += (U32)Fill_Gouraud_LeftSlope;
		Fill_CurZBufMin = (S32)((U32)Fill_CurZBufMin + (U32)Fill_ZBuf_LeftSlope);
	enter:
		w = (S32)(xmax >> 16) - (S32)(xmin >> 16);
		if (w <= 0)
			continue;
		z = (U32)Fill_CurZBufMin >> 8;
		zf = (U32)Fill_CurZBufMin << 24;
		off = logoff(line + (xmin >> 16));
		d = (U32)((S32)g >> 8);
		a = d;
		k = (U32)w >> 1;
		if ((w & 1) == 0)
			goto even;
		if (k == 0)
			goto one;
		a = rolal(a, k);
		do {
			a = dither(a, d);
			d += patch_Filler_DitherNZW_AddGour;
			if (patch_Filler_DitherNZW_PtrZBuffer[off] >= (U16)z)
				patch_Filler_DitherNZW_PtrLog[off] = (U8)(a >> 8);
			a &= 0xff;
			zstep(&z, &zf, patch_Filler_DitherNZW_IntZBuf, patch_Filler_DitherNZW_DecZBuf);
			a += d;
			if (patch_Filler_DitherNZW_PtrZBuffer1[off] >= (U16)z)
				patch_Filler_DitherNZW_PtrLog_1[off] = (U8)(a >> 8);
			d += patch_Filler_DitherNZW_AddGour1;
			zstep(&z, &zf, patch_Filler_DitherNZW_IntZBuf1, patch_Filler_DitherNZW_DecZBuf1);
			off += 2;
			a = rolal(a, k);
		} while (--k != 0);
	one:
		if (patch_Filler_DitherNZW_PtrZBuffer4[off] >= (U16)z) {
			a = dither(a, d);
			patch_Filler_DitherNZW_PtrLog4[off] = (U8)(a >> 8);
		}
		continue;
	even:
		do {
			a = dither(a, d);
			d += patch_Filler_DitherNZW_AddGour2;
			if (patch_Filler_DitherNZW_PtrZBuffer2[off] >= (U16)z)
				patch_Filler_DitherNZW_PtrLog2[off] = (U8)(a >> 8);
			a &= 0xff;
			zstep(&z, &zf, patch_Filler_DitherNZW_IntZBuf2, patch_Filler_DitherNZW_DecZBuf2);
			a += d;
			if (patch_Filler_DitherNZW_PtrZBuffer3[off] >= (U16)z)
				patch_Filler_DitherNZW_PtrLog2_1[off] = (U8)(a >> 8);
			d += patch_Filler_DitherNZW_AddGour3;
			zstep(&z, &zf, patch_Filler_DitherNZW_IntZBuf3, patch_Filler_DitherNZW_DecZBuf3);
			off += 2;
			a = rolal(a, k);
		} while (--k != 0);
	} while (--n != 0);
	Fill_CurXMin = xmin;
	Fill_CurXMax = xmax;
	Fill_CurOffLine = line;
	Fill_CurGouraudMin = (S32)g;
}

/* Filler_GouraudTableNZW is polygour.asm Filler_GouraudTableNZW: Filler_GouraudTableZBuf, the Z buffer read alone */
void
Filler_GouraudTableNZW(U32 nblines, U32 xmin, U32 xmax)
{
	U8 *line, *clut;
	U32 n, g, gl, off, z, zf;
	S32 w;

	n = nblines + 1;
	Fill_CurY = (S32)((U32)Fill_CurY + n);
	line = Fill_CurOffLine;
	g = (U32)Fill_CurGouraudMin;
	if (Fill_Patch == 1) {
		Fill_Patch = 0;
		patch_Filler_GouraudTableNZW_PtrZBuffer = PtrZBuffer;
		patch_Filler_GouraudTableNZW_PtrLog = Log;
		patch_Filler_GouraudTableNZW_AddGour = (U32)Fill_Gouraud_XSlope;
		patch_Filler_GouraudTableNZW_IntZBuf = (U32)Fill_ZBuf_XSlope >> 8;
		patch_Filler_GouraudTableNZW_DecZBuf = (U32)Fill_ZBuf_XSlope << 24;
		goto enter;
	}
	do {
		line += patch_Fill_VLGouraud15;
		xmin += (U32)Fill_LeftSlope;
		xmax += (U32)Fill_RightSlope;
		g += (U32)Fill_Gouraud_LeftSlope;
		Fill_CurZBufMin = (S32)((U32)Fill_CurZBufMin + (U32)Fill_ZBuf_LeftSlope);
	enter:
		w = (S32)(xmax >> 16) - (S32)(xmin >> 16);
		if (w <= 0)
			continue;
		gl = g;
		if (w > 16)
			gl = gourstart(g, xmin, (U32)Fill_Gouraud_XSlope);
		clut = (U8*)Fill_Color;
		z = (U32)Fill_CurZBufMin >> 8;
		zf = (U32)Fill_CurZBufMin << 24;
		off = logoff(line + (xmin >> 16));
		do {
			if (patch_Filler_GouraudTableNZW_PtrZBuffer[off] >= (U16)z)
				patch_Filler_GouraudTableNZW_PtrLog[off] = clut[gl>>8 & 0xff00];
			gl += patch_Filler_GouraudTableNZW_AddGour;
			zstep(&z, &zf, patch_Filler_GouraudTableNZW_IntZBuf, patch_Filler_GouraudTableNZW_DecZBuf);
			off++;
		} while (--w != 0);
	} while (--n != 0);
	Fill_CurXMin = xmin;
	Fill_CurXMax = xmax;
	Fill_CurOffLine = line;
	Fill_CurGouraudMin = (S32)g;
}

/*
 * Filler_DitherTableNZW is polygour.asm Filler_DitherTableNZW:
 * Filler_DitherTableZBuf, the Z buffer read alone, its second pixels'
 * sites as Filler_DitherNZW's.
 */
void
Filler_DitherTableNZW(U32 nblines, U32 xmin, U32 xmax)
{
	U8 *line;
	U32 n, g, a, b, d, k, off, z, zf;
	S32 w;

	n = nblines + 1;
	Fill_CurY = (S32)((U32)Fill_CurY + n);
	line = Fill_CurOffLine;
	g = (U32)Fill_CurGouraudMin;
	if (Fill_Patch == 1) {
		Fill_Patch = 0;
		patch_Filler_DitherTableNZW_PtrZBuffer = PtrZBuffer;
		patch_Filler_DitherTableNZW_PtrZBuffer1 = PtrZBuffer;
		patch_Filler_DitherTableNZW_PtrZBuffer2 = PtrZBuffer;
		patch_Filler_DitherTableNZW_PtrZBuffer3 = PtrZBuffer;
		patch_Filler_DitherTableNZW_PtrZBuffer4 = PtrZBuffer;
		patch_Filler_DitherTableNZW_PtrLog = Log;
		patch_Filler_DitherTableNZW_PtrLog2 = Log;
		patch_Filler_DitherTableNZW_PtrLog4 = Log;
		patch_Filler_DitherTableNZW_PtrLog_1 = (U8*)Log + 1;
		patch_Filler_DitherTableNZW_PtrLog2_1 = (U8*)Log + 1;
		patch_Filler_DitherTableNZW_AddGour = (U32)(Fill_Gouraud_XSlope >> 8);
		patch_Filler_DitherTableNZW_AddGour1 = (U32)(Fill_Gouraud_XSlope >> 8);
		patch_Filler_DitherTableNZW_AddGour2 = (U32)(Fill_Gouraud_XSlope >> 8);
		patch_Filler_DitherTableNZW_AddGour3 = (U32)(Fill_Gouraud_XSlope >> 8);
		patch_Filler_DitherTableNZW_IntZBuf = (U32)Fill_ZBuf_XSlope >> 8;
		patch_Filler_DitherTableNZW_IntZBuf1 = (U32)Fill_ZBuf_XSlope >> 8;
		patch_Filler_DitherTableNZW_IntZBuf2 = (U32)Fill_ZBuf_XSlope >> 8;
		patch_Filler_DitherTableNZW_IntZBuf3 = (U32)Fill_ZBuf_XSlope >> 8;
		patch_Filler_DitherTableNZW_DecZBuf = (U32)Fill_ZBuf_XSlope << 24;
		patch_Filler_DitherTableNZW_DecZBuf1 = (U32)Fill_ZBuf_XSlope << 24;
		patch_Filler_DitherTableNZW_DecZBuf2 = (U32)Fill_ZBuf_XSlope << 24;
		patch_Filler_DitherTableNZW_DecZBuf3 = (U32)Fill_ZBuf_XSlope << 24;
		patch_Filler_DitherTableNZW_PtrColor = (U8*)Fill_Color;
		patch_Filler_DitherTableNZW_PtrColor1 = (U8*)Fill_Color;
		patch_Filler_DitherTableNZW_PtrColor2 = (U8*)Fill_Color;
		patch_Filler_DitherTableNZW_PtrColor3 = (U8*)Fill_Color;
		patch_Filler_DitherTableNZW_PtrColor4 = (U8*)Fill_Color;
		goto enter;
	}
	do {
		line += patch_Fill_VLGouraud16;
		xmin += (U32)Fill_LeftSlope;
		xmax += (U32)Fill_RightSlope;
		g += (U32)Fill_Gouraud_LeftSlope;
		Fill_CurZBufMin = (S32)((U32)Fill_CurZBufMin + (U32)Fill_ZBuf_LeftSlope);
	enter:
		w = (S32)(xmax >> 16) - (S32)(xmin >> 16);
		if (w <= 0)
			continue;
		off = logoff(line + (xmin >> 16));
		d = (U32)((S32)g >> 8);
		z = (U32)Fill_CurZBufMin >> 8;
		zf = (U32)Fill_CurZBufMin << 24;
		a = dither(d, d);
		b = a & 0xff00;
		k = (U32)w >> 1;
		if ((w & 1) == 0)
			goto even;
		if (k == 0)
			goto one;
		a = rolal(a, k);
		do {
			if (patch_Filler_DitherTableNZW_PtrZBuffer[off] >= (U16)z)
				patch_Filler_DitherTableNZW_PtrLog[off] = patch_Filler_DitherTableNZW_PtrColor[b];
			d += patch_Filler_DitherTableNZW_AddGour;
			a = dither(a, d);
			zstep(&z, &zf, patch_Filler_DitherTableNZW_IntZBuf, patch_Filler_DitherTableNZW_DecZBuf);
			b = a & 0xff00;
			if (patch_Filler_DitherTableNZW_PtrZBuffer1[off] >= (U16)z)
				patch_Filler_DitherTableNZW_PtrLog_1[off] = patch_Filler_DitherTableNZW_PtrColor1[b];
			d += patch_Filler_DitherTableNZW_AddGour1;
			a = dither(a, d);
			zstep(&z, &zf, patch_Filler_DitherTableNZW_IntZBuf1, patch_Filler_DitherTableNZW_DecZBuf1);
			b = a & 0xff00;
			off += 2;
			a = rolal(a, k);
		} while (--k != 0);
	one:
		if (patch_Filler_DitherTableNZW_PtrZBuffer4[off] >= (U16)z)
			patch_Filler_DitherTableNZW_PtrLog4[off] = patch_Filler_DitherTableNZW_PtrColor4[b];
		continue;
	even:
		do {
			if (patch_Filler_DitherTableNZW_PtrZBuffer2[off] >= (U16)z)
				patch_Filler_DitherTableNZW_PtrLog2[off] = patch_Filler_DitherTableNZW_PtrColor2[b];
			d += patch_Filler_DitherTableNZW_AddGour2;
			a = dither(a, d);
			zstep(&z, &zf, patch_Filler_DitherTableNZW_IntZBuf2, patch_Filler_DitherTableNZW_DecZBuf2);
			b = a & 0xff00;
			if (patch_Filler_DitherTableNZW_PtrZBuffer3[off] >= (U16)z)
				patch_Filler_DitherTableNZW_PtrLog2_1[off] = patch_Filler_DitherTableNZW_PtrColor3[b];
			d += patch_Filler_DitherTableNZW_AddGour3;
			a = dither(a, d);
			zstep(&z, &zf, patch_Filler_DitherTableNZW_IntZBuf3, patch_Filler_DitherTableNZW_DecZBuf3);
			b = a & 0xff00;
			off += 2;
			a = rolal(a, k);
		} while (--k != 0);
	} while (--n != 0);
	Fill_CurXMin = xmin;
	Fill_CurXMax = xmax;
	Fill_CurOffLine = line;
	Fill_CurGouraudMin = (S32)g;
}

/* Filler_GouraudFogNZW is polygour.asm Filler_GouraudFogNZW: Filler_GouraudFogZBuf, the Z buffer read alone */
void
Filler_GouraudFogNZW(U32 nblines, U32 xmin, U32 xmax)
{
	U8 *line;
	U32 n, g, gl, f, off, z, zf;
	S32 w;
	U8 c;

	n = nblines + 1;
	Fill_CurY = (S32)((U32)Fill_CurY + n);
	line = Fill_CurOffLine;
	g = (U32)Fill_CurGouraudMin;
	if (Fill_Patch == 1) {
		Fill_Patch = 0;
		patch_Filler_GouraudFogNZW_PtrZBuffer = PtrZBuffer;
		patch_Filler_GouraudFogNZW_PtrLog = Log;
		patch_Filler_GouraudFogNZW_IntGour = (U8)((U32)Fill_Gouraud_XSlope >> 16);
		patch_Filler_GouraudFogNZW_DecGour = (U32)Fill_Gouraud_XSlope << 16;
		patch_Filler_GouraudFogNZW_IntZBuf = (U32)Fill_ZBuf_XSlope >> 8;
		patch_Filler_GouraudFogNZW_DecZBuf = (U32)Fill_ZBuf_XSlope << 24;
		goto enter;
	}
	do {
		line += patch_Fill_VLGouraud17;
		xmin += (U32)Fill_LeftSlope;
		xmax += (U32)Fill_RightSlope;
		g += (U32)Fill_Gouraud_LeftSlope;
		Fill_CurZBufMin = (S32)((U32)Fill_CurZBufMin + (U32)Fill_ZBuf_LeftSlope);
	enter:
		w = (S32)(xmax >> 16) - (S32)(xmin >> 16);
		if (w <= 0)
			continue;
		gl = g;
		if (w > 16)
			gl = gourstart(g, xmin, (U32)Fill_Gouraud_XSlope);
		zf = (U32)Fill_CurZBufMin << 24;
		off = logoff(line + (xmin >> 16));
		z = (U32)Fill_CurZBufMin >> 8;
		c = (U8)(gl >> 16);
		f = gl << 16;
		do {
			if (patch_Filler_GouraudFogNZW_PtrZBuffer[off] >= (U16)z)
				patch_Filler_GouraudFogNZW_PtrLog[off] = Fill_Logical_Palette[c];
			off++;
			c = adc8(c, patch_Filler_GouraudFogNZW_IntGour, &f, patch_Filler_GouraudFogNZW_DecGour);
			zstep(&z, &zf, patch_Filler_GouraudFogNZW_IntZBuf, patch_Filler_GouraudFogNZW_DecZBuf);
		} while (--w != 0);
	} while (--n != 0);
	Fill_CurXMin = xmin;
	Fill_CurXMax = xmax;
	Fill_CurOffLine = line;
	Fill_CurGouraudMin = (S32)g;
}

/* Filler_DitherFogNZW is polygour.asm Filler_DitherFogNZW: Filler_DitherFogZBuf, the Z buffer read alone */
void
Filler_DitherFogNZW(U32 nblines, U32 xmin, U32 xmax)
{
	U8 *line;
	U32 n, g, a, m, t, k, off, z;
	S32 w;
	U16 *zb;
	U8 c;

	n = nblines + 1;
	Fill_CurY = (S32)((U32)Fill_CurY + n);
	line = Fill_CurOffLine;
	g = (U32)Fill_CurGouraudMin;
	if (Fill_Patch == 1) {
		Fill_Patch = 0;
		t = ((U32)(Fill_Gouraud_XSlope >> 8) & 0xffff) | (U32)Fill_ZBuf_XSlope << 24;
		patch_Filler_DitherFogNZW_DecZBuf_AddGour = t;
		patch_Filler_DitherFogNZW_DecZBuf_AddGour1 = t;
		patch_Filler_DitherFogNZW_DecZBuf_AddGour2 = t;
		patch_Filler_DitherFogNZW_DecZBuf_AddGour3 = t;
		patch_Filler_DitherFogNZW_PtrLog = Log;
		patch_Filler_DitherFogNZW_PtrLog2 = Log;
		patch_Filler_DitherFogNZW_PtrLog4 = Log;
		patch_Filler_DitherFogNZW_PtrLog_1 = (U8*)Log + 1;
		patch_Filler_DitherFogNZW_PtrLog2_1 = (U8*)Log + 1;
		patch_Filler_DitherFogNZW_IntZBuf = (U32)Fill_ZBuf_XSlope >> 8;
		patch_Filler_DitherFogNZW_IntZBuf1 = (U32)Fill_ZBuf_XSlope >> 8;
		patch_Filler_DitherFogNZW_IntZBuf2 = (U32)Fill_ZBuf_XSlope >> 8;
		patch_Filler_DitherFogNZW_IntZBuf3 = (U32)Fill_ZBuf_XSlope >> 8;
		goto enter;
	}
	do {
		line += patch_Fill_VLGouraud18;
		xmin += (U32)Fill_LeftSlope;
		xmax += (U32)Fill_RightSlope;
		g += (U32)Fill_Gouraud_LeftSlope;
		Fill_CurZBufMin = (S32)((U32)Fill_CurZBufMin + (U32)Fill_ZBuf_LeftSlope);
	enter:
		w = (S32)(xmax >> 16) - (S32)(xmin >> 16);
		if (w <= 0)
			continue;
		z = (U32)Fill_CurZBufMin >> 8;
		off = logoff(line + (xmin >> 16));
		m = (g >> 8 & 0xffff) | (U32)Fill_CurZBufMin << 24;
		zb = PtrZBuffer;
		a = (g >> 8 & 0xff) + m;
		c = (U8)(a >> 8);
		k = (U32)w >> 1;
		if ((w & 1) == 0)
			goto even;
		if (k == 0)
			goto one;
		a = rolal(a, k);
		do {
			if (zb[off] >= (U16)z) {
				c = Fill_Logical_Palette[c];
				patch_Filler_DitherFogNZW_PtrLog[off] = c;
			}
			a &= 0xff;
			t = m + patch_Filler_DitherFogNZW_DecZBuf_AddGour;
			z += patch_Filler_DitherFogNZW_IntZBuf + (t < m);
			m = t;
			a += m;
			c = (U8)(a >> 8);
			if (zb[off+1] >= (U16)z) {
				c = Fill_Logical_Palette[c];
				patch_Filler_DitherFogNZW_PtrLog_1[off] = c;
			}
			a &= 0xff;
			t = m + patch_Filler_DitherFogNZW_DecZBuf_AddGour1;
			z += patch_Filler_DitherFogNZW_IntZBuf1 + (t < m);
			m = t;
			a += m;
			off += 2;
			c = (U8)(a >> 8);
			a = rolal(a, k);
		} while (--k != 0);
	one:
		if (zb[off] >= (U16)z) {
			c = Fill_Logical_Palette[c];
			patch_Filler_DitherFogNZW_PtrLog4[off] = c;
		}
		continue;
	even:
		do {
			if (zb[off] >= (U16)z) {
				c = Fill_Logical_Palette[c];
				patch_Filler_DitherFogNZW_PtrLog2[off] = c;
			}
			a &= 0xff;
			t = m + patch_Filler_DitherFogNZW_DecZBuf_AddGour2;
			z += patch_Filler_DitherFogNZW_IntZBuf2 + (t < m);
			m = t;
			a += m;
			c = (U8)(a >> 8);
			if (zb[off+1] >= (U16)z) {
				c = Fill_Logical_Palette[c];
				patch_Filler_DitherFogNZW_PtrLog2_1[off] = c;
			}
			a &= 0xff;
			t = m + patch_Filler_DitherFogNZW_DecZBuf_AddGour3;
			z += patch_Filler_DitherFogNZW_IntZBuf3 + (t < m);
			m = t;
			a += m;
			off += 2;
			c = (U8)(a >> 8);
			a = rolal(a, k);
		} while (--k != 0);
	} while (--n != 0);
	Fill_CurXMin = xmin;
	Fill_CurXMax = xmax;
	Fill_CurOffLine = line;
	Fill_CurGouraudMin = (S32)g;
}
