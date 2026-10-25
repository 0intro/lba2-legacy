#include <stdint.h>
#include <system/adeline.h>
#include <svga/logphys.h>
#include <polygon/poly.h>
#include <polygon/filler.h>
#include <polygon/fillstep.h>

/*
 * polytext.asm's fillers of a texture: its 256 by 256 bytes at PtrMap,
 * the texel at U and V's integers ANDed with RepMask, U and V 8.16 from
 * Fill_CurMapUMin and Fill_CurMapVMin, by Fill_MapU_LeftSlope and
 * Fill_MapV_LeftSlope down and Fill_MapU_XSlope and Fill_MapV_XSlope
 * across. Their assembly first reads the bytes of each long line, to
 * load them into the cache, and the C leaves those reads out.
 */

/* the integers of the slopes across, U's in the low byte, V's in the next, as each triangle's first filler sets them */
U32	Precalc_Inc;

/* the lines' steps SetScreenPitch patches */
U32	patch_Fill_VLTexture1 = SIZE_VIDEOLINE;
U32	patch_Fill_VLTexture2 = SIZE_VIDEOLINE;
U32	patch_Fill_VLTexture3 = SIZE_VIDEOLINE;
U32	patch_Fill_VLTexture4 = SIZE_VIDEOLINE;
U32	patch_Fill_VLTexture5 = SIZE_VIDEOLINE;
U32	patch_Fill_VLTexture6 = SIZE_VIDEOLINE;
U32	patch_Fill_VLTexture7 = SIZE_VIDEOLINE;
U32	patch_Fill_VLTexture8 = SIZE_VIDEOLINE;
U32	patch_Fill_VLTexture9 = SIZE_VIDEOLINE;
U32	patch_Fill_VLTexture10 = SIZE_VIDEOLINE;
U32	patch_Fill_VLTexture11 = SIZE_VIDEOLINE;
U32	patch_Fill_VLTexture12 = SIZE_VIDEOLINE;
U32	patch_Fill_VLTexture13 = SIZE_VIDEOLINE;
U32	patch_Fill_VLTexture14 = SIZE_VIDEOLINE;
U32	patch_Fill_VLTexture15 = SIZE_VIDEOLINE;
U32	patch_Fill_VLTexture16 = SIZE_VIDEOLINE;
U32	patch_Fill_VLTexture17 = SIZE_VIDEOLINE;
U32	patch_Fill_VLTexture18 = SIZE_VIDEOLINE;

/*
 * The slopes, the texture, the CLUT, the Z buffer and the screen, which
 * each triangle's first filler patches in: the fractions of U's and V's
 * slopes across (DecMapU, DecMapV), their integers (IntMapU, IntMapV),
 * Z's slope's (DecZBuf, IntZBuf), U's fraction and Z's integer in one
 * long (DecMapUIntZBuf).
 */
U32	patch_Filler_Texture_DecMapU = 0x12345678;
U32	patch_Filler_Texture_DecMapV = 0x12345678;
U32	patch_Filler_Texture_RepMask = 0x12345678;

U8	*patch_Filler_TextureFlat_PtrCLUT = (U8*)0x12345678;
U8	*patch_Filler_TextureFlat_PtrMap = (U8*)0x12345678;
U32	patch_Filler_TextureFlat_DecMapU = 0x12345678;
U32	patch_Filler_TextureFlat_DecMapV = 0x12345678;
U32	patch_Filler_TextureFlat_RepMask = 0x12345678;

U32	patch_Filler_TextureChromaKey_DecMapU = 0x12345678;
U32	patch_Filler_TextureChromaKey_DecMapV = 0x12345678;
U32	patch_Filler_TextureChromaKey_RepMask = 0x12345678;

U8	*patch_Filler_TextureFlatChromaKey_PtrCLUT = (U8*)0x12345678;
U8	*patch_Filler_TextureFlatChromaKey_PtrMap = (U8*)0x12345678;
U32	patch_Filler_TextureFlatChromaKey_DecMapU = 0x12345678;
U32	patch_Filler_TextureFlatChromaKey_DecMapV = 0x12345678;
U32	patch_Filler_TextureFlatChromaKey_RepMask = 0x12345678;

U8	*patch_Filler_TextureFog_PtrMap = (U8*)0x12345678;
U32	patch_Filler_TextureFog_DecMapU = 0x12345678;
U32	patch_Filler_TextureFog_DecMapV = 0x12345678;
U32	patch_Filler_TextureFog_RepMask = 0x12345678;

U8	*patch_Filler_TextureChromaKeyFog_PtrMap = (U8*)0x12345678;
U32	patch_Filler_TextureChromaKeyFog_DecMapU = 0x12345678;
U32	patch_Filler_TextureChromaKeyFog_DecMapV = 0x12345678;
U32	patch_Filler_TextureChromaKeyFog_RepMask = 0x12345678;

U8	*patch_Filler_TextureZBuf_PtrMap = (U8*)0x12345678;
U32	patch_Filler_TextureZBuf_DecMapU = 0x12345678;
U32	patch_Filler_TextureZBuf_DecMapV = 0x12345678;
U32	patch_Filler_TextureZBuf_RepMask = 0x12345678;
U8	patch_Filler_TextureZBuf_IntMapU = 12;
U16	*patch_Filler_TextureZBuf_PtrZBuffer = (U16*)0x12345678;
U16	*patch_Filler_TextureZBuf_PtrZBuffer1 = (U16*)0x12345678;
U32	patch_Filler_TextureZBuf_DecZBuf = 0x12345678;
U32	patch_Filler_TextureZBuf_IntZBuf = 0x12345678;
U8	*patch_Filler_TextureZBuf_PtrLog = (U8*)0x12345678;

U8	*patch_Filler_TextureChromaKeyZBuf_PtrMap = (U8*)0x12345678;
U32	patch_Filler_TextureChromaKeyZBuf_DecMapU = 0x12345678;
U32	patch_Filler_TextureChromaKeyZBuf_DecMapV = 0x12345678;
U32	patch_Filler_TextureChromaKeyZBuf_RepMask = 0x12345678;
U8	patch_Filler_TextureChromaKeyZBuf_IntMapU = 12;
U16	*patch_Filler_TextureChromaKeyZBuf_PtrZBuffer = (U16*)0x12345678;
U16	*patch_Filler_TextureChromaKeyZBuf_PtrZBuffer1 = (U16*)0x12345678;
U32	patch_Filler_TextureChromaKeyZBuf_DecZBuf = 0x12345678;
U32	patch_Filler_TextureChromaKeyZBuf_IntZBuf = 0x12345678;
U8	*patch_Filler_TextureChromaKeyZBuf_PtrLog = (U8*)0x12345678;

U8	*patch_Filler_TextureFlatZBuf_PtrCLUT = (U8*)0x12345678;
U8	*patch_Filler_TextureFlatZBuf_PtrMap = (U8*)0x12345678;
U32	patch_Filler_TextureFlatZBuf_DecMapV = 0x12345678;
U32	patch_Filler_TextureFlatZBuf_RepMask = 0x12345678;
U8	patch_Filler_TextureFlatZBuf_IntMapU = 0x12;
U8	patch_Filler_TextureFlatZBuf_IntMapV = 0x12;
U16	*patch_Filler_TextureFlatZBuf_PtrZBuffer = (U16*)0x12345678;
U16	*patch_Filler_TextureFlatZBuf_PtrZBuffer1 = (U16*)0x12345678;
U32	patch_Filler_TextureFlatZBuf_DecZBuf = 0x12345678;
U8	*patch_Filler_TextureFlatZBuf_PtrLog = (U8*)0x12345678;
U32	patch_Filler_TextureFlatZBuf_DecMapUIntZBuf = 0x12345678;

U8	*patch_Filler_TextureFlatChromaKeyZBuf_PtrCLUT = (U8*)0x12345678;
U8	*patch_Filler_TextureFlatChromaKeyZBuf_PtrMap = (U8*)0x12345678;
U32	patch_Filler_TextureFlatChromaKeyZBuf_DecMapV = 0x12345678;
U32	patch_Filler_TextureFlatChromaKeyZBuf_RepMask = 0x12345678;
U8	patch_Filler_TextureFlatChromaKeyZBuf_IntMapU = 0x12;
U8	patch_Filler_TextureFlatChromaKeyZBuf_IntMapV = 0x12;
U16	*patch_Filler_TextureFlatChromaKeyZBuf_PtrZBuffer = (U16*)0x12345678;
U16	*patch_Filler_TextureFlatChromaKeyZBuf_PtrZBuffer1 = (U16*)0x12345678;
U32	patch_Filler_TextureFlatChromaKeyZBuf_DecZBuf = 0x12345678;
U8	*patch_Filler_TextureFlatChromaKeyZBuf_PtrLog = (U8*)0x12345678;
U32	patch_Filler_TextureFlatChromaKeyZBuf_DecMapUIntZBuf = 0x12345678;

U8	*patch_Filler_TextureFogZBuf_PtrMap = (U8*)0x12345678;
U32	patch_Filler_TextureFogZBuf_DecMapV = 0x12345678;
U32	patch_Filler_TextureFogZBuf_RepMask = 0x12345678;
U8	patch_Filler_TextureFogZBuf_IntMapU = 0x12;
U8	patch_Filler_TextureFogZBuf_IntMapV = 0x12;
U16	*patch_Filler_TextureFogZBuf_PtrZBuffer = (U16*)0x12345678;
U16	*patch_Filler_TextureFogZBuf_PtrZBuffer1 = (U16*)0x12345678;
U32	patch_Filler_TextureFogZBuf_DecZBuf = 0x12345678;
U8	*patch_Filler_TextureFogZBuf_PtrLog = (U8*)0x12345678;
U32	patch_Filler_TextureFogZBuf_DecMapUIntZBuf = 0x12345678;

U8	*patch_Filler_TextureChromaKeyFogZBuf_PtrMap = (U8*)0x12345678;
U32	patch_Filler_TextureChromaKeyFogZBuf_DecMapV = 0x12345678;
U32	patch_Filler_TextureChromaKeyFogZBuf_RepMask = 0x12345678;
U8	patch_Filler_TextureChromaKeyFogZBuf_IntMapU = 0x12;
U8	patch_Filler_TextureChromaKeyFogZBuf_IntMapV = 0x12;
U16	*patch_Filler_TextureChromaKeyFogZBuf_PtrZBuffer = (U16*)0x12345678;
U16	*patch_Filler_TextureChromaKeyFogZBuf_PtrZBuffer1 = (U16*)0x12345678;
U32	patch_Filler_TextureChromaKeyFogZBuf_DecZBuf = 0x12345678;
U8	*patch_Filler_TextureChromaKeyFogZBuf_PtrLog = (U8*)0x12345678;
U32	patch_Filler_TextureChromaKeyFogZBuf_DecMapUIntZBuf = 0x12345678;

