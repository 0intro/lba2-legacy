#include <stdint.h>
#include <system/adeline.h>
#include <svga/logphys.h>
#include <polygon/poly.h>
#include <polygon/filler.h>
#include <polygon/fillstep.h>

/*
 * polyflat.asm's fillers of one color. Their assembly first reads the
 * bytes of each long line, to load them into the cache, and the C
 * leaves those reads out.
 */

/* the lines' steps SetScreenPitch patches */
U32	patch_Fill_VLFlat1 = SIZE_VIDEOLINE;
U32	patch_Fill_VLFlat2 = SIZE_VIDEOLINE;
U32	patch_Fill_VLFlat3 = SIZE_VIDEOLINE;
U32	patch_Fill_VLFlat4 = SIZE_VIDEOLINE;
U32	patch_Fill_VLFlat5 = SIZE_VIDEOLINE;
U32	patch_Fill_VLFlat6 = SIZE_VIDEOLINE;
U32	patch_Fill_VLFlat7 = SIZE_VIDEOLINE;
U32	patch_Fill_VLFlat8 = SIZE_VIDEOLINE;
U32	patch_Fill_VLFlat9 = SIZE_VIDEOLINE;
U32	patch_Fill_VLFlat10 = SIZE_VIDEOLINE;

/* the Z buffer and the screen, which each triangle's first filler patches in */
U16	*patch_Filler_FlatZBuf_PtrZBuffer = (U16*)0x12345678;
U16	*patch_Filler_FlatZBuf_PtrZBuffer1 = (U16*)0x12345678;
U8	*patch_Filler_FlatZBuf_PtrLog = (U8*)0x12345678;
U16	*patch_Filler_TransparentZBuf_PtrZBuffer = (U16*)0x12345678;
U16	*patch_Filler_TransparentZBuf_PtrZBuffer1 = (U16*)0x12345678;
U8	*patch_Filler_TransparentZBuf_PtrLog = (U8*)0x12345678;
U8	*patch_Filler_TransparentZBuf_PtrLog1 = (U8*)0x12345678;
U16	*patch_Filler_TrameZBuf_PtrZBuffer = (U16*)0x12345678;
U16	*patch_Filler_TrameZBuf_PtrZBuffer1 = (U16*)0x12345678;
U16	*patch_Filler_TrameZBuf_PtrZBuffer2 = (U16*)0x12345678;
U16	*patch_Filler_TrameZBuf_PtrZBuffer3 = (U16*)0x12345678;
U8	*patch_Filler_TrameZBuf_PtrLog = (U8*)0x12345678;
U8	*patch_Filler_TrameZBuf_PtrLog2 = (U8*)0x12345678;
U16	*patch_Filler_FlatNZW_PtrZBuffer = (U16*)0x12345678;
U8	*patch_Filler_FlatNZW_PtrLog = (U8*)0x12345678;
U16	*patch_Filler_TransparentNZW_PtrZBuffer = (U16*)0x12345678;
U8	*patch_Filler_TransparentNZW_PtrLog = (U8*)0x12345678;
U8	*patch_Filler_TransparentNZW_PtrLog1 = (U8*)0x12345678;
U16	*patch_Filler_TrameNZW_PtrZBuffer = (U16*)0x12345678;
U16	*patch_Filler_TrameNZW_PtrZBuffer2 = (U16*)0x12345678;
U8	*patch_Filler_TrameNZW_PtrLog = (U8*)0x12345678;
U8	*patch_Filler_TrameNZW_PtrLog2 = (U8*)0x12345678;
U16	*patch_Filler_FlagZBuffer_PtrZBuffer = (U16*)0x12345678;

/* the screen's offset of p, from Log, as the fillers of the Z buffer address both by it */
static U32
logoff(const U8 *p)
{
	return (U32)(p - (U8*)Log);
}

/*
 * Filler_Flat is polyflat.asm Filler_Flat: the lines in Fill_Color, a
 * long one by words from an even address, Fill_Color's low byte then
 * its second.
 */
