#include <stdint.h>
#include <system/adeline.h>
#include <svga/logphys.h>
#include <polygon/poly.h>
#include <polygon/filler.h>
#include <polygon/fillstep.h>

/*
 * polygtex.asm's fillers of a texture in light: each texel through the
 * CLUT's line of the light, PtrCLUTGouraud's, the light Gouraud's or
 * dithered, the texture as polytext.asm's. Their assembly first reads
 * the bytes of each long line, to load them into the cache, and the C
 * leaves those reads out.
 */

/* the lines' steps SetScreenPitch patches */
U32	patch_Fill_VLGouraudTexture1 = SIZE_VIDEOLINE;
U32	patch_Fill_VLGouraudTexture2 = SIZE_VIDEOLINE;
U32	patch_Fill_VLGouraudTexture3 = SIZE_VIDEOLINE;
U32	patch_Fill_VLGouraudTexture4 = SIZE_VIDEOLINE;
U32	patch_Fill_VLGouraudTexture5 = SIZE_VIDEOLINE;
U32	patch_Fill_VLGouraudTexture6 = SIZE_VIDEOLINE;
U32	patch_Fill_VLGouraudTexture7 = SIZE_VIDEOLINE;
U32	patch_Fill_VLGouraudTexture8 = SIZE_VIDEOLINE;

/*
 * The slopes, the texture, the CLUT, the Z buffer and the screen, which
 * each triangle's first filler patches in: U's slope's fraction and
 * integer (DecMapU, IntMapU), V's fraction with the light's 8.8 in one
 * long (DecMapV_Gour) and its integer (IntMapV), or Z's fraction with
 * the light's (DecZBuf_Gour), and V's fraction with Z's integer
 * (DecMapV_IntZBuf), the second loop's sites of the chroma key's (2).
 */
U8	*patch_Filler_TextureGouraud_PtrMap = (U8*)0x12345678;
U8	*patch_Filler_TextureGouraud_PtrCLUT = (U8*)0x12345678;
U32	patch_Filler_TextureGouraud_DecMapU = 0x12345678;
U8	patch_Filler_TextureGouraud_IntMapU = 0x12;
U8	patch_Filler_TextureGouraud_IntMapV = 0x12;
U32	patch_Filler_TextureGouraud_DecMapV_Gour = 0x12345678;

U8	*patch_Filler_TextureDither_PtrMap = (U8*)0x12345678;
U8	*patch_Filler_TextureDither_PtrCLUT = (U8*)0x12345678;
U32	patch_Filler_TextureDither_DecMapU = 0x12345678;
U8	patch_Filler_TextureDither_IntMapU = 0x12;
U8	patch_Filler_TextureDither_IntMapV = 0x12;
U32	patch_Filler_TextureDither_DecMapV_Gour = 0x12345678;
U32	patch_Filler_TextureDither_RepMask = 0x12345678;

U8	*patch_Filler_TextureGouraudChromaKey_PtrMap = (U8*)0x12345678;
U8	*patch_Filler_TextureGouraudChromaKey_PtrMap2 = (U8*)0x12345678;
U8	*patch_Filler_TextureGouraudChromaKey_PtrCLUT = (U8*)0x12345678;
U32	patch_Filler_TextureGouraudChromaKey_DecMapU = 0x12345678;
U32	patch_Filler_TextureGouraudChromaKey_DecMapU2 = 0x12345678;
U8	patch_Filler_TextureGouraudChromaKey_IntMapU = 0x12;
U8	patch_Filler_TextureGouraudChromaKey_IntMapU2 = 0x12;
U8	patch_Filler_TextureGouraudChromaKey_IntMapV = 0x12;
U8	patch_Filler_TextureGouraudChromaKey_IntMapV2 = 0x12;
U32	patch_Filler_TextureGouraudChromaKey_DecMapV_Gour = 0x12345678;
U32	patch_Filler_TextureGouraudChromaKey_DecMapV_Gour2 = 0x12345678;

U8	*patch_Filler_TextureDitherChromaKey_PtrMap = (U8*)0x12345678;
U8	*patch_Filler_TextureDitherChromaKey_PtrMap2 = (U8*)0x12345678;
U8	*patch_Filler_TextureDitherChromaKey_PtrCLUT = (U8*)0x12345678;
U32	patch_Filler_TextureDitherChromaKey_DecMapU = 0x12345678;
U32	patch_Filler_TextureDitherChromaKey_DecMapU2 = 0x12345678;
U8	patch_Filler_TextureDitherChromaKey_IntMapU = 0x12;
U8	patch_Filler_TextureDitherChromaKey_IntMapU2 = 0x12;
U8	patch_Filler_TextureDitherChromaKey_IntMapV = 0x12;
U8	patch_Filler_TextureDitherChromaKey_IntMapV2 = 0x12;
U32	patch_Filler_TextureDitherChromaKey_DecMapV_Gour = 0x12345678;
U32	patch_Filler_TextureDitherChromaKey_DecMapV_Gour2 = 0x12345678;
U32	patch_Filler_TextureDitherChromaKey_RepMask = 0x12345678;
U32	patch_Filler_TextureDitherChromaKey_RepMask2 = 0x12345678;

U16	*patch_Filler_TextureGouraudZBuf_PtrZBuffer = (U16*)0x12345678;
U16	*patch_Filler_TextureGouraudZBuf_PtrZBuffer1 = (U16*)0x12345678;
U8	*patch_Filler_TextureGouraudZBuf_PtrLog = (U8*)0x12345678;
U8	*patch_Filler_TextureGouraudZBuf_PtrMap = (U8*)0x12345678;
U8	*patch_Filler_TextureGouraudZBuf_PtrCLUT = (U8*)0x12345678;
U32	patch_Filler_TextureGouraudZBuf_RepMask = 0x12345678;
U8	patch_Filler_TextureGouraudZBuf_IntMapU = 0x12;
U32	patch_Filler_TextureGouraudZBuf_DecMapU = 0x12345678;
U32	patch_Filler_TextureGouraudZBuf_DecZBuf_Gour = 0x12345678;
U32	patch_Filler_TextureGouraudZBuf_DecMapV_IntZBuf = 0x12345678;
U8	patch_Filler_TextureGouraudZBuf_IntMapV = 0x12;

