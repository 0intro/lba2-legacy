#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "abi.h"
#include "asmoracle.h"

/*
 * The tests of sys/watcom.c, Watcom 10.6's library as the game runs it,
 * against LBA2.DOS's:
 *
 *	rand	srand on random seeds, 0 and 1, then rand a thousand times
 *	qsort	arrays of 0 to 60 elements and some to 2000, elements of 1 to
 *		16 bytes at each alignment, their keys of up to 4 bytes among
 *		few values: the comparisons made, in order, and the elements'
 *		last order
 */

int	watcomrand(void);
void	watcomsrand(unsigned);
void	watcomqsort(void*, size_t, size_t, int (*)(const void*, const void*));

enum
{
	Nseq = 1<<16,	/* the comparisons a sort records */
	Pivot = -1,	/* a comparison's operand outside the array: qsort's copy of the pivot */
};

/* the comparisons of a sort: the operands' offsets in the array, Pivot outside it */
typedef struct Seq Seq;

struct Seq
{
	int32_t	off[Nseq][2];
	int	n;
};

static Seq	seqs[2];
static Seq	*seq;	/* the sort's that runs */
static const uint8_t	*seqbase, *seqend;
static size_t	keylen;	/* the bytes of an element's key, its first */

static int32_t
offset(const void *p)
{
	const uint8_t *b;

	b = p;
	return b >= seqbase && b < seqend ? (int32_t)(b - seqbase) : Pivot;
}

/* The comparison both sorts make: the elements' keys, recorded. */
int
cmpkey(const void *a, const void *b)
{
	if (seq->n < Nseq) {
		seq->off[seq->n][0] = offset(a);
		seq->off[seq->n][1] = offset(b);
	}
	seq->n++;
	return memcmp(a, b, keylen);
}

#ifndef REPLAY
void	cmpstub(void);

/* cmpkey as the image's qsort calls it: a in EAX, b in EDX, the other registers kept */
__asm__(
	".text\n"
	"cmpstub:\n"
	"	pushl %ecx\n"
	"	pushl %edx\n"
	"	pushl %edx\n"
	"	pushl %eax\n"
	"	call cmpkey\n"
	"	addl $8, %esp\n"
	"	popl %edx\n"
	"	popl %ecx\n"
	"	ret\n"
);
#else
static void
cmpstub(void)
{
}
#endif

static void
randtest(void)
{
	static const uint32_t seeds[] = { 0, 1, 0xffffffff, 0x80000000 };
	uint32_t s;
	int32_t a, c;
	Regs r;
	int k, i;

	for (k = 0; k < 1000; k++) {
		s = k < (int)nelem(seeds) ? seeds[k] : rnd();
		regsinit(&r);
		r.eax = s;
		regcall(sym("srand_"), &r);
		watcomsrand(s);
		for (i = 0; i < 1000; i++) {
			regsinit(&r);
			regcall(sym("rand_"), &r);
			a = (int32_t)r.eax;
			c = watcomrand();
			if (!same(&a, &c, sizeof c)) {
				fail("rand after srand(%#x), draw %d: %d, want %d", s, i, c, a);
				return;
			}
		}
	}
	regsinit(&r);
	r.eax = 1;
	regcall(sym("srand_"), &r);
	watcomsrand(1);
}

/* One sort of n elements of size bytes, their keys below nkeys, at offset align of the buffers. */
static int
sortone(uint8_t *abuf, uint8_t *cbuf, size_t n, size_t size, unsigned nkeys, unsigned align)
{
	uint8_t *a, *c;
	size_t i, j;
	Regs r;
	int k;

	a = abuf + align;
	c = cbuf + align;
	keylen = size < 4 ? size : 4;
	for (i = 0; i < n; i++)
		for (j = 0; j < size; j++)
			a[i*size + j] = (uint8_t)(j < keylen ? rnd() % nkeys : rnd());
	memcpy(c, a, n*size);
	seq = &seqs[0];
	seq->n = 0;
	seqbase = a;
	seqend = a + n*size;
	regsinit(&r);
	r.eax = (uint32_t)(uintptr_t)a;
	r.edx = (uint32_t)n;
	r.ebx = (uint32_t)size;
	r.ecx = (uint32_t)(uintptr_t)cmpstub;
	regcall(sym("qsort_"), &r);
	seq = &seqs[1];
	seq->n = 0;
	seqbase = c;
	seqend = c + n*size;
	watcomqsort(c, n, size, cmpkey);
	if (!same(&seqs[0].n, &seqs[1].n, sizeof seqs[1].n)) {
		fail("qsort of %zu elements of %zu bytes at %u: %d comparisons, want %d", n, size, align, seqs[1].n, seqs[0].n);
		return 0;
	}
	k = seqs[1].n < Nseq ? seqs[1].n : Nseq;
	if (!same(seqs[0].off, seqs[1].off, k * sizeof seqs[1].off[0])) {
		fail("qsort of %zu elements of %zu bytes at %u: the comparisons differ", n, size, align);
		return 0;
	}
	if (!same(a, c, n*size)) {
		fail("qsort of %zu elements of %zu bytes at %u: the order differs", n, size, align);
		return 0;
	}
	return 1;
}

static void
qsorttest(void)
{
	static const size_t sizes[] = { 1, 2, 3, 4, 5, 6, 8, 12, 16 };
	static uint32_t abuf[2000*4 + 1], cbuf[2000*4 + 1];	/* words, so that align is the alignment on every host */
	size_t n, size;
	unsigned nkeys, align;
	int k;

	for (k = 0; k < 20000; k++) {
		n = k % 50 == 0 ? (size_t)rndin(61, 2000) : (size_t)rndin(0, 60);
		size = sizes[rnd() % nelem(sizes)];
		nkeys = rnd() % 2 == 0 ? (unsigned)rndin(1, 2) : 256;
		align = rnd() % 4;
		if (!sortone((uint8_t*)abuf, (uint8_t*)cbuf, n, size, nkeys, align))
			return;
	}
}

Test awatcomtests[] = {
	{ "rand", randtest, NULL },
	{ "qsort", qsorttest, NULL },
};
int nawatcomtests = nelem(awatcomtests);
