#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <smacker/rad.h>
#include <smacker/smack.h>
#include <smacker/smk.h>
#include "abi.h"
#include "asmoracle.h"
#include "arena.h"

/*
 * The tests of Smacker 3.0h's modules, lib386/smacker/sdk:
 *
 *	smkdata		the modules' data as the image starts with it: the
 *			tables and texts, and every variable, and L8bf90
 *	smkrows		monorows against each of the 256 routines of Ld0b00,
 *			on every pair of colours
 *	smkrects	La4340 on random maps of random frames, to their end
 *			and a call past it
 *	smksound	La3af0 on sound of each form coded at random, its
 *			trees of 1 to 256 leaves, the ring turning about in
 *			some runs, the bits before the trees each way, of one
 *			sample at times, or ending 1 byte past the ring's start,
 *			or the ring's size and the samples' start off the
 *			samples' size, the samples turning about where they
 *			meet the ring's end
 *	smkrings	L6c3b0 on random rings, and L6ec70 on random flags
 *	smkapi		the API on a NULL video, L6c610 on random tracks' types,
 *			and SmackFrameRate and SmackSimulate at their edges
 *	smkpalette	L6eca0 on frames of random palettes and parts, the
 *			runs within the 256 colours, the colours within
 *			Lcf941
 *	smkstate	SmackWait, SmackVolumePan, SmackSummary with L6d720,
 *			L6d930, SmackSoundOnOff, L6d9b0 on raw sound,
 *			SmackClose, SmackGetTrackData, SmackColorRemap and
 *			SmackToBuffer, SmackToBufferRect and L6e9f0, each on
 *			states drawn at random in the arena, the values their
 *			comparisons turn on at their edges
 *	smkread		L6f300, L6f5f0, L6f030 and L6f2b0 on a random file,
 *			the frames' sizes at the edges of 4 and 16 KB, the
 *			bytes read ahead at random, read at SmackSimulate's
 *			rate or at once
 *	smktrees	La0aa0 on big trees written at random, each absent,
 *			of one leaf or of 2 to 600, their escape codes among
 *			their values or apart, their small trees read anew or
 *			kept, Full at times a giant of 65504 to 65536 leaves,
 *			then La3720 on a frame of random bits, at times past
 *			65536 blocks or after a second video's tables
 *	smkvideo	La0aa0 on each movie's trees, then La3720 on each of
 *			its frames, into buffers laid out at random as
 *			SmackToBuffer lays them out, the rows doubled or
 *			interlaced, the frame upside down, La4340 on each
 *			frame's map, La4460 on a random palette's remapping
 *	smkmovies	each movie through the API as PlayAcf plays it, from
 *			VIDEO.HQR by its handle or by name, its frames into a
 *			buffer, its sound to the hooks, a frame waited for
 *			until SmackWait says it is due, in a configuration
 *			drawn at random: the rows doubled, interlaced or single
 *			as the flags force them, the sound refused, its track
 *			told raw, the frames read whole, the rate forced or
 *			the reading slowed, the buffer elsewhere, radmalloc
 *			failing from one of the open's calls on, and the
 *			other functions called between frames:
 *			SmackToBufferRect, SmackSummary, SmackGetTrackData,
 *			SmackSoundInTrack, SmackSoundCheck, SmackSoundOnOff,
 *			SmackGoto, SmackColorRemap, SmackColorTrans,
 *			SmackVolumePan, and a read error set, the header's
 *			frame rate and tracks' rates and flags changed, the
 *			absent tracks named, flags that SmackOpen keeps
 *			added, the file served short of a frame
 *	smkopen		SmackOpen then SmackClose on the movies, their
 *			headers changed as smkmovies changes them, their trees
 *			absent at random, the frames' sizes past the first at
 *			random or at 4 KB's multiples, the first's at random
 *			within 4 KB, radmalloc failing from one of the open's
 *			calls on or at it alone
 *	smkcorrupt	small movies through the API as PlayAcf plays them,
 *			their files cut short, or bytes changed at random in
 *			their header, their sizes and trees or their frames,
 *			each played first by the image alone, in a child
 *			process, and compared only where the image ends, up
 *			to the frame where ours departs from it at a FIXED:
 *			of its own. The replay skips it: its results hang on
 *			the memory past the movie's bytes, which hosts lay
 *			out otherwise.
 *	smkmss		smkmss.asm's routines over MSS on both sides, each
 *			side's own (amss.c), in rounds on MSS started anew,
 *			its digital driver installed or left to L8b860 to
 *			install from the images, MSS refusing those before
 *			the first, second, third or each in turn: then
 *			SmackSoundUseMSS and random operations on up to 7
 *			tracks of random rates and formats, started,
 *			radmalloc refusing their buffers at times, fed, to
 *			the edges of L8bb20's tests at times, served, their
 *			positions read, at the edge of the division's 32 bits
 *			too, their volumes and pans set, at the edges of the
 *			roundings and of the products' 32 bits too, reset and
 *			ended, the driver serving their samples straight or
 *			through IRQ 0, the clock read, and ours alone past
 *			the assembly's division
 *
 * Both sides run in the arena (arena.c), the image's and ours at the
 * same address, from the same bytes, Smacker's memory taken from it by
 * radmalloc. Where the image runs, a check holds the whole of both
 * arenas and every variable to each other, pointers among them. The
 * digest takes what ours computes that every host computes alike: the
 * frames, the sound, the numbers.
 */

enum
{
	Narena = 64<<20,	/* the arena's bytes */
	Nfill = 8<<20,		/* those a test fills at random first */
	Nbits = 1<<16,		/* the zeros after bits read, more than a read past their end takes */
};

/* how a variable is compared */
enum
{
	Value,		/* bytes alike on every host, digested */
	Pointer,	/* bytes alike where the image runs, pointers among them */
	Code,		/* a routine, the image's and ours paired */
	Driver,		/* MSS's digital driver: 0, -1, or each side's of a test of smkmss */
};

typedef struct Var Var;

/* a module's variable: the image's symbol and the bytes past it, and ours */
struct Var
{
	char	*name;
	uint32_t	off;
	void	*ours;
	size_t	n;	/* its bytes in the image */
	size_t	cn;	/* ours */
	int	kind;
	uint8_t	*theirs;	/* where the image's lies, once found */
};

#define V(name, kind)	{ #name, 0, &name, sizeof(name), sizeof(name), kind, NULL }
#define P(name)	{ #name, 0, &name, 4, sizeof(name), Pointer, NULL }
#define C(name)	{ #name, 0, &name, 4, sizeof(name), Code, NULL }

static Var	vars[] = {
	{ "Ld0900", 0, Ld0900, 16, sizeof Ld0900, Pointer, NULL },
	{ "Ld0910", 0, Ld0910, 64, sizeof Ld0910, Pointer, NULL },
	{ "Ld0950", 0, Ld0950, 16, sizeof Ld0950, Code, NULL },
	V(Ld0960, Value),
	V(Ld0964, Value),
	V(Ld0968, Value),
	V(Ld096c, Value),
	V(Ld0970, Value),
	V(Ld0974, Value),
	V(Ld0978, Pointer),
	V(Ld0980, Value),
	V(Ld0984, Value),
	V(Ld0988, Value),
	P(Ld098c),
	P(Ld0990),
	P(Ld0994),
	P(Ld0998),
	C(Ld099c),
	P(Ld09a0),
	P(Ld09a4),
	V(Ld09a8, Value),
	V(Ld09ac, Value),
	V(Ld09b0, Value),
	V(Ld09b4, Value),
	V(Ld09c0, Value),
	V(Ld09d0, Pointer),
	V(Ld09e0, Value),
	V(Ld0ae0, Value),
	V(Ld0af0, Value),
	V(Ld0af4, Value),
	P(Ld0af8),
	P(Ld0afc),
	P(Ld0f00),
	P(Ld0f04),
	V(Ld0f08, Value),
	V(Ld0f0c, Value),
	V(Ld0f10, Value),
	V(Ld0f14, Value),
	V(Ld0f20, Value),
	P(Ld0f24),
	P(Ld0f28),
	P(Ld0f2c),
	P(Ld0f30),
	{ "La4460", 0xcf, La452f, 103, 103, Value, NULL },
	V(Ld08f4, Value),
	V(Ld08f8, Value),
	C(Ld08fc),
	V(L11fc36, Value),
	V(L11fc38, Value),
	V(L11fc3a, Value),
	V(Lcf904, Value),
	P(Lcf908),
	V(Lcf90c, Value),
	V(Lcf910, Value),
	C(Lcf914),
	C(Lcf918),
	C(Lcf91c),
	C(Lcf920),
	{ "Lcf920", 4, Lcf924, 29, 29, Value, NULL },
	V(Lcf941, Value),
	C(L11f910),
	C(L11f914),
	C(L11f918),
	C(L11f91c),
	P(Ld08e0),
	{ "Ld08e4", 0, &Ld08e4, 4, sizeof Ld08e4, Driver, NULL },
	V(Ld08e8, Value),
	P(Ld08ec),
	C(Ld08f0),
	P(L11fc10),
	P(L11fc14),
	V(L11fc18, Value),
	V(L11fc1c, Value),
	V(L11fc20, Value),
	C(L11fc30),
};

/* the variables as a test found them, the image's and ours, to put back */
static uint8_t	*saved[nelem(vars)][2];

/* a block of the arena, as lib386/smacker/smacker.c's radmalloc lays them */
typedef struct Block Block;
struct Block
{
	U32	size;	/* the bytes after the header */
	U32	flags;
	U32	unused[2];
};

/* a block's flags */
enum
{
	Last = 1,
	Free = 2,
};

/* each side's arena's bytes in use, the image's and ours */
static U32	hwm[2];

/* the blocks radmalloc has given each side since the arena's reset */
static U32	nblocks[2];

/*
 * The calls of radmalloc each side has made since then, the first of
 * them that fails, and whether it fails alone or with every call after
 */
static U32	ncalls[2];
static U32	failat[2] = { 0xffffffff, 0xffffffff };
static int	failone;

/* the side running: 0 the image, 1 ours */
static int	running;

/* the routines the image's and ours hold, paired as the checks find them */
static uintptr_t	codes[64][2];
static int	ncodes;

/* the digital driver of a test of smkmss, the image's and ours, or 0 */
static uint32_t	mdig;
static void	*mours;

/* The side whose memory the arena shows. */
static void
side(int s)
{
	running = s;
	arenaside(s);
}

/* n random bytes */
static void
rndbytes(void *p, size_t n)
{
	uint8_t *b;

	for (b = p; n-- > 0; b++)
		*b = (uint8_t)rnd();
}

/*
 * Both arenas filled alike at random, the image's from ours, and their
 * memory all one free block.
 */
static void
arenafill(void)
{
	Block *b;

	arenainit(Narena);
	side(1);
	rndbytes(arena, Nfill);
	b = (Block*)arena;
	b->size = Narena - sizeof *b;
	b->flags = Free|Last;
	if (!replaying)
		memcpy(arenas[0], arenas[1], Nfill);
	hwm[0] = sizeof *b;
	hwm[1] = sizeof *b;
	nblocks[0] = 0;
	nblocks[1] = 0;
	ncalls[0] = 0;
	ncalls[1] = 0;
	failat[0] = 0xffffffff;
	failat[1] = 0xffffffff;
}

/* the arena's memory all one free block again, its bytes as they are */
static void
arenareset(void)
{
	Block *b;
	int s;

	for (s = 1; s >= 0; s--) {
		if (s == 0 && replaying)
			break;
		side(s);
		b = (Block*)arena;
		b->size = Narena - sizeof *b;
		b->flags = Free|Last;
	}
	nblocks[0] = 0;
	nblocks[1] = 0;
	ncalls[0] = 0;
	ncalls[1] = 0;
	failat[0] = 0xffffffff;
	failat[1] = 0xffffffff;
}

/*
 * The n bytes at p as the k-th block radmalloc gives a side holds them,
 * alike on every host, so that what Smacker reads before it writes
 * is the same wherever the block lies and whatever it held
 */
static void
blockfill(U8 *p, U32 n, U32 k)
{
	U32 x;

	x = (k + 1) * 0x9e3779b9u;
	while (n-- > 0) {
		x ^= x << 13;
		x ^= x >> 17;
		x ^= x << 5;
		*p++ = (U8)(x >> 24);
	}
}

/*
 * radmalloc and radfree, Smacker's memory, as lib386/smacker/smacker.c
 * gives it from the blocks the game registers, here the arena's of the
 * side running, each block filled as blockfill fills it, NULL when the
 * arena is full or at the calls failat names.
 */
void*
radmalloc(U32 size)
{
	Block *b, *next;
	U32 left, end, n;

	n = ncalls[running]++;
	if (n == failat[running] || (n > failat[running] && !failone))
		return NULL;
	if (size == 0 || size == 0xffffffff)
		return NULL;
	size = (size + 15) & ~15u;
	for (b = (Block*)arena;; b = (Block*)((U8*)b + sizeof *b + b->size)) {
		if ((b->flags & Free) && b->size >= size)
			break;
		if (b->flags & Last)
			return NULL;
	}
	b->flags &= ~Free;
	left = b->size - size;
	if (left >= sizeof *b + 16) {
		b->size = size;
		next = (Block*)((U8*)b + sizeof *b + size);
		next->size = left - sizeof *b;
		next->flags = b->flags | Free;
		b->flags &= ~Last;
	}
	end = (U32)((U8*)(b + 1) + b->size - arena);
	if (end > hwm[running])
		hwm[running] = end;
	blockfill((U8*)(b + 1), b->size, nblocks[running]++);
	return b + 1;
}

void
radfree(void *p)
{
	Block *prev, *b, *next;

	if (p == NULL)
		return;
	prev = NULL;
	for (b = (Block*)arena;; b = next) {
		next = b->flags & Last ? NULL : (Block*)((U8*)b + sizeof *b + b->size);
		if (b + 1 == p)
			break;
		if (next == NULL) {
			fail("radfree: %s freed %#lx, not a block of its arena",
				running ? "ours" : "the image", (unsigned long)((U8*)p - arena));
			return;
		}
		prev = b;
	}
	b->flags |= Free;
	if (prev != NULL && (prev->flags & Free)) {
		prev->size += b->size + sizeof *b;
		prev->flags |= b->flags;
		b = prev;
	}
	if (next != NULL && (next->flags & Free)) {
		b->size += next->size + sizeof *b;
		b->flags |= next->flags;
	}
}

/* the arena's address of p, for the image */
static uint32_t
a32(const void *p)
{
	return (uint32_t)(uintptr_t)p;
}

/* where side s's arena holds what lies at p in the arena, whichever side the arena shows */
static void*
view(int s, void *p)
{
	U8 *b;

	b = p;
	if (b < arena || b >= arena + narena)
		return p;
	return arenas[s] + (b - arena);
}

/* the comparisons leave the digest as it is, where results hang on memory hosts lay out otherwise */
static int	quiet;

/* whether n bytes at a, the image's, and at c, ours, agree, ours digested unless quiet */
static int
cmp(const void *a, const void *c, size_t n)
{
	if (quiet)
		return replaying || memcmp(a, c, n) == 0;
	return same(a, c, n);
}

/* the image's address of the symbol name, the last few looked up kept */
static uintptr_t
isym(char *name)
{
	static char *names[16];
	static uintptr_t vas[16];
	static int next;
	int i;

	for (i = 0; i < 16; i++)
		if (names[i] == name)
			return vas[i];
	names[next] = name;
	vas[next] = sym(name);
	i = next;
	next = (next + 1) % 16;
	return vas[i];
}

/*
 * The image's routine name called with the n arguments at a as C calls
 * it, EAX back, the registers the convention keeps and the stack checked.
 */
static uint32_t
asmc(char *name, int n, uint32_t *a)
{
	Regs r, in;

	regsinit(&r);
	in = r;
	regcalls(isym(name), &r, n, a);
	if (!replaying && regesp1 != regesp0)
		fail("%s: ESP %+d", name, (int)(regesp1 - regesp0));
	regsame(name, &r, &in, REBX|RESI|REDI|REBP);
	return r.eax;
}

/* where the image's variable v lies */
static uint8_t*
theirs(Var *v)
{
	if (v->theirs == NULL)
		v->theirs = (uint8_t*)(sym(v->name) + v->off);
	return v->theirs;
}

/* The variables as they are now, kept to put back. */
static void
savevars(void)
{
	size_t i;

	for (i = 0; i < nelem(vars); i++) {
		if (saved[i][0] == NULL) {
			saved[i][0] = malloc(vars[i].n);
			saved[i][1] = malloc(vars[i].cn);
			if (saved[i][0] == NULL || saved[i][1] == NULL) {
				fail("out of memory");
				exit(2);
			}
		}
		memcpy(saved[i][0], theirs(&vars[i]), vars[i].n);
		memcpy(saved[i][1], vars[i].ours, vars[i].cn);
	}
}

/* The variables put back as savevars found them. */
static void
restorevars(void)
{
	size_t i;

	for (i = 0; i < nelem(vars); i++) {
		memcpy(theirs(&vars[i]), saved[i][0], vars[i].n);
		memcpy(vars[i].ours, saved[i][1], vars[i].cn);
	}
}

/* whether the image's routine a and ours c pair, as the pairs found so far have them */
static int
paired(uintptr_t a, uintptr_t c)
{
	int i;

	for (i = 0; i < ncodes; i++) {
		if (codes[i][0] == a || codes[i][1] == c)
			return codes[i][0] == a && codes[i][1] == c;
	}
	if (ncodes == nelem(codes))
		return 0;
	codes[ncodes][0] = a;
	codes[ncodes][1] = c;
	ncodes++;
	return 1;
}

/*
 * Whether the variables agree, the image's and ours: those alike on
 * every host digested, and where the image runs the pointers byte for
 * byte, the routines paired.
 */
static int
samevars(char *what)
{
	uintptr_t c;
	uint32_t a, ka, kc;
	void *p;
	size_t i, k;
	int ok;

	ok = 1;
	for (i = 0; i < nelem(vars); i++) {
		switch (vars[i].kind) {
		case Value:
			if (!cmp(theirs(&vars[i]), vars[i].ours, vars[i].n)) {
				fail("%s: %s differs from the image's", what, vars[i].name);
				ok = 0;
			}
			break;
		case Pointer:
			if (!replaying && memcmp(theirs(&vars[i]), vars[i].ours, vars[i].n) != 0) {
				fail("%s: %s differs from the image's", what, vars[i].name);
				ok = 0;
			}
			break;
		case Code:
			if (replaying)
				break;
			for (k = 0; k < vars[i].n/4; k++) {
				memcpy(&a, theirs(&vars[i]) + 4*k, 4);
				memcpy(&c, (uint8_t*)vars[i].ours + k*sizeof c, sizeof c);
				if (!paired(a, c)) {
					fail("%s: %s[%d] is not the image's routine", what, vars[i].name, (int)k);
					ok = 0;
				}
			}
			break;
		case Driver:
			memcpy(&a, theirs(&vars[i]), 4);
			memcpy(&p, vars[i].ours, sizeof p);
			ka = a == 0 ? 0 : a == 0xffffffff ? 1 : 2;
			kc = p == NULL ? 0 : p == (void*)(intptr_t)-1 ? 1 : 2;
			if (!cmp(&ka, &kc, sizeof kc) || (!replaying && kc == 2 && (a != mdig || p != mours))) {
				fail("%s: %s differs from the image's", what, vars[i].name);
				ok = 0;
			}
			break;
		}
	}
	return ok;
}

/* Whether the arenas agree, where the image runs, the first byte apart reported. */
static int
samearena(char *what)
{
	U32 n, i;

	if (replaying)
		return 1;
	n = hwm[0] > hwm[1] ? hwm[0] : hwm[1];
	if (memcmp(arenas[0], arenas[1], n) == 0)
		return 1;
	for (i = 0; i < n && arenas[0][i] == arenas[1][i]; i++)
		;
	fail("%s: the arenas differ at %#x: %02x, the image's %02x", what, i, arenas[1][i], arenas[0][i]);
	return 0;
}

/* the variables' data, the image's and ours, and L8bf90, which leaves the registers be */
static void
data(void)
{
	Regs r, in;

	samevars("smkdata");
	regsinit(&r);
	in = r;
	regcall(isym("L8bf90"), &r);
	L8bf90();
	regsame("L8bf90", &r, &in, REAX|REBX|RECX|REDX|RESI|REDI|REBP);
}

/* the bits of a mono block's map, each pattern's rows on each pair of colours */
static void
rows(void)
{
	U32 n, c, a0, a1;
	Regs r, in;
	uintptr_t fn;
	uint32_t f;
	int bad;

	for (n = 0; n < 256; n++) {
		fn = 0;
		if (!replaying) {
			memcpy(&f, (uint8_t*)isym("Ld0b00") + 4*n, 4);
			fn = f;
		}
		bad = 0;
		for (c = 0; c < 65536 && !bad; c++) {
			regsinit(&r);
			r.edx = c<<16 | c;
			in = r;
			regcall(fn, &r);
			monorows(n, c, &a0, &a1);
			if (!same(&r.eax, &a0, sizeof a0) || !same(&r.ebx, &a1, sizeof a1)) {
				fail("Ld0b00[%#x] on colours %#x: rows %08x %08x, want %08x %08x",
					n, c, a0, a1, r.eax, r.ebx);
				bad = 1;
			}
			if (!regsame("Ld0b00's routine", &r, &in, RECX|REDX|RESI|REDI|REBP))
				bad = 1;
		}
	}
}

enum
{
	Nrect = 1<<16,	/* the rectangles a test of La4340 takes at most */
	Nslack = 64,	/* the bytes after a random frame's map, which La4340 reads past it */
};

/* a call of La4340: what it returns, its rectangle and the descriptor's state after */
typedef struct Rcall Rcall;
struct Rcall
{
	U32	ret;
	S32	rect[4];
	U32	st[9];
};

static Rcall	*rcalls[2];

/*
 * The calls of La4340 on side s's descriptor d to its end and one past
 * it, n at most, into rcalls[s]: their number
 */
static int
rectcalls(int s, Smkdesc *d, int n)
{
	Rcall *c;
	uint32_t a[2];
	int k, last;

	if (rcalls[s] == NULL && (rcalls[s] = malloc(Nrect * sizeof rcalls[s][0])) == NULL) {
		fail("out of memory");
		exit(2);
	}
	side(s);
	last = n;
	for (k = 0; k < last; k++) {
		c = &rcalls[s][k];
		memset(c->rect, 0x55, sizeof c->rect);
		if (s == 0) {
			a[0] = a32(d);
			a[1] = a32(c->rect);
			c->ret = asmc("La4340", 2, a);
		} else
			c->ret = La4340(d, c->rect);
		c->st[0] = d->done;
		c->st[1] = d->split;
		c->st[2] = d->started;
		c->st[3] = d->unused1;
		c->st[4] = d->width;
		c->st[5] = d->height;
		c->st[6] = d->x;
		c->st[7] = d->y;
		c->st[8] = d->at != NULL ? (U32)(d->at - d->map) : 0xffffffff;
		/* ours at its end: one call more, which finds done set */
		if (s == 1 && c->ret == 0 && last == n && k + 2 <= n)
			last = k + 2;
	}
	return last;
}