U16	*patch_Filler_TextureGouraudChromaKeyZBuf_PtrZBuffer = (U16*)0x12345678;
U16	*patch_Filler_TextureGouraudChromaKeyZBuf_PtrZBuffer1 = (U16*)0x12345678;
U8	*patch_Filler_TextureGouraudChromaKeyZBuf_PtrLog = (U8*)0x12345678;
U8	*patch_Filler_TextureGouraudChromaKeyZBuf_PtrMap = (U8*)0x12345678;
U8	*patch_Filler_TextureGouraudChromaKeyZBuf_PtrCLUT = (U8*)0x12345678;
U32	patch_Filler_TextureGouraudChromaKeyZBuf_RepMask = 0x12345678;
U8	patch_Filler_TextureGouraudChromaKeyZBuf_IntMapU = 0x12;
U32	patch_Filler_TextureGouraudChromaKeyZBuf_DecMapU = 0x12345678;
U32	patch_Filler_TextureGouraudChromaKeyZBuf_DecZBuf_Gour = 0x12345678;
U32	patch_Filler_TextureGouraudChromaKeyZBuf_DecMapV_IntZBuf = 0x12345678;
U8	patch_Filler_TextureGouraudChromaKeyZBuf_IntMapV = 0x12;

U16	*patch_Filler_TextureGouraudNZW_PtrZBuffer = (U16*)0x12345678;
U8	*patch_Filler_TextureGouraudNZW_PtrLog = (U8*)0x12345678;
U8	*patch_Filler_TextureGouraudNZW_PtrMap = (U8*)0x12345678;
U8	*patch_Filler_TextureGouraudNZW_PtrCLUT = (U8*)0x12345678;
U32	patch_Filler_TextureGouraudNZW_RepMask = 0x12345678;
U8	patch_Filler_TextureGouraudNZW_IntMapU = 0x12;
U32	patch_Filler_TextureGouraudNZW_DecMapU = 0x12345678;
U32	patch_Filler_TextureGouraudNZW_DecZBuf_Gour = 0x12345678;
U32	patch_Filler_TextureGouraudNZW_DecMapV_IntZBuf = 0x12345678;
U8	patch_Filler_TextureGouraudNZW_IntMapV = 0x12;

U16	*patch_Filler_TextureGouraudChromaKeyNZW_PtrZBuffer = (U16*)0x12345678;
U8	*patch_Filler_TextureGouraudChromaKeyNZW_PtrLog = (U8*)0x12345678;
U8	*patch_Filler_TextureGouraudChromaKeyNZW_PtrMap = (U8*)0x12345678;
U8	*patch_Filler_TextureGouraudChromaKeyNZW_PtrCLUT = (U8*)0x12345678;
U32	patch_Filler_TextureGouraudChromaKeyNZW_RepMask = 0x12345678;
U8	patch_Filler_TextureGouraudChromaKeyNZW_IntMapU = 0x12;
U32	patch_Filler_TextureGouraudChromaKeyNZW_DecMapU = 0x12345678;
U32	patch_Filler_TextureGouraudChromaKeyNZW_DecZBuf_Gour = 0x12345678;
U32	patch_Filler_TextureGouraudChromaKeyNZW_DecMapV_IntZBuf = 0x12345678;
U8	patch_Filler_TextureGouraudChromaKeyNZW_IntMapV = 0x12;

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

/*
 * The texel's index of U and V 8.16 ANDed with mask: V's integer's low
 * byte in the high byte, U's in the low. FIXED: LBA2.DOS and LBA2.EXE's
 * Filler_TextureGouraud, Filler_TextureDither and their chroma key's
 * forms AND RepMask with all of EAX, whose high word holds what
 * Fill_Gouraud_XSlope, Fill_MapU_XSlope or a long line's products left
 * there, so that a RepMask of more than 16 bits (the game's have 16)
 * reads past the texture. The assembly, clearing EAX, and the C take U's
 * and V's bytes alone.
 */
static U32
texel(U32 u, U32 v, U32 mask)
{
	return ((v >> 8 & 0xff00) | (u >> 16 & 0xff)) & mask;
}

/* the screen's offset of p, from Log, as the fillers of the Z buffer address both by it */
static U32
logoff(const U8 *p)
{
	return (U32)(p - (U8*)Log);
}

/* an add of 32 bits and a carry, its carry out in *c */
static U32
addc(U32 a, U32 b, U8 *c)
{
	uint64_t s;

	s = (uint64_t)a + b + *c;
	*c = (U8)(s >> 32);
	return (U32)s;
}

/*
 * Filler_TextureGouraud is polygtex.asm Filler_TextureGouraud: each
 * texel through the CLUT's line of the light's integer, the light 8.8
 * stepped with V's fraction in one long, its carry out of the low word
 * running into V.
 */
