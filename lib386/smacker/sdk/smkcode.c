#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <smacker/rad.h>
#include <smacker/smk.h>

/*
 * Smacker 3.0h's decoder, smkcode.asm: the trees a video's frames are
 * coded with, its frames' blocks into a buffer, its sound, and the
 * rectangles a frame changed. The routines read bits from the lowest of
 * each little-endian word up, the assembly's ESI and EBP, and count in
 * Ld09c0 the bits left plus one. The screen's frames, which only
 * smkc.asm's SmackToScreen sets up, write through VESA's banks: their
 * code stays in assembly, and La3720 decodes into buffers alone.
 */

typedef struct Bits Bits;

/* the bits a routine reads */
struct Bits
{
	U8	*p;	/* the next bytes */
	U32	b;	/* the bits taken from them, the next in bit 0 */
};

/* La3720's registers, which its blocks' routines share */
struct Smkdec
{
	Bits	r;
	U8	*dst;	/* the block's top left pixel */
	U32	acc;	/* the assembly's EAX, which Ld0978 keeps */
};

enum
{
	Nwait = 0x7000/4,	/* the inner nodes a tree's reading keeps waiting */
	Mark = 1,		/* a big tree's leaf while it is read, its value above */
};

static const U32	Leaf = 0x80000000;	/* a small tree's leaf, the byte below */

/* the trees: MMap, MClr, Full and Type */
enum
{
	Mmap,
	Mclr,
	Full,
	Type,
};

static int	La28f0(Smkdec*, U32);
static int	La2940(Smkdec*, U32);
static int	La2c30(Smkdec*, U32);
static int	La2c80(Smkdec*, U32);
static int	La3440(Smkdec*, U32);
static int	La3484(Smkdec*, U32);
static int	La3590(Smkdec*, U32);
static int	La35e0(Smkdec*, U32);
static int	La0e40(Smkdec*, U32);
static int	La0e90(Smkdec*, U32);
static int	La11a0(Smkdec*, U32);
static int	La11f0(Smkdec*, U32);
static int	La19b0(Smkdec*, U32);
static int	La1a00(Smkdec*, U32);

/* Ld0900 is smkcode.asm Ld0900 to Ld090c: the lookups of the trees MMap, MClr, Full and Type */
U32	*Ld0900[4];

/* Ld0910 is smkcode.asm Ld0910 to Ld094c: the trees' caches, the slots Ld0914 to Ld091c MMap's, then the others' */
Smkcache	Ld0910[4];

/* Ld0950 is smkcode.asm Ld0950 to Ld095c: the routines of the blocks of each type, mono, full, void and solid */
int	(*Ld0950[4])(Smkdec*, U32);

/* Ld0960 is smkcode.asm Ld0960: the bytes between two rows */
S32	Ld0960;

/* Ld0964 is smkcode.asm Ld0964: the blocks left in the run */
U32	Ld0964;

/* Ld0968 is smkcode.asm Ld0968: the blocks left in the row */
U32	Ld0968;

/* Ld096c is smkcode.asm Ld096c: back from a block's last row to the next block */
S32	Ld096c;

/* Ld0970 is smkcode.asm Ld0970: the rows of blocks left */
U32	Ld0970;

/* Ld0974 is smkcode.asm Ld0974: the blocks of a row */
U32	Ld0974;

/* Ld0978 is smkcode.asm Ld0978: the caches' scratch */
U32	Ld0978;

/* Ld0980 is smkcode.asm Ld0980: the screen's */
U32	Ld0980;

/* Ld0984 is smkcode.asm Ld0984: back from a solid run's last row to its first */
S32	Ld0984;

/* Ld0988 is smkcode.asm Ld0988: from a row of blocks' end to the next row's first block */
S32	Ld0988;

/* Ld098c is smkcode.asm Ld098c to Ld0998: the small trees, the low bytes' first */
U32	*Ld098c;
U32	*Ld0990;
U32	*Ld0994;
U32	*Ld0998;

/* Ld099c is smkcode.asm Ld099c: the screen's bank switch */
void	(*Ld099c)(void);

/* Ld09a0 is smkcode.asm Ld09a0: the screen's banks */
U8	*Ld09a0;

/* Ld09a4 is smkcode.asm Ld09a4: the tables, which the lookups' offsets start from */
U8	*Ld09a4;

/* Ld09a8 is smkcode.asm Ld09a8: 1 when each row is written twice */
U32	Ld09a8;

/* Ld09ac is smkcode.asm Ld09ac: 1 on the screen, 0 into a buffer */
U32	Ld09ac;

/* Ld09b0 is smkcode.asm Ld09b0: the bits of the lookup La0990 makes */
U32	Ld09b0;

/* Ld09b4 is smkcode.asm Ld09b4: its entries */
U32	Ld09b4;

/* Ld09c0 is smkcode.asm Ld09c0: the bits left to read plus one */
U8	Ld09c0;

/* Ld09d0 is smkcode.asm Ld09d0: the inner nodes' mark */
U16	Ld09d0;

/* Ld09e0 is smkcode.asm Ld09e0: the blocks of a run, by bits 2 to 7 of its type */
U32	Ld09e0[64] = {
	1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16,
	17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32,
	33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48,
	49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 128, 256, 512, 1024, 2048,
};

