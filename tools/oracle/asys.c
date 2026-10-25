#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <system/adeline.h>
#include <system/chooser.h>
#include <system/fastcpy.h>
#include <system/lz.h>
#include "abi.h"
#include "asmoracle.h"
#include "thunks.h"

/*
 * The tests of lib386/system's assembly:
 *
 *	fastcpy	FastCopyI, F and M on random lengths, the copy apart from
 *		its source or over it, a few bytes off, F with doubles of
 *		every kind under each control word of cws, and FastCopy
 *		through Chooser for each CPU of cpus
 *	lz	ExpandLZ on random streams of every shortest copy, below 0
 *		and with bits past its byte among them, into another buffer
 *		or in place, from the end of the buffer it fills, as the game
 *		expands an entry of its HQR files, its patched byte compared,
 *		streams whose last copy runs past the size, and sizes of 0
 *	lzdata	ExpandLZ on every packed entry of the game's HQR files
 */

enum
{
	Guard = 4096,	/* bytes about each buffer, which no routine may write */
	Nbuf = 1<<20,	/* the bytes of a buffer the tests copy or expand into */
	Recover = 512,	/* lz.h's RECOVER_AREA */
};

extern U8	patch_PatchBlockSize;

/* the 387's control words the game runs with, and some it might, as a3d.c's */
static const uint16_t	cws[] = { 0x037f, 0x027f, 0x0f7f, 0x007f, 0x077f, 0x0b7f };

typedef struct Cpu Cpu;

/* a CPU as cpu.asm finds it, as a3d.c's: signature, feature flags */
struct Cpu
{
	char	*name;
	uint32_t	sig;
	uint32_t	flags;
};

static const Cpu cpus[] = {
	{ "Pentium MMX", 1<<16 | 1<<14 | 5<<8, 1<<23 },
	{ "Pentium", 1<<16 | 1<<14 | 5<<8, 0 },
	{ "486DX", 1<<16 | 1<<14 | 4<<8, 0 },
	{ "Pentium without FPU", 1<<16 | 5<<8, 0 },
	{ "K6", 3<<16 | 1<<14 | 5<<8, 1<<23 },
	{ "K5", 3<<16 | 1<<14 | 5<<8, 0 },
	{ "6x86MX", 2<<16 | 1<<14 | 6<<8, 1<<23 },
};

/* The CPU of both sides, the image's and ours. */
static void
setcpu(uint32_t sig, uint32_t flags)
{
	memcpy((void*)sym("ProcessorSignature"), &sig, 4);
	memcpy((void*)sym("ProcessorFeatureFlags"), &flags, 4);
	cpuwords(sig, flags);
}

/* n random bytes at p */
static void
rndfill(void *p, size_t n)
{
	uint8_t *b;
	uint32_t v;

	for (b = p; n >= 4; n -= 4, b += 4) {
		v = rnd();
		memcpy(b, &v, 4);
	}
	for (; n > 0; n--)
		*b++ = (uint8_t)rnd();
}

/*
 * The bits of random doubles into the n bytes at p, a long apart: any,
 * or of a kind the 387 treats apart, a signaling NaN among them. They
 * stay in integers.
 */
static void
rnddoubles(uint8_t *p, size_t n)
{
	static const uint32_t special[][2] = {
		{ 0, 0 }, { 0, 0x7ff00000 }, { 0, 0x7ff80000 }, { 1, 0x7ff00000 },
		{ 0, 0x7ff40000 }, { 0xffffffff, 0x7fffffff }, { 1, 0 }, { 0xffffffff, 0x000fffff },
		{ 0, 0x00100000 }, { 0xffffffff, 0x7fefffff },
	};
	uint32_t v[2];
	size_t i;
	int k;

	for (i = 0; i + 8 <= n; i += 4) {
		if (rnd() % 8 != 0)
			continue;
		k = rnd() % nelem(special);
		v[0] = special[k][0];
		v[1] = special[k][1] | (rnd() & 1) << 31;
		memcpy(p + i, v, sizeof v);
	}
}

/* a buffer of the tests, the image's and ours, alike, Guard bytes about each */
typedef struct Buf Buf;

struct Buf
{
	uint8_t	*a;
	uint8_t	*c;
};

/* n bytes on a boundary of 64, so that the image's buffers and ours lie alike on every host */
static uint8_t*
aligned(size_t n)
{
	uint8_t *p;

	p = malloc(n + 64);
	if (p == NULL) {
		fail("no memory for a buffer");
		exit(2);
	}
	return p + (64 - (uintptr_t)p%64);
}

/* b's first n bytes, past its guard, random and alike on both sides */
static void
newbuf(Buf *b, size_t n)
{
	if (b->a == NULL) {
		b->a = aligned(Nbuf + 2*Guard);
		b->c = aligned(Nbuf + 2*Guard);
	}
	rndfill(b->a, n + 2*Guard);
	memcpy(b->c, b->a, n + 2*Guard);
}