void
Filler_TextureGouraud(U32 nblines, U32 xmin, U32 xmax)
{
	U8 *line, *p;
	U32 n, u, v, ul, vl, gl, uf, m, t, mask;
	S32 w;
	U8 c, cy, light;

	n = nblines + 1;
	Fill_CurY = (S32)((U32)Fill_CurY + n);
	line = Fill_CurOffLine;
	u = (U32)Fill_CurMapUMin;
	v = (U32)Fill_CurMapVMin;
	if (Fill_Patch == 1) {
		Fill_Patch = 0;
		patch_Filler_TextureGouraud_PtrMap = PtrMap;
		patch_Filler_TextureGouraud_PtrCLUT = PtrCLUTGouraud;
		patch_Filler_TextureGouraud_DecMapU = (U32)Fill_MapU_XSlope << 16;
		patch_Filler_TextureGouraud_IntMapU = (U8)((U32)Fill_MapU_XSlope >> 16);
		patch_Filler_TextureGouraud_IntMapV = (U8)((U32)Fill_MapV_XSlope >> 16);
		patch_Filler_TextureGouraud_DecMapV_Gour = (U32)Fill_MapV_XSlope<<16 | ((U32)Fill_Gouraud_XSlope>>8 & 0xffff);
		goto enter;
	}
	do {
		line += patch_Fill_VLGouraudTexture1;
		xmin += (U32)Fill_LeftSlope;
		xmax += (U32)Fill_RightSlope;
		u += (U32)Fill_MapU_LeftSlope;
		v += (U32)Fill_MapV_LeftSlope;
		Fill_CurGouraudMin = (S32)((U32)Fill_CurGouraudMin + (U32)Fill_Gouraud_LeftSlope);
	enter:
		w = (S32)(xmax >> 16) - (S32)(xmin >> 16);
		if (w <= 0)
			continue;
		p = line + (xmin >> 16);
		gl = (U32)Fill_CurGouraudMin;
		ul = u;
		vl = v;
		if (w > 16) {
			gl = linestart(gl, xmin, (U32)Fill_Gouraud_XSlope);
			ul = linestart(u, xmin, (U32)Fill_MapU_XSlope);
			vl = linestart(v, xmin, (U32)Fill_MapV_XSlope);
		}
		mask = (U32)RepMask;
		t = texel(ul, vl, mask);
		uf = ul << 16;
		m = (gl >> 8 & 0xffff) | vl << 16;
		light = (U8)(gl >> 16);
		do {
			c = patch_Filler_TextureGouraud_PtrMap[t];
			t = (t & ~0xffu) | adc8((U8)t, patch_Filler_TextureGouraud_IntMapU, &uf, patch_Filler_TextureGouraud_DecMapU);
			cy = 0;
			m = addc(m, patch_Filler_TextureGouraud_DecMapV_Gour, &cy);
			t = (t & ~0xff00u) | (U32)(U8)((U8)(t >> 8) + patch_Filler_TextureGouraud_IntMapV + cy) << 8;
			*p++ = patch_Filler_TextureGouraud_PtrCLUT[(U32)light<<8 | c];
			light = (U8)(m >> 8);
			t &= mask;
		} while (--w != 0);
	} while (--n != 0);
	Fill_CurXMin = xmin;
	Fill_CurXMax = xmax;
	Fill_CurOffLine = line;
	Fill_CurMapUMin = (S32)u;
	Fill_CurMapVMin = (S32)v;
}

/*
 * Filler_TextureDither is polygtex.asm Filler_TextureDither:
 * Filler_TextureGouraud of a dithered light, each pixel's light the
 * integer of its 8.8 plus the fraction the pixel before left, a long
 * line's first light Fill_CurGouraudMin's.
 */
void
Filler_TextureDither(U32 nblines, U32 xmin, U32 xmax)
{
	U8 *line, *p;
	U32 n, u, v, ul, vl, uf, m, e, t;
	S32 w;
	U8 c, cy, light;

	n = nblines + 1;
	Fill_CurY = (S32)((U32)Fill_CurY + n);
	line = Fill_CurOffLine;
	u = (U32)Fill_CurMapUMin;
	v = (U32)Fill_CurMapVMin;
	if (Fill_Patch == 1) {
		Fill_Patch = 0;
		patch_Filler_TextureDither_PtrMap = PtrMap;
		patch_Filler_TextureDither_PtrCLUT = PtrCLUTGouraud;
		patch_Filler_TextureDither_DecMapU = (U32)Fill_MapU_XSlope << 16;
		patch_Filler_TextureDither_IntMapU = (U8)((U32)Fill_MapU_XSlope >> 16);
		patch_Filler_TextureDither_IntMapV = (U8)((U32)Fill_MapV_XSlope >> 16);
		patch_Filler_TextureDither_DecMapV_Gour = (U32)Fill_MapV_XSlope<<16 | ((U32)Fill_Gouraud_XSlope>>8 & 0xffff);
		patch_Filler_TextureDither_RepMask = (U32)RepMask;
		goto enter;
	}
	do {
		line += patch_Fill_VLGouraudTexture2;
		xmin += (U32)Fill_LeftSlope;
		xmax += (U32)Fill_RightSlope;
		u += (U32)Fill_MapU_LeftSlope;
		v += (U32)Fill_MapV_LeftSlope;
		Fill_CurGouraudMin = (S32)((U32)Fill_CurGouraudMin + (U32)Fill_Gouraud_LeftSlope);
	enter:
		w = (S32)(xmax >> 16) - (S32)(xmin >> 16);
		if (w <= 0)
			continue;
		p = line + (xmin >> 16);
		ul = u;
		vl = v;
		if (w > 16) {
			ul = linestart(u, xmin, (U32)Fill_MapU_XSlope);
			vl = linestart(v, xmin, (U32)Fill_MapV_XSlope);
		}
		t = texel(ul, vl, (U32)RepMask);
		uf = ul << 16;
		e = (U32)Fill_CurGouraudMin >> 8 & 0xffff;
		m = vl<<16 | e;
		light = (U8)(e >> 8);
		do {
			c = patch_Filler_TextureDither_PtrMap[t];
			t = (t & ~0xffu) | adc8((U8)t, patch_Filler_TextureDither_IntMapU, &uf, patch_Filler_TextureDither_DecMapU);
			cy = 0;
			m = addc(m, patch_Filler_TextureDither_DecMapV_Gour, &cy);
			t = (t & ~0xff00u) | (U32)(U8)((U8)(t >> 8) + patch_Filler_TextureDither_IntMapV + cy) << 8;
			*p++ = patch_Filler_TextureDither_PtrCLUT[(U32)light<<8 | c];
			e = (e & ~0xff00u) + m;
			light = (U8)(e >> 8);
			t &= patch_Filler_TextureDither_RepMask;
		} while (--w != 0);
	} while (--n != 0);
	Fill_CurXMin = xmin;
	Fill_CurXMax = xmax;
	Fill_CurOffLine = line;
	Fill_CurMapUMin = (S32)u;
	Fill_CurMapVMin = (S32)v;
}

