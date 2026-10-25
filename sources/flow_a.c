#include <system/adeline.h>
#include <svga/logphys.h>
#include <svga/clip.h>
#include <polygon/poly.h>
#include "flow.h"

/*
 * flow_a.asm's routines, which it puts in a segment of their own,
 * Seg_Code.
 */

enum
{
	Maxdx = 640,	/* the widest block CopyBlockShade copies */
	Maxdy = 480,	/* its highest */
};

/*
 * BoxFlow is flow_a.asm BoxFlow: a dot of a flow, 2 by 2 pixels of
 * color coul on Log at x and y, inside the clip window but the right
 * and bottom edges, the second line 640 bytes after the first.
 *
 * FEATURE: the second line ModeDesiredX bytes after the first, the wide
 * screen's line, where flow_a.asm takes it 640 after. The port's own.
 */
void
BoxFlow(S32 x, S32 y, S32 coul)
{
	U8 *p;

	if (x >= ClipXMax || x < ClipXMin || y >= ClipYMax || y < ClipYMin)
		return;
	p = (U8*)Log + TabOffLine[y] + x;
	p[0] = coul;
	p[1] = coul;
	p[ModeDesiredX] = coul;
	p[ModeDesiredX+1] = coul;
}

/*
 * ShadeBoxBlk is flow_a.asm ShadeBoxBlk: the box from X0, Y0 to X1, Y1
 * of Log, clipped, its pixels through line 15 - deccoul (a byte) of
 * PtrCLUTGouraud, Log's lines TabOffLine[1] bytes apart.
 *
 * FIXED: LBA2.DOS and LBA2.EXE count the box's columns and lines from
 * their number down to 0, and run 2^32 of them where a box crossed in
 * itself or by the clip window has none. The assembly and the C return
 * at once there.
 */
void
ShadeBoxBlk(S32 X0, S32 Y0, S32 X1, S32 Y1, S32 deccoul)
{
	U8 *p, *clut;
	S32 w, h, x, skip;

	if (X0 > ClipXMax || X1 < ClipXMin || Y0 > ClipYMax || Y1 < ClipYMin)
		return;
	if (X0 < ClipXMin)
		X0 = ClipXMin;
	if (X1 > ClipXMax)
		X1 = ClipXMax;
	if (Y0 < ClipYMin)
		Y0 = ClipYMin;
	if (Y1 > ClipYMax)
		Y1 = ClipYMax;
	h = Y1 - Y0 + 1;
	w = X1 - X0 + 1;
	if (w <= 0 || h <= 0)
		return;
	p = (U8*)Log + TabOffLine[Y0] + X0;
	skip = (S32)(TabOffLine[1] - w);
	clut = PtrCLUTGouraud + ((15 - (U32)deccoul) & 0xff)*256;
	do {
		x = w;
		do {
			*p = clut[*p];
			p++;
		} while (--x != 0);
		p += skip;
	} while (--h != 0);
}

/*
 * CopyBlockShade is flow_a.asm CopyBlockShade: the block from x0, y0 to
 * x1, y1 of src on dst at xd, yd, each pixel's low four bits less shade
 * (a byte), its high four bits alone where that goes below 0, both
 * buffers' lines TabOffLine[1] bytes apart. A block whose x1 or y1
 * comes before its x0 or y0, or wider than 640 or higher than 480,
 * leaves dst as it is.
 *
 * FIXED: LBA2.DOS and LBA2.EXE read TabOffLine at y0 and yd whatever
 * they are, past its 1024 lines where they pass them, and copy a line
 * more than the block. The assembly and the C return at once for the
 * first, and copy the block's lines.
 */
void
CopyBlockShade(S32 x0, S32 y0, S32 x1, S32 y1, U8 *src, S32 xd, S32 yd, U8 *dst, S32 shade)
{
	U8 *s, *d;
	U32 w, h, x;
	S32 skip;
	U8 c, v;

	if ((U32)y0 >= MAX_SCREEN_Y_RES || (U32)yd >= MAX_SCREEN_Y_RES)
		return;
	w = (U32)x1 - (U32)x0;
	if (w & 0x80000000)
		return;
	if (++w > Maxdx)
		return;
	h = (U32)y1 - (U32)y0;
	if (h & 0x80000000)
		return;
	if (++h > Maxdy)
		return;
	s = src + TabOffLine[y0] + x0;
	d = dst + TabOffLine[yd] + xd;
	skip = (S32)(TabOffLine[1] - w);
	do {
		x = w;
		do {
			c = *s++;
			v = (c & 0x0f) - (U8)shade;
			if (v & 0x80)
				*d++ = c & 0xf0;
			else
				*d++ = v + (c & 0xf0);
		} while (--x != 0);
		s += skip;
		d += skip;
	} while (--h != 0);
}
