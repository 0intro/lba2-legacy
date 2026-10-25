#include <system/adeline.h>
#include <svga/logphys.h>
#include <svga/clip.h>
#include <svga/cpybloci.h>

/*
 * CopyBlockIncrust is cpybloci.asm CopyBlockIncrust: CopyBlock's copy,
 * clipped as it is, of the pixels of the block other than 0, by bytes.
 */
void
CopyBlockIncrust(S32 x0, S32 y0, S32 x1, S32 y1, void *src, S32 xd, S32 yd, void *dst)
{
	U8 *s, *d, c;
	U32 dy, pitch;
	S32 w, h, over, i, n;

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
	n = (S32)~(U32)w;
	s = (U8*)src + x0 + TabOffLine[y0] - n;
	d = (U8*)dst + xd + TabOffLine[yd] - n;
	pitch = TabOffLine[1];
	dy = (U32)h + 1;
	do {
		i = n;
		do {
			c = s[i];
			if (c != 0)
				d[i] = c;
		} while (++i != 0);
		s += pitch;
		d += pitch;
	} while (--dy != 0);
}
