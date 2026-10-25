#include <stdint.h>
#include <system/adeline.h>
#include <svga/logphys.h>
#include <svga/clip.h>
#include <svga/cpyblock.h>

enum
{
	Bytewise = 3+4+3,	/* the narrowest block copied by longs */
};

/* n bytes from *s to *d, forward a byte at a time as rep movsb, both past them after */
static void
movsb(U8 **d, U8 **s, U32 n)
{
	for (; n != 0; n--)
		*(*d)++ = *(*s)++;
}

/* n longs from *s to *d, forward a long at a time as rep movsd, both past them after */
static void
movsd(U8 **d, U8 **s, U32 n)
{
	for (; n != 0; n--) {
		PokeU32(*d, PeekU32(*s));
		*d += 4;
		*s += 4;
	}
}

/*
 * CopyBlock is cpyblock.asm CopyBlock: the block from x0, y0 to x1, y1
 * of src onto dst at xd, yd, both of TabOffLine's lines, within the
 * clip, a block cut at the clip's left or top moving its place in dst
 * as far: by bytes where it is narrower than Bytewise, else by bytes to
 * bring the first line's start in dst to a long, then longs, then
 * bytes.
 */
void
CopyBlock(S32 x0, S32 y0, S32 x1, S32 y1, void *src, S32 xd, S32 yd, void *dst)
{
	U8 *s, *d;
	U32 dx, dy, skip, start, longs, end;
	S32 w, h, over;

	if (x0 > ClipXMax || y0 > ClipYMax)
		return;
	if (ClipXMin > x0) {
		xd = (S32)((U32)xd + (U32)ClipXMin - (U32)x0);
		x0 = ClipXMin;
	}
	if (ClipYMin > y0) {
		yd = (S32)((U32)yd + (U32)ClipYMin - (U32)y0);
		y0 = ClipYMin;
	}
	if (x1 > ClipXMax)
		x1 = ClipXMax;
	if (y1 > ClipYMax)
		y1 = ClipYMax;
	/*
	 * FIXED: LBA2.DOS and LBA2.EXE take the block for empty where x1
	 * less x0, or y1 less y0, comes out below 0, so that one whose edges
	 * lie more than 2^31 apart, the right or bottom short of the left or
	 * top, wraps above 0 and 2^31 lines or more of it are copied until
	 * they fault. The assembly and the C compare the edges, and copy
	 * nothing of such a block. Taken from the Classic 3.2.4.
	 */
	if (x1 < x0 || y1 < y0)
		return;
	w = x1 - x0;
	h = y1 - y0;
	if (xd < ClipXMin || xd > ClipXMax || yd < ClipYMin || yd > ClipYMax)
		return;
	if ((S32)((U32)xd + (U32)w) > ClipXMax) {
		over = (S32)((U32)xd + (U32)w - (U32)ClipXMax);
		if (w <= over)
			return;
		w = (S32)((U32)w - (U32)over);
	}
	if ((S32)((U32)yd + (U32)h) > ClipYMax) {
		over = (S32)((U32)yd + (U32)h - (U32)ClipYMax);
		if (h <= over)
			return;
		h = (S32)((U32)h - (U32)over);
	}
	s = (U8*)src + x0 + TabOffLine[y0];
	d = (U8*)dst + xd + TabOffLine[yd];
	dx = (U32)w + 1;
	dy = (U32)h + 1;
	skip = TabOffLine[1] - dx;
	if (dx < Bytewise) {
		do {
			movsb(&d, &s, dx);
			s += (S32)skip;
			d += (S32)skip;
		} while (--dy != 0);
		return;
	}
	start = (4 - (U32)(uintptr_t)d) & 3;
	longs = (dx - start) >> 2;
	end = (dx - start) & 3;
	do {
		movsb(&d, &s, start);
		movsd(&d, &s, longs);
		movsb(&d, &s, end);
		s += (S32)skip;
		d += (S32)skip;
	} while (--dy != 0);
}