/* Whether b's n bytes and their guards are alike on both sides, the first apart reported. */
static int
bufsame(Buf *b, size_t n, char *what)
{
	size_t i;

	if (same(b->a, b->c, n + 2*Guard))
		return 1;
	for (i = 0; b->a[i] == b->c[i]; i++)
		;
	fail("%s: byte %ld %#x, want %#x", what, (long)i - Guard, b->c[i], b->a[i]);
	return 0;
}

/* a random length of a copy: short mostly, about the forms' steps of 8 and 16 */
static U32
rndlen(void)
{
	U32 n;

	switch (rnd() % 4) {
	case 0:
		return (U32)rndin(0, 40);
	case 1:
		return (U32)rndin(0, 4096);
	case 2:
		n = 16*(U32)rndin(1, 64);
		return n + (U32)rndin(-1, 9);
	default:
		return (U32)rndin(0, 300);
	}
}

typedef void Asmcopy(const void*, const void*, U32);

static void
fastcpy(void)
{
	static Asmcopy *asmforms[] = { asm_FastCopyI, asm_FastCopyF, asm_FastCopyM };
	static Func_FastCopy *cforms[] = { FastCopyI, FastCopyF, FastCopyM };
	static char *names[] = { "FastCopyI", "FastCopyF", "FastCopyM" };
	static Buf b;
	uintptr_t a;
	uint32_t ainit, sig, flags;
	Func_FastCopy *init;
	U32 len;
	int form, n, shift, failed, theirs, ours;
	size_t j, size;

	memcpy(&sig, (void*)sym("ProcessorSignature"), 4);
	memcpy(&flags, (void*)sym("ProcessorFeatureFlags"), 4);
	failed = 0;
	for (form = 0; form < 3; form++) {
		for (n = 0; n < 20000 && !failed; n++) {
			len = rndlen();
			shift = 0;
			if (n % 2 == 1)
				shift = rndin(-16, 16);
			size = 2*len + 64;
			newbuf(&b, size);
			if (form == 1)
				rnddoubles(b.a + Guard, size);
			memcpy(b.c, b.a, size + 2*Guard);
			fpucw = cws[n % nelem(cws)];
			x87reset();
			asmforms[form](b.a + Guard + 32 + shift, b.a + Guard + 32, len);
			cforms[form](b.c + Guard + 32 + shift, b.c + Guard + 32, len);
			if (!bufsame(&b, size, names[form])) {
				fprintf(stderr, "\tfrom %u bytes, the copy %d bytes off its source\n", len, shift);
				failed = 1;
			}
			if (form > 0 && !fpusame(names[form]))
				failed = 1;
		}
	}
	fpucw = 0x037f;
	ainit = *(uint32_t*)sym("FastCopy");
	init = FastCopy;
	for (j = 0; j < nelem(cpus) && !failed; j++) {
		setcpu(cpus[j].sig, cpus[j].flags);
		*(uint32_t*)sym("FastCopy") = ainit;
		FastCopy = init;
		len = rndlen();
		size = len + 64;
		newbuf(&b, 2*size);
		x87reset();
		asmp_FastCopy(b.a + Guard + size, b.a + Guard, len);
		FastCopy(b.c + Guard + size, b.c + Guard, len);
		a = *(uint32_t*)sym("FastCopy");
		for (theirs = 0; theirs < 3; theirs++)
			if (a == sym(names[theirs]))
				break;
		for (ours = 0; ours < 3; ours++)
			if (FastCopy == cforms[ours])
				break;
		if (!same(&theirs, &ours, sizeof ours)) {
			fail("FastCopy on %s: ours is %s, the image's %s", cpus[j].name,
				ours < 3 ? names[ours] : "none", theirs < 3 ? names[theirs] : "none");
			failed = 1;
		} else if (!bufsame(&b, 2*size, "FastCopy")) {
			fprintf(stderr, "\ton %s, from %u bytes\n", cpus[j].name, len);
			failed = 1;
		}
		if (!fpusame("FastCopy"))
			failed = 1;
	}
	*(uint32_t*)sym("FastCopy") = ainit;
	FastCopy = init;
	setcpu(sig, flags);
}

/*
 * A random stream of ExpandLZ's at p that expands to size bytes, its
 * copies of min bytes to min+15, 1 at least, min the shortest copy's
 * signed byte, and their sources within what it made, where past is set
 * a copy at times running past size, as in damaged data. It returns its
 * length.
 */
static size_t
rndlz(uint8_t *p, U32 size, int min, int past)
{
	uint8_t *q, *flags;
	S32 made, len, back, least, most;
	int bit;

	q = p;
	made = 0;
	least = __max(min, 1);
	while (made < (S32)size) {
		flags = q++;
		*flags = 0;
		for (bit = 0; bit < 8 && made < (S32)size; bit++) {
			most = __min((S32)size - made, min + 15);
			if (past && rnd() % 8 == 0)
				most = min + 15;
			if (made == 0 || most < least || rnd() % 3 == 0) {
				*flags |= 1 << bit;
				*q++ = (uint8_t)rnd();
				made++;
				continue;
			}
			len = rndin(least, most);
			back = rndin(1, __min(made, 4096));
			if (rnd() % 4 == 0)
				back = 1;
			*q++ = (uint8_t)((back - 1) << 4 | (len - min));
			*q++ = (uint8_t)((back - 1) >> 4);
			made += len;
		}
	}
	return (size_t)(q - p);
}