/* Ld0ae0 is smkcode.asm Ld0ae0 to Ld0ae4: the escape codes of the tree La06a0 reads */
U16	Ld0ae0[3];

/* Ld0af0 is smkcode.asm Ld0af0: the blocks the map marks, a multiple of 16 */
U32	Ld0af0;

/* Ld0af4 is smkcode.asm Ld0af4: the blocks of the frame so far */
U32	Ld0af4;

/* Ld0af8 is smkcode.asm Ld0af8: the map of the groups of 16 blocks the frame changed */
U8	*Ld0af8;

/* Ld0afc is smkcode.asm Ld0afc: where the sound La3af0 writes ends */
U8	*Ld0afc;

/* Ld0f00 is smkcode.asm Ld0f00: La0aa0's work */
U8	*Ld0f00;

/* Ld0f04 is smkcode.asm Ld0f04: the tables La0aa0 reads */
Smktables	*Ld0f04;

/* Ld0f08 is smkcode.asm Ld0f08 to Ld0f14: the trees' nodes' bytes */
U32	Ld0f08;
U32	Ld0f0c;
U32	Ld0f10;
U32	Ld0f14;

/* Ld0f20 is smkcode.asm Ld0f20: the bytes of sound La3af0 writes */
U32	Ld0f20;

/* Ld0f24 is smkcode.asm Ld0f24: its small trees */
U8	*Ld0f24;

/* Ld0f28 is smkcode.asm Ld0f28 to Ld0f30: the ring it writes into, its end, and where it writes */
U8	*Ld0f28;
U8	*Ld0f2c;
U8	*Ld0f30;

/* the times the C departed from the assembly, at each FIXED:, for the tests */
U32	smkfixed;

/* La452f is smkcode.asm's text after La4460 */
char	La452f[] = "\r\n\r\nSmacker Video Technology.\r\nCopyright (C) 1994-96 RAD Game Tools, Inc.\r\nWritten by Jeff Roberts.\r\n\r\n";

/* the slots of the inner nodes a tree's reading keeps waiting for their right child, the last on top */
static U32	*wait[Nwait];

/* the marks below them: the tree's end, and the root's */
static U32	wend, wroot;

static U32
get32(U8 *p)
{
	return p[0] | p[1]<<8 | p[2]<<16 | (U32)p[3]<<24;
}

static void
put32(U8 *p, U32 v)
{
	p[0] = v;
	p[1] = v >> 8;
	p[2] = v >> 16;
	p[3] = v >> 24;
}

/* a bit, the next of r */
static U32
getbit(Bits *r)
{
	U32 bit;

	if (--Ld09c0 == 0) {
		r->b = get32(r->p);
		r->p += 4;
		Ld09c0 = 32;
	}
	bit = r->b & 1;
	r->b >>= 1;
	return bit;
}

/* the next 8 bits of r */
static U32
get8(Bits *r)
{
	U32 v, w;
	U8 n;

	if (Ld09c0 >= 9) {
		v = r->b & 0xff;
		Ld09c0 -= 8;
		r->b >>= 8;
		return v;
	}
	n = Ld09c0 - 1;
	Ld09c0 += 24;
	v = r->b & 0xff;
	w = get32(r->p);
	r->p += 4;
	v |= w<<(n & 31) & 0xff;
	n = (U8)(n - 9) ^ 0xff;
	r->b = w >> (n & 31);
	return v;
}

/*
 * La0600 is smkcode.asm La0600: a small tree read into p, a tree of
 * bytes, its leaves Leaf and the byte, its inner nodes the distance to
 * their right child, the left one next. A bit 1 is an inner node, a 0 a
 * leaf, its byte after it, and the 0 after the root's last leaf ends it.
 */
static void
La0600(Bits *r, U32 *p)
{
	U32 *s;
	int n;

	n = 0;
	wait[n++] = &wend;
	wait[n++] = &wroot;
	for (;;) {
		if (getbit(r)) {
			/*
			 * FIXED: the waiting nodes went on the processor's
			 * stack, the game's 0x7000 bytes, which a deeper tree
			 * overran. The C ends the tree there.
			 */
			if (n == Nwait) {
				smkfixed++;
				return;
			}
			wait[n++] = p++;
			continue;
		}
		s = wait[n-1];
		if (s == &wend)
			return;
		n--;
		put32((U8*)p, Leaf | get8(r));
		p++;
		if (s != &wroot)
			put32((U8*)s, (U32)((U8*)p - (U8*)s));
	}
}

/* the low half of the leaf of the small tree t the bits of r reach */
static U32
small(Bits *r, U32 *t)
{
	U8 *q;
	U32 e;

	q = (U8*)t;
	e = get32(q);
	while ((e & Leaf) == 0) {
		if (!getbit(r))
			e = 4;
		q += e;
		e = get32(q);
	}
	return e & 0xffff;
}

/*
 * La06a0 is smkcode.asm La06a0: a big tree read into p, as La0600 reads
 * a small one, its leaves' values the bytes of the small trees Ld098c
 * (the low) and Ld0990 (the high), shifted up 16 bits with Mark below.
 * Its three escape codes come first: their leaves hold 0 and are c's
 * slots, the words after the tree those of the codes absent from it.
 */
