#include <stdint.h>
#include <system/adeline.h>
#include <svga/logphys.h>
#include <svga/clip.h>
#include <svga/copymask.h>

/* copymask.asm's data: the clipped path's first pixel of a line, and its pixels */
static S32	OffsetBegin;
static S32	NbPix;

/* whether the edge v + n - 1 of n pixels from v wraps past 2^31 */
static int
wrapped(S32 v, U32 n)
{
	if (n == 0)
		return v == INT32_MIN;
	return v > INT32_MAX - (S32)(n - 1);
}

/* n bytes from *s to *d, forward a byte at a time as rep movsb, both past them after */
static void
movsb(U8 **d, U8 **s, U32 n)
{
	for (; n != 0; n--)
		*(*d)++ = *(*s)++;
}

/*
 * The clipped path of CopyMask, from its label ClippingMask, the mask's
 * lines at m, its box x, y, x1, y1, the screen it copies from src: each
 * line's pixels within the clip, its counts taken in bytes. It returns
 * what the assembly leaves in EAX.
 */
static U32
clipped(U8 *m, S32 x, S32 y, S32 x1, S32 y1, U8 *src)
{
	U8 *line, *sline, *d, *s, blocks, left, skip, n, c, lines;
	U32 k, off;
	int z;

	if (x > ClipXMax || y > ClipYMax || x1 < ClipXMin || y1 < ClipYMin)
		return (U32)y1;
	if (y < ClipYMin) {
		k = (U32)ClipYMin - (U32)y;
		do
			m += *m + 1;
		while (--k != 0);
		y = ClipYMin;
	}
	if (y1 > ClipYMax)
		y1 = ClipYMax;
	OffsetBegin = 0;
	if (x < ClipXMin)
		OffsetBegin = (S32)((U32)ClipXMin - (U32)x);
	NbPix = (S32)((U32)x1 - (U32)x - (U32)OffsetBegin + 1);
	if (x1 > ClipXMax)
		NbPix = (S32)((U32)NbPix - ((U32)x1 - (U32)ClipXMax));
	/* in 32 bits, as the assembly sums it: x may lie 2^31 left of the clip, OffsetBegin past it */
	off = TabOffLine[y] + (U32)x + (U32)OffsetBegin;
	sline = src + (S32)off;
	line = (U8*)Log + (S32)off;
	lines = (U8)((U32)y1 - (U32)y + 1);
	do {
		s = sline;
		d = line;
		blocks = *m++;
		left = (U8)NbPix;
		skip = (U8)OffsetBegin;
		for (;;) {
			c = *m++;
			blocks--;
			if (skip == c)
				goto draw;
			if (skip < c) {
				n = (U8)(c - skip);
				/*
				 * FIXED: LBA2.DOS and LBA2.EXE compare the
				 * pixels left to copy with a jump as signed
				 * bytes, which goes wrong where either passes
				 * 127: the line ends short, or copies past the
				 * clip. The assembly and the C compare them
				 * unsigned, here and after the next jumps.
				 * Taken from the Classic 3.2.4.
				 */
				if (left <= n)
					goto endline;
				left -= n;
				d += n;
				s += n;
				goto draw;
			}
			skip -= c;
			if (blocks == 0)
				goto endline;
			c = *m++;
			blocks--;
			if (skip == c)
				goto jump;
			if (skip < c) {
				n = (U8)(c - skip);
				z = left == n;
				if (left < n) {
					left -= n;
					goto rest;
				}
				left -= n;
				movsb(&d, &s, n);
				if (z)
					goto endline;
				goto jump;
			}
			skip -= c;
			if (blocks == 0)
				goto endline;
		}
	jump:
		n = *m++;
		if (--blocks == 0)
			goto endline;
		if (left <= n)
			goto endline;
		left -= n;
		d += n;
		s += n;
	draw:
		n = *m++;
		blocks--;
		z = left == n;
		if (left < n) {
			left -= n;
			goto rest;
		}
		left -= n;
		movsb(&d, &s, n);
		if (z || blocks == 0)
			goto endline;
		goto jump;
	rest:
		movsb(&d, &s, (U8)(n + left));
	endline:
		line += TabOffLine[1];
		m += blocks;
		sline += TabOffLine[1];
	} while (--lines != 0);
	return blocks;
}

/*
 * CopyMask is copymask.asm CopyMask: the pixels mask nummask of bankmask
 * covers at x, y plus its hot spot copied from src, a screen of Log's
 * lines, onto Log: whole where the mask lies within the clip, through
 * clipped otherwise. It returns what the assembly leaves in EAX.
 */
S32
CopyMask(S32 nummask, S32 x, S32 y, void *bankmask, void *src)
{
	U8 *p, *d, *s, lines, blocks, n;
	U32 eax, skip;
	S32 x1, y1;

	p = bankmask;
	p += PeekU32(p + 4*nummask);
	x = (S32)((U32)x + p[2]);
	y = (S32)((U32)y + p[3]);
	x1 = (S32)((U32)x + p[0] - 1);
	y1 = (S32)((U32)y + p[1] - 1);
	/*
	 * FIXED: LBA2.DOS and LBA2.EXE copy a mask whole where its left and
	 * top edges lie at or past the clip's, and its right and bottom at
	 * or short of the clip's. One whose right or bottom edge wraps past
	 * 2^31 meets that far from the screen, and they copy it there until
	 * it faults. One 0 lines high at INT32_MIN has its top 2^31 lines
	 * above the clip, and they skip that many lines through the bank
	 * until they fault. The assembly and the C copy nothing of a mask
	 * whose right or bottom edge wraps, 0 wide or high at INT32_MIN
	 * among them, and return its bottom edge as for a mask outside the
	 * clip.
	 */
	if (wrapped(x, p[0]) || wrapped(y, p[1]))
		return y1;
	p += 4;
	if (x < ClipXMin || y < ClipYMin || x1 > ClipXMax || y1 > ClipYMax)
		return (S32)clipped(p, x, y, x1, y1, src);
	d = (U8*)Log + TabOffLine[y] + x;
	s = (U8*)src + TabOffLine[y] + x;
	lines = (U8)((U32)y1 - (U32)y + 1);
	skip = TabOffLine[1] - ((U32)x1 - (U32)x + 1);
	eax = 0;
	do {
		blocks = *p++;
		for (;;) {
			eax = *p++;
			d += eax;
			s += eax;
			if (--blocks == 0)
				break;
			n = *p++;
			/* the assembly first reads the destination a byte in 32, loading the cache */
			do {
				eax = *s;
				*d++ = *s++;
			} while (--n != 0);
			if (--blocks == 0)
				break;
		}
		d += (S32)skip;
		s += (S32)skip;
	} while (--lines != 0);
	return (S32)eax;
}