U8	*patch_Filler_TextureNZW_PtrMap = (U8*)0x12345678;
U32	patch_Filler_TextureNZW_DecMapU = 0x12345678;
U32	patch_Filler_TextureNZW_DecMapV = 0x12345678;
U32	patch_Filler_TextureNZW_RepMask = 0x12345678;
U8	patch_Filler_TextureNZW_IntMapU = 12;
U16	*patch_Filler_TextureNZW_PtrZBuffer = (U16*)0x12345678;
U32	patch_Filler_TextureNZW_DecZBuf = 0x12345678;
U32	patch_Filler_TextureNZW_IntZBuf = 0x12345678;
U8	*patch_Filler_TextureNZW_PtrLog = (U8*)0x12345678;

U8	*patch_Filler_TextureChromaKeyNZW_PtrMap = (U8*)0x12345678;
U32	patch_Filler_TextureChromaKeyNZW_DecMapU = 0x12345678;
U32	patch_Filler_TextureChromaKeyNZW_DecMapV = 0x12345678;
U32	patch_Filler_TextureChromaKeyNZW_RepMask = 0x12345678;
U8	patch_Filler_TextureChromaKeyNZW_IntMapU = 12;
U16	*patch_Filler_TextureChromaKeyNZW_PtrZBuffer = (U16*)0x12345678;
U32	patch_Filler_TextureChromaKeyNZW_DecZBuf = 0x12345678;
U32	patch_Filler_TextureChromaKeyNZW_IntZBuf = 0x12345678;
U8	*patch_Filler_TextureChromaKeyNZW_PtrLog = (U8*)0x12345678;

U8	*patch_Filler_TextureFlatNZW_PtrCLUT = (U8*)0x12345678;
U8	*patch_Filler_TextureFlatNZW_PtrMap = (U8*)0x12345678;
U32	patch_Filler_TextureFlatNZW_DecMapV = 0x12345678;
U32	patch_Filler_TextureFlatNZW_RepMask = 0x12345678;
U8	patch_Filler_TextureFlatNZW_IntMapU = 0x12;
U8	patch_Filler_TextureFlatNZW_IntMapV = 0x12;
U16	*patch_Filler_TextureFlatNZW_PtrZBuffer = (U16*)0x12345678;
U32	patch_Filler_TextureFlatNZW_DecZBuf = 0x12345678;
U8	*patch_Filler_TextureFlatNZW_PtrLog = (U8*)0x12345678;
U32	patch_Filler_TextureFlatNZW_DecMapUIntZBuf = 0x12345678;

U8	*patch_Filler_TextureFlatChromaKeyNZW_PtrCLUT = (U8*)0x12345678;
U8	*patch_Filler_TextureFlatChromaKeyNZW_PtrMap = (U8*)0x12345678;
U32	patch_Filler_TextureFlatChromaKeyNZW_DecMapV = 0x12345678;
U32	patch_Filler_TextureFlatChromaKeyNZW_RepMask = 0x12345678;
U8	patch_Filler_TextureFlatChromaKeyNZW_IntMapU = 0x12;
U8	patch_Filler_TextureFlatChromaKeyNZW_IntMapV = 0x12;
U16	*patch_Filler_TextureFlatChromaKeyNZW_PtrZBuffer = (U16*)0x12345678;
U32	patch_Filler_TextureFlatChromaKeyNZW_DecZBuf = 0x12345678;
U8	*patch_Filler_TextureFlatChromaKeyNZW_PtrLog = (U8*)0x12345678;
U32	patch_Filler_TextureFlatChromaKeyNZW_DecMapUIntZBuf = 0x12345678;

U8	*patch_Filler_TextureFogNZW_PtrMap = (U8*)0x12345678;
U32	patch_Filler_TextureFogNZW_DecMapV = 0x12345678;
U32	patch_Filler_TextureFogNZW_RepMask = 0x12345678;
U8	patch_Filler_TextureFogNZW_IntMapU = 0x12;
U8	patch_Filler_TextureFogNZW_IntMapV = 0x12;
U16	*patch_Filler_TextureFogNZW_PtrZBuffer = (U16*)0x12345678;
U32	patch_Filler_TextureFogNZW_DecZBuf = 0x12345678;
U8	*patch_Filler_TextureFogNZW_PtrLog = (U8*)0x12345678;
U32	patch_Filler_TextureFogNZW_DecMapUIntZBuf = 0x12345678;

U8	*patch_Filler_TextureChromaKeyFogNZW_PtrMap = (U8*)0x12345678;
U32	patch_Filler_TextureChromaKeyFogNZW_DecMapV = 0x12345678;
U32	patch_Filler_TextureChromaKeyFogNZW_RepMask = 0x12345678;
U8	patch_Filler_TextureChromaKeyFogNZW_IntMapU = 0x12;
U8	patch_Filler_TextureChromaKeyFogNZW_IntMapV = 0x12;
U16	*patch_Filler_TextureChromaKeyFogNZW_PtrZBuffer = (U16*)0x12345678;
U32	patch_Filler_TextureChromaKeyFogNZW_DecZBuf = 0x12345678;
U8	*patch_Filler_TextureChromaKeyFogNZW_PtrLog = (U8*)0x12345678;
U32	patch_Filler_TextureChromaKeyFogNZW_DecMapUIntZBuf = 0x12345678;

/*
 * U or V at a long line's first pixel: x moved by the slope s times
 * 0xffff less xmin's fraction, as the fillers start the lines of more
 * than 16 pixels.
 */
static U32
mapstart(U32 x, U32 xmin, U32 s)
{
	return x + (U32)((uint64_t)((int64_t)(S32)((xmin & 0xffff) ^ 0xffff) * (S32)s) >> 16);
}

/* the texel's index of U and V 8.16: V's integer in the high byte, U's in the low */
static U32
texel(U32 u, U32 v)
{
	return (v >> 8 & 0xff00) | (u >> 16 & 0xff);
}

/* the texel's index stepped: its U byte by ui and its V byte by vi, each carried from its fraction */
static U32
texstep(U32 t, U8 ui, U32 *uf, U32 duf, U8 vi, U32 *vf, U32 dvf)
{
	U8 tl, th;

	tl = adc8((U8)t, ui, uf, duf);
	th = adc8((U8)(t >> 8), vi, vf, dvf);
	return (t & ~0xffffu) | (U32)th<<8 | tl;
}

/* the screen's offset of p, from Log, as the fillers of the Z buffer address both by it */
static U32
logoff(const U8 *p)
{
	return (U32)(p - (U8*)Log);
}

/* Filler_Texture is polytext.asm Filler_Texture: each pixel the texel */
void
Filler_Texture(U32 nblines, U32 xmin, U32 xmax)
{
	U8 *line, *p, *map;
	U32 n, u, v, ul, vl, uf, vf, t;
	S32 w;
	U8 c, ui, vi;

	n = nblines + 1;
	Fill_CurY = (S32)((U32)Fill_CurY + n);
	line = Fill_CurOffLine;
	u = (U32)Fill_CurMapUMin;
	v = (U32)Fill_CurMapVMin;
	if (Fill_Patch == 1) {
		Fill_Patch = 0;
		patch_Filler_Texture_DecMapU = (U32)Fill_MapU_XSlope << 16;
		patch_Filler_Texture_DecMapV = (U32)Fill_MapV_XSlope << 16;
		patch_Filler_Texture_RepMask = (U32)RepMask;
		Precalc_Inc = ((U32)Fill_MapU_XSlope >> 16 & 0xff) | ((U32)Fill_MapV_XSlope & 0xff0000) >> 8;
		goto enter;
	}
	do {
		line += patch_Fill_VLTexture1;
		xmin += (U32)Fill_LeftSlope;
		xmax += (U32)Fill_RightSlope;
		u += (U32)Fill_MapU_LeftSlope;
		v += (U32)Fill_MapV_LeftSlope;
	enter:
		w = (S32)(xmax >> 16) - (S32)(xmin >> 16);
		if (w <= 0)
			continue;
		p = line + (xmin >> 16);
		ul = u;
		vl = v;
		if (w > 16) {
			ul = mapstart(u, xmin, (U32)Fill_MapU_XSlope);
			vl = mapstart(v, xmin, (U32)Fill_MapV_XSlope);
		}
		t = texel(ul, vl) & (U32)RepMask;
		uf = ul << 16;
		vf = vl << 16;
		ui = (U8)Precalc_Inc;
		vi = (U8)(Precalc_Inc >> 8);
		map = PtrMap;
		do {
			c = map[t];
			t = texstep(t, ui, &uf, patch_Filler_Texture_DecMapU, vi, &vf, patch_Filler_Texture_DecMapV);
			*p = c;
			p++;
			t &= patch_Filler_Texture_RepMask;
		} while (--w != 0);
	} while (--n != 0);
	Fill_CurXMin = xmin;
	Fill_CurXMax = xmax;
	Fill_CurOffLine = line;
	Fill_CurMapUMin = (S32)u;
	Fill_CurMapVMin = (S32)v;
}

/*
 * Filler_TextureFlat is polytext.asm Filler_TextureFlat: each pixel the
 * CLUT's byte of the texel in Fill_Color's line, PtrCLUTGouraud's
 */
void
Filler_TextureFlat(U32 nblines, U32 xmin, U32 xmax)
{
	U8 *line, *p, *map;
	U32 n, u, v, ul, vl, uf, vf, t;
	S32 w;
	U8 c, ui, vi;

	n = nblines + 1;
	Fill_CurY = (S32)((U32)Fill_CurY + n);
	line = Fill_CurOffLine;
	u = (U32)Fill_CurMapUMin;
	v = (U32)Fill_CurMapVMin;
	if (Fill_Patch == 1) {
		Fill_Patch = 0;
		patch_Filler_TextureFlat_PtrCLUT = PtrCLUTGouraud;
		patch_Filler_TextureFlat_PtrMap = PtrMap;
		patch_Filler_TextureFlat_DecMapU = (U32)Fill_MapU_XSlope << 16;
		patch_Filler_TextureFlat_DecMapV = (U32)Fill_MapV_XSlope << 16;
		patch_Filler_TextureFlat_RepMask = (U32)RepMask;
		Precalc_Inc = ((U32)Fill_MapU_XSlope >> 16 & 0xff) | ((U32)Fill_MapV_XSlope & 0xff0000) >> 8;
		goto enter;
	}
	do {
		line += patch_Fill_VLTexture2;
		xmin += (U32)Fill_LeftSlope;
		xmax += (U32)Fill_RightSlope;
		u += (U32)Fill_MapU_LeftSlope;
		v += (U32)Fill_MapV_LeftSlope;
	enter:
		w = (S32)(xmax >> 16) - (S32)(xmin >> 16);
		if (w <= 0)
			continue;
		p = line + (xmin >> 16);
		ul = u;
		vl = v;
		if (w > 16) {
			ul = mapstart(u, xmin, (U32)Fill_MapU_XSlope);
			vl = mapstart(v, xmin, (U32)Fill_MapV_XSlope);
		}
		t = texel(ul, vl) & (U32)RepMask;
		uf = ul << 16;
		vf = vl << 16;
		ui = (U8)Precalc_Inc;
		vi = (U8)(Precalc_Inc >> 8);
		map = patch_Filler_TextureFlat_PtrMap;
		do {
			c = map[t];
			t = texstep(t, ui, &uf, patch_Filler_TextureFlat_DecMapU, vi, &vf, patch_Filler_TextureFlat_DecMapV);
			*p = patch_Filler_TextureFlat_PtrCLUT[((U32)Fill_Color & ~0xffu) | c];
			p++;
			t &= patch_Filler_TextureFlat_RepMask;
		} while (--w != 0);
	} while (--n != 0);
	Fill_CurXMin = xmin;
	Fill_CurXMax = xmax;
	Fill_CurOffLine = line;
	Fill_CurMapUMin = (S32)u;
	Fill_CurMapVMin = (S32)v;
}