/*
 * Filler_TextureGouraudChromaKey is polygtex.asm
 * Filler_TextureGouraudChromaKey: Filler_TextureGouraud, the texels 0
 * left out, a pixel's steps from the sites of the loop its pixel before
 * chose, the shown's or the hidden's.
 */
void
Filler_TextureGouraudChromaKey(U32 nblines, U32 xmin, U32 xmax)
{
	U8 *line, *p;
	U32 n, u, v, ul, vl, gl, uf, m, t, mask;
	S32 w;
	U8 c, cy, light;
	int shown;

	n = nblines + 1;
	Fill_CurY = (S32)((U32)Fill_CurY + n);
	line = Fill_CurOffLine;
	u = (U32)Fill_CurMapUMin;
	v = (U32)Fill_CurMapVMin;
	if (Fill_Patch == 1) {
		Fill_Patch = 0;
		patch_Filler_TextureGouraudChromaKey_PtrMap = PtrMap;
		patch_Filler_TextureGouraudChromaKey_PtrMap2 = PtrMap;
		patch_Filler_TextureGouraudChromaKey_PtrCLUT = PtrCLUTGouraud;
		patch_Filler_TextureGouraudChromaKey_DecMapU = (U32)Fill_MapU_XSlope << 16;
		patch_Filler_TextureGouraudChromaKey_DecMapU2 = (U32)Fill_MapU_XSlope << 16;
		patch_Filler_TextureGouraudChromaKey_IntMapU = (U8)((U32)Fill_MapU_XSlope >> 16);
		patch_Filler_TextureGouraudChromaKey_IntMapU2 = (U8)((U32)Fill_MapU_XSlope >> 16);
		patch_Filler_TextureGouraudChromaKey_IntMapV = (U8)((U32)Fill_MapV_XSlope >> 16);
		patch_Filler_TextureGouraudChromaKey_IntMapV2 = (U8)((U32)Fill_MapV_XSlope >> 16);
		patch_Filler_TextureGouraudChromaKey_DecMapV_Gour = (U32)Fill_MapV_XSlope<<16 | ((U32)Fill_Gouraud_XSlope>>8 & 0xffff);
		patch_Filler_TextureGouraudChromaKey_DecMapV_Gour2 = (U32)Fill_MapV_XSlope<<16 | ((U32)Fill_Gouraud_XSlope>>8 & 0xffff);
		goto enter;
	}
	do {
		line += patch_Fill_VLGouraudTexture3;
		xmin += (U32)Fill_LeftSlope;
		xmax += (U32)Fill_RightSlope;
		u += (U32)Fill_MapU_LeftSlope;
		v += (U32)Fill_MapV_LeftSlope;
		Fill_CurGouraudMin = (S32)((U32)Fill_CurGouraudMin + (U32)Fill_Gouraud_LeftSlope);
	enter:
		w = (S32)(xmax >> 16) - (S32)(xmin >> 16);
		if (w <= 0)
			continue;
		p = line + (xmin >> 16);
		gl = (U32)Fill_CurGouraudMin;
		ul = u;
		vl = v;
		if (w > 16) {
			gl = linestart(gl, xmin, (U32)Fill_Gouraud_XSlope);
			ul = linestart(u, xmin, (U32)Fill_MapU_XSlope);
			vl = linestart(v, xmin, (U32)Fill_MapV_XSlope);
		}
		mask = (U32)RepMask;
		t = texel(ul, vl, mask);
		uf = ul << 16;
		m = (gl >> 8 & 0xffff) | vl << 16;
		light = (U8)(gl >> 16);
		shown = 1;
		do {
			cy = 0;
			if (shown) {
				c = patch_Filler_TextureGouraudChromaKey_PtrMap[t];
				t = (t & ~0xffu) | adc8((U8)t, patch_Filler_TextureGouraudChromaKey_IntMapU, &uf,
					patch_Filler_TextureGouraudChromaKey_DecMapU);
				m = addc(m, patch_Filler_TextureGouraudChromaKey_DecMapV_Gour, &cy);
				t = (t & ~0xff00u) | (U32)(U8)((U8)(t >> 8) + patch_Filler_TextureGouraudChromaKey_IntMapV + cy) << 8;
			} else {
				c = patch_Filler_TextureGouraudChromaKey_PtrMap2[t];
				t = (t & ~0xffu) | adc8((U8)t, patch_Filler_TextureGouraudChromaKey_IntMapU2, &uf,
					patch_Filler_TextureGouraudChromaKey_DecMapU2);
				m = addc(m, patch_Filler_TextureGouraudChromaKey_DecMapV_Gour2, &cy);
				t = (t & ~0xff00u) | (U32)(U8)((U8)(t >> 8) + patch_Filler_TextureGouraudChromaKey_IntMapV2 + cy) << 8;
			}
			p++;
			shown = c != 0;
			if (shown)
				p[-1] = patch_Filler_TextureGouraudChromaKey_PtrCLUT[(U32)light<<8 | c];
			t &= mask;
			light = (U8)(m >> 8);
		} while (--w != 0);
	} while (--n != 0);
	Fill_CurXMin = xmin;
	Fill_CurXMax = xmax;
	Fill_CurOffLine = line;
	Fill_CurMapUMin = (S32)u;
	Fill_CurMapVMin = (S32)v;
}

/*
 * Filler_TextureDitherChromaKey is polygtex.asm
 * Filler_TextureDitherChromaKey: Filler_TextureDither, the texels 0 left
 * out. Its assembly's hidden pixels go back to the first loop too, which
 * makes its second loop, whose sites it patches all the same, dead code.
 */
