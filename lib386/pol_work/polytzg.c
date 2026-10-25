#include <stdint.h>
#include <system/adeline.h>
#include <svga/logphys.h>
#include <polygon/poly.h>
#include <polygon/filler.h>
#include <polygon/fillstep.h>

/*
 * polytzg.asm's fillers of a texture in perspective and in light: the
 * texture as polytexz.asm's, Fill_Init_Perspective and
 * Fill_Loop_Perspective its, each texel through the CLUT's line of the
 * light, PtrCLUTGouraud's, the light stepped along the line from
 * Cur_Gouraud, which carries it from a section to the next. Their
 * assembly first reads the bytes of each long line, to load them into
 * the cache, and the C leaves those reads out.
 */

/* the light at the section's start, 8.16 */
U32	Cur_Gouraud;

/* the lines' steps SetScreenPitch patches */
U32	patch_Fill_VLTextureZGouraud1 = SIZE_VIDEOLINE;
U32	patch_Fill_VLTextureZGouraud2 = SIZE_VIDEOLINE;
U32	patch_Fill_VLTextureZGouraud3 = SIZE_VIDEOLINE;
U32	patch_Fill_VLTextureZGouraud4 = SIZE_VIDEOLINE;
U32	patch_Fill_VLTextureZGouraud5 = SIZE_VIDEOLINE;
U32	patch_Fill_VLTextureZGouraud6 = SIZE_VIDEOLINE;

/*
 * The texture, the CLUT, the Z buffer, the screen and the slopes, which
 * each triangle's first filler patches in: the light's fraction and
 * integer (DecGour, IntGour), or Z's fraction with the light's 8.8 in
 * one long (DecZBuf_AddGour) and Z's integer (IntZBuf), the sites of
 * the loop that follows a texel 0 or a hidden pixel (2).
 */
U8	*patch_Filler_TextureZGouraud_PtrCLUT = (U8*)0x12345678;
U32	patch_Filler_TextureZGouraud_RepMask = 0x12345678;
U32	patch_Filler_TextureZGouraud_DecGour = 0x12345678;
U8	patch_Filler_TextureZGouraud_IntGour = 0x12;
U8	*patch_Filler_TextureZGouraud_PtrMap = (U8*)0x12345678;

U8	*patch_Filler_TextureZGouraudChromaKey_PtrCLUT = (U8*)0x12345678;
U32	patch_Filler_TextureZGouraudChromaKey_RepMask = 0x12345678;
U32	patch_Filler_TextureZGouraudChromaKey_RepMask2 = 0x12345678;
U32	patch_Filler_TextureZGouraudChromaKey_DecGour = 0x12345678;
U32	patch_Filler_TextureZGouraudChromaKey_DecGour2 = 0x12345678;
U8	patch_Filler_TextureZGouraudChromaKey_IntGour = 0x12;
U8	patch_Filler_TextureZGouraudChromaKey_IntGour2 = 0x12;
U8	*patch_Filler_TextureZGouraudChromaKey_PtrMap = (U8*)0x12345678;
U8	*patch_Filler_TextureZGouraudChromaKey_PtrMap2 = (U8*)0x12345678;

U8	*patch_Filler_TextureZGouraudZBuf_PtrCLUT = (U8*)0x12345678;
U32	patch_Filler_TextureZGouraudZBuf_RepMask = 0x12345678;
U32	patch_Filler_TextureZGouraudZBuf_RepMask2 = 0x12345678;
U8	*patch_Filler_TextureZGouraudZBuf_PtrMap = (U8*)0x12345678;
U16	*patch_Filler_TextureZGouraudZBuf_PtrZBuffer = (U16*)0x12345678;
U16	*patch_Filler_TextureZGouraudZBuf_PtrZBuffer1 = (U16*)0x12345678;
U16	*patch_Filler_TextureZGouraudZBuf_PtrZBuffer2 = (U16*)0x12345678;
U32	patch_Filler_TextureZGouraudZBuf_DecZBuf_AddGour = 0x12345678;
U32	patch_Filler_TextureZGouraudZBuf_DecZBuf_AddGour2 = 0x12345678;
U32	patch_Filler_TextureZGouraudZBuf_IntZBuf = 0x12345678;
U32	patch_Filler_TextureZGouraudZBuf_IntZBuf2 = 0x12345678;
U8	*patch_Filler_TextureZGouraudZBuf_PtrLog = (U8*)0x12345678;