/*
 * Filler_TextureChromaKey is polytext.asm Filler_TextureChromaKey:
 * Filler_Texture, the texels 0 left out
 */
void
Filler_TextureChromaKey(U32 nblines, U32 xmin, U32 xmax)
{
	U8 *line, *p, *map;
	U32 n, u, v, ul, vl, uf, vf, t;
	S32 w;
	U8 c, ui, vi;

	n = nblines + 1;
	Fill_CurY = (S32)((U32)Fill_CurY + n);
	line = Fill_CurOffLine;
	u = (U32)Fill_CurMapUMin;
	v = (U32)Fill_CurMapVMin;
	if (Fill_Patch == 1) {
		Fill_Patch = 0;
		patch_Filler_TextureChromaKey_DecMapU = (U32)Fill_MapU_XSlope << 16;
		patch_Filler_TextureChromaKey_DecMapV = (U32)Fill_MapV_XSlope << 16;
		patch_Filler_TextureChromaKey_RepMask = (U32)RepMask;
		Precalc_Inc = ((U32)Fill_MapU_XSlope >> 16 & 0xff) | ((U32)Fill_MapV_XSlope & 0xff0000) >> 8;
		goto enter;
	}
	do {
		line += patch_Fill_VLTexture3;
		xmin += (U32)Fill_LeftSlope;
		xmax += (U32)Fill_RightSlope;
		u += (U32)Fill_MapU_LeftSlope;
		v += (U32)Fill_MapV_LeftSlope;
	enter:
		w = (S32)(xmax >> 16) - (S32)(xmin >> 16);
		if (w <= 0)
			continue;
		p = line + (xmin >> 16);
		ul = u;
		vl = v;
		if (w > 16) {
			ul = mapstart(u, xmin, (U32)Fill_MapU_XSlope);
			vl = mapstart(v, xmin, (U32)Fill_MapV_XSlope);
		}
		t = texel(ul, vl) & (U32)RepMask;
		uf = ul << 16;
		vf = vl << 16;
		ui = (U8)Precalc_Inc;
		vi = (U8)(Precalc_Inc >> 8);
		map = PtrMap;
		do {
			c = map[t];
			t = texstep(t, ui, &uf, patch_Filler_TextureChromaKey_DecMapU, vi, &vf, patch_Filler_TextureChromaKey_DecMapV);
			if (c != 0)
				*p = c;
			p++;
			t &= patch_Filler_TextureChromaKey_RepMask;
		} while (--w != 0);
	} while (--n != 0);
	Fill_CurXMin = xmin;
	Fill_CurXMax = xmax;
	Fill_CurOffLine = line;
	Fill_CurMapUMin = (S32)u;
	Fill_CurMapVMin = (S32)v;
}

/*
 * Filler_TextureFlatChromaKey is polytext.asm
 * Filler_TextureFlatChromaKey: Filler_TextureFlat, the texels 0 left
 * out
 */
void
Filler_TextureFlatChromaKey(U32 nblines, U32 xmin, U32 xmax)
{
	U8 *line, *p, *map;
	U32 n, u, v, ul, vl, uf, vf, t;
	S32 w;
	U8 c, ui, vi;

	n = nblines + 1;
	Fill_CurY = (S32)((U32)Fill_CurY + n);
	line = Fill_CurOffLine;
	u = (U32)Fill_CurMapUMin;
	v = (U32)Fill_CurMapVMin;
	if (Fill_Patch == 1) {
		Fill_Patch = 0;
		patch_Filler_TextureFlatChromaKey_PtrCLUT = PtrCLUTGouraud;
		patch_Filler_TextureFlatChromaKey_PtrMap = PtrMap;
		patch_Filler_TextureFlatChromaKey_DecMapU = (U32)Fill_MapU_XSlope << 16;
		patch_Filler_TextureFlatChromaKey_DecMapV = (U32)Fill_MapV_XSlope << 16;
		patch_Filler_TextureFlatChromaKey_RepMask = (U32)RepMask;
		Precalc_Inc = ((U32)Fill_MapU_XSlope >> 16 & 0xff) | ((U32)Fill_MapV_XSlope & 0xff0000) >> 8;
		goto enter;
	}
	do {
		line += patch_Fill_VLTexture4;
		xmin += (U32)Fill_LeftSlope;
		xmax += (U32)Fill_RightSlope;
		u += (U32)Fill_MapU_LeftSlope;
		v += (U32)Fill_MapV_LeftSlope;
	enter:
		w = (S32)(xmax >> 16) - (S32)(xmin >> 16);
		if (w <= 0)
			continue;
		p = line + (xmin >> 16);
		ul = u;
		vl = v;
		if (w > 16) {
			ul = mapstart(u, xmin, (U32)Fill_MapU_XSlope);
			vl = mapstart(v, xmin, (U32)Fill_MapV_XSlope);
		}
		t = texel(ul, vl) & (U32)RepMask;
		uf = ul << 16;
		vf = vl << 16;
		ui = (U8)Precalc_Inc;
		vi = (U8)(Precalc_Inc >> 8);
		map = patch_Filler_TextureFlatChromaKey_PtrMap;
		do {
			c = map[t];
			t = texstep(t, ui, &uf, patch_Filler_TextureFlatChromaKey_DecMapU, vi, &vf, patch_Filler_TextureFlatChromaKey_DecMapV);
			if (c != 0)
				*p = patch_Filler_TextureFlatChromaKey_PtrCLUT[((U32)Fill_Color & ~0xffu) | c];
			p++;
			t &= patch_Filler_TextureFlatChromaKey_RepMask;
		} while (--w != 0);
	} while (--n != 0);
	Fill_CurXMin = xmin;
	Fill_CurXMax = xmax;
	Fill_CurOffLine = line;
	Fill_CurMapUMin = (S32)u;
	Fill_CurMapVMin = (S32)v;
}

/*
 * Filler_TextureFog is polytext.asm Filler_TextureFog: Filler_Texture's
 * texels through Fill_Logical_Palette
 */
void
Filler_TextureFog(U32 nblines, U32 xmin, U32 xmax)
{
	U8 *line, *p, *map;
	U32 n, u, v, ul, vl, uf, vf, t;
	S32 w;
	U8 c, ui, vi;

	n = nblines + 1;
	Fill_CurY = (S32)((U32)Fill_CurY + n);
	line = Fill_CurOffLine;
	u = (U32)Fill_CurMapUMin;
	v = (U32)Fill_CurMapVMin;
	if (Fill_Patch == 1) {
		Fill_Patch = 0;
		patch_Filler_TextureFog_PtrMap = PtrMap;
		patch_Filler_TextureFog_DecMapU = (U32)Fill_MapU_XSlope << 16;
		patch_Filler_TextureFog_DecMapV = (U32)Fill_MapV_XSlope << 16;
		patch_Filler_TextureFog_RepMask = (U32)RepMask;
		Precalc_Inc = ((U32)Fill_MapU_XSlope >> 16 & 0xff) | ((U32)Fill_MapV_XSlope & 0xff0000) >> 8;
		goto enter;
	}
	do {
		line += patch_Fill_VLTexture5;
		xmin += (U32)Fill_LeftSlope;
		xmax += (U32)Fill_RightSlope;
		u += (U32)Fill_MapU_LeftSlope;
		v += (U32)Fill_MapV_LeftSlope;
	enter:
		w = (S32)(xmax >> 16) - (S32)(xmin >> 16);
		if (w <= 0)
			continue;
		p = line + (xmin >> 16);
		ul = u;
		vl = v;
		if (w > 16) {
			ul = mapstart(u, xmin, (U32)Fill_MapU_XSlope);
			vl = mapstart(v, xmin, (U32)Fill_MapV_XSlope);
		}
		t = texel(ul, vl) & (U32)RepMask;
		uf = ul << 16;
		vf = vl << 16;
		ui = (U8)Precalc_Inc;
		vi = (U8)(Precalc_Inc >> 8);
		map = patch_Filler_TextureFog_PtrMap;
		do {
			c = map[t];
			t = texstep(t, ui, &uf, patch_Filler_TextureFog_DecMapU, vi, &vf, patch_Filler_TextureFog_DecMapV);
			*p = Fill_Logical_Palette[c];
			p++;
			t &= patch_Filler_TextureFog_RepMask;
		} while (--w != 0);
	} while (--n != 0);
	Fill_CurXMin = xmin;
	Fill_CurXMax = xmax;
	Fill_CurOffLine = line;
	Fill_CurMapUMin = (S32)u;
	Fill_CurMapVMin = (S32)v;
}

/*
 * Filler_TextureChromaKeyFog is polytext.asm Filler_TextureChromaKeyFog:
 * Filler_TextureFog, the texels 0 left out
 */