void
Filler_TextureDitherChromaKey(U32 nblines, U32 xmin, U32 xmax)
{
	U8 *line, *p;
	U32 n, u, v, ul, vl, uf, m, e, t;
	S32 w;
	U8 c, cy, light;

	n = nblines + 1;
	Fill_CurY = (S32)((U32)Fill_CurY + n);
	line = Fill_CurOffLine;
	u = (U32)Fill_CurMapUMin;
	v = (U32)Fill_CurMapVMin;
	if (Fill_Patch == 1) {
		Fill_Patch = 0;
		patch_Filler_TextureDitherChromaKey_PtrMap = PtrMap;
		patch_Filler_TextureDitherChromaKey_PtrMap2 = PtrMap;
		patch_Filler_TextureDitherChromaKey_PtrCLUT = PtrCLUTGouraud;
		patch_Filler_TextureDitherChromaKey_DecMapU = (U32)Fill_MapU_XSlope << 16;
		patch_Filler_TextureDitherChromaKey_DecMapU2 = (U32)Fill_MapU_XSlope << 16;
		patch_Filler_TextureDitherChromaKey_IntMapU = (U8)((U32)Fill_MapU_XSlope >> 16);
		patch_Filler_TextureDitherChromaKey_IntMapU2 = (U8)((U32)Fill_MapU_XSlope >> 16);
		patch_Filler_TextureDitherChromaKey_IntMapV = (U8)((U32)Fill_MapV_XSlope >> 16);
		patch_Filler_TextureDitherChromaKey_IntMapV2 = (U8)((U32)Fill_MapV_XSlope >> 16);
		patch_Filler_TextureDitherChromaKey_DecMapV_Gour = (U32)Fill_MapV_XSlope<<16 | ((U32)Fill_Gouraud_XSlope>>8 & 0xffff);
		patch_Filler_TextureDitherChromaKey_DecMapV_Gour2 = (U32)Fill_MapV_XSlope<<16 | ((U32)Fill_Gouraud_XSlope>>8 & 0xffff);
		patch_Filler_TextureDitherChromaKey_RepMask = (U32)RepMask;
		patch_Filler_TextureDitherChromaKey_RepMask2 = (U32)RepMask;
		goto enter;
	}
	do {
		line += patch_Fill_VLGouraudTexture4;
		xmin += (U32)Fill_LeftSlope;
		xmax += (U32)Fill_RightSlope;
		u += (U32)Fill_MapU_LeftSlope;
		v += (U32)Fill_MapV_LeftSlope;
		Fill_CurGouraudMin = (S32)((U32)Fill_CurGouraudMin + (U32)Fill_Gouraud_LeftSlope);
	enter:
		w = (S32)(xmax >> 16) - (S32)(xmin >> 16);
		if (w <= 0)
			continue;
		p = line + (xmin >> 16);
		ul = u;
		vl = v;
		if (w > 16) {
			ul = linestart(u, xmin, (U32)Fill_MapU_XSlope);
			vl = linestart(v, xmin, (U32)Fill_MapV_XSlope);
		}
		t = texel(ul, vl, (U32)RepMask);
		uf = ul << 16;
		e = (U32)Fill_CurGouraudMin >> 8 & 0xffff;
		m = vl<<16 | e;
		light = (U8)(e >> 8);
		do {
			c = patch_Filler_TextureDitherChromaKey_PtrMap[t];
			t = (t & ~0xffu) | adc8((U8)t, patch_Filler_TextureDitherChromaKey_IntMapU, &uf,
				patch_Filler_TextureDitherChromaKey_DecMapU);
			cy = 0;
			m = addc(m, patch_Filler_TextureDitherChromaKey_DecMapV_Gour, &cy);
			t = (t & ~0xff00u) | (U32)(U8)((U8)(t >> 8) + patch_Filler_TextureDitherChromaKey_IntMapV + cy) << 8;
			p++;
			if (c != 0) {
				p[-1] = patch_Filler_TextureDitherChromaKey_PtrCLUT[(U32)light<<8 | c];
				e = (e & ~0xff00u) + m;
				light = (U8)(e >> 8);
				t &= patch_Filler_TextureDitherChromaKey_RepMask;
			} else {
				t &= patch_Filler_TextureDitherChromaKey_RepMask2;
				e = (e & ~0xff00u) + m;
				light = (U8)(e >> 8);
			}
		} while (--w != 0);
	} while (--n != 0);
	Fill_CurXMin = xmin;
	Fill_CurXMax = xmax;
	Fill_CurOffLine = line;
	Fill_CurMapUMin = (S32)u;
	Fill_CurMapVMin = (S32)v;
}

/*
 * Filler_TextureGouraudZBuf is polygtex.asm Filler_TextureGouraudZBuf:
 * Filler_TextureGouraud where the Z buffer holds Z or farther, Z written
 * there, the light 8.8 stepped with Z's fraction in one long and Z's
 * integer with V's fraction, each one's carry into the next.
 */