U8	*patch_Filler_TextureZGouraudChromaKeyZBuf_PtrCLUT = (U8*)0x12345678;
U32	patch_Filler_TextureZGouraudChromaKeyZBuf_RepMask = 0x12345678;
U8	*patch_Filler_TextureZGouraudChromaKeyZBuf_PtrMap = (U8*)0x12345678;
U16	*patch_Filler_TextureZGouraudChromaKeyZBuf_PtrZBuffer = (U16*)0x12345678;
U16	*patch_Filler_TextureZGouraudChromaKeyZBuf_PtrZBuffer1 = (U16*)0x12345678;
U32	patch_Filler_TextureZGouraudChromaKeyZBuf_DecZBuf_AddGour = 0x12345678;
U32	patch_Filler_TextureZGouraudChromaKeyZBuf_IntZBuf = 0x12345678;
U8	*patch_Filler_TextureZGouraudChromaKeyZBuf_PtrLog = (U8*)0x12345678;

U8	*patch_Filler_TextureZGouraudNZW_PtrCLUT = (U8*)0x12345678;
U32	patch_Filler_TextureZGouraudNZW_RepMask = 0x12345678;
U32	patch_Filler_TextureZGouraudNZW_RepMask2 = 0x12345678;
U8	*patch_Filler_TextureZGouraudNZW_PtrMap = (U8*)0x12345678;
U16	*patch_Filler_TextureZGouraudNZW_PtrZBuffer = (U16*)0x12345678;
U16	*patch_Filler_TextureZGouraudNZW_PtrZBuffer2 = (U16*)0x12345678;
U32	patch_Filler_TextureZGouraudNZW_DecZBuf_AddGour = 0x12345678;
U32	patch_Filler_TextureZGouraudNZW_DecZBuf_AddGour2 = 0x12345678;
U32	patch_Filler_TextureZGouraudNZW_IntZBuf = 0x12345678;
U32	patch_Filler_TextureZGouraudNZW_IntZBuf2 = 0x12345678;
U8	*patch_Filler_TextureZGouraudNZW_PtrLog = (U8*)0x12345678;

U8	*patch_Filler_TextureZGouraudChromaKeyNZW_PtrCLUT = (U8*)0x12345678;
U32	patch_Filler_TextureZGouraudChromaKeyNZW_RepMask = 0x12345678;
U8	*patch_Filler_TextureZGouraudChromaKeyNZW_PtrMap = (U8*)0x12345678;
U16	*patch_Filler_TextureZGouraudChromaKeyNZW_PtrZBuffer = (U16*)0x12345678;
U32	patch_Filler_TextureZGouraudChromaKeyNZW_DecZBuf_AddGour = 0x12345678;
U32	patch_Filler_TextureZGouraudChromaKeyNZW_IntZBuf = 0x12345678;
U8	*patch_Filler_TextureZGouraudChromaKeyNZW_PtrLog = (U8*)0x12345678;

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
 * The CLUT's byte of the texel c in the line of the light's integer.
 * FIXED: LBA2.DOS and LBA2.EXE's Filler_TextureZGouraud and
 * Filler_TextureZGouraudChromaKey index the CLUT with all of EDX,
 * Cur_Gouraud shifted 8 bits down, whose third byte holds Cur_Gouraud's
 * fourth at a line's first section: a light of 2^24 or more reads past
 * the CLUT, where the game's lights of 16 bits stay. The assembly,
 * through movzx, and the C take the light's integer and the texel alone.
 */
static U8
lit(const U8 *clut, U8 light, U8 c)
{
	return clut[(U32)light<<8 | c];
}

/*
 * Filler_TextureZGouraud is polytzg.asm Filler_TextureZGouraud:
 * polytexz.asm's Filler_TextureZ, each texel through the CLUT's line of
 * the light, its integer stepped with the carry of its fraction.
 */