static void
La06a0(Bits *r, U32 *p, Smkcache *c)
{
	U32 *s, v, lo, hi;
	int n, i;

	for (i = 0; i < 3; i++) {
		lo = get8(r);
		hi = get8(r);
		Ld0ae0[i] = hi<<8 | lo;
	}
	c->start = 0;
	c->slot[0] = NULL;
	c->slot[1] = NULL;
	c->slot[2] = NULL;
	n = 0;
	wait[n++] = &wend;
	wait[n++] = &wroot;
	for (;;) {
		if (getbit(r)) {
			/*
			 * FIXED: the waiting nodes overran the stack, as in
			 * La0600. The C ends the tree there.
			 */
			if (n == Nwait) {
				smkfixed++;
				break;
			}
			wait[n++] = p++;
			continue;
		}
		s = wait[n-1];
		if (s == &wend)
			break;
		n--;
		lo = small(r, Ld098c);
		hi = small(r, Ld0990);
		v = (hi & 0xff)<<8 | (lo & 0xff);
		if (v == Ld0ae0[0]) {
			v = 0;
			c->slot[0] = p;
		} else if (v == Ld0ae0[1]) {
			v = 0;
			c->slot[1] = p;
		} else if (v == Ld0ae0[2]) {
			v = 0;
			c->slot[2] = p;
		}
		put32((U8*)p, v<<16 | Mark);
		p++;
		if (s != &wroot)
			put32((U8*)s, (U32)((U8*)p - (U8*)s) << 13);
	}
	if (c->slot[0] == NULL)
		c->slot[0] = p;
	if (c->slot[1] == NULL)
		c->slot[1] = ++p;
	if (c->slot[2] == NULL)
		c->slot[2] = ++p;
}

/*
 * La0990 is smkcode.asm La0990: the lookup t of the tree at root,
 * Ld09b4 entries of Ld09b0 bits, the last first, each the node its
 * index's bits reach from the lowest up, as an offset from Ld09a4
 * shifted up 8 bits, and the bits taken.
 */
static void
La0990(U32 *t, U32 *root)
{
	U32 i, e;
	U16 bits;
	U8 *q, left;

	Ld0978 = (U32)(uintptr_t)root;
	for (i = Ld09b4; i != 0; i--) {
		bits = i - 1;
		left = Ld09b0;
		q = (U8*)root;
		e = get32(q);
		if ((e & 0xffff) == 0) {
			for (;;) {
				e = e>>13 & 0xffff8;
				if (left == 0)
					break;
				left--;
				if ((bits & 1) == 0)
					e = 4;
				bits >>= 1;
				q += e;
				e = get32(q);
				if ((e & 0xffff) != 0)
					break;
			}
		}
		t[i-1] = (U32)(q - Ld09a4)<<8 | (U8)(Ld09b0 - left);
	}
}

/*
 * La0a00 is smkcode.asm La0a00: a big tree read into nodes, c its
 * cache, t its lookup of Ld09b0 bits, after the bit that says it is
 * there and the small trees it needs. An absent tree has its slots
 * all at nodes.
 */
static void
La0a00(Bits *r, U32 *t, Smkcache *c, U8 *nodes)
{
	if (!getbit(r)) {
		c->start = 0;
		c->slot[0] = (U32*)nodes;
		c->slot[1] = (U32*)nodes;
		c->slot[2] = (U32*)nodes;
		return;
	}
	if (getbit(r))
		La0600(r, Ld098c);
	if (getbit(r))
		La0600(r, Ld0990);
	La06a0(r, (U32*)nodes, c);
	La0990(t, (U32*)nodes);
}

/* La0a90 is smkcode.asm La0a90: the tables' bytes before the trees' nodes */
U32
La0a90(void)
{
	return sizeof(Smktables);
}

/*
 * La0de0 is smkcode.asm La0de0: the values of the leaves among the n
 * bytes at q marked in the map m, and a leaf's value over 8, the last,
 * or e when none
 */
static U32
La0de0(U8 *m, U8 *q, U32 n, U32 e)
{
	U32 v;

	n >>= 2;
	/*
	 * FIXED: nodes of fewer than 4 bytes counted n down from 2^32, and
	 * the scan read on to a fault. The C returns e at once.
	 */
	if (n == 0) {
		smkfixed++;
		return e;
	}
	do {
		if (q[0] & 1) {
			v = q[2] | q[3]<<8;
			e = v >> 3;
			m[e] |= 1 << (v & 7);
		}
		q += 4;
	} while (--n != 0);
	return e;
}

/* La0e10 is smkcode.asm La0e10: the low half of the n bytes of nodes at q, the mark or a leaf's value */
static void
La0e10(U8 *q, U32 n)
{
	n >>= 2;
	/*
	 * FIXED: nodes of fewer than 4 bytes counted n down from 2^32, and
	 * the scan wrote on to a fault. The C returns at once.
	 */
	if (n == 0) {
		smkfixed++;
		return;
	}
	do {
		if (q[0] & 1) {
			q[0] = q[2];
			q[1] = q[3];
		} else {
			q[0] = Ld09d0;
			q[1] = Ld09d0 >> 8;
		}
		q += 4;
	} while (--n != 0);
}