void
Filler_Flat(U32 nblines, U32 xmin, U32 xmax)
{
	U8 *line, *p;
	U32 n, color, k;
	S32 w;

	n = nblines + 1;
	line = Fill_CurOffLine;
	Fill_CurY = (S32)((U32)Fill_CurY + n);
	if (Fill_Patch == 1) {
		Fill_Patch = 0;
		goto enter;
	}
	do {
		xmin += (U32)Fill_LeftSlope;
		xmax += (U32)Fill_RightSlope;
		line += patch_Fill_VLFlat1;
	enter:
		w = (S32)(xmax >> 16) - (S32)(xmin >> 16);
		if (w <= 0)
			continue;
		p = line + (xmin >> 16);
		color = Fill_Color;
		if (w < 32) {
			do
				*p++ = (U8)color;
			while (--w != 0);
			continue;
		}
		if ((uintptr_t)p & 1) {
			*p++ = (U8)color;
			w--;
		}
		for (k = (U32)w >> 1; k != 0; k--) {
			p[0] = (U8)color;
			p[1] = (U8)(color >> 8);
			p += 2;
		}
		if (w & 1)
			*p = (U8)color;
	} while (--n != 0);
	Fill_CurXMin = xmin;
	Fill_CurXMax = xmax;
	Fill_CurOffLine = line;
}

/* Filler_Transparent is polyflat.asm Filler_Transparent: each byte's low nibble under Fill_Color's */
void
Filler_Transparent(U32 nblines, U32 xmin, U32 xmax)
{
	U8 *line, *p;
	U32 n;
	S32 w;
	U8 color;

	n = nblines + 1;
	line = Fill_CurOffLine;
	Fill_CurY = (S32)((U32)Fill_CurY + n);
	if (Fill_Patch == 1) {
		Fill_Patch = 0;
		goto enter;
	}
	do {
		xmin += (U32)Fill_LeftSlope;
		xmax += (U32)Fill_RightSlope;
		line += patch_Fill_VLFlat2;
	enter:
		w = (S32)(xmax >> 16) - (S32)(xmin >> 16);
		if (w <= 0)
			continue;
		p = line + (xmin >> 16);
		color = (U8)Fill_Color;
		do {
			*p = (U8)((*p & 0x0f) | color);
			p++;
		} while (--w != 0);
	} while (--n != 0);
	Fill_CurXMin = xmin;
	Fill_CurXMax = xmax;
	Fill_CurOffLine = line;
}

/*
 * Filler_Trame is polyflat.asm Filler_Trame: every other byte of the
 * lines of two bytes and more, Fill_Trame_Parity turned at each and
 * held against the address's parity, which picks the first. It ends
 * turned once more.
 */
void
Filler_Trame(U32 nblines, U32 xmin, U32 xmax)
{
	U8 *line, *p;
	U32 n, parity, k;
	S32 w;

	n = nblines + 1;
	line = Fill_CurOffLine;
	Fill_CurY = (S32)((U32)Fill_CurY + n);
	parity = Fill_Trame_Parity;
	if (Fill_Patch == 1) {
		Fill_Patch = 0;
		goto enter;
	}
	do {
		line += patch_Fill_VLFlat3;
		xmin += (U32)Fill_LeftSlope;
		xmax += (U32)Fill_RightSlope;
	enter:
		w = (S32)(xmax >> 16) - (S32)(xmin >> 16);
		if (w <= 0)
			continue;
		p = line + (xmin >> 16);
		k = (U32)w >> 1;
		if (k == 0)
			continue;
		parity ^= 1;
		if (((U32)((uintptr_t)p & 1) ^ parity) != 0)
			p++;
		do {
			*p = (U8)Fill_Color;
			p += 2;
		} while (--k != 0);
	} while (--n != 0);
	Fill_CurXMin = xmin;
	Fill_CurXMax = xmax;
	Fill_CurOffLine = line;
	Fill_Trame_Parity = parity ^ 1;
}