void
Filler_TextureZGouraud(U32 nblines, U32 xmin, U32 xmax)
{
	Wstack ws;
	U8 *line, *p;
	U32 n, u, v, uv, inc, t, gf, k;
	S32 w;
	U8 c, light;

	n = nblines + 1;
	Fill_CurY = (S32)((U32)Fill_CurY + n);
	line = Fill_CurOffLine;
	u = (U32)Fill_CurMapUMin;
	v = (U32)Fill_CurMapVMin;
	if (Fill_Patch == 1) {
		Fill_Patch = 0;
		patch_Filler_TextureZGouraud_PtrCLUT = PtrCLUTGouraud;
		patch_Filler_TextureZGouraud_RepMask = (U32)RepMask;
		patch_Filler_TextureZGouraud_DecGour = (U32)Fill_Gouraud_XSlope << 16;
		patch_Filler_TextureZGouraud_IntGour = (U8)((U32)Fill_Gouraud_XSlope >> 16);
		patch_Filler_TextureZGouraud_PtrMap = PtrMap;
		goto enter;
	}
	do {
		line += patch_Fill_VLTextureZGouraud1;
		xmin += (U32)Fill_LeftSlope;
		xmax += (U32)Fill_RightSlope;
		u += (U32)Fill_MapU_LeftSlope;
		v += (U32)Fill_MapV_LeftSlope;
		Fill_CurWMin = (S32)((U32)Fill_CurWMin + (U32)Fill_W_LeftSlope);
		Fill_CurGouraudMin = (S32)((U32)Fill_CurGouraudMin + (U32)Fill_Gouraud_LeftSlope);
	enter:
		w = (S32)(xmax >> 16) - (S32)(xmin >> 16);
		if (w <= 0)
			continue;
		p = line + (xmin >> 16);
		Cur_Gouraud = (U32)Fill_CurGouraudMin;
		lineinit(u, v, xmin, (U32)w, &ws);
		for (;;) {
			uv = section((U32)w, &ws, &inc);
			t = texel(uv) & (U32)RepMask;
			gf = Cur_Gouraud << 16;
			light = (U8)(Cur_Gouraud >> 16);
			k = w < PERSP_VALUE ? (U32)w : PERSP_VALUE;
			do {
				c = patch_Filler_TextureZGouraud_PtrMap[t];
				uv += inc;
				*p++ = lit(patch_Filler_TextureZGouraud_PtrCLUT, light, c);
				light = adc8(light, patch_Filler_TextureZGouraud_IntGour, &gf, patch_Filler_TextureZGouraud_DecGour);
				t = texel(uv) & patch_Filler_TextureZGouraud_RepMask;
			} while (--k != 0);
			if (w <= PERSP_VALUE)
				break;
			Cur_Gouraud = (U32)light<<16 | gf>>16;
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
 * Filler_TextureZGouraudChromaKey is polytzg.asm
 * Filler_TextureZGouraudChromaKey: Filler_TextureZGouraud, the texels 0
 * left out, a pixel's texel read at the site of the loop its pixel
 * before chose, the shown's or the hidden's.
 */
void
Filler_TextureZGouraudChromaKey(U32 nblines, U32 xmin, U32 xmax)
{
	Wstack ws;
	U8 *line, *p, *map;
	U32 n, u, v, uv, inc, t, gf, k;
	S32 w;
	U8 c, light;

	n = nblines + 1;
	Fill_CurY = (S32)((U32)Fill_CurY + n);
	line = Fill_CurOffLine;
	u = (U32)Fill_CurMapUMin;
	v = (U32)Fill_CurMapVMin;
	if (Fill_Patch == 1) {
		Fill_Patch = 0;
		patch_Filler_TextureZGouraudChromaKey_PtrCLUT = PtrCLUTGouraud;
		patch_Filler_TextureZGouraudChromaKey_RepMask = (U32)RepMask;
		patch_Filler_TextureZGouraudChromaKey_RepMask2 = (U32)RepMask;
		patch_Filler_TextureZGouraudChromaKey_DecGour = (U32)Fill_Gouraud_XSlope << 16;
		patch_Filler_TextureZGouraudChromaKey_DecGour2 = (U32)Fill_Gouraud_XSlope << 16;
		patch_Filler_TextureZGouraudChromaKey_IntGour = (U8)((U32)Fill_Gouraud_XSlope >> 16);
		patch_Filler_TextureZGouraudChromaKey_IntGour2 = (U8)((U32)Fill_Gouraud_XSlope >> 16);
		patch_Filler_TextureZGouraudChromaKey_PtrMap = PtrMap;
		patch_Filler_TextureZGouraudChromaKey_PtrMap2 = PtrMap;
		goto enter;
	}
	do {
		line += patch_Fill_VLTextureZGouraud2;
		xmin += (U32)Fill_LeftSlope;
		xmax += (U32)Fill_RightSlope;
		u += (U32)Fill_MapU_LeftSlope;
		v += (U32)Fill_MapV_LeftSlope;
		Fill_CurWMin = (S32)((U32)Fill_CurWMin + (U32)Fill_W_LeftSlope);
		Fill_CurGouraudMin = (S32)((U32)Fill_CurGouraudMin + (U32)Fill_Gouraud_LeftSlope);
	enter:
		w = (S32)(xmax >> 16) - (S32)(xmin >> 16);
		if (w <= 0)
			continue;
		p = line + (xmin >> 16);
		Cur_Gouraud = (U32)Fill_CurGouraudMin;
		lineinit(u, v, xmin, (U32)w, &ws);
		for (;;) {
			uv = section((U32)w, &ws, &inc);
			t = texel(uv) & (U32)RepMask;
			gf = Cur_Gouraud << 16;
			light = (U8)(Cur_Gouraud >> 16);
			k = w < PERSP_VALUE ? (U32)w : PERSP_VALUE;
			map = patch_Filler_TextureZGouraudChromaKey_PtrMap;
			do {
				c = map[t];
				uv += inc;
				if (c != 0) {
					*p = lit(patch_Filler_TextureZGouraudChromaKey_PtrCLUT, light, c);
					light = adc8(light, patch_Filler_TextureZGouraudChromaKey_IntGour, &gf,
						patch_Filler_TextureZGouraudChromaKey_DecGour);
					t = texel(uv) & patch_Filler_TextureZGouraudChromaKey_RepMask;
					map = patch_Filler_TextureZGouraudChromaKey_PtrMap;
				} else {
					light = adc8(light, patch_Filler_TextureZGouraudChromaKey_IntGour2, &gf,
						patch_Filler_TextureZGouraudChromaKey_DecGour2);
					t = texel(uv) & patch_Filler_TextureZGouraudChromaKey_RepMask2;
					map = patch_Filler_TextureZGouraudChromaKey_PtrMap2;
				}
				p++;
			} while (--k != 0);
			if (w <= PERSP_VALUE)
				break;
			Cur_Gouraud = (U32)light<<16 | gf>>16;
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
 * Filler_TextureZGouraudZBuf is polytzg.asm Filler_TextureZGouraudZBuf:
 * Filler_TextureZGouraud where the Z buffer holds Z or farther, Z written
 * there, the light's 8.8 stepped in one long with Z's fraction, its carry
 * running into the fraction, Z along the line from Fill_CurZBuf, a
 * pixel's Z buffer read at the site of the loop the pixel before chose,
 * the shown's or the hidden's.
 */
void
Filler_TextureZGouraudZBuf(U32 nblines, U32 xmin, U32 xmax)
{
	Wstack ws;
	U8 *line;
	U16 *zb;
	U32 n, u, v, uv, inc, t, off, e, zi, k;
	S32 w;
	U8 c;

	n = nblines + 1;
	Fill_CurY = (S32)((U32)Fill_CurY + n);
	line = Fill_CurOffLine;
	u = (U32)Fill_CurMapUMin;
	v = (U32)Fill_CurMapVMin;
	if (Fill_Patch == 1) {
		Fill_Patch = 0;
		patch_Filler_TextureZGouraudZBuf_PtrCLUT = PtrCLUTGouraud;
		patch_Filler_TextureZGouraudZBuf_RepMask = (U32)RepMask;
		patch_Filler_TextureZGouraudZBuf_RepMask2 = (U32)RepMask;
		patch_Filler_TextureZGouraudZBuf_PtrMap = PtrMap;
		patch_Filler_TextureZGouraudZBuf_PtrZBuffer = PtrZBuffer;
		patch_Filler_TextureZGouraudZBuf_PtrZBuffer1 = PtrZBuffer;
		patch_Filler_TextureZGouraudZBuf_PtrZBuffer2 = PtrZBuffer;
		patch_Filler_TextureZGouraudZBuf_DecZBuf_AddGour = (U32)Fill_ZBuf_XSlope<<24 | ((U32)Fill_Gouraud_XSlope>>8 & 0xffff);
		patch_Filler_TextureZGouraudZBuf_DecZBuf_AddGour2 = (U32)Fill_ZBuf_XSlope<<24 | ((U32)Fill_Gouraud_XSlope>>8 & 0xffff);
		patch_Filler_TextureZGouraudZBuf_IntZBuf = (U32)Fill_ZBuf_XSlope >> 8;
		patch_Filler_TextureZGouraudZBuf_IntZBuf2 = (U32)Fill_ZBuf_XSlope >> 8;
		patch_Filler_TextureZGouraudZBuf_PtrLog = Log;
		goto enter;
	}
	do {
		line += patch_Fill_VLTextureZGouraud3;
		xmin += (U32)Fill_LeftSlope;
		xmax += (U32)Fill_RightSlope;
		u += (U32)Fill_MapU_LeftSlope;
		v += (U32)Fill_MapV_LeftSlope;
		Fill_CurWMin = (S32)((U32)Fill_CurWMin + (U32)Fill_W_LeftSlope);
		Fill_CurGouraudMin = (S32)((U32)Fill_CurGouraudMin + (U32)Fill_Gouraud_LeftSlope);
		Fill_CurZBufMin = (S32)((U32)Fill_CurZBufMin + (U32)Fill_ZBuf_LeftSlope);
	enter:
		w = (S32)(xmax >> 16) - (S32)(xmin >> 16);
		if (w <= 0)
			continue;
		Cur_Gouraud = (U32)Fill_CurGouraudMin;
		Fill_CurZBuf = Fill_CurZBufMin;
		off = logoff(line + (xmin >> 16));
		lineinit(u, v, xmin, (U32)w, &ws);
		for (;;) {
			uv = section((U32)w, &ws, &inc);
			t = texel(uv) & (U32)RepMask;
			k = w < PERSP_VALUE ? (U32)w : PERSP_VALUE;
			e = Cur_Gouraud>>8 | (U32)Fill_CurZBuf<<24;
			zi = (U32)Fill_CurZBuf >> 8;
			zb = patch_Filler_TextureZGouraudZBuf_PtrZBuffer;
			do {
				if (zb[off] >= (U16)zi) {
					c = patch_Filler_TextureZGouraudZBuf_PtrMap[t];
					uv += inc;
					patch_Filler_TextureZGouraudZBuf_PtrZBuffer1[off] = (U16)zi;
					patch_Filler_TextureZGouraudZBuf_PtrLog[off] =
						patch_Filler_TextureZGouraudZBuf_PtrCLUT[(e & 0xff00) | c];
					off++;
					zstep(&zi, &e, patch_Filler_TextureZGouraudZBuf_IntZBuf,
						patch_Filler_TextureZGouraudZBuf_DecZBuf_AddGour);
					t = texel(uv) & patch_Filler_TextureZGouraudZBuf_RepMask;
					zb = patch_Filler_TextureZGouraudZBuf_PtrZBuffer;
				} else {
					uv += inc;
					off++;
					zstep(&zi, &e, patch_Filler_TextureZGouraudZBuf_IntZBuf2,
						patch_Filler_TextureZGouraudZBuf_DecZBuf_AddGour2);
					t = texel(uv) & patch_Filler_TextureZGouraudZBuf_RepMask2;
					zb = patch_Filler_TextureZGouraudZBuf_PtrZBuffer2;
				}
			} while (--k != 0);
			if (w <= PERSP_VALUE)
				break;
			Cur_Gouraud = e << 8;
			Fill_CurZBuf = (S32)(e >> 24 | zi << 8);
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
 * Filler_TextureZGouraudChromaKeyZBuf is polytzg.asm
 * Filler_TextureZGouraudChromaKeyZBuf: Filler_TextureZGouraudZBuf in one
 * loop, the texels 0 left out.
 */
void
Filler_TextureZGouraudChromaKeyZBuf(U32 nblines, U32 xmin, U32 xmax)
{
	Wstack ws;
	U8 *line;
	U32 n, u, v, uv, inc, t, off, e, zi, k;
	S32 w;
	U8 c;

	n = nblines + 1;
	Fill_CurY = (S32)((U32)Fill_CurY + n);
	line = Fill_CurOffLine;
	u = (U32)Fill_CurMapUMin;
	v = (U32)Fill_CurMapVMin;
	if (Fill_Patch == 1) {
		Fill_Patch = 0;
		patch_Filler_TextureZGouraudChromaKeyZBuf_PtrCLUT = PtrCLUTGouraud;
		patch_Filler_TextureZGouraudChromaKeyZBuf_RepMask = (U32)RepMask;
		patch_Filler_TextureZGouraudChromaKeyZBuf_PtrMap = PtrMap;
		patch_Filler_TextureZGouraudChromaKeyZBuf_PtrZBuffer = PtrZBuffer;
		patch_Filler_TextureZGouraudChromaKeyZBuf_PtrZBuffer1 = PtrZBuffer;
		patch_Filler_TextureZGouraudChromaKeyZBuf_DecZBuf_AddGour = (U32)Fill_ZBuf_XSlope<<24 | ((U32)Fill_Gouraud_XSlope>>8 & 0xffff);
		patch_Filler_TextureZGouraudChromaKeyZBuf_IntZBuf = (U32)Fill_ZBuf_XSlope >> 8;
		patch_Filler_TextureZGouraudChromaKeyZBuf_PtrLog = Log;
		goto enter;
	}
	do {
		line += patch_Fill_VLTextureZGouraud4;
		xmin += (U32)Fill_LeftSlope;
		xmax += (U32)Fill_RightSlope;
		u += (U32)Fill_MapU_LeftSlope;
		v += (U32)Fill_MapV_LeftSlope;
		Fill_CurWMin = (S32)((U32)Fill_CurWMin + (U32)Fill_W_LeftSlope);
		Fill_CurGouraudMin = (S32)((U32)Fill_CurGouraudMin + (U32)Fill_Gouraud_LeftSlope);
		Fill_CurZBufMin = (S32)((U32)Fill_CurZBufMin + (U32)Fill_ZBuf_LeftSlope);
	enter:
		w = (S32)(xmax >> 16) - (S32)(xmin >> 16);
		if (w <= 0)
			continue;
		Cur_Gouraud = (U32)Fill_CurGouraudMin;
		Fill_CurZBuf = Fill_CurZBufMin;
		off = logoff(line + (xmin >> 16));
		lineinit(u, v, xmin, (U32)w, &ws);
		for (;;) {
			uv = section((U32)w, &ws, &inc);
			t = texel(uv) & (U32)RepMask;
			k = w < PERSP_VALUE ? (U32)w : PERSP_VALUE;
			e = Cur_Gouraud>>8 | (U32)Fill_CurZBuf<<24;
			zi = (U32)Fill_CurZBuf >> 8;
			do {
				c = patch_Filler_TextureZGouraudChromaKeyZBuf_PtrMap[t];
				uv += inc;
				if (c != 0 && patch_Filler_TextureZGouraudChromaKeyZBuf_PtrZBuffer[off] >= (U16)zi) {
					patch_Filler_TextureZGouraudChromaKeyZBuf_PtrZBuffer1[off] = (U16)zi;
					patch_Filler_TextureZGouraudChromaKeyZBuf_PtrLog[off] =
						patch_Filler_TextureZGouraudChromaKeyZBuf_PtrCLUT[(e & 0xff00) | c];
				}
				off++;
				zstep(&zi, &e, patch_Filler_TextureZGouraudChromaKeyZBuf_IntZBuf,
					patch_Filler_TextureZGouraudChromaKeyZBuf_DecZBuf_AddGour);
				t = texel(uv) & patch_Filler_TextureZGouraudChromaKeyZBuf_RepMask;
			} while (--k != 0);
			if (w <= PERSP_VALUE)
				break;
			Cur_Gouraud = e << 8;
			Fill_CurZBuf = (S32)(e >> 24 | zi << 8);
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

/* Filler_TextureZGouraudNZW is polytzg.asm Filler_TextureZGouraudNZW: Filler_TextureZGouraudZBuf, the Z buffer read alone */
void
Filler_TextureZGouraudNZW(U32 nblines, U32 xmin, U32 xmax)
{
	Wstack ws;
	U8 *line;
	U16 *zb;
	U32 n, u, v, uv, inc, t, off, e, zi, k;
	S32 w;
	U8 c;

	n = nblines + 1;
	Fill_CurY = (S32)((U32)Fill_CurY + n);
	line = Fill_CurOffLine;
	u = (U32)Fill_CurMapUMin;
	v = (U32)Fill_CurMapVMin;
	if (Fill_Patch == 1) {
		Fill_Patch = 0;
		patch_Filler_TextureZGouraudNZW_PtrCLUT = PtrCLUTGouraud;
		patch_Filler_TextureZGouraudNZW_RepMask = (U32)RepMask;
		patch_Filler_TextureZGouraudNZW_RepMask2 = (U32)RepMask;
		patch_Filler_TextureZGouraudNZW_PtrMap = PtrMap;
		patch_Filler_TextureZGouraudNZW_PtrZBuffer = PtrZBuffer;
		patch_Filler_TextureZGouraudNZW_PtrZBuffer2 = PtrZBuffer;
		patch_Filler_TextureZGouraudNZW_DecZBuf_AddGour = (U32)Fill_ZBuf_XSlope<<24 | ((U32)Fill_Gouraud_XSlope>>8 & 0xffff);
		patch_Filler_TextureZGouraudNZW_DecZBuf_AddGour2 = (U32)Fill_ZBuf_XSlope<<24 | ((U32)Fill_Gouraud_XSlope>>8 & 0xffff);
		patch_Filler_TextureZGouraudNZW_IntZBuf = (U32)Fill_ZBuf_XSlope >> 8;
		patch_Filler_TextureZGouraudNZW_IntZBuf2 = (U32)Fill_ZBuf_XSlope >> 8;
		patch_Filler_TextureZGouraudNZW_PtrLog = Log;
		goto enter;
	}
	do {
		line += patch_Fill_VLTextureZGouraud5;
		xmin += (U32)Fill_LeftSlope;
		xmax += (U32)Fill_RightSlope;
		u += (U32)Fill_MapU_LeftSlope;
		v += (U32)Fill_MapV_LeftSlope;
		Fill_CurWMin = (S32)((U32)Fill_CurWMin + (U32)Fill_W_LeftSlope);
		Fill_CurGouraudMin = (S32)((U32)Fill_CurGouraudMin + (U32)Fill_Gouraud_LeftSlope);
		Fill_CurZBufMin = (S32)((U32)Fill_CurZBufMin + (U32)Fill_ZBuf_LeftSlope);
	enter:
		w = (S32)(xmax >> 16) - (S32)(xmin >> 16);
		if (w <= 0)
			continue;
		Cur_Gouraud = (U32)Fill_CurGouraudMin;
		Fill_CurZBuf = Fill_CurZBufMin;
		off = logoff(line + (xmin >> 16));
		lineinit(u, v, xmin, (U32)w, &ws);
		for (;;) {
			uv = section((U32)w, &ws, &inc);
			t = texel(uv) & (U32)RepMask;
			k = w < PERSP_VALUE ? (U32)w : PERSP_VALUE;
			e = Cur_Gouraud>>8 | (U32)Fill_CurZBuf<<24;
			zi = (U32)Fill_CurZBuf >> 8;
			zb = patch_Filler_TextureZGouraudNZW_PtrZBuffer;
			do {
				if (zb[off] >= (U16)zi) {
					c = patch_Filler_TextureZGouraudNZW_PtrMap[t];
					uv += inc;
					patch_Filler_TextureZGouraudNZW_PtrLog[off] = patch_Filler_TextureZGouraudNZW_PtrCLUT[(e & 0xff00) | c];
					off++;
					zstep(&zi, &e, patch_Filler_TextureZGouraudNZW_IntZBuf, patch_Filler_TextureZGouraudNZW_DecZBuf_AddGour);
					t = texel(uv) & patch_Filler_TextureZGouraudNZW_RepMask;
					zb = patch_Filler_TextureZGouraudNZW_PtrZBuffer;
				} else {
					uv += inc;
					off++;
					zstep(&zi, &e, patch_Filler_TextureZGouraudNZW_IntZBuf2, patch_Filler_TextureZGouraudNZW_DecZBuf_AddGour2);
					t = texel(uv) & patch_Filler_TextureZGouraudNZW_RepMask2;
					zb = patch_Filler_TextureZGouraudNZW_PtrZBuffer2;
				}
			} while (--k != 0);
			if (w <= PERSP_VALUE)
				break;
			Cur_Gouraud = e << 8;
			Fill_CurZBuf = (S32)(e >> 24 | zi << 8);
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
 * Filler_TextureZGouraudChromaKeyNZW is polytzg.asm
 * Filler_TextureZGouraudChromaKeyNZW: Filler_TextureZGouraudChromaKeyZBuf,
 * the Z buffer read alone.
 */
void
Filler_TextureZGouraudChromaKeyNZW(U32 nblines, U32 xmin, U32 xmax)
{
	Wstack ws;
	U8 *line;
	U32 n, u, v, uv, inc, t, off, e, zi, k;
	S32 w;
	U8 c;

	n = nblines + 1;
	Fill_CurY = (S32)((U32)Fill_CurY + n);
	line = Fill_CurOffLine;
	u = (U32)Fill_CurMapUMin;
	v = (U32)Fill_CurMapVMin;
	if (Fill_Patch == 1) {
		Fill_Patch = 0;
		patch_Filler_TextureZGouraudChromaKeyNZW_PtrCLUT = PtrCLUTGouraud;
		patch_Filler_TextureZGouraudChromaKeyNZW_RepMask = (U32)RepMask;
		patch_Filler_TextureZGouraudChromaKeyNZW_PtrMap = PtrMap;
		patch_Filler_TextureZGouraudChromaKeyNZW_PtrZBuffer = PtrZBuffer;
		patch_Filler_TextureZGouraudChromaKeyNZW_DecZBuf_AddGour = (U32)Fill_ZBuf_XSlope<<24 | ((U32)Fill_Gouraud_XSlope>>8 & 0xffff);
		patch_Filler_TextureZGouraudChromaKeyNZW_IntZBuf = (U32)Fill_ZBuf_XSlope >> 8;
		patch_Filler_TextureZGouraudChromaKeyNZW_PtrLog = Log;
		goto enter;
	}
	do {
		line += patch_Fill_VLTextureZGouraud6;
		xmin += (U32)Fill_LeftSlope;
		xmax += (U32)Fill_RightSlope;
		u += (U32)Fill_MapU_LeftSlope;
		v += (U32)Fill_MapV_LeftSlope;
		Fill_CurWMin = (S32)((U32)Fill_CurWMin + (U32)Fill_W_LeftSlope);
		Fill_CurGouraudMin = (S32)((U32)Fill_CurGouraudMin + (U32)Fill_Gouraud_LeftSlope);
		Fill_CurZBufMin = (S32)((U32)Fill_CurZBufMin + (U32)Fill_ZBuf_LeftSlope);
	enter:
		w = (S32)(xmax >> 16) - (S32)(xmin >> 16);
		if (w <= 0)
			continue;
		Cur_Gouraud = (U32)Fill_CurGouraudMin;
		Fill_CurZBuf = Fill_CurZBufMin;
		off = logoff(line + (xmin >> 16));
		lineinit(u, v, xmin, (U32)w, &ws);
		for (;;) {
			uv = section((U32)w, &ws, &inc);
			t = texel(uv) & (U32)RepMask;
			k = w < PERSP_VALUE ? (U32)w : PERSP_VALUE;
			e = Cur_Gouraud>>8 | (U32)Fill_CurZBuf<<24;
			zi = (U32)Fill_CurZBuf >> 8;
			do {
				c = patch_Filler_TextureZGouraudChromaKeyNZW_PtrMap[t];
				uv += inc;
				if (c != 0 && patch_Filler_TextureZGouraudChromaKeyNZW_PtrZBuffer[off] >= (U16)zi)
					patch_Filler_TextureZGouraudChromaKeyNZW_PtrLog[off] =
						patch_Filler_TextureZGouraudChromaKeyNZW_PtrCLUT[(e & 0xff00) | c];
				off++;
				zstep(&zi, &e, patch_Filler_TextureZGouraudChromaKeyNZW_IntZBuf,
					patch_Filler_TextureZGouraudChromaKeyNZW_DecZBuf_AddGour);
				t = texel(uv) & patch_Filler_TextureZGouraudChromaKeyNZW_RepMask;
			} while (--k != 0);
			if (w <= PERSP_VALUE)
				break;
			Cur_Gouraud = e << 8;
			Fill_CurZBuf = (S32)(e >> 24 | zi << 8);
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