/* the index of x's lowest bit set, or e when none, as bsf leaves it */
static U32
bsf(U32 x, U32 e)
{
	U32 i;

	if (x == 0)
		return e;
	for (i = 0; (x & 1u<<i) == 0; i++)
		;
	return i;
}

/*
 * La0aa0 is smkcode.asm La0aa0: the four trees of a video read into t,
 * from the bits after work's first 0x1000 bytes, which hold the small
 * trees meanwhile, the nodes' bytes of each given, then the mark, the
 * first value apart from every leaf's, which work's first 0x2000 bytes
 * find.
 */
void
La0aa0(U8 *work, Smktables *t, U32 mmap, U32 mclr, U32 full, U32 type)
{
	Bits r;
	U8 *nodes, *m;
	U32 e, i;

	Ld0f00 = work;
	Ld0f04 = t;
	Ld0f08 = mmap;
	Ld0f0c = mclr;
	Ld0f10 = full;
	Ld0f14 = type;
	r.p = Ld0f00;
	Ld098c = (U32*)r.p;
	r.p += 0x800;
	Ld0990 = (U32*)r.p;
	r.p += 0x800;
	r.b = 0;
	Ld09c0 = 1;
	nodes = (U8*)(t + 1);
	Ld09b0 = 11;
	Ld09b4 = 0x800;
	Ld09a4 = (U8*)t;
	La0a00(&r, t->mmap, &Ld0910[Mmap], nodes);
	Ld09b0 = 10;
	Ld09b4 = 0x400;
	La0a00(&r, t->mclr, &Ld0910[Mclr], nodes + Ld0f08);
	Ld09b0 = 12;
	Ld09b4 = 0x1000;
	La0a00(&r, t->full, &Ld0910[Full], nodes + Ld0f08 + Ld0f0c);
	Ld09b0 = 8;
	Ld09b4 = 0x100;
	La0a00(&r, t->type, &Ld0910[Type], nodes + Ld0f08 + Ld0f0c + Ld0f10);
	t->size[0] = Ld0f08;
	t->size[1] = Ld0f0c;
	t->size[2] = Ld0f10;
	t->size[3] = Ld0f14;
	memcpy(t->cache, Ld0910, sizeof t->cache);
	m = Ld0f00;
	memset(m, 0, 0x2000);
	La0de0(m, nodes, t->size[0], 0);
	La0de0(m, nodes + t->size[0], t->size[1], 0);
	La0de0(m, nodes + t->size[0] + t->size[1], t->size[2], 0);
	e = La0de0(m, nodes + t->size[0] + t->size[1] + t->size[2], t->size[3], t->size[1]);
	for (i = 0; i < 0x800-1; i++)
		if (get32(m + 4*i) != 0xffffffff)
			break;
	Ld09d0 = 32*i + bsf(~get32(m + 4*i), e);
	t->mark[0] = Ld09d0;
	La0e10(nodes, t->size[0]);
	La0e10(nodes + t->size[0], t->size[1]);
	La0e10(nodes + t->size[0] + t->size[1], t->size[2]);
	La0e10(nodes + t->size[0] + t->size[1] + t->size[2], t->size[3]);
}

/*
 * the leaf of tree i the next bits reach: the lookup of n bits, then a
 * bit at a time down from an inner node, the reader given 16 bits more
 * when it holds n or fewer
 */
static U32
decode(Bits *r, int i, U8 n)
{
	U32 e, v;
	U8 *q, left;

	left = Ld09c0;
	if (left <= n) {
		r->b |= get32(r->p) << ((U8)(left - 1) & 31);
		r->p += 2;
		left += 16;
	}
	e = Ld0900[i][r->b & ((1u<<n) - 1)];
	r->b >>= e & 31;
	left -= (U8)e;
	q = Ld09a4 + (e >> 8);
	v = get32(q);
	while ((U16)v == Ld09d0) {
		v >>= 13;
		if (--left == 0) {
			r->b = get32(r->p);
			r->p += 4;
			left = 32;
		}
		v &= 0xffff8;
		if ((r->b & 1) == 0)
			v = 4;
		r->b >>= 1;
		q += v;
		v = get32(q);
	}
	Ld09c0 = left;
	return v;
}

/* tree i's cache after its value v, unless it is the last already, acc in Ld0978 meanwhile */
static void
cache(int i, U32 v, U32 acc)
{
	Smkcache *c;
	U32 old0, old1;

	c = &Ld0910[i];
	if (get32((U8*)c->slot[0]) == v)
		return;
	Ld0978 = acc;
	old0 = get32((U8*)c->slot[0]);
	put32((U8*)c->slot[0], v);
	old1 = get32((U8*)c->slot[1]);
	put32((U8*)c->slot[1], old0);
	put32((U8*)c->slot[2], old1);
}

/* a value of tree i into the accumulator, all of it */
static U32
whole(Smkdec *d, int i, U8 n)
{
	U32 v;

	v = decode(&d->r, i, n);
	d->acc = v;
	cache(i, v, d->acc);
	return v;
}