void
Filler_TextureChromaKeyFog(U32 nblines, U32 xmin, U32 xmax)
{
	U8 *line, *p, *map;
	U32 n, u, v, ul, vl, uf, vf, t;
	S32 w;
	U8 c, ui, vi;

	n = nblines + 1;
	Fill_CurY = (S32)((U32)Fill_CurY + n);
	line = Fill_CurOffLine;
	u = (U32)Fill_CurMapUMin;
	v = (U32)Fill_CurMapVMin;
	if (Fill_Patch == 1) {
		Fill_Patch = 0;
		patch_Filler_TextureChromaKeyFog_PtrMap = PtrMap;
		patch_Filler_TextureChromaKeyFog_DecMapU = (U32)Fill_MapU_XSlope << 16;
		patch_Filler_TextureChromaKeyFog_DecMapV = (U32)Fill_MapV_XSlope << 16;
		patch_Filler_TextureChromaKeyFog_RepMask = (U32)RepMask;
		Precalc_Inc = ((U32)Fill_MapU_XSlope >> 16 & 0xff) | ((U32)Fill_MapV_XSlope & 0xff0000) >> 8;
		goto enter;
	}
	do {
		line += patch_Fill_VLTexture6;
		xmin += (U32)Fill_LeftSlope;
		xmax += (U32)Fill_RightSlope;
		u += (U32)Fill_MapU_LeftSlope;
		v += (U32)Fill_MapV_LeftSlope;
	enter:
		w = (S32)(xmax >> 16) - (S32)(xmin >> 16);
		if (w <= 0)
			continue;
		p = line + (xmin >> 16);
		ul = u;
		vl = v;
		if (w > 16) {
			ul = mapstart(u, xmin, (U32)Fill_MapU_XSlope);
			vl = mapstart(v, xmin, (U32)Fill_MapV_XSlope);
		}
		t = texel(ul, vl) & (U32)RepMask;
		uf = ul << 16;
		vf = vl << 16;
		ui = (U8)Precalc_Inc;
		vi = (U8)(Precalc_Inc >> 8);
		map = patch_Filler_TextureChromaKeyFog_PtrMap;
		do {
			c = map[t];
			t = texstep(t, ui, &uf, patch_Filler_TextureChromaKeyFog_DecMapU, vi, &vf, patch_Filler_TextureChromaKeyFog_DecMapV);
			if (c != 0)
				*p = Fill_Logical_Palette[c];
			p++;
			t &= patch_Filler_TextureChromaKeyFog_RepMask;
		} while (--w != 0);
	} while (--n != 0);
	Fill_CurXMin = xmin;
	Fill_CurXMax = xmax;
	Fill_CurOffLine = line;
	Fill_CurMapUMin = (S32)u;
	Fill_CurMapVMin = (S32)v;
}

/*
 * Filler_TextureZBuf is polytext.asm Filler_TextureZBuf: Filler_Texture
 * where the Z buffer holds Z or farther, Z written there
 */
void
Filler_TextureZBuf(U32 nblines, U32 xmin, U32 xmax)
{
	U8 *line, *p;
	U32 n, u, v, ul, vl, uf, vf, t, off, z, zf;
	S32 w;
	U8 c, vi;

	n = nblines + 1;
	Fill_CurY = (S32)((U32)Fill_CurY + n);
	line = Fill_CurOffLine;
	u = (U32)Fill_CurMapUMin;
	v = (U32)Fill_CurMapVMin;
	if (Fill_Patch == 1) {
		Fill_Patch = 0;
		patch_Filler_TextureZBuf_PtrMap = PtrMap;
		patch_Filler_TextureZBuf_DecMapU = (U32)Fill_MapU_XSlope << 16;
		patch_Filler_TextureZBuf_DecMapV = (U32)Fill_MapV_XSlope << 16;
		patch_Filler_TextureZBuf_RepMask = (U32)RepMask;
		patch_Filler_TextureZBuf_IntMapU = (U8)((U32)Fill_MapU_XSlope >> 16);
		patch_Filler_TextureZBuf_PtrZBuffer = PtrZBuffer;
		patch_Filler_TextureZBuf_PtrZBuffer1 = PtrZBuffer;
		patch_Filler_TextureZBuf_DecZBuf = (U32)Fill_ZBuf_XSlope << 24;
		patch_Filler_TextureZBuf_IntZBuf = (U32)Fill_ZBuf_XSlope >> 8;
		patch_Filler_TextureZBuf_PtrLog = Log;
		Precalc_Inc = ((U32)Fill_MapU_XSlope >> 16 & 0xff) | ((U32)Fill_MapV_XSlope & 0xff0000) >> 8;
		goto enter;
	}
	do {
		line += patch_Fill_VLTexture7;
		xmin += (U32)Fill_LeftSlope;
		xmax += (U32)Fill_RightSlope;
		u += (U32)Fill_MapU_LeftSlope;
		v += (U32)Fill_MapV_LeftSlope;
		Fill_CurZBufMin = (S32)((U32)Fill_CurZBufMin + (U32)Fill_ZBuf_LeftSlope);
	enter:
		w = (S32)(xmax >> 16) - (S32)(xmin >> 16);
		if (w <= 0)
			continue;
		p = line + (xmin >> 16);
		ul = u;
		vl = v;
		if (w > 16) {
			ul = mapstart(u, xmin, (U32)Fill_MapU_XSlope);
			vl = mapstart(v, xmin, (U32)Fill_MapV_XSlope);
		}
		t = texel(ul, vl) & (U32)RepMask;
		off = logoff(p);
		uf = ul << 16;
		vf = vl << 16;
		vi = (U8)(Precalc_Inc >> 8);
		zf = (U32)Fill_CurZBufMin << 24;
		z = (U32)Fill_CurZBufMin >> 8;
		do {
			if (patch_Filler_TextureZBuf_PtrZBuffer[off] >= (U16)z) {
				patch_Filler_TextureZBuf_PtrZBuffer1[off] = (U16)z;
				c = patch_Filler_TextureZBuf_PtrMap[t];
				patch_Filler_TextureZBuf_PtrLog[off] = c;
			}
			off++;
			t = texstep(t, patch_Filler_TextureZBuf_IntMapU, &uf, patch_Filler_TextureZBuf_DecMapU, vi, &vf, patch_Filler_TextureZBuf_DecMapV);
			zstep(&z, &zf, patch_Filler_TextureZBuf_IntZBuf, patch_Filler_TextureZBuf_DecZBuf);
			t &= patch_Filler_TextureZBuf_RepMask;
		} while (--w != 0);
	} while (--n != 0);
	Fill_CurXMin = xmin;
	Fill_CurXMax = xmax;
	Fill_CurOffLine = line;
	Fill_CurMapUMin = (S32)u;
	Fill_CurMapVMin = (S32)v;
}

/*
 * Filler_TextureChromaKeyZBuf is polytext.asm
 * Filler_TextureChromaKeyZBuf: Filler_TextureZBuf, the texels 0 left out
 * of the screen, their Z written
 */
void
Filler_TextureChromaKeyZBuf(U32 nblines, U32 xmin, U32 xmax)
{
	U8 *line, *p;
	U32 n, u, v, ul, vl, uf, vf, t, off, z, zf;
	S32 w;
	U8 c, vi;

	n = nblines + 1;
	Fill_CurY = (S32)((U32)Fill_CurY + n);
	line = Fill_CurOffLine;
	u = (U32)Fill_CurMapUMin;
	v = (U32)Fill_CurMapVMin;
	if (Fill_Patch == 1) {
		Fill_Patch = 0;
		patch_Filler_TextureChromaKeyZBuf_PtrMap = PtrMap;
		patch_Filler_TextureChromaKeyZBuf_DecMapU = (U32)Fill_MapU_XSlope << 16;
		patch_Filler_TextureChromaKeyZBuf_DecMapV = (U32)Fill_MapV_XSlope << 16;
		patch_Filler_TextureChromaKeyZBuf_RepMask = (U32)RepMask;
		patch_Filler_TextureChromaKeyZBuf_IntMapU = (U8)((U32)Fill_MapU_XSlope >> 16);
		patch_Filler_TextureChromaKeyZBuf_PtrZBuffer = PtrZBuffer;
		patch_Filler_TextureChromaKeyZBuf_PtrZBuffer1 = PtrZBuffer;
		patch_Filler_TextureChromaKeyZBuf_DecZBuf = (U32)Fill_ZBuf_XSlope << 24;
		patch_Filler_TextureChromaKeyZBuf_IntZBuf = (U32)Fill_ZBuf_XSlope >> 8;
		patch_Filler_TextureChromaKeyZBuf_PtrLog = Log;
		Precalc_Inc = ((U32)Fill_MapU_XSlope >> 16 & 0xff) | ((U32)Fill_MapV_XSlope & 0xff0000) >> 8;
		goto enter;
	}
	do {
		line += patch_Fill_VLTexture8;
		xmin += (U32)Fill_LeftSlope;
		xmax += (U32)Fill_RightSlope;
		u += (U32)Fill_MapU_LeftSlope;
		v += (U32)Fill_MapV_LeftSlope;
		Fill_CurZBufMin = (S32)((U32)Fill_CurZBufMin + (U32)Fill_ZBuf_LeftSlope);
	enter:
		w = (S32)(xmax >> 16) - (S32)(xmin >> 16);
		if (w <= 0)
			continue;
		p = line + (xmin >> 16);
		ul = u;
		vl = v;
		if (w > 16) {
			ul = mapstart(u, xmin, (U32)Fill_MapU_XSlope);
			vl = mapstart(v, xmin, (U32)Fill_MapV_XSlope);
		}
		t = texel(ul, vl) & (U32)RepMask;
		off = logoff(p);
		uf = ul << 16;
		vf = vl << 16;
		vi = (U8)(Precalc_Inc >> 8);
		zf = (U32)Fill_CurZBufMin << 24;
		z = (U32)Fill_CurZBufMin >> 8;
		do {
			if (patch_Filler_TextureChromaKeyZBuf_PtrZBuffer[off] >= (U16)z) {
				patch_Filler_TextureChromaKeyZBuf_PtrZBuffer1[off] = (U16)z;
				c = patch_Filler_TextureChromaKeyZBuf_PtrMap[t];
				if (c != 0)
					patch_Filler_TextureChromaKeyZBuf_PtrLog[off] = c;
			}
			off++;
			t = texstep(t, patch_Filler_TextureChromaKeyZBuf_IntMapU, &uf, patch_Filler_TextureChromaKeyZBuf_DecMapU, vi, &vf, patch_Filler_TextureChromaKeyZBuf_DecMapV);
			zstep(&z, &zf, patch_Filler_TextureChromaKeyZBuf_IntZBuf, patch_Filler_TextureChromaKeyZBuf_DecZBuf);
			t &= patch_Filler_TextureChromaKeyZBuf_RepMask;
		} while (--w != 0);
	} while (--n != 0);
	Fill_CurXMin = xmin;
	Fill_CurXMax = xmax;
	Fill_CurOffLine = line;
	Fill_CurMapUMin = (S32)u;
	Fill_CurMapVMin = (S32)v;
}

/*
 * Filler_TextureFlatZBuf is polytext.asm Filler_TextureFlatZBuf: the
 * CLUT's byte of the texel in Fill_Color's line where the Z buffer holds
 * Z or farther, Z written there, Z's integer stepped in one long with
 * U's fraction
 */