void
Filler_TextureGouraudZBuf(U32 nblines, U32 xmin, U32 xmax)
{
	U8 *line, *p;
	U32 n, u, v, ul, vl, gl, uf, m, e, t, off;
	S32 w;
	U8 c, cy, light;

	n = nblines + 1;
	Fill_CurY = (S32)((U32)Fill_CurY + n);
	line = Fill_CurOffLine;
	u = (U32)Fill_CurMapUMin;
	v = (U32)Fill_CurMapVMin;
	if (Fill_Patch == 1) {
		Fill_Patch = 0;
		patch_Filler_TextureGouraudZBuf_PtrZBuffer = PtrZBuffer;
		patch_Filler_TextureGouraudZBuf_PtrZBuffer1 = PtrZBuffer;
		patch_Filler_TextureGouraudZBuf_PtrLog = Log;
		patch_Filler_TextureGouraudZBuf_PtrMap = PtrMap;
		patch_Filler_TextureGouraudZBuf_PtrCLUT = PtrCLUTGouraud;
		patch_Filler_TextureGouraudZBuf_RepMask = (U32)RepMask;
		patch_Filler_TextureGouraudZBuf_IntMapU = (U8)((U32)Fill_MapU_XSlope >> 16);
		patch_Filler_TextureGouraudZBuf_DecMapU = (U32)Fill_MapU_XSlope << 16;
		patch_Filler_TextureGouraudZBuf_DecZBuf_Gour = (U32)Fill_ZBuf_XSlope<<24 | ((U32)Fill_Gouraud_XSlope>>8 & 0xffff);
		patch_Filler_TextureGouraudZBuf_DecMapV_IntZBuf = (U32)Fill_MapV_XSlope<<16 | (U32)Fill_ZBuf_XSlope>>8;
		patch_Filler_TextureGouraudZBuf_IntMapV = (U8)((U32)Fill_MapV_XSlope >> 16);
		goto enter;
	}
	do {
		line += patch_Fill_VLGouraudTexture5;
		xmin += (U32)Fill_LeftSlope;
		xmax += (U32)Fill_RightSlope;
		u += (U32)Fill_MapU_LeftSlope;
		v += (U32)Fill_MapV_LeftSlope;
		Fill_CurGouraudMin = (S32)((U32)Fill_CurGouraudMin + (U32)Fill_Gouraud_LeftSlope);
		Fill_CurZBufMin = (S32)((U32)Fill_CurZBufMin + (U32)Fill_ZBuf_LeftSlope);
	enter:
		w = (S32)(xmax >> 16) - (S32)(xmin >> 16);
		if (w <= 0)
			continue;
		p = line + (xmin >> 16);
		gl = (U32)Fill_CurGouraudMin;
		ul = u;
		vl = v;
		if (w > 16) {
			gl = linestart(gl, xmin, (U32)Fill_Gouraud_XSlope);
			ul = linestart(u, xmin, (U32)Fill_MapU_XSlope);
			vl = linestart(v, xmin, (U32)Fill_MapV_XSlope);
		}
		off = logoff(p);
		t = texel(ul, vl, (U32)RepMask);
		uf = ul << 16;
		m = vl<<16 | (U32)Fill_CurZBufMin>>8;
		e = gl>>8 | (U32)Fill_CurZBufMin<<24;
		light = (U8)(e >> 8);
		do {
			if (patch_Filler_TextureGouraudZBuf_PtrZBuffer[off] >= (U16)m) {
				c = patch_Filler_TextureGouraudZBuf_PtrMap[t];
				patch_Filler_TextureGouraudZBuf_PtrZBuffer1[off] = (U16)m;
				patch_Filler_TextureGouraudZBuf_PtrLog[off] = patch_Filler_TextureGouraudZBuf_PtrCLUT[(U32)light<<8 | c];
			}
			t = (t & ~0xffu) | adc8((U8)t, patch_Filler_TextureGouraudZBuf_IntMapU, &uf,
				patch_Filler_TextureGouraudZBuf_DecMapU);
			cy = 0;
			e = addc(e, patch_Filler_TextureGouraudZBuf_DecZBuf_Gour, &cy);
			m = addc(m, patch_Filler_TextureGouraudZBuf_DecMapV_IntZBuf, &cy);
			off++;
			t = (t & ~0xff00u) | (U32)(U8)((U8)(t >> 8) + patch_Filler_TextureGouraudZBuf_IntMapV + cy) << 8;
			light = (U8)(e >> 8);
			t &= patch_Filler_TextureGouraudZBuf_RepMask;
		} while (--w != 0);
	} while (--n != 0);
	Fill_CurXMin = xmin;
	Fill_CurXMax = xmax;
	Fill_CurOffLine = line;
	Fill_CurMapUMin = (S32)u;
	Fill_CurMapVMin = (S32)v;
}

/*
 * Filler_TextureGouraudChromaKeyZBuf is polygtex.asm
 * Filler_TextureGouraudChromaKeyZBuf: Filler_TextureGouraudZBuf, the
 * texels 0 left out before the Z buffer is read.
 */
void
Filler_TextureGouraudChromaKeyZBuf(U32 nblines, U32 xmin, U32 xmax)
{
	U8 *line, *p;
	U32 n, u, v, ul, vl, gl, uf, m, e, t, off;
	S32 w;
	U8 c, cy, light;

	n = nblines + 1;
	Fill_CurY = (S32)((U32)Fill_CurY + n);
	line = Fill_CurOffLine;
	u = (U32)Fill_CurMapUMin;
	v = (U32)Fill_CurMapVMin;
	if (Fill_Patch == 1) {
		Fill_Patch = 0;
		patch_Filler_TextureGouraudChromaKeyZBuf_PtrZBuffer = PtrZBuffer;
		patch_Filler_TextureGouraudChromaKeyZBuf_PtrZBuffer1 = PtrZBuffer;
		patch_Filler_TextureGouraudChromaKeyZBuf_PtrLog = Log;
		patch_Filler_TextureGouraudChromaKeyZBuf_PtrMap = PtrMap;
		patch_Filler_TextureGouraudChromaKeyZBuf_PtrCLUT = PtrCLUTGouraud;
		patch_Filler_TextureGouraudChromaKeyZBuf_RepMask = (U32)RepMask;
		patch_Filler_TextureGouraudChromaKeyZBuf_IntMapU = (U8)((U32)Fill_MapU_XSlope >> 16);
		patch_Filler_TextureGouraudChromaKeyZBuf_DecMapU = (U32)Fill_MapU_XSlope << 16;
		patch_Filler_TextureGouraudChromaKeyZBuf_DecZBuf_Gour = (U32)Fill_ZBuf_XSlope<<24 | ((U32)Fill_Gouraud_XSlope>>8 & 0xffff);
		patch_Filler_TextureGouraudChromaKeyZBuf_DecMapV_IntZBuf = (U32)Fill_MapV_XSlope<<16 | (U32)Fill_ZBuf_XSlope>>8;
		patch_Filler_TextureGouraudChromaKeyZBuf_IntMapV = (U8)((U32)Fill_MapV_XSlope >> 16);
		goto enter;
	}
	do {
		line += patch_Fill_VLGouraudTexture6;
		xmin += (U32)Fill_LeftSlope;
		xmax += (U32)Fill_RightSlope;
		u += (U32)Fill_MapU_LeftSlope;
		v += (U32)Fill_MapV_LeftSlope;
		Fill_CurGouraudMin = (S32)((U32)Fill_CurGouraudMin + (U32)Fill_Gouraud_LeftSlope);
		Fill_CurZBufMin = (S32)((U32)Fill_CurZBufMin + (U32)Fill_ZBuf_LeftSlope);
	enter:
		w = (S32)(xmax >> 16) - (S32)(xmin >> 16);
		if (w <= 0)
			continue;
		p = line + (xmin >> 16);
		gl = (U32)Fill_CurGouraudMin;
		ul = u;
		vl = v;
		if (w > 16) {
			gl = linestart(gl, xmin, (U32)Fill_Gouraud_XSlope);
			ul = linestart(u, xmin, (U32)Fill_MapU_XSlope);
			vl = linestart(v, xmin, (U32)Fill_MapV_XSlope);
		}
		off = logoff(p);
		t = texel(ul, vl, (U32)RepMask);
		uf = ul << 16;
		m = vl<<16 | (U32)Fill_CurZBufMin>>8;
		e = gl>>8 | (U32)Fill_CurZBufMin<<24;
		light = (U8)(e >> 8);
		do {
			c = patch_Filler_TextureGouraudChromaKeyZBuf_PtrMap[t];
			if (c != 0 && patch_Filler_TextureGouraudChromaKeyZBuf_PtrZBuffer[off] >= (U16)m) {
				patch_Filler_TextureGouraudChromaKeyZBuf_PtrZBuffer1[off] = (U16)m;
				patch_Filler_TextureGouraudChromaKeyZBuf_PtrLog[off] =
					patch_Filler_TextureGouraudChromaKeyZBuf_PtrCLUT[(U32)light<<8 | c];
			}
			t = (t & ~0xffu) | adc8((U8)t, patch_Filler_TextureGouraudChromaKeyZBuf_IntMapU, &uf,
				patch_Filler_TextureGouraudChromaKeyZBuf_DecMapU);
			cy = 0;
			e = addc(e, patch_Filler_TextureGouraudChromaKeyZBuf_DecZBuf_Gour, &cy);
			m = addc(m, patch_Filler_TextureGouraudChromaKeyZBuf_DecMapV_IntZBuf, &cy);
			off++;
			t = (t & ~0xff00u) | (U32)(U8)((U8)(t >> 8) + patch_Filler_TextureGouraudChromaKeyZBuf_IntMapV + cy) << 8;
			light = (U8)(e >> 8);
			t &= patch_Filler_TextureGouraudChromaKeyZBuf_RepMask;
		} while (--w != 0);
	} while (--n != 0);
	Fill_CurXMin = xmin;
	Fill_CurXMax = xmax;
	Fill_CurOffLine = line;
	Fill_CurMapUMin = (S32)u;
	Fill_CurMapVMin = (S32)v;
}