/* a value of tree i into the accumulator's low half, from the leaf's high */
static U32
half(Smkdec *d, int i, U8 n)
{
	U32 v;

	v = decode(&d->r, i, n);
	d->acc = (d->acc & 0xffff0000) | v >> 16;
	cache(i, v, d->acc);
	return v;
}

/*
 * monorows is smkcode.asm's Ld0b00 and the 256 routines La1b60 to
 * La28e4 it holds, the n-th for the bits n of a mono block's map: two
 * rows of 4 pixels, those of the bits 0 to 3 and 4 to 7, each of the
 * colour c>>8 for a bit set and c for a bit clear, the lowest first
 */
void
monorows(U32 n, U32 c, U32 *row0, U32 *row1)
{
	U32 lo, hi, a, b;
	int i;

	lo = c & 0xff;
	hi = c>>8 & 0xff;
	a = 0;
	b = 0;
	for (i = 0; i < 4; i++) {
		a |= (n>>i & 1 ? hi : lo) << 8*i;
		b |= (n>>(4+i) & 1 ? hi : lo) << 8*i;
	}
	*row0 = a;
	*row1 = b;
}

/* the next row of blocks at a row's end, 1 when the frame's are done */
static int
nextrow(Smkdec *d)
{
	if (--Ld0970 == 0)
		return 1;
	d->dst += Ld0988;
	d->acc = Ld0974;
	Ld0968 = Ld0974;
	return 0;
}

/* the next block of a run of mono or full blocks: -1 to go on, else whether the frame is done */
static int
nextblock(Smkdec *d)
{
	if (--Ld0968 == 0 && nextrow(d))
		return 1;
	if (--Ld0964 == 0)
		return 0;
	return -1;
}

/* a mono block's two maps of 8 bits, its rows twice each when twice is 2 */
static void
mono(Smkdec *d, int twice)
{
	U32 c, map, row0, row1;
	int k, j;

	whole(d, Mclr, 10);
	half(d, Mmap, 11);
	c = d->acc >> 16;
	map = d->acc;
	for (k = 0; k < 2; k++) {
		monorows(map>>8*k & 0xff, c, &row0, &row1);
		for (j = 0; j < twice; j++) {
			put32(d->dst, row0);
			d->dst += Ld0960;
		}
		for (j = 0; j < twice; j++) {
			put32(d->dst, row1);
			if (k == 0 || j < twice-1)
				d->dst += Ld0960;
		}
		d->acc = row0;
	}
	d->dst -= Ld096c;
}

/* La2940 is smkcode.asm La2940: a run of mono blocks */
static int
La2940(Smkdec *d, U32 run)
{
	int done;

	(void)run;
	do {
		mono(d, 1);
		done = nextblock(d);
	} while (done < 0);
	return done;
}

/* La0e90 is smkcode.asm La0e90: a run of mono blocks, each row twice */
static int
La0e90(Smkdec *d, U32 run)
{
	int done;

	(void)run;
	do {
		mono(d, 2);
		done = nextblock(d);
	} while (done < 0);
	return done;
}

/* a full block's 4 rows, each of two values of Full, the second's two pixels first, twice each when twice is 2 */
static void
full(Smkdec *d, int twice)
{
	int k, j;

	for (k = 0; k < 4; k++) {
		whole(d, Full, 12);
		half(d, Full, 12);
		for (j = 0; j < twice; j++) {
			put32(d->dst, d->acc);
			if (k < 3 || j < twice-1)
				d->dst += Ld0960;
		}
	}
	d->dst -= Ld096c;
}

/* La2c80 is smkcode.asm La2c80: a run of full blocks */
static int
La2c80(Smkdec *d, U32 run)
{
	int done;

	(void)run;
	do {
		full(d, 1);
		done = nextblock(d);
	} while (done < 0);
	return done;
}

/* La11f0 is smkcode.asm La11f0: a run of full blocks, each row twice */
static int
La11f0(Smkdec *d, U32 run)
{
	int done;

	(void)run;
	do {
		full(d, 2);
		done = nextblock(d);
	} while (done < 0);
	return done;
}

/* La3484 is smkcode.asm La3484: a run of void blocks, which keep their pixels */
static int
La3484(Smkdec *d, U32 run)
{
	U32 n;

	for (;;) {
		n = Ld0968;
		if (run < n)
			n = run;
		d->dst += 4*n;
		Ld0968 -= n;
		if (Ld0968 == 0 && nextrow(d))
			return 1;
		run -= n;
		if (run == 0)
			return 0;
	}
}

/* a run of solid blocks of the colour in the accumulator's second byte, of rows rows */
static int
solid(Smkdec *d, int rows)
{
	U32 n, c;
	S32 step;
	int k;

	c = d->acc>>8 & 0xff;
	d->acc = c * 0x01010101;
	for (;;) {
		n = Ld0968;
		if (Ld0964 < n)
			n = Ld0964;
		step = Ld0960 - (S32)(4*n);
		for (k = 0; k < rows; k++) {
			memset(d->dst, c, 4*n);
			d->dst += 4*n;
			if (k < rows-1)
				d->dst += step;
		}
		d->dst -= Ld0984;
		Ld0968 -= n;
		if (Ld0968 == 0) {
			if (--Ld0970 == 0)
				return 1;
			d->dst += Ld0988;
			Ld0964 -= n;
			Ld0968 = Ld0974;
		} else
			Ld0964 -= n;
		if (Ld0964 == 0)
			return 0;
	}
}

