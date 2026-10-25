#include <system/adeline.h>
#include <svga/logphys.h>
#include <svga/clip.h>
#include <svga/box.h>

/*
 * Box is box.asm Box: the box from x0, y0 to x1, y1 filled with col on
 * Log within the clip, each line by longs of col | col<<8 twice, then by
 * bytes.
 */
void
Box(S32 x0, S32 y0, S32 x1, S32 y1, S32 col)
{
	U8 *p;
	U32 c, w, h, skip, n;

	if (x0 > ClipXMax || x1 < ClipXMin || y0 > ClipYMax || y1 < ClipYMin)
		return;
	if (x0 < ClipXMin)
		x0 = ClipXMin;
	if (x1 > ClipXMax)
		x1 = ClipXMax;
	if (y0 < ClipYMin)
		y0 = ClipYMin;
	if (y1 > ClipYMax)
		y1 = ClipYMax;
	p = (U8*)Log + TabOffLine[y0] + x0;
	h = y1 - y0 + 1;
	w = x1 - x0 + 1;
	c = (U32)col | (U32)col<<8;
	c |= c << 16;
	skip = TabOffLine[1] - w;
	do {
		for (n = w >> 2; n != 0; n--) {
			PokeU32(p, c);
			p += 4;
		}
		for (n = w & 3; n != 0; n--)
			*p++ = (U8)c;
		p += (S32)skip;
	} while (--h != 0);
}