void
Filler_TextureFlatZBuf(U32 nblines, U32 xmin, U32 xmax)
{
	U8 *line, *p;
	U32 n, u, v, ul, vl, vf, t, off, m, zf;
	uint64_t s;
	S32 w;
	U8 c, cy;

	n = nblines + 1;
	Fill_CurY = (S32)((U32)Fill_CurY + n);
	line = Fill_CurOffLine;
	u = (U32)Fill_CurMapUMin;
	v = (U32)Fill_CurMapVMin;
	if (Fill_Patch == 1) {
		Fill_Patch = 0;
		patch_Filler_TextureFlatZBuf_PtrCLUT = (U8*)Fill_Color;
		patch_Filler_TextureFlatZBuf_PtrMap = PtrMap;
		patch_Filler_TextureFlatZBuf_DecMapV = (U32)Fill_MapV_XSlope << 16;
		patch_Filler_TextureFlatZBuf_RepMask = (U32)RepMask;
		patch_Filler_TextureFlatZBuf_IntMapU = (U8)((U32)Fill_MapU_XSlope >> 16);
		patch_Filler_TextureFlatZBuf_IntMapV = (U8)((U32)Fill_MapV_XSlope >> 16);
		patch_Filler_TextureFlatZBuf_PtrZBuffer = PtrZBuffer;
		patch_Filler_TextureFlatZBuf_PtrZBuffer1 = PtrZBuffer;
		patch_Filler_TextureFlatZBuf_DecZBuf = (U32)Fill_ZBuf_XSlope << 24;
		patch_Filler_TextureFlatZBuf_PtrLog = Log;
		patch_Filler_TextureFlatZBuf_DecMapUIntZBuf = (U32)Fill_MapU_XSlope << 16 | ((U32)Fill_ZBuf_XSlope >> 8 & 0xffff);
		goto enter;
	}
	do {
		line += patch_Fill_VLTexture9;
		xmin += (U32)Fill_LeftSlope;
		xmax += (U32)Fill_RightSlope;
		u += (U32)Fill_MapU_LeftSlope;
		v += (U32)Fill_MapV_LeftSlope;
		Fill_CurZBufMin = (S32)((U32)Fill_CurZBufMin + (U32)Fill_ZBuf_LeftSlope);
	enter:
		w = (S32)(xmax >> 16) - (S32)(xmin >> 16);
		if (w <= 0)
			continue;
		p = line + (xmin >> 16);
		ul = u;
		vl = v;
		if (w > 16) {
			ul = mapstart(u, xmin, (U32)Fill_MapU_XSlope);
			vl = mapstart(v, xmin, (U32)Fill_MapV_XSlope);
		}
		t = texel(ul, vl) & (U32)RepMask;
		off = logoff(p);
		vf = vl << 16;
		m = (U32)Fill_CurZBufMin >> 8 | ul << 16;
		zf = (U32)Fill_CurZBufMin << 24;
		do {
			if (patch_Filler_TextureFlatZBuf_PtrZBuffer[off] >= (U16)m) {
				c = patch_Filler_TextureFlatZBuf_PtrMap[t];
				patch_Filler_TextureFlatZBuf_PtrZBuffer1[off] = (U16)m;
				patch_Filler_TextureFlatZBuf_PtrLog[off] = patch_Filler_TextureFlatZBuf_PtrCLUT[c];
			}
			zf += patch_Filler_TextureFlatZBuf_DecZBuf;
			s = (uint64_t)m + patch_Filler_TextureFlatZBuf_DecMapUIntZBuf + (zf < patch_Filler_TextureFlatZBuf_DecZBuf);
			m = (U32)s;
			cy = (U8)(s >> 32);
			off++;
			t = (t & ~0xffu) | (U8)((U8)t + patch_Filler_TextureFlatZBuf_IntMapU + cy);
			t = (t & ~0xff00u) | (U32)adc8((U8)(t >> 8), patch_Filler_TextureFlatZBuf_IntMapV, &vf, patch_Filler_TextureFlatZBuf_DecMapV) << 8;
			t &= patch_Filler_TextureFlatZBuf_RepMask;
		} while (--w != 0);
	} while (--n != 0);
	Fill_CurXMin = xmin;
	Fill_CurXMax = xmax;
	Fill_CurOffLine = line;
	Fill_CurMapUMin = (S32)u;
	Fill_CurMapVMin = (S32)v;
}

/*
 * Filler_TextureFlatChromaKeyZBuf is polytext.asm
 * Filler_TextureFlatChromaKeyZBuf: Filler_TextureFlatZBuf, the texels 0
 * left out
 */
void
Filler_TextureFlatChromaKeyZBuf(U32 nblines, U32 xmin, U32 xmax)
{
	U8 *line, *p;
	U32 n, u, v, ul, vl, vf, t, off, m, zf;
	uint64_t s;
	S32 w;
	U8 c, cy;

	n = nblines + 1;
	Fill_CurY = (S32)((U32)Fill_CurY + n);
	line = Fill_CurOffLine;
	u = (U32)Fill_CurMapUMin;
	v = (U32)Fill_CurMapVMin;
	if (Fill_Patch == 1) {
		Fill_Patch = 0;
		patch_Filler_TextureFlatChromaKeyZBuf_PtrCLUT = (U8*)Fill_Color;
		patch_Filler_TextureFlatChromaKeyZBuf_PtrMap = PtrMap;
		patch_Filler_TextureFlatChromaKeyZBuf_DecMapV = (U32)Fill_MapV_XSlope << 16;
		patch_Filler_TextureFlatChromaKeyZBuf_RepMask = (U32)RepMask;
		patch_Filler_TextureFlatChromaKeyZBuf_IntMapU = (U8)((U32)Fill_MapU_XSlope >> 16);
		patch_Filler_TextureFlatChromaKeyZBuf_IntMapV = (U8)((U32)Fill_MapV_XSlope >> 16);
		patch_Filler_TextureFlatChromaKeyZBuf_PtrZBuffer = PtrZBuffer;
		patch_Filler_TextureFlatChromaKeyZBuf_PtrZBuffer1 = PtrZBuffer;
		patch_Filler_TextureFlatChromaKeyZBuf_DecZBuf = (U32)Fill_ZBuf_XSlope << 24;
		patch_Filler_TextureFlatChromaKeyZBuf_PtrLog = Log;
		patch_Filler_TextureFlatChromaKeyZBuf_DecMapUIntZBuf = (U32)Fill_MapU_XSlope << 16 | ((U32)Fill_ZBuf_XSlope >> 8 & 0xffff);
		goto enter;
	}
	do {
		line += patch_Fill_VLTexture10;
		xmin += (U32)Fill_LeftSlope;
		xmax += (U32)Fill_RightSlope;
		u += (U32)Fill_MapU_LeftSlope;
		v += (U32)Fill_MapV_LeftSlope;
		Fill_CurZBufMin = (S32)((U32)Fill_CurZBufMin + (U32)Fill_ZBuf_LeftSlope);
	enter:
		w = (S32)(xmax >> 16) - (S32)(xmin >> 16);
		if (w <= 0)
			continue;
		p = line + (xmin >> 16);
		ul = u;
		vl = v;
		if (w > 16) {
			ul = mapstart(u, xmin, (U32)Fill_MapU_XSlope);
			vl = mapstart(v, xmin, (U32)Fill_MapV_XSlope);
		}
		t = texel(ul, vl) & (U32)RepMask;
		off = logoff(p);
		vf = vl << 16;
		m = (U32)Fill_CurZBufMin >> 8 | ul << 16;
		zf = (U32)Fill_CurZBufMin << 24;
		do {
			if (patch_Filler_TextureFlatChromaKeyZBuf_PtrZBuffer[off] >= (U16)m) {
				c = patch_Filler_TextureFlatChromaKeyZBuf_PtrMap[t];
				if (c != 0) {
					patch_Filler_TextureFlatChromaKeyZBuf_PtrZBuffer1[off] = (U16)m;
					patch_Filler_TextureFlatChromaKeyZBuf_PtrLog[off] = patch_Filler_TextureFlatChromaKeyZBuf_PtrCLUT[c];
				}
			}
			zf += patch_Filler_TextureFlatChromaKeyZBuf_DecZBuf;
			s = (uint64_t)m + patch_Filler_TextureFlatChromaKeyZBuf_DecMapUIntZBuf + (zf < patch_Filler_TextureFlatChromaKeyZBuf_DecZBuf);
			m = (U32)s;
			cy = (U8)(s >> 32);
			off++;
			t = (t & ~0xffu) | (U8)((U8)t + patch_Filler_TextureFlatChromaKeyZBuf_IntMapU + cy);
			t = (t & ~0xff00u) | (U32)adc8((U8)(t >> 8), patch_Filler_TextureFlatChromaKeyZBuf_IntMapV, &vf, patch_Filler_TextureFlatChromaKeyZBuf_DecMapV) << 8;
			t &= patch_Filler_TextureFlatChromaKeyZBuf_RepMask;
		} while (--w != 0);
	} while (--n != 0);
	Fill_CurXMin = xmin;
	Fill_CurXMax = xmax;
	Fill_CurOffLine = line;
	Fill_CurMapUMin = (S32)u;
	Fill_CurMapVMin = (S32)v;
}

/*
 * Filler_TextureFogZBuf is polytext.asm Filler_TextureFogZBuf:
 * Filler_TextureFlatZBuf's steps, the texels through
 * Fill_Logical_Palette
 */