/*
 * The rectangles of a frame's map, La4340's, on both sides to their
 * end, d the descriptors, 0 at the first apart.
 */
static int
rects(Smkdesc **d, char *what)
{
	Rcall *a, *c;
	int n, k;

	n = rectcalls(1, d[1], Nrect);
	if (n == Nrect && rcalls[1][n-1].ret != 0) {
		fail("%s: La4340 does not end", what);
		return 0;
	}
	if (!replaying)
		rectcalls(0, d[0], n);
	for (k = 0; k < n; k++) {
		a = &rcalls[replaying ? 1 : 0][k];
		c = &rcalls[1][k];
		if (!same(&a->ret, &c->ret, sizeof c->ret) || !same(a->rect, c->rect, sizeof c->rect)) {
			fail("%s: La4340, rectangle %d: %u (%d %d %d %d), want %u (%d %d %d %d)", what, k,
				c->ret, c->rect[0], c->rect[1], c->rect[2], c->rect[3],
				a->ret, a->rect[0], a->rect[1], a->rect[2], a->rect[3]);
			return 0;
		}
		if (!same(a->st, c->st, sizeof c->st)) {
			fail("%s: La4340, rectangle %d: the descriptor's state differs", what, k);
			return 0;
		}
	}
	return 1;
}

/* the rectangles of random maps */
static void
rectangles(void)
{
	Smkdesc *d[2];
	U8 *map;
	U32 w, h, n, size, i, dense, run;
	int t, s;

	arenafill();
	map = NULL;
	for (t = 0; t < 4000; t++) {
		arenareset();
		w = (U32)rndin(1, 1280);
		h = (U32)rndin(1, 1024);
		if (t % 4 == 0) {
			w &= ~63u;
			w += 64;
			h &= ~3u;
			h += 4;
		}
		size = La4320(w, h) + (U32)offsetof(Smkdesc, done);
		n = size - (U32)offsetof(Smkdesc, map) + Nslack;
		free(map);
		map = malloc(n);
		if (map == NULL) {
			fail("out of memory");
			return;
		}
		dense = rnd() % 5;
		run = 0;
		for (i = 0; i < n - Nslack; i++) {
			if (run == 0)
				run = rnd() % 64 + 1;
			map[i] = (U8)(dense == 0 ? rnd() & 1 : dense == 4 ? 1 : run > 32 - 8*dense ? 1 : 0);
			run--;
		}
		rndbytes(map + n - Nslack, Nslack);
		for (s = 0; s < 2; s++) {
			if (s == 0 && replaying)
				continue;
			side(s);
			d[s] = radmalloc(size + Nslack);
			if (d[s] == NULL) {
				fail("smkrects: no memory");
				return;
			}
			memset(d[s], 0, offsetof(Smkdesc, map));
			d[s]->width = w;
			d[s]->height = h;
			memcpy(d[s]->map, map, n);
		}
		if (replaying)
			d[0] = d[1];
		if (!rects(d, "smkrects") || !samearena("smkrects"))
			break;
	}
	free(map);
}

/* bits written from the lowest of each byte up, as the routines read them */
typedef struct Wbits Wbits;
struct Wbits
{
	U8	*p;
	U32	n;	/* the bits written */
	U32	cap;	/* the bytes at p */
};

static void
putbits(Wbits *w, U32 v, int n)
{
	int i;

	for (i = 0; i < n; i++, w->n++) {
		if (w->n/8 >= w->cap)
			return;
		if (v>>i & 1)
			w->p[w->n/8] |= 1 << (w->n % 8);
	}
}

/* a small tree of random bytes for La0600, nleaf leaves, the leaves' bytes and their codes in leaf, code and len */
typedef struct Tree Tree;
struct Tree
{
	int	nleaf;
	U8	leaf[256];
	U32	code[256];
	int	len[256];
};

/* a subtree of n leaves written from leaf k, its path p of l bits */
static void
puttree(Wbits *w, Tree *t, int n, int *k, U32 p, int l)
{
	int left;

	if (n == 1 || l >= 30) {
		putbits(w, 0, 1);
		t->leaf[*k] = (U8)rnd();
		putbits(w, t->leaf[*k], 8);
		t->code[*k] = p;
		t->len[*k] = l;
		(*k)++;
		return;
	}
	putbits(w, 1, 1);
	left = 1 + (int)(rnd() % (U32)(n - 1));
	puttree(w, t, left, k, p, l + 1);
	puttree(w, t, n - left, k, p | 1u<<l, l + 1);
}

/* a random small tree written, the bit before it and the 0 after its root */
static void
smalltree(Wbits *w, Tree *t)
{
	U32 n;
	int k;

	putbits(w, rnd() & 1, 1);
	n = rnd() % 2 ? 16 : 256;
	t->nleaf = 1 + (int)(rnd() % n);
	k = 0;
	puttree(w, t, t->nleaf, &k, 0, 0);
	t->nleaf = k;
	putbits(w, 0, 1);
}

/* a byte of t written, its leaf at random */
static void
putleaf(Wbits *w, Tree *t)
{
	int k;

	k = (int)(rnd() % (U32)t->nleaf);
	putbits(w, t->code[k], t->len[k]);
}

/* The rings of both sides, digested, 0 when they differ. */
static int
samering(U8 **ring, U32 size, char *what)
{
	if (!same(view(0, ring[0]), view(1, ring[1]), size)) {
		fail("%s: the sound differs", what);
		return 0;
	}
	return 1;
}

/*
 * La3af0 on both sides: n bytes of sound from src into the ring of
 * size bytes at its w-th, work its trees', the inputs alike in both
 * arenas
 */
static int
sound(U8 **src, U8 **work, U8 **ring, U32 size, U32 w, U32 n, char *what)
{
	uint32_t a[6];
	int s;

	for (s = 0; s < 2; s++) {
		if (s == 0 && replaying)
			continue;
		side(s);
		a[0] = a32(src[s]);
		a[1] = n;
		a[2] = a32(work[s]);
		a[3] = a32(ring[s]);
		a[4] = a32(ring[s] + size);
		a[5] = a32(ring[s] + w);
		if (s == 0)
			asmc("La3af0", 6, a);
		else
			La3af0(src[s], n, work[s], ring[s], ring[s] + size, ring[s] + w);
	}
	return samering(ring, size, what) && samevars(what) && samearena(what);
}

/* the sound of each form, coded at random and as random bits */
static void
sounds(void)
{
	U8 *src[2], *work[2], *ring[2], *bits, old[0x4000];
	Tree tr[4];
	Wbits wb;
	U32 size, w, n, ss, k, nsample, cap;
	int t, stereo, b16, ntree, i, s;
	char what[64];

	savevars();
	arenafill();
	cap = 0x10000;
	bits = malloc(cap + Nbits);
	if (bits == NULL) {
		fail("out of memory");
		return;
	}
	for (t = 0; t < 3000; t++) {
		arenareset();
		stereo = rnd() & 1;
		b16 = rnd() & 1;
		ss = 1u << (stereo + b16);
		ntree = 1 << (stereo + b16);
		size = 0x1000 * (U32)rndin(1, 4);
		w = ss * (rnd() % (size / ss));
		nsample = rnd() % (size / ss) + 1;
		if (t % 16 == 0)
			nsample = size / ss;
		else if (t % 64 == 3)
			nsample = 1;
		n = nsample * ss;
		/* the samples turned about the ring, their end 1 byte past its start */
		if (t % 64 == 5 && ss == 1 && n >= 2)
			w = size + 1 - n;
		/*
		 * the ring's size and the samples' start off the samples' size,
		 * the samples turning about where they meet the ring's end, at
		 * times ending there
		 */
		if (t % 8 == 6 && ss > 1) {
			size -= 1 + rnd() % (ss - 1);
			w = rnd() % (size - ss + 1);
			if ((size - w) % ss != 0)
				nsample = rnd() % ((size - w) / ss) + 1;
			else if (rnd() % 2)
				nsample = (size - w) / ss;
			else
				nsample = rnd() % (size / ss) + 1;
			n = nsample * ss;
		}
		memset(bits, 0, cap + Nbits);
		wb.p = bits;
		wb.n = 0;
		wb.cap = cap;
		putbits(&wb, t % 64 == 1 ? 0 : 1, 1);
		putbits(&wb, stereo, 1);
		putbits(&wb, b16, 1);
		for (i = 0; i < ntree; i++)
			smalltree(&wb, &tr[i]);
		for (i = 0; i < (int)ss; i++)
			putbits(&wb, rnd(), 8);
		for (k = 1; k < nsample; k++)
			for (i = 0; i < ntree; i++)
				putleaf(&wb, &tr[i]);
		rndbytes(old, size);
		for (s = 0; s < 2; s++) {
			if (s == 0 && replaying)
				continue;
			side(s);
			src[s] = radmalloc(cap + Nbits);
			work[s] = radmalloc(0x2000);
			ring[s] = radmalloc(size);
			if (src[s] == NULL || work[s] == NULL || ring[s] == NULL) {
				fail("smksound: no memory");
				goto out;
			}
			memcpy(src[s], bits, cap + Nbits);
			memcpy(ring[s], old, size);
		}
		if (replaying) {
			src[0] = src[1];
			work[0] = work[1];
			ring[0] = ring[1];
		}
		snprintf(what, sizeof what, "smksound: case %d, %s %d bits", t, stereo ? "stereo" : "mono", b16 ? 16 : 8);
		if (!sound(src, work, ring, size, w, n, what))
			break;
	}
out:
	free(bits);
	restorevars();
}

/* a movie of VIDEO.HQR: its file's bytes and the header's numbers */
typedef struct Movie Movie;
struct Movie
{
	U8	*b;		/* the Smacker file */
	U32	n;
	U32	w, h, frames, type;
	U32	trees[5];	/* the bits' bytes, then MMap's, MClr's, Full's and Type's nodes' */
	U32	track[7];
	U32	*sizes;		/* each frame's */
	U8	*types;
	U8	*first;		/* the first frame */
};

static U32
get32(U8 *p)
{
	return p[0] | p[1]<<8 | p[2]<<16 | (U32)p[3]<<24;
}

static int	parsemovie(Movie*);

/* the HQR file of the movies, its entries' offsets */
static FILE	*hqrfile;
static U32	*hqroffs;
static U32	nhqr;

/* VIDEO.HQR opened and its entries counted: 0 on error */
static int
openhqr(void)
{
	char path[1024];
	U8 b[4];
	U32 i;

	if (hqrfile != NULL)
		return 1;
	snprintf(path, sizeof path, "%s/VIDEO/VIDEO.HQR", gamedir);
	hqrfile = fopen(path, "rb");
	if (hqrfile == NULL || fread(b, 1, 4, hqrfile) != 4) {
		fail("cannot read %s", path);
		return 0;
	}
	nhqr = get32(b) / 4;
	hqroffs = malloc(nhqr * sizeof hqroffs[0]);
	if (hqroffs == NULL) {
		fail("out of memory");
		return 0;
	}
	hqroffs[0] = get32(b);
	for (i = 1; i < nhqr; i++) {
		if (fread(b, 1, 4, hqrfile) != 4) {
			fail("cannot read %s", path);
			return 0;
		}
		hqroffs[i] = get32(b);
	}
	return 1;
}

/*
 * Entry i of VIDEO.HQR, as lib386/system/hqfile.c's HQF_Init reads it
 * for PlayAcf: the bytes from after its header, as many as it says, and
 * the header's numbers where they are a movie's: 0 when the entry is
 * empty or compressed, or on error
 */
static int
readmovie(U32 i, Movie *m)
{
	U8 head[10];

	memset(m, 0, sizeof *m);
	if (i >= nhqr || hqroffs[i] == 0)
		return 0;
	if (fseek(hqrfile, hqroffs[i], SEEK_SET) != 0 || fread(head, 1, 10, hqrfile) != 10)
		return 0;
	m->n = get32(head);
	if ((head[8] | head[9]<<8) != 0)
		return 0;
	m->b = malloc(m->n + 64);
	if (m->b == NULL) {
		fail("out of memory");
		return 0;
	}
	memset(m->b + m->n, 0, 64);
	if (fread(m->b, 1, m->n, hqrfile) != m->n) {
		free(m->b);
		m->b = NULL;
		return 0;
	}
	return parsemovie(m);
}

/* the header's numbers of the movie of m's bytes, where they are a movie's: 0 when memory runs out */
static int
parsemovie(Movie *m)
{
	U32 k, off;

	if (m->n < 104 || memcmp(m->b, "SMK2", 4) != 0)
		return 1;
	m->w = get32(m->b + 4);
	m->h = get32(m->b + 8);
	m->frames = get32(m->b + 12);
	m->type = get32(m->b + 20);
	for (k = 0; k < 5; k++)
		m->trees[k] = get32(m->b + 0x34 + 4*k);
	for (k = 0; k < 7; k++)
		m->track[k] = get32(m->b + 0x48 + 4*k);
	off = 104;
	m->sizes = malloc(m->frames * sizeof m->sizes[0]);
	if (m->sizes == NULL)
		return 0;
	for (k = 0; k < m->frames; k++, off += 4)
		m->sizes[k] = get32(m->b + off);
	m->types = m->b + off;
	off += m->frames;
	m->first = m->b + off + m->trees[0];
	return 1;
}

static void
freemovie(Movie *m)
{
	free(m->b);
	free(m->sizes);
}

/* the parts of a frame at f of type t: the video's bytes and, for each track, its sound's */
static U8*
video(U8 *f, U8 t, U8 **snd)
{
	int k;

	if (t & 1)
		f += 4 * f[0];
	for (k = 0; k < 7; k++) {
		snd[k] = NULL;
		if (t & 2<<k) {
			snd[k] = f;
			f += get32(f);
		}
	}
	return f;
}

/*
 * A descriptor as SmackToBuffer lays it out, for frames of w by h
 * pixels written into buf, pitch bytes a row, from left and top: twice
 * each row (doubled) or each other row (interlaced), upside down when
 * flip is set from the destheight-th row
 */
static void
setdesc(Smkdesc *d, U32 w, U32 h, int doubled, int interlaced, U8 *buf, U32 left, U32 top, U32 pitch, U32 destheight, int flip)
{
	U32 rows, row, hh;
	S32 p, block;

	memset(d, 0, offsetof(Smkdesc, map));
	rows = 3;
	p = (S32)pitch;
	hh = h;
	if (interlaced)
		p *= 2;
	else if (doubled)
		rows = 7;
	d->mode = 1;
	d->doubled = doubled && !interlaced;
	row = flip ? destheight - top - 1 : top;
	d->dst = buf + left + pitch*row;
	d->bw = w >> 2;
	d->bh = hh >> 2;
	block = (S32)rows * p;
	if (flip) {
		d->back = -(block + 4);
		d->solidback = -block;
		d->pitch = -p;
		d->rowstep = -((S32)(rows + 2)*p - (p - (S32)w));
	} else {
		d->back = block - 4;
		d->solidback = block;
		d->pitch = p;
		d->rowstep = block + p - (S32)w;
	}
	d->width = w;
	d->height = hh;
}

/* the frame's pixels, n bytes at each side's buf, the frame's number k */
static int
sameframe(U8 **buf, U32 n, char *what, U32 k)
{
	U8 *a, *c;
	U32 i;

	a = view(0, buf[0]);
	c = view(1, buf[1]);
	if (cmp(a, c, n))
		return 1;
	for (i = 0; i < n && a[i] == c[i]; i++)
		;
	fail("%s, frame %u: pixel %u is %#x, want %#x", what, k, i, c[i], a[i]);
	return 0;
}

/* the map and the numbers of each side's descriptor, through same */
static int
samedesc(Smkdesc **dd, U32 nmap, char *what, U32 k)
{
	Smkdesc *d[2];
	S32 st[2][10];
	int s;

	d[0] = view(0, dd[0]);
	d[1] = view(1, dd[1]);
	for (s = 0; s < 2; s++) {
		st[s][0] = d[s]->mode | d[s]->doubled<<8 | d[s]->unused<<16;
		st[s][1] = (S32)d[s]->bw;
		st[s][2] = (S32)d[s]->bh;
		st[s][3] = d[s]->back;
		st[s][4] = d[s]->solidback;
		st[s][5] = d[s]->pitch;
		st[s][6] = d[s]->rowstep;
		st[s][7] = (S32)(d[s]->done | d[s]->split<<8 | d[s]->started<<16 | d[s]->unused1<<24);
		st[s][8] = (S32)d[s]->x;
		st[s][9] = (S32)d[s]->y;
	}
	if (!same(st[0], st[1], sizeof st[1]) || !same(d[0]->map, d[1]->map, nmap)) {
		fail("%s, frame %u: the descriptor differs", what, k);
		return 0;
	}
	return 1;
}

/* the trees' numbers both sides compute alike on every host: the escape codes and the sizes */
static int
sametrees(Smktables **t, char *what)
{
	Smktables *a, *c;

	a = view(0, t[0]);
	c = view(1, t[1]);
	if (!same(a->size, c->size, sizeof c->size)) {
		fail("%s: the trees' sizes differ", what);
		return 0;
	}
	return samevars(what) && samearena(what);
}

/*
 * A movie's video on both sides, as smkvideo's comment says, mode
 * picked at random, 0 at the first difference
 */
static int
movievideo(Movie *m, U32 index)
{
	Smktables *t[2];
	Smkdesc *d[2];
	U8 *work[2], *buf[2], *f[2], *snd[7], *v, *frame, *junk, remap[256];
	U32 nbuf, ndesc, nmap, nwork, k, pitch, left, top, destheight, h2, maxsize, off;
	uint32_t a[6];
	int s, doubled, interlaced, flip, mode;
	char what[64];

	mode = (int)(rnd() % 8);
	doubled = mode == 1 || mode == 5;
	interlaced = mode == 2 || mode == 6;
	flip = mode >= 4;
	snprintf(what, sizeof what, "smkvideo: movie %u, mode %d", index, mode);
	h2 = doubled || interlaced ? 2*m->h : m->h;
	pitch = m->w + (U32)rndin(0, 64);
	left = pitch - m->w > 0 ? rnd() % (pitch - m->w + 1) : 0;
	top = rnd() % 16;
	destheight = top + h2 + rnd() % 16;
	nbuf = pitch * destheight;
	ndesc = La4320(m->w, m->h) + (U32)offsetof(Smkdesc, done);
	nmap = ndesc - (U32)offsetof(Smkdesc, map);
	nwork = (m->trees[0] + 0x1003) & ~3u;
	if (nwork < 0x2000)
		nwork = 0x2000;
	maxsize = 0;
	for (k = 0; k < m->frames; k++)
		if (m->sizes[k] > maxsize)
			maxsize = m->sizes[k];
	junk = malloc(nmap);
	if (junk == NULL) {
		fail("out of memory");
		return 0;
	}
	if (rnd() % 2)
		rndbytes(junk, nmap);
	else
		memset(junk, 0, nmap);
	arenareset();
	for (s = 1; s >= 0; s--) {
		if (s == 0 && replaying)
			break;
		side(s);
		t[s] = radmalloc(La0a90() + m->trees[1] + m->trees[2] + m->trees[3] + m->trees[4]);
		work[s] = radmalloc(nwork);
		d[s] = radmalloc(ndesc);
		buf[s] = radmalloc(nbuf);
		f[s] = radmalloc(maxsize + 64);
		if (t[s] == NULL || work[s] == NULL || d[s] == NULL || buf[s] == NULL || f[s] == NULL) {
			fail("%s: no memory", what);
			free(junk);
			return 0;
		}
		memcpy(work[s] + 0x1000, m->first - m->trees[0], m->trees[0]);
		memset(d[s], 0, ndesc);
		memset(buf[s], 0, nbuf);
		setdesc(d[s], m->w, m->h, doubled, interlaced, buf[s], left, top, pitch, destheight, flip);
		memcpy(d[s]->map, junk, nmap);
		if (s == 0) {
			a[0] = a32(work[s]);
			a[1] = a32(t[s]);
			a[2] = m->trees[1];
			a[3] = m->trees[2];
			a[4] = m->trees[3];
			a[5] = m->trees[4];
			asmc("La0aa0", 6, a);
		} else
			La0aa0(work[s], t[s], m->trees[1], m->trees[2], m->trees[3], m->trees[4]);
	}
	free(junk);
	if (replaying) {
		t[0] = t[1];
		d[0] = d[1];
		buf[0] = buf[1];
		f[0] = f[1];
	}
	if (!sametrees(t, what))
		return 0;
	frame = m->first;
	for (k = 0; k < m->frames; k++, frame += m->sizes[k-1]) {
		v = video(frame, m->types[k], snd);
		off = (U32)(v - frame);
		if (k == 1 && index % 3 == 0) {
			for (s = 0; s < 256; s++)
				remap[s] = (U8)rnd();
			for (s = 1; s >= 0; s--) {
				if (s == 0 && replaying)
					break;
				side(s);
				if (s == 0) {
					a[0] = a32(t[s]);
					a[1] = a32(remap);
					asmc("La4460", 2, a);
				} else
					La4460(t[s], remap);
			}
			if (!samevars(what) || !samearena(what))
				return 0;
		}
		for (s = 1; s >= 0; s--) {
			if (s == 0 && replaying)
				break;
			side(s);
			memcpy(f[s], frame, m->sizes[k]);
			memset(f[s] + m->sizes[k], 0, 64);
			if (s == 0) {
				a[0] = a32(f[s] + off);
				a[1] = a32(t[s]);
				a[2] = a32(d[s]);
				asmc("La3720", 3, a);
			} else
				La3720(f[s] + off, t[s], d[s]);
		}
		if (!sameframe(buf, nbuf, what, k) || !samedesc(d, nmap, what, k)
		|| !samevars(what) || !samearena(what))
			return 0;
		if (!rects(d, what))
			return 0;
	}
	return 1;
}

/* each movie's video, decoded alone */
static void
videos(void)
{
	Movie m;
	U32 i;

	if (!openhqr())
		return;
	savevars();
	arenafill();
	for (i = 0; i < nhqr; i++) {
		if (!readmovie(i, &m))
			continue;
		if (m.b != NULL && m.sizes != NULL && !movievideo(&m, i)) {
			freemovie(&m);
			break;
		}
		freemovie(&m);
	}
	restorevars();
}

enum
{
	Ntrees = 1000,	/* the cases smktrees reads */
	Nbig = 600,	/* the leaves of its big trees at most */
	Ncode = 0x8000,	/* the bytes of their bits at most */
	Nstream = 0x40000,	/* those of a case's four trees, a giant one among them */
	Nframe = 0x10000,	/* those of its frames' */
	Nhuge = 0x80000,	/* those of its frames past 65536 blocks */
	Npast = 0x200000,	/* the zeros after a frame, which one past 65536 blocks reads on into */
	Nover = 128,	/* the bytes past a frame's map its last run marks, 2048 blocks at most past the frame's */
};