/*
 * Filler_FlatZBuf is polyflat.asm Filler_FlatZBuf: the lines in
 * Fill_Color where the Z buffer holds Z or farther, Z written there, Z from
 * Fill_CurZBufMin, 24.8, by Fill_ZBuf_LeftSlope down and
 * Fill_ZBuf_XSlope across.
 */
void
Filler_FlatZBuf(U32 nblines, U32 xmin, U32 xmax)
{
	U8 *line;
	U32 n, zmin, off, z, f, si, sf;
	S32 w;
	U8 color;

	n = nblines + 1;
	line = Fill_CurOffLine;
	Fill_CurY = (S32)((U32)Fill_CurY + n);
	zmin = (U32)Fill_CurZBufMin;
	if (Fill_Patch == 1) {
		Fill_Patch = 0;
		patch_Filler_FlatZBuf_PtrZBuffer = PtrZBuffer;
		patch_Filler_FlatZBuf_PtrZBuffer1 = PtrZBuffer;
		patch_Filler_FlatZBuf_PtrLog = Log;
		goto enter;
	}
	do {
		line += patch_Fill_VLFlat4;
		xmin += (U32)Fill_LeftSlope;
		xmax += (U32)Fill_RightSlope;
		zmin += (U32)Fill_ZBuf_LeftSlope;
	enter:
		w = (S32)(xmax >> 16) - (S32)(xmin >> 16);
		if (w <= 0)
			continue;
		si = (U32)Fill_ZBuf_XSlope >> 8;
		sf = (U32)Fill_ZBuf_XSlope << 24;
		z = zmin >> 8;
		f = zmin << 24;
		off = logoff(line + (xmin >> 16));
		color = (U8)Fill_Color;
		do {
			if (patch_Filler_FlatZBuf_PtrZBuffer[off] >= (U16)z) {
				patch_Filler_FlatZBuf_PtrZBuffer1[off] = (U16)z;
				patch_Filler_FlatZBuf_PtrLog[off] = color;
			}
			off++;
			zstep(&z, &f, si, sf);
		} while (--w != 0);
	} while (--n != 0);
	Fill_CurZBufMin = (S32)zmin;
	Fill_CurXMin = xmin;
	Fill_CurXMax = xmax;
	Fill_CurOffLine = line;
}

/* Filler_TransparentZBuf is polyflat.asm Filler_TransparentZBuf: Filler_Transparent's bytes as Filler_FlatZBuf's */
void
Filler_TransparentZBuf(U32 nblines, U32 xmin, U32 xmax)
{
	U8 *line;
	U32 n, zmin, off, z, f, si, sf;
	S32 w;
	U8 color;

	n = nblines + 1;
	line = Fill_CurOffLine;
	Fill_CurY = (S32)((U32)Fill_CurY + n);
	zmin = (U32)Fill_CurZBufMin;
	if (Fill_Patch == 1) {
		Fill_Patch = 0;
		patch_Filler_TransparentZBuf_PtrZBuffer = PtrZBuffer;
		patch_Filler_TransparentZBuf_PtrZBuffer1 = PtrZBuffer;
		patch_Filler_TransparentZBuf_PtrLog = Log;
		patch_Filler_TransparentZBuf_PtrLog1 = Log;
		goto enter;
	}
	do {
		line += patch_Fill_VLFlat5;
		xmin += (U32)Fill_LeftSlope;
		xmax += (U32)Fill_RightSlope;
		zmin += (U32)Fill_ZBuf_LeftSlope;
	enter:
		w = (S32)(xmax >> 16) - (S32)(xmin >> 16);
		if (w <= 0)
			continue;
		off = logoff(line + (xmin >> 16));
		z = zmin >> 8;
		f = zmin << 24;
		si = (U32)Fill_ZBuf_XSlope >> 8;
		sf = (U32)Fill_ZBuf_XSlope << 24;
		color = (U8)Fill_Color;
		do {
			if (patch_Filler_TransparentZBuf_PtrZBuffer[off] >= (U16)z) {
				patch_Filler_TransparentZBuf_PtrZBuffer1[off] = (U16)z;
				patch_Filler_TransparentZBuf_PtrLog1[off] =
					(U8)((patch_Filler_TransparentZBuf_PtrLog[off] & 0x0f) | color);
			}
			off++;
			zstep(&z, &f, si, sf);
		} while (--w != 0);
	} while (--n != 0);
	Fill_CurXMin = xmin;
	Fill_CurXMax = xmax;
	Fill_CurOffLine = line;
	Fill_CurZBufMin = (S32)zmin;
}