void
Filler_TextureFogZBuf(U32 nblines, U32 xmin, U32 xmax)
{
	U8 *line, *p;
	U32 n, u, v, ul, vl, vf, t, off, m, zf;
	uint64_t s;
	S32 w;
	U8 c, cy;

	n = nblines + 1;
	Fill_CurY = (S32)((U32)Fill_CurY + n);
	line = Fill_CurOffLine;
	u = (U32)Fill_CurMapUMin;
	v = (U32)Fill_CurMapVMin;
	if (Fill_Patch == 1) {
		Fill_Patch = 0;
		patch_Filler_TextureFogZBuf_PtrMap = PtrMap;
		patch_Filler_TextureFogZBuf_DecMapV = (U32)Fill_MapV_XSlope << 16;
		patch_Filler_TextureFogZBuf_RepMask = (U32)RepMask;
		patch_Filler_TextureFogZBuf_IntMapU = (U8)((U32)Fill_MapU_XSlope >> 16);
		patch_Filler_TextureFogZBuf_IntMapV = (U8)((U32)Fill_MapV_XSlope >> 16);
		patch_Filler_TextureFogZBuf_PtrZBuffer = PtrZBuffer;
		patch_Filler_TextureFogZBuf_PtrZBuffer1 = PtrZBuffer;
		patch_Filler_TextureFogZBuf_DecZBuf = (U32)Fill_ZBuf_XSlope << 24;
		patch_Filler_TextureFogZBuf_PtrLog = Log;
		patch_Filler_TextureFogZBuf_DecMapUIntZBuf = (U32)Fill_MapU_XSlope << 16 | ((U32)Fill_ZBuf_XSlope >> 8 & 0xffff);
		goto enter;
	}
	do {
		line += patch_Fill_VLTexture11;
		xmin += (U32)Fill_LeftSlope;
		xmax += (U32)Fill_RightSlope;
		u += (U32)Fill_MapU_LeftSlope;
		v += (U32)Fill_MapV_LeftSlope;
		Fill_CurZBufMin = (S32)((U32)Fill_CurZBufMin + (U32)Fill_ZBuf_LeftSlope);
	enter:
		w = (S32)(xmax >> 16) - (S32)(xmin >> 16);
		if (w <= 0)
			continue;
		p = line + (xmin >> 16);
		ul = u;
		vl = v;
		if (w > 16) {
			ul = mapstart(u, xmin, (U32)Fill_MapU_XSlope);
			vl = mapstart(v, xmin, (U32)Fill_MapV_XSlope);
		}
		t = texel(ul, vl) & (U32)RepMask;
		off = logoff(p);
		vf = vl << 16;
		m = (U32)Fill_CurZBufMin >> 8 | ul << 16;
		zf = (U32)Fill_CurZBufMin << 24;
		do {
			if (patch_Filler_TextureFogZBuf_PtrZBuffer[off] >= (U16)m) {
				c = patch_Filler_TextureFogZBuf_PtrMap[t];
				patch_Filler_TextureFogZBuf_PtrZBuffer1[off] = (U16)m;
				patch_Filler_TextureFogZBuf_PtrLog[off] = Fill_Logical_Palette[c];
			}
			zf += patch_Filler_TextureFogZBuf_DecZBuf;
			s = (uint64_t)m + patch_Filler_TextureFogZBuf_DecMapUIntZBuf + (zf < patch_Filler_TextureFogZBuf_DecZBuf);
			m = (U32)s;
			cy = (U8)(s >> 32);
			off++;
			t = (t & ~0xffu) | (U8)((U8)t + patch_Filler_TextureFogZBuf_IntMapU + cy);
			t = (t & ~0xff00u) | (U32)adc8((U8)(t >> 8), patch_Filler_TextureFogZBuf_IntMapV, &vf, patch_Filler_TextureFogZBuf_DecMapV) << 8;
			t &= patch_Filler_TextureFogZBuf_RepMask;
		} while (--w != 0);
	} while (--n != 0);
	Fill_CurXMin = xmin;
	Fill_CurXMax = xmax;
	Fill_CurOffLine = line;
	Fill_CurMapUMin = (S32)u;
	Fill_CurMapVMin = (S32)v;
}

/*
 * Filler_TextureChromaKeyFogZBuf is polytext.asm
 * Filler_TextureChromaKeyFogZBuf: Filler_TextureFogZBuf, the texels 0
 * left out
 */
void
Filler_TextureChromaKeyFogZBuf(U32 nblines, U32 xmin, U32 xmax)
{
	U8 *line, *p;
	U32 n, u, v, ul, vl, vf, t, off, m, zf;
	uint64_t s;
	S32 w;
	U8 c, cy;

	n = nblines + 1;
	Fill_CurY = (S32)((U32)Fill_CurY + n);
	line = Fill_CurOffLine;
	u = (U32)Fill_CurMapUMin;
	v = (U32)Fill_CurMapVMin;
	if (Fill_Patch == 1) {
		Fill_Patch = 0;
		patch_Filler_TextureChromaKeyFogZBuf_PtrMap = PtrMap;
		patch_Filler_TextureChromaKeyFogZBuf_DecMapV = (U32)Fill_MapV_XSlope << 16;
		patch_Filler_TextureChromaKeyFogZBuf_RepMask = (U32)RepMask;
		patch_Filler_TextureChromaKeyFogZBuf_IntMapU = (U8)((U32)Fill_MapU_XSlope >> 16);
		patch_Filler_TextureChromaKeyFogZBuf_IntMapV = (U8)((U32)Fill_MapV_XSlope >> 16);
		patch_Filler_TextureChromaKeyFogZBuf_PtrZBuffer = PtrZBuffer;
		patch_Filler_TextureChromaKeyFogZBuf_PtrZBuffer1 = PtrZBuffer;
		patch_Filler_TextureChromaKeyFogZBuf_DecZBuf = (U32)Fill_ZBuf_XSlope << 24;
		patch_Filler_TextureChromaKeyFogZBuf_PtrLog = Log;
		patch_Filler_TextureChromaKeyFogZBuf_DecMapUIntZBuf = (U32)Fill_MapU_XSlope << 16 | ((U32)Fill_ZBuf_XSlope >> 8 & 0xffff);
		goto enter;
	}
	do {
		line += patch_Fill_VLTexture12;
		xmin += (U32)Fill_LeftSlope;
		xmax += (U32)Fill_RightSlope;
		u += (U32)Fill_MapU_LeftSlope;
		v += (U32)Fill_MapV_LeftSlope;
		Fill_CurZBufMin = (S32)((U32)Fill_CurZBufMin + (U32)Fill_ZBuf_LeftSlope);
	enter:
		w = (S32)(xmax >> 16) - (S32)(xmin >> 16);
		if (w <= 0)
			continue;
		p = line + (xmin >> 16);
		ul = u;
		vl = v;
		if (w > 16) {
			ul = mapstart(u, xmin, (U32)Fill_MapU_XSlope);
			vl = mapstart(v, xmin, (U32)Fill_MapV_XSlope);
		}
		t = texel(ul, vl) & (U32)RepMask;
		off = logoff(p);
		vf = vl << 16;
		m = (U32)Fill_CurZBufMin >> 8 | ul << 16;
		zf = (U32)Fill_CurZBufMin << 24;
		do {
			if (patch_Filler_TextureChromaKeyFogZBuf_PtrZBuffer[off] >= (U16)m) {
				c = patch_Filler_TextureChromaKeyFogZBuf_PtrMap[t];
				if (c != 0) {
					patch_Filler_TextureChromaKeyFogZBuf_PtrZBuffer1[off] = (U16)m;
					patch_Filler_TextureChromaKeyFogZBuf_PtrLog[off] = Fill_Logical_Palette[c];
				}
			}
			zf += patch_Filler_TextureChromaKeyFogZBuf_DecZBuf;
			s = (uint64_t)m + patch_Filler_TextureChromaKeyFogZBuf_DecMapUIntZBuf + (zf < patch_Filler_TextureChromaKeyFogZBuf_DecZBuf);
			m = (U32)s;
			cy = (U8)(s >> 32);
			off++;
			t = (t & ~0xffu) | (U8)((U8)t + patch_Filler_TextureChromaKeyFogZBuf_IntMapU + cy);
			t = (t & ~0xff00u) | (U32)adc8((U8)(t >> 8), patch_Filler_TextureChromaKeyFogZBuf_IntMapV, &vf, patch_Filler_TextureChromaKeyFogZBuf_DecMapV) << 8;
			t &= patch_Filler_TextureChromaKeyFogZBuf_RepMask;
		} while (--w != 0);
	} while (--n != 0);
	Fill_CurXMin = xmin;
	Fill_CurXMax = xmax;
	Fill_CurOffLine = line;
	Fill_CurMapUMin = (S32)u;
	Fill_CurMapVMin = (S32)v;
}

/*
 * Filler_TextureNZW is polytext.asm Filler_TextureNZW:
 * Filler_TextureZBuf, the Z buffer read alone
 */
void
Filler_TextureNZW(U32 nblines, U32 xmin, U32 xmax)
{
	U8 *line, *p;
	U32 n, u, v, ul, vl, uf, vf, t, off, z, zf;
	S32 w;
	U8 c, vi;

	n = nblines + 1;
	Fill_CurY = (S32)((U32)Fill_CurY + n);
	line = Fill_CurOffLine;
	u = (U32)Fill_CurMapUMin;
	v = (U32)Fill_CurMapVMin;
	if (Fill_Patch == 1) {
		Fill_Patch = 0;
		patch_Filler_TextureNZW_PtrMap = PtrMap;
		patch_Filler_TextureNZW_DecMapU = (U32)Fill_MapU_XSlope << 16;
		patch_Filler_TextureNZW_DecMapV = (U32)Fill_MapV_XSlope << 16;
		patch_Filler_TextureNZW_RepMask = (U32)RepMask;
		patch_Filler_TextureNZW_IntMapU = (U8)((U32)Fill_MapU_XSlope >> 16);
		patch_Filler_TextureNZW_PtrZBuffer = PtrZBuffer;
		patch_Filler_TextureNZW_DecZBuf = (U32)Fill_ZBuf_XSlope << 24;
		patch_Filler_TextureNZW_IntZBuf = (U32)Fill_ZBuf_XSlope >> 8;
		patch_Filler_TextureNZW_PtrLog = Log;
		Precalc_Inc = ((U32)Fill_MapU_XSlope >> 16 & 0xff) | ((U32)Fill_MapV_XSlope & 0xff0000) >> 8;
		goto enter;
	}
	do {
		line += patch_Fill_VLTexture13;
		xmin += (U32)Fill_LeftSlope;
		xmax += (U32)Fill_RightSlope;
		u += (U32)Fill_MapU_LeftSlope;
		v += (U32)Fill_MapV_LeftSlope;
		Fill_CurZBufMin = (S32)((U32)Fill_CurZBufMin + (U32)Fill_ZBuf_LeftSlope);
	enter:
		w = (S32)(xmax >> 16) - (S32)(xmin >> 16);
		if (w <= 0)
			continue;
		p = line + (xmin >> 16);
		ul = u;
		vl = v;
		if (w > 16) {
			ul = mapstart(u, xmin, (U32)Fill_MapU_XSlope);
			vl = mapstart(v, xmin, (U32)Fill_MapV_XSlope);
		}
		t = texel(ul, vl) & (U32)RepMask;
		off = logoff(p);
		uf = ul << 16;
		vf = vl << 16;
		vi = (U8)(Precalc_Inc >> 8);
		zf = (U32)Fill_CurZBufMin << 24;
		z = (U32)Fill_CurZBufMin >> 8;
		do {
			if (patch_Filler_TextureNZW_PtrZBuffer[off] >= (U16)z) {
				c = patch_Filler_TextureNZW_PtrMap[t];
				patch_Filler_TextureNZW_PtrLog[off] = c;
			}
			off++;
			t = texstep(t, patch_Filler_TextureNZW_IntMapU, &uf, patch_Filler_TextureNZW_DecMapU, vi, &vf, patch_Filler_TextureNZW_DecMapV);
			zstep(&z, &zf, patch_Filler_TextureNZW_IntZBuf, patch_Filler_TextureNZW_DecZBuf);
			t &= patch_Filler_TextureNZW_RepMask;
		} while (--w != 0);
	} while (--n != 0);
	Fill_CurXMin = xmin;
	Fill_CurXMax = xmax;
	Fill_CurOffLine = line;
	Fill_CurMapUMin = (S32)u;
	Fill_CurMapVMin = (S32)v;
}