/* La35e0 is smkcode.asm La35e0: a run of solid blocks */
static int
La35e0(Smkdec *d, U32 run)
{
	(void)run;
	return solid(d, 4);
}

/* La1a00 is smkcode.asm La1a00: a run of solid blocks, each row twice */
static int
La1a00(Smkdec *d, U32 run)
{
	(void)run;
	return solid(d, 8);
}

/* the map's groups of 16 blocks from Ld0af0 to the run's end marked changed */
static void
dirty(U32 run)
{
	U32 b, c;
	U8 *p, *e;

	Ld0af4 += run;
	c = Ld0af4;
	if (Ld0af0 > c)
		return;
	b = Ld0af0 >> 4;
	c = (c + 15) >> 4;
	if (b != c) {
		p = Ld0af8 + b;
		e = Ld0af8 + c;
		do
			*p++ = 1;
		while (p != e);
	}
	Ld0af0 = c << 4;
}

/* La28f0 is smkcode.asm La28f0: a run of mono blocks into a buffer, marked */
static int
La28f0(Smkdec *d, U32 run)
{
	dirty(run);
	return La2940(d, run);
}

/* La2c30 is smkcode.asm La2c30: a run of full blocks into a buffer, marked */
static int
La2c30(Smkdec *d, U32 run)
{
	dirty(run);
	return La2c80(d, run);
}

/* La3590 is smkcode.asm La3590: a run of solid blocks into a buffer, marked */
static int
La3590(Smkdec *d, U32 run)
{
	dirty(run);
	return La35e0(d, run);
}

/* La0e40 is smkcode.asm La0e40: a run of mono blocks into a buffer, each row twice, marked */
static int
La0e40(Smkdec *d, U32 run)
{
	dirty(run);
	return La0e90(d, run);
}

/* La11a0 is smkcode.asm La11a0: a run of full blocks into a buffer, each row twice, marked */
static int
La11a0(Smkdec *d, U32 run)
{
	dirty(run);
	return La11f0(d, run);
}

/* La19b0 is smkcode.asm La19b0: a run of solid blocks into a buffer, each row twice, marked */
static int
La19b0(Smkdec *d, U32 run)
{
	dirty(run);
	return La1a00(d, run);
}

/*
 * La3440 is smkcode.asm La3440: a run of void blocks into a buffer, the
 * map's whole groups of 16 blocks from Ld0af0 to the run's end marked
 * unchanged, the accumulator left as the assembly leaves EAX
 */
static int
La3440(Smkdec *d, U32 run)
{
	U32 a, c;
	U8 *p, *e;

	c = Ld0af4 + run;
	Ld0af4 = c;
	a = Ld0af0;
	d->acc = a;
	if (a <= c) {
		c >>= 4;
		a >>= 4;
		d->acc = a;
		if (a < c) {
			p = Ld0af8 + a;
			e = Ld0af8 + c;
			do
				*p++ = 0;
			while (p != e);
			d->acc = (U32)(uintptr_t)e;
		}
		Ld0af0 = c << 4;
	}
	return La3484(d, run);
}

/*
 * La3720 is smkcode.asm La3720: a frame's video, from src, coded with
 * t's trees, where desc has it go: runs of blocks of 4 by 4 pixels,
 * each run's type, length and colour from Type, until the rows are
 * done, the map marking the groups of 16 blocks changed.
 */
void
La3720(U8 *src, Smktables *t, Smkdesc *desc)
{
	Smkdec d;
	U32 run;
	int i, k;

	Ld09a4 = (U8*)t;
	Ld09d0 = t->mark[0];
	for (i = 0; i < 4; i++) {
		Ld0910[i].start = t->cache[i].start;
		for (k = 0; k < 3; k++) {
			Ld0910[i].slot[k] = t->cache[i].slot[k];
			put32((U8*)Ld0910[i].slot[k], Ld0910[i].start);
		}
	}
	Ld0900[Mmap] = t->mmap;
	Ld0900[Mclr] = t->mclr;
	Ld0900[Full] = t->full;
	Ld0900[Type] = t->type;
	d.r.p = src;
	d.r.b = get32(d.r.p);
	d.r.p += 4;
	Ld09c0 = 0x21;
	d.acc = (desc->mode & 1) ^ 1;
	Ld09ac = d.acc;
	if ((desc->doubled & 1) == 0) {
		if (Ld09ac & 1) {
			Ld0950[0] = La2940;
			Ld0950[1] = La2c80;
			Ld0950[2] = La3484;
			Ld0950[3] = La35e0;
		} else {
			Ld0950[0] = La28f0;
			Ld0950[1] = La2c30;
			Ld0950[2] = La3440;
			Ld0950[3] = La3590;
		}
		Ld09a8 = 0;
	} else {
		if (Ld09ac & 1) {
			Ld0950[0] = La0e90;
			Ld0950[1] = La11f0;
			Ld0950[2] = La3484;
			Ld0950[3] = La1a00;
		} else {
			Ld0950[0] = La0e40;
			Ld0950[1] = La11a0;
			Ld0950[2] = La3440;
			Ld0950[3] = La19b0;
		}
		Ld09a8 = 1;
	}
	/* the screen's banks stay in assembly */
	if (Ld09ac & 1)
		return;
	Ld0974 = desc->bw;
	Ld0968 = desc->bw;
	Ld0970 = desc->bh;
	Ld096c = desc->back;
	Ld0984 = desc->solidback;
	Ld0960 = desc->pitch;
	Ld0988 = desc->rowstep;
	d.acc = (U32)(uintptr_t)desc->dst;
	desc->done = 0;
	desc->split = 0;
	desc->started = 0;
	desc->unused1 = 0;
	desc->x = 0;
	desc->y = 0;
	Ld0af8 = desc->map;
	Ld0af4 = 0;
	Ld0af0 = 0;
	d.dst = desc->dst;
	do {
		half(&d, Type, 8);
		run = Ld09e0[(d.acc & 0xfc) >> 2];
		Ld0964 = run;
	} while (!Ld0950[d.acc & 3](&d, run));
	Ld0af8[Ld0af0 >> 4] = 0;
}

