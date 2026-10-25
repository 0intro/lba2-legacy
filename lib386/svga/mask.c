#include <stdint.h>
#include <system/adeline.h>
#include <svga/logphys.h>
#include <svga/clip.h>
#include <svga/screenxy.h>
#include <svga/mask.h>

/*
 * A bank of masks, as AffMask draws them: a long for each mask, its
 * offset from the bank, then each mask's width and height and its hot
 * spot's two, a byte each, and its lines, CalcGraphMsk's: for each a
 * count of counts, then the pixels skipped, those drawn, those skipped,
 * and so on, a byte each.
 */

/* mask.asm's data: the clipped path's first pixel of a line, and the colour */
static S32	OffsetBegin;
U8	ColMask;

/* whether the edge v + n - 1 of n pixels from v wraps past 2^31 */
static int
wrapped(S32 v, U32 n)
{
	if (n == 0)
		return v == INT32_MIN;
	return v > INT32_MAX - (S32)(n - 1);
}

/* the mask nummask of bankmask */
static U8*
mask(S32 nummask, void *bankmask)
{
	U8 *p;

	p = bankmask;
	return p + PeekU32(p + 4*nummask);
}

/* n pixels of c from d on, as rep stosw then a byte where n is odd, d past them returned */
static U8*
fill(U8 *d, U32 n, U8 c)
{
	U32 k;

	for (k = n >> 1; k != 0; k--) {
		d[0] = c;
		d[1] = c;
		d += 2;
	}
	if (n & 1)
		*d++ = c;
	return d;
}

/*
 * The clipped path of AffMask, from its label ClippingMask, the mask's
 * lines at p, its box x, y, x1, y1: the box within the clip in
 * ScreenXMin and its kin, then each line's pixels within the clip drawn.
 * It returns what the assembly leaves in EAX.
 */
static U32
clipped(U8 *p, S32 x, S32 y, S32 x1, S32 y1)
{
	U8 *line, *d, lines, blocks;
	U32 eax, n, k;
	S32 left, skip;

	if (x > ClipXMax || y > ClipYMax || x1 < ClipXMin || y1 < ClipYMin)
		return (U32)y1;
	if (y < ClipYMin) {
		k = (U32)ClipYMin - (U32)y;
		do
			p += 1 + *p;
		while (--k != 0);
		y = ClipYMin;
	}
	if (y1 > ClipYMax)
		y1 = ClipYMax;
	OffsetBegin = 0;
	if (x < ClipXMin)
		OffsetBegin = (S32)((U32)ClipXMin - (U32)x);
	left = (S32)((U32)x1 - (U32)x - (U32)OffsetBegin + 1);
	if (x1 > ClipXMax) {
		left = (S32)((U32)left - ((U32)x1 - (U32)ClipXMax));
		x1 = ClipXMax;
	}
	ScreenXMax = x1;
	ScreenYMin = y;
	ScreenXMin = (S32)((U32)OffsetBegin + (U32)x);
	ScreenYMax = y1;
	/* in 32 bits, as the assembly sums it: x may lie 2^31 left of the clip, OffsetBegin past it */
	line = (U8*)Log + (S32)(TabOffLine[y] + (U32)x + (U32)OffsetBegin);
	eax = (U32)y1 - (U32)y;
	lines = (U8)(eax + 1);
	eax = (eax & ~0xffffu) | (U32)ColMask<<8 | ColMask;
	do {
		d = line;
		k = (U32)left;
		blocks = *p++;
		skip = OffsetBegin;
		for (;;) {
			n = *p++;
			if (--blocks == 0)
				goto endline;
			skip = (S32)((U32)skip - n);
			if (skip < 0) {
				k = (U32)((S32)k + skip);
				if ((S32)k <= 0)
					goto endline;
				d -= skip;
				goto fillnext;
			}
			n = *p++;
			skip = (S32)((U32)skip - n);
			if (skip < 0) {
				n = (U32)-skip;
				if ((S32)k < (S32)n)
					n = k;
				k -= n;
				goto filln;
			}
			if (--blocks == 0)
				goto endline;
		}
	samel:
		n = *p++;
		if (--blocks == 0)
			goto endline;
		k -= n;
		if ((S32)k <= 0)
			goto endline;
		d += n;
	fillnext:
		n = *p++;
		if ((S32)k < (S32)n)
			n = k;
		k -= n;
	filln:
		d = fill(d, n, ColMask);
		if (--blocks != 0)
			goto samel;
	endline:
		p += blocks;
		line += TabOffLine[1];
	} while (--lines != 0);
	return eax;
}

/*
 * AffMask is mask.asm AffMask: mask nummask of bankmask drawn in ColMask
 * on Log at x, y plus its hot spot: whole, the box it covers in
 * ScreenXMin and its kin, where it lies within the clip, through
 * clipped otherwise. It returns what the assembly leaves in EAX.
 */
S32
AffMask(S32 nummask, S32 x, S32 y, void *bankmask)
{
	U8 *p, *d, lines, blocks;
	U32 skip;
	S32 x1, y1;

	p = mask(nummask, bankmask);
	x = (S32)((U32)x + p[2]);
	y = (S32)((U32)y + p[3]);
	x1 = (S32)((U32)x + p[0] - 1);
	y1 = (S32)((U32)y + p[1] - 1);
	/*
	 * FIXED: LBA2.DOS and LBA2.EXE draw a mask whole where its left and
	 * top edges lie at or past the clip's, and its right and bottom at
	 * or short of the clip's. One whose right or bottom edge wraps past
	 * 2^31 meets that far from the screen, and they draw it there until
	 * it faults. One 0 lines high at INT32_MIN has its top 2^31 lines
	 * above the clip, and they skip that many lines through the bank
	 * until they fault. The assembly and the C draw nothing of a mask
	 * whose right or bottom edge wraps, 0 wide or high at INT32_MIN
	 * among them, and return its bottom edge as for a mask outside the
	 * clip.
	 */
	if (wrapped(x, p[0]) || wrapped(y, p[1]))
		return y1;
	p += 4;
	if (x < ClipXMin || y < ClipYMin || x1 > ClipXMax || y1 > ClipYMax)
		return (S32)clipped(p, x, y, x1, y1);
	ScreenXMin = x;
	ScreenXMax = x1;
	ScreenYMin = y;
	ScreenYMax = y1;
	d = (U8*)Log + TabOffLine[y] + x;
	lines = (U8)((U32)y1 + 1 - (U32)y);
	skip = TabOffLine[1] - ((U32)x1 + 1 - (U32)x);
	do {
		blocks = *p++;
		for (;;) {
			d += *p;
			if (--blocks == 0) {
				p++;
				break;
			}
			d = fill(d, p[1], ColMask);
			p += 2;
			if (--blocks == 0)
				break;
		}
		d += (S32)skip;
	} while (--lines != 0);
	return ColMask << 8 | ColMask;
}

/* GetDxDyMask is mask.asm GetDxDyMask: the mask's width in *x and height in *y, the width returned */
S32
(GetDxDyMask)(S32 nummask, S32 *x, S32 *y, void *bankmask)
{
	U8 *p;
	S32 dx, dy;

	p = mask(nummask, bankmask);
	dx = p[0];
	dy = p[1];
	*x = dx;
	*y = dy;
	return dx;
}