/*
 * A big tree's subtree of n leaves written for La06a0, its leaves'
 * values from leaves of the small trees lo and hi, into v from its k-th
 * on, d its depth
 */
static void
putbig(Wbits *w, Tree *lo, Tree *hi, U16 *v, int n, int *k, int d)
{
	int left, a, b;

	if (n == 1 || d >= 40) {
		putbits(w, 0, 1);
		a = (int)(rnd() % (U32)lo->nleaf);
		b = (int)(rnd() % (U32)hi->nleaf);
		putbits(w, lo->code[a], lo->len[a]);
		putbits(w, hi->code[b], hi->len[b]);
		v[(*k)++] = (U16)(hi->leaf[b]<<8 | lo->leaf[a]);
		return;
	}
	putbits(w, 1, 1);
	left = 1 + (int)(rnd() % (U32)(n - 1));
	putbig(w, lo, hi, v, left, k, d + 1);
	putbig(w, lo, hi, v, n - left, k, d + 1);
}

/* the n bits at src written to w */
static void
copybits(Wbits *w, U8 *src, U32 n)
{
	U32 i;

	for (i = 0; i < n; i++)
		putbits(w, src[i/8] >> i%8 & 1, 1);
}

/*
 * A big tree's bits into w, its nodes' bytes into *size, 0 to 15 past
 * its words: absent, of one leaf or of 2 to Nbig, its small trees of 1
 * to 16 or 256 leaves read anew or, where have says the last ones
 * stand, kept, its escape codes among its leaves' values or apart from
 * them. Whether it is there.
 */
static int
bigtree(Wbits *w, U32 *size, Tree *small, int *have)
{
	static U8 code[Ncode];
	static U16 val[Nbig];
	Wbits t;
	U32 r, n;
	int j, k, nl;

	r = rnd();
	if (r % 8 == 0) {
		putbits(w, 0, 1);
		*size = 4*(1 + r/8 % 4);
		return 0;
	}
	putbits(w, 1, 1);
	for (j = 0; j < 2; j++) {
		r = rnd();
		if (*have && r % 4 == 0) {
			putbits(w, 0, 1);
			continue;
		}
		putbits(w, 1, 1);
		n = r/4 % 2 ? 16 : 256;
		small[j].nleaf = 1 + (int)(r/8 % n);
		k = 0;
		puttree(w, &small[j], small[j].nleaf, &k, 0, 0);
		small[j].nleaf = k;
		putbits(w, 0, 1);
	}
	*have = 1;
	memset(code, 0, sizeof code);
	t.p = code;
	t.n = 0;
	t.cap = sizeof code;
	r = rnd();
	nl = r % 4 == 0 ? 1 : 2 + (int)(r/4 % (Nbig - 1));
	k = 0;
	putbig(&t, &small[0], &small[1], val, nl, &k, 0);
	nl = k;
	putbits(&t, 0, 1);
	for (j = 0; j < 3; j++) {
		r = rnd();
		if (r % 2)
			r = val[r/2 % (U32)nl];
		else
			r >>= 16;
		putbits(w, r & 0xff, 8);
		putbits(w, r >> 8 & 0xff, 8);
	}
	copybits(w, code, t.n);
	r = rnd();
	*size = 4*(2*(U32)nl - 1 + 3) + r % 16;
	return 1;
}

/* a small tree of the 256 bytes, each its 8 bits' path from the root, d deep at path p, written for La0600 */
static void
putbytes(Wbits *w, Tree *t, int d, U32 p)
{
	if (d == 8) {
		putbits(w, 0, 1);
		putbits(w, p, 8);
		t->leaf[p] = (U8)p;
		t->code[p] = p;
		t->len[p] = 8;
		return;
	}
	putbits(w, 1, 1);
	putbytes(w, t, d + 1, p);
	putbytes(w, t, d + 1, p | 1u<<d);
}

/* a balanced big tree of the n values from v, coded by putbytes's small trees */
static void
putrun(Wbits *w, U32 v, U32 n)
{
	if (n == 1) {
		putbits(w, 0, 1);
		putbits(w, v & 0xff, 8);
		putbits(w, v >> 8 & 0xff, 8);
		return;
	}
	putbits(w, 1, 1);
	putrun(w, v, n/2);
	putrun(w, v + n/2, n - n/2);
}

/*
 * A giant big tree's bits into w, its nodes' bytes into *size: its
 * small trees of the 256 bytes, its leaves the n values from 0, its
 * escape codes 0, which leaves 0 a leaf's value
 */
static void
gianttree(Wbits *w, U32 *size, Tree *small, U32 n)
{
	int j;

	putbits(w, 1, 1);
	for (j = 0; j < 2; j++) {
		putbits(w, 1, 1);
		putbytes(w, &small[j], 0, 0);
		small[j].nleaf = 256;
		putbits(w, 0, 1);
	}
	for (j = 0; j < 6; j++)
		putbits(w, 0, 8);
	putrun(w, 0, n);
	putbits(w, 0, 1);
	*size = 4*(2*n - 1 + 3);
}

/*
 * The bits of four big trees into w, their nodes' bytes into size, as
 * bigtree writes them, the third, Full, giant where giant is its
 * leaves' number: whether every tree is there.
 */
static int
bigtrees(Wbits *w, U32 *size, U32 giant)
{
	Tree small[2];
	int i, have, all;

	have = 0;
	all = 1;
	for (i = 0; i < 4; i++) {
		if (i == 2 && giant != 0) {
			gianttree(w, &size[i], small, giant);
			have = 1;
		} else if (i == 3 && giant != 0 && rnd() % 2) {
			/* Type absent, its nodes a word: after a giant of every value the mark comes from MClr's size */
			putbits(w, 0, 1);
			size[i] = 4;
			all = 0;
		} else if (!bigtree(w, &size[i], small, &have))
			all = 0;
	}
	return all;
}

/*
 * The tables of the trees whose nbits bits are at bits, their nodes'
 * bytes in size, made by La0aa0 on both sides into t: 0 at a difference
 */
static int
tables(U8 *bits, U32 nbits, U32 *size, Smktables **t, char *what)
{
	U8 *work[2];
	U32 nbytes, nwork;
	uint32_t a[6];
	int s;

	nbytes = (nbits + 7)/8;
	nwork = (nbytes + 0x1003) & ~3u;
	if (nwork < 0x2000)
		nwork = 0x2000;
	for (s = 1; s >= 0; s--) {
		if (s == 0 && replaying)
			break;
		side(s);
		t[s] = radmalloc(La0a90() + size[0] + size[1] + size[2] + size[3]);
		work[s] = radmalloc(nwork);
		if (t[s] == NULL || work[s] == NULL) {
			fail("%s: no memory", what);
			return 0;
		}
		memcpy(work[s] + 0x1000, bits, nbytes);
		if (s == 0) {
			a[0] = a32(work[s]);
			a[1] = a32(t[s]);
			a[2] = size[0];
			a[3] = size[1];
			a[4] = size[2];
			a[5] = size[3];
			asmc("La0aa0", 6, a);
		} else
			La0aa0(work[s], t[s], size[0], size[1], size[2], size[3]);
	}
	if (replaying)
		t[0] = t[1];
	return sametrees(t, what);
}

/* La4460 on both sides' tables t through a random remapping: 0 at a difference */
static int
remaps(Smktables **t, char *what)
{
	U8 remap[2][256];
	uint32_t a[2];
	int s, i;

	for (i = 0; i < 256; i++)
		remap[1][i] = (U8)rnd();
	memcpy(remap[0], remap[1], 256);
	for (s = 1; s >= 0; s--) {
		if (s == 0 && replaying)
			break;
		side(s);
		if (s == 0) {
			a[0] = a32(t[s]);
			a[1] = a32(remap[s]);
			asmc("La4460", 2, a);
		} else
			La4460(t[s], remap[s]);
	}
	return samevars(what) && samearena(what);
}

/* Ld0950 cleared on both sides, as the program begins: La3720 sets each routine it calls */
static void
noroutines(void)
{
	size_t i;

	memset(Ld0950, 0, sizeof Ld0950);
	if (replaying)
		return;
	for (i = 0; i < nelem(vars); i++)
		if (strcmp(vars[i].name, "Ld0950") == 0)
			memset(theirs(&vars[i]), 0, vars[i].n);
}

/*
 * La0aa0 on big trees written at random, as bigtrees writes them, Full
 * in a sixteenth of the cases a giant of 65504 to 65536 leaves, so that
 * the scan for the mark ends in the bitmap's last word or past it, then
 * at times La4460, then where all four are there and the mark apart from
 * every leaf's value La3720 on a frame of random bits decoded with them,
 * Ld0950 cleared, into a buffer laid out at random, at times of more
 * than 65536 blocks, at times after a second video's tables, which
 * La3720 then takes its own back from, and La4340 on the frame's map,
 * then at times a second frame into the same descriptor. The descriptor
 * holds Nover bytes more, which the marks past the map's end reach in
 * the arena of every host alike.
 */
static void
trees(void)
{
	Smktables *t[2], *t2[2];
	Smkdesc *d[2];
	U8 *bits, *frame, *buf[2], *f[2];
	U32 size[4], size2[4], ndesc, nmap, nbuf, nframe, w, h, pitch, left, top, destheight, h2, r, giant;
	uint32_t a[3];
	Wbits wb;
	int c, s, k, all, mode, doubled, interlaced, flip;
	char what[64];

	bits = malloc(Nstream + Nbits);
	frame = malloc(Nhuge);
	if (bits == NULL || frame == NULL) {
		fail("out of memory");
		free(bits);
		free(frame);
		return;
	}
	savevars();
	arenafill();
	for (c = 0; c < Ntrees; c++) {
		memset(bits, 0, Nstream + Nbits);
		wb.p = bits;
		wb.n = 0;
		wb.cap = Nstream;
		r = rnd();
		giant = 0;
		if (r % 16 == 0)
			giant = r/16 % 4 == 0 ? 0x10000 : 0x10000 - 1 - r/64 % 32;
		all = bigtrees(&wb, size, giant);
		snprintf(what, sizeof what, "smktrees: case %d", c);
		arenareset();
		if (!tables(bits, wb.n, size, t, what))
			break;
		if (!all || giant == 0x10000)
			continue;
		r = rnd();
		if (r % 4 == 0 && !remaps(t, what))
			break;
		r = rnd();
		if (r % 4 == 0) {
			memset(bits, 0, Nstream + Nbits);
			wb.n = 0;
			bigtrees(&wb, size2, 0);
			if (!tables(bits, wb.n, size2, t2, what))
				break;
		}
		mode = (int)(rnd() % 8);
		doubled = mode == 1 || mode == 5;
		interlaced = mode == 2 || mode == 6;
		flip = mode >= 4;
		r = rnd();
		if (r % 16 == 0) {
			/* past 65536 blocks, the map's count of them past 16 bits */
			w = 1088;
			h = 1024;
			nframe = Nhuge;
		} else {
			w = 4*(U32)rndin(1, 16);
			h = 4*(U32)rndin(1, 16);
			nframe = Nframe;
		}
		h2 = doubled || interlaced ? 2*h : h;
		pitch = w + (U32)rndin(0, 16);
		left = rnd() % (pitch - w + 1);
		top = rnd() % 8;
		destheight = top + h2 + rnd() % 8;
		nbuf = pitch * destheight;
		ndesc = La4320(w, h) + (U32)offsetof(Smkdesc, done);
		nmap = ndesc - (U32)offsetof(Smkdesc, map);
		snprintf(what, sizeof what, "smktrees: case %d, mode %d", c, mode);
		for (s = 1; s >= 0; s--) {
			if (s == 0 && replaying)
				break;
			side(s);
			d[s] = radmalloc(ndesc + Nover);
			buf[s] = radmalloc(nbuf);
			f[s] = radmalloc(nframe + Npast);
			if (d[s] == NULL || buf[s] == NULL || f[s] == NULL) {
				fail("%s: no memory", what);
				goto out;
			}
			memset(d[s], 0, ndesc + Nover);
			memset(buf[s], 0, nbuf);
			memset(f[s] + nframe, 0, Npast);
			setdesc(d[s], w, h, doubled, interlaced, buf[s], left, top, pitch, destheight, flip);
		}
		if (replaying) {
			d[0] = d[1];
			buf[0] = buf[1];
			f[0] = f[1];
		}
		/* the frame, then at times a second into the same descriptor once La4340 has read the first's map */
		r = rnd();
		for (k = 0; k < 1 + (int)(r % 2); k++) {
			if (k == 0)
				noroutines();
			rndbytes(frame, nframe);
			for (s = 1; s >= 0; s--) {
				if (s == 0 && replaying)
					break;
				side(s);
				memcpy(f[s], frame, nframe);
				if (s == 0) {
					a[0] = a32(f[s]);
					a[1] = a32(t[s]);
					a[2] = a32(d[s]);
					asmc("La3720", 3, a);
				} else
					La3720(f[s], t[s], d[s]);
			}
			if (!sameframe(buf, nbuf, what, k) || !samedesc(d, nmap, what, k)
			|| !samevars(what) || !samearena(what) || !rects(d, what))
				goto out;
		}
	}
out:
	restorevars();
	free(bits);
	free(frame);
}

/* smkasm.asm's L8bee0, the timer's start on DOS, which stays in assembly: here a routine that returns */
void
L8bee0(void)
{
}


/*
 * The world outside Smacker the tests give both sides, each its own:
 * the movie's file, which smkasm.asm reads through DOS, the timer and
 * the sound, which smkmss.asm's hooks give through MSS.
 */

enum
{
	Handle = 5,		/* the movie's file's handle, as HQF_File holds one */
	Nlog = 1<<12,		/* the returns a side logs between two checks */
	Nwaits = 100000,	/* the SmackWaits a frame takes at most */
	Nbuf = 1<<18,		/* SmackGetTrackData's buffer */
};

/* the hooks, as a world counts their calls */
enum
{
	Hopen,
	Hread,
	Hseek,
	Hclose,
	Htimer,
	Hsndopen,
	Hsndreset,
	Hsndcheck,
	Hsndvolume,
	Hsndservice,
	Hsndpos,
	Hsndclose,
	Htstart,
	Htstop,
	Nhook,
};

/* the movie's file: its bytes from the offset fbase, the movie's in VIDEO.HQR or the movie alone opened by name */
static U8	*fdata;
static U32	fbase;
static U32	fsize;
static char	fname[] = "ASCENCE.SMK";

typedef struct World World;

/* a side's world outside its arena */
struct World
{
	U32	pos;		/* the file's position */
	U32	open;		/* the file's opens less its closes */
	U32	clock;		/* the timer's milliseconds */
	U32	calls[Nhook];	/* each hook's calls */
	U32	played[7];	/* each track's position */
	U32	vol[7];		/* the volume and pan last set */
	U32	pan[7];
	U32	refuse;		/* the sound refuses every track */
	U32	drain;		/* the sound plays a 32nd of a second a service (0), a 1024th (1), or all, behind when it runs out (2) */
	U32	nlog;
	U32	log[Nlog];	/* what the calls returned since the last check */
	Smktrack	*track[7];	/* the tracks the sound plays */
};

static World	worlds[2];

/* v logged by the side running */
static void
logret(U32 v)
{
	World *w;

	w = &worlds[running];
	if (w->nlog < Nlog)
		w->log[w->nlog] = v;
	w->nlog++;
}

/*
 * smkasm.asm's routines on DOS's files, which stay in assembly, here
 * on the movie's: open by name, read, seek from the start or from the
 * position, close.
 */
S32
L8c000(const char *name, U32 mode)
{
	World *w;

	w = &worlds[running];
	w->calls[Hopen]++;
	logret(mode);
	if (strcmp(name, fname) != 0)
		return -1;
	w->pos = fbase;
	w->open++;
	return Handle;
}

U32
L8c059(S32 h, void *buf, U32 n, U32 *got)
{
	World *w;
	U32 k;

	w = &worlds[running];
	w->calls[Hread]++;
	k = 0;
	if (h == Handle && w->pos >= fbase && w->pos - fbase < fsize) {
		k = fsize - (w->pos - fbase);
		if (k > n)
			k = n;
		memcpy(buf, fdata + (w->pos - fbase), k);
	}
	w->pos += k;
	*got = k;
	return k;
}

U32
L8c0f1(S32 h, U32 off)
{
	World *w;

	(void)h;
	w = &worlds[running];
	w->calls[Hseek]++;
	w->pos = off;
	return w->pos;
}

U32
L8c115(S32 h, U32 off)
{
	World *w;

	(void)h;
	w = &worlds[running];
	w->calls[Hseek]++;
	w->pos += off;
	return w->pos;
}

void
L8c121(S32 h)
{
	World *w;

	(void)h;
	w = &worlds[running];
	w->calls[Hclose]++;
	w->open--;
}

/* the timer's start and end, as L8bee0 and L8bf90 make them on DOS, counted */
static void
tstart(void)
{
	worlds[running].calls[Htstart]++;
}

static void
tstop(void)
{
	worlds[running].calls[Htstop]++;
}

/* the timer, 1 to 8 milliseconds more at each read, as a hash of the reads so far has it */
static U32
timer(void)
{
	World *w;

	w = &worlds[running];
	w->calls[Htimer]++;
	w->clock += 1 + (w->calls[Htimer] * 2654435761u >> 29);
	return w->clock;
}

/* the index of track t among those the sound plays, 7 for none */
static int
sndindex(World *w, Smktrack *t)
{
	int i;

	for (i = 0; i < 7; i++)
		if (w->track[i] == t)
			break;
	return i;
}

/* the sound's hooks, as smkmss.asm's for MSS: a track started, unless the sound refuses */
static U8
sndopen(Smktrack *t, U32 flags)
{
	World *w;
	int i;

	w = &worlds[running];
	w->calls[Hsndopen]++;
	logret(flags);
	if (w->refuse)
		return 0;
	i = sndindex(w, NULL);
	if (i == 7)
		return 0;
	w->track[i] = t;
	w->played[i] = 0;
	return 1;
}

/* a track's position from 0 again */
static void
sndreset(Smktrack *t)
{
	World *w;
	int i;

	w = &worlds[running];
	w->calls[Hsndreset]++;
	i = sndindex(w, t);
	if (i < 7)
		w->played[i] = 0;
}

static U8
sndcheck(Smktrack *t)
{
	(void)t;
	worlds[running].calls[Hsndcheck]++;
	return 1;
}

static void
sndvolume(Smktrack *t, U32 vol, U32 pan)
{
	World *w;
	int i;

	w = &worlds[running];
	w->calls[Hsndvolume]++;
	i = sndindex(w, t);
	if (i < 7) {
		w->vol[i] = vol;
		w->pan[i] = pan;
	}
}

/* each track's sound played, as the world's drain has it, in words as smkmss.asm plays it */
static void
sndservice(void)
{
	World *w;
	Smktrack *t;
	U32 n, k;
	int i;

	w = &worlds[running];
	w->calls[Hsndservice]++;
	for (i = 0; i < 7; i++) {
		t = w->track[i];
		if (t == NULL)
			continue;
		n = w->drain == 0 ? t->persec / 32 : w->drain == 1 ? t->persec / 1024 : t->bytes;
		if (w->drain == 2 && n == 0)
			t->behind = 1;
		if (n > t->bytes)
			n = t->bytes;
		n &= ~3u;
		k = (U32)(t->end - t->out);
		if (n < k)
			t->out += n;
		else
			t->out = t->ring + (n - k);
		t->bytes -= n;
	}
}

/* a track's position, about a 25th of its second more at each read, in bytes as MSS gives it */
static U32
sndpos(Smktrack *t)
{
	World *w;
	int i;

	w = &worlds[running];
	w->calls[Hsndpos]++;
	i = sndindex(w, t);
	if (i == 7)
		return 0;
	w->played[i] += t->persec/25 + w->calls[Hsndpos] % 3;
	return w->played[i];
}

static void
sndclose(Smktrack *t)
{
	World *w;
	int i;

	w = &worlds[running];
	w->calls[Hsndclose]++;
	i = sndindex(w, t);
	if (i < 7)
		w->track[i] = NULL;
}

#ifndef REPLAY
/*
 * The hooks as the image calls them: its routines on DOS's files and
 * on memory, whose entries jump here, C's, but for the file and the
 * buffer's segments, and its pointers', Pascal's, the arguments in
 * their order, popped.
 */
static S32
iopen(const char *name, U32 seg, U32 mode)
{
	(void)seg;
	return L8c000(name, mode);
}

static U32
iread(S32 h, void *buf, U32 seg, U32 n, U32 *got)
{
	(void)seg;
	return L8c059(h, buf, n, got);
}

static void* __attribute__((stdcall))
imalloc(U32 n)
{
	return radmalloc(n);
}

static void __attribute__((stdcall))
ifree(void *p)
{
	radfree(p);
}

static U8 __attribute__((stdcall))
isndopen(U32 flags, Smktrack *t)
{
	return sndopen(t, flags);
}

static void __attribute__((stdcall))
isndreset(Smktrack *t)
{
	sndreset(t);
}

static U8 __attribute__((stdcall))
isndcheck(Smktrack *t)
{
	return sndcheck(t);
}

static void __attribute__((stdcall))
isndvolume(U32 pan, U32 vol, Smktrack *t)
{
	sndvolume(t, vol, pan);
}

static U32 __attribute__((stdcall))
isndpos(Smktrack *t)
{
	return sndpos(t);
}

static void __attribute__((stdcall))
isndclose(Smktrack *t)
{
	sndclose(t);
}

typedef struct Patch Patch;

/* an image's routine a hook stands for, its entry patched to jump to it */
struct Patch
{
	char	*name;
	void	(*hook)(void);
	uint8_t	old[5];
};

static Patch	patches[] = {
	{ "RADMALLOC", (void (*)(void))imalloc, { 0 } },
	{ "RADFREE", (void (*)(void))ifree, { 0 } },
	{ "L8c000", (void (*)(void))iopen, { 0 } },
	{ "L8c059", (void (*)(void))iread, { 0 } },
	{ "L8c0f1", (void (*)(void))L8c0f1, { 0 } },
	{ "L8c115", (void (*)(void))L8c115, { 0 } },
	{ "L8c121", (void (*)(void))L8c121, { 0 } },
};

/* the image's routines patched to their hooks, or put back as they were */
static void
patch(int on)
{
	Patch *p;
	uint8_t *e, j[5];
	uint32_t rel;
	size_t i;

	for (i = 0; i < nelem(patches); i++) {
		p = &patches[i];
		e = (uint8_t*)isym(p->name);
		if (!on) {
			memcpy(e, p->old, 5);
			continue;
		}
		memcpy(p->old, e, 5);
		rel = (uint32_t)(uintptr_t)p->hook - (uint32_t)(uintptr_t)(e + 5);
		j[0] = 0xe9;
		memcpy(j + 1, &rel, 4);
		memcpy(e, j, 5);
	}
}