/*
 * Filler_TextureChromaKeyNZW is polytext.asm Filler_TextureChromaKeyNZW:
 * Filler_TextureChromaKeyZBuf, the Z buffer read alone
 */
void
Filler_TextureChromaKeyNZW(U32 nblines, U32 xmin, U32 xmax)
{
	U8 *line, *p;
	U32 n, u, v, ul, vl, uf, vf, t, off, z, zf;
	S32 w;
	U8 c, vi;

	n = nblines + 1;
	Fill_CurY = (S32)((U32)Fill_CurY + n);
	line = Fill_CurOffLine;
	u = (U32)Fill_CurMapUMin;
	v = (U32)Fill_CurMapVMin;
	if (Fill_Patch == 1) {
		Fill_Patch = 0;
		patch_Filler_TextureChromaKeyNZW_PtrMap = PtrMap;
		patch_Filler_TextureChromaKeyNZW_DecMapU = (U32)Fill_MapU_XSlope << 16;
		patch_Filler_TextureChromaKeyNZW_DecMapV = (U32)Fill_MapV_XSlope << 16;
		patch_Filler_TextureChromaKeyNZW_RepMask = (U32)RepMask;
		patch_Filler_TextureChromaKeyNZW_IntMapU = (U8)((U32)Fill_MapU_XSlope >> 16);
		patch_Filler_TextureChromaKeyNZW_PtrZBuffer = PtrZBuffer;
		patch_Filler_TextureChromaKeyNZW_DecZBuf = (U32)Fill_ZBuf_XSlope << 24;
		patch_Filler_TextureChromaKeyNZW_IntZBuf = (U32)Fill_ZBuf_XSlope >> 8;
		patch_Filler_TextureChromaKeyNZW_PtrLog = Log;
		Precalc_Inc = ((U32)Fill_MapU_XSlope >> 16 & 0xff) | ((U32)Fill_MapV_XSlope & 0xff0000) >> 8;
		goto enter;
	}
	do {
		line += patch_Fill_VLTexture14;
		xmin += (U32)Fill_LeftSlope;
		xmax += (U32)Fill_RightSlope;
		u += (U32)Fill_MapU_LeftSlope;
		v += (U32)Fill_MapV_LeftSlope;
		Fill_CurZBufMin = (S32)((U32)Fill_CurZBufMin + (U32)Fill_ZBuf_LeftSlope);
	enter:
		w = (S32)(xmax >> 16) - (S32)(xmin >> 16);
		if (w <= 0)
			continue;
		p = line + (xmin >> 16);
		ul = u;
		vl = v;
		if (w > 16) {
			ul = mapstart(u, xmin, (U32)Fill_MapU_XSlope);
			vl = mapstart(v, xmin, (U32)Fill_MapV_XSlope);
		}
		t = texel(ul, vl) & (U32)RepMask;
		off = logoff(p);
		uf = ul << 16;
		vf = vl << 16;
		vi = (U8)(Precalc_Inc >> 8);
		zf = (U32)Fill_CurZBufMin << 24;
		z = (U32)Fill_CurZBufMin >> 8;
		do {
			if (patch_Filler_TextureChromaKeyNZW_PtrZBuffer[off] >= (U16)z) {
				c = patch_Filler_TextureChromaKeyNZW_PtrMap[t];
				if (c != 0)
					patch_Filler_TextureChromaKeyNZW_PtrLog[off] = c;
			}
			off++;
			t = texstep(t, patch_Filler_TextureChromaKeyNZW_IntMapU, &uf, patch_Filler_TextureChromaKeyNZW_DecMapU, vi, &vf, patch_Filler_TextureChromaKeyNZW_DecMapV);
			zstep(&z, &zf, patch_Filler_TextureChromaKeyNZW_IntZBuf, patch_Filler_TextureChromaKeyNZW_DecZBuf);
			t &= patch_Filler_TextureChromaKeyNZW_RepMask;
		} while (--w != 0);
	} while (--n != 0);
	Fill_CurXMin = xmin;
	Fill_CurXMax = xmax;
	Fill_CurOffLine = line;
	Fill_CurMapUMin = (S32)u;
	Fill_CurMapVMin = (S32)v;
}

/*
 * Filler_TextureFlatNZW is polytext.asm Filler_TextureFlatNZW:
 * Filler_TextureFlatZBuf, the Z buffer read alone
 */
void
Filler_TextureFlatNZW(U32 nblines, U32 xmin, U32 xmax)
{
	U8 *line, *p;
	U32 n, u, v, ul, vl, vf, t, off, m, zf;
	uint64_t s;
	S32 w;
	U8 c, cy;

	n = nblines + 1;
	Fill_CurY = (S32)((U32)Fill_CurY + n);
	line = Fill_CurOffLine;
	u = (U32)Fill_CurMapUMin;
	v = (U32)Fill_CurMapVMin;
	if (Fill_Patch == 1) {
		Fill_Patch = 0;
		patch_Filler_TextureFlatNZW_PtrCLUT = (U8*)Fill_Color;
		patch_Filler_TextureFlatNZW_PtrMap = PtrMap;
		patch_Filler_TextureFlatNZW_DecMapV = (U32)Fill_MapV_XSlope << 16;
		patch_Filler_TextureFlatNZW_RepMask = (U32)RepMask;
		patch_Filler_TextureFlatNZW_IntMapU = (U8)((U32)Fill_MapU_XSlope >> 16);
		patch_Filler_TextureFlatNZW_IntMapV = (U8)((U32)Fill_MapV_XSlope >> 16);
		patch_Filler_TextureFlatNZW_PtrZBuffer = PtrZBuffer;
		patch_Filler_TextureFlatNZW_DecZBuf = (U32)Fill_ZBuf_XSlope << 24;
		patch_Filler_TextureFlatNZW_PtrLog = Log;
		patch_Filler_TextureFlatNZW_DecMapUIntZBuf = (U32)Fill_MapU_XSlope << 16 | ((U32)Fill_ZBuf_XSlope >> 8 & 0xffff);
		goto enter;
	}
	do {
		line += patch_Fill_VLTexture15;
		xmin += (U32)Fill_LeftSlope;
		xmax += (U32)Fill_RightSlope;
		u += (U32)Fill_MapU_LeftSlope;
		v += (U32)Fill_MapV_LeftSlope;
		Fill_CurZBufMin = (S32)((U32)Fill_CurZBufMin + (U32)Fill_ZBuf_LeftSlope);
	enter:
		w = (S32)(xmax >> 16) - (S32)(xmin >> 16);
		if (w <= 0)
			continue;
		p = line + (xmin >> 16);
		ul = u;
		vl = v;
		if (w > 16) {
			ul = mapstart(u, xmin, (U32)Fill_MapU_XSlope);
			vl = mapstart(v, xmin, (U32)Fill_MapV_XSlope);
		}
		t = texel(ul, vl) & (U32)RepMask;
		off = logoff(p);
		vf = vl << 16;
		m = (U32)Fill_CurZBufMin >> 8 | ul << 16;
		zf = (U32)Fill_CurZBufMin << 24;
		do {
			if (patch_Filler_TextureFlatNZW_PtrZBuffer[off] >= (U16)m) {
				c = patch_Filler_TextureFlatNZW_PtrMap[t];
				patch_Filler_TextureFlatNZW_PtrLog[off] = patch_Filler_TextureFlatNZW_PtrCLUT[c];
			}
			zf += patch_Filler_TextureFlatNZW_DecZBuf;
			s = (uint64_t)m + patch_Filler_TextureFlatNZW_DecMapUIntZBuf + (zf < patch_Filler_TextureFlatNZW_DecZBuf);
			m = (U32)s;
			cy = (U8)(s >> 32);
			off++;
			t = (t & ~0xffu) | (U8)((U8)t + patch_Filler_TextureFlatNZW_IntMapU + cy);
			t = (t & ~0xff00u) | (U32)adc8((U8)(t >> 8), patch_Filler_TextureFlatNZW_IntMapV, &vf, patch_Filler_TextureFlatNZW_DecMapV) << 8;
			t &= patch_Filler_TextureFlatNZW_RepMask;
		} while (--w != 0);
	} while (--n != 0);
	Fill_CurXMin = xmin;
	Fill_CurXMax = xmax;
	Fill_CurOffLine = line;
	Fill_CurMapUMin = (S32)u;
	Fill_CurMapVMin = (S32)v;
}

/*
 * Filler_TextureFlatChromaKeyNZW is polytext.asm
 * Filler_TextureFlatChromaKeyNZW: Filler_TextureFlatChromaKeyZBuf, the Z
 * buffer read alone
 */
