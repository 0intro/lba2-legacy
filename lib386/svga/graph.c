#include <stdint.h>
#include <system/adeline.h>
#include <svga/logphys.h>
#include <svga/clip.h>
#include <svga/screenxy.h>
#include <svga/graph.h>

/*
 * A bank of sprites, as AffGraph draws them: a long for each sprite, its
 * offset from the bank, then each sprite's width and height, a byte
 * each, its hot spot's two, signed, and its lines: for each a count of
 * blocks, 0 for 256, and the blocks, each a byte, its top two bits
 * Opmask's, its low six Opcount's: n+1 pixels skipped, n+1 pixels that
 * follow, or the colour that follows n+1 times.
 */
enum
{
	Opmask = 0xc0,	/* a block's kind: 0, skipped, else repeated, or copied where Opcopy is set */
	Opcopy = 0x40,
	Opcount = 0x3f,	/* the pixels it covers, less one */
	Nclip = 512,	/* the bytes of a line the clipped path decodes */
};

/* graph.asm's data: the clipped path's first pixel of a line, its pixels, and its decoded line */
static S32	OffsetBegin;
static S32	NbPix;
static U8	BufferClip[Nclip];

/* whether the edge v + n - 1 of n pixels from v wraps past 2^31 */
static int
wrapped(S32 v, U32 n)
{
	if (n == 0)
		return v == INT32_MIN;
	return v > INT32_MAX - (S32)(n - 1);
}

/* the sprite numgraph of bankgraph */
static U8*
sprite(S32 numgraph, void *bankgraph)
{
	U8 *p;

	p = bankgraph;
	return p + PeekU32(p + 4*numgraph);
}

/*
 * The clipped path of AffGraph, from its label ClippingGraph, the
 * sprite's lines at p, its box x, y, x1, y1: each line decoded into
 * BufferClip, its skipped pixels 0, then its pixels within the clip but
 * those of 0 copied. It returns what the assembly leaves in EAX.
 */
static U32
clipped(U8 *p, S32 x, S32 y, S32 x1, S32 y1)
{
	U8 *line, *b, *d, blocks, lines, op, c, n8;
	U32 eax, n, k;

	eax = (U32)y1;
	if (x > ClipXMax || y > ClipYMax || x1 < ClipXMin || y1 < ClipYMin)
		return eax;
	if (y < ClipYMin) {
		n8 = (U8)(ClipYMin - y);
		do {
			blocks = *p++;
			do {
				op = *p++;
				if ((op & Opmask) == 0)
					continue;
				if (op & Opcopy)
					p += op & Opcount;
				p++;
			} while (--blocks != 0);
		} while (--n8 != 0);
		y = ClipYMin;
	}
	if (y1 > ClipYMax)
		y1 = ClipYMax;
	OffsetBegin = 0;
	if (x < ClipXMin)
		OffsetBegin = (S32)((U32)ClipXMin - (U32)x);
	NbPix = (S32)((U32)x1 - ((U32)OffsetBegin + (U32)x - 1));
	if (x1 > ClipXMax)
		NbPix = (S32)((U32)NbPix - ((U32)x1 - (U32)ClipXMax));
	line = (U8*)Log + TabOffLine[y] + x;
	eax = (U32)y1 - (U32)y;
	eax = (eax & ~0xffu) | (U8)(eax + 1);
	lines = (U8)eax;
	do {
		b = BufferClip;
		blocks = *p++;
		do {
			op = *p++;
			eax = (eax & ~0xffu) | op;
			n = (op & Opcount) + 1;
			if ((op & Opmask) == 0) {
				eax &= ~0xffffu;
				for (k = n >> 1; k != 0; k--) {
					b[0] = 0;
					b[1] = 0;
					b += 2;
				}
				if (n & 1)
					*b++ = 0;
			} else if (op & Opcopy) {
				for (k = n >> 1; k != 0; k--) {
					b[0] = p[0];
					b[1] = p[1];
					b += 2;
					p += 2;
				}
				if (n & 1) {
					eax = (eax & ~0xffu) | *p;
					*b++ = *p++;
				}
			} else {
				c = *p++;
				eax = (eax & ~0xffffu) | (U32)c<<8 | c;
				for (k = n >> 1; k != 0; k--) {
					b[0] = c;
					b[1] = c;
					b += 2;
				}
				if (n & 1)
					*b++ = c;
			}
		} while (--blocks != 0);
		b = BufferClip + OffsetBegin;
		d = line + OffsetBegin;
		k = (U32)NbPix;
		do {
			c = *b++;
			eax = (eax & ~0xffu) | c;
			if (c != 0)
				*d = c;
			d++;
		} while (--k != 0);
		line += TabOffLine[1];
	} while (--lines != 0);
	return eax;
}