/* the image's word at the symbol name set to v */
static void
iset(char *name, uint32_t v)
{
	memcpy((uint8_t*)isym(name), &v, 4);
}

/* the image's pointer to a routine name set to the hook h */
static void
ihook(char *name, void (*h)(void))
{
	iset(name, (uint32_t)(uintptr_t)h);
}
#else
static void
patch(int on)
{
	(void)on;
}
#endif

/* each side's hooks set: the timer, and the sound unless sound is 0, its check too with check */
static void
hooks(int sound, int check)
{
	Ld08fc = tstart;
	Ld08f0 = timer;
	L11fc30 = tstop;
	Lcf914 = NULL;
	Lcf918 = NULL;
	Lcf91c = NULL;
	Lcf920 = NULL;
	L11f910 = NULL;
	L11f914 = NULL;
	L11f918 = NULL;
	L11f91c = NULL;
	if (sound) {
		Lcf914 = sndopen;
		Lcf918 = sndreset;
		Lcf920 = sndvolume;
		L11f910 = sndreset;
		L11f914 = sndservice;
		L11f918 = sndpos;
		L11f91c = sndclose;
		if (check)
			Lcf91c = sndcheck;
	}
#ifndef REPLAY
	ihook("Ld08fc", tstart);
	ihook("Ld08f0", (void (*)(void))timer);
	ihook("L11fc30", tstop);
	memset((uint8_t*)isym("Lcf914"), 0, 16);
	memset((uint8_t*)isym("L11f910"), 0, 16);
	if (sound) {
		ihook("Lcf914", (void (*)(void))isndopen);
		ihook("Lcf918", (void (*)(void))isndreset);
		ihook("Lcf920", (void (*)(void))isndvolume);
		ihook("L11f910", (void (*)(void))isndreset);
		ihook("L11f914", (void (*)(void))sndservice);
		ihook("L11f918", (void (*)(void))isndpos);
		ihook("L11f91c", (void (*)(void))isndclose);
		if (check)
			ihook("Lcf91c", (void (*)(void))isndcheck);
	}
#endif
}

/*
 * The image's routine name called as Pascal calls it, its n arguments in
 * their order: EAX, the registers the convention keeps and the stack
 * checked
 */
static uint32_t
asmp(char *name, int n, ...)
{
	va_list ap;
	uint32_t a[8];
	Regs r, in;
	int i;

	va_start(ap, n);
	for (i = 0; i < n; i++)
		a[n-1-i] = va_arg(ap, uint32_t);
	va_end(ap);
	regsinit(&r);
	in = r;
	regcalls(isym(name), &r, n, a);
	if (!replaying && regesp1 != regesp0 + 4*(uint32_t)n)
		fail("%s: ESP %+d", name, (int)(regesp1 - regesp0));
	regsame(name, &r, &in, RESI|REDI|REBP);
	return r.eax;
}

/*
 * Smacker's functions on side s, the image's (0) or ours (1), each as
 * the game calls it.
 */
static Smk*
xopen(int s, const char *name, U32 flags, U32 extra)
{
	if (s == 0)
		return (Smk*)(uintptr_t)asmp("SMACKOPEN", 3, a32(name), flags, extra);
	return (Smk*)SmackOpen(name, flags, extra);
}

static void
xclose(int s, Smk *k)
{
	if (s == 0)
		asmp("SMACKCLOSE", 1, a32(k));
	else
		SmackClose((Smack*)k);
}

static U32
xdoframe(int s, Smk *k)
{
	if (s == 0)
		return asmp("SMACKDOFRAME", 1, a32(k));
	return SmackDoFrame((Smack*)k);
}

static void
xnextframe(int s, Smk *k)
{
	if (s == 0)
		asmp("SMACKNEXTFRAME", 1, a32(k));
	else
		SmackNextFrame((Smack*)k);
}

static U32
xwait(int s, Smk *k)
{
	if (s == 0)
		return asmp("SMACKWAIT", 1, a32(k));
	return SmackWait((Smack*)k);
}

static void
xtobuffer(int s, Smk *k, U32 left, U32 top, U32 pitch, U32 h, U8 *buf, U32 flip)
{
	if (s == 0)
		asmp("SMACKTOBUFFER", 7, a32(k), left, top, pitch, h, a32(buf), flip);
	else
		SmackToBuffer((Smack*)k, left, top, pitch, h, buf, flip);
}

static void
xvolumepan(int s, Smk *k, U32 flags, U32 vol, U32 pan)
{
	if (s == 0)
		asmp("SMACKVOLUMEPAN", 4, a32(k), flags, vol, pan);
	else
		SmackVolumePan((Smack*)k, flags, vol, pan);
}

static U32
xtorect(int s, Smk *k, U32 how)
{
	if (s == 0)
		return asmp("L6c680", 2, a32(k), how);
	return L6c680(k, how);
}

static void
xsummary(int s, Smk *k, Smksum *sum)
{
	if (s == 0)
		asmp("L6d600", 2, a32(k), a32(sum));
	else
		L6d600(k, sum);
}

static U32
xtrackdata(int s, Smk *k, U8 *dst, U32 flags)
{
	if (s == 0)
		return asmp("L6c970", 3, a32(k), a32(dst), flags);
	return L6c970(k, dst, flags);
}

static U32
xintrack(int s, Smk *k, U32 flags)
{
	if (s == 0)
		return asmp("L6c610", 2, a32(k), flags);
	return L6c610(k, flags);
}

static void
xsoundcheck(int s)
{
	if (s == 0)
		asmp("L6c560", 0);
	else
		L6c560();
}

static U32
xonoff(int s, Smk *k, U32 on)
{
	if (s == 0)
		return asmp("L6df10", 2, a32(k), on);
	return L6df10(k, on);
}

static void
xgoto(int s, Smk *k, U32 frame)
{
	if (s == 0)
		asmp("L6c930", 2, a32(k), frame);
	else
		L6c930(k, frame);
}

static void
xremap(int s, Smk *k, U8 *pal, U32 n, U32 type)
{
	if (s == 0)
		asmp("L6caa0", 4, a32(k), a32(pal), n, type);
	else
		L6caa0(k, pal, n, type);
}

static void
xtrans(int s, Smk *k, U8 *trans)
{
	if (s == 0)
		asmp("L6cd30", 2, a32(k), a32(trans));
	else
		L6cd30(k, trans);
}

static void
xframerate(int s, S32 rate)
{
	if (s == 0)
		asmp("L6e150", 1, (uint32_t)rate);
	else
		L6e150(rate);
}

static void
xsimulate(int s, U32 rate)
{
	if (s == 0)
		asmp("L6e170", 1, rate);
	else
		L6e170(rate);
}

static U32
xreadframe(int s, Smk *k)
{
	Regs r, in;

	if (s == 1)
		return L6f2b0(k);
	regsinit(&r);
	r.eax = a32(k);
	in = r;
	regcall(isym("L6f2b0"), &r);
	regsame("L6f2b0", &r, &in, REBX|RECX|REDX|RESI|REDI|REBP);
	return r.eax;
}

typedef struct Conf Conf;

/* how a movie runs */
struct Conf
{
	U32	flags;		/* SmackOpen's */
	U32	extra;		/* its extrabuf */
	U32	named;		/* the file opened by name, 2 by the name of a missing file */
	U32	failat;		/* 1 + the call of radmalloc from the open's start that fails, 0 none */
	U32	failone;	/* that call alone */
	U32	given;		/* the object the caller's */
	U32	sound;		/* 0 none, 1 the hooks, 2 the hooks refusing every track */
	U32	check;		/* Lcf91c set */
	U32	raw;		/* track 0's sound told raw */
	U32	drain;		/* World's */
	U32	cut;		/* the frames of the movie kept, 0 all */
	U32	ring;		/* a ring frame added */
	U32	ytype;		/* SmackerType's bits 1 and 2 set */
	U32	framerate;	/* SmackFrameRate called */
	S32	rate;		/* its rate */
	U32	slow;		/* SmackSimulate's, 0 none */
	U32	left;		/* SmackToBuffer's */
	U32	top;
	U32	pitch;
	U32	height;
	U32	flip;
	S32	rect;		/* SmackToBufferRect's how, -1 none */
	U32	extras;		/* the other functions called between frames */
	U32	volume;
	U32	pan;
	S32	mspf;		/* the header's MSPerFrame, where setmspf says so */
	U32	setmspf;
	U32	hz;		/* the tracks' rate in the header, 0 theirs */
	U32	trackflags;	/* the bits of the tracks' types flipped in the header */
	U32	handle;		/* the handle given -1 */
	U32	noise;		/* flags SmackOpen keeps in OpenFlags, added */
	U32	served;		/* the file's bytes served, 0 all */
};

typedef struct Run Run;

/* a movie's run on both sides: their objects and their memory */
struct Run
{
	Smk	*k[2];
	U8	*buf[2];	/* the frames */
	U8	*track[2];	/* SmackGetTrackData's */
	U8	*given[2];	/* the object when the caller gives it */
	U8	*pal[2];	/* SmackColorRemap's palette */
	U8	*trans[2];	/* SmackColorTrans's */
	Smksum	sum[2];
	U32	mem[2];		/* SmackSummary's HighestMemAmount, which hangs on the host's structures */
	U32	nbuf;
};

enum
{
	Npal = 256*8,	/* SmackColorRemap's palette's bytes */
};

/* the configuration of movie m, the index-th, drawn at random */
static void
drawconf(Conf *c, Movie *m, U32 index)
{
	U32 r;

	memset(c, 0, sizeof *c);
	c->flags = SMACKFILEHANDLE | SMACKTRACK1 | SMACKNEEDVOLUME;
	r = rnd();
	if (index == 16)
		c->flags |= SMACKTRACK2 << r % 3;
	r = rnd();
	c->sound = r % 16 == 0 ? 0 : r % 16 == 1 ? 2 : 1;
	r = rnd();
	if (r % 4 == 0)
		c->flags |= (r/4 % 3 + 1) * 0x100000;
	r = rnd();
	if (r % 8 == 0)
		c->flags |= SMACKNOSKIP;
	r = rnd();
	if (r % 8 == 0)
		c->flags |= SMACKLOADEXTRA;
	r = rnd();
	if (r % 8 == 0) {
		c->flags |= SMACKSIMULATE;
		c->slow = 100000 + r/8 % 500000;
	}
	r = rnd();
	if (r % 8 == 0) {
		c->flags |= SMACKFRAMERATE;
		c->framerate = 1;
		c->rate = r/8 % 4 == 0 ? -(S32)(r/32 % 20000) : (S32)(r/8 % 30) + 1;
	}
	r = rnd();
	if (r % 8 == 0 && m->n < 4<<20)
		c->flags |= SMACKPRELOADALL;
	r = rnd();
	if (r % 8 == 0)
		c->named = r/8 % 8 == 0 ? 2 : 1;
	else if (r % 16 == 1)
		c->given = 1;
	r = rnd();
	if (r % 8 == 0) {
		c->failat = 1 + r/8 % 24;
		c->failone = r/(1u<<20) % 4 == 0;
	}
	if (c->named)
		c->flags &= ~SMACKFILEHANDLE;
	r = rnd();
	c->raw = r % 8 == 0;
	r = rnd();
	c->drain = r % 4 == 0 ? 1 + r/4 % 2 : 0;
	r = rnd();
	if (r % 8 == 0)
		c->cut = 1 + r/8 % 12;
	r = rnd();
	c->ring = r % 8 == 0;
	r = rnd();
	if (r % 8 == 0)
		c->ytype = 2 << r/8 % 2;
	r = rnd();
	c->check = r % 8 == 0;
	r = rnd();
	c->extra = r % 4 == 0 ? r/4 % 0x40000 : SMACKAUTOEXTRA;
	r = rnd();
	c->pitch = m->w;
	if (r % 4 == 0) {
		c->pitch = m->w + r/4 % 65;
		c->left = r/256 % (c->pitch - m->w + 1);
		c->top = r/65536 % 16;
		c->flip = r>>31;
	}
	c->height = c->top + 2*m->h + 4;
	r = rnd();
	c->rect = r % 2 == 0 ? -1 : (S32)(r/2 % 4);
	r = rnd();
	c->extras = r % 4 == 0;
	c->volume = rnd() % 0x20000;
	c->pan = rnd() % 0x20000;
	r = rnd();
	if (r % 4 == 0) {
		c->setmspf = 1;
		c->mspf = r/4 % 3 == 0 ? (S32)(r/16 % 300) : r/4 % 3 == 1 ? -1 - (S32)(r/16 % 30000) : 0;
	}
	r = rnd();
	if (r % 4 == 0)
		c->hz = 1000 + r/4 % 59000;
	r = rnd();
	if (r % 4 == 0)
		c->noise = rnd() & 0xfdc0001f;
	r = rnd();
	if (r % 8 == 0)
		c->served = 1 + r/8;
	r = rnd();
	if (r % 4 == 0)
		c->flags |= (r/4 & 0x3f) * SMACKTRACK2;
	r = rnd();
	if (r % 8 == 0)
		c->trackflags = 0x10u << r/8 % 3;
}

/*
 * The numbers of the video k of side s every host computes alike, into
 * v: the file's header and the frame's, Smacker's numbers and offsets,
 * its tracks' and its descriptor's
 */
static int
smknumbers(int s, Smk *k0, U32 *v)
{
	Smk *k;
	Smktrack *t;
	Smkdesc *d;
	int n, i;

	if (k0 == NULL)
		return 0;
	k = view(s, k0);
	n = (int)(offsetof(Smk, unused) / 4);
	memcpy(v, k, 4*n);
	v[n++] = (U32)k->file;
	v[n++] = k->bufsize;
	v[n++] = k->first;
	v[n++] = k->palframe;
	v[n++] = k->buf != NULL ? (U32)(k->frame - k->buf) : 0xffffffff;
	v[n++] = k->buf != NULL ? (U32)(k->data - k->buf) : 0xffffffff;
	v[n++] = k->buf != NULL ? (U32)(k->video - k->buf) : 0xffffffff;
	for (i = 0; i < 7; i++)
		v[n++] = k->sound[i] != NULL ? (U32)(k->sound[i] - k->data) : 0xffffffff;
	v[n++] = k->rectstate;
	for (i = 0; i < 4; i++)
		v[n++] = (U32)k->rect[i];
	v[n++] = k->late;
	v[n++] = k->due;
	v[n++] = k->frametime;
	v[n++] = k->timer;
	v[n++] = k->syncing;
	v[n++] = k->soundoff;
	v[n++] = k->ahead != NULL ? (U32)(k->aheadend - k->ahead) : 0xffffffff;
	v[n++] = k->ahead != NULL ? (U32)(k->aheadout - k->ahead) : 0xffffffff;
	v[n++] = k->ahead != NULL ? (U32)(k->aheadin - k->ahead) : 0xffffffff;
	v[n++] = k->aheadbytes;
	v[n++] = k->aheadsize;
	v[n++] = k->pos;
	v[n++] = k->bytesread;
	v[n++] = k->readtime;
	v[n++] = k->aheadread;
	v[n++] = k->aheadtime;
	v[n++] = k->aheadmost;
	v[n++] = k->framestart;
	v[n++] = k->decompstart;
	v[n++] = k->blitstart;
	v[n++] = k->started;
	v[n++] = k->opentime;
	v[n++] = k->openread;
	v[n++] = k->done;
	v[n++] = k->skipped;
	v[n++] = k->blittime;
	v[n++] = k->decomptime;
	v[n++] = k->slowest;
	v[n++] = k->slowest2;
	v[n++] = k->slowestnum;
	v[n++] = k->slowest2num;
	v[n++] = k->average;
	v[n++] = k->simulate;
	v[n++] = k->highrate;
	v[n++] = k->highframe;
	for (i = 0; i < 7; i++) {
		if (k->tracks[i] == NULL) {
			v[n++] = 0xffffffff;
			continue;
		}
		t = view(s, k->tracks[i]);
		v[n++] = (U32)(t->end - t->ring);
		v[n++] = (U32)(t->out - t->ring);
		v[n++] = (U32)(t->in - t->ring);
		v[n++] = t->bytes;
		v[n++] = t->persec;
		v[n++] = t->size;
		v[n++] = t->perframe;
		v[n++] = t->played;
		v[n++] = t->base;
		v[n++] = t->due;
		v[n++] = t->total;
		v[n++] = t->overflows;
		v[n++] = t->skips;
		v[n++] = t->largest;
		v[n++] = t->rate;
		v[n++] = t->none;
		v[n++] = t->bits16;
		v[n++] = t->stereo;
		v[n++] = t->behind;
		v[n++] = t->waited;
	}
	if (k->desc != NULL) {
		d = view(s, k->desc);
		v[n++] = d->mode | d->doubled<<8 | (U32)d->unused<<16;
		v[n++] = d->bw;
		v[n++] = d->bh;
		v[n++] = (U32)d->back;
		v[n++] = (U32)d->solidback;
		v[n++] = (U32)d->pitch;
		v[n++] = (U32)d->rowstep;
		v[n++] = d->done | d->split<<8 | d->started<<16 | (U32)d->unused1<<24;
		v[n++] = d->width;
		v[n++] = d->height;
		v[n++] = d->x;
		v[n++] = d->y;
		v[n++] = d->at != NULL ? (U32)(d->at - k->desc->map) : 0xffffffff;
	}
	return n;
}

/* the world of side s in words every host computes alike, into v: their number */
static int
worldnumbers(int s, U32 *v)
{
	World *w;
	int n, i;

	w = &worlds[s];
	n = 0;
	v[n++] = w->pos;
	v[n++] = w->open;
	v[n++] = w->clock;
	v[n++] = w->refuse;
	v[n++] = w->drain;
	for (i = 0; i < Nhook; i++)
		v[n++] = w->calls[i];
	for (i = 0; i < 7; i++) {
		v[n++] = w->played[i];
		v[n++] = w->vol[i];
		v[n++] = w->pan[i];
		v[n++] = w->track[i] != NULL;
	}
	return n;
}

/*
 * Whether both sides of the run agree, k its frame: their calls'
 * returns, their worlds, their videos' numbers, frames, sound and maps,
 * and where the image runs their arenas, their variables and the memory
 * SmackSummary counts. The logs are emptied after.
 */
static int
samerun(Run *run, char *what, U32 k)
{
	static U32 v[2][1024];
	World *w0, *w1;
	Smk *a, *c;
	Smktrack *t0, *t1;
	int n[2], i, s0;

	s0 = replaying ? 1 : 0;
	w0 = &worlds[s0];
	w1 = &worlds[1];
	if (!cmp(&w0->nlog, &w1->nlog, sizeof w1->nlog)
	|| !cmp(w0->log, w1->log, 4*(w1->nlog < Nlog ? w1->nlog : Nlog))) {
		fail("%s, frame %u: the calls return otherwise", what, k);
		return 0;
	}
	w0->nlog = 0;
	w1->nlog = 0;
	n[0] = worldnumbers(s0, v[0]);
	n[1] = worldnumbers(1, v[1]);
	if (!cmp(v[0], v[1], 4*(size_t)n[1])) {
		fail("%s, frame %u: the files, the clocks or the sound differ", what, k);
		return 0;
	}
	n[0] = smknumbers(s0, run->k[s0], v[0]);
	n[1] = smknumbers(1, run->k[1], v[1]);
	if (!cmp(&n[0], &n[1], sizeof n[1]) || !cmp(v[0], v[1], 4*(size_t)n[1])) {
		for (i = 0; i < n[1] && i < n[0] && v[0][i] == v[1][i]; i++)
			;
		fail("%s, frame %u: the video's number %d is %#x, want %#x", what, k, i, v[1][i], v[0][i]);
		return 0;
	}
	if (!sameframe(run->buf, run->nbuf, what, k))
		return 0;
	if (run->k[1] != NULL) {
		a = view(0, run->k[s0]);
		c = view(1, run->k[1]);
		for (i = 0; i < 7; i++) {
			if (c->tracks[i] == NULL)
				continue;
			t0 = view(0, a->tracks[i]);
			t1 = view(1, c->tracks[i]);
			if (!cmp(view(0, t0->ring), view(1, t1->ring), t1->size)) {
				fail("%s, frame %u: track %d's sound differs", what, k, i);
				return 0;
			}
		}
		if (c->desc != NULL && !cmp(view(0, a->desc->map), view(1, c->desc->map),
			c->descsize - (U32)offsetof(Smkdesc, map))) {
			fail("%s, frame %u: the map differs", what, k);
			return 0;
		}
	}
	if (!replaying && run->mem[0] != run->mem[1]) {
		fail("%s, frame %u: SmackSummary counts %u bytes, want %u", what, k, run->mem[1], run->mem[0]);
		return 0;
	}
	return samevars(what) && samearena(what);
}

/* what a frame does besides PlayAcf's, drawn at random */
typedef struct Extra Extra;
struct Extra
{
	U32	what;
	U32	arg[4];
};

/* the bits of Extra's what */
enum
{
	Xsummary = 1,
	Xtrackdata = 2,
	Xintrack = 4,
	Xcheck = 8,
	Xonoff = 16,
	Xgoto = 32,
	Xremap = 64,
	Xtrans = 128,
	Xreadframe = 256,
	Xbuffer = 512,
	Xvolume = 1024,
	Xreaderror = 2048,
};

/* a frame's extras drawn, as the configuration lets them be */
static void
drawextra(Extra *x, Conf *c)
{
	U32 r;
	int i;

	r = rnd();
	for (i = 0; i < 4; i++)
		x->arg[i] = rnd();
	x->what = 0;
	if (!c->extras)
		return;
	if (r % 8 == 0)
		x->what |= Xsummary;
	if (r/8 % 8 == 0)
		x->what |= Xtrackdata;
	if (r/64 % 16 == 0)
		x->what |= Xintrack;
	if (r/1024 % 16 == 0)
		x->what |= Xcheck;
	if (r/16384 % 32 == 0)
		x->what |= Xonoff;
	if (r/(1u<<19) % 16 == 0)
		x->what |= Xgoto;
	if (r/(1u<<25) % 32 == 0)
		x->what |= r>>31 ? Xremap : Xtrans;
	if (r/(1u<<30) == 0 && x->arg[3] % 16 == 0)
		x->what |= Xbuffer;
	if (x->arg[2]/2 % 32 == 0)
		x->what |= Xvolume;
	if (x->arg[1]/16 % 1024 == 0)
		x->what |= Xreaderror;
}

/*
 * A frame of the run on side s, as PlayAcf plays it: DoFrame, the
 * rectangles, NextFrame, the waits until the next is due, then the
 * extras of x
 */