/* Filler_TextureGouraudNZW is polygtex.asm Filler_TextureGouraudNZW: Filler_TextureGouraudZBuf, the Z buffer read alone */
void
Filler_TextureGouraudNZW(U32 nblines, U32 xmin, U32 xmax)
{
	U8 *line, *p;
	U32 n, u, v, ul, vl, gl, uf, m, e, t, off;
	S32 w;
	U8 c, cy, light;

	n = nblines + 1;
	Fill_CurY = (S32)((U32)Fill_CurY + n);
	line = Fill_CurOffLine;
	u = (U32)Fill_CurMapUMin;
	v = (U32)Fill_CurMapVMin;
	if (Fill_Patch == 1) {
		Fill_Patch = 0;
		patch_Filler_TextureGouraudNZW_PtrZBuffer = PtrZBuffer;
		patch_Filler_TextureGouraudNZW_PtrLog = Log;
		patch_Filler_TextureGouraudNZW_PtrMap = PtrMap;
		patch_Filler_TextureGouraudNZW_PtrCLUT = PtrCLUTGouraud;
		patch_Filler_TextureGouraudNZW_RepMask = (U32)RepMask;
		patch_Filler_TextureGouraudNZW_IntMapU = (U8)((U32)Fill_MapU_XSlope >> 16);
		patch_Filler_TextureGouraudNZW_DecMapU = (U32)Fill_MapU_XSlope << 16;
		patch_Filler_TextureGouraudNZW_DecZBuf_Gour = (U32)Fill_ZBuf_XSlope<<24 | ((U32)Fill_Gouraud_XSlope>>8 & 0xffff);
		patch_Filler_TextureGouraudNZW_DecMapV_IntZBuf = (U32)Fill_MapV_XSlope<<16 | (U32)Fill_ZBuf_XSlope>>8;
		patch_Filler_TextureGouraudNZW_IntMapV = (U8)((U32)Fill_MapV_XSlope >> 16);
		goto enter;
	}
	do {
		line += patch_Fill_VLGouraudTexture7;
		xmin += (U32)Fill_LeftSlope;
		xmax += (U32)Fill_RightSlope;
		u += (U32)Fill_MapU_LeftSlope;
		v += (U32)Fill_MapV_LeftSlope;
		Fill_CurGouraudMin = (S32)((U32)Fill_CurGouraudMin + (U32)Fill_Gouraud_LeftSlope);
		Fill_CurZBufMin = (S32)((U32)Fill_CurZBufMin + (U32)Fill_ZBuf_LeftSlope);
	enter:
		w = (S32)(xmax >> 16) - (S32)(xmin >> 16);
		if (w <= 0)
			continue;
		p = line + (xmin >> 16);
		gl = (U32)Fill_CurGouraudMin;
		ul = u;
		vl = v;
		if (w > 16) {
			gl = linestart(gl, xmin, (U32)Fill_Gouraud_XSlope);
			ul = linestart(u, xmin, (U32)Fill_MapU_XSlope);
			vl = linestart(v, xmin, (U32)Fill_MapV_XSlope);
		}
		off = logoff(p);
		t = texel(ul, vl, (U32)RepMask);
		uf = ul << 16;
		m = vl<<16 | (U32)Fill_CurZBufMin>>8;
		e = gl>>8 | (U32)Fill_CurZBufMin<<24;
		light = (U8)(e >> 8);
		do {
			if (patch_Filler_TextureGouraudNZW_PtrZBuffer[off] >= (U16)m) {
				c = patch_Filler_TextureGouraudNZW_PtrMap[t];
				patch_Filler_TextureGouraudNZW_PtrLog[off] = patch_Filler_TextureGouraudNZW_PtrCLUT[(U32)light<<8 | c];
			}
			t = (t & ~0xffu) | adc8((U8)t, patch_Filler_TextureGouraudNZW_IntMapU, &uf,
				patch_Filler_TextureGouraudNZW_DecMapU);
			cy = 0;
			e = addc(e, patch_Filler_TextureGouraudNZW_DecZBuf_Gour, &cy);
			m = addc(m, patch_Filler_TextureGouraudNZW_DecMapV_IntZBuf, &cy);
			off++;
			t = (t & ~0xff00u) | (U32)(U8)((U8)(t >> 8) + patch_Filler_TextureGouraudNZW_IntMapV + cy) << 8;
			light = (U8)(e >> 8);
			t &= patch_Filler_TextureGouraudNZW_RepMask;
		} while (--w != 0);
	} while (--n != 0);
	Fill_CurXMin = xmin;
	Fill_CurXMax = xmax;
	Fill_CurOffLine = line;
	Fill_CurMapUMin = (S32)u;
	Fill_CurMapVMin = (S32)v;
}