/*
 * ExpandLZ of the stream of packed bytes at s into size bytes, copies of
 * min bytes and more, into a buffer of its own or in place, from the end
 * of the buffer, as hqfile.c lays an entry out: whether both sides
 * agree.
 */
static int
lzone(Buf *b, const uint8_t *s, U32 size, size_t packed, U32 min, int inplace)
{
	uint8_t *as, *cs;
	size_t n;

	n = size + Recover + packed;
	newbuf(b, n);
	as = b->a + Guard + size + Recover;
	cs = b->c + Guard + size + Recover;
	if (inplace) {
		as = b->a + Guard + size - packed + Recover;
		cs = b->c + Guard + size - packed + Recover;
	}
	memcpy(as, s, packed);
	memcpy(cs, s, packed);
	asm_ExpandLZ(b->a + Guard, as, size, min);
	ExpandLZ(b->c + Guard, cs, size, min);
	if (!bufsame(b, n, "ExpandLZ") || !same((void*)(sym("ExpandLZ") + 0x3a), &patch_PatchBlockSize, 1)) {
		fprintf(stderr, "\t%u bytes from %lu, MinBloc %#x, %s\n", size, (unsigned long)packed, min,
			inplace ? "in place" : "apart");
		return 0;
	}
	return 1;
}

/* the patched byte of ExpandLZ, the image's and ours, kept and put back */
static uint8_t	lzsite[2];

static void
lzkeep(void)
{
	uint8_t *p;

	p = (uint8_t*)sym("ExpandLZ") + 0x3a;
	if (!replaying && memcmp(p - 2, "\x83\xc1", 2) != 0)
		fail("ExpandLZ+0x36: not PatchBlockSize's instruction");
	lzsite[0] = *p;
	lzsite[1] = patch_PatchBlockSize;
}

static void
lzback(void)
{
	*((uint8_t*)sym("ExpandLZ") + 0x3a) = lzsite[0];
	patch_PatchBlockSize = lzsite[1];
}

static void
lz(void)
{
	static uint8_t s[2*Nbuf/3];
	static Buf b;
	U32 size, min;
	size_t packed;
	int n;

	lzkeep();
	for (n = 0; n < 4000; n++) {
		size = (U32)rndin(1, 300);
		if (n % 8 == 0)
			size = (U32)rndin(1, 100000);
		if (n % 64 == 9)
			size = 0;
		min = 2 + n % 2;
		switch (n % 8) {
		case 3:
			min = (U32)rndin(0, 16);
			break;
		case 5:
			min = (U32)rndin(-15, -1) & 0xff;
			break;
		case 7:
			min |= rnd() & ~0xffu;
			break;
		}
		packed = rndlz(s, size, (S8)min, n % 4 == 1);
		if (!lzone(&b, s, size, packed, min, n % 2))
			break;
	}
	lzback();
}

static void
lzdata(void)
{
	static char *files[] = {
		"ANIM.HQR", "ANIM3DS.HQR", "BODY.HQR", "HOLOMAP.HQR", "LBA2.HQR", "LBA_BKG.HQR", "OBJFIX.HQR",
		"RESS.HQR", "SAMPLES.HQR", "SCENE.HQR", "SCREEN.HQR", "SPRIRAW.HQR", "SPRITES.HQR", "TEXT.HQR",
	};
	static Buf b;
	uint8_t *e;
	uint32_t size, packed;
	size_t i;
	int k, n, method;

	lzkeep();
	for (i = 0; i < nelem(files); i++) {
		n = hqrentries(files[i]);
		for (k = 0; k < n; k++) {
			if ((e = hqrpacked(files[i], k, &size, &packed, &method)) == NULL)
				continue;
			if (method == 1 || method == 2) {
				if (size + Recover + packed > Nbuf) {
					fail("%s's entry %d: %u bytes, more than the test's buffer", files[i], k, size);
					free(e);
					goto out;
				}
				if (!lzone(&b, e, size, packed, (U32)method + 1, 1)) {
					fprintf(stderr, "\t%s's entry %d\n", files[i], k);
					free(e);
					goto out;
				}
			}
			free(e);
		}
	}
out:
	lzback();
}

Test asystests[] = {
	{ "fastcpy", fastcpy, NULL },
	{ "lz", lz, NULL },
	{ "lzdata", lzdata, "ANIM.HQR ANIM3DS.HQR BODY.HQR HOLOMAP.HQR LBA2.HQR LBA_BKG.HQR OBJFIX.HQR RESS.HQR SAMPLES.HQR SCENE.HQR SCREEN.HQR SPRIRAW.HQR SPRITES.HQR TEXT.HQR" },
};
int nasystests = nelem(asystests);