/*
 * the ring's end, where n bytes from w end when they turn about at end
 * to ring, n one at most
 */
static U8*
ringend(U32 n)
{
	U32 w, e;

	w = (U32)(Ld0f30 - Ld0f28);
	e = (U32)(Ld0f2c - Ld0f28);
	if (e < w + n)
		return Ld0f28 + (w + n - e);
	return Ld0f28 + (w + n);
}

/*
 * whether samples of s bytes written from Ld0f30 on meet Ld0afc, the
 * next after Ld0f2c at Ld0f28: the assembly's loop ends only where they
 * do, before or after they turn about
 */
static int
meets(U32 s)
{
	U32 w, e, t;

	w = (U32)(Ld0f30 - Ld0f28);
	e = (U32)(Ld0f2c - Ld0f28);
	t = (U32)(Ld0afc - Ld0f28);
	if (w < t && t <= e && (t - w) % s == 0)
		return 1;
	if (w >= e || (e - w) % s != 0)
		return 0;
	return 0 < t && t <= e && t % s == 0;
}

/* w moved on by a sample of s bytes, back to the ring's start at its end, NULL at the samples' end */
static U8*
advance(U8 *w, U32 s)
{
	w += s;
	if (w == Ld0afc)
		return NULL;
	if (w == Ld0f2c)
		w = Ld0f28;
	return w;
}

/*
 * La3af0 is smkcode.asm La3af0: n bytes of a track's sound from the
 * bits at src into the ring from ring to end at w, work holding its
 * small trees: after the bit that says there is sound, one for stereo
 * and one for 16 bits, the trees of the differences of each byte of a
 * sample, each after a bit La3af0 skips, the first sample, then the
 * differences.
 */
void
La3af0(U8 *src, U32 n, U8 *work, U8 *ring, U8 *end, U8 *w)
{
	Bits r;
	U32 s, c0, c1, lo;
	int stereo, bits16;

	Ld0f20 = n;
	Ld0f24 = work;
	Ld0f28 = ring;
	Ld0f2c = end;
	Ld0f30 = w;
	Ld09c0 = 1;
	r.p = src;
	r.b = 0;
	if (!getbit(&r))
		return;
	stereo = getbit(&r);
	bits16 = getbit(&r);
	getbit(&r);
	Ld098c = (U32*)Ld0f24;
	La0600(&r, Ld098c);
	if (stereo || bits16) {
		getbit(&r);
		Ld0990 = (U32*)(Ld0f24 + 0x800);
		La0600(&r, Ld0990);
	}
	if (stereo && bits16) {
		getbit(&r);
		Ld0994 = (U32*)(Ld0f24 + 0x1000);
		La0600(&r, Ld0994);
		getbit(&r);
		Ld0998 = (U32*)(Ld0f24 + 0x1800);
		La0600(&r, Ld0998);
	}
	if (Ld0f20 == 0)
		return;
	Ld0afc = ringend(Ld0f20);
	s = 1 << (stereo + bits16);
	/*
	 * FIXED: samples were written until one ended at Ld0afc, which
	 * samples that miss it never do: they went on past the ring to a
	 * fault, or round it for ever. The C returns before the first.
	 */
	if (!meets(s)) {
		smkfixed++;
		return;
	}
	w = Ld0f30;
	if (!stereo && !bits16) {
		c0 = get8(&r);
		for (;;) {
			*w = c0;
			if ((w = advance(w, 1)) == NULL)
				return;
			c0 = (c0 + small(&r, Ld098c)) & 0xff;
		}
	}
	if (!stereo) {
		c0 = get8(&r) << 8;
		c0 |= get8(&r);
		for (;;) {
			w[0] = c0;
			w[1] = c0 >> 8;
			if ((w = advance(w, 2)) == NULL)
				return;
			lo = (c0 & 0xff) + (small(&r, Ld098c) & 0xff);
			c0 = (c0 & 0xff00) + (lo & 0x1ff);
			c0 = (c0 + (small(&r, Ld0990) << 8)) & 0xffff;
		}
	}
	if (!bits16) {
		c0 = get8(&r) << 8;
		c0 |= get8(&r);
		for (;;) {
			w[0] = c0;
			w[1] = c0 >> 8;
			if ((w = advance(w, 2)) == NULL)
				return;
			c0 = (c0 & 0xff00) | ((c0 + small(&r, Ld098c)) & 0xff);
			c0 = (c0 + (small(&r, Ld0990) << 8)) & 0xffff;
		}
	}
	c1 = get8(&r) << 8;
	c1 |= get8(&r);
	c0 = get8(&r) << 8;
	c0 |= get8(&r);
	for (;;) {
		w[0] = c0;
		w[1] = c0 >> 8;
		w[2] = c1;
		w[3] = c1 >> 8;
		if ((w = advance(w, 4)) == NULL)
			return;
		lo = (c0 & 0xff) + (small(&r, Ld098c) & 0xff);
		c0 = (c0 & 0xff00) + (lo & 0x1ff);
		c0 = (c0 + (small(&r, Ld0990) << 8)) & 0xffff;
		lo = (c1 & 0xff) + (small(&r, Ld0994) & 0xff);
		c1 = (c1 & 0xff00) + (lo & 0x1ff);
		c1 = (c1 + (small(&r, Ld0998) << 8)) & 0xffff;
	}
}