/*
 * Filler_TextureGouraudChromaKeyNZW is polygtex.asm
 * Filler_TextureGouraudChromaKeyNZW: Filler_TextureGouraudChromaKeyZBuf,
 * the Z buffer read alone.
 */
void
Filler_TextureGouraudChromaKeyNZW(U32 nblines, U32 xmin, U32 xmax)
{
	U8 *line, *p;
	U32 n, u, v, ul, vl, gl, uf, m, e, t, off;
	S32 w;
	U8 c, cy, light;

	n = nblines + 1;
	Fill_CurY = (S32)((U32)Fill_CurY + n);
	line = Fill_CurOffLine;
	u = (U32)Fill_CurMapUMin;
	v = (U32)Fill_CurMapVMin;
	if (Fill_Patch == 1) {
		Fill_Patch = 0;
		patch_Filler_TextureGouraudChromaKeyNZW_PtrZBuffer = PtrZBuffer;
		patch_Filler_TextureGouraudChromaKeyNZW_PtrLog = Log;
		patch_Filler_TextureGouraudChromaKeyNZW_PtrMap = PtrMap;
		patch_Filler_TextureGouraudChromaKeyNZW_PtrCLUT = PtrCLUTGouraud;
		patch_Filler_TextureGouraudChromaKeyNZW_RepMask = (U32)RepMask;
		patch_Filler_TextureGouraudChromaKeyNZW_IntMapU = (U8)((U32)Fill_MapU_XSlope >> 16);
		patch_Filler_TextureGouraudChromaKeyNZW_DecMapU = (U32)Fill_MapU_XSlope << 16;
		patch_Filler_TextureGouraudChromaKeyNZW_DecZBuf_Gour = (U32)Fill_ZBuf_XSlope<<24 | ((U32)Fill_Gouraud_XSlope>>8 & 0xffff);
		patch_Filler_TextureGouraudChromaKeyNZW_DecMapV_IntZBuf = (U32)Fill_MapV_XSlope<<16 | (U32)Fill_ZBuf_XSlope>>8;
		patch_Filler_TextureGouraudChromaKeyNZW_IntMapV = (U8)((U32)Fill_MapV_XSlope >> 16);
		goto enter;
	}
	do {
		line += patch_Fill_VLGouraudTexture8;
		xmin += (U32)Fill_LeftSlope;
		xmax += (U32)Fill_RightSlope;
		u += (U32)Fill_MapU_LeftSlope;
		v += (U32)Fill_MapV_LeftSlope;
		Fill_CurGouraudMin = (S32)((U32)Fill_CurGouraudMin + (U32)Fill_Gouraud_LeftSlope);
		Fill_CurZBufMin = (S32)((U32)Fill_CurZBufMin + (U32)Fill_ZBuf_LeftSlope);
	enter:
		w = (S32)(xmax >> 16) - (S32)(xmin >> 16);
		if (w <= 0)
			continue;
		p = line + (xmin >> 16);
		gl = (U32)Fill_CurGouraudMin;
		ul = u;
		vl = v;
		if (w > 16) {
			gl = linestart(gl, xmin, (U32)Fill_Gouraud_XSlope);
			ul = linestart(u, xmin, (U32)Fill_MapU_XSlope);
			vl = linestart(v, xmin, (U32)Fill_MapV_XSlope);
		}
		off = logoff(p);
		t = texel(ul, vl, (U32)RepMask);
		uf = ul << 16;
		m = vl<<16 | (U32)Fill_CurZBufMin>>8;
		e = gl>>8 | (U32)Fill_CurZBufMin<<24;
		light = (U8)(e >> 8);
		do {
			c = patch_Filler_TextureGouraudChromaKeyNZW_PtrMap[t];
			if (c != 0 && patch_Filler_TextureGouraudChromaKeyNZW_PtrZBuffer[off] >= (U16)m)
				patch_Filler_TextureGouraudChromaKeyNZW_PtrLog[off] =
					patch_Filler_TextureGouraudChromaKeyNZW_PtrCLUT[(U32)light<<8 | c];
			t = (t & ~0xffu) | adc8((U8)t, patch_Filler_TextureGouraudChromaKeyNZW_IntMapU, &uf,
				patch_Filler_TextureGouraudChromaKeyNZW_DecMapU);
			cy = 0;
			e = addc(e, patch_Filler_TextureGouraudChromaKeyNZW_DecZBuf_Gour, &cy);
			m = addc(m, patch_Filler_TextureGouraudChromaKeyNZW_DecMapV_IntZBuf, &cy);
			off++;
			t = (t & ~0xff00u) | (U32)(U8)((U8)(t >> 8) + patch_Filler_TextureGouraudChromaKeyNZW_IntMapV + cy) << 8;
			light = (U8)(e >> 8);
			t &= patch_Filler_TextureGouraudChromaKeyNZW_RepMask;
		} while (--w != 0);
	} while (--n != 0);
	Fill_CurXMin = xmin;
	Fill_CurXMax = xmax;
	Fill_CurOffLine = line;
	Fill_CurMapUMin = (S32)u;
	Fill_CurMapVMin = (S32)v;
}
