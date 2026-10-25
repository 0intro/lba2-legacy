#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <system/adeline.h>
#include <svga/logphys.h>
#include <svga/screenxy.h>
#include <svga/clip.h>
#include <svga/box.h>
#include <svga/affstr.h>
#include <svga/copybox.h>
#include <svga/clrbox.h>
#include <svga/blitbox.h>
#include <svga/vesa.h>
#include <svga/blitbov.h>
#include <svga/copybov.h>
#include <svga/cleabov.h>
#include <svga/graph.h>
#include <svga/calcmask.h>
#include <svga/mask.h>
#include <svga/copymask.h>
#include <svga/font.h>
#include <svga/cpyblock.h>
#include <svga/cpybloci.h>
#include <svga/savblock.h>
#include <svga/resblock.h>
#include <svga/scalebox.h>
#include <svga/scalespi.h>
#include <svga/scalespt.h>
#include <3d/mulmat.h>
#include "abi.h"
#include "asmoracle.h"
#include "thunks.h"

/*
 * The tests of lib386/svga's assembly:
 *
 *	mouse	BinGphMouse byte for byte
 *	clip	SetClipWindow, UnsetClipWindow, MemoClipWindow,
 *		RestoreClipWindow, SetClip, UnsetClip, MemoClip and RestoreClip
 *		on random coordinates, clips, windows and modes, their 16
 *		variables compared after each call
 *	box	Box on random boxes about random clips and screens, in random
 *		colours, every byte of the screens compared, as in each test
 *		that draws
 *	affstr	AffString on random strings in random colours and sizes of
 *		the font, every character among them
 *	copybox	CopyBoxI, F and M on random boxes of the widths each takes,
 *		between two screens of their own sizes or within one, the
 *		destination a few bytes off the source, an edge across at
 *		times from 32768, which the forms read as a word, its lines
 *		further down the screen, F under each control word of cws,
 *		CopyBoxI's patched immediates compared, and CopyBox through
 *		Chooser for each CPU of cpus on the game's boxes, their edges
 *		on multiples of 8
 *	clrbox	ClearBoxI, F and M as copybox, ClearColor any 8 bytes or as
 *		SetClearColor sets it from a random colour, and ClearBox
 *		through Chooser for each CPU
 *	blitbox	BlitBoxI, F and M from random blocks, apart from the screen
 *		or within it, onto screens of random sizes, F under each
 *		control word
 *	bov	BlitBoxVESA, CopyBoxVESA and ClearBoxVESA through Chooser for
 *		each CPU, the VESA mode linear or not: the forms of the VESA
 *		window, which the oracle stands in for (vesa.c), compared by
 *		which one each side takes, the image's made to return at once,
 *		and those of the linear modes on random screens
 *	graph	AffGraph on random sprites of every size, some 0 wide, about
 *		random clips, within them, across their edges, on them or one
 *		beside, past them or by the edge of 2^31, those 0 wide but
 *		where the clipped path copies their lines, and GetDxDyGraph
 *		and GetBoxGraph, as each sprite test, its pointers apart or
 *		alike
 *	calcmask
 *		CalcGraphMsk on random sprites, every byte of the mask and
 *		guard bands compared
 *	affmask	AffMask on random masks in random colours, their lines at
 *		times short of their width or past it, some 0 wide, at places
 *		as graph's and those 0 wide at INT32_MIN, and GetDxDyMask
 *	copymask
 *		CopyMask on affmask's masks from a random screen, those 0 wide
 *		at INT32_MIN where ClipXMin's low byte is more than 0, the
 *		assembly reading past the mask's line at 0
 *	font	SizeFont, CarFont and Font on random fonts of masks and
 *		random strings, their spacing random
 *	cpyblock
 *		CopyBlock and CopyBlockIncrust on random blocks and places
 *		about random clips, from another screen or the same, the two
 *		blocks overlapping, those the assembly faults on, a width or
 *		height past 2^31, by the C alone
 *	block	SaveBlock and RestoreBlock on random blocks
 *	scalebox
 *		ScaleBox on random boxes onto random boxes, apart or on the
 *		same screen, ModeDesiredX random up to the screen's
 *	scalespt
 *		ScaleSprite and ScaleSpriteTransp on random sprites at
 *		random places about random clips, a scaled edge at times on
 *		an edge of the clip or one beside it, their factors random, 0,
 *		below 0, of 1 or past it, or the copy whole's, which each of
 *		the two takes by turns, their patched immediates compared,
 *		and on the factors 1 and 2, which the assembly faults on, by
 *		the C alone
 *	sprites	the game's sprites (SPRITES.HQR), bricks (LBA_BKG.HQR) and
 *		font (RESS.HQR): the mask of each sprite and brick made, each
 *		sprite and every fourth brick and their masks drawn and copied
 *		at random places, and random strings in the font drawn and
 *		sized
 */

enum
{
	Guard = 4096,	/* bytes about each screen, which no routine may write */
	Maxpitch = 1280,
	Maxlines = 1024,
	Nbank = 1<<21,	/* the bytes of a bank of sprites or masks the tests make */
};

extern U8	BinGphMouse[];
extern U32	patch_PatchECX1, patch_PatchEDI1, patch_PatchECX2, patch_PatchEDI2;
extern U32	ClearColor[2];
extern U32	ModeDesiredX;
extern U32	patch_ScaleSprite_X_Dec, patch_ScaleSprite_X_Int, patch_ScaleSprite_Y_Dec, patch_ScaleSprite_Y_Int;
extern U32	patch_ScaleSpriteTransp_X_Dec, patch_ScaleSpriteTransp_X_Int;
extern U32	patch_ScaleSpriteTransp_Y_Dec, patch_ScaleSpriteTransp_Y_Int;
extern U8	*patch_ScaleSpriteTransp_Ptr_Transp, *patch_ScaleSpriteTransp_Ptr_Transp1;
extern int	vesacalled;
S32	(GetDxDyMask)(S32, S32*, S32*, void*);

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

/*
 * The image's 32 bits at symbol name, looked up once for each name's
 * string: sym searches the whole map.
 */
static uint32_t*
img(char *name)
{
	static struct {
		char	*name;
		uint32_t	*p;
	} seen[128];
	static int nseen;
	int i;

	for (i = 0; i < nseen; i++)
		if (seen[i].name == name)
			return seen[i].p;
	if (nseen == nelem(seen)) {
		fail("img: more than %d names", (int)nelem(seen));
		exit(2);
	}
	seen[nseen].name = name;
	seen[nseen].p = (uint32_t*)sym(name);
	return seen[nseen++].p;
}

/* whether n bytes of ours at c are the image's at its symbol name */
static void
table(char *name, const void *c, size_t n)
{
	if (!same((void*)sym(name), c, n))
		fail("%s differs from the image's", name);
}

/*
 * A random coordinate: often within a screen, else about its edges, or
 * any number.
 */