void
Filler_TextureFlatChromaKeyNZW(U32 nblines, U32 xmin, U32 xmax)
{
	U8 *line, *p;
	U32 n, u, v, ul, vl, vf, t, off, m, zf;
	uint64_t s;
	S32 w;
	U8 c, cy;

	n = nblines + 1;
	Fill_CurY = (S32)((U32)Fill_CurY + n);
	line = Fill_CurOffLine;
	u = (U32)Fill_CurMapUMin;
	v = (U32)Fill_CurMapVMin;
	if (Fill_Patch == 1) {
		Fill_Patch = 0;
		patch_Filler_TextureFlatChromaKeyNZW_PtrCLUT = (U8*)Fill_Color;
		patch_Filler_TextureFlatChromaKeyNZW_PtrMap = PtrMap;
		patch_Filler_TextureFlatChromaKeyNZW_DecMapV = (U32)Fill_MapV_XSlope << 16;
		patch_Filler_TextureFlatChromaKeyNZW_RepMask = (U32)RepMask;
		patch_Filler_TextureFlatChromaKeyNZW_IntMapU = (U8)((U32)Fill_MapU_XSlope >> 16);
		patch_Filler_TextureFlatChromaKeyNZW_IntMapV = (U8)((U32)Fill_MapV_XSlope >> 16);
		patch_Filler_TextureFlatChromaKeyNZW_PtrZBuffer = PtrZBuffer;
		patch_Filler_TextureFlatChromaKeyNZW_DecZBuf = (U32)Fill_ZBuf_XSlope << 24;
		patch_Filler_TextureFlatChromaKeyNZW_PtrLog = Log;
		patch_Filler_TextureFlatChromaKeyNZW_DecMapUIntZBuf = (U32)Fill_MapU_XSlope << 16 | ((U32)Fill_ZBuf_XSlope >> 8 & 0xffff);
		goto enter;
	}
	do {
		line += patch_Fill_VLTexture16;
		xmin += (U32)Fill_LeftSlope;
		xmax += (U32)Fill_RightSlope;
		u += (U32)Fill_MapU_LeftSlope;
		v += (U32)Fill_MapV_LeftSlope;
		Fill_CurZBufMin = (S32)((U32)Fill_CurZBufMin + (U32)Fill_ZBuf_LeftSlope);
	enter:
		w = (S32)(xmax >> 16) - (S32)(xmin >> 16);
		if (w <= 0)
			continue;
		p = line + (xmin >> 16);
		ul = u;
		vl = v;
		if (w > 16) {
			ul = mapstart(u, xmin, (U32)Fill_MapU_XSlope);
			vl = mapstart(v, xmin, (U32)Fill_MapV_XSlope);
		}
		t = texel(ul, vl) & (U32)RepMask;
		off = logoff(p);
		vf = vl << 16;
		m = (U32)Fill_CurZBufMin >> 8 | ul << 16;
		zf = (U32)Fill_CurZBufMin << 24;
		do {
			if (patch_Filler_TextureFlatChromaKeyNZW_PtrZBuffer[off] >= (U16)m) {
				c = patch_Filler_TextureFlatChromaKeyNZW_PtrMap[t];
				if (c != 0) {
					patch_Filler_TextureFlatChromaKeyNZW_PtrLog[off] = patch_Filler_TextureFlatChromaKeyNZW_PtrCLUT[c];
				}
			}
			zf += patch_Filler_TextureFlatChromaKeyNZW_DecZBuf;
			s = (uint64_t)m + patch_Filler_TextureFlatChromaKeyNZW_DecMapUIntZBuf + (zf < patch_Filler_TextureFlatChromaKeyNZW_DecZBuf);
			m = (U32)s;
			cy = (U8)(s >> 32);
			off++;
			t = (t & ~0xffu) | (U8)((U8)t + patch_Filler_TextureFlatChromaKeyNZW_IntMapU + cy);
			t = (t & ~0xff00u) | (U32)adc8((U8)(t >> 8), patch_Filler_TextureFlatChromaKeyNZW_IntMapV, &vf, patch_Filler_TextureFlatChromaKeyNZW_DecMapV) << 8;
			t &= patch_Filler_TextureFlatChromaKeyNZW_RepMask;
		} while (--w != 0);
	} while (--n != 0);
	Fill_CurXMin = xmin;
	Fill_CurXMax = xmax;
	Fill_CurOffLine = line;
	Fill_CurMapUMin = (S32)u;
	Fill_CurMapVMin = (S32)v;
}

/*
 * Filler_TextureFogNZW is polytext.asm Filler_TextureFogNZW:
 * Filler_TextureFogZBuf, the Z buffer read alone
 */
void
Filler_TextureFogNZW(U32 nblines, U32 xmin, U32 xmax)
{
	U8 *line, *p;
	U32 n, u, v, ul, vl, vf, t, off, m, zf;
	uint64_t s;
	S32 w;
	U8 c, cy;

	n = nblines + 1;
	Fill_CurY = (S32)((U32)Fill_CurY + n);
	line = Fill_CurOffLine;
	u = (U32)Fill_CurMapUMin;
	v = (U32)Fill_CurMapVMin;
	if (Fill_Patch == 1) {
		Fill_Patch = 0;
		patch_Filler_TextureFogNZW_PtrMap = PtrMap;
		patch_Filler_TextureFogNZW_DecMapV = (U32)Fill_MapV_XSlope << 16;
		patch_Filler_TextureFogNZW_RepMask = (U32)RepMask;
		patch_Filler_TextureFogNZW_IntMapU = (U8)((U32)Fill_MapU_XSlope >> 16);
		patch_Filler_TextureFogNZW_IntMapV = (U8)((U32)Fill_MapV_XSlope >> 16);
		patch_Filler_TextureFogNZW_PtrZBuffer = PtrZBuffer;
		patch_Filler_TextureFogNZW_DecZBuf = (U32)Fill_ZBuf_XSlope << 24;
		patch_Filler_TextureFogNZW_PtrLog = Log;
		patch_Filler_TextureFogNZW_DecMapUIntZBuf = (U32)Fill_MapU_XSlope << 16 | ((U32)Fill_ZBuf_XSlope >> 8 & 0xffff);
		goto enter;
	}
	do {
		line += patch_Fill_VLTexture17;
		xmin += (U32)Fill_LeftSlope;
		xmax += (U32)Fill_RightSlope;
		u += (U32)Fill_MapU_LeftSlope;
		v += (U32)Fill_MapV_LeftSlope;
		Fill_CurZBufMin = (S32)((U32)Fill_CurZBufMin + (U32)Fill_ZBuf_LeftSlope);
	enter:
		w = (S32)(xmax >> 16) - (S32)(xmin >> 16);
		if (w <= 0)
			continue;
		p = line + (xmin >> 16);
		ul = u;
		vl = v;
		if (w > 16) {
			ul = mapstart(u, xmin, (U32)Fill_MapU_XSlope);
			vl = mapstart(v, xmin, (U32)Fill_MapV_XSlope);
		}
		t = texel(ul, vl) & (U32)RepMask;
		off = logoff(p);
		vf = vl << 16;
		m = (U32)Fill_CurZBufMin >> 8 | ul << 16;
		zf = (U32)Fill_CurZBufMin << 24;
		do {
			if (patch_Filler_TextureFogNZW_PtrZBuffer[off] >= (U16)m) {
				c = patch_Filler_TextureFogNZW_PtrMap[t];
				patch_Filler_TextureFogNZW_PtrLog[off] = Fill_Logical_Palette[c];
			}
			zf += patch_Filler_TextureFogNZW_DecZBuf;
			s = (uint64_t)m + patch_Filler_TextureFogNZW_DecMapUIntZBuf + (zf < patch_Filler_TextureFogNZW_DecZBuf);
			m = (U32)s;
			cy = (U8)(s >> 32);
			off++;
			t = (t & ~0xffu) | (U8)((U8)t + patch_Filler_TextureFogNZW_IntMapU + cy);
			t = (t & ~0xff00u) | (U32)adc8((U8)(t >> 8), patch_Filler_TextureFogNZW_IntMapV, &vf, patch_Filler_TextureFogNZW_DecMapV) << 8;
			t &= patch_Filler_TextureFogNZW_RepMask;
		} while (--w != 0);
	} while (--n != 0);
	Fill_CurXMin = xmin;
	Fill_CurXMax = xmax;
	Fill_CurOffLine = line;
	Fill_CurMapUMin = (S32)u;
	Fill_CurMapVMin = (S32)v;
}

/*
 * Filler_TextureChromaKeyFogNZW is polytext.asm
 * Filler_TextureChromaKeyFogNZW: Filler_TextureChromaKeyFogZBuf, the Z
 * buffer read alone
 */
void
Filler_TextureChromaKeyFogNZW(U32 nblines, U32 xmin, U32 xmax)
{
	U8 *line, *p;
	U32 n, u, v, ul, vl, vf, t, off, m, zf;
	uint64_t s;
	S32 w;
	U8 c, cy;

	n = nblines + 1;
	Fill_CurY = (S32)((U32)Fill_CurY + n);
	line = Fill_CurOffLine;
	u = (U32)Fill_CurMapUMin;
	v = (U32)Fill_CurMapVMin;
	if (Fill_Patch == 1) {
		Fill_Patch = 0;
		patch_Filler_TextureChromaKeyFogNZW_PtrMap = PtrMap;
		patch_Filler_TextureChromaKeyFogNZW_DecMapV = (U32)Fill_MapV_XSlope << 16;
		patch_Filler_TextureChromaKeyFogNZW_RepMask = (U32)RepMask;
		patch_Filler_TextureChromaKeyFogNZW_IntMapU = (U8)((U32)Fill_MapU_XSlope >> 16);
		patch_Filler_TextureChromaKeyFogNZW_IntMapV = (U8)((U32)Fill_MapV_XSlope >> 16);
		patch_Filler_TextureChromaKeyFogNZW_PtrZBuffer = PtrZBuffer;
		patch_Filler_TextureChromaKeyFogNZW_DecZBuf = (U32)Fill_ZBuf_XSlope << 24;
		patch_Filler_TextureChromaKeyFogNZW_PtrLog = Log;
		patch_Filler_TextureChromaKeyFogNZW_DecMapUIntZBuf = (U32)Fill_MapU_XSlope << 16 | ((U32)Fill_ZBuf_XSlope >> 8 & 0xffff);
		goto enter;
	}
	do {
		line += patch_Fill_VLTexture18;
		xmin += (U32)Fill_LeftSlope;
		xmax += (U32)Fill_RightSlope;
		u += (U32)Fill_MapU_LeftSlope;
		v += (U32)Fill_MapV_LeftSlope;
		Fill_CurZBufMin = (S32)((U32)Fill_CurZBufMin + (U32)Fill_ZBuf_LeftSlope);
	enter:
		w = (S32)(xmax >> 16) - (S32)(xmin >> 16);
		if (w <= 0)
			continue;
		p = line + (xmin >> 16);
		ul = u;
		vl = v;
		if (w > 16) {
			ul = mapstart(u, xmin, (U32)Fill_MapU_XSlope);
			vl = mapstart(v, xmin, (U32)Fill_MapV_XSlope);
		}
		t = texel(ul, vl) & (U32)RepMask;
		off = logoff(p);
		vf = vl << 16;
		m = (U32)Fill_CurZBufMin >> 8 | ul << 16;
		zf = (U32)Fill_CurZBufMin << 24;
		do {
			if (patch_Filler_TextureChromaKeyFogNZW_PtrZBuffer[off] >= (U16)m) {
				c = patch_Filler_TextureChromaKeyFogNZW_PtrMap[t];
				if (c != 0) {
					patch_Filler_TextureChromaKeyFogNZW_PtrLog[off] = Fill_Logical_Palette[c];
				}
			}
			zf += patch_Filler_TextureChromaKeyFogNZW_DecZBuf;
			s = (uint64_t)m + patch_Filler_TextureChromaKeyFogNZW_DecMapUIntZBuf + (zf < patch_Filler_TextureChromaKeyFogNZW_DecZBuf);
			m = (U32)s;
			cy = (U8)(s >> 32);
			off++;
			t = (t & ~0xffu) | (U8)((U8)t + patch_Filler_TextureChromaKeyFogNZW_IntMapU + cy);
			t = (t & ~0xff00u) | (U32)adc8((U8)(t >> 8), patch_Filler_TextureChromaKeyFogNZW_IntMapV, &vf, patch_Filler_TextureChromaKeyFogNZW_DecMapV) << 8;
			t &= patch_Filler_TextureChromaKeyFogNZW_RepMask;
		} while (--w != 0);
	} while (--n != 0);
	Fill_CurXMin = xmin;
	Fill_CurXMax = xmax;
	Fill_CurOffLine = line;
	Fill_CurMapUMin = (S32)u;
	Fill_CurMapVMin = (S32)v;
}