/*
 * AffGraph is graph.asm AffGraph: sprite numgraph of bankgraph drawn on
 * Log at x, y less its hot spot, the box it covers in ScreenXMin and its
 * kin: whole where it lies within the clip, through clipped otherwise.
 * It returns what the assembly leaves in EAX.
 */
S32
AffGraph(S32 numgraph, S32 x, S32 y, void *bankgraph)
{
	U8 *p, *d, blocks, lines, op, c;
	U32 eax, skip, n, k;
	S32 x1, y1;

	p = sprite(numgraph, bankgraph);
	x = (S32)((U32)x + (U32)(S8)p[2]);
	y = (S32)((U32)y + (U32)(S8)p[3]);
	x1 = (S32)((U32)x + p[0] - 1);
	y1 = (S32)((U32)y + p[1] - 1);
	ScreenXMin = x;
	ScreenYMin = y;
	ScreenXMax = x1;
	ScreenYMax = y1;
	/*
	 * FIXED: LBA2.DOS and LBA2.EXE draw a sprite whole where its left
	 * and top edges lie at or past the clip's, and its right and bottom
	 * at or short of the clip's. One whose right or bottom edge wraps
	 * past 2^31 meets that far from the screen, and they draw it there
	 * until it faults. The assembly and the C draw nothing of it, and
	 * return its bottom edge as for a sprite outside the clip.
	 */
	if (wrapped(x, p[0]) || wrapped(y, p[1]))
		return y1;
	p += 4;
	if (x < ClipXMin || y < ClipYMin || x1 > ClipXMax || y1 > ClipYMax)
		return (S32)clipped(p, x, y, x1, y1);
	d = (U8*)Log + TabOffLine[y] + x;
	eax = (U32)y1 + 1 - (U32)y;
	lines = (U8)eax;
	skip = TabOffLine[1] - ((U32)x1 + 1 - (U32)x);
	do {
		blocks = *p++;
		do {
			op = *p;
			eax = (eax & ~0xffu) | op;
			n = op & Opcount;
			if ((op & Opmask) == 0) {
				p++;
				d += n + 1;
			} else if (op & Opcopy) {
				p++;
				n++;
				for (k = n >> 1; k != 0; k--) {
					d[0] = p[0];
					d[1] = p[1];
					d += 2;
					p += 2;
				}
				if (n & 1) {
					eax = (eax & ~0xffu) | *p;
					*d++ = *p++;
				}
			} else {
				c = p[1];
				p += 2;
				n++;
				eax = (eax & ~0xffffu) | (U32)c<<8 | c;
				for (k = n >> 1; k != 0; k--) {
					d[0] = c;
					d[1] = c;
					d += 2;
				}
				if (n & 1)
					*d++ = c;
			}
		} while (--blocks != 0);
		d += (S32)skip;
	} while (--lines != 0);
	return (S32)eax;
}

/* GetDxDyGraph is graph.asm GetDxDyGraph: the sprite's width in *x and height in *y, the width returned */
S32
GetDxDyGraph(S32 numgraph, S32 *x, S32 *y, void *bankgraph)
{
	U8 *p;
	S32 dx, dy;

	p = sprite(numgraph, bankgraph);
	dx = p[0];
	dy = p[1];
	*x = dx;
	*y = dy;
	return dx;
}

/*
 * GetBoxGraph is graph.asm GetBoxGraph: the box the sprite covers about
 * its hot spot, its right edge, as the assembly leaves it in EAX,
 * returned.
 */
S32
GetBoxGraph(S32 numgraph, S32 *x0, S32 *y0, S32 *x1, S32 *y1, void *bankgraph)
{
	U8 *p;
	S32 hx, hy;

	p = sprite(numgraph, bankgraph);
	hx = (S8)p[2];
	hy = (S8)p[3];
	*x0 = hx;
	*y0 = hy;
	hx += p[0];
	hy += p[1];
	*x1 = hx;
	*y1 = hy;
	return hx;
}