static void
step(int s, Run *run, Conf *c, Extra *x, Movie *m, char *what)
{
	Smk *k;
	U32 n, r;

	side(s);
	k = run->k[s];
	logret(xdoframe(s, k));
	if (c->rect >= 0)
		for (n = 0; n < 4096 && (r = xtorect(s, k, (U32)c->rect)) != 0; n++)
			logret(r);
	xnextframe(s, k);
	for (n = 0; n < Nwaits && (r = xwait(s, k)) != 0; n++)
		logret(r);
	if (n == Nwaits)
		fail("%s: SmackWait waits for ever", what);
	logret(n);
	logret(xwait(s, k));
	if (x->what & Xsummary) {
		memset(&run->sum[s], 0, sizeof run->sum[s]);
		xsummary(s, k, &run->sum[s]);
		run->mem[s] = run->sum[s].HighestMemAmount;
		run->sum[s].HighestMemAmount = 0;
		for (n = 0; n < sizeof run->sum[s] / 4; n++)
			logret(get32((U8*)&run->sum[s] + 4*n));
	}
	if (x->what & Xtrackdata)
		logret(xtrackdata(s, k, run->track[s], SMACKTRACK1 << x->arg[0] % 7));
	if (x->what & Xintrack)
		logret(xintrack(s, k, x->arg[1] & SMACKTRACKS));
	if (x->what & Xcheck)
		xsoundcheck(s);
	if (x->what & Xonoff)
		logret(xonoff(s, k, x->arg[2] & 1));
	if (x->what & Xgoto)
		xgoto(s, k, x->arg[3] % (m->frames + 1 + (m->type & 1)));
	if (x->what & Xremap)
		xremap(s, k, run->pal[s], x->arg[0] % 256 + 1, x->arg[1] % 16);
	if (x->what & Xtrans)
		xtrans(s, k, run->trans[s]);
	/* where a read error left FrameNum past the last frame, L6f2b0 would read a size past the table */
	if ((x->what & Xreadframe) && !k->ReadError)
		logret(xreadframe(s, k));
	if (x->what & Xbuffer) {
		xtobuffer(s, k, c->left, c->top, c->pitch, c->height, NULL, c->flip);
		xtobuffer(s, k, c->left, c->top, c->pitch, c->height, run->buf[s], c->flip);
	}
	if (x->what & Xvolume)
		xvolumepan(s, k, x->arg[0] & (SMACKTRACKS | 0xff), x->arg[1] % 0x20000, x->arg[3] % 0x20000);
	if (x->what & Xreaderror)
		k->ReadError = 1;
}

/* the image's arena made ours again, as far as either side has used it */
static void
arenasync(void)
{
	U32 n;

	n = hwm[0] > hwm[1] ? hwm[0] : hwm[1];
	if (!replaying)
		memcpy(arenas[0], arenas[1], n);
	hwm[0] = n;
	hwm[1] = n;
}

static void
put32(U8 *p, U32 v)
{
	p[0] = v;
	p[1] = v >> 8;
	p[2] = v >> 16;
	p[3] = v >> 24;
}

/*
 * The bytes of movie m cut to its first nf frames, a ring frame after
 * them when ring is set, frame 0's again, into n, its trees the movie's
 * or, where tsize is above 0, tsize bytes of 0, every tree absent: NULL
 * when memory runs out
 */
static U8*
rebuild(Movie *m, U32 nf, int ring, U32 tsize, U32 *n)
{
	U8 *b, *p;
	U32 k, data, size, trees;

	data = 0;
	for (k = 0; k < nf; k++)
		data += m->sizes[k];
	trees = tsize != 0 ? tsize : m->trees[0];
	size = 104 + 5*(nf + ring) + trees + data + (ring ? m->sizes[0] : 0);
	b = malloc(size + 64);
	if (b == NULL)
		return NULL;
	memcpy(b, m->b, 104);
	put32(b + 12, nf);
	put32(b + 0x34, trees);
	if (ring)
		put32(b + 20, get32(b + 20) | 1);
	p = b + 104;
	for (k = 0; k < nf; k++, p += 4)
		put32(p, m->sizes[k]);
	if (ring) {
		put32(p, m->sizes[0]);
		p += 4;
	}
	memcpy(p, m->types, nf);
	p += nf;
	if (ring)
		*p++ = m->types[0];
	if (tsize != 0)
		memset(p, 0, tsize);
	else
		memcpy(p, m->first - m->trees[0], m->trees[0]);
	p += trees;
	memcpy(p, m->first, data);
	p += data;
	if (ring) {
		memcpy(p, m->first, m->sizes[0]);
		p += m->sizes[0];
	}
	memset(p, 0, 64);
	*n = size;
	return b;
}

/*
 * Side s's start of a run: its world, its memory, the video opened as c
 * has it, its frames into the buffer, its volume set: 0 when memory runs
 * out
 */
static int
runopen(int s, Run *run, Conf *c, U8 *pal, U8 *trans)
{
	U32 h, n;

	side(s);
	worlds[s].pos = fbase;
	worlds[s].clock = 1000;
	worlds[s].refuse = c->sound == 2;
	worlds[s].drain = c->drain;
	if (c->framerate)
		xframerate(s, c->rate);
	if (c->slow != 0)
		xsimulate(s, c->slow);
	run->buf[s] = radmalloc(run->nbuf);
	run->track[s] = radmalloc(Nbuf);
	run->given[s] = radmalloc(sizeof(Smk));
	run->pal[s] = radmalloc(Npal);
	run->trans[s] = radmalloc(256);
	if (run->buf[s] == NULL || run->track[s] == NULL || run->given[s] == NULL
	|| run->pal[s] == NULL || run->trans[s] == NULL)
		return 0;
	memset(run->buf[s], 0, run->nbuf);
	memset(run->track[s], 0, Nbuf);
	memset(run->given[s], 0, sizeof(Smk));
	h = c->handle ? 0xffffffff : Handle;
	memcpy(run->given[s], &h, sizeof h);
	memcpy(run->pal[s], pal, Npal);
	memcpy(run->trans[s], trans, 256);
	if (c->failat != 0) {
		/* a file opened by name, its object refused: the image closes a handle read from 0x3a4 */
		n = c->failat == 1 && c->named == 1 ? 2 : c->failat;
		failat[s] = ncalls[s] + n - 1;
	}
	failone = c->failone;
	run->k[s] = xopen(s, c->named == 2 ? "NOSUCH.SMK" : c->named ? fname : c->given ? (char*)run->given[s] : (char*)(uintptr_t)h,
		c->flags | c->noise | (c->given ? 0x2000000u : 0), c->extra);
	if (run->k[s] != NULL) {
		xtobuffer(s, run->k[s], c->left, c->top, c->pitch, c->height, run->buf[s], c->flip);
		xvolumepan(s, run->k[s], SMACKTRACKS, c->volume, c->pan);
	}
	logret(run->k[s] != NULL);
	return 1;
}

/* smkcorrupt running, whose movies may take ours where it departs from the image */
static int	corrupting;

/*
 * The end of a run where ours departed from the image at a FIXED: of its
 * own, k its frame: 1 in smkcorrupt, whose comparison of the run ends
 * there, 0 elsewhere, where the movies are the game's
 */
static int
departed(char *what, U32 k)
{
	if (corrupting)
		return 1;
	fail("%s, frame %u: ours departs from the image at a fix of its own", what, k);
	return 0;
}

/*
 * The run of the movie m, its file's bytes, as c has it on both sides,
 * nf frames played: 0 at the first difference
 */
static int
movierun(Movie *m, Conf *c, U32 nf, char *what)
{
	Extra x;
	Run run;
	U8 pal[Npal], trans[256];
	U32 k, f;
	int s;

	rndbytes(pal, sizeof pal);
	rndbytes(trans, sizeof trans);
	fdata = m->b;
	fsize = c->served != 0 ? c->served : m->n;
	memset(worlds, 0, sizeof worlds);
	memset(&run, 0, sizeof run);
	arenareset();
	run.nbuf = c->pitch * c->height;
	hooks(c->sound != 0, c->check);
	f = smkfixed;
	for (s = 0; s < 2; s++) {
		if (s == 0 && replaying)
			continue;
		if (!runopen(s, &run, c, pal, trans)) {
			fail("%s: no memory", what);
			return 0;
		}
	}
	if (replaying) {
		run.k[0] = run.k[1];
		run.buf[0] = run.buf[1];
	}
	if (smkfixed != f)
		return departed(what, 0);
	if (!samerun(&run, what, 0))
		return 0;
	if (run.k[1] == NULL)
		return 1;
	for (k = 0; k < nf; k++) {
		drawextra(&x, c);
		if (k + 1 == nf && c->extras)
			x.what |= Xreadframe;
		for (s = 0; s < 2; s++) {
			if (s == 0 && replaying)
				continue;
			step(s, &run, c, &x, m, what);
		}
		if (smkfixed != f)
			return departed(what, k);
		if (!samerun(&run, what, k))
			return 0;
	}
	for (s = 0; s < 2; s++) {
		if (s == 0 && replaying)
			continue;
		side(s);
		xclose(s, run.k[s]);
	}
	run.k[0] = NULL;
	run.k[1] = NULL;
	return samerun(&run, what, k);
}

/* the frames of a second SmackOpen's scan takes for the movie m opened as c says */
static U32
persecond(Movie *m, Conf *c)
{
	S32 mspf;
	U32 frametime, fps;

	if (c->framerate)
		mspf = c->rate > 0 ? 100000 / -c->rate : c->rate;
	else
		mspf = (S32)get32(m->b + 16);
	frametime = mspf < 0 ? -(U32)mspf : (U32)mspf * 100;
	fps = frametime != 0 ? 100000 / frametime : 100000;
	if (fps == 0)
		fps = 1;
	return fps;
}

/*
 * Whether SmackOpen's scan of the movie m's sizes, opened as c says,
 * takes its window of a second one turn alone, where it would read its
 * busiest frame from the stack: the frames but one as many as a
 * second's
 */
static int
onewindow(Movie *m, Conf *c)
{
	return get32(m->b + 12) - 1 + (get32(m->b + 20) & 1) == persecond(m, c);
}

/* the movie m's frame rate moved off onewindow's, the header's or SmackFrameRate's */
static void
offwindow(Movie *m, Conf *c)
{
	while (onewindow(m, c)) {
		if (c->framerate)
			c->rate++;
		else
			put32(m->b + 16, get32(m->b + 16) + 1);
	}
}

/* the header of the movie m's bytes changed as c says */
static void
retouch(Movie *m, Conf *c)
{
	U32 k;

	if (c->raw)
		m->b[0x48 + 3] &= 0x7f;
	m->b[20] |= c->ytype;
	if (c->setmspf)
		put32(m->b + 16, (U32)c->mspf);
	for (k = 0; k < 7; k++) {
		if (!(m->b[0x48 + 4*k + 3] & 0x40))
			continue;
		if (c->hz != 0)
			put32(m->b + 0x48 + 4*k, (get32(m->b + 0x48 + 4*k) & 0xff000000) | (c->hz + k));
		m->b[0x48 + 4*k + 3] ^= c->trackflags;
	}
}

/*
 * A movie through the API on both sides, as smkmovies' comment says,
 * the index-th of VIDEO.HQR: 0 at the first difference
 */
static int
movieapi(Movie *m, U32 index)
{
	Conf c;
	Movie mm;
	U32 nf, k, total;
	int ok;
	char what[64];

	drawconf(&c, m, index);
	snprintf(what, sizeof what, "smkmovies: movie %u", index);
	memset(&mm, 0, sizeof mm);
	nf = c.cut != 0 && c.cut < m->frames ? c.cut : m->frames;
	mm.b = rebuild(m, nf, c.ring, 0, &mm.n);
	if (mm.b == NULL || !parsemovie(&mm) || mm.sizes == NULL) {
		fail("out of memory");
		freemovie(&mm);
		return 0;
	}
	retouch(&mm, &c);
	offwindow(&mm, &c);
	/*
	 * The file served ends where a frame whose palette bit is clear
	 * begins, past the first, its frames read through the bytes ahead:
	 * read whole, the frames past the end would be the buffer's bytes,
	 * decoded.
	 */
	for (k = 0, total = 0; k < mm.frames; k++)
		total += mm.sizes[k];
	if (c.served != 0 && mm.frames >= 2 && total*4/5 > 0x2000) {
		c.flags &= ~SMACKPRELOADALL;
		c.extra = 0x2000;
		k = 1 + c.served % (mm.frames - 1);
		while (k < mm.frames && (mm.types[k] & 1))
			k++;
		c.served = (U32)(mm.first - mm.b);
		while (k-- > 0)
			c.served += mm.sizes[k];
	} else
		c.served = 0;
	fbase = c.named ? 0 : hqroffs[index] + 10;
	ok = movierun(&mm, &c, mm.frames + 2*c.ring, what);
	freemovie(&mm);
	return ok;
}

/* each movie through the API */
static void
movies(void)
{
	Movie m;
	U32 i;

	if (!openhqr())
		return;
	savevars();
	arenafill();
	patch(1);
	for (i = 0; i < nhqr; i++) {
		if (!readmovie(i, &m))
			continue;
		if (m.b != NULL && m.sizes != NULL && !movieapi(&m, i)) {
			freemovie(&m);
			break;
		}
		freemovie(&m);
	}
	patch(0);
	restorevars();
}

enum
{
	Ncorrupt = 48,	/* the corrupt movies a run of smkcorrupt plays */
	Nprobe = 20,	/* the seconds the image takes at most on one */
};

/* the small movies smkcorrupt changes */
static const U32	small[] = { 4, 17, 18, 21, 31 };

/* the movie and the configuration the probe plays */
static Movie	*pmovie;
static Conf	*pconf;
static U32	pframes;

/* the image's run of the movie the probe plays, alone */
static void
probeimage(void)
{
	Run run;
	Extra x;
	U8 pal[Npal], trans[256];
	U32 k;

	memset(&run, 0, sizeof run);
	memset(pal, 0, sizeof pal);
	memset(trans, 0, sizeof trans);
	memset(&x, 0, sizeof x);
	run.nbuf = pconf->pitch * pconf->height;
	if (!runopen(0, &run, pconf, pal, trans) || run.k[0] == NULL)
		return;
	for (k = 0; k < pframes; k++)
		step(0, &run, pconf, &x, pmovie, "probe");
	xclose(0, run.k[0]);
}

/* the bytes of the small movies cut short or changed at random, played where the image ends */
static void
corrupt(void)
{
	Movie m, mm;
	Conf c;
	U32 t, i, k, n, at, end, frames;
	U32 kind;
	char what[64];

	if (replaying || !openhqr())
		return;
	savevars();
	arenafill();
	patch(1);
	quiet = 1;
	corrupting = 1;
	for (t = 0; t < Ncorrupt; t++) {
		i = small[rnd() % nelem(small)];
		if (!readmovie(i, &m) || m.b == NULL || m.sizes == NULL) {
			freemovie(&m);
			continue;
		}
		memset(&mm, 0, sizeof mm);
		mm.n = m.n;
		mm.b = malloc(m.n + 64);
		if (mm.b == NULL) {
			fail("out of memory");
			freemovie(&m);
			break;
		}
		memcpy(mm.b, m.b, m.n + 64);
		end = (U32)(m.first - m.b);
		kind = rnd() % 4;
		switch (kind) {
		case 0:
			mm.n = rnd() % m.n;
			break;
		case 1:
			for (k = rnd() % 8 + 1; k-- > 0;) {
				at = rnd() % end;
				mm.b[at] ^= (U8)(rnd() % 255 + 1);
			}
			break;
		case 2:
			for (k = rnd() % 8 + 1; k-- > 0;) {
				at = end + rnd() % (m.n - end);
				mm.b[at] ^= (U8)(rnd() % 255 + 1);
			}
			break;
		default:
			at = end + rnd() % (m.n - end);
			n = rnd() % 256 + 1;
			for (k = 0; k < n && at + k < m.n; k++)
				mm.b[at + k] = (U8)rnd();
			break;
		}
		frames = get32(mm.b + 12);
		if (frames > m.frames + 2)
			frames = m.frames + 2;
		mm.frames = m.frames;
		memset(&c, 0, sizeof c);
		c.flags = SMACKFILEHANDLE | SMACKTRACK1 | SMACKNEEDVOLUME;
		c.extra = SMACKAUTOEXTRA;
		c.sound = 1;
		c.pitch = m.w;
		c.height = 2*m.h + 4;
		c.rect = -1;
		c.volume = 0x10000;
		snprintf(what, sizeof what, "smkcorrupt: case %u, movie %u, kind %u", t, i, kind);
		fdata = mm.b;
		fsize = mm.n;
		fbase = hqroffs[i] + 10;
		memset(worlds, 0, sizeof worlds);
		arenareset();
		hooks(1, 0);
		pmovie = &mm;
		pconf = &c;
		pframes = frames;
		if (arenaprobe(probeimage, Nprobe) && !movierun(&mm, &c, frames, what)) {
			free(mm.b);
			freemovie(&m);
			break;
		}
		free(mm.b);
		freemovie(&m);
		restorevars();
		arenasync();
	}
	corrupting = 0;
	quiet = 0;
	patch(0);
	restorevars();
}

/* L6c3b0 on random rings, and L6ec70 on random flags */
static void
rings(void)
{
	U8 ring[4096], buf[2][4096], *p[2];
	U32 size, out, n, f[2], r[2];
	Regs rg, in;
	int t;

	for (t = 0; t < 100000; t++) {
		size = (U32)rndin(1, 4096);
		out = rnd() % (size + 1);
		n = rnd() % (size + 1);
		rndbytes(ring, size);
		memset(buf, 0x55, sizeof buf);
		p[0] = (U8*)(uintptr_t)asmp("L6c3b0", 5, a32(buf[0]), a32(ring + out), a32(ring), a32(ring + size), n);
		p[1] = L6c3b0(buf[1], ring + out, ring, ring + size, n);
		r[0] = replaying ? 0 : (U32)(p[0] - ring);
		r[1] = (U32)(p[1] - ring);
		if (!same(&r[0], &r[1], sizeof r[1]) || !same(buf[0], buf[1], sizeof buf[1])) {
			fail("L6c3b0: %u bytes from %u of %u: %u, want %u", n, out, size, r[1], r[0]);
			return;
		}
	}
	for (t = 0; t < 100000; t++) {
		f[0] = rnd();
		f[1] = f[0];
		regsinit(&rg);
		rg.eax = a32(&f[0]);
		in = rg;
		regcall(isym("L6ec70"), &rg);
		regsame("L6ec70", &rg, &in, REBX|RECX|REDX|RESI|REDI|REBP);
		r[0] = rg.eax & 0xff;
		r[1] = L6ec70(&f[1]);
		if (!same(&r[0], &r[1], sizeof r[1]) || !same(&f[0], &f[1], sizeof f[1])) {
			fail("L6ec70 on %#x: %u, want %u", f[1], r[1], r[0]);
			return;
		}
	}
}

/* the API's functions that take a video, on NULL, side s's returns logged in r */
static int
noapi(int s, U32 *r)
{
	U8 buf[16];
	int n;

	n = 0;
	r[n++] = xwait(s, NULL);
	r[n++] = xdoframe(s, NULL);
	xnextframe(s, NULL);
	xtobuffer(s, NULL, 0, 0, 16, 1, buf, 0);
	xvolumepan(s, NULL, SMACKTRACKS, 0x8000, 0x8000);
	r[n++] = xtorect(s, NULL, 0);
	r[n++] = xtrackdata(s, NULL, buf, SMACKTRACK1);
	r[n++] = xintrack(s, NULL, SMACKTRACKS);
	r[n++] = xonoff(s, NULL, 1);
	xgoto(s, NULL, 1);
	xremap(s, NULL, buf, 4, 0);
	xtrans(s, NULL, buf);
	xclose(s, NULL);
	return n;
}

/* the API on NULL, L6c610 on random tracks' types and flags, SmackFrameRate and SmackSimulate at their edges */
static void
api(void)
{
	static Smk k[2];
	U32 r[2][16], flags, v;
	S32 rate;
	int n[2], s, t, i;

	savevars();
	memset(r, 0, sizeof r);
	n[0] = 0;
	for (s = 0; s < 2; s++)
		if (s == 1 || !replaying)
			n[s] = noapi(s, r[s]);
	if (!same(r[0], r[1], 4*(size_t)n[1])) {
		fail("the API on no video returns otherwise");
		goto out;
	}
	for (t = 0; t < 100000; t++) {
		memset(k, 0, sizeof k);
		for (i = 0; i < 7; i++) {
			k[1].TrackType[i] = rnd();
			v = rnd();
			if (v % 4 == 0)
				k[1].TrackType[i] &= 0xff000000;
			else if (v % 4 == 1)
				k[1].TrackType[i] = (k[1].TrackType[i] & 0xff000000) | 1;
		}
		memcpy(k[0].TrackType, k[1].TrackType, sizeof k[0].TrackType);
		flags = rnd();
		r[0][0] = replaying ? 0 : asmp("L6c610", 2, a32(&k[0]), flags);
		r[1][0] = L6c610(&k[1], flags);
		if (!same(&r[0][0], &r[1][0], sizeof r[1][0])) {
			fail("L6c610 on %#x: %u, want %u", flags, r[1][0], r[0][0]);
			goto out;
		}
	}
	for (t = 0; t < 1000; t++) {
		flags = rnd();
		if (flags % 8 == 0)
			rate = 0;
		else if (flags % 8 == 1)
			rate = 1;
		else if (flags % 8 == 2)
			rate = -1;
		else
			rate = (S32)rnd();
		for (s = 0; s < 2; s++) {
			if (s == 0 && replaying)
				continue;
			xframerate(s, rate);
			xsimulate(s, (U32)rate);
		}
		if (!samevars("smkapi: SmackFrameRate and SmackSimulate"))
			break;
	}
out:
	restorevars();
}

/*
 * A frame into f of type t: a palette of random runs and colours to its
 * 256th when t says so, the parts of the tracks t names, random bytes
 * of video: its bytes
 */
static U32
palframe(U8 *f, U8 t)
{
	U8 *p;
	U32 i, n, k, r;
	int j;

	p = f;
	if (t & 1) {
		p++;
		for (i = 0; i < 256; i += n) {
			r = rnd();
			n = 1;
			switch (r % 4) {
			case 0:
				n = 1 + r/4 % 128;
				if (n > 256 - i)
					n = 256 - i;
				*p++ = 0x80 | (n - 1);
				break;
			case 1:
				n = 1 + r/4 % 64;
				if (n > 256 - i)
					n = 256 - i;
				k = r/256 % (257 - n);
				*p++ = 0x40 | (n - 1);
				*p++ = k;
				break;
			default:
				*p++ = r/4 % 64;
				*p++ = r/256 % 67;
				*p++ = r/65536 % 67;
				break;
			}
		}
		n = (U32)(p - f + 3) / 4;
		f[0] = n;
		rndbytes(p, f + 4*n - p);
		p = f + 4*n;
	}
	for (j = 0; j < 7; j++) {
		if (!(t & 2<<j))
			continue;
		n = 4 + rnd() % 64;
		put32(p, n);
		rndbytes(p + 4, n - 4);
		p += n;
	}
	rndbytes(p, 64);
	return (U32)(p - f) + 64;
}