/*
 * Filler_TrameZBuf is polyflat.asm Filler_TrameZBuf: Filler_Trame's
 * bytes as Filler_FlatZBuf's, Z twice the slope at every other byte
 * written, Fill_CurZBufMin moved down at each line.
 */
void
Filler_TrameZBuf(U32 nblines, U32 xmin, U32 xmax)
{
	U8 *line, *p;
	U32 n, parity, k, c, off, z, f, si, sf, s;
	S32 w;
	U8 color;

	n = nblines + 1;
	line = Fill_CurOffLine;
	Fill_CurY = (S32)((U32)Fill_CurY + n);
	parity = Fill_Trame_Parity;
	if (Fill_Patch == 1) {
		Fill_Patch = 0;
		patch_Filler_TrameZBuf_PtrZBuffer = PtrZBuffer;
		patch_Filler_TrameZBuf_PtrZBuffer1 = PtrZBuffer;
		patch_Filler_TrameZBuf_PtrZBuffer2 = PtrZBuffer;
		patch_Filler_TrameZBuf_PtrZBuffer3 = PtrZBuffer;
		patch_Filler_TrameZBuf_PtrLog = Log;
		patch_Filler_TrameZBuf_PtrLog2 = Log;
		goto enter;
	}
	do {
		line += patch_Fill_VLFlat6;
		xmin += (U32)Fill_LeftSlope;
		xmax += (U32)Fill_RightSlope;
		Fill_CurZBufMin = (S32)((U32)Fill_ZBuf_LeftSlope + (U32)Fill_CurZBufMin);
	enter:
		w = (S32)(xmax >> 16) - (S32)(xmin >> 16);
		if (w <= 0)
			continue;
		k = ((U32)w >> 1) + 1;
		if (k == 1)
			continue;
		parity ^= 1;
		p = line + (xmin >> 16);
		if (((U32)((uintptr_t)p & 1) ^ parity) != 0)
			p++;
		off = logoff(p);
		z = (U32)Fill_CurZBufMin >> 8;
		f = (U32)Fill_CurZBufMin << 24;
		s = (U32)Fill_ZBuf_XSlope + (U32)Fill_ZBuf_XSlope;
		si = s >> 8;
		sf = s << 24;
		color = (U8)Fill_Color;
		c = k >> 1;
		if ((k & 1) == 0)
			goto odd;
		do {
			if (patch_Filler_TrameZBuf_PtrZBuffer[off] >= (U16)z) {
				patch_Filler_TrameZBuf_PtrZBuffer1[off] = (U16)z;
				patch_Filler_TrameZBuf_PtrLog[off] = color;
			}
			off += 2;
			zstep(&z, &f, si, sf);
		odd:
			if (patch_Filler_TrameZBuf_PtrZBuffer2[off] >= (U16)z) {
				patch_Filler_TrameZBuf_PtrZBuffer3[off] = (U16)z;
				patch_Filler_TrameZBuf_PtrLog2[off] = color;
			}
			off += 2;
		} while (--c != 0);
	} while (--n != 0);
	Fill_CurXMin = xmin;
	Fill_CurXMax = xmax;
	Fill_CurOffLine = line;
	Fill_Trame_Parity = parity ^ 1;
}