static S32
rndcoord(void)
{
	static const S32 edges[] = { 0, -1, 1, 319, 320, 639, 640, 1023, 1024, INT32_MIN, INT32_MAX };

	switch (rnd() % 8) {
	case 0:
		return edges[rnd() % nelem(edges)];
	case 1:
		return (S32)rnd();
	case 2:
		return rndin(-2000, 2000);
	default:
		return rndin(-16, 1040);
	}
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

typedef struct Page Page;

/* a screen of the tests, a page: the image's bytes and ours, alike, Guard bytes about each */
struct Page
{
	uint8_t	*a;
	uint8_t	*c;
	U32	pitch;	/* bytes a line */
	U32	lines;
};

static Page	logs;	/* Log's */
static Page	other;	/* a second screen, a copy's source or destination */

/*
 * n bytes on a boundary of 64, so that the image's buffers and ours lie
 * alike on every host: CopyBlock splits a line as its start's address
 * falls.
 */
static uint8_t*
aligned(size_t n)
{
	uint8_t *p;

	p = malloc(n + 64);
	if (p == NULL) {
		fail("no memory for the screens");
		exit(2);
	}
	return p + (64 - (uintptr_t)p%64);
}

/* s of p bytes a line by h lines, random and alike on both sides */
static void
newscreen(Page *s, U32 p, U32 h)
{
	size_t n;

	if (s->a == NULL) {
		s->a = aligned(Maxpitch*Maxlines + 2*Guard);
		s->c = aligned(Maxpitch*Maxlines + 2*Guard);
	}
	s->pitch = p;
	s->lines = h;
	n = (size_t)p*h + 2*Guard;
	rndfill(s->a, n);
	memcpy(s->c, s->a, n);
}

/* The offsets of lines of p bytes, at c for ours and a for the image's. */
static void
lineoffsets(U32 *c, uint32_t *a, U32 p)
{
	U32 i;

	for (i = 0; i < MAX_SCREEN_Y_RES; i++)
		c[i] = a[i] = i*p;
}

/* Log set to s and TabOffLine to its lines on both sides. */
static void
setlog(Page *s)
{
	*img("Log") = (uint32_t)(uintptr_t)(s->a + Guard);
	Log = s->c + Guard;
	lineoffsets(TabOffLine, img("TabOffLine"), s->pitch);
}

/* Whether s is alike on both sides, the first byte apart reported. */
static int
scrsame(Page *s, char *what)
{
	size_t n, i;
	long off;

	n = (size_t)s->pitch*s->lines + 2*Guard;
	if (same(s->a, s->c, n))
		return 1;
	for (i = 0; s->a[i] == s->c[i]; i++)
		;
	off = (long)i - Guard;
	if (off < 0 || off >= (long)s->pitch*(long)s->lines)
		fail("%s: byte %ld off the screen %#x, want %#x", what, off, s->c[i], s->a[i]);
	else
		fail("%s: pixel %ld, %ld %#x, want %#x", what, off % (long)s->pitch, off / (long)s->pitch,
			s->c[i], s->a[i]);
	return 0;
}

/* A screen's random size: small mostly, the game's at times, else any. */
static void
rndsize(U32 *p, U32 *h)
{
	static const U32 pitches[] = { 320, 320, 640, 1024 };

	switch (rnd() % 8) {
	case 0:
		*p = (U32)rndin(1, Maxpitch);
		*h = (U32)rndin(1, 480);
		break;
	case 1:
		*p = 640;
		*h = 480;
		break;
	default:
		*p = pitches[rnd() % nelem(pitches)];
		*h = (U32)rndin(40, 200);
		break;
	}
}

/* Log's screen anew, of a random size. */
static void
rndlog(void)
{
	U32 p, h;

	rndsize(&p, &h);
	newscreen(&logs, p, h);
	setlog(&logs);
}

/* The CPU of both sides, the image's and ours. */
static void
setcpu(uint32_t sig, uint32_t flags)
{
	memcpy((void*)sym("ProcessorSignature"), &sig, 4);
	memcpy((void*)sym("ProcessorFeatureFlags"), &flags, 4);
	cpuwords(sig, flags);
}

/*
 * The 387's eight registers alike on both sides and full: an MMX form
 * leaves every register full, those it does not write too, which
 * fpusame compares and digests. MulMatrixM writes the eight.
 */
static void
mmxsync(void)
{
	static TYPE_MAT m[2], a, c;

	x87reset();
	asm_MulMatrixM(&a, &m[0], &m[1]);
	MulMatrixM((S32*)&c, (S32*)&m[0], (S32*)&m[1]);
}

/*
 * Whether the pointer name holds the same form in the image as ours:
 * the image's among the routines forms names, ours among cforms. The
 * forms' indices go through same.
 */
static int
chose(char *name, VOID_FUNC *ours, char **forms, VOID_FUNC **cforms, int n, const Cpu *cpu)
{
	uintptr_t a;
	int theirs, i;

	a = *img(name);
	for (theirs = 0; theirs < n; theirs++)
		if (a == sym(forms[theirs]))
			break;
	for (i = 0; i < n; i++)
		if (ours == cforms[i])
			break;
	if (!same(&theirs, &i, sizeof i)) {
		fail("%s on %s: ours is %s, the image's %s", name, cpu->name,
			i < n ? forms[i] : "none", theirs < n ? forms[theirs] : "none");
		return 0;
	}
	return 1;
}

typedef struct Patch Patch;

/*
 * a site the assembly patches: an immediate of 32 bits at off bytes into
 * routine, after the instruction's bytes op, and ours
 */
struct Patch
{
	char	*label;
	char	*routine;
	U32	off;
	char	*op;
	U32	*ours;
	uint8_t	a0[4];	/* the image's immediate, and ours, as the test began */
	U32	c0;
};

/* The image's immediate of p, its instruction checked once. */
static uint8_t*
site(Patch *p)
{
	uint8_t *b;
	size_t n;

	b = (uint8_t*)sym(p->routine) + p->off;
	n = strlen(p->op);
	if (!replaying && memcmp(b - n, p->op, n) != 0)
		fail("%s+%#x: not %s's instruction", p->routine, p->off, p->label);
	return b;
}

/* Whether the n patches at p hold the same immediates on both sides. */
static int
patchsame(Patch *p, int n, char *what)
{
	uint8_t *b;
	int i, ok;

	ok = 1;
	for (i = 0; i < n; i++) {
		b = site(&p[i]);
		if (!same(b, p[i].ours, 4)) {
			fail("%s: %s %#x, want %#x", what, p[i].label, *p[i].ours,
				b[0] | b[1]<<8 | b[2]<<16 | (U32)b[3]<<24);
			ok = 0;
		}
	}
	return ok;
}

/* The n patches at p kept as they are, or put back, on both sides. */
static void
patchkeep(Patch *p, int n)
{
	int i;

	for (i = 0; i < n; i++) {
		memcpy(p[i].a0, site(&p[i]), 4);
		p[i].c0 = *p[i].ours;
	}
}

static void
patchback(Patch *p, int n)
{
	int i;

	for (i = 0; i < n; i++) {
		memcpy(site(&p[i]), p[i].a0, 4);
		*p[i].ours = p[i].c0;
	}
}

/* a random coordinate within lo to hi, a number of them at the edges */
static S32
rndwithin(S32 lo, S32 hi)
{
	switch (rnd() % 4) {
	case 0:
		return lo;
	case 1:
		return hi;
	default:
		return rndin(lo, hi);
	}
}

/* A random clip within Log's screen, not empty, on both sides. */
static void
rndclip(void)
{
	ClipXMin = rndwithin(0, logs.pitch - 1);
	ClipXMax = rndwithin(ClipXMin, logs.pitch - 1);
	ClipYMin = rndwithin(0, logs.lines - 1);
	ClipYMax = rndwithin(ClipYMin, logs.lines - 1);
	*img("ClipXMin") = ClipXMin;
	*img("ClipXMax") = ClipXMax;
	*img("ClipYMin") = ClipYMin;
	*img("ClipYMax") = ClipYMax;
}

/* a random coordinate about the clip from lo to hi */
static S32
rndabout(S32 lo, S32 hi)
{
	switch (rnd() % 8) {
	case 0:
		return rndcoord();
	case 1:
		return lo + rndin(-3, 3);
	case 2:
		return hi + rndin(-3, 3);
	default:
		return rndin(lo - 40, hi + 40);
	}
}

static void
mouse(void)
{
	table("BinGphMouse", BinGphMouse, 637);
}

static char *clipnames[] = {
	"ClipXMin", "ClipYMin", "ClipXMax", "ClipYMax",
	"ClipWindowXMin", "ClipWindowYMin", "ClipWindowXMax", "ClipWindowYMax",
	"MemoClipXMin", "MemoClipYMin", "MemoClipXMax", "MemoClipYMax",
	"MemoClipWindowXMin", "MemoClipWindowYMin", "MemoClipWindowXMax", "MemoClipWindowYMax",
};

static S32 *clipvars[] = {
	&ClipXMin, &ClipYMin, &ClipXMax, &ClipYMax,
	&ClipWindowXMin, &ClipWindowYMin, &ClipWindowXMax, &ClipWindowYMax,
	&MemoClipXMin, &MemoClipYMin, &MemoClipXMax, &MemoClipYMax,
	&MemoClipWindowXMin, &MemoClipWindowYMin, &MemoClipWindowXMax, &MemoClipWindowYMax,
};

/* a random length of a mode's lines or columns, often a screen's, else any */
static U32
rndres(U32 max)
{
	if (rnd() % 4 == 0)
		return rnd();
	return (U32)rndin(0, max);
}

/* The clip, the window, their copies and the mode, random, on both sides. */
static void
rndclips(void)
{
	size_t i;

	for (i = 0; i < nelem(clipnames); i++) {
		*clipvars[i] = rndcoord();
		*img(clipnames[i]) = (uint32_t)*clipvars[i];
	}
	ModeResX = rndres(1280);
	ModeResY = rndres(1024);
	*img("ModeResX") = ModeResX;
	*img("ModeResY") = ModeResY;
}

/* Whether the 16 variables of the clip are the image's, those apart reported. */
static int
clipsame(char *what)
{
	size_t i;
	int ok;

	ok = 1;
	for (i = 0; i < nelem(clipnames); i++) {
		if (!same(img(clipnames[i]), clipvars[i], sizeof *clipvars[i])) {
			fail("%s: %s %d, want %d", what, clipnames[i], *clipvars[i], (S32)*img(clipnames[i]));
			ok = 0;
		}
	}
	return ok;
}

static char	*screennames[] = { "ScreenXMin", "ScreenYMin", "ScreenXMax", "ScreenYMax" };
static S32	*screenvars[] = { &ScreenXMin, &ScreenYMin, &ScreenXMax, &ScreenYMax };

/* The state the svga tests set, kept and put back on both sides. */
typedef struct Saved Saved;
struct Saved
{
	uint32_t	sig, flags;	/* the image's CPU, ours alike */
	S32	clip[nelem(clipvars)];
	uint32_t	aclip[nelem(clipvars)];
	U32	res[2];
	uint32_t	ares[2];
	void	*log;
	uint32_t	alog;
	U32	tab[MAX_SCREEN_Y_RES];
	uint32_t	atab[MAX_SCREEN_Y_RES];
	U32	size;
	uint32_t	asize;
	U8	ink, paper;
	uint8_t	aink, apaper;
	S32	screenxy[4];
	uint32_t	ascreenxy[4];
};

static void
save(Saved *s)
{
	size_t i;

	memcpy(&s->sig, (void*)sym("ProcessorSignature"), 4);
	memcpy(&s->flags, (void*)sym("ProcessorFeatureFlags"), 4);
	for (i = 0; i < nelem(clipvars); i++) {
		s->clip[i] = *clipvars[i];
		s->aclip[i] = *img(clipnames[i]);
	}
	s->res[0] = ModeResX;
	s->res[1] = ModeResY;
	s->ares[0] = *img("ModeResX");
	s->ares[1] = *img("ModeResY");
	s->log = Log;
	s->alog = *img("Log");
	memcpy(s->tab, TabOffLine, sizeof s->tab);
	memcpy(s->atab, img("TabOffLine"), sizeof s->atab);
	s->size = SizeChar;
	s->asize = *img("SizeChar");
	s->ink = TextInk;
	s->paper = TextPaper;
	s->aink = *(uint8_t*)img("TextInk");
	s->apaper = *(uint8_t*)img("TextPaper");
	for (i = 0; i < nelem(screenvars); i++) {
		s->screenxy[i] = *screenvars[i];
		s->ascreenxy[i] = *img(screennames[i]);
	}
}

static void
restore(Saved *s)
{
	size_t i;

	setcpu(s->sig, s->flags);
	for (i = 0; i < nelem(clipvars); i++) {
		*clipvars[i] = s->clip[i];
		*img(clipnames[i]) = s->aclip[i];
	}
	ModeResX = s->res[0];
	ModeResY = s->res[1];
	*img("ModeResX") = s->ares[0];
	*img("ModeResY") = s->ares[1];
	Log = s->log;
	*img("Log") = s->alog;
	memcpy(TabOffLine, s->tab, sizeof s->tab);
	memcpy(img("TabOffLine"), s->atab, sizeof s->atab);
	SizeChar = s->size;
	*img("SizeChar") = s->asize;
	TextInk = s->ink;
	TextPaper = s->paper;
	*(uint8_t*)img("TextInk") = s->aink;
	*(uint8_t*)img("TextPaper") = s->apaper;
	for (i = 0; i < nelem(screenvars); i++) {
		*screenvars[i] = s->screenxy[i];
		*img(screennames[i]) = s->ascreenxy[i];
	}
}

static void
clip(void)
{
	static char *names[] = {
		"SetClipWindow", "UnsetClipWindow", "MemoClipWindow", "RestoreClipWindow",
		"SetClip", "UnsetClip", "MemoClip", "RestoreClip",
	};
	S32 x0, y0, x1, y1, before[nelem(clipvars)];
	Saved saved;
	size_t i;
	int n, k;

	save(&saved);
	for (n = 0; n < 400000; n++) {
		rndclips();
		for (i = 0; i < nelem(clipvars); i++)
			before[i] = *clipvars[i];
		x0 = rndcoord();
		y0 = rndcoord();
		x1 = rndcoord();
		y1 = rndcoord();
		k = n % nelem(names);
		switch (k) {
		case 0:
			asm_SetClipWindow(x0, y0, x1, y1);
			SetClipWindow(x0, y0, x1, y1);
			break;
		case 1:
			asm_UnsetClipWindow();
			UnsetClipWindow();
			break;
		case 2:
			asm_MemoClipWindow();
			MemoClipWindow();
			break;
		case 3:
			asm_RestoreClipWindow();
			RestoreClipWindow();
			break;
		case 4:
			asm_SetClip(x0, y0, x1, y1);
			SetClip(x0, y0, x1, y1);
			break;
		case 5:
			asm_UnsetClip();
			UnsetClip();
			break;
		case 6:
			asm_MemoClip();
			MemoClip();
			break;
		case 7:
			asm_RestoreClip();
			RestoreClip();
			break;
		}
		if (!clipsame(names[k])) {
			fprintf(stderr, "\tfrom %d, %d, %d, %d, mode %u by %u, the clip's variables", x0, y0, x1, y1,
				ModeResX, ModeResY);
			for (i = 0; i < nelem(clipvars); i++)
				fprintf(stderr, " %d", before[i]);
			fprintf(stderr, "\n");
			break;
		}
	}
	restore(&saved);
}

static void
box(void)
{
	S32 x0, y0, x1, y1, col, t;
	Saved saved;
	int n;

	save(&saved);
	for (n = 0; n < 4000; n++) {
		if (n % 16 == 0)
			rndlog();
		rndclip();
		x0 = rndabout(ClipXMin, ClipXMax);
		x1 = rndabout(ClipXMin, ClipXMax);
		y0 = rndabout(ClipYMin, ClipYMax);
		y1 = rndabout(ClipYMin, ClipYMax);
		if (x1 < x0) {
			t = x0;
			x0 = x1;
			x1 = t;
		}
		if (n % 16 == 7)
			x0 = x1 + 1;
		if (y1 < y0) {
			t = y0;
			y0 = y1;
			y1 = t;
		}
		if (n % 4 == 0)
			col = (S32)rnd();
		else
			col = rndin(0, 255);
		asm_Box(x0, y0, x1, y1, col);
		Box(x0, y0, x1, y1, col);
		if (!scrsame(&logs, "Box")) {
			fprintf(stderr, "\tfrom %d, %d, %d, %d in %#x, clip %d, %d, %d, %d, screen %u by %u\n",
				x0, y0, x1, y1, col, ClipXMin, ClipYMin, ClipXMax, ClipYMax, logs.pitch, logs.lines);
			break;
		}
	}
	restore(&saved);
}

static void
affstr(void)
{
	char str[256];
	S32 x, y;
	U32 len, size, i;
	Saved saved;
	int n;

	save(&saved);
	for (n = 0; n < 4000; n++) {
		if (n % 16 == 0)
			rndlog();
		size = 8;
		if (n % 4 == 0)
			size = (U32)rndin(0, 8);
		if (size > logs.lines || size*2 > logs.pitch)
			size = 1;
		SizeChar = size;
		*img("SizeChar") = size;
		TextInk = (U8)rnd();
		TextPaper = 0xff;
		if (n % 2 == 0)
			TextPaper = (U8)rnd();
		*(uint8_t*)img("TextInk") = TextInk;
		*(uint8_t*)img("TextPaper") = TextPaper;
		if (size != 0)
			len = (U32)rndin(0, __min(logs.pitch/size, sizeof str - 1));
		else
			len = (U32)rndin(0, 40);
		for (i = 0; i < len; i++) {
			if (n < 64 && size != 0)
				str[i] = (char)((n*len + i) % 255 + 1);
			else
				str[i] = (char)rndin(1, 255);
		}
		str[len] = '\0';
		x = rndin(0, logs.pitch - len*size);
		y = rndin(0, logs.lines - size);
		if (n % 64 == 1) {
			asm_AffString(x, y, NULL);
			AffString(x, y, NULL);
		} else {
			asm_AffString(x, y, str);
			AffString(x, y, str);
		}
		if (!scrsame(&logs, "AffString")) {
			fprintf(stderr, "\tfrom %d, %d, size %u, ink %#x, paper %#x, string of %u:", x, y, size,
				TextInk, TextPaper, len);
			for (i = 0; i < len; i++)
				fprintf(stderr, " %02x", (U8)str[i]);
			fprintf(stderr, "\n");
			break;
		}
	}
	restore(&saved);
}

static Patch copyboxipatches[] = {
	{ "PatchECX1", "CopyBoxI", 0x6f, "\xb9", &patch_PatchECX1, { 0 }, 0 },
	{ "PatchEDI1", "CopyBoxI", 0x69, "\x81\xc7", &patch_PatchEDI1, { 0 }, 0 },
	{ "PatchECX2", "CopyBoxI", 0xae, "\xb9", &patch_PatchECX2, { 0 }, 0 },
	{ "PatchEDI2", "CopyBoxI", 0xa8, "\x81\xc7", &patch_PatchEDI2, { 0 }, 0 },
};

typedef void Asmcopybox(const void*, const void*, const void*, const void*);

/*
 * A box's width up to max of a kind: 0 CopyBoxI's, 4 or from 8, 1
 * ClearBoxI's, from 8, and 2 the other forms', the game's, a multiple
 * of 8.
 */
static U32
boxwidth(int kind, U32 max)
{
	U32 w;

	if (kind < 2) {
		switch (rnd() % 8) {
		case 0:
			if (kind == 0)
				return 4;
			/* fall through */
		case 1:
			return (U32)rndin(8, max);
		default:
			w = (U32)rndin(2, max/4);
			return 4*w;
		}
	}
	w = (U32)rndin(1, max/8);
	return 8*w;
}

/* A random box of a kind of widths, as boxwidth's, within w by h. */
static void
rndbox(T_BOX *b, int kind, U32 w, U32 h)
{
	U32 dx, dy, x;

	dx = boxwidth(kind, w);
	dy = (U32)rndin(1, h);
	x = (U32)rndin(0, w - dx);
	if (kind == 2 && rnd() % 2 == 0)
		x &= ~7u;
	b->x0 = (S16)x;
	b->x1 = (S16)(x + dx);
	b->y0 = (S16)rndin(0, h - dy);
	b->y1 = (S16)(b->y0 + dy);
	b->pBoxNext = NULL;
}

/*
 * A random box of a kind of widths, as boxwidth's, whose left or right
 * edge lies from 32768, which the forms read as a word, its lines
 * starting that far past those of its top, on lines of p bytes within
 * h lines, or 0 where they have too few.
 */
static int
widebox(T_BOX *b, int kind, U32 p, U32 h)
{
	U32 dx, dy, x, lines;

	dx = boxwidth(kind, 1024);
	x = (U32)rndin(32768 - (S32)dx, 65535 - (S32)dx);
	if (kind == 2 && rnd() % 2 == 0)
		x &= ~7u;
	lines = (x + dx + p - 1) / p;
	if (lines >= h)
		return 0;
	dy = (U32)rndin(1, (S32)(h - lines));
	b->x0 = (S16)x;
	b->x1 = (S16)(x + dx);
	b->y0 = (S16)rndin(0, (S32)(h - lines - dy));
	b->y1 = (S16)(b->y0 + dy);
	b->pBoxNext = NULL;
	return 1;
}

/* A box's report, for a failure. */
static void
boxdump(T_BOX *b, Page *s, Page *d, int shift)
{
	fprintf(stderr, "\tfrom box %d, %d, %d, %d, source %u by %u, destination %u by %u, shift %d\n",
		b->x0, b->y0, b->x1, b->y1, s->pitch, s->lines, d->pitch, d->lines, shift);
}

/*
 * The source and destination of a copy between pages s and d, or within
 * one where s is d, the destination shift bytes off the source: a's on
 * the image's side, c's on ours.
 */
static void
ends(Page *s, Page *d, int shift, uint8_t **as, uint8_t **cs, uint8_t **ad, uint8_t **cd)
{
	*as = s->a + Guard;
	*cs = s->c + Guard;
	*ad = d->a + Guard + shift;
	*cd = d->c + Guard + shift;
}

static void
copybox(void)
{
	static Asmcopybox *asmforms[] = { asm_CopyBoxI, asm_CopyBoxF, asm_CopyBoxM };
	static Func_CopyBox *cforms[] = { CopyBoxI, CopyBoxF, CopyBoxM };
	static char *names[] = { "CopyBoxI", "CopyBoxF", "CopyBoxM" };
	static U32 dtab[MAX_SCREEN_Y_RES];
	uint8_t *as, *cs, *ad, *cd;
	Page *src, *dst;
	U32 p, h, w;
	T_BOX b;
	Saved saved;
	Func_CopyBox *init;
	uint32_t ainit;
	int form, n, shift, failed;
	size_t j;

	save(&saved);
	patchkeep(copyboxipatches, nelem(copyboxipatches));
	failed = 0;
	src = &other;
	dst = &logs;
	shift = 0;
	for (form = 0; form < 3; form++) {
		for (n = 0; n < 2000 && !failed; n++) {
			if (n % 8 == 0) {
				rndsize(&p, &h);
				newscreen(&logs, p, h);
				rndsize(&p, &h);
				newscreen(&other, p, h);
				if (n % 16 == 0) {
					src = &other;
					shift = 0;
				} else {
					src = &logs;
					shift = rndin(-16, 16);
				}
				lineoffsets(TabOffLine, img("TabOffLine"), src->pitch);
				lineoffsets(dtab, dtab, dst->pitch);
			}
			w = __min(src->pitch, dst->pitch);
			h = __min(src->lines, dst->lines);
			if (w < 16)
				continue;
			if (n % 8 != 7 || !widebox(&b, form == 0 ? 0 : 2, w, h))
				rndbox(&b, form == 0 ? 0 : 2, w, h);
			ends(src, dst, shift, &as, &cs, &ad, &cd);
			fpucw = cws[n % nelem(cws)];
			if (form == 2)
				mmxsync();
			x87reset();
			asmforms[form](ad, as, dtab, &b);
			cforms[form](cd, cs, dtab, &b);
			if (!scrsame(&logs, names[form]) || !scrsame(&other, names[form])
			|| !patchsame(copyboxipatches, nelem(copyboxipatches), names[form])) {
				boxdump(&b, src, dst, shift);
				failed = 1;
			}
			if (form > 0 && !fpusame(names[form]))
				failed = 1;
		}
	}
	fpucw = 0x037f;
	ainit = *img("CopyBox");
	init = CopyBox;
	for (j = 0; j < nelem(cpus) && !failed; j++) {
		setcpu(cpus[j].sig, cpus[j].flags);
		*img("CopyBox") = ainit;
		CopyBox = init;
		rndsize(&p, &h);
		newscreen(&logs, p, h);
		newscreen(&other, p, h);
		lineoffsets(TabOffLine, img("TabOffLine"), p);
		lineoffsets(dtab, dtab, p);
		if (p < 16)
			continue;
		rndbox(&b, 2, p, h);
		ends(&other, &logs, 0, &as, &cs, &ad, &cd);
		mmxsync();
		x87reset();
		asmp_CopyBox(ad, as, dtab, &b);
		CopyBox(cd, cs, dtab, &b);
		if (!chose("CopyBox", (VOID_FUNC*)CopyBox, names, (VOID_FUNC**)cforms, 3, &cpus[j]))
			failed = 1;
		else if (!scrsame(&logs, "CopyBox") || !scrsame(&other, "CopyBox")) {
			fprintf(stderr, "\ton %s\n", cpus[j].name);
			boxdump(&b, &other, &logs, 0);
			failed = 1;
		}
		if (!fpusame("CopyBox"))
			failed = 1;
	}
	*img("CopyBox") = ainit;
	CopyBox = init;
	patchback(copyboxipatches, nelem(copyboxipatches));
	restore(&saved);
}

/*
 * The bits of a random double into p: any, or of a kind the 387 treats
 * apart, a signaling NaN among them. They stay in integers.
 */
static void
rnddouble(void *p)
{
	static const uint32_t special[][2] = {
		{ 0, 0 }, { 0, 0x7ff00000 }, { 0, 0x7ff80000 }, { 1, 0x7ff00000 },
		{ 0, 0x7ff40000 }, { 0xffffffff, 0x7fffffff }, { 1, 0 }, { 0xffffffff, 0x000fffff },
		{ 0, 0x00100000 }, { 0xffffffff, 0x7fefffff },
	};
	uint32_t v[2];
	int k;

	if (rnd() % 2 == 0) {
		v[0] = rnd();
		v[1] = rnd();
	} else {
		k = rnd() % nelem(special);
		v[0] = special[k][0];
		v[1] = special[k][1] | (rnd() & 1) << 31;
	}
	memcpy(p, v, sizeof v);
}

typedef void Asmclearbox(const void*, const void*, const void*);

static void
clrbox(void)
{
	static Asmclearbox *asmforms[] = { asm_ClearBoxI, asm_ClearBoxF, asm_ClearBoxM };
	static Func_ClearBox *cforms[] = { ClearBoxI, ClearBoxF, ClearBoxM };
	static char *names[] = { "ClearBoxI", "ClearBoxF", "ClearBoxM" };
	static U32 dtab[MAX_SCREEN_Y_RES];
	uint8_t *ad, *cd;
	uint32_t ainit, acolor[2];
	U32 p, h, color, ccolor[2];
	T_BOX b;
	Saved saved;
	Func_ClearBox *init;
	int form, n, failed;
	size_t j;

	save(&saved);
	memcpy(acolor, img("ClearColor"), sizeof acolor);
	memcpy(ccolor, ClearColor, sizeof ccolor);
	failed = 0;
	for (n = 0; n < 20000 && !failed; n++) {
		color = rnd();
		if (n % 4 == 0)
			color = (U32)rndin(0, 255);
		asm_SetClearColor(color);
		SetClearColor(color);
		if (!same(img("ClearColor"), ClearColor, sizeof ClearColor)) {
			fail("SetClearColor(%#x): %08x %08x, want %08x %08x", color, ClearColor[0], ClearColor[1],
				img("ClearColor")[0], img("ClearColor")[1]);
			failed = 1;
		}
	}
	for (form = 0; form < 3; form++) {
		for (n = 0; n < 2000 && !failed; n++) {
			if (n % 8 == 0) {
				rndsize(&p, &h);
				newscreen(&logs, p, h);
				lineoffsets(dtab, dtab, p);
			}
			if (logs.pitch < 16)
				continue;
			if (n % 8 != 7 || !widebox(&b, form == 0 ? 1 : 2, logs.pitch, logs.lines))
				rndbox(&b, form == 0 ? 1 : 2, logs.pitch, logs.lines);
			if (form == 0 && n % 8 == 1) {
				b.x1 = (S16)(b.x0 + 36 + n/8 % 4);
				if (b.x1 > (S32)logs.pitch)
					continue;
			}
			if (n % 2 == 0) {
				rnddouble(ClearColor);
				memcpy(img("ClearColor"), ClearColor, sizeof ClearColor);
			} else {
				color = rnd();
				asm_SetClearColor(color);
				SetClearColor(color);
			}
			ad = logs.a + Guard;
			cd = logs.c + Guard;
			fpucw = cws[n % nelem(cws)];
			if (form == 2)
				mmxsync();
			x87reset();
			asmforms[form](ad, dtab, &b);
			cforms[form](cd, dtab, &b);
			if (!scrsame(&logs, names[form]) || !same(img("ClearColor"), ClearColor, sizeof ClearColor)) {
				fprintf(stderr, "\tfrom box %d, %d, %d, %d, screen %u by %u, ClearColor %08x %08x\n",
					b.x0, b.y0, b.x1, b.y1, logs.pitch, logs.lines, ClearColor[0], ClearColor[1]);
				failed = 1;
			}
			if (form > 0 && !fpusame(names[form]))
				failed = 1;
		}
	}
	fpucw = 0x037f;
	ainit = *img("ClearBox");
	init = ClearBox;
	for (j = 0; j < nelem(cpus) && !failed; j++) {
		setcpu(cpus[j].sig, cpus[j].flags);
		*img("ClearBox") = ainit;
		ClearBox = init;
		rndsize(&p, &h);
		newscreen(&logs, p, h);
		lineoffsets(dtab, dtab, p);
		if (p < 16)
			continue;
		rndbox(&b, 2, p, h);
		rnddouble(ClearColor);
		memcpy(img("ClearColor"), ClearColor, sizeof ClearColor);
		mmxsync();
		x87reset();
		asmp_ClearBox(logs.a + Guard, dtab, &b);
		ClearBox(logs.c + Guard, dtab, &b);
		if (!chose("ClearBox", (VOID_FUNC*)ClearBox, names, (VOID_FUNC**)cforms, 3, &cpus[j]))
			failed = 1;
		else if (!scrsame(&logs, "ClearBox")) {
			fprintf(stderr, "\ton %s, from box %d, %d, %d, %d, screen %u by %u\n", cpus[j].name,
				b.x0, b.y0, b.x1, b.y1, logs.pitch, logs.lines);
			failed = 1;
		}
		if (!fpusame("ClearBox"))
			failed = 1;
	}
	*img("ClearBox") = ainit;
	ClearBox = init;
	memcpy(img("ClearColor"), acolor, sizeof acolor);
	memcpy(ClearColor, ccolor, sizeof ccolor);
	restore(&saved);
}

enum
{
	Blitw = 320,	/* the block BlitBox copies, and where onto the screen */
	Blith = 200,
	Blitx = 160,
	Blity = 140,
};

typedef void Asmblitbox(const void*, const void*);

/*
 * The source of a blit, the image's at as and ours at cs: a random block
 * apart from the screen, its doubles of every kind at times, or one of
 * the screen's own, whose line k lies up to 16 bytes off the line k the
 * copy writes, so that the copy runs over its source.
 */
static void
blitsource(uint8_t **as, uint8_t **cs, uint8_t *a, uint8_t *c)
{
	size_t i;
	long off, k;

	if (rnd() % 4 == 0) {
		k = rndin(0, Blith - 1);
		off = (Blity + k)*(long)logs.pitch + Blitx - k*Blitw;
		off += rndin(-16, 16);
		off = __max(off, 0);
		off = __min(off, (long)logs.pitch*(long)logs.lines - Blitw*Blith);
		*as = logs.a + Guard + off;
		*cs = logs.c + Guard + off;
		return;
	}
	rndfill(a, Blitw*Blith);
	if (rnd() % 2 == 0)
		for (i = 0; i < Blitw*Blith; i += 8)
			if (rnd() % 8 == 0)
				rnddouble(a + i);
	memcpy(c, a, Blitw*Blith);
	*as = a;
	*cs = c;
}

/* A screen of a random size BlitBox's block fits, Log's and TabOffPhysLine's on both sides. */
static void
blitscreen(void)
{
	U32 p, h;

	p = (U32)rndin(Blitx + Blitw, Maxpitch);
	if (rnd() % 2 == 0)
		p = 640;
	h = (U32)rndin(Blity + Blith + 2, 600);
	if (rnd() % 2 == 0)
		h = 480;
	newscreen(&logs, p, h);
	lineoffsets(TabOffPhysLine, img("TabOffPhysLine"), p);
}

static void
blitbox(void)
{
	static Asmblitbox *asmforms[] = { asm_BlitBoxI, asm_BlitBoxF, asm_BlitBoxM };
	static Func_BlitBox *cforms[] = { BlitBoxI, BlitBoxF, BlitBoxM };
	static char *names[] = { "BlitBoxI", "BlitBoxF", "BlitBoxM" };
	static uint8_t a[Blitw*Blith], c[Blitw*Blith];
	static U32 tab[MAX_SCREEN_Y_RES];
	static uint32_t atab[MAX_SCREEN_Y_RES];
	uint8_t *as, *cs;
	int form, n, failed;

	memcpy(tab, TabOffPhysLine, sizeof tab);
	memcpy(atab, img("TabOffPhysLine"), sizeof atab);
	failed = 0;
	for (form = 0; form < 3; form++) {
		for (n = 0; n < 200 && !failed; n++) {
			blitscreen();
			blitsource(&as, &cs, a, c);
			fpucw = cws[n % nelem(cws)];
			if (form == 2)
				mmxsync();
			x87reset();
			asmforms[form](logs.a + Guard, as);
			cforms[form](logs.c + Guard, cs);
			if (!scrsame(&logs, names[form]) || !same(a, c, sizeof c)) {
				fprintf(stderr, "\tonto a screen of %u by %u, the source %s\n", logs.pitch, logs.lines,
					as == a ? "apart" : "within it");
				failed = 1;
			}
			if (form > 0 && !fpusame(names[form]))
				failed = 1;
		}
	}
	fpucw = 0x037f;
	memcpy(TabOffPhysLine, tab, sizeof tab);
	memcpy(img("TabOffPhysLine"), atab, sizeof atab);
}

/* the routines a VESA dispatcher picks among: the window's three, then the linear modes' */
typedef struct Bov Bov;

struct Bov
{
	char	*name;
	VOID_FUNC	**ours;
	VOID_FUNC	*init;
	char	*forms[6];
	VOID_FUNC	*cforms[6];
	int	called;	/* vesacalled of the first */
};

static void
bov(void)
{
	static Bov bovs[] = {
		{ "BlitBoxVESA", (VOID_FUNC**)&BlitBoxVESA, (VOID_FUNC*)BlitBoxVESAInit,
			{ "BlitBoxVESAI", "BlitBoxVESAF", "BlitBoxVESAM", "BlitBoxI", "BlitBoxF", "BlitBoxM" },
			{ (VOID_FUNC*)BlitBoxVESAI, (VOID_FUNC*)BlitBoxVESAF, (VOID_FUNC*)BlitBoxVESAM,
			  (VOID_FUNC*)BlitBoxI, (VOID_FUNC*)BlitBoxF, (VOID_FUNC*)BlitBoxM }, 1 },
		{ "CopyBoxVESA", (VOID_FUNC**)&CopyBoxVESA, (VOID_FUNC*)CopyBoxVESAInit,
			{ "CopyBoxVESAI", "CopyBoxVESAF", "CopyBoxVESAM", "CopyBoxI", "CopyBoxF", "CopyBoxM" },
			{ (VOID_FUNC*)CopyBoxVESAI, (VOID_FUNC*)CopyBoxVESAF, (VOID_FUNC*)CopyBoxVESAM,
			  (VOID_FUNC*)CopyBoxI, (VOID_FUNC*)CopyBoxF, (VOID_FUNC*)CopyBoxM }, 4 },
		{ "ClearBoxVESA", (VOID_FUNC**)&ClearBoxVESA, (VOID_FUNC*)ClearBoxVESAInit,
			{ "ClearBoxVESAI", "ClearBoxVESAF", "ClearBoxVESAM", "ClearBoxI", "ClearBoxF", "ClearBoxM" },
			{ (VOID_FUNC*)ClearBoxVESAI, (VOID_FUNC*)ClearBoxVESAF, (VOID_FUNC*)ClearBoxVESAM,
			  (VOID_FUNC*)ClearBoxI, (VOID_FUNC*)ClearBoxF, (VOID_FUNC*)ClearBoxM }, 7 },
	};
	static U32 dtab[MAX_SCREEN_Y_RES], tab[MAX_SCREEN_Y_RES];
	static uint32_t atab[MAX_SCREEN_Y_RES];
	static uint8_t src[Blitw*Blith];
	uint8_t code[nelem(bovs)][3];
	uint32_t ainit[nelem(bovs)], amode, acolor[2];
	U32 mode, color[2];
	Saved saved;
	T_BOX b;
	Bov *v;
	size_t k, j;
	int linear, f, want, failed;

	save(&saved);
	memcpy(tab, TabOffPhysLine, sizeof tab);
	memcpy(atab, img("TabOffPhysLine"), sizeof atab);
	amode = *img("VESAMode");
	mode = VESAMode;
	memcpy(acolor, img("ClearColor"), sizeof acolor);
	memcpy(color, ClearColor, sizeof color);
	for (k = 0; k < nelem(bovs); k++) {
		ainit[k] = *img(bovs[k].name);
		for (f = 0; f < 3; f++) {
			code[k][f] = *(uint8_t*)sym(bovs[k].forms[f]);
			*(uint8_t*)sym(bovs[k].forms[f]) = 0xc3;
		}
	}
	failed = 0;
	for (j = 0; j < nelem(cpus) && !failed; j++) {
		setcpu(cpus[j].sig, cpus[j].flags);
		for (k = 0; k < nelem(bovs) && !failed; k++) {
			v = &bovs[k];
			for (linear = 0; linear < 2 && !failed; linear++) {
				*img(v->name) = ainit[k];
				*v->ours = v->init;
				VESAMode = rnd() & ~VESAMODE_LINEAR;
				if (linear)
					VESAMode |= VESAMODE_LINEAR;
				*img("VESAMode") = VESAMode;
				blitscreen();
				newscreen(&other, logs.pitch, logs.lines);
				lineoffsets(TabOffLine, img("TabOffLine"), logs.pitch);
				lineoffsets(dtab, dtab, logs.pitch);
				rndbox(&b, 2, logs.pitch, logs.lines);
				rnddouble(ClearColor);
				memcpy(img("ClearColor"), ClearColor, sizeof ClearColor);
				rndfill(src, sizeof src);
				vesacalled = 0;
				mmxsync();
				x87reset();
				switch (k) {
				case 0:
					asmp_BlitBoxVESA(logs.a + Guard, src);
					BlitBoxVESA(logs.c + Guard, src);
					break;
				case 1:
					asmp_CopyBoxVESA(logs.a + Guard, other.a + Guard, dtab, &b);
					CopyBoxVESA(logs.c + Guard, other.c + Guard, dtab, &b);
					break;
				case 2:
					asmp_ClearBoxVESA(logs.a + Guard, dtab, &b);
					ClearBoxVESA(logs.c + Guard, dtab, &b);
					break;
				}
				if (!chose(v->name, *v->ours, v->forms, v->cforms, 6, &cpus[j])) {
					fprintf(stderr, "\tthe VESA mode %#x\n", VESAMode);
					failed = 1;
					continue;
				}
				for (f = 0; f < 6; f++)
					if (*v->ours == v->cforms[f])
						break;
				want = f < 3 ? v->called + f : 0;
				if (!same(&want, &vesacalled, sizeof vesacalled)) {
					fail("%s: ours called the window's form %d, want %d", v->name, vesacalled, want);
					failed = 1;
				}
				if (!scrsame(&logs, v->name) || !scrsame(&other, v->name) || !fpusame(v->name)) {
					fprintf(stderr, "\ton %s, the VESA mode %#x\n", cpus[j].name, VESAMode);
					failed = 1;
				}
			}
		}
	}
	for (k = 0; k < nelem(bovs); k++) {
		*img(bovs[k].name) = ainit[k];
		*bovs[k].ours = bovs[k].init;
		for (f = 0; f < 3; f++)
			*(uint8_t*)sym(bovs[k].forms[f]) = code[k][f];
	}
	*img("VESAMode") = amode;
	VESAMode = mode;
	memcpy(img("ClearColor"), acolor, sizeof acolor);
	memcpy(ClearColor, color, sizeof color);
	memcpy(TabOffPhysLine, tab, sizeof tab);
	memcpy(img("TabOffPhysLine"), atab, sizeof atab);
	restore(&saved);
}

/* a random pixel, 0 often: the clipped paths leave 0 alone */
static uint8_t
rndpixel(void)
{
	uint32_t r;

	r = rnd();
	if (r % 8 == 0)
		return 0;
	return (uint8_t)(r >> 8);
}

static void
put32(uint8_t *p, uint32_t v)
{
	p[0] = (uint8_t)v;
	p[1] = (uint8_t)(v >> 8);
	p[2] = (uint8_t)(v >> 16);
	p[3] = (uint8_t)(v >> 24);
}

/*
 * A random sprite as AffGraph draws it at p, w by h, its hot spot
 * random: each line w pixels in blocks of every kind, up to 64 pixels
 * each, or up to 8 where it is 0 wide, which its lines draw past. It
 * returns its size.
 */
static size_t
rndsprite(uint8_t *p, int w, int h)
{
	uint8_t *q, *nb;
	int y, left, n, kind, k;

	q = p;
	*q++ = (uint8_t)w;
	*q++ = (uint8_t)h;
	*q++ = (uint8_t)rnd();
	*q++ = (uint8_t)rnd();
	for (y = 0; y < h; y++) {
		nb = q++;
		*nb = 0;
		left = w;
		if (w == 0)
			left = rndin(1, 8);
		for (; left > 0; left -= n) {
			n = rndin(1, __min(64, left));
			kind = rnd() % 3;
			*q++ = (uint8_t)(kind<<6 | (n - 1));
			if (kind == 1)
				for (k = 0; k < n; k++)
					*q++ = rndpixel();
			else if (kind == 2)
				*q++ = rndpixel();
			(*nb)++;
		}
	}
	return (size_t)(q - p);
}

/*
 * A random mask as AffMask draws it at p, w by h, its hot spot random:
 * each line's counts the pixels skipped and drawn by turns, w in all,
 * the first skipped maybe 0, or at times from none to 8 past w, where
 * w is more than 0. It returns its size.
 */
static size_t
rndmask(uint8_t *p, int w, int h)
{
	uint8_t *q, *nb;
	int y, left, n;

	q = p;
	*q++ = (uint8_t)w;
	*q++ = (uint8_t)h;
	*q++ = (uint8_t)rndin(0, 15);
	*q++ = (uint8_t)rndin(0, 15);
	for (y = 0; y < h; y++) {
		nb = q++;
		left = w;
		if (w > 0 && rnd() % 16 == 0)
			left = rndin(0, w + 8);
		n = rndin(0, left);
		if (rnd() % 4 == 0)
			n = 0;
		*q++ = (uint8_t)n;
		*nb = 1;
		for (left -= n; left > 0; left -= n) {
			n = rndin(1, left);
			*q++ = (uint8_t)n;
			(*nb)++;
			left -= n;
			if (left == 0)
				break;
			n = rndin(1, left);
			*q++ = (uint8_t)n;
			(*nb)++;
		}
	}
	return (size_t)(q - p);
}

typedef size_t Make(uint8_t*, int, int);

static uint8_t	*bank;	/* the tests' bank of sprites or masks */

/*
 * At bank, n random sprites or masks of make's, each up to w by h, 0
 * wide at times where zero is set, after the table of their offsets and
 * the bank's end.
 */
static void
rndbank(int n, Make *make, int w, int h, int zero)
{
	uint8_t *p;
	int k, dx, dy;

	if (bank == NULL && (bank = malloc(Nbank)) == NULL) {
		fail("no memory for a bank");
		exit(2);
	}
	p = bank + 4*(n + 1);
	for (k = 0; k < n; k++) {
		put32(bank + 4*k, (uint32_t)(p - bank));
		dx = rndin(1, w);
		if (zero && rnd() % 16 == 0)
			dx = 0;
		dy = rndin(1, h);
		p += make(p, dx, dy);
	}
	put32(bank + 4*n, (uint32_t)(p - bank));
}

/* the most a bank's sprites span across and down: small mostly, 255 at times */
static int
rndspan(void)
{
	if (rnd() % 4 == 0)
		return 255;
	return 48;
}

/* A bank of n random sprites or masks of make's, as rndbank's, their spans random, 0 wide at times. */
static void
rndspans(int n, Make *make)
{
	int w, h;

	w = rndspan();
	h = rndspan();
	rndbank(n, make, w, h, 1);
}

/* A random place for a sprite of w by h: about the clip, within or across it, or far. */
static void
rndplace(S32 *x, S32 *y, int w, int h)
{
	if (rnd() % 16 == 0) {
		*x = rndcoord();
		*y = rndcoord();
		return;
	}
	*x = rndin(ClipXMin - w - 2, ClipXMax + 2);
	*y = rndin(ClipYMin - h - 2, ClipYMax + 2);
}

/* the 4 bytes of size and hot spot of sprite or mask num of bank b */
static uint8_t*
entry(uint8_t *b, int num)
{
	return b + (b[4*num] | b[4*num+1]<<8 | b[4*num+2]<<16 | (uint32_t)b[4*num+3]<<24);
}

/*
 * A random place for a sprite or mask of w by h, as rndplace's, or at
 * times by the edge of 2^31, where its right or bottom edge may wrap.
 */
static void
rndfar(S32 *x, S32 *y, int w, int h)
{
	switch (rnd() % 32) {
	case 0:
		*x = INT32_MAX - rndin(0, w + 16);
		*y = rndin(ClipYMin - h - 2, ClipYMax + 2);
		break;
	case 1:
		*x = rndin(ClipXMin - w - 2, ClipXMax + 2);
		*y = INT32_MAX - rndin(0, h + 16);
		break;
	default:
		rndplace(x, y, w, h);
		break;
	}
}

/*
 * The place x, y of sprite or mask s, its hot spot signed for a sprite,
 * an edge set at times on an edge of the clip or one beside it.
 */
static void
onedge(const uint8_t *s, S32 *x, S32 *y, int sprite)
{
	S32 hx, hy;

	hx = s[2];
	hy = s[3];
	if (sprite) {
		hx = (int8_t)s[2];
		hy = (int8_t)s[3];
	}
	switch (rnd() % 16) {
	case 0:
		*x = (S32)((U32)ClipXMin - (U32)hx);
		break;
	case 1:
		*x = (S32)((U32)ClipXMin - 1 - (U32)hx);
		break;
	case 2:
		*x = (S32)((U32)ClipXMax + 1 - s[0] - (U32)hx);
		break;
	case 3:
		*x = (S32)((U32)ClipXMax + 2 - s[0] - (U32)hx);
		break;
	case 4:
		*y = (S32)((U32)ClipYMin - (U32)hy);
		break;
	case 5:
		*y = (S32)((U32)ClipYMin - 1 - (U32)hy);
		break;
	case 6:
		*y = (S32)((U32)ClipYMax + 1 - s[1] - (U32)hy);
		break;
	case 7:
		*y = (S32)((U32)ClipYMax + 2 - s[1] - (U32)hy);
		break;
	}
}

/* whether the edge v + n - 1 of n pixels from v wraps past 2^31 */
static int
edgepast(S32 v, int n)
{
	if (n == 0)
		return v == INT32_MIN;
	return v > INT32_MAX - (n - 1);
}

/*
 * Whether sprite or mask s at x, y, its hot spot signed for a sprite,
 * has its right or bottom edge past 2^31, a mask 0 wide aside: the
 * assembly draws it far from the screen, or skips 2^31 lines of it,
 * until it faults, and the C nothing of it.
 */
static int
pastedge(const uint8_t *s, S32 x, S32 y, int sprite)
{
	S32 hx, hy;

	hx = s[2];
	hy = s[3];
	if (sprite) {
		hx = (int8_t)s[2];
		hy = (int8_t)s[3];
	}
	x = (S32)((U32)x + (U32)hx);
	y = (S32)((U32)y + (U32)hy);
	if (!sprite && s[0] == 0)
		return edgepast(y, s[1]);
	return edgepast(x, s[0]) || edgepast(y, s[1]);
}

/*
 * Whether AffGraph's clipped path draws sprite s at x, y: a sprite 0
 * wide there gives its copy a count of 0, which the assembly takes for
 * 2^32 until it faults.
 */
static int
clipdraws(const uint8_t *s, S32 x, S32 y)
{
	S32 x1, y1;

	x = (S32)((U32)x + (U32)(int8_t)s[2]);
	y = (S32)((U32)y + (U32)(int8_t)s[3]);
	x1 = (S32)((U32)x + s[0] - 1);
	y1 = (S32)((U32)y + s[1] - 1);
	if (x > ClipXMax || y > ClipYMax || x1 < ClipXMin || y1 < ClipYMin)
		return 0;
	return x < ClipXMin || y < ClipYMin || x1 > ClipXMax || y1 > ClipYMax;
}

/*
 * A mask 0 wide at x, whose left then lies at INT32_MIN at times: the
 * clipped path takes it 2^31 left of the clip, OffsetBegin past it.
 */
static void
leftmost(const uint8_t *s, S32 *x)
{
	if (s[0] == 0 && rnd() % 4 == 0)
		*x = (S32)((U32)INT32_MIN - s[2]);
}


/* ScreenXMin and its kin random and alike on both sides. */
static void
rndscreenxy(void)
{
	size_t i;

	for (i = 0; i < nelem(screenvars); i++) {
		*screenvars[i] = (S32)rnd();
		*img(screennames[i]) = (uint32_t)*screenvars[i];
	}
}

/* Whether ScreenXMin and its kin are the image's. */
static int
screenxysame(char *what)
{
	size_t i;
	int ok;

	ok = 1;
	for (i = 0; i < nelem(screenvars); i++) {
		if (!same(img(screennames[i]), screenvars[i], sizeof *screenvars[i])) {
			fail("%s: %s %d, want %d", what, screennames[i], *screenvars[i], (S32)*img(screennames[i]));
			ok = 0;
		}
	}
	return ok;
}

/* Whether the values a and c returned are alike. */
static int
retsame(char *what, S32 a, S32 c)
{
	if (same(&a, &c, sizeof c))
		return 1;
	fail("%s returned %#x, want %#x", what, c, a);
	return 0;
}

/* A sprite case's report, for a failure. */
static void
spritedump(int num, S32 x, S32 y)
{
	uint8_t *p;

	p = bank + (bank[4*num] | bank[4*num+1]<<8 | bank[4*num+2]<<16 | (uint32_t)bank[4*num+3]<<24);
	fprintf(stderr, "\tsprite %d, %u by %u, hot spot %d, %d, at %d, %d, clip %d, %d, %d, %d, screen %u by %u\n",
		num, p[0], p[1], (int8_t)p[2], (int8_t)p[3], x, y, ClipXMin, ClipYMin, ClipXMax, ClipYMax,
		logs.pitch, logs.lines);
}

static void
graph(void)
{
	S32 x, y, a, c, ax[4], cx[4];
	Saved saved;
	int n, num, nsprites, k;

	save(&saved);
	nsprites = 1;
	for (n = 0; n < 8000; n++) {
		if (n % 16 == 0) {
			rndlog();
			nsprites = rndin(1, 8);
			rndspans(nsprites, rndsprite);
		}
		rndclip();
		rndscreenxy();
		num = rndin(0, nsprites - 1);
		rndfar(&x, &y, 255, 255);
		onedge(entry(bank, num), &x, &y, 1);
		if (pastedge(entry(bank, num), x, y, 1)) {
			AffGraph(num, x, y, bank);
			if (!scrsame(&logs, "AffGraph past 2^31")) {
				spritedump(num, x, y);
				break;
			}
			continue;
		}
		if (entry(bank, num)[0] == 0 && clipdraws(entry(bank, num), x, y))
			continue;
		a = asm_AffGraph(num, x, y, bank);
		c = AffGraph(num, x, y, bank);
		if (!scrsame(&logs, "AffGraph") || !screenxysame("AffGraph") || !retsame("AffGraph", a, c)) {
			spritedump(num, x, y);
			break;
		}
		for (k = 0; k < 4; k++)
			ax[k] = cx[k] = (S32)rnd();
		k = n % 2;
		a = asm_GetDxDyGraph(num, &ax[0], &ax[k], bank);
		c = GetDxDyGraph(num, &cx[0], &cx[k], bank);
		if (!same(ax, cx, sizeof cx) || !retsame("GetDxDyGraph", a, c)) {
			fail("GetDxDyGraph: %d, %d, want %d, %d", cx[0], cx[1], ax[0], ax[1]);
			spritedump(num, x, y);
			break;
		}
		a = asm_GetBoxGraph(num, &ax[0], &ax[k], &ax[2], &ax[3 - k], bank);
		c = GetBoxGraph(num, &cx[0], &cx[k], &cx[2], &cx[3 - k], bank);
		if (!same(ax, cx, sizeof cx) || !retsame("GetBoxGraph", a, c)) {
			fail("GetBoxGraph: %d, %d, %d, %d, want %d, %d, %d, %d", cx[0], cx[1], cx[2], cx[3],
				ax[0], ax[1], ax[2], ax[3]);
			spritedump(num, x, y);
			break;
		}
	}
	restore(&saved);
}

enum
{
	Nmask = 1<<17,	/* the bytes of a mask's buffer, past the largest */
};

static void
calcmask(void)
{
	static uint8_t am[Nmask + 2*Guard], cm[Nmask + 2*Guard];
	S32 a, c;
	int n, num, nsprites;

	nsprites = 1;
	for (n = 0; n < 4000; n++) {
		if (n % 16 == 0) {
			nsprites = rndin(1, 8);
			rndspans(nsprites, rndsprite);
			rndfill(am, sizeof am);
			memcpy(cm, am, sizeof cm);
		}
		num = rndin(0, nsprites - 1);
		a = asm_CalcGraphMsk(num, bank, am + Guard);
		c = CalcGraphMsk(num, bank, cm + Guard);
		if (!same(am, cm, sizeof cm) || !retsame("CalcGraphMsk", a, c)) {
			fail("CalcGraphMsk: masks apart");
			spritedump(num, 0, 0);
			break;
		}
	}
}

/* ColMask random and alike on both sides */
static void
rndcolmask(void)
{
	ColMask = (U8)rnd();
	*(uint8_t*)img("ColMask") = ColMask;
}

static void
affmask(void)
{
	S32 x, y, a, c, ax[2], cx[2];
	U8 colmask;
	uint8_t acolmask;
	Saved saved;
	Regs r;
	int n, num, nmasks, k;

	save(&saved);
	colmask = ColMask;
	acolmask = *(uint8_t*)img("ColMask");
	nmasks = 1;
	for (n = 0; n < 8000; n++) {
		if (n % 16 == 0) {
			rndlog();
			nmasks = rndin(1, 8);
			rndspans(nmasks, rndmask);
		}
		rndclip();
		rndscreenxy();
		rndcolmask();
		num = rndin(0, nmasks - 1);
		rndfar(&x, &y, 255 + 15, 255 + 15);
		onedge(entry(bank, num), &x, &y, 0);
		leftmost(entry(bank, num), &x);
		if (pastedge(entry(bank, num), x, y, 0)) {
			AffMask(num, x, y, bank);
			if (!scrsame(&logs, "AffMask past 2^31")) {
				spritedump(num, x, y);
				break;
			}
			continue;
		}
		a = asm_AffMask(num, x, y, bank);
		c = AffMask(num, x, y, bank);
		if (!scrsame(&logs, "AffMask") || !screenxysame("AffMask") || !retsame("AffMask", a, c)) {
			spritedump(num, x, y);
			break;
		}
		ax[0] = cx[0] = (S32)rnd();
		ax[1] = cx[1] = (S32)rnd();
		k = n % 2;
		regsinit(&r);
		r.eax = (uint32_t)num;
		r.ebx = (uint32_t)(uintptr_t)&ax[0];
		r.ecx = (uint32_t)(uintptr_t)&ax[k];
		r.esi = (uint32_t)(uintptr_t)bank;
		if (!replaying)
			regcall(sym("GetDxDyMask"), &r);
		a = (S32)r.eax;
		c = (GetDxDyMask)(num, &cx[0], &cx[k], bank);
		if (!same(ax, cx, sizeof cx) || !retsame("GetDxDyMask", a, c)) {
			fail("GetDxDyMask: %d, %d, want %d, %d", cx[0], cx[1], ax[0], ax[1]);
			spritedump(num, x, y);
			break;
		}
	}
	ColMask = colmask;
	*(uint8_t*)img("ColMask") = acolmask;
	restore(&saved);
}

static void
copymask(void)
{
	S32 x, y, a, c;
	Saved saved;
	int n, num, nmasks;

	save(&saved);
	nmasks = 1;
	for (n = 0; n < 8000; n++) {
		if (n % 16 == 0) {
			rndlog();
			newscreen(&other, logs.pitch, logs.lines);
			nmasks = rndin(1, 8);
			rndspans(nmasks, rndmask);
		}
		rndclip();
		rndscreenxy();
		num = rndin(0, nmasks - 1);
		rndfar(&x, &y, 255 + 15, 255 + 15);
		onedge(entry(bank, num), &x, &y, 0);
		leftmost(entry(bank, num), &x);
		if (entry(bank, num)[0] == 0 && (S32)((U32)x + entry(bank, num)[2]) == INT32_MIN
		&& (ClipXMin & 0xff) == 0)
			continue;
		if (pastedge(entry(bank, num), x, y, 0)) {
			CopyMask(num, x, y, bank, other.c + Guard);
			if (!scrsame(&logs, "CopyMask past 2^31")) {
				spritedump(num, x, y);
				break;
			}
			continue;
		}
		a = asm_CopyMask(num, x, y, bank, other.a + Guard);
		c = CopyMask(num, x, y, bank, other.c + Guard);
		if (!scrsame(&logs, "CopyMask") || !scrsame(&other, "CopyMask") || !screenxysame("CopyMask")
		|| !retsame("CopyMask", a, c)) {
			spritedump(num, x, y);
			break;
		}
	}
	restore(&saved);
}

/* The font: PtrFont, InterLeave and InterSpace alike on both sides. */
static void
setfont(void *font, S32 leave, S32 space)
{
	PtrFont = font;
	InterLeave = leave;
	InterSpace = space;
	*img("PtrFont") = (uint32_t)(uintptr_t)font;
	*img("InterLeave") = (uint32_t)leave;
	*img("InterSpace") = (uint32_t)space;
}

/* the font's state, kept and put back on both sides */
typedef struct Fontstate Fontstate;

struct Fontstate
{
	void	*font;
	S32	leave, space;
	uint32_t	afont, aleave, aspace;
	U8	colmask;
	uint8_t	acolmask;
};

static void
fontkeep(Fontstate *f)
{
	f->font = PtrFont;
	f->leave = InterLeave;
	f->space = InterSpace;
	f->afont = *img("PtrFont");
	f->aleave = *img("InterLeave");
	f->aspace = *img("InterSpace");
	f->colmask = ColMask;
	f->acolmask = *(uint8_t*)img("ColMask");
}

static void
fontback(Fontstate *f)
{
	PtrFont = f->font;
	InterLeave = f->leave;
	InterSpace = f->space;
	*img("PtrFont") = f->afont;
	*img("InterLeave") = f->aleave;
	*img("InterSpace") = f->aspace;
	ColMask = f->colmask;
	*(uint8_t*)img("ColMask") = f->acolmask;
}

/* A random string of up to n characters at s, spaces among them. */
static void
rndstring(char *s, int n)
{
	int k, len;

	len = rndin(0, n);
	for (k = 0; k < len; k++) {
		s[k] = (char)rndin(1, 255);
		if (rnd() % 6 == 0)
			s[k] = ' ';
	}
	s[len] = '\0';
}

/* A string case's report, for a failure. */
static void
stringdump(char *s, S32 x, S32 y)
{
	fprintf(stderr, "\tat %d, %d, InterLeave %d, InterSpace %d, ColMask %#x, the string", x, y,
		InterLeave, InterSpace, ColMask);
	for (; *s != '\0'; s++)
		fprintf(stderr, " %02x", (U8)*s);
	fprintf(stderr, "\n");
}

/*
 * Whether Font draws a character of s from x, y past 2^31, as
 * pastedge has it, the font's spacing taken as it is.
 */
static int
fontpast(char *s, S32 x, S32 y)
{
	uint8_t *m;
	U32 c;

	for (; (c = (U8)*s) != 0; s++) {
		if (c == ' ') {
			x = (S32)((U32)x + (U32)InterSpace);
			continue;
		}
		m = entry(PtrFont, (int)c);
		if (pastedge(m, x, y, 0))
			return 1;
		x = (S32)((U32)x + (U32)InterLeave + m[0]);
	}
	return 0;
}

/*
 * SizeFont on s, and CarFont and Font at x, y but where a character
 * falls past 2^31: whether they agree.
 */
static int
fontone(char *s, S32 x, S32 y)
{
	S32 a, c;

	a = asm_SizeFont(s);
	c = SizeFont(s);
	if (!retsame("SizeFont", a, c))
		return 0;
	if (fontpast(s, x, y))
		return 1;
	rndscreenxy();
	a = asm_CarFont(x, y, s[0]);
	c = CarFont(x, y, s[0]);
	if (!scrsame(&logs, "CarFont") || !screenxysame("CarFont") || !retsame("CarFont", a, c))
		return 0;
	rndscreenxy();
	a = asm_Font(x, y, s);
	c = Font(x, y, s);
	if (!scrsame(&logs, "Font") || !screenxysame("Font") || !retsame("Font", a, c))
		return 0;
	return 1;
}

static void
font(void)
{
	char s[64];
	S32 x, y, leave, space;
	Fontstate f;
	Saved saved;
	int n;

	save(&saved);
	fontkeep(&f);
	for (n = 0; n < 4000; n++) {
		if (n % 64 == 0) {
			rndlog();
			rndbank(256, rndmask, 16, 16, 0);
		}
		rndclip();
		rndcolmask();
		leave = rndin(-2, 4);
		space = rndin(0, 12);
		if (n % 8 == 0) {
			leave = (S32)rnd();
			space = (S32)rnd();
		}
		setfont(bank, leave, space);
		if (n % 256 == 3)
			setfont(NULL, leave, space);
		rndstring(s, sizeof s - 1);
		if (s[0] == '\0' || PtrFont == NULL) {
			if (!retsame("Font", asm_Font(0, 0, s), Font(0, 0, s)))
				break;
			continue;
		}
		x = rndin(ClipXMin - 40, ClipXMax);
		y = rndin(ClipYMin - 20, ClipYMax);
		if (!fontone(s, x, y)) {
			stringdump(s, x, y);
			break;
		}
	}
	fontback(&f);
	restore(&saved);
}

/*
 * Sprite 0 of the bank b, as the game's files have them, its mask made
 * at am and cm, nm bytes with their guard bands, then the sprite and its
 * mask drawn, and the mask copied from other, at random places about
 * random clips: whether they agree.
 */
static int
spriteone(uint8_t *b, uint8_t *am, uint8_t *cm, size_t nm, int places)
{
	static uint8_t mb[8 + Nmask];
	S32 x, y, a, c;
	int k;

	a = asm_CalcGraphMsk(0, b, am + Guard);
	c = CalcGraphMsk(0, b, cm + Guard);
	if (!same(am, cm, nm)) {
		fail("CalcGraphMsk: masks apart");
		return 0;
	}
	if (!retsame("CalcGraphMsk", a, c))
		return 0;
	put32(mb, 8);
	memcpy(mb + 8, cm + Guard, (size_t)c);
	for (k = 0; k < places; k++) {
		rndclip();
		rndscreenxy();
		rndplace(&x, &y, b[8], b[9]);
		if (pastedge(b + 8, x, y, 1) || pastedge(mb + 8, x, y, 0))
			continue;
		a = asm_AffGraph(0, x, y, b);
		c = AffGraph(0, x, y, b);
		if (!scrsame(&logs, "AffGraph") || !screenxysame("AffGraph") || !retsame("AffGraph", a, c))
			return 0;
		rndcolmask();
		rndscreenxy();
		a = asm_AffMask(0, x, y, mb);
		c = AffMask(0, x, y, mb);
		if (!scrsame(&logs, "AffMask") || !screenxysame("AffMask") || !retsame("AffMask", a, c))
			return 0;
		a = asm_CopyMask(0, x, y, mb, other.a + Guard);
		c = CopyMask(0, x, y, mb, other.c + Guard);
		if (!scrsame(&logs, "CopyMask") || !retsame("CopyMask", a, c))
			return 0;
	}
	return 1;
}

static void
sprites(void)
{
	static uint8_t am[Nmask + 2*Guard], cm[Nmask + 2*Guard];
	uint8_t *e, *h;
	uint32_t size;
	char s[64];
	S32 x, y, leave, space;
	Fontstate f;
	Saved saved;
	int k, n, brk0, nbrk;

	save(&saved);
	fontkeep(&f);
	newscreen(&logs, 640, 480);
	setlog(&logs);
	newscreen(&other, 640, 480);
	rndfill(am, sizeof am);
	memcpy(cm, am, sizeof cm);
	n = hqrentries("SPRITES.HQR");
	for (k = 0; k < n; k++) {
		if ((e = hqr("SPRITES.HQR", k, &size)) == NULL)
			continue;
		if (!spriteone(e, am, cm, sizeof cm, 2)) {
			fprintf(stderr, "\tSPRITES.HQR's entry %d\n", k);
			free(e);
			goto out;
		}
		free(e);
	}
	newscreen(&logs, 320, 240);
	setlog(&logs);
	newscreen(&other, 320, 240);
	if ((h = hqr("LBA_BKG.HQR", 0, &size)) != NULL) {
		brk0 = h[6] | h[7]<<8;
		nbrk = h[8] | h[9]<<8;
		free(h);
		for (k = 0; k < nbrk; k++) {
			if ((e = hqr("LBA_BKG.HQR", brk0 + k, &size)) == NULL)
				continue;
			if (bank == NULL && (bank = malloc(Nbank)) == NULL) {
				fail("no memory for a bank");
				exit(2);
			}
			put32(bank, 8);
			put32(bank + 4, 8 + size);
			memcpy(bank + 8, e, size);
			free(e);
			if (!spriteone(bank, am, cm, sizeof cm, k%4 == 0)) {
				fprintf(stderr, "\tthe brick %d\n", k);
				goto out;
			}
		}
	}
	newscreen(&logs, 640, 480);
	setlog(&logs);
	if ((e = hqr("RESS.HQR", 1, &size)) != NULL) {
		for (k = 0; k < 1000; k++) {
			rndclip();
			rndcolmask();
			leave = 2;
			space = 8;
			if (k % 4 == 0) {
				leave = rndin(-2, 4);
				space = rndin(0, 12);
			}
			setfont(e, leave, space);
			rndstring(s, sizeof s - 1);
			x = rndin(ClipXMin - 40, ClipXMax);
			y = rndin(ClipYMin - 20, ClipYMax);
			if (s[0] != '\0' && !fontone(s, x, y)) {
				fprintf(stderr, "\tthe font of RESS.HQR\n");
				stringdump(s, x, y);
				break;
			}
		}
		fontback(&f);
		free(e);
	}
out:
	fontback(&f);
	restore(&saved);
}

/*
 * Whether CopyBlock clips the block x0, y0, x1, y1 to one whose width or
 * height, wrapping past 2^31, the assembly takes for 2^31 or more.
 */
static int
blockwraps(S32 x0, S32 y0, S32 x1, S32 y1)
{
	if (x0 > ClipXMax || y0 > ClipYMax)
		return 0;
	x0 = __max(x0, ClipXMin);
	y0 = __max(y0, ClipYMin);
	x1 = __min(x1, ClipXMax);
	y1 = __min(y1, ClipYMax);
	if (x1 < x0 && (S32)((U32)x1 - (U32)x0) >= 0)
		return 1;
	if ((S32)((U32)x1 - (U32)x0) < 0)
		return 0;
	return y1 < y0 && (S32)((U32)y1 - (U32)y0) >= 0;
}

/* A random block's x0, x1, y0 and y1 about the clip, maybe upside down or far. */
static void
rndblock(S32 *x0, S32 *y0, S32 *x1, S32 *y1)
{
	*x0 = rndabout(ClipXMin, ClipXMax);
	*x1 = rndabout(ClipXMin, ClipXMax);
	*y0 = rndabout(ClipYMin, ClipYMax);
	*y1 = rndabout(ClipYMin, ClipYMax);
}

typedef void Asmblock(S32, S32, S32, S32, const void*, S32, S32, const void*);
typedef void Cblock(S32, S32, S32, S32, void*, S32, S32, void*);

static void
cpyblock(void)
{
	static Asmblock *asmforms[] = { asm_CopyBlock, asm_CopyBlockIncrust };
	static Cblock *cforms[] = { CopyBlock, CopyBlockIncrust };
	static char *names[] = { "CopyBlock", "CopyBlockIncrust" };
	S32 x0, y0, x1, y1, xd, yd, t;
	Saved saved;
	Page *src;
	int n, f, failed;

	save(&saved);
	failed = 0;
	src = &other;
	for (f = 0; f < 2; f++) {
		for (n = 0; n < 6000 && !failed; n++) {
			if (n % 16 == 0) {
				rndlog();
				newscreen(&other, logs.pitch, logs.lines);
				src = &other;
				if (n % 32 == 0)
					src = &logs;
			}
			rndclip();
			rndblock(&x0, &y0, &x1, &y1);
			if (n % 4 != 0 && x1 < x0) {
				t = x0;
				x0 = x1;
				x1 = t;
			}
			if (n % 4 != 0 && y1 < y0) {
				t = y0;
				y0 = y1;
				y1 = t;
			}
			if (n % 4 == 1)
				x1 = x0 + rndin(0, 20);
			xd = rndabout(ClipXMin, ClipXMax);
			yd = rndabout(ClipYMin, ClipYMax);
			if (src == &logs && n % 2 == 1) {
				xd = x0 + rndin(-4, 4);
				yd = y0;
				if (n % 8 == 3)
					yd += rndin(-1, 1);
			}
			if (!blockwraps(x0, y0, x1, y1))
				asmforms[f](x0, y0, x1, y1, src->a + Guard, xd, yd, logs.a + Guard);
			cforms[f](x0, y0, x1, y1, src->c + Guard, xd, yd, logs.c + Guard);
			if (!scrsame(&logs, names[f]) || !scrsame(&other, names[f])) {
				fprintf(stderr, "\tfrom %d, %d, %d, %d onto %d, %d, %s, clip %d, %d, %d, %d, screen %u by %u\n",
					x0, y0, x1, y1, xd, yd, src == &logs ? "the same screen" : "another screen",
					ClipXMin, ClipYMin, ClipXMax, ClipYMax, logs.pitch, logs.lines);
				failed = 1;
			}
		}
	}
	restore(&saved);
}

static void
block(void)
{
	static uint8_t a[Maxpitch*Maxlines + 2*Guard], c[Maxpitch*Maxlines + 2*Guard];
	S32 x0, y0, x1, y1;
	size_t nb;
	Saved saved;
	int n;

	save(&saved);
	for (n = 0; n < 4000; n++) {
		if (n % 16 == 0)
			rndlog();
		x0 = rndin(0, logs.pitch - 1);
		x1 = rndin(x0 - 1, logs.pitch - 1);
		y0 = rndin(0, logs.lines - 1);
		y1 = rndin(y0, logs.lines - 1);
		nb = (size_t)(x1 - x0 + 1)*(size_t)(y1 - y0 + 1) + 2*Guard;
		rndfill(a, nb);
		memcpy(c, a, nb);
		if (n % 2 == 0) {
			asm_SaveBlock(logs.a + Guard, a + Guard, x0, y0, x1, y1);
			SaveBlock(logs.c + Guard, c + Guard, x0, y0, x1, y1);
		} else {
			asm_RestoreBlock(logs.a + Guard, a + Guard, x0, y0, x1, y1);
			RestoreBlock(logs.c + Guard, c + Guard, x0, y0, x1, y1);
		}
		if (!scrsame(&logs, n % 2 ? "RestoreBlock" : "SaveBlock") || !same(a, c, nb)) {
			fail("%s: the buffers apart", n % 2 ? "RestoreBlock" : "SaveBlock");
			fprintf(stderr, "\tthe block %d, %d, %d, %d, screen %u by %u\n", x0, y0, x1, y1,
				logs.pitch, logs.lines);
			break;
		}
	}
	restore(&saved);
}

/* ModeDesiredX random, as the tests take it, and alike on both sides */
static void
setmodex(U32 x)
{
	ModeDesiredX = x;
	*img("ModeDesiredX") = x;
}

static void
scalebox(void)
{
	S32 xs0, ys0, xs1, ys1, xd0, yd0, xd1, yd1;
	U32 modex;
	uint32_t amodex;
	Saved saved;
	Page *src;
	int n;

	save(&saved);
	modex = ModeDesiredX;
	amodex = *img("ModeDesiredX");
	src = &other;
	for (n = 0; n < 4000; n++) {
		if (n % 16 == 0) {
			rndlog();
			newscreen(&other, logs.pitch, logs.lines);
			src = &other;
			if (n % 32 == 0)
				src = &logs;
		}
		xs0 = rndin(0, logs.pitch - 1);
		xs1 = rndin(xs0, logs.pitch - 1);
		ys0 = rndin(0, logs.lines - 1);
		ys1 = rndin(ys0, logs.lines - 1);
		xd0 = rndin(0, logs.pitch - 1);
		xd1 = rndin(xd0, logs.pitch - 1);
		yd0 = rndin(0, logs.lines - 1);
		yd1 = rndin(yd0, logs.lines - 1);
		setmodex(logs.pitch);
		if (n % 4 == 0)
			setmodex((U32)rndin(0, logs.pitch));
		asm_ScaleBox(xs0, ys0, xs1, ys1, src->a + Guard, xd0, yd0, xd1, yd1, logs.a + Guard);
		ScaleBox(xs0, ys0, xs1, ys1, src->c + Guard, xd0, yd0, xd1, yd1, logs.c + Guard);
		if (!scrsame(&logs, "ScaleBox") || !scrsame(&other, "ScaleBox")) {
			fprintf(stderr, "\tfrom %d, %d, %d, %d onto %d, %d, %d, %d, %s, ModeDesiredX %u, screen %u by %u\n",
				xs0, ys0, xs1, ys1, xd0, yd0, xd1, yd1, src == &logs ? "the same screen" : "another screen",
				ModeDesiredX, logs.pitch, logs.lines);
			break;
		}
	}
	ModeDesiredX = modex;
	*img("ModeDesiredX") = amodex;
	restore(&saved);
}

enum
{
	Ntransp = 256*256,	/* the bytes of a table of transparency */
};

/*
 * A random sprite as ScaleSprite draws it at p, w by h, its hot spot
 * random, its pixels 0 often. It returns its size.
 */
static size_t
rndraw(uint8_t *p, int w, int h)
{
	int k;

	p[0] = (uint8_t)w;
	p[1] = (uint8_t)h;
	p[2] = (uint8_t)rnd();
	p[3] = (uint8_t)rnd();
	for (k = 0; k < w*h; k++)
		p[4 + k] = rndpixel();
	return 4 + (size_t)w*(size_t)h;
}

/* a random factor of ScaleSprite's, 16.16, of every kind, the faulting 1 and 2 among them */
static S32
rndfactor(void)
{
	static const S32 special[] = {
		0, -1, INT32_MIN, 1, 2, 3, 0x10000, 0x7fffffff, 0x8000, 0x20000, 0x20004, 0xeeef,
	};

	switch (rnd() % 4) {
	case 0:
		return special[rnd() % nelem(special)];
	case 1:
		return (S32)rnd();
	default:
		return rndin(0x1000, 0x40000);
	}
}

/* bits 16 to 47 of a * b, as the scalers take a scaled size */
static S32
scaled(S32 a, S32 b)
{
	return (S32)(uint32_t)((uint64_t)((int64_t)a * b) >> 16);
}

/*
 * The place x, y of sprite s scaled by fx and fy, an edge of its scaled
 * box set at times on an edge of the clip or one beside it, as the
 * scalers clip it: a left or top edge on the clip's, one short of it or
 * past its right or bottom, a right or bottom edge on the clip's left
 * or top, or on its right or bottom, or one past.
 */
static void
clipedge(const uint8_t *s, S32 fx, S32 fy, S32 *x, S32 *y)
{
	S32 w, h, hx, hy;

	if (fx <= 0)
		fx = 0x7fffffff;
	if (fy <= 0)
		fy = 0x7fffffff;
	w = s[0];
	h = s[1];
	hx = (int8_t)s[2];
	hy = (int8_t)s[3];
	if (fx != 0x10000 || fy != 0x10000) {
		w = scaled(s[0], fx);
		h = scaled(s[1], fy);
		hx = scaled((int8_t)s[2], fx);
		hy = scaled((int8_t)s[3], fy);
	}
	if (rnd() % 2 == 0)
		return;
	switch (rnd() % 12) {
	case 0:
		*x = (S32)((U32)ClipXMin - (U32)hx);
		break;
	case 1:
		*x = (S32)((U32)ClipXMax + 1 - (U32)hx);
		break;
	case 2:
		*x = (S32)((U32)ClipXMin - (U32)w - (U32)hx);
		break;
	case 3:
		*y = (S32)((U32)ClipYMin - (U32)hy);
		break;
	case 4:
		*y = (S32)((U32)ClipYMax + 1 - (U32)hy);
		break;
	case 5:
		*y = (S32)((U32)ClipYMin - (U32)h - (U32)hy);
		break;
	case 6:
		*x = (S32)((U32)ClipXMin - 1 - (U32)hx);
		break;
	case 7:
		*y = (S32)((U32)ClipYMin - 1 - (U32)hy);
		break;
	case 8:
		*x = (S32)((U32)ClipXMax - (U32)w - (U32)hx);
		break;
	case 9:
		*x = (S32)((U32)ClipXMax + 1 - (U32)w - (U32)hx);
		break;
	case 10:
		*y = (S32)((U32)ClipYMax - (U32)h - (U32)hy);
		break;
	default:
		*y = (S32)((U32)ClipYMax + 1 - (U32)h - (U32)hy);
		break;
	}
}

/* the 32 bits at p, as the image's patched immediates lie */
static uint32_t
get32(const uint8_t *p)
{
	return p[0] | p[1]<<8 | p[2]<<16 | (uint32_t)p[3]<<24;
}

static Patch scalespipatches[] = {
	{ "X_Dec", "ScaleSprite", 0x26d, "\x81\xc3", &patch_ScaleSprite_X_Dec, { 0 }, 0 },
	{ "X_Int", "ScaleSprite", 0x273, "\x81\xd6", &patch_ScaleSprite_X_Int, { 0 }, 0 },
	{ "Y_Dec", "ScaleSprite", 0x280, "\x81\xc3", &patch_ScaleSprite_Y_Dec, { 0 }, 0 },
	{ "Y_Int", "ScaleSprite", 0x286, "\x81\xd2", &patch_ScaleSprite_Y_Int, { 0 }, 0 },
};

static Patch scalesptpatches[] = {
	{ "X_Dec", "ScaleSpriteTransp", 0x282, "\x81\xc3", &patch_ScaleSpriteTransp_X_Dec, { 0 }, 0 },
	{ "X_Int", "ScaleSpriteTransp", 0x288, "\x81\xd6", &patch_ScaleSpriteTransp_X_Int, { 0 }, 0 },
	{ "Y_Dec", "ScaleSpriteTransp", 0x2a6, "\x81\xc3", &patch_ScaleSpriteTransp_Y_Dec, { 0 }, 0 },
	{ "Y_Int", "ScaleSpriteTransp", 0x2ac, "\x81\xd2", &patch_ScaleSpriteTransp_Y_Int, { 0 }, 0 },
};

/* the tables ScaleSpriteTransp patches in, their offsets in the routine, the instruction's bytes, and ours */
static struct
{
	char	*label;
	U32	off;
	U8	**ours;
	uint8_t	a0[4];	/* the image's immediate, and ours, as the test began */
	U8	*c0;
} transppatches[] = {
	{ "Ptr_Transp", 0x297, &patch_ScaleSpriteTransp_Ptr_Transp, { 0 }, NULL },
	{ "Ptr_Transp1", 0x460, &patch_ScaleSpriteTransp_Ptr_Transp1, { 0 }, NULL },
};

/*
 * Whether the tables ScaleSpriteTransp patched in are t on both sides,
 * as offsets from t: the image's took t, as ours did.
 */
static int
transpsame(uint8_t *t)
{
	uint8_t *b;
	uint32_t a, c;
	size_t i;

	for (i = 0; i < nelem(transppatches); i++) {
		b = (uint8_t*)sym("ScaleSpriteTransp") + transppatches[i].off;
		if (!replaying && memcmp(b - 2, "\x8a\x80", 2) != 0)
			fail("ScaleSpriteTransp+%#x: not %s's instruction", transppatches[i].off, transppatches[i].label);
		a = get32(b) - (uint32_t)(uintptr_t)t;
		c = (uint32_t)(*transppatches[i].ours - t);
		if (!same(&a, &c, sizeof c)) {
			fail("ScaleSpriteTransp: %s %#x past the table, want %#x", transppatches[i].label, c, a);
			return 0;
		}
	}
	return 1;
}

static void
scalespt(void)
{
	static const S32 outside[] = { 32000, -32000, 32000, -32000 };
	static uint8_t *t;
	S32 x, y, fx, fy, cxy[4];
	U32 modex;
	uint32_t amodex;
	Saved saved;
	size_t i;
	int n, num, nsprites, transp, w, h;

	if (t == NULL && (t = malloc(Ntransp)) == NULL) {
		fail("no memory for a table");
		exit(2);
	}
	save(&saved);
	modex = ModeDesiredX;
	amodex = *img("ModeDesiredX");
	patchkeep(scalespipatches, nelem(scalespipatches));
	patchkeep(scalesptpatches, nelem(scalesptpatches));
	for (i = 0; i < nelem(transppatches); i++) {
		memcpy(transppatches[i].a0, (uint8_t*)sym("ScaleSpriteTransp") + transppatches[i].off, 4);
		transppatches[i].c0 = *transppatches[i].ours;
	}
	nsprites = 1;
	for (n = 0; n < 8000; n++) {
		if (n % 16 == 0) {
			rndlog();
			nsprites = rndin(1, 4);
			w = rndspan();
			h = rndspan();
			rndbank(nsprites, rndraw, w, h, 0);
			rndfill(bank + get32(bank + 4*nsprites), Nbank/2);
			rndfill(t, Ntransp);
		}
		rndclip();
		rndscreenxy();
		setmodex(logs.pitch);
		if (n % 4 == 0)
			setmodex((U32)rndin(0, logs.pitch));
		num = rndin(0, nsprites - 1);
		rndplace(&x, &y, 255, 255);
		fx = 0x10000;
		fy = 0x10000;
		if (n % 8 != 0) {
			fx = rndfactor();
			fy = rndfactor();
		}
		clipedge(entry(bank, num), fx, fy, &x, &y);
		transp = n % 2;
		if (n % 8 == 0)
			transp = n / 8 % 2;
		if (fx == 1 || fx == 2 || fy == 1 || fy == 2) {
			if (transp)
				ScaleSpriteTransp(num, x, y, fx, fy, bank, t);
			else
				ScaleSprite(num, x, y, fx, fy, bank);
			cxy[0] = ScreenXMin;
			cxy[1] = ScreenXMax;
			cxy[2] = ScreenYMin;
			cxy[3] = ScreenYMax;
			if (!scrsame(&logs, "ScaleSprite of 1 or 2") || !same(outside, cxy, sizeof cxy)) {
				fail("ScaleSprite of 1 or 2: the box %d, %d, %d, %d", cxy[0], cxy[2], cxy[1], cxy[3]);
				spritedump(num, x, y);
				break;
			}
			continue;
		}
		if (transp) {
			asm_ScaleSpriteTransp(num, x, y, fx, fy, bank, t);
			ScaleSpriteTransp(num, x, y, fx, fy, bank, t);
		} else {
			asm_ScaleSprite(num, x, y, fx, fy, bank);
			ScaleSprite(num, x, y, fx, fy, bank);
		}
		if (!scrsame(&logs, transp ? "ScaleSpriteTransp" : "ScaleSprite")
		|| !screenxysame(transp ? "ScaleSpriteTransp" : "ScaleSprite")
		|| !patchsame(scalespipatches, nelem(scalespipatches), "ScaleSprite")
		|| !patchsame(scalesptpatches, nelem(scalesptpatches), "ScaleSpriteTransp")
		|| (transp && !transpsame(t))) {
			fprintf(stderr, "\tthe factors %#x, %#x, ModeDesiredX %u\n", fx, fy, ModeDesiredX);
			spritedump(num, x, y);
			break;
		}
	}
	for (i = 0; i < nelem(transppatches); i++) {
		memcpy((uint8_t*)sym("ScaleSpriteTransp") + transppatches[i].off, transppatches[i].a0, 4);
		*transppatches[i].ours = transppatches[i].c0;
	}
	patchback(scalespipatches, nelem(scalespipatches));
	patchback(scalesptpatches, nelem(scalesptpatches));
	ModeDesiredX = modex;
	*img("ModeDesiredX") = amodex;
	restore(&saved);
}

Test asvgatests[] = {
	{ "mouse", mouse, NULL },
	{ "clip", clip, NULL },
	{ "box", box, NULL },
	{ "affstr", affstr, NULL },
	{ "copybox", copybox, NULL },
	{ "clrbox", clrbox, NULL },
	{ "blitbox", blitbox, NULL },
	{ "bov", bov, NULL },
	{ "graph", graph, NULL },
	{ "calcmask", calcmask, NULL },
	{ "affmask", affmask, NULL },
	{ "copymask", copymask, NULL },
	{ "font", font, NULL },
	{ "cpyblock", cpyblock, NULL },
	{ "block", block, NULL },
	{ "scalebox", scalebox, NULL },
	{ "scalespt", scalespt, NULL },
	{ "sprites", sprites, "SPRITES.HQR LBA_BKG.HQR RESS.HQR" },
};
int nasvgatests = nelem(asvgatests);