/* the frame's numbers of video k, f its frame, into v: their number */
static int
palnumbers(Smk *k, U8 *f, U32 *v)
{
	int n, i;

	n = 0;
	v[n++] = k->NewPalette;
	v[n++] = k->SndSize;
	v[n++] = k->late;
	v[n++] = k->FrameNum;
	v[n++] = (U32)(k->data - f);
	v[n++] = (U32)(k->video - f);
	for (i = 0; i < 7; i++)
		v[n++] = k->sound[i] != NULL ? (U32)(k->sound[i] - f) : 0xffffffff;
	return n;
}

/* L6eca0 on frames of random palettes and parts, video k of each side reading them */
static void
palettes(void)
{
	static Smk k[2];
	static U8 f[2048], types[8];
	U32 v[2][16], frames, r;
	Regs rg, in;
	int t, n;

	for (t = 0; t < 20000; t++) {
		memset(k, 0, sizeof k);
		frames = 1 + rnd() % 8;
		k[1].Frames = frames;
		k[1].FrameNum = rnd() % frames;
		k[1].SmackerType = rnd() % 8;
		r = rnd();
		k[1].palframe = r % 2 ? k[1].FrameNum : r/2 % frames;
		k[1].late = rnd();
		rndbytes(types, sizeof types);
		rndbytes(k[1].Palette, sizeof k[1].Palette);
		palframe(f, types[k[1].FrameNum]);
		k[1].types = types;
		k[1].frame = f;
		k[0] = k[1];
		if (!replaying) {
			regsinit(&rg);
			rg.eax = a32(&k[0]);
			in = rg;
			regcall(isym("L6eca0"), &rg);
			regsame("L6eca0", &rg, &in, REBX|RECX|REDX|RESI|REDI|REBP);
		}
		L6eca0(&k[1]);
		n = palnumbers(&k[1], f, v[1]);
		if (!replaying)
			palnumbers(&k[0], f, v[0]);
		if (!same(v[0], v[1], 4*(size_t)n) || !same(k[0].Palette, k[1].Palette, sizeof k[1].Palette)) {
			fail("L6eca0 on frame type %#x: the palette or the parts differ", types[k[1].FrameNum]);
			return;
		}
	}
}

/*
 * The units: smkc.c's routines that keep a video's state, each called
 * on states drawn at random, built in our arena and copied to the
 * image's, the values their comparisons turn on drawn at their edges,
 * the two sides then compared as a movie's run is after a frame.
 */

enum
{
	Nunits = 3000,	/* the states each routine meets */
	Nfile = 1<<18,	/* the bytes of the units' file */
	Npart = 7 * (8 + 0x4000 + 256),	/* the bytes of a frame's parts in unittrack's */
};

/* v, a step either side of it, or a word at random */
static U32
edge(U32 v)
{
	U32 r;

	r = rnd();
	if (r % 4 == 0)
		return v;
	if (r % 4 == 1)
		return v + 1;
	if (r % 4 == 2)
		return v - 1;
	return rnd();
}

/* the clock side 1's next read of the timer gives */
static U32
nextclock(void)
{
	World *w;

	w = &worlds[1];
	return w->clock + 1 + ((w->calls[Htimer] + 1) * 2654435761u >> 29);
}

/* the position side 1's next read of track i's gives, after the n-th read from now */
static U32
nextpos(U32 i, U32 n)
{
	World *w;

	w = &worlds[1];
	return w->played[i] + w->track[i]->persec/25 + (w->calls[Hsndpos] + n + 1) % 3;
}

/*
 * The arena one free block again, side 1's world cleared, and a video in
 * it: the object, the tracks of the mask tracks, each with a ring of
 * random bytes and its sound in it, registered with the sound's hooks,
 * the first the timing track
 */
static Smk*
mkstate(U32 tracks)
{
	Smk *k;
	Smktrack *t;
	U32 i, n, o;

	arenareset();
	hwm[0] = sizeof(Block);
	hwm[1] = sizeof(Block);
	side(1);
	memset(&worlds[1], 0, sizeof worlds[1]);
	worlds[1].clock = rnd();
	worlds[1].drain = rnd() % 3;
	worlds[1].pos = rnd();
	k = radmalloc(sizeof *k);
	memset(k, 0, sizeof *k);
	k->timer = 0xffffffff;
	k->file = -1;
	for (i = 0; i < 7; i++) {
		if (!(tracks & 1u<<i))
			continue;
		t = radmalloc(sizeof *t);
		memset(t, 0, sizeof *t);
		n = 0x1000 * (U32)rndin(2, 8);
		t->ring = radmalloc(n);
		rndbytes(t->ring, n);
		t->size = n;
		t->end = t->ring + n;
		o = 4*(rnd() % (n/4));
		t->out = t->ring + o;
		t->bytes = 4*(rnd() % (n/4 + 1));
		t->in = t->ring + (o + t->bytes) % n;
		t->persec = rnd() % 200000;
		t->bits16 = rnd() % 2;
		t->stereo = rnd() % 2;
		k->tracks[i] = t;
		if (k->timer == 0xffffffff)
			k->timer = i;
		worlds[1].track[i] = t;
		worlds[1].played[i] = rnd();
	}
	Lcf904 = 0;
	Lcf908 = NULL;
	return k;
}

/* The image's arena, the free block past ours' blocks too, its count of blocks, its world and its variables made ours. */
static void
mirror(void)
{
	size_t i;

	if (replaying)
		return;
	memcpy(arenas[0], arenas[1], hwm[1] + sizeof(Block) < narena ? hwm[1] + sizeof(Block) : narena);
	hwm[0] = hwm[1];
	nblocks[0] = nblocks[1];
	worlds[0] = worlds[1];
	for (i = 0; i < nelem(vars); i++)
		if (vars[i].kind != Code)
			memcpy(theirs(&vars[i]), vars[i].ours, vars[i].n);
}

/* the image's routine name called with k in EAX, edx and ebx in EDX and EBX, the registers of keep checked: EAX */
static U32
asmr(char *name, Smk *k, U32 edx, U32 ebx, U32 keep)
{
	Regs r, in;

	regsinit(&r);
	r.eax = a32(k);
	r.edx = edx;
	r.ebx = ebx;
	in = r;
	regcall(isym(name), &r);
	regsame(name, &r, &in, keep);
	return r.eax;
}

/* the memory left past the arena's blocks cut to n bytes */
static void
memleft(U32 n)
{
	Block *b;

	for (b = (Block*)arena; !(b->flags & Last); b = (Block*)((U8*)b + sizeof *b + b->size))
		;
	if ((b->flags & Free) && b->size > n)
		b->size = n;
}

/* whether both sides of a unit's state k agree after the call, smkfixed still f: 0 when they differ */
static int
unitsame(Smk *k, char *what, U32 t, U32 f)
{
	static U8 none[4];
	Run run;

	if (smkfixed != f) {
		fail("%s, case %u: ours departs from the image at a fix of its own", what, t);
		return 0;
	}
	memset(&run, 0, sizeof run);
	run.k[0] = k;
	run.k[1] = k;
	run.buf[0] = none;
	run.buf[1] = none;
	return samerun(&run, what, t);
}

/* SmackWait, the next frame due by the clock or by the timing track's position, at their edges */
static int
unitwait(U32 t)
{
	Smk *k;
	Smktrack *tr;
	U32 r, v, now, pos, f;
	int s;

	r = rnd();
	k = mkstate(r % 2 ? 1u << (r/2 % 7) : 0);
	k->Frames = 1;
	k->FrameNum = 1;
	r = rnd();
	k->ReadError = r % 16 == 0;
	k->syncing = r/16 % 2;
	k->soundoff = r/32 % 8 == 0;
	k->late = r/256 % 4 == 0;
	Lcf904 = r/1024 % 2;
	r = rnd();
	if (r % 8 == 0)
		k->frametime = 0;
	else if (r % 8 == 1)
		k->frametime = 1;
	else
		k->frametime = r/8 % 4 == 0 ? r/32 % 300 * 100 : r/8 % 30000;
	now = nextclock() * 100;
	r = rnd();
	if (r % 8 == 0)
		k->due = 0xffffffff;
	else if (r % 8 < 4)
		k->due = edge(now);
	else if (r % 8 < 6)
		k->due = edge(now - k->frametime);
	else
		k->due = now + r/8 % 20000 - 10000;
	if (k->timer != 0xffffffff) {
		tr = k->tracks[k->timer];
		pos = nextpos(k->timer, 0);
		r = rnd();
		tr->base = r % 2 ? pos - r/2 % 1000 : r;
		v = edge(pos - tr->base);
		r = rnd();
		tr->played = v << 10 | (r & 0x3ff);
	}
	mirror();
	f = smkfixed;
	for (s = 0; s < 2; s++) {
		if (s == 0 && replaying)
			continue;
		side(s);
		logret(xwait(s, k));
	}
	return unitsame(k, "smkstate: SmackWait", t, f);
}

/* a volume or a pan at the edge of SmackVolumePan's 0x10000 or at random */
static U32
loudness(void)
{
	U32 r;

	r = rnd();
	if (r % 8 == 0)
		return 0x10000;
	if (r % 8 == 1)
		return 0x10001;
	if (r % 8 == 2)
		return 0xffff;
	if (r % 8 == 3)
		return 0xffffffff;
	return r/8 % 0x20000;
}

/* SmackVolumePan on random tracks, the seventh among them */
static int
unitvolume(U32 t)
{
	Smk *k;
	U32 flags, vol, pan, f;
	int s;

	k = mkstate(rnd() & 0x7f);
	flags = rnd();
	vol = loudness();
	pan = loudness();
	mirror();
	f = smkfixed;
	for (s = 0; s < 2; s++) {
		if (s == 0 && replaying)
			continue;
		side(s);
		xvolumepan(s, k, flags, vol, pan);
	}
	return unitsame(k, "smkstate: SmackVolumePan", t, f);
}

/*
 * SmackSummary, L6d720 adding the frame's times up, the slowest frames
 * at their edges, the rate of reading near 2^31 and below 2^32
 */
static int
unitsummary(U32 t)
{
	Smk *k;
	Smksum sum[2];
	U32 r, v, n, tt, q, now, f, i;
	int s;

	r = rnd();
	k = mkstate(r % 2 ? 1u << (r/2 % 7) : 0);
	if (k->timer != 0xffffffff)
		k->tracks[k->timer]->skips = rnd();
	k->started = rnd();
	k->frametime = rnd();
	k->opentime = rnd();
	k->done = rnd();
	k->skipped = rnd();
	k->blittime = rnd();
	k->openread = rnd();
	k->decomptime = rnd();
	k->average = rnd();
	k->memmost = rnd();
	k->aheadsize = rnd();
	k->aheadmost = rnd();
	k->highrate = rnd();
	k->highframe = rnd();
	r = rnd();
	tt = r % 8 == 0 ? 0 : 1 + r/8 % 1000;
	r = rnd();
	k->aheadtime = r % (tt + 1);
	k->readtime = tt - k->aheadtime;
	r = rnd();
	q = r % 2 ? 0x80000000u - 0x100000 + r/2 % 0x40000000u : r/2;
	n = tt != 0 ? (U32)((uint64_t)q * tt / 1000) : rnd();
	r = rnd();
	k->aheadread = (U32)((uint64_t)n * (r % 1001) / 1000);
	k->bytesread = n - k->aheadread;
	k->slowest = rnd() % 1000;
	k->slowest2 = rnd() % 1000;
	k->slowestnum = rnd() % 8;
	k->slowest2num = rnd() % 8;
	r = rnd();
	k->FrameNum = r % 2 ? k->slowestnum : r/2 % 8;
	now = nextclock();
	r = rnd();
	if (r % 4 == 0)
		k->framestart = 0;
	else if (r % 4 == 1) {
		v = edge(k->slowest);
		k->framestart = now - v;
	} else if (r % 4 == 2) {
		v = edge(k->slowest2);
		k->framestart = now - v;
	} else
		k->framestart = now - r/4 % 2000;
	r = rnd();
	k->blitstart = r % 2 ? 0 : now - r/2 % 1000;
	r = rnd();
	k->decompstart = r % 2 ? 0 : now - r/2 % 1000;
	mirror();
	f = smkfixed;
	for (s = 0; s < 2; s++) {
		if (s == 0 && replaying)
			continue;
		side(s);
		memset(&sum[s], 0, sizeof sum[s]);
		xsummary(s, k, &sum[s]);
		for (i = 0; i < sizeof sum[s] / 4; i++)
			logret(get32((U8*)&sum[s] + 4*i));
	}
	return unitsame(k, "smkstate: SmackSummary", t, f);
}

/* L6d930, whether the frame comes after the timing track's sound, its position at the edge */
static int
unitlate(U32 t)
{
	Smk *k;
	Smktrack *tr;
	U32 r, v, pos, f;
	int s;

	r = rnd();
	k = mkstate(r % 4 ? 1u << (r/4 % 7) : 0);
	r = rnd();
	k->soundoff = r % 8 == 0;
	k->syncing = r/8 % 2;
	if (k->timer != 0xffffffff) {
		tr = k->tracks[k->timer];
		tr->none = r/16 % 4 == 0;
		pos = nextpos(k->timer, 0);
		r = rnd();
		tr->base = r % 2 ? pos - r/2 % 1000 : r;
		v = edge(pos - tr->base);
		r = rnd();
		tr->due = v << 10 | (r & 0x3ff);
	}
	mirror();
	f = smkfixed;
	for (s = 0; s < 2; s++) {
		if (s == 0 && replaying)
			continue;
		side(s);
		if (s == 0)
			logret(asmr("L6d930", k, 0, 0, REBX|RECX|REDX|RESI|REDI|REBP) & 0xff);
		else
			logret(L6d930(k));
	}
	return unitsame(k, "smkstate: L6d930", t, f);
}

/* SmackSoundOnOff, the silence a track is late by at the edges of the bytes it needs and of its ring's room */
static int
unitonoff(U32 t)
{
	Smk *k;
	Smktrack *tr;
	U32 r, v, i, j, pos, need, pad, on, f;
	int s;

	k = mkstate(rnd() & 0x7f);
	r = rnd();
	hooks(1, r % 2);
	k->soundoff = r/2 % 2;
	on = r/4 % 2;
	k->FrameNum = r/8 % 4 < 2 ? r/8 % 4 : r/32 % 100;
	Lcf904 = r/4096 % 8;
	for (i = 0, j = 0; i < 7; i++) {
		tr = k->tracks[i];
		if (tr == NULL)
			continue;
		pos = nextpos(i, j++);
		tr->played = rnd();
		tr->due = rnd();
		r = rnd();
		tr->largest = pos + r % 0x4000;
		need = (tr->largest - pos) & ~3u;
		r = rnd();
		if (r % 2 && need >= 4) {
			/* behind by whole words */
			pad = 4*(1 + r/2 % (need/4));
			v = need - pad;
		} else
			v = edge(need);
		tr->total = pos + v;
		r = rnd();
		if (need > v) {
			pad = need - v;
			if (r % 4 == 0)
				tr->bytes = edge(tr->size - pad);
			if (r/4 % 4 == 0 && pad <= tr->size)
				tr->in = tr->end - pad;
		}
		if (tr->bytes > tr->size)
			tr->bytes = tr->size;
	}
	mirror();
	f = smkfixed;
	for (s = 0; s < 2; s++) {
		if (s == 0 && replaying)
			continue;
		side(s);
		logret(xonoff(s, k, on));
	}
	return unitsame(k, "smkstate: SmackSoundOnOff", t, f);
}

/*
 * L6d9b0, a frame's raw sound into the tracks' rings: the parts' sizes at
 * the edges of the rings' room and of the largest part, the rings turning
 * about, the timing track's counts at the edges where they start again
 */
static int
unitsound(U32 t)
{
	Smk *k;
	Smktrack *tr;
	U8 *p, *b, part[7];
	U32 r, v, i, n, size[7], tracks, total, f;
	int s;

	r = rnd();
	tracks = (r & 0x7f) | 1u << (r/128 % 7);
	k = mkstate(tracks);
	r = rnd();
	k->soundoff = r % 8 == 0;
	if (r/8 % 4 == 0)
		k->frametime = 0;
	else if (r/8 % 4 == 1)
		k->frametime = 1;
	else
		k->frametime = r/32 % 30000;
	k->OpenFlags = tracks * SMACKTRACK1;
	Lcf904 = r/0x100000 % 4;
	total = 0;
	for (i = 0; i < 7; i++) {
		size[i] = 0;
		part[i] = 0;
		if (!(tracks & 1u<<i))
			continue;
		r = rnd();
		k->TrackType[i] = 0x40000000 | r % 0x10000;
		if (r/0x10000 % 8 == 0)
			continue;
		part[i] = 1;
		size[i] = rnd() % 4096;
		total += 4 + size[i];
	}
	n = total + 4*4096 + 64;
	b = radmalloc(n);
	rndbytes(b, n);
	k->data = b;
	p = b;
	for (i = 0; i < 7; i++) {
		if (!part[i])
			continue;
		put32(p, size[i] + 4);
		k->sound[i] = p;
		p += 4 + size[i];
		tr = k->tracks[i];
		r = rnd();
		if (r % 4 == 0)
			tr->bytes = edge(tr->size - size[i]);
		else if (r % 4 == 1)
			tr->bytes = edge(tr->size - tr->largest);
		if (tr->bytes > tr->size)
			tr->bytes = tr->size;
		tr->behind = r/4 % 2;
		tr->waited = r/8 % 4 == 0;
		tr->total = r/32 % 4 == 0 ? 0 : r;
		r = rnd();
		if (r % 2) {
			v = edge(size[i]);
			tr->largest = v;
		} else
			tr->largest = size[i] + r/2 % 2000;
		r = rnd();
		if (r % 4 == 0) {
			v = edge(size[i]);
			tr->in = tr->end - 4*(1 + v/4 % (tr->size/4));
		}
	}
	tr = k->tracks[k->timer];
	r = rnd();
	tr->perframe = r % 0x100000;
	v = edge(0xfa00000 - tr->perframe);
	tr->played = v;
	v = edge(0x2000000 - tr->perframe);
	tr->due = v;
	tr->base = rnd();
	r = rnd();
	if (r % 2) {
		v = tr->played + tr->perframe;
		n = tr->base;
		if (v > 0xfa00000 && tr->due + tr->perframe > 0x2000000) {
			v -= 0xfa00000;
			n += 0x3e800;
		}
		v = edge((v >> 10) + n);
		tr->total = v;
	}
	mirror();
	f = smkfixed;
	for (s = 0; s < 2; s++) {
		if (s == 0 && replaying)
			continue;
		side(s);
		if (s == 0)
			asmr("L6d9b0", k, 0, 0, REBX|RECX|REDX|RESI|REDI|REBP);
		else
			L6d9b0(k);
	}
	return unitsame(k, "smkstate: L6d9b0", t, f);
}

/* SmackClose, the tracks ending among the tracks of other videos, the object's memory freed */
static int
unitclose(U32 t)
{
	Smk *k;
	U32 r, i, n, f;
	int s;

	k = mkstate(rnd() & 0x7f);
	for (i = 0, n = 0; i < 7; i++)
		n += k->tracks[i] != NULL;
	r = rnd();
	Lcf904 = n + r % 3;
	Lcf908 = r/4 % 4 == 0 ? NULL : radmalloc(0x2000);
	r = rnd();
	k->file = r % 2 ? Handle : -1;
	k->OpenFlags = (r/2 % 2 ? SMACKFILEHANDLE : 0) | (r/4 % 4 == 0 ? 0x2000000u : 0);
	k->desc = r/16 % 2 ? radmalloc(64) : NULL;
	k->tables = r/32 % 2 ? radmalloc(64) : NULL;
	k->types = r/64 % 2 ? radmalloc(64) : NULL;
	k->buf = r/128 % 2 ? radmalloc(64) : NULL;
	k->ahead = r/256 % 2 ? radmalloc(64) : NULL;
	worlds[1].open = 1;
	mirror();
	f = smkfixed;
	for (s = 0; s < 2; s++) {
		if (s == 0 && replaying)
			continue;
		side(s);
		xclose(s, k);
	}
	return unitsame(NULL, "smkstate: SmackClose", t, f);
}

/* a track's sound coded at random into w, nsample samples of the form the stream says: its bytes */
static U32
codesound(Wbits *w, U32 nsample)
{
	Tree tr[4];
	U32 k, ss;
	int i, stereo, b16, ntree;

	stereo = rnd() & 1;
	b16 = rnd() & 1;
	ss = 1u << (stereo + b16);
	ntree = 1 << (stereo + b16);
	putbits(w, 1, 1);
	putbits(w, stereo, 1);
	putbits(w, b16, 1);
	for (i = 0; i < ntree; i++)
		smalltree(w, &tr[i]);
	for (i = 0; i < (int)ss; i++)
		putbits(w, rnd(), 8);
	for (k = 1; k < nsample; k++)
		for (i = 0; i < ntree; i++)
			putleaf(w, &tr[i]);
	return nsample * ss;
}

/*
 * SmackGetTrackData, L6c970, on a frame's parts of random tracks, raw or
 * coded, their sizes at the edges of 0 and of -1, Lcf908 allocated or
 * NULL, the arena full at random
 */
static int
unittrack(U32 t)
{
	Smk *k;
	Wbits wb;
	U8 *b, *p, *dst;
	U32 r, i, n, flags, f, size[7], kind[7];
	int s;

	k = mkstate(0);
	k->ReadError = rnd() % 16 == 0;
	b = radmalloc(Npart);
	memset(b, 0, Npart);
	k->data = b;
	p = b;
	for (i = 0; i < 7; i++) {
		r = rnd();
		kind[i] = r % 4;
		k->TrackType[i] = (kind[i] >= 2 ? 0xc0000000u : 0x40000000u) | r/4 % 0x10000;
		if (kind[i] == 0)
			continue;
		k->sound[i] = p;
		if (kind[i] == 1) {
			r = rnd();
			if (r % 8 < 3)
				size[i] = 3 + r % 8;
			else
				size[i] = 4 + r/8 % 4096;
			put32(p, size[i]);
			rndbytes(p + 4, 4096);
			p += 4 + 4096;
		} else if (kind[i] == 2) {
			r = rnd();
			put32(p, 8);
			put32(p + 4, r % 2 ? 0 : 0xffffffff);
			p += 8;
		} else {
			wb.p = p + 8;
			wb.n = 0;
			wb.cap = 0x4000;
			n = codesound(&wb, 1 + rnd() % 512);
			put32(p, 8 + (wb.n + 7)/8);
			put32(p + 4, n);
			p += 8 + (wb.n + 7)/8 + 256;
		}
	}
	dst = radmalloc(0x2000);
	rndbytes(dst, 0x2000);
	r = rnd();
	if (r % 2)
		Lcf908 = radmalloc(0x2000);
	if (r/2 % 8 == 0)
		memleft(r/16 % 0x1000);
	flags = rnd();
	mirror();
	f = smkfixed;
	for (s = 0; s < 2; s++) {
		if (s == 0 && replaying)
			continue;
		side(s);
		logret(xtrackdata(s, k, dst, flags));
	}
	return unitsame(k, "smkstate: SmackGetTrackData", t, f);
}