/* Filler_FlatNZW is polyflat.asm Filler_FlatNZW: Filler_FlatZBuf, the Z buffer read alone */
void
Filler_FlatNZW(U32 nblines, U32 xmin, U32 xmax)
{
	U8 *line;
	U32 n, zmin, off, z, f, si, sf;
	S32 w;
	U8 color;

	n = nblines + 1;
	line = Fill_CurOffLine;
	Fill_CurY = (S32)((U32)Fill_CurY + n);
	zmin = (U32)Fill_CurZBufMin;
	if (Fill_Patch == 1) {
		Fill_Patch = 0;
		patch_Filler_FlatNZW_PtrZBuffer = PtrZBuffer;
		patch_Filler_FlatNZW_PtrLog = Log;
		goto enter;
	}
	do {
		line += patch_Fill_VLFlat7;
		xmin += (U32)Fill_LeftSlope;
		xmax += (U32)Fill_RightSlope;
		zmin += (U32)Fill_ZBuf_LeftSlope;
	enter:
		w = (S32)(xmax >> 16) - (S32)(xmin >> 16);
		if (w <= 0)
			continue;
		si = (U32)Fill_ZBuf_XSlope >> 8;
		sf = (U32)Fill_ZBuf_XSlope << 24;
		z = zmin >> 8;
		f = zmin << 24;
		off = logoff(line + (xmin >> 16));
		color = (U8)Fill_Color;
		do {
			if (patch_Filler_FlatNZW_PtrZBuffer[off] >= (U16)z)
				patch_Filler_FlatNZW_PtrLog[off] = color;
			off++;
			zstep(&z, &f, si, sf);
		} while (--w != 0);
	} while (--n != 0);
	Fill_CurZBufMin = (S32)zmin;
	Fill_CurXMin = xmin;
	Fill_CurXMax = xmax;
	Fill_CurOffLine = line;
}

/* Filler_TransparentNZW is polyflat.asm Filler_TransparentNZW: Filler_TransparentZBuf, the Z buffer read alone */
void
Filler_TransparentNZW(U32 nblines, U32 xmin, U32 xmax)
{
	U8 *line;
	U32 n, zmin, off, z, f, si, sf;
	S32 w;
	U8 color;

	n = nblines + 1;
	line = Fill_CurOffLine;
	Fill_CurY = (S32)((U32)Fill_CurY + n);
	zmin = (U32)Fill_CurZBufMin;
	if (Fill_Patch == 1) {
		Fill_Patch = 0;
		patch_Filler_TransparentNZW_PtrZBuffer = PtrZBuffer;
		patch_Filler_TransparentNZW_PtrLog = Log;
		patch_Filler_TransparentNZW_PtrLog1 = Log;
		goto enter;
	}
	do {
		line += patch_Fill_VLFlat8;
		xmin += (U32)Fill_LeftSlope;
		xmax += (U32)Fill_RightSlope;
		zmin += (U32)Fill_ZBuf_LeftSlope;
	enter:
		w = (S32)(xmax >> 16) - (S32)(xmin >> 16);
		if (w <= 0)
			continue;
		off = logoff(line + (xmin >> 16));
		z = zmin >> 8;
		f = zmin << 24;
		si = (U32)Fill_ZBuf_XSlope >> 8;
		sf = (U32)Fill_ZBuf_XSlope << 24;
		color = (U8)Fill_Color;
		do {
			if (patch_Filler_TransparentNZW_PtrZBuffer[off] >= (U16)z)
				patch_Filler_TransparentNZW_PtrLog1[off] =
					(U8)((patch_Filler_TransparentNZW_PtrLog[off] & 0x0f) | color);
			off++;
			zstep(&z, &f, si, sf);
		} while (--w != 0);
	} while (--n != 0);
	Fill_CurXMin = xmin;
	Fill_CurXMax = xmax;
	Fill_CurOffLine = line;
	Fill_CurZBufMin = (S32)zmin;
}