/*
 * La4320 is smkcode.asm La4320: the bytes of La4320's part of a
 * descriptor for a frame of w by h pixels, its state and a byte of map
 * for each 16 blocks, and 8
 */
U32
La4320(U32 w, U32 h)
{
	return (w*h >> 8) + (U32)(offsetof(Smkdesc, map) - offsetof(Smkdesc, done)) + 8;
}

/*
 * La4340 is smkcode.asm La4340: the next rectangle of rows of 4 pixels
 * desc's frame changed, in rect, its map's groups of 64 pixels read on
 * from desc's state, 0 when they are done
 */
U32
La4340(Smkdesc *desc, S32 *rect)
{
	U8 *p;
	U32 x, y, e;

	if (desc->done)
		return 0;
	p = desc->at;
	if (desc->split)
		goto split;
	if (!desc->started) {
		p = desc->map;
		desc->started = 1;
	}
	x = desc->x;
	y = desc->y;
	if (desc->height <= y)
		goto done;
	if (*p != 0)
		goto found;
	for (;;) {
		if (*p != 0)
			break;
		p++;
		x += 0x40;
		while (desc->width <= x) {
			y += 4;
			if (desc->height <= y)
				goto done;
			x -= desc->width;
		}
	}
	desc->y = y;
found:
	rect[0] = x;
	rect[1] = y;
	rect[3] = 4;
	rect[2] = 0;
grow:
	e = x + 0x40;
	if (desc->width <= e) {
		e -= desc->width;
		desc->x = e;
		if (e != 0)
			desc->split = 1;
		rect[2] += 0x40 - e;
		desc->y += 4;
		p++;
		desc->at = p;
		return 1;
	}
	p++;
	x = e;
	rect[2] += 0x40;
	if (*p != 0)
		goto grow;
	desc->x = x;
	desc->at = p;
	return 1;
split:
	y = desc->y;
	if (desc->height <= y)
		goto done;
	rect[1] = y;
	rect[0] = 0;
	x = desc->x;
	if (desc->width > x) {
		desc->split = 0;
		rect[2] = x;
		if ((p[0] | p[1]) == 0) {
			rect[3] = 4;
			return 1;
		}
		goto grow;
	}
	rect[2] = desc->width;
	desc->x = x - desc->width;
	desc->y += 4;
	rect[3] = 4;
	return 1;
done:
	desc->done = 1;
	return 0;
}

/*
 * La4460 is smkcode.asm La4460: the colours of t's trees through remap:
 * the high half of MClr's and Full's leaves the low half's two colours
 * remapped, the fourth byte of Type's solid runs' the second's, and the
 * caches' starts of 0 the colour 0's
 */
void
La4460(Smktables *t, U8 *remap)
{
	U8 *q;
	U32 n, c;

	Ld09d0 = t->mark[0];
	c = remap[0] | remap[0]<<8;
	t->cache[Mclr].start = (t->cache[Mclr].start & 0xffff) | c<<16;
	t->cache[Full].start = (t->cache[Full].start & 0xffff) | c<<16;
	q = (U8*)(t + 1) + t->size[0];
	for (n = t->size[1] >> 2; n != 0; n--, q += 4) {
		if ((q[0] | q[1]<<8) == Ld09d0)
			continue;
		q[2] = remap[q[0]];
		q[3] = remap[q[1]];
	}
	q = (U8*)(t + 1) + t->size[0] + t->size[1];
	for (n = t->size[2] >> 2; n != 0; n--, q += 4) {
		if ((q[0] | q[1]<<8) == Ld09d0)
			continue;
		q[2] = remap[q[0]];
		q[3] = remap[q[1]];
	}
	q = (U8*)(t + 1) + t->size[0] + t->size[1] + t->size[2];
	for (n = t->size[3] >> 2; n != 0; n--, q += 4) {
		if ((q[0] | q[1]<<8) == Ld09d0)
			continue;
		if ((q[0] & 3) == 3)
			q[3] = remap[q[1]];
	}
}