/*
 * SmackColorRemap, L6caa0, on random trees' leaves and palettes, the
 * remapping's colours exact or a step off the video's, up to 300 of them
 */
static int
unitremap(U32 t)
{
	Smk *k;
	Smktables *tb;
	U8 *pal, *q;
	U32 r, i, n, size, sz[4], total, f, type, c, ro, go, bo, x;
	int s;

	k = mkstate(0);
	for (i = 0, total = 0; i < 4; i++) {
		sz[i] = 4*(rnd() % 512);
		total += sz[i];
	}
	tb = radmalloc(sizeof(Smktables) + total);
	memset(tb, 0, sizeof(Smktables));
	rndbytes(tb + 1, total);
	for (i = 0; i < 4; i++) {
		tb->size[i] = sz[i];
		tb->cache[i].start = rnd();
	}
	tb->mark[0] = (U16)rnd();
	k->tables = tb;
	rndbytes(k->Palette, sizeof k->Palette);
	r = rnd();
	type = r % 16;
	ro = 0;
	go = 1;
	bo = 2;
	size = 3;
	if (type & 4) {
		size = 4;
		if (type & 8) {
			ro = 1;
			go = 2;
			bo = 3;
		}
	}
	if (type & 2) {
		x = ro;
		ro = bo;
		bo = x;
	}
	if (type & 1) {
		size *= 2;
		ro *= 2;
		go *= 2;
		bo *= 2;
	}
	pal = radmalloc(300*8);
	rndbytes(pal, 300*8);
	for (i = 0; i < 300; i++) {
		r = rnd();
		if (r % 2)
			continue;
		c = r/2 % 256;
		q = pal + i*size;
		q[ro] = k->Palette[3*c] + (r/512 % 3 == 0);
		q[go] = k->Palette[3*c + 1] + (r/2048 % 3 == 0);
		q[bo] = k->Palette[3*c + 2];
	}
	n = 1 + rnd() % 300;
	mirror();
	f = smkfixed;
	for (s = 0; s < 2; s++) {
		if (s == 0 && replaying)
			continue;
		side(s);
		xremap(s, k, pal, n, type);
	}
	return unitsame(k, "smkstate: SmackColorRemap", t, f);
}

/*
 * SmackToBuffer on a video whose descriptor is NULL, a buffer's, or the
 * screen's as SmackToScreen leaves it, its rows halved or doubled
 */
static int
unitbuffer(U32 t)
{
	Smk *k;
	Smkdesc *d;
	U8 *buf;
	U32 r, size, left, top, pitch, dh, flags, f;
	int s;

	k = mkstate(0);
	r = rnd();
	k->Width = 4*(U32)rndin(1, 160);
	k->Height = 4*(U32)rndin(1, 120);
	k->OpenFlags = r % 4 == 0 ? 0x100000 : r % 4 == 1 ? 0x200000 : 0;
	k->mem = rnd();
	if (r/4 % 3 != 0) {
		size = La4320(k->Width, k->Height) + (U32)offsetof(Smkdesc, done);
		d = radmalloc(size);
		memset(d, 0, offsetof(Smkdesc, map));
		rndbytes(d->map, size - (U32)offsetof(Smkdesc, map));
		d->mode = r/4 % 3 == 1;
		d->bw = rnd();
		d->bh = rnd();
		k->desc = d;
		k->descsize = size;
	}
	buf = radmalloc(64);
	r = rnd();
	left = r % 64;
	top = r/64 % 64;
	pitch = k->Width + r/4096 % 64;
	dh = top + 1 + r/262144 % 512;
	flags = r >> 31;
	r = rnd();
	mirror();
	f = smkfixed;
	for (s = 0; s < 2; s++) {
		if (s == 0 && replaying)
			continue;
		side(s);
		xtobuffer(s, k, left, top, pitch, dh, r % 4 == 0 ? NULL : buf, flags);
	}
	return unitsame(k, "smkstate: SmackToBuffer", t, f);
}

/*
 * SmackToBufferRect, L6c680, called until it returns 0, on random
 * maps of a frame, its state, the palette's change and the times'
 * starts at random, the decoding's start 0 or 1
 */
static int
unitrect(U32 t)
{
	Smk *k;
	Smkdesc *d;
	U32 r, w, h, n, size, i, dense, run, how, f, ret;
	int s;

	k = mkstate(0);
	w = 4*(U32)rndin(1, 80);
	h = 4*(U32)rndin(1, 60);
	size = La4320(w, h) + (U32)offsetof(Smkdesc, done);
	d = radmalloc(size + Nslack);
	memset(d, 0, offsetof(Smkdesc, map));
	d->width = w;
	d->height = h;
	n = size - (U32)offsetof(Smkdesc, map);
	r = rnd();
	dense = r % 6;
	run = 0;
	for (i = 0; i < n; i++) {
		if (run == 0)
			run = rnd() % 64 + 1;
		if (dense == 5)
			d->map[i] = 0;
		else if (dense == 0)
			d->map[i] = (U8)(rnd() & 1);
		else
			d->map[i] = dense == 4 ? 1 : run > 32 - 8*dense;
		run--;
	}
	rndbytes(d->map + n, Nslack);
	k->desc = d;
	k->descsize = size;
	k->Width = w;
	k->Height = h;
	r = rnd();
	k->rectstate = r % 4;
	k->NewPalette = r/4 % 2;
	k->OpenFlags = r/8 % 4 == 0 ? 0x300000 : 0;
	k->LeftOfs = r/32 % 64;
	k->TopOfs = r/2048 % 64;
	how = r/131072 % 4;
	r = rnd();
	k->blitstart = r % 2 ? 0 : rnd();
	r = rnd();
	k->decompstart = r % 4 == 0 ? 0 : r % 4 == 1 ? 1 : r;
	k->decomptime = rnd();
	mirror();
	f = smkfixed;
	for (s = 0; s < 2; s++) {
		if (s == 0 && replaying)
			continue;
		side(s);
		for (n = 0; n < 4096 && (ret = xtorect(s, k, how)) != 0; n++)
			logret(ret);
		logret(n);
	}
	return unitsame(k, "smkstate: SmackToBufferRect", t, f);
}

/*
 * L6e9f0, a track started: its type's flags and rate at random, the rate
 * 0 or 1, or its ring's bytes at the edge of 4 KB or below 8 KB, the
 * sound's hooks set or NULL, accepting or refusing it, the memory for
 * Lcf908 or for its ring running out at random
 */
static int
unitstart(U32 t)
{
	Smk *k;
	Smktrack *tr;
	U32 r, i, f, rate, flags;
	int s;

	r = rnd();
	k = mkstate(r % 4 == 0 ? r/4 & 0x7f : 0);
	i = rnd() % 7;
	if (k->tracks[i] == NULL) {
		k->tracks[i] = radmalloc(sizeof(Smktrack));
		memset(k->tracks[i], 0, sizeof(Smktrack));
	}
	r = rnd();
	k->frametime = r % 4 == 0 ? 0 : r/4 % 30000;
	flags = rnd() & 0xf0000000u;
	r = rnd();
	if (r % 8 == 0)
		rate = 0;
	else if (r % 8 == 1)
		rate = 1;
	else if (r % 8 == 2)
		rate = r/8 % 2000;
	else if (r % 8 == 3) {
		k->frametime = 0;
		flags &= 0xc0000000u;
		rate = 0x1000 * (1 + r/8 % 16) + r/128 % 3 - 1;
	} else
		rate = r/8 % 0x20000;
	k->TrackType[i] = flags | rate;
	k->LargestInTrack[i] = rnd();
	r = rnd();
	Lcf904 = r % 4;
	worlds[1].refuse = r/4 % 4 == 0;
	hooks(r/16 % 16 != 0, 1);
	if (r/256 % 2)
		Lcf908 = radmalloc(0x2000);
	if (r/512 % 8 == 0)
		memleft(r/4096 % 0x8000);
	mirror();
	f = smkfixed;
	for (s = 0; s < 2; s++) {
		if (s == 0 && replaying)
			continue;
		side(s);
		if (s == 0)
			logret(asmr("L6e9f0", k, i, 0, REBX|RECX|RESI|REDI|REBP) & 0xff);
		else
			logret(L6e9f0(k, i));
		/* the comparison reads each track's ring: a track whose ring ran out is taken out of the object */
		tr = k->tracks[i];
		if (tr->ring == NULL)
			k->tracks[i] = NULL;
	}
	return unitsame(k, "smkstate: L6e9f0", t, f);
}

/* each routine on its states */
static void
states(void)
{
	static struct {
		int	(*fn)(U32);
		U32	n;	/* its states */
	} unit[] = {
		{ unitwait, Nunits },
		{ unitvolume, Nunits },
		{ unitsummary, Nunits },
		{ unitlate, Nunits },
		{ unitonoff, Nunits },
		{ unitsound, Nunits },
		{ unitclose, Nunits },
		{ unittrack, Nunits/10 },
		{ unitremap, Nunits/3 },
		{ unitbuffer, Nunits },
		{ unitstart, Nunits },
		{ unitrect, Nunits },
	};
	U32 t;
	size_t u;

	savevars();
	arenafill();
	patch(1);
	for (u = 0; u < nelem(unit); u++) {
		hooks(1, 1);
		for (t = 0; t < unit[u].n; t++)
			if (!unit[u].fn(t))
				goto out;
	}
out:
	patch(0);
	restorevars();
}

/* the units' file */
static U8	unitfile[Nfile];

/* a frame's size: a multiple of 4 KB, a word more, or at random */
static U32
framesize(void)
{
	U32 r;

	r = rnd();
	if (r % 4 == 0)
		return 0x1000 * (1 + r/4 % 5);
	if (r % 4 == 1)
		return 0x1000 * (1 + r/4 % 5) + 4;
	if (r % 4 == 2)
		return 0x1000 * (1 + r/4 % 5) - 4;
	return 4 * (r/4 % 6000);
}

/*
 * L6f300, L6f5f0, L6f030 and L6f2b0 on a video's reading of a random
 * file: its frames' sizes at the edges of 4 KB and 16 KB, the bytes read
 * ahead and their ring at random, read at SmackSimulate's rate or at
 * once
 */
static int
unitread(U32 t)
{
	Smk *k;
	U32 r, v, i, n, nf, sum, largest, f, how;
	int s;

	r = rnd();
	k = mkstate(r % 4 == 0 ? r/4 & 0x7f : 0);
	worlds[1].clock %= 0xf0000000;
	for (i = 0, n = 0; i < 7; i++) {
		if (k->tracks[i] == NULL)
			continue;
		k->tracks[i]->total = rnd();
		n += i > k->timer;
	}
	r = rnd();
	Lcf904 = r % 2 ? n + 1 : r/2 % 8;
	fsize = (U32)rndin(0x2000, Nfile);
	rndbytes(unitfile, fsize);
	fdata = unitfile;
	fbase = 0x10000 * (rnd() % 16);
	k->file = Handle;
	nf = (U32)rndin(1, 24);
	k->Frames = nf;
	r = rnd();
	k->SmackerType = r % 2;
	n = nf + k->SmackerType;
	k->types = radmalloc(5*n + 4);
	rndbytes(k->types, 5*n + 4);
	k->sizes = k->types + n;
	sum = 0;
	largest = 0;
	for (i = 0; i < n; i++) {
		v = framesize();
		put32(k->sizes + 4*i, v);
		sum += v;
		if (v > largest)
			largest = v;
	}
	k->first = fbase + rnd() % (fsize/2);
	r = rnd();
	k->OpenFlags = r % 8 == 0 ? SMACKPRELOADALL : 0;
	k->bufsize = (k->OpenFlags ? sum : largest) + 8;
	k->buf = radmalloc(k->bufsize);
	rndbytes(k->buf, k->bufsize);
	k->frame = k->buf;
	k->data = k->buf;
	k->video = k->buf;
	k->FrameNum = r/8 % (n + 1);
	if (k->FrameNum == n)
		k->FrameNum = 0;
	/* the bytes ahead as the reading leaves them: room for 4 KB more at aheadin */
	r = rnd();
	if (!k->OpenFlags) {
		k->aheadsize = 0x1000 * (U32)rndin(2, 8);
		k->ahead = radmalloc(k->aheadsize + 0x1000);
		rndbytes(k->ahead, k->aheadsize + 0x1000);
		k->aheadend = k->ahead + k->aheadsize + (r % 4 == 0 ? 4*(r/4 % 1024) : 0);
		v = (U32)(k->aheadend - k->ahead);
		k->aheadout = k->ahead + 4*(rnd() % (v/4));
		r = rnd();
		if (r % 4 == 0)
			k->aheadbytes = 0;
		else if (r % 4 == 1)
			k->aheadbytes = k->aheadsize - 0x1000 + r/4 % 3 - 1;
		else
			k->aheadbytes = 4*(r/4 % (k->aheadsize/4 + 1));
		/* the bytes ahead ending at the ring's end */
		if (r/16384 % 4 == 0 && k->aheadbytes <= v)
			k->aheadout = k->aheadend - k->aheadbytes;
		k->aheadin = k->ahead + ((U32)(k->aheadout - k->ahead) + k->aheadbytes) % v;
		if (k->aheadin > k->ahead + k->aheadsize)
			k->aheadin = k->ahead + k->aheadsize;
		/* the next read's place at the ring's end too, as L6f5f0 leaves it after a read that ends there */
		if (r/65536 % 2 && k->aheadbytes != 0 && k->aheadout + k->aheadbytes == k->aheadend
		&& k->aheadend == k->ahead + k->aheadsize)
			k->aheadin = k->aheadend;
	}
	r = rnd();
	for (i = 0, v = k->first; i < r % (n + 1); i++)
		v += get32(k->sizes + 4*i);
	k->pos = r/32 % 4 == 0 ? rnd() : v;
	if (r/128 % 4 == 0 && k->ahead != NULL) {
		/* the frame FrameNum at the edge of the bytes ahead */
		for (i = 0, v = k->first; i < k->FrameNum; i++)
			v += get32(k->sizes + 4*i);
		n = edge(v - k->pos);
		if (n <= k->aheadsize)
			k->aheadbytes = n;
		/* the frame at the ring's end */
		r = rnd();
		if (r % 2 && v - k->pos <= (U32)(k->aheadend - k->ahead))
			k->aheadout = k->aheadend - (v - k->pos);
	}
	worlds[1].pos = k->pos + k->aheadbytes;
	r = rnd();
	k->simulate = r % 4 == 0 ? (U32)rndin(fsize, 4*fsize) : 0;
	r = rnd();
	how = r % 4;
	if (how == 0) {
		r = rnd();
		if (r % 4 == 0)
			n = edge(0x1000);
		else if (r % 4 == 1)
			n = edge(0x4000);
		else if (r % 4 == 2)
			n = edge(k->aheadbytes);
		else
			n = r/4;
		n %= k->bufsize - 8;
	}
	mirror();
	f = smkfixed;
	for (s = 0; s < 2; s++) {
		if (s == 0 && replaying)
			continue;
		side(s);
		if (how == 0)
			logret(s == 0 ? asmr("L6f300", k, a32(k->buf), n, RECX|RESI|REDI|REBP) : L6f300(k, k->buf, n));
		else if (how == 1)
			logret(s == 0 ? asmr("L6f5f0", k, 0, 0, REBX|RECX|REDX|RESI|REDI|REBP) : L6f5f0(k));
		else if (how == 2)
			logret(s == 0 ? asmr("L6f030", k, 0, 0, REBX|RECX|REDX|RESI|REDI|REBP) : L6f030(k));
		else
			logret(xreadframe(s, k));
	}
	return unitsame(k, "smkread", t, f);
}

/* the reading's routines on their states */
static void
reads(void)
{
	U32 t;

	savevars();
	arenafill();
	patch(1);
	hooks(1, 1);
	for (t = 0; t < 4*Nunits; t++)
		if (!unitread(t))
			break;
	patch(0);
	restorevars();
}

enum
{
	Nopens = 600,	/* the movies smkopen opens */
	Nlong = 100002,	/* the frames of its long videos */
};

/*
 * The movie m's header, trees and first frame as a video of nf frames,
 * the frames past the first of random sizes, their types 0, their bytes
 * past the file's end: into n
 */
static U8*
longmovie(Movie *m, U32 nf, U32 *n)
{
	U8 *b, *p;
	U32 k, size, r;

	size = 104 + 5*nf + m->trees[0] + m->sizes[0];
	b = malloc(size + 64);
	if (b == NULL)
		return NULL;
	memcpy(b, m->b, 104);
	put32(b + 12, nf);
	put32(b + 20, get32(b + 20) & ~1u);
	p = b + 104;
	put32(p, m->sizes[0]);
	for (k = 1; k < nf; k++) {
		r = rnd();
		put32(p + 4*k, 4*(1 + r % 0x400));
	}
	p += 4*nf;
	p[0] = m->types[0];
	memset(p + 1, 0, nf - 1);
	p += nf;
	memcpy(p, m->first - m->trees[0], m->trees[0] + m->sizes[0]);
	p += m->trees[0] + m->sizes[0];
	memset(p, 0, 64);
	*n = size;
	return b;
}

/*
 * SmackOpen then SmackClose on the movies of VIDEO.HQR, their headers
 * changed as smkmovies changes them, their trees absent at random, the
 * frames' sizes past the first at random or at 4 KB's multiples, the
 * first's at random within 4 KB, radmalloc failing from one of the
 * open's calls on or at it alone
 */
static void
opens(void)
{
	static const S32 mspfs[] = { 0, 1, -1, 2, -2, 1000, 1001, 3000, -100000, -100001, -6666, -6250, -9091 };
	Movie m, mm;
	Conf c;
	U32 t, i, k, r, nf, last, total;
	int ok;
	char what[64];

	if (!openhqr())
		return;
	savevars();
	arenafill();
	patch(1);
	for (t = 0; t < Nopens; t++) {
		i = rnd() % nhqr;
		if (!readmovie(i, &m) || m.b == NULL || m.sizes == NULL || m.n > 8<<20) {
			freemovie(&m);
			continue;
		}
		drawconf(&c, &m, i);
		c.served = 0;
		r = rnd();
		nf = r % 4 == 0 ? 1 + r/4 % m.frames : r % 4 == 1 ? 1 : m.frames;
		memset(&mm, 0, sizeof mm);
		r = rnd();
		if (r % 32 == 0) {
			nf = Nlong;
			c.ring = 0;
		}
		mm.b = nf == Nlong ? longmovie(&m, nf, &mm.n) : rebuild(&m, nf, c.ring, r % 8 == 1 ? 1 + r/8 % 16 : 0, &mm.n);
		if (mm.b == NULL || !parsemovie(&mm) || mm.sizes == NULL) {
			fail("out of memory");
			freemovie(&mm);
			freemovie(&m);
			break;
		}
		if (nf == Nlong) {
			/* the scan's second of 100000 frames, two windows */
			c.flags &= ~(SMACKPRELOADALL | SMACKFRAMERATE);
			c.framerate = 0;
			c.extra = 0x2000;
			c.served = 0;
			put32(mm.b + 16, 0);
			fbase = c.named ? 0 : hqroffs[i] + 10;
			snprintf(what, sizeof what, "smkopen: case %u, movie %u, long", t, i);
			ok = movierun(&mm, &c, 0, what);
			freemovie(&mm);
			freemovie(&m);
			if (!ok)
				break;
			continue;
		}
		retouch(&mm, &c);
		r = rnd();
		if (r % 4 == 0) {
			c.setmspf = 1;
			c.mspf = mspfs[r/4 % nelem(mspfs)];
			put32(mm.b + 16, (U32)c.mspf);
		}
		offwindow(&mm, &c);
		for (k = 1; k < nf; k++) {
			r = rnd();
			if (r % 2)
				put32(mm.b + 104 + 4*k, r % 8 == 1 ? 0x1000 * (1 + r/8 % 16) : 4*(1 + r/8 % 0x8000));
		}
		r = rnd();
		if (r % 8 == 0) {
			/* a first frame of 4 KB or less, its types 0, which the open's first read may hold whole */
			put32(mm.b + 104, 4*(1 + r/8 % 0x400));
			mm.b[104 + 4*(nf + c.ring)] = 0;
		}
		r = rnd();
		last = nf - 1 + c.ring;
		if (r % 16 == 0 && last < persecond(&mm, &c)) {
			/* every frame of 0 bytes, its types 0, where a second holds them all */
			for (k = 0; k <= last; k++) {
				put32(mm.b + 104 + 4*k, 0);
				mm.b[104 + 4*(nf + c.ring) + k] = 0;
			}
		} else if ((r % 16 == 1 || r % 16 == 2) && last >= persecond(&mm, &c) + 2) {
			/*
			 * the frames past the first of one size, the scan's
			 * seconds tied, or of 0 bytes, their types 0, but for a
			 * key frame of 0 bytes, the busiest second's 1 byte
			 */
			for (k = 1; k <= last; k++) {
				put32(mm.b + 104 + 4*k, r % 16 == 1 ? 4*(1 + r/16 % 0x1000) : 0);
				if (r % 16 == 2)
					mm.b[104 + 4*(nf + c.ring) + k] = 0;
			}
			if (r % 16 == 2)
				put32(mm.b + 104 + 4*(1 + r/16 % (last - 1)), 1);
		}
		for (k = 0, total = 0; k < nf; k++)
			total += get32(mm.b + 104 + 4*k);
		r = rnd();
		if (r % 4 == 0) {
			c.failat = 1 + r/4 % 24;
			c.failone = r/(1u<<20) % 4 == 0;
		}
		r = rnd();
		if (r % 8 == 0)
			c.extra = 0x1000 * (r/8 % 64) + r/512 % 3 - 1;
		else if (r % 8 == 1)
			c.extra = total*4/5 + 0x1000 * (r/8 % 3) - 0x1000;
		else if (r % 8 == 2 && !(c.flags & SMACKPRELOADALL)) {
			/* the frames' bytes 5 times a 4 KB multiple, their four fifths the extra buffer's */
			k = (5*0x400 - total % (5*0x400)) % (5*0x400);
			put32(mm.b + 104 + 4*(nf - 1), get32(mm.b + 104 + 4*(nf - 1)) + k);
			total += k;
			c.extra = total*4/5 + (r/8 % 3) - 1;
		}
		r = rnd();
		if (r % 16 == 0)
			mm.b[r/16 % 4] ^= 1 + r/64 % 255;
		fbase = c.named ? 0 : hqroffs[i] + 10;
		if (!c.named && r/32768 % 4 == 0)
			fbase = 0x10000 - (mm.first - mm.b) % 0x1000 + 0x1000 * (r/131072 % 16);
		if (!c.named && r/32768 % 4 == 1 && m.n > 4400000) {
			c.flags |= SMACKPRELOADALL | SMACKSIMULATE;
			c.slow = 1000000 + r/131072 % 1000000;
		}
		if (!c.named && r/32768 % 8 == 2)
			c.handle = 1;
		snprintf(what, sizeof what, "smkopen: case %u, movie %u", t, i);
		ok = movierun(&mm, &c, 0, what);
		freemovie(&mm);
		freemovie(&m);
		if (!ok)
			break;
	}
	patch(0);
	restorevars();
}