/* Filler_TrameNZW is polyflat.asm Filler_TrameNZW: Filler_TrameZBuf, the Z buffer read alone */
void
Filler_TrameNZW(U32 nblines, U32 xmin, U32 xmax)
{
	U8 *line, *p;
	U32 n, parity, k, c, off, z, f, si, sf, s;
	S32 w;
	U8 color;

	n = nblines + 1;
	line = Fill_CurOffLine;
	Fill_CurY = (S32)((U32)Fill_CurY + n);
	parity = Fill_Trame_Parity;
	if (Fill_Patch == 1) {
		Fill_Patch = 0;
		patch_Filler_TrameNZW_PtrZBuffer = PtrZBuffer;
		patch_Filler_TrameNZW_PtrZBuffer2 = PtrZBuffer;
		patch_Filler_TrameNZW_PtrLog = Log;
		patch_Filler_TrameNZW_PtrLog2 = Log;
		goto enter;
	}
	do {
		line += patch_Fill_VLFlat9;
		xmin += (U32)Fill_LeftSlope;
		xmax += (U32)Fill_RightSlope;
		Fill_CurZBufMin = (S32)((U32)Fill_ZBuf_LeftSlope + (U32)Fill_CurZBufMin);
	enter:
		w = (S32)(xmax >> 16) - (S32)(xmin >> 16);
		if (w <= 0)
			continue;
		k = ((U32)w >> 1) + 1;
		if (k == 1)
			continue;
		parity ^= 1;
		p = line + (xmin >> 16);
		if (((U32)((uintptr_t)p & 1) ^ parity) != 0)
			p++;
		off = logoff(p);
		z = (U32)Fill_CurZBufMin >> 8;
		f = (U32)Fill_CurZBufMin << 24;
		s = (U32)Fill_ZBuf_XSlope + (U32)Fill_ZBuf_XSlope;
		si = s >> 8;
		sf = s << 24;
		color = (U8)Fill_Color;
		c = k >> 1;
		if ((k & 1) == 0)
			goto odd;
		do {
			if (patch_Filler_TrameNZW_PtrZBuffer[off] >= (U16)z)
				patch_Filler_TrameNZW_PtrLog[off] = color;
			off += 2;
			zstep(&z, &f, si, sf);
		odd:
			if (patch_Filler_TrameNZW_PtrZBuffer2[off] >= (U16)z)
				patch_Filler_TrameNZW_PtrLog2[off] = color;
			off += 2;
		} while (--c != 0);
	} while (--n != 0);
	Fill_CurXMin = xmin;
	Fill_CurXMax = xmax;
	Fill_CurOffLine = line;
	Fill_Trame_Parity = parity ^ 1;
}

/*
 * Filler_FlagZBuffer is polyflat.asm Filler_FlagZBuffer: IsPolygonHidden
 * cleared where the Z buffer holds Z or farther, the screen and the Z
 * buffer left as they are.
 */
void
Filler_FlagZBuffer(U32 nblines, U32 xmin, U32 xmax)
{
	U8 *line;
	U32 n, zmin, off, z, f, si, sf;
	S32 w;

	n = nblines + 1;
	line = Fill_CurOffLine;
	Fill_CurY = (S32)((U32)Fill_CurY + n);
	zmin = (U32)Fill_CurZBufMin;
	if (Fill_Patch == 1) {
		Fill_Patch = 0;
		patch_Filler_FlagZBuffer_PtrZBuffer = PtrZBuffer;
		goto enter;
	}
	do {
		line += patch_Fill_VLFlat10;
		xmin += (U32)Fill_LeftSlope;
		xmax += (U32)Fill_RightSlope;
		zmin += (U32)Fill_ZBuf_LeftSlope;
	enter:
		w = (S32)(xmax >> 16) - (S32)(xmin >> 16);
		if (w <= 0)
			continue;
		si = (U32)Fill_ZBuf_XSlope >> 8;
		sf = (U32)Fill_ZBuf_XSlope << 24;
		z = zmin >> 8;
		f = zmin << 24;
		off = logoff(line + (xmin >> 16));
		do {
			if (patch_Filler_FlagZBuffer_PtrZBuffer[off] >= (U16)z)
				IsPolygonHidden = 0;
			off++;
			zstep(&z, &f, si, sf);
		} while (--w != 0);
	} while (--n != 0);
	Fill_CurZBufMin = (S32)zmin;
	Fill_CurXMin = xmin;
	Fill_CurXMax = xmax;
	Fill_CurOffLine = line;
}