/*
 * smkmss.asm's routines on both sides over MSS, each side's own, the
 * tracks and their buffers at one address in both arenas, as smkc
 * would hold them
 */
enum
{
	Nmssround = 32,	/* smkmss's rounds, each on MSS started anew */
	Nmssop = 200,	/* the operations of a round */
	Nslot = 7,	/* the tracks of a video */
	Nring = 0x40000,	/* the bytes of a track's ring at most */
};

static Smktrack	*mtracks[Nslot];	/* a round's tracks, at one address on both sides, or NULL */
static int	mplaying[Nslot];	/* those L8b860 started */
static U32	mnow;	/* the time of mclock */
static int	mhalf;	/* the half buffer the driver plays next */
static U8	mjunk[0x200];	/* a driver's image MSS refuses */

/* the clock of both sides where a test sets it: mnow */
static U32
mclock(void)
{
	return mnow;
}

/* the image's long at the symbol name, and one set */
static uint32_t
mget(char *name)
{
	uint32_t v;

	memcpy(&v, (void*)isym(name), 4);
	return v;
}

static void
mset(char *name, uint32_t v)
{
	memcpy((void*)isym(name), &v, 4);
}

/*
 * The image's routine name of smkmss called as Pascal calls it, its n
 * arguments in their order, its arena shown and the test's PC its own
 */
static uint32_t
mcall(char *name, int n, uint32_t a0, uint32_t a1, uint32_t a2)
{
	uint32_t v;

	side(0);
	mssimage(1);
	v = asmp(name, n, a0, a1, a2);
	mssimage(0);
	side(1);
	return v;
}

/* the digital driver served on both sides, straight or through IRQ 0 and the timers */
static void
mserve(int irq)
{
	side(0);
	mssdigserve(0, mhalf, irq);
	side(1);
	mssdigserve(1, mhalf, irq);
	mhalf ^= 1;
}

/* where side s's arena holds track t */
static Smktrack*
mview(int s, Smktrack *t)
{
	return view(s, t);
}

/* the slot of track t among a round's, Nslot for NULL, Nslot+1 for another */
static U32
mslot(Smktrack *t)
{
	U32 k;

	if (t == NULL)
		return Nslot;
	for (k = 0; k < Nslot; k++)
		if (mtracks[k] == t)
			return k;
	return Nslot + 1;
}

/* the address of function f, as the image holds it */
static uint32_t
mfunc(U32 (*f)(void))
{
	return (uint32_t)(uintptr_t)f;
}

/*
 * Whether smkmss's tracks agree on both sides: the first playing, their
 * numbers and the bytes of their rings and buffers, digested, and the
 * arenas whole, the handles of the samples aside, each side's own
 */
static int
msametracks(char *what)
{
	Smktrack *t, *v[2];
	void *smp[2][Nslot];
	U32 st[2][18], h[2];
	int k, s, ok;

	h[0] = mslot((Smktrack*)(uintptr_t)mget("Ld08e0"));
	h[1] = mslot(Ld08e0);
	if (!cmp(&h[0], &h[1], sizeof h[1])) {
		fail("%s: the first track playing is %u, want %u", what, h[1], h[0]);
		return 0;
	}
	for (k = 0; k < Nslot; k++) {
		t = mtracks[k];
		if (t == NULL)
			continue;
		for (s = 0; s < 2; s++) {
			v[s] = mview(s, t);
			st[s][0] = v[s]->bytes;
			st[s][1] = v[s]->persec;
			st[s][2] = v[s]->size;
			st[s][3] = v[s]->total;
			st[s][4] = mslot(v[s]->next);
			st[s][5] = v[s]->half;
			st[s][6] = v[s]->rate;
			st[s][7] = v[s]->none;
			st[s][8] = v[s]->bits16;
			st[s][9] = v[s]->stereo;
			st[s][10] = v[s]->behind;
			st[s][11] = v[s]->sent;
			st[s][12] = v[s]->minbuf;
			st[s][13] = v[s]->queued;
			st[s][14] = v[s]->since;
			st[s][15] = (U32)(v[s]->out - v[s]->ring);
			st[s][16] = (U32)(v[s]->in - v[s]->ring);
			st[s][17] = mplaying[k] ? (U32)(v[s]->buf[1] - v[s]->buf[0]) : 0;
		}
		if (!cmp(st[0], st[1], sizeof st[1])) {
			fail("%s: track %d differs from the image's", what, k);
			return 0;
		}
		if (!cmp(view(0, v[1]->ring), view(1, v[1]->ring), v[1]->size)
		|| (mplaying[k] && !cmp(view(0, v[1]->buf[0]), view(1, v[1]->buf[0]), 2*v[1]->half))) {
			fail("%s: track %d's sound differs from the image's", what, k);
			return 0;
		}
	}
	if (replaying)
		return 1;
	for (k = 0; k < Nslot; k++)
		for (s = 0; s < 2; s++) {
			smp[s][k] = NULL;
			if (mtracks[k] != NULL && mplaying[k]) {
				v[s] = mview(s, mtracks[k]);
				smp[s][k] = v[s]->sample;
				v[s]->sample = NULL;
			}
		}
	ok = samearena(what);
	for (k = 0; k < Nslot; k++)
		for (s = 0; s < 2; s++)
			if (mtracks[k] != NULL && mplaying[k])
				mview(s, mtracks[k])->sample = smp[s][k];
	return ok;
}

/* whether both sides agree after what: smkmss's data and the hooks, the tracks, and MSS's driver and samples */
static int
msame(char *what)
{
	return samevars(what) && msametracks(what) && mssdigsame(what);
}

/*
 * smkmss's data and Smacker's hooks 0 on both sides, as the game starts,
 * but the check's at times, which SmackSoundUseMSS clears
 */
static void
mzero(void)
{
	static char *names[] = {
		"Ld08e0", "Ld08e4", "Ld08e8", "Ld08ec", "Ld08f0", "L11fc10", "L11fc14",
		"L11fc18", "L11fc1c", "L11fc20", "L11fc30", "Lcf914", "Lcf918", "Lcf91c",
		"Lcf920", "L11f910", "L11f914", "L11f918", "L11f91c",
	};
	size_t i;
	U32 v;

	for (i = 0; i < nelem(names); i++)
		mset(names[i], 0);
	Ld08e0 = NULL;
	Ld08e4 = NULL;
	Ld08e8 = 0;
	Ld08ec = NULL;
	Ld08f0 = NULL;
	L11fc10 = NULL;
	L11fc14 = NULL;
	L11fc18 = 0;
	L11fc1c = 0;
	L11fc20 = 0;
	L11fc30 = NULL;
	Lcf914 = NULL;
	Lcf918 = NULL;
	Lcf91c = NULL;
	Lcf920 = NULL;
	L11f910 = NULL;
	L11f914 = NULL;
	L11f918 = NULL;
	L11f91c = NULL;
	v = rnd();
	if (v % 2) {
		mset("Lcf91c", v);
		Lcf91c = (U8 (*)(Smktrack*))(uintptr_t)v;
	}
}

/*
 * The drivers' images of L8b860 set on both sides: before the k-th one
 * MSS refuses, the k-th the test's, those after either, the first
 * absent at times, their use off at times
 */
static void
mimages(int k)
{
	void *img, *p[3];
	uint32_t n;
	U32 use;
	int i;

	img = mssdigimage(&n);
	rndbytes(mjunk, sizeof mjunk);
	for (i = 0; i < 3; i++) {
		p[i] = rnd() % 4 == 0 ? (void*)mjunk : img;
		if (i < k)
			p[i] = mjunk;
		else if (i == k)
			p[i] = img;
	}
	if (rnd() % 8 == 0)
		p[0] = NULL;
	use = rnd() % 8 != 0;
	Ld08e8 = use;
	Ld08ec = p[0];
	L11fc14 = p[1];
	L11fc10 = p[2];
	L11fc18 = (S32)n;
	L11fc1c = (S32)n;
	L11fc20 = (S32)n;
	mset("Ld08e8", use);
	mset("Ld08ec", a32(p[0]));
	mset("L11fc14", a32(p[1]));
	mset("L11fc10", a32(p[2]));
	mset("L11fc18", n);
	mset("L11fc1c", n);
	mset("L11fc20", n);
}

/*
 * Track k made on both sides as L6e9f0 makes one, at a rate and in a
 * format drawn at random, its ring of 8 KB to Nring bytes, then started
 * by L8b860 on both, radmalloc refusing its buffers at times: 0 at a
 * difference. The rate stays below 32768,
 * where MSS's least buffer, the rate times up to 65536 in 32 bits,
 * stays within them.
 */
static int
mstart(int k, char *what)
{
	static const U32 edges[] = { 1, 2, 3, 4000, 8000, 11025, 22050, 32767 };
	Smktrack tr, *t[2];
	U8 *ring[2];
	uint32_t a, c;
	U32 v, size, flags;
	int s, refuse, one;

	memset(&tr, 0, sizeof tr);
	v = rnd();
	tr.rate = v % 8 == 0 ? edges[v/8 % nelem(edges)] : 4000 + v/8 % 28768;
	v = rnd();
	tr.stereo = v & 1;
	tr.bits16 = v >> 1 & 1;
	tr.persec = (tr.bits16 + 1) * tr.rate * (tr.stereo + 1);
	size = 0x2000 + 0x1000*(rnd() % (Nring/0x1000 - 1));
	tr.size = size;
	tr.perframe = rnd();
	tr.due = tr.persec << 9;
	if (rnd() % 4 == 0)
		tr.sent = rnd();
	if (rnd() % 4 == 0)
		tr.queued = rnd();
	tr.half = rnd();
	tr.minbuf = rnd();
	tr.next = (Smktrack*)(uintptr_t)rnd();
	tr.sample = (void*)(uintptr_t)rnd();
	flags = rnd();
	for (s = 1; s >= 0; s--) {
		if (s == 0 && replaying)
			break;
		side(s);
		t[s] = radmalloc(sizeof tr);
		ring[s] = radmalloc(size);
		if (t[s] == NULL || ring[s] == NULL) {
			side(1);
			fail("%s: no memory", what);
			return 0;
		}
	}
	side(1);
	tr.ring = ring[1];
	tr.end = ring[1] + size;
	tr.out = ring[1];
	tr.in = ring[1];
	tr.buf[0] = ring[1];
	tr.buf[1] = ring[1];
	for (s = 1; s >= 0; s--) {
		if (s == 0 && replaying)
			break;
		memcpy(mview(s, t[1]), &tr, sizeof tr);
	}
	mtracks[k] = t[1];
	mplaying[k] = 0;
	mssblock(0, t[1], sizeof tr);
	mssblock(1, t[1], sizeof tr);
	refuse = rnd() % 16 == 0;
	one = failone;
	if (refuse) {
		/* radmalloc refuses the buffers on both sides */
		failat[0] = ncalls[0];
		failat[1] = ncalls[1];
		failone = 1;
	}
	a = mcall("L8b860", 2, a32(t[1]), flags, 0) & 0xff;
	c = L8b860(t[1], flags);
	failat[0] = 0xffffffff;
	failat[1] = 0xffffffff;
	failone = one;
	if (!same(&a, &c, 4)) {
		fail("%s: L8b860 starts track %d at %u Hz: %u, want %u", what, k, tr.rate, c, a);
		return 0;
	}
	if (c) {
		mplaying[k] = 1;
		for (s = 0; s < 2; s++) {
			mssblock(s, mview(1, t[1])->buf[0], mview(1, t[1])->half);
			mssblock(s, mview(1, t[1])->buf[1], mview(1, t[1])->half);
		}
	}
	if (mours == NULL && Ld08e4 != NULL && Ld08e4 != (void*)(intptr_t)-1) {
		mours = Ld08e4;
		mdig = mget("Ld08e4");
		mssdigset(mdig, mours);
	}
	return msame(what);
}

/* track k freed on both sides as smkc frees it, the handle of its sample cleared first */
static void
mfree(int k)
{
	Smktrack *t, *v;
	int s;

	t = mtracks[k];
	for (s = 1; s >= 0; s--) {
		if (s == 0 && replaying)
			break;
		side(s);
		v = mview(s, t);
		v->sample = NULL;
		radfree(v->ring);
		radfree(t);
	}
	side(1);
	mtracks[k] = NULL;
	mplaying[k] = 0;
}

/*
 * Sound into track k's ring on both sides alike, from in on and round
 * its end, as L6d9b0 puts a frame's: at times none, or as much as takes
 * the ring to 3, 4 or 5 bytes, or to MSS's least buffer or a byte past
 */
static void
mfeed(int k)
{
	Smktrack *t, *v;
	U8 *r;
	U32 n, x, y, w, i, want;
	int s;

	t = mtracks[k];
	v = mview(1, t);
	x = rnd();
	n = rnd() % (v->size - v->bytes + 1);
	if (x % 8 == 0)
		n = 0;
	else if (x % 8 == 1) {
		want = x/8 % 5 < 3 ? 3 + x/8 % 5 : v->minbuf + x/8 % 5 - 3;
		n = 0;
		if (want > v->bytes && want <= v->size)
			n = want - v->bytes;
	}
	x = rnd() | 1;
	for (s = 1; s >= 0; s--) {
		if (s == 0 && replaying)
			break;
		v = mview(s, t);
		r = view(s, v->ring);
		w = (U32)(v->in - v->ring);
		y = x;
		for (i = 0; i < n; i++) {
			y ^= y << 13;
			y ^= y >> 17;
			y ^= y << 5;
			r[w] = (U8)(y >> 24);
			if (++w == v->size)
				w = 0;
		}
		v->in = v->ring + w;
		v->bytes += n;
		v->total += n;
		v->none = n == 0;
	}
}

/*
 * A volume or pan of Smacker's: within 0x10000, or at an edge of
 * smkmss's scales, of the roundings of its divisions, of 32 bits for
 * its products with 1270, or of 32 bits
 */
static U32
mlevel(void)
{
	static const U32 edges[] = {
		0, 1, 0x7fff, 0x8000, 0x8001, 0xffff, 0x10000, 0x10001, 16642, 24640, 32638,
		3381874, 3381875, 6763748, 0x7fffffff, 0xffffffff,
	};
	U32 v;

	v = rnd();
	if (v % 4 == 0)
		return edges[v/4 % nelem(edges)];
	return v/4 % 0x10001;
}

/*
 * L8bad0 on both sides at the edge of its division's 32 bits, track k's
 * clock begun at most 3 ms short of it, at times with the bytes queued
 * those the quotient gives, both sides' clock mclock the while, and
 * compared before the clock's start goes back: 0 at a difference
 */
static int
medge(int k, char *what)
{
	Smktrack *t;
	U32 (*f)(void);
	uint64_t dmax, q;
	uint32_t a, c, img;
	U32 d, since;
	int s, ok;

	t = mtracks[k];
	a = mcall("L8b7a0", 0, 0, 0, 0);
	c = L8b7a0();
	if (!same(&a, &c, 4)) {
		fail("%s: L8b7a0 gives %u, want %u", what, c, a);
		return 0;
	}
	mnow = c;
	dmax = (((uint64_t)1000 << 32) - 1) / mview(1, t)->persec;
	d = rnd();
	if (dmax <= 0xffffffff)
		d = (U32)dmax - d % 4;
	since = mview(1, t)->since;
	q = (uint64_t)mview(1, t)->persec * d / 1000;
	for (s = 0; s < 2; s++) {
		mview(s, t)->since = mnow - d;
		if (q <= 0xffffffff && d % 2)
			mview(s, t)->queued = (U32)q;
	}
	img = mget("Ld08f0");
	f = Ld08f0;
	mset("Ld08f0", mfunc(mclock));
	Ld08f0 = mclock;
	a = mcall("L8bad0", 1, a32(t), 0, 0);
	c = L8bad0(t);
	ok = same(&a, &c, 4);
	if (!ok)
		fail("%s: L8bad0 of track %d at %u ms gives %u, want %u", what, k, d, c, a);
	else
		ok = msame(what);
	mset("Ld08f0", img);
	Ld08f0 = f;
	for (s = 0; s < 2; s++)
		mview(s, t)->since = since;
	return ok;
}

/*
 * An operation of smkmss on both sides drawn at random, then both
 * compared: track k started, fed, served, its position read, at the
 * edge of the division too, its volume and pan set, reset, ended,
 * SmackSoundUseMSS called again, the driver served, the clock read.
 * A track L8b860 refused is freed. 0 at a difference.
 */
static int
mop(char *what)
{
	Smktrack *t, dummy;
	uint32_t a, c;
	U32 r, vol, pan;
	int k;

	k = rnd() % Nslot;
	t = mtracks[k];
	r = rnd() % 32;
	if (t == NULL) {
		if (r < 14)
			return mstart(k, what);
		if (r < 16) {
			if (Ld08e0 != NULL)
				r = 18;
			else {
				/* with the list of tracks playing empty, L8b7b0 returns at once */
				memset(&dummy, 0, sizeof dummy);
				mcall("L8b7b0", 1, a32(&dummy), 0, 0);
				L8b7b0(&dummy);
				return msame(what);
			}
		}
	} else if (!mplaying[k]) {
		mfree(k);
		return msame(what);
	}
	a = 0;
	c = 0;
	switch (r) {
	case 0: case 1: case 2: case 3: case 4: case 5:
		mfeed(k);
		break;
	case 6: case 7: case 8:
		mcall("L8bb20", 0, 0, 0, 0);
		L8bb20();
		break;
	case 9: case 10:
		a = mcall("L8bad0", 1, a32(t), 0, 0);
		c = L8bad0(t);
		break;
	case 11:
		return medge(k, what);
	case 12: case 13:
		vol = mlevel();
		pan = mlevel();
		mcall("L8b720", 3, a32(t), vol, pan);
		L8b720(t, vol, pan);
		break;
	case 14:
		mcall("L8b830", 1, a32(t), 0, 0);
		L8b830(t);
		break;
	case 15:
		mcall("L8b7b0", 1, a32(t), 0, 0);
		L8b7b0(t);
		mfree(k);
		break;
	case 16: case 17:
		if (rnd() % 2) {
			mset("Ld08f0", 0);
			Ld08f0 = NULL;
		}
		a = mcall("SMACKSOUNDUSEMSS", 1, mdig, 0, 0) & 0xff;
		c = SmackSoundUseMSS(mours);
		break;
	case 29: case 30: case 31:
		a = mcall("L8b7a0", 0, 0, 0, 0);
		c = L8b7a0();
		break;
	default:
		mserve(r >= 26);
		break;
	}
	if (!same(&a, &c, 4)) {
		fail("%s: operation %u gives %u, want %u", what, r, c, a);
		return 0;
	}
	return msame(what);
}

/*
 * A round's end: ours alone where L8bad0's division passes 32 bits,
 * which faults in the assembly, then each track ended and freed on both
 * sides: 0 at a difference
 */
static int
mend(char *what)
{
	Smktrack *t, *head, *v;
	U32 (*f)(void);
	uint64_t dmax;
	uint32_t c, want, fixed;
	U32 since;
	int k;

	for (k = 0; k < Nslot; k++) {
		t = mtracks[k];
		if (t == NULL || !mplaying[k] || mview(1, t)->persec <= 1000)
			continue;
		v = mview(1, t);
		head = Ld08e0;
		f = Ld08f0;
		since = v->since;
		Ld08e0 = NULL;
		Ld08f0 = mclock;
		dmax = (((uint64_t)1000 << 32) - 1) / v->persec;
		v->since = rnd() | 1;
		mnow = v->since + (U32)dmax + 1 + rnd() % (0xffffffff - (U32)dmax);
		want = v->sent + v->queued;
		fixed = smkfixed;
		c = L8bad0(t);
		c = c == want && v->since == 0 && smkfixed == fixed + 1;
		v->since = since;
		Ld08e0 = head;
		Ld08f0 = f;
		want = 1;
		if (!same(&want, &c, 4)) {
			fail("%s: L8bad0 of track %d past its division's 32 bits gives other than its bytes queued", what, k);
			return 0;
		}
		break;
	}
	for (k = 0; k < Nslot; k++) {
		t = mtracks[k];
		if (t == NULL)
			continue;
		if (mplaying[k]) {
			mcall("L8b7b0", 1, a32(t), 0, 0);
			L8b7b0(t);
		}
		mfree(k);
		if (!msame(what))
			return 0;
	}
	return 1;
}

/*
 * smkmss: in each round MSS started on both sides, its digital driver
 * installed, or left to L8b860 to install from the images, then
 * SmackSoundUseMSS and random operations on up to 7 tracks
 */
static void
mssplay(void)
{
	char what[80];
	uint32_t a, c;
	int round, op, images, up;

	savevars();
	arenafill();
	patch(1);
	mhalf = 0;
	up = 0;
	for (round = 0; round < Nmssround; round++) {
		snprintf(what, sizeof what, "smkmss: round %d", round);
		arenareset();
		memset(mtracks, 0, sizeof mtracks);
		memset(mplaying, 0, sizeof mplaying);
		images = round % 4 == 3;
		mdig = 0;
		mours = NULL;
		if (!mssdigup(!images, &mdig, &mours))
			break;
		up = 1;
		mzero();
		if (images)
			mimages(round/4 % 4);
		a = mcall("SMACKSOUNDUSEMSS", 1, mdig, 0, 0) & 0xff;
		c = SmackSoundUseMSS(mours);
		if (!same(&a, &c, 4)) {
			fail("%s: SmackSoundUseMSS gives %u, want %u", what, c, a);
			break;
		}
		if (!msame(what))
			break;
		for (op = 0; op < Nmssop; op++) {
			snprintf(what, sizeof what, "smkmss: round %d, operation %d", round, op);
			if (!mop(what))
				break;
		}
		if (op < Nmssop || !mend(what))
			break;
		mssdigdown();
		up = 0;
	}
	if (up)
		mssdigdown();
	mdig = 0;
	mours = NULL;
	patch(0);
	restorevars();
}

Test asmktests[] = {
	{ "smkdata", data, NULL },
	{ "smkrows", rows, NULL },
	{ "smkrects", rectangles, NULL },
	{ "smksound", sounds, NULL },
	{ "smkrings", rings, NULL },
	{ "smkapi", api, NULL },
	{ "smkpalette", palettes, NULL },
	{ "smkstate", states, NULL },
	{ "smkread", reads, NULL },
	{ "smktrees", trees, NULL },
	{ "smkvideo", videos, "VIDEO/VIDEO.HQR" },
	{ "smkmovies", movies, "VIDEO/VIDEO.HQR" },
	{ "smkopen", opens, "VIDEO/VIDEO.HQR" },
	{ "smkcorrupt", corrupt, "VIDEO/VIDEO.HQR" },
	{ "smkmss", mssplay, NULL },
};
int nasmktests = nelem(asmktests);
