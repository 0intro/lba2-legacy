#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../../sources/c_extern.h"
#include <polygon/filler.h>
#include "../../sources/plasma.h"
#include "abi.h"
#include "asmoracle.h"
#include "thunks.h"

/*
 * The tests of the game's assembly, sources and sources/3dext. Those
 * named with game at their end read the game's files.
 *
 *	searchcol	SearchBoundColRGB on random palettes, colors and
 *			bounds, each from 0 to 255, and on palettes of one
 *			color, where the first of equals wins
 *	searchcolgame	SearchBoundColRGB on every color of the game's
 *			palettes (RESS.HQR's, its XPL files', SCREEN.HQR's)
 *			against each of them, at 6 bits a component as the
 *			game shifts them and at 8, and on random colors
 *			and bounds
 *	copyframe	CopyFrameDoubleXY through Chooser for each CPU of
 *			cpus, then the form it picked, on random frames, the
 *			screen's other bytes kept, the 387 and MMX compared
 *			after each call, which tells the forms apart
 *	fire		Do_Fire on random work buffers and textures, the
 *			fire anywhere in its texture, from random seeds
 *	firegame	Do_Fire for 300 steps on each fire of the game's
 *			textures, from cold work buffers and the game's seed
 *	plasma		Do_Plasma on random plasmas, from 2 control points a
 *			line to 128 and from 2 points between them to 128,
 *			their heights any or within their colors, anywhere
 *			in a random texture, the menu's plasma for 300 steps,
 *			and ours alone on the plasmas the assembly overruns
 *	plasmagame	Do_Plasma for 300 steps on each plasma of the game's
 *			textures, its control points moving at random
 *	flow		BoxFlow, ShadeBoxBlk and CopyBlockShade on random
 *			points, boxes and blocks, in, across and out of
 *			random clip windows, on screens of 640 to 1024 bytes
 *			a line, their bytes of shade any, and ours alone on
 *			the boxes the assembly overruns and the lines past
 *			TabOffLine
 *	flowgame	ShadeBoxBlk on SCREEN.HQR's pictures through each
 *			XPL file's gouraud colors, on the boxes and levels of
 *			the game's menus, and CopyBlockShade on the columns
 *			and shades of the inventory's maps rolling
 *	lzss		AddString and DeleteString as lzss.c's Compress_LZSS
 *			calls them, on random data of 0 to 20000 bytes, bytes
 *			of any value, of few values, runs and repeats, the
 *			values returned, Match_position and the tree compared
 *	lzssgame	the same on entries of RESS.HQR, SCENE.HQR,
 *			SCREEN.HQR and LBA_BKG.HQR, 16384 bytes of each at
 *			most
 *	grille		grille_a.asm's routines on a random cube and random
 *			blocks: DecompColonne on random columns, the collisions
 *			and codes of points in, at the edges of and out of the
 *			cube, Map2Screen on any cell, GetAdrBlock on every
 *			block, XMap, YMap, ZMap, XScreen and YScreen compared
 *			after each call, and ours alone where WorldCodeBrick's
 *			point lies out of the cube
 *	grillegame	each cube of LBA_BKG.HQR unpacked by DecompColonne as
 *			CopyMapToCube does, with its blocks, the collisions
 *			and codes of points in and about it
 *	zbuf		ZBufBoxOverWrite2 on random boxes, a column wide to
 *			the screen's width, on lines of 640 to 1024 bytes,
 *			ScreenPitch apart from TabOffLine's at times, their Z
 *			buffers about the boxes' Z or random, and ours alone
 *			on the boxes the assembly faults on
 *	rain		LineRain on random drops in, across and out of random
 *			clip windows, points, upright and flat ones among
 *			them, short in Z in the crossed windows, where a clip
 *			can grow DZ hundredfold, Fill_Flag_Fog set or clear,
 *			at times on a ScreenPitch of 0, which keeps a drop on
 *			the row of its first end,
 *			their Z buffers about the drops' Z or random, then
 *			drops flat and upright from out of the window to just
 *			in, slanting ones to its edges, drops across windows
 *			of one column or line, and points about the edges of
 *			their display: the value returned, the screen,
 *			ScreenXMin to ScreenYMax and every patch site, set at
 *			random before, compared after each, and ours alone
 *			where the assembly's idiv faults, on drops of a DZ of
 *			-2^31 clipped whole
 *	xcf		XCF_InitDecompressor, its Patterns compared, then
 *			XCF_DecompressorHeight for heights of 8 to 256 lines
 *			and XCF_Decompressor on random frames of each, their
 *			opcodes of every kind or one alone, their data and
 *			frames before random, before XCF_InitDecompressor
 *			too, the frame and both patch sites compared
 */

/* lzss.c's data, which compress.c reads and writes */
int	Current_position;
int	Match_position;
unsigned char	window[WINDOW_SIZE * 5];
struct deftree	tree[WINDOW_SIZE + 2];

extern U32	FireSeed;	/* fire.c's */

/* dec_xcf.c's */
extern S32	Patterns[256];
extern U8	patch_XCF_Patch_MaxLine;
extern U32	patch_XCF_Patch_CodeLen;

/* linerain.c's patch sites */
extern U32	patch_DELTA_Y, patch_DELTA_X, patch_DELTA_X1, patch_Line, patch_Col;
extern U32	patch_DELTA_Z, patch_IZ;
extern U8	*patch_PtrLog;
extern U16	*patch_PtrZBuf;
extern U32	patch_YDELTA_X, patch_YDELTA_Y, patch_YDELTA_Y1, patch_Col2, patch_Line2;
extern U32	patch_YDELTA_Z, patch_YIZ;
extern U8	*patch_YPtrLog;
extern U16	*patch_YPtrZBuf;

/*
 * The image's address of a symbol, as sym gives it, the names asked for
 * kept: the tests ask for some at each call.
 */
static uintptr_t
img(char *name)
{
	static struct { char *name; uintptr_t va; } cache[64];
	static int ncache;
	int i;

	for (i = 0; i < ncache; i++)
		if (strcmp(cache[i].name, name) == 0)
			return cache[i].va;
	if (ncache == (int)nelem(cache))
		return sym(name);
	cache[ncache].name = name;
	cache[ncache].va = sym(name);
	return cache[ncache++].va;
}

/*
 * The bytes of the file name of the game's directory, their count in *n:
 * NULL, a failure reported, if it cannot be read.
 */
static uint8_t*
gamefile(char *name, uint32_t *n)
{
	char path[1024];
	FILE *f;
	uint8_t *b;
	long size;

	snprintf(path, sizeof path, "%s/%s", gamedir, name);
	f = fopen(path, "rb");
	if (f == NULL) {
		fail("cannot open %s", path);
		return NULL;
	}
	b = NULL;
	if (fseek(f, 0, SEEK_END) == 0 && (size = ftell(f)) > 0 && fseek(f, 0, SEEK_SET) == 0
	&& (b = malloc(size)) != NULL && fread(b, 1, size, f) != (size_t)size) {
		free(b);
		b = NULL;
	}
	fclose(f);
	if (b == NULL) {
		fail("cannot read %s", path);
		return NULL;
	}
	*n = size;
	return b;
}

static uint32_t
get32(const uint8_t *p)
{
	return p[0] | p[1]<<8 | p[2]<<16 | (uint32_t)p[3]<<24;
}

static void
put16(uint8_t *p, uint32_t v)
{
	p[0] = v;
	p[1] = v >> 8;
}

static void
put32(uint8_t *p, uint32_t v)
{
	p[0] = v;
	p[1] = v >> 8;
	p[2] = v >> 16;
	p[3] = v >> 24;
}

/*
 * dst, n bytes, from the LZ stream src of ExpandLZ (lz.asm) whose copies
 * are minbloc bytes at least: each bit of an information byte, low bit
 * first, a byte as it is (1) or a word (0) of 12 bits of distance less
 * one and 4 of length less minbloc.
 */
static void
unlz(uint8_t *dst, const uint8_t *src, uint32_t n, int minbloc)
{
	uint8_t *e;
	uint32_t w, len, dist, k;
	int bit, info;

	e = dst + n;
	while (dst < e) {
		info = *src++;
		for (bit = 0; bit < 8 && dst < e; bit++, info >>= 1) {
			if (info & 1) {
				*dst++ = *src++;
				continue;
			}
			w = src[0] | src[1]<<8;
			src += 2;
			dist = (w >> 4) + 1;
			len = (w & 15) + minbloc;
			for (k = 0; k < len && dst < e; k++, dst++)
				*dst = dst[-(ptrdiff_t)dist];
		}
	}
}

/* the number of entries of the HQR file at b, n bytes long */
static uint32_t
hqrcount(const uint8_t *b, uint32_t n)
{
	if (n < 4 || get32(b) < 4 || get32(b) > n)
		return 0;
	return get32(b)/4 - 1;
}

/*
 * Entry i of the HQR file at b, n bytes long, unpacked, its size in
 * *size: NULL where the file has no such entry.
 */
static uint8_t*
hqrentry(const uint8_t *b, uint32_t n, uint32_t i, uint32_t *size)
{
	uint32_t off, sz, csz;
	int method;
	uint8_t *d;

	if (i >= hqrcount(b, n))
		return NULL;
	off = get32(b + 4*i);
	if (off == 0 || off > n - 10)
		return NULL;
	sz = get32(b + off);
	csz = get32(b + off + 4);
	method = b[off+8] | b[off+9]<<8;
	if (method > 2 || (method == 0 && sz > n - off - 10) || (method != 0 && csz > n - off - 10))
		return NULL;
	d = malloc(sz + 1);
	if (d == NULL)
		return NULL;
	if (method == 0)
		memcpy(d, b + off + 10, sz);
	else
		unlz(d, b + off + 10, sz, method + 1);
	*size = sz;
	return d;
}

/* an animated effect of a texture, as ScanTextureAnimation finds it */
typedef struct Effect Effect;
struct Effect
{
	int	type;		/* 0 plasma, 1 fire */
	int	off;		/* its first pixel in the texture */
	int	width;		/* its pixels across and down */
	int	nbactive;	/* the plasma's control points across and down */
	int	speed;		/* the plasma's */
	int	ncolors;
	uint8_t	colors[256];
};

enum
{
	Texbytes = 256*256,
	Texeffect = 6,		/* RESS.HQR's textures of the inventory */
	Neffects = 16,
};

static uint8_t	gametex[Texbytes];	/* RESS.HQR's textures, the effects' boxes cleared */
static Effect	effects[Neffects];
static int	neffects = -1;

/* The effects of RESS.HQR's textures, as ScanTextureAnimation reads them. */
static void
loadeffects(void)
{
	uint8_t *b, *t, *p;
	uint32_t n, size;
	int x, x1, x2, i;
	Effect *e;

	if (neffects >= 0)
		return;
	neffects = 0;
	b = gamefile("RESS.HQR", &n);
	if (b == NULL)
		return;
	t = hqrentry(b, n, Texeffect, &size);
	free(b);
	if (t == NULL || size != Texbytes) {
		free(t);
		fail("RESS.HQR: no texture of 256 by 256 at %d", Texeffect);
		return;
	}
	memcpy(gametex, t, Texbytes);
	free(t);
	t = gametex;
	for (x = 0; x < Texbytes - 3*256 - 4 && neffects < Neffects; x++) {
		if (t[x] != 1)
			continue;
		e = &effects[neffects];
		e->off = x;
		e->type = t[x+1+2*256];
		p = &t[x+1+256];
		x1 = x2 = x & 0xff;
		while (*p++ == 0)
			if (++x2 == 256)
				break;
		e->width = 2 + x2 - x1;
		if ((e->width & (e->width - 1)) != 0 || e->width > 64)
			return;
		e->nbactive = t[x+2+2*256] != 0 ? t[x+2+2*256] : 4;
		e->speed = t[x+3+2*256] != 0 ? t[x+3+2*256] : 5;
		if (e->type == 1) {
			e->ncolors = 32;
			memset(e->colors, 0, 16);
			memcpy(e->colors+16, &t[x+1+3*256], 16);
		} else {
			for (i = 0; t[x+1+3*256+i] != 1 && i < 255; i++)
				e->colors[i] = t[x+1+3*256+i];
			e->ncolors = i;
		}
		for (i = 0; i < e->width; i++)
			memset(&t[x + 256*i], 0, e->width);
		neffects++;
	}
}

/* n random bytes */
static void
rndbytes(void *p, size_t n)
{
	uint8_t *b;

	for (b = p; n-- > 0; b++)
		*b = (uint8_t)rnd();
}

/* a CPU as cpu.asm finds it: signature, feature flags, and whether MMX's forms suit it */
typedef struct Cpu Cpu;
struct Cpu
{
	char	*name;
	uint32_t	sig;
	uint32_t	flags;
	int	mmx;
};

static const Cpu cpus[] = {
	{ "Pentium MMX", 1<<16 | 1<<14 | 5<<8, 1<<23, 1 },
	{ "Pentium", 1<<16 | 1<<14 | 5<<8, 0, 0 },
	{ "486DX", 1<<16 | 1<<14 | 4<<8, 0, 0 },
	{ "Pentium without FPU", 1<<16 | 5<<8, 0, 0 },
	{ "K6", 3<<16 | 1<<14 | 5<<8, 1<<23, 1 },
	{ "K5", 3<<16 | 1<<14 | 5<<8, 0, 0 },
	{ "6x86MX", 2<<16 | 1<<14 | 6<<8, 1<<23, 1 },
};

/* the image's long at a symbol */
static uint32_t*
var(char *name)
{
	return (uint32_t*)img(name);
}

/* The CPU of both sides, the image's and ours. */
static void
setcpu(uint32_t sig, uint32_t flags)
{
	*var("ProcessorSignature") = sig;
	*var("ProcessorFeatureFlags") = flags;
	cpuwords(sig, flags);
}

/* where immediate and operand point in a replay, or on a failure: room for the longest datum they reach */
static uint32_t	nowhere[256];

/*
 * The address of the long after the n bytes of opcode op of the image's
 * instruction off bytes into the routine fn, an address or an immediate:
 * nowhere in a replay, or where the bytes differ, a failure reported.
 */
static uint8_t*
immediate(char *fn, int off, const uint8_t *op, int n)
{
	uint8_t *p;

	if (replaying)
		return (uint8_t*)nowhere;
	p = (uint8_t*)img(fn) + off;
	if (memcmp(p, op, n) != 0) {
		fail("%s: no instruction %02x... at %+d", fn, op[0], off);
		return (uint8_t*)nowhere;
	}
	return p + n;
}

/* The datum the image's instruction off bytes into fn names, after its n bytes of opcode op. */
static uint32_t*
operand(char *fn, int off, const uint8_t *op, int n)
{
	uint8_t *p;

	p = immediate(fn, off, op, n);
	if (p == (uint8_t*)nowhere)
		return nowhere;
	return (uint32_t*)(uintptr_t)get32(p);
}

/*
 * Whether n bytes at a, the assembly's, and c, ours, are the same, the
 * first apart reported if not, as an offset from base.
 */
static int
samebytes(char *what, const uint8_t *a, const uint8_t *c, size_t n, long base)
{
	size_t i;

	if (same(a, c, n))
		return 1;
	for (i = 0; a[i] == c[i]; i++)
		;
	fail("%s: byte %+ld %#x, want %#x", what, (long)i - base, c[i], a[i]);
	return 0;
}

/*
 * The screens of the assembly and ours, the game's 640 by 480 within
 * lines of up to 1024 bytes, between guard bands, of the same bytes,
 * Log on them on both sides.
 */
enum
{
	Screenx = 640,
	Screeny = 480,
	Pitchmax = 1024,	/* the widest lines of a screen of the tests */
	Screenlines = 490,	/* its lines, a few more than the game's */
	Guard = 4096,
	Screenbytes = Guard + Pitchmax*Screenlines + Guard,
};

static uint8_t	ascreen[Screenbytes], cscreen[Screenbytes];

static void
screens(void)
{
	rndbytes(ascreen, sizeof ascreen);
	memcpy(cscreen, ascreen, sizeof cscreen);
	*var("Log") = (uint32_t)(uintptr_t)(ascreen + Guard);
	Log = cscreen + Guard;
}

/* Whether the screens are the same, the first byte apart reported if not. */
static int
samescreens(char *what)
{
	long i, line;

	if (same(ascreen, cscreen, sizeof cscreen))
		return 1;
	for (i = 0; ascreen[i] == cscreen[i]; i++)
		;
	line = (i + Screenx*Screenx - Guard)/Screenx - Screenx;
	fail("%s: screen byte at line %ld, column %ld: %#x, want %#x", what,
		line, i - Guard - line*Screenx, cscreen[i], ascreen[i]);
	return 0;
}

/*
 * Whether the screens agree on the block of w by h pixels at x, y,
 * their lines pitch bytes long, with 8 bytes more on each side and a
 * line more above and below, within the buffers: the first byte apart
 * reported if not.
 */
static int
sameblock(char *what, S32 x, S32 y, S32 w, S32 h, int pitch)
{
	long lo, hi, r, a, b;

	for (r = y - 1; r <= y + h; r++) {
		a = Guard + r*pitch + x - 8;
		b = a + w + 16;
		lo = a < 0 ? 0 : a;
		hi = b > Screenbytes ? Screenbytes : b;
		if (lo < hi && !samebytes(what, ascreen + lo, cscreen + lo, hi - lo, Guard - lo))
			return 0;
	}
	return 1;
}

/* a variable of both sides keep holds: the image's, ours, and what they held */
typedef struct Kept Kept;
struct Kept
{
	uint8_t	*image;
	size_t	an;	/* the image's bytes */
	uint8_t	*ours;
	size_t	cn;	/* ours, more than the image's for a pointer of 64 bits */
	uint8_t	*was;	/* the image's bytes, then ours */
};

enum
{
	Nkept = 32,
};

static Kept	kept[Nkept];
static int	nkept;

/*
 * The image's an bytes at the symbol name and ours, cn bytes at p, for
 * restore to put back.
 */
static void
keep(char *name, size_t an, void *p, size_t cn)
{
	Kept *k;

	if (nkept == Nkept) {
		fail("keep %s: more than %d variables", name, Nkept);
		return;
	}
	k = &kept[nkept];
	k->was = malloc(an + cn);
	if (k->was == NULL) {
		fail("keep %s: out of memory", name);
		return;
	}
	k->image = (uint8_t*)img(name);
	k->an = an;
	k->ours = p;
	k->cn = cn;
	memcpy(k->was, k->image, an);
	memcpy(k->was + an, p, cn);
	nkept++;
}

/* What keep holds put back, the last first. */
static void
restore(void)
{
	Kept *k;

	while (nkept > 0) {
		k = &kept[--nkept];
		memcpy(k->image, k->was, k->an);
		memcpy(k->ours, k->was + k->an, k->cn);
		free(k->was);
	}
}

/* Both sides' TabOffLine, lines pitch bytes apart. */
static void
setlines(U32 pitch)
{
	uint32_t *a;
	int i;

	a = var("TabOffLine");
	for (i = 0; i < MAX_SCREEN_Y_RES; i++) {
		a[i] = i*pitch;
		TabOffLine[i] = i*pitch;
	}
}

/* Both sides' clip window. */
static void
setclip(S32 x0, S32 y0, S32 x1, S32 y1)
{
	*var("ClipXMin") = x0;
	*var("ClipYMin") = y0;
	*var("ClipXMax") = x1;
	*var("ClipYMax") = y1;
	ClipXMin = x0;
	ClipYMin = y0;
	ClipXMax = x1;
	ClipYMax = y1;
}

static int
searchone(U8 r, U8 v, U8 b, U8 *pal, U8 lo, U8 hi, char *what)
{
	U8 a, c;

	a = asm_SearchBoundColRGB(r, v, b, pal, lo, hi);
	c = SearchBoundColRGB(r, v, b, pal, lo, hi);
	if (same(&a, &c, sizeof c))
		return 1;
	fail("SearchBoundColRGB(%u, %u, %u, %s, %u, %u) = %u (%u %u %u), want %u (%u %u %u)",
		r, v, b, what, lo, hi, c, pal[3*c], pal[3*c+1], pal[3*c+2],
		a, pal[3*a], pal[3*a+1], pal[3*a+2]);
	return 0;
}

/* SearchBoundColRGB on a random color between random bounds, a quarter of them equal */
static int
searchrnd(U8 *pal, char *what)
{
	U8 r, v, b, lo, hi;

	r = rnd();
	v = rnd();
	b = rnd();
	lo = rnd();
	hi = rnd();
	if (rnd()%4 == 0)
		hi = lo;
	return searchone(r, v, b, pal, lo, hi, what);
}

static void
searchcol(void)
{
	static U8 pal[768];
	int i, n, k;

	for (n = 0; n < 1<<20; n++) {
		if (n%256 == 0) {
			rndbytes(pal, sizeof pal);
			if (n%1024 == 0)
				for (i = 0; i < 768; i++)
					pal[i] &= 0x3f;
		}
		if (n%4 == 0) {
			if (!searchone(rnd(), n>>2, n>>10, pal, 0, 255, "a random palette"))
				return;
		} else if (!searchrnd(pal, "a random palette"))
			return;
	}
	for (k = 0; k < 256; k++) {
		memset(pal, k, sizeof pal);
		for (n = 0; n < 256; n++)
			if (!searchrnd(pal, "a palette of one color")
			|| !searchone(n, n, n, pal, 0, 255, "a palette of one color"))
				return;
	}
}

/* the game's palettes: RESS.HQR's, those of its XPL files, SCREEN.HQR's */
enum
{
	Npal = 64,
	Xpl = 27,	/* RESS.HQR's first XPL file */
	Nxpl = 16,
};

static U8	gamepal[Npal][768];
static int	ngamepal;

static void
loadpals(void)
{
	static char *files[] = { "RESS.HQR", "SCREEN.HQR" };
	uint8_t *b, *e;
	uint32_t n, size, i, off;
	size_t f;

	if (ngamepal > 0)
		return;
	for (f = 0; f < nelem(files); f++) {
		b = gamefile(files[f], &n);
		if (b == NULL)
			return;
		for (i = 0; i < hqrcount(b, n) && ngamepal < Npal; i++) {
			e = hqrentry(b, n, i, &size);
			if (e == NULL)
				continue;
			if (size == 768) {
				memcpy(gamepal[ngamepal++], e, 768);
			} else if (f == 0 && i >= Xpl && i < Xpl+Nxpl && size >= 768) {
				off = get32(e + 4);
				if (off <= size - 768)
					memcpy(gamepal[ngamepal++], e + off, 768);
			}
			free(e);
		}
		free(b);
	}
}

static void
searchcolgame(void)
{
	static U8 pal[768], src[768];
	char what[64];
	int t, s, i, n, shift;

	loadpals();
	for (shift = 2; shift >= 0; shift -= 2) {
		for (t = 0; t < ngamepal; t++) {
			for (i = 0; i < 768; i++)
				pal[i] = gamepal[t][i] >> shift;
			snprintf(what, sizeof what, "game palette %d >> %d", t, shift);
			for (s = 0; s < ngamepal; s++) {
				for (i = 0; i < 768; i++)
					src[i] = gamepal[s][i] >> shift;
				for (i = 0; i < 256; i++)
					if (!searchone(src[3*i], src[3*i+1], src[3*i+2], pal, 0, 255, what))
						return;
			}
			for (n = 0; n < 4096; n++)
				if (!searchrnd(pal, what))
					return;
		}
	}
}

static void
copyframe(void)
{
	static uint8_t src[320*200];
	uint32_t ainit, alog, asig, aflags, sig, flags;
	Func_CopyFrameDoubleXY *cinit;
	void *clog;
	size_t j;
	int k;

	ainit = *var("CopyFrameDoubleXY");
	alog = *var("Log");
	asig = *var("ProcessorSignature");
	aflags = *var("ProcessorFeatureFlags");
	cinit = CopyFrameDoubleXY;
	clog = Log;
	memcpy(&sig, &ProcessorSignature, sizeof sig);
	memcpy(&flags, &ProcessorFeatureFlags, sizeof flags);
	fpucw = 0x037f;
	for (j = 0; j < nelem(cpus); j++) {
		setcpu(cpus[j].sig, cpus[j].flags);
		*var("CopyFrameDoubleXY") = ainit;
		CopyFrameDoubleXY = cinit;
		for (k = 0; k < 24; k++) {
			if (k%8 == 6)
				memset(src, 0, sizeof src);
			else if (k%8 == 7)
				memset(src, 0xff, sizeof src);
			else
				rndbytes(src, sizeof src);
			screens();
			x87reset();
			asmp_CopyFrameDoubleXY(src);
			CopyFrameDoubleXY(src);
			if (!samescreens(cpus[j].name) || !fpusame(cpus[j].name))
				goto out;
			if (!replaying && *var("CopyFrameDoubleXY") != img(cpus[j].mmx ? "CopyFrameDoubleXYM" : "CopyFrameDoubleXYI")) {
				fail("CopyFrameDoubleXY on %s: the image picks the form at %#x", cpus[j].name, *var("CopyFrameDoubleXY"));
				goto out;
			}
			if (CopyFrameDoubleXY == cinit) {
				fail("CopyFrameDoubleXY on %s: ours picks no form", cpus[j].name);
				goto out;
			}
		}
	}
out:
	*var("CopyFrameDoubleXY") = ainit;
	*var("Log") = alog;
	*var("ProcessorSignature") = asig;
	*var("ProcessorFeatureFlags") = aflags;
	CopyFrameDoubleXY = cinit;
	Log = clog;
	cpuwords(sig, flags);
}

enum
{
	Fireside = 32,
	Firework = Fireside*(Fireside + 4),	/* a work buffer's bytes */
	Firebytes = 4 + 2*Firework + Fireside,	/* a fire's as ScanTextureAnimation allocates it */
	Fireseed0 = 1876351,			/* FireSeed as the game starts */
};

static uint8_t	afire[Guard + Firebytes + Guard], cfire[Guard + Firebytes + Guard];
static uint8_t	atex[Guard + Texbytes + Guard], ctex[Guard + Texbytes + Guard];

/* the image's FireSeed, which Do_Fire loads 0x15 bytes in */
static uint32_t*
fireseed(void)
{
	static const uint8_t op[] = { 0xa1 };

	return operand("Do_Fire", 0x15, op, sizeof op);
}

/* Do_Fire on both sides, the fire at off in the texture, then whether they agree. */
static int
fireone(int off, char *what, int step)
{
	uint8_t *a, *c;
	char s[80];

	a = afire + Guard + 4;
	c = cfire + Guard + 4;
	asm_Do_Fire(a, a + Firework, a + 2*Firework, atex + Guard + off);
	Do_Fire(c, c + Firework, c + 2*Firework, ctex + Guard + off);
	snprintf(s, sizeof s, "Do_Fire, %s, step %d, the fire's", what, step);
	if (!samebytes(s, afire, cfire, sizeof afire, Guard + 4))
		return 0;
	snprintf(s, sizeof s, "Do_Fire, %s, step %d, at %d of the texture", what, step, off);
	return samebytes(s, atex, ctex, sizeof atex, Guard)
		&& samebytes(s, (uint8_t*)fireseed(), (uint8_t*)&FireSeed, sizeof FireSeed, 0);
}

static void
fire(void)
{
	uint32_t *aseed, asave, csave, seed;
	int n, x, y;

	aseed = fireseed();
	asave = *aseed;
	csave = FireSeed;
	for (n = 0; n < 2000; n++) {
		if (n%100 == 0) {
			seed = rnd();
			*aseed = seed;
			FireSeed = seed;
			rndbytes(afire, sizeof afire);
			if (n%400 == 100)
				memset(afire + Guard, 0xff, Firebytes);
			if (n%400 == 200)
				memset(afire + Guard, 0, Firebytes - Fireside);
			memcpy(cfire, afire, sizeof cfire);
			rndbytes(atex, sizeof atex);
			memcpy(ctex, atex, sizeof ctex);
		}
		y = rndin(0, 256 - Fireside);
		x = rndin(0, 256 - Fireside);
		if (!fireone(256*y + x, "a random fire", n))
			break;
	}
	*aseed = asave;
	FireSeed = csave;
}

static void
firegame(void)
{
	uint32_t *aseed, asave, csave;
	char what[64];
	int i, k;
	Effect *e;

	loadeffects();
	aseed = fireseed();
	asave = *aseed;
	csave = FireSeed;
	for (i = 0; i < neffects; i++) {
		e = &effects[i];
		if (e->type != 1 || e->width != Fireside)
			continue;
		*aseed = Fireseed0;
		FireSeed = Fireseed0;
		memset(afire, 0, sizeof afire);
		memcpy(afire + Guard + 4 + 2*Firework, e->colors, Fireside);
		memcpy(cfire, afire, sizeof cfire);
		memset(atex, 0, sizeof atex);
		memcpy(atex + Guard, gametex, Texbytes);
		memcpy(ctex, atex, sizeof ctex);
		snprintf(what, sizeof what, "the game's fire at %d", e->off);
		for (k = 0; k < 300; k++)
			if (!fireone(e->off, what, k))
				goto out;
	}
out:
	*aseed = asave;
	FireSeed = csave;
}

/*
 * A plasma of the assembly and ours: the structure each reads, its
 * heights, colors and texture, between guard bands.
 */
enum
{
	Nheights = 128*256,	/* the heights of a plasma of 256 points a line at most */
	Plasmaguard = 64,
};

static uint8_t	aplasma[24];	/* the assembly's Struc_Plasma */
static Plasma	cplasma;
static U16	aheights[Plasmaguard + Nheights + Plasmaguard], cheights[Plasmaguard + Nheights + Plasmaguard];
static uint8_t	acolors[Guard + 256 + Guard], ccolors[Guard + 256 + Guard];

/* Both sides' plasmas, of il, nb and ncolors, at off in their textures. */
static void
plasmaset(int il, int nb, int ncolors, int off)
{
	memset(aplasma, 0, sizeof aplasma);
	put32(aplasma, (uint32_t)(uintptr_t)(aheights + Plasmaguard));
	put32(aplasma+12, (uint32_t)(uintptr_t)(acolors + Guard));
	put32(aplasma+16, (uint32_t)(uintptr_t)(atex + Guard + off));
	aplasma[20] = il;
	aplasma[21] = nb;
	aplasma[22] = ncolors;
	memset(&cplasma, 0, sizeof cplasma);
	cplasma.TabVirgule = (S16*)(cheights + Plasmaguard);
	cplasma.TabColors = ccolors + Guard;
	cplasma.TexOffset = ctex + Guard + off;
	cplasma.Interleave = il;
	cplasma.NbActivePoints = nb;
	cplasma.NbColors = ncolors;
}

/* Do_Plasma on both sides, then whether they agree. */
static int
plasmaone(char *what, int step)
{
	char s[96];

	asm_Do_Plasma(aplasma);
	Do_Plasma((U8*)&cplasma);
	snprintf(s, sizeof s, "Do_Plasma, %s, step %d, the heights", what, step);
	if (!samebytes(s, (uint8_t*)aheights, (uint8_t*)cheights, sizeof cheights, 2*Plasmaguard))
		return 0;
	snprintf(s, sizeof s, "Do_Plasma, %s, step %d, the colors", what, step);
	if (!samebytes(s, acolors, ccolors, sizeof ccolors, Guard))
		return 0;
	snprintf(s, sizeof s, "Do_Plasma, %s, step %d, the texture", what, step);
	return samebytes(s, atex, ctex, sizeof atex, Guard);
}

/* The heights of both sides, random below max. */
static void
rndheights(uint32_t max)
{
	size_t i;

	rndbytes(aheights, sizeof aheights);
	for (i = Plasmaguard; i < Plasmaguard + Nheights; i++)
		aheights[i] %= max;
	memcpy(cheights, aheights, sizeof cheights);
}

/* The control points of a plasma of il and nb moved at random, within ncolors' heights. */
static void
plasmamove(int il, int nb, int ncolors)
{
	int i, d, h;

	for (i = 0; i < nb*nb; i++) {
		d = rndin(-300, 300);
		h = aheights[Plasmaguard + (i<<il)] + d;
		if (h <= 0)
			h = 0;
		else if (h >= ncolors*256)
			h = ncolors*256 - 1;
		aheights[Plasmaguard + (i<<il)] = h;
		cheights[Plasmaguard + (i<<il)] = h;
	}
}

/* The menu's plasma, as InitPlasmaMenu draws it on the sky's texture: 4 control points, 11 colors. */
static int
menuplasma(void)
{
	int k, n;

	rndbytes(acolors, sizeof acolors);
	for (n = 10; n >= 0; n--)
		acolors[Guard + 10 - n] = n + 12*16;
	memcpy(ccolors, acolors, sizeof ccolors);
	memset(atex, 0, sizeof atex);
	memcpy(ctex, atex, sizeof ctex);
	plasmaset(4, 4, 11, 256*(128+64));
	rndheights(10*256);
	for (k = 0; k < 300; k++) {
		plasmamove(4, 4, 11);
		if (!plasmaone("the menu's plasma", k))
			return 0;
	}
	return 1;
}

/*
 * Ours alone on the plasmas the assembly overruns, of 0 control points,
 * of 1, or of an Interleave of 0: what it writes digested, and the rest
 * of its heights and texture, past what such a plasma covers, found as
 * it was.
 */
static int
plasmaover(void)
{
	static const uint8_t cases[][2] = { { 0, 4 }, { 3, 0 }, { 3, 1 }, { 0, 1 }, { 32, 4 }, { 0, 0 } };
	static uint8_t tex[sizeof ctex];
	static U16 heights[sizeof cheights / sizeof cheights[0]];
	enum { Off = 256*100 + 100 };
	size_t j;
	int len, r;

	for (j = 0; j < nelem(cases); j++) {
		rndbytes(ctex, sizeof ctex);
		rndbytes(ccolors, sizeof ccolors);
		rndbytes(cheights, sizeof cheights);
		memcpy(tex, ctex, sizeof tex);
		memcpy(heights, cheights, sizeof heights);
		plasmaset(cases[j][0], cases[j][1], 16, Off);
		Do_Plasma((U8*)&cplasma);
		digest(cheights, sizeof cheights);
		digest(ctex, sizeof ctex);
		len = cases[j][1] << (cases[j][0] & 31);
		for (r = 0; r < len; r++)
			memcpy(tex + Guard + Off + 256*r, ctex + Guard + Off + 256*r, len);
		memcpy(heights + Plasmaguard, cheights + Plasmaguard, 2*cases[j][1]*len);
		if (memcmp(tex, ctex, sizeof tex) != 0 || memcmp(heights, cheights, sizeof heights) != 0) {
			fail("Do_Plasma, Interleave %d, %d control points: ours writes past the plasma", cases[j][0], cases[j][1]);
			return 0;
		}
	}
	return 1;
}

static void
plasma(void)
{
	char what[64];
	int n, il, nb, len, y, x, max;

	for (n = 0; n < 4000; n++) {
		il = rndin(1, 7);
		nb = rndin(2, 256 >> il);
		len = nb << il;
		y = rndin(0, 256 - len);
		x = rndin(0, 256 - len);
		if (n%50 == 0) {
			rndbytes(atex, sizeof atex);
			memcpy(ctex, atex, sizeof ctex);
			rndbytes(acolors, sizeof acolors);
			memcpy(ccolors, acolors, sizeof ccolors);
		}
		max = n%2 == 0 ? 0x10000 : rndin(1, 256)*256;
		rndheights(max);
		plasmaset(il, nb, max/256, 256*y + x);
		snprintf(what, sizeof what, "Interleave %d, %d control points, at %d", il, nb, 256*y + x);
		if (!plasmaone(what, n))
			return;
	}
	if (menuplasma())
		plasmaover();
}

static void
plasmagame(void)
{
	char what[64];
	int i, k, il, d;
	Effect *e;

	loadeffects();
	for (i = 0; i < neffects; i++) {
		e = &effects[i];
		if (e->type != 0 || e->ncolors < 1)
			continue;
		d = e->width/e->nbactive;
		if (d < 2)
			continue;
		for (il = 1; ((d >>= 1) & 1) == 0; il++)
			;
		memset(acolors, 0, sizeof acolors);
		memcpy(acolors + Guard, e->colors, e->ncolors);
		memcpy(ccolors, acolors, sizeof ccolors);
		memset(atex, 0, sizeof atex);
		memcpy(atex + Guard, gametex, Texbytes);
		memcpy(ctex, atex, sizeof ctex);
		plasmaset(il, e->nbactive, e->ncolors, e->off);
		rndheights((e->ncolors - 1)*256 + 1);
		snprintf(what, sizeof what, "the game's plasma at %d", e->off);
		for (k = 0; k < 300; k++) {
			plasmamove(il, e->nbactive, e->ncolors);
			if (!plasmaone(what, k))
				return;
		}
	}
}

/* the gouraud colors of the assembly and ours, 256 lines of 256, between guard bands */
static uint8_t	aclut[Guard + 65536 + Guard], cclut[Guard + 65536 + Guard];

/* the sources of CopyBlockShade, the assembly's and ours */
static uint8_t	asrc[Screenbytes], csrc[Screenbytes];

/*
 * BoxFlow called as the game calls it, x, y and coul in EAX, EBX and
 * ECX. It changes EDX, which its pragma (flow.h) has it keep: the check
 * leaves EDX out.
 */
static void
asmboxflow(S32 x, S32 y, S32 coul)
{
	Regs r, in;

	regsinit(&r);
	r.eax = x;
	r.ebx = y;
	r.ecx = coul;
	in = r;
	regcall(img("BoxFlow"), &r);
	regsame("BoxFlow", &r, &in, RESI|REDI|REBP);
}

/* Whether ShadeBoxBlk's box, clipped, crosses itself, where the assembly overruns. */
static int
shadecrossed(S32 x0, S32 y0, S32 x1, S32 y1)
{
	if (x0 > ClipXMax || x1 < ClipXMin || y0 > ClipYMax || y1 < ClipYMin)
		return 0;
	if (x0 < ClipXMin)
		x0 = ClipXMin;
	if (x1 > ClipXMax)
		x1 = ClipXMax;
	if (y0 < ClipYMin)
		y0 = ClipYMin;
	if (y1 > ClipYMax)
		y1 = ClipYMax;
	return x1 < x0 || y1 < y0;
}

/*
 * ShadeBoxBlk on both sides, or ours alone where the assembly overruns,
 * then whether they agree on the clip window's lines, of pitch bytes.
 */
static int
shadeone(S32 x0, S32 y0, S32 x1, S32 y1, S32 deccoul, int pitch)
{
	char what[96];
	S32 top, bottom;

	if (!shadecrossed(x0, y0, x1, y1))
		asm_ShadeBoxBlk(x0, y0, x1, y1, deccoul);
	ShadeBoxBlk(x0, y0, x1, y1, deccoul);
	snprintf(what, sizeof what, "ShadeBoxBlk(%d, %d, %d, %d, %d), clip %d %d %d %d",
		x0, y0, x1, y1, deccoul, ClipXMin, ClipYMin, ClipXMax, ClipYMax);
	top = ClipYMin < ClipYMax ? ClipYMin : ClipYMax;
	bottom = ClipYMin < ClipYMax ? ClipYMax : ClipYMin;
	return sameblock(what, 0, top, pitch, bottom - top + 1, pitch);
}

/*
 * CopyBlockShade on both sides, from asrc and csrc to the screens, or
 * ours alone where the assembly reads past TabOffLine, then whether they
 * agree about the block, on lines of pitch bytes.
 */
static int
copyshadeone(S32 x0, S32 y0, S32 x1, S32 y1, S32 xd, S32 yd, S32 shade, int pitch)
{
	char what[128];
	S32 w, h;

	if ((U32)y0 < MAX_SCREEN_Y_RES && (U32)yd < MAX_SCREEN_Y_RES)
		asm_CopyBlockShade(x0, y0, x1, y1, asrc + Guard, xd, yd, ascreen + Guard, shade);
	CopyBlockShade(x0, y0, x1, y1, csrc + Guard, xd, yd, cscreen + Guard, shade);
	snprintf(what, sizeof what, "CopyBlockShade(%d, %d, %d, %d, src, %d, %d, dst, %d)",
		x0, y0, x1, y1, xd, yd, shade);
	w = x1 - x0 + 1;
	h = y1 - y0 + 2;
	if (w < 1 || w > Screenx || h < 2 || h > Screeny + 1 || (U32)yd >= MAX_SCREEN_Y_RES)
		return 1;
	return sameblock(what, xd, yd, w, h, pitch);
}

/* Whether the screens and the sources agree whole. */
static int
samewhole(char *what)
{
	return samebytes(what, ascreen, cscreen, sizeof cscreen, Guard)
		&& samebytes(what, asrc, csrc, sizeof csrc, Guard);
}

/* Both sides' gouraud colors, of the n bytes at p. */
static void
setclut(const uint8_t *p, size_t n)
{
	memcpy(aclut + Guard, p, n);
	memcpy(cclut, aclut, sizeof cclut);
	*var("PtrCLUTGouraud") = (uint32_t)(uintptr_t)(aclut + Guard);
	PtrCLUTGouraud = cclut + Guard;
}

/* flow_a.asm's globals, both sides', kept for restore */
static void
keepflow(void)
{
	keep("Log", 4, &Log, sizeof Log);
	keep("TabOffLine", 4*MAX_SCREEN_Y_RES, TabOffLine, 4*MAX_SCREEN_Y_RES);
	keep("ClipXMin", 4, &ClipXMin, sizeof ClipXMin);
	keep("ClipYMin", 4, &ClipYMin, sizeof ClipYMin);
	keep("ClipXMax", 4, &ClipXMax, sizeof ClipXMax);
	keep("ClipYMax", 4, &ClipYMax, sizeof ClipYMax);
	keep("PtrCLUTGouraud", 4, &PtrCLUTGouraud, sizeof PtrCLUTGouraud);
}

/* a and b in order, a first */
static void
order(int *a, int *b)
{
	int t;

	if (*a > *b) {
		t = *a;
		*a = *b;
		*b = t;
	}
}

/* A random clip window on the screen, a crossed one among them, or the screen whole. */
static void
rndclip(int n)
{
	int x0, y0, x1, y1;

	if (n%5 == 0) {
		setclip(0, 0, Screenx - 1, Screeny - 1);
		return;
	}
	x0 = rndin(0, Screenx - 1);
	x1 = rndin(0, Screenx - 1);
	y0 = rndin(0, Screeny - 1);
	y1 = rndin(0, Screeny - 1);
	if (n%7 != 0) {
		order(&x0, &x1);
		order(&y0, &y1);
	}
	if (n%13 == 0 && x0 > 0)
		x1 = x0 - 1;
	if (n%17 == 0 && y0 > 0)
		y1 = y0 - 1;
	setclip(x0, y0, x1, y1);
}

/* A random block of CopyBlockShade on lines pitch bytes long: within the screens, or one it leaves. */
static int
copyshadernd(int n, int pitch)
{
	S32 w, h, x0, y0, xd, yd, shade;

	shade = n%2 == 0 ? rndin(0, 15) : (S32)rnd();
	w = rndin(1, Screenx);
	h = rndin(1, Screeny);
	x0 = rndin(0, pitch - w);
	xd = rndin(0, pitch - w);
	y0 = rndin(0, Screenlines - h - 1);
	yd = rndin(0, Screenlines - h - 1);
	switch (n%8) {
	case 0:
		return copyshadeone(x0, y0, x0 - rndin(1, 5000), y0 + h - 1, xd, yd, shade, pitch);
	case 1:
		return copyshadeone(x0, y0, x0 + w - 1, y0 - rndin(1, 5000), xd, yd, shade, pitch);
	case 2:
		return copyshadeone(x0, y0, x0 + rndin(Screenx, 100000), y0 + h - 1, xd, yd, shade, pitch);
	case 3:
		return copyshadeone(x0, y0, x0 + w - 1, y0 + rndin(Screeny, 100000), xd, yd, shade, pitch);
	case 4:
		return copyshadeone(-1, y0, 0x7fffffff, y0 + h - 1, xd, yd, shade, pitch)
			&& copyshadeone(x0, 0x7fffff00, x0 + w - 1, -0x7fffff00, xd, yd, shade, pitch);
	case 5:
		y0 = rndin(MAX_SCREEN_Y_RES, 0x7ffff000);
		yd = -rndin(1, 0x7ffff000);
		return copyshadeone(x0, y0, x0 + w - 1, y0 + h - 1, xd, h, shade, pitch)
			&& copyshadeone(x0, h, x0 + w - 1, 2*h - 1, xd, yd, shade, pitch)
			&& copyshadeone(x0, MAX_SCREEN_Y_RES, x0 + w - 1, MAX_SCREEN_Y_RES + h - 1, xd, h, shade, pitch)
			&& copyshadeone(x0, -1, x0 + w - 1, h - 2, xd, h, shade, pitch)
			&& copyshadeone(x0, h, x0 + w - 1, 2*h - 1, xd, MAX_SCREEN_Y_RES, shade, pitch)
			&& copyshadeone(x0, h, x0 + w - 1, 2*h - 1, xd, -1, shade, pitch);
	case 6:
		w = Screenx + n/8%2;
		h = Screeny + n/16%2;
		x0 = rndin(0, pitch - Screenx);
		xd = rndin(0, pitch - Screenx);
		y0 = rndin(0, Screenlines - Screeny - 2);
		yd = rndin(0, Screenlines - Screeny - 2);
		return copyshadeone(x0, y0, x0 + w - 1, y0 + h - 1, xd, yd, shade, pitch);
	default:
		return copyshadeone(x0, y0, x0 + w - 1, y0 + h - 1, xd, yd, shade, pitch);
	}
}

static void
flow(void)
{
	int n, k, pitch, x0, y0, x1, y1;
	S32 x, y, coul, deccoul;
	char what[64];

	keepflow();
	rndbytes(aclut, sizeof aclut);
	setclut(aclut + Guard, 65536);
	pitch = Screenx;
	for (n = 0; n < 3000; n++) {
		if (n%50 == 0) {
			if (n > 0 && !samewhole("flow"))
				goto out;
			if (n%300 == 0)
				pitch = n%600 == 0 ? Screenx : rndin(Screenx, Pitchmax);
			setlines(pitch);
			screens();
			rndbytes(asrc, sizeof asrc);
			memcpy(csrc, asrc, sizeof csrc);
		}
		rndclip(n);
		for (k = 0; k < 8; k++) {
			x = rndin(-4, Screenx + 4);
			y = rndin(-4, Screeny + 4);
			switch (k) {
			case 0:
				x = ClipXMax - 1;
				y = ClipYMax - 1;
				break;
			case 1:
				x = ClipXMax;
				break;
			case 2:
				x = ClipXMin - 1;
				break;
			case 3:
				y = ClipYMin - 1;
				break;
			case 4:
				x = ClipXMin;
				y = ClipYMin;
				break;
			}
			coul = rnd();
			asmboxflow(x, y, coul);
			BoxFlow(x, y, coul);
			snprintf(what, sizeof what, "BoxFlow(%d, %d, %#x)", x, y, coul);
			if (!sameblock(what, x, y, 2 + Screenx, 2, pitch))
				goto out;
		}
		x0 = rndin(-100, Screenx + 100);
		x1 = rndin(-100, Screenx + 100);
		y0 = rndin(-100, Screeny + 100);
		y1 = rndin(-100, Screeny + 100);
		if (n%11 != 0) {
			order(&x0, &x1);
			order(&y0, &y1);
		}
		deccoul = n%2 == 0 ? rndin(-20, 30) : (S32)rnd();
		if (!shadeone(x0, y0, x1, y1, deccoul, pitch) || !copyshadernd(n, pitch))
			goto out;
		if (n%4 == 0 && (!shadeone(ClipXMin, ClipYMin, ClipXMax, ClipYMax, deccoul, pitch)
		|| !shadeone(ClipXMax, ClipYMax, ClipXMax, ClipYMax, deccoul, pitch)
		|| !shadeone(ClipXMin, ClipYMin, ClipXMin, ClipYMin, deccoul, pitch)))
			goto out;
		if (n%4 == 1 && (!shadeone(ClipXMin + 1, ClipYMin, ClipXMin, ClipYMax, deccoul, pitch)
		|| !shadeone(ClipXMin, ClipYMin + 1, ClipXMax, ClipYMin, deccoul, pitch)))
			goto out;
	}
	samewhole("flow");
out:
	restore();
}

/* the gouraud colors of the XPL files of RESS.HQR, as ambiance.c takes them */
static uint8_t*
xplclut(const uint8_t *b, uint32_t n, int i)
{
	uint8_t *e;
	uint32_t size, off;

	e = hqrentry(b, n, Xpl + i, &size);
	if (e == NULL)
		return NULL;
	off = get32(e + 12);
	if (size < 16 || off > size || size - off < 65536) {
		free(e);
		return NULL;
	}
	memmove(e, e + off, 65536);
	return e;
}

/* the boxes ShadeBoxBlk shades in the game's menus, and their levels */
static const S32 gameboxes[][5] = {
	{ 0, 0, 639, 479, 8 },
	{ 9, 9, 630, 420, 8 },
	{ 8, 429, 631, 471, 8 },
	{ 101, 101, 549, 289, 8 },
	{ 170, 215, 470, 265, 11 },
	{ 120, 140, 520, 340, 11 },
	{ 200, 190, 440, 290, 15 },
};

enum
{
	Planx0 = 78,		/* the inventory's maps, as invent.c draws them */
	Plany0 = 61,
	Planx1 = Planx0 + 479,
	Plany1 = Plany0 + 360,
	Rouleau = 48,		/* the width of their roll */
};

/* The inventory's maps rolling, as RouleauRight copies them. */
static int
rouleau(void)
{
	int shade[Rouleau], ti, mi, x, l, min, col;

	mi = Rouleau/4;
	ti = (Rouleau - mi)/2;
	for (x = 0; x < ti; x++)
		shade[x] = 12 - x*12/(ti - 1);
	for (x = 0; x < mi; x++)
		shade[ti + x] = 0;
	for (x = 0; x < ti; x++)
		shade[Rouleau - ti + x] = x*12/(ti - 1);
	for (x = Planx1 + Rouleau - 1; x > Planx0; x -= rndin(4, 40)) {
		min = x - Rouleau + 1;
		if (min < Planx0)
			min = Planx0;
		if (x > Planx1)
			x = Planx1;
		for (l = min; l <= x; l++) {
			col = min - (l - min);
			if (col >= Planx0 && !copyshadeone(col, Plany0, col, Plany1, l, Plany0, shade[Rouleau - (x - min) - 1], Screenx))
				return 0;
		}
	}
	return 1;
}

static void
flowgame(void)
{
	uint8_t *scr, *ress, *clut, *pic;
	uint32_t nscr, nress, size;
	int i, j, k, y, x0, x1;

	scr = gamefile("SCREEN.HQR", &nscr);
	ress = gamefile("RESS.HQR", &nress);
	if (scr == NULL || ress == NULL)
		goto out;
	keepflow();
	setlines(Screenx);
	setclip(0, 0, Screenx - 1, Screeny - 1);
	for (i = 0; i < Nxpl; i++) {
		clut = xplclut(ress, nress, i);
		if (clut == NULL)
			continue;
		setclut(clut, 65536);
		free(clut);
		for (j = 0; j < 3; j++) {
			pic = hqrentry(scr, nscr, 2*((3*i + j) % 39), &size);
			if (pic == NULL || size != Screenx*Screeny) {
				free(pic);
				continue;
			}
			screens();
			memcpy(ascreen + Guard, pic, size);
			memcpy(cscreen + Guard, pic, size);
			for (k = 0; k < (int)nelem(gameboxes); k++)
				if (!shadeone(gameboxes[k][0], gameboxes[k][1], gameboxes[k][2], gameboxes[k][3], gameboxes[k][4], Screenx)) {
					free(pic);
					goto done;
				}
			for (k = 0; k < 64; k++) {
				y = rndin(0, Screeny - 1);
				x0 = rndin(0, Screenx - 1);
				x1 = rndin(0, Screenx - 1);
				order(&x0, &x1);
				if (!shadeone(x0, y, x1, y, 12, Screenx)) {
					free(pic);
					goto done;
				}
			}
			memset(asrc, 0, sizeof asrc);
			memcpy(asrc + Guard, pic, size);
			memcpy(csrc, asrc, sizeof csrc);
			free(pic);
			if ((j == 0 && !rouleau()) || !samewhole("flowgame"))
				goto done;
		}
	}
done:
	restore();
out:
	free(scr);
	free(ress);
}

/* the tree of LZ77, ours as the assembly lays it out, a long a field */
static uint8_t	treebytes[(WINDOW_SIZE + 2)*12];

static void
ourtree(void)
{
	int i;

	for (i = 0; i < WINDOW_SIZE + 2; i++) {
		put32(treebytes + 12*i, tree[i].parent);
		put32(treebytes + 12*i + 4, tree[i].smaller_child);
		put32(treebytes + 12*i + 8, tree[i].larger_child);
	}
}

/* Whether the trees agree, the first node apart reported if not. */
static int
sametree(char *what, long call)
{
	uint8_t *a;
	int i;

	a = (uint8_t*)img("tree");
	ourtree();
	if (same(a, treebytes, sizeof treebytes))
		return 1;
	for (i = 0; memcmp(a + 12*i, treebytes + 12*i, 12) == 0; i++)
		;
	fail("%s, by call %ld: node %d %d %d %d, want %d %d %d", what, call, i,
		(int)get32(treebytes + 12*i), (int)get32(treebytes + 12*i + 4), (int)get32(treebytes + 12*i + 8),
		(int)get32(a + 12*i), (int)get32(a + 12*i + 4), (int)get32(a + 12*i + 8));
	return 0;
}

/*
 * DeleteString on both sides, called as the game calls it, p in EAX
 * too, then whether they return the same.
 */
static int
deleteone(int p, char *what, long call)
{
	Regs r, in;
	uint32_t arg;
	int a, c;

	regsinit(&r);
	r.eax = p;
	in = r;
	arg = p;
	regcalls(img("DeleteString"), &r, 1, &arg);
	if (!replaying && regesp1 != regesp0)
		fail("DeleteString: ESP %+d", (int)(regesp1 - regesp0));
	regsame("DeleteString", &r, &in, REBX|RESI|REDI|REBP);
	a = r.eax;
	c = DeleteString(p);
	if (same(&a, &c, sizeof c))
		return 1;
	fail("%s, call %ld: DeleteString(%d) = %d, want %d", what, call, p, c, a);
	return 0;
}

/* AddString on both sides, Current_position cur, then whether they agree: the length matched. */
static int
addone(int cur, char *what, long call, int *len)
{
	int a, c, *amatch;

	*(int*)img("Current_position") = cur;
	Current_position = cur;
	amatch = (int*)img("Match_position");
	a = asm_AddString();
	c = AddString();
	*len = c;
	if (same(&a, &c, sizeof c) && same(amatch, &Match_position, sizeof Match_position))
		return 1;
	fail("%s, call %ld: AddString at %d = %d, Match_position %d, want %d, %d", what, call, cur,
		c, Match_position, a, *amatch);
	return 0;
}

/*
 * lzss.c's Compress_LZSS on the n bytes at src, both sides' windows and
 * trees, its calls of AddString and DeleteString made on both and
 * compared, the trees every 256 calls and at the end. The windows start
 * of the same random bytes, as stale as the game's.
 */
static int
lzss(const uint8_t *src, uint32_t n, char *what)
{
	uint8_t *awin;
	uint32_t length;
	long call;
	int i, cur, look, match, replace, p;

	awin = (uint8_t*)img("window");
	rndbytes(window, sizeof window);
	memcpy(awin, window, sizeof window);
	cur = 0;
	length = n;
	for (i = 0; i < LOOK_AHEAD_SIZE && length > 0; i++, length--) {
		awin[cur + i] = *src;
		window[cur + i] = *src++;
	}
	look = i;
	for (i = 0; i <= WINDOW_SIZE; i++) {
		tree[i].parent = UNUSED;
		tree[i].smaller_child = UNUSED;
		tree[i].larger_child = UNUSED;
	}
	tree[TREE_ROOT].larger_child = cur;
	tree[cur].parent = TREE_ROOT;
	ourtree();
	memcpy((uint8_t*)img("tree"), treebytes, sizeof treebytes);
	*(int*)img("Match_position") = 0;
	Match_position = 0;
	match = 0;
	call = 0;
	while (look > 0) {
		if (match > look)
			match = look;
		replace = match <= BREAK_EVEN ? 1 : match;
		for (i = 0; i < replace; i++) {
			p = MOD_WINDOW(cur + LOOK_AHEAD_SIZE);
			if (!deleteone(p, what, call++))
				return 0;
			if (length == 0) {
				look--;
			} else {
				awin[p] = *src;
				window[p] = *src++;
				length--;
			}
			cur = MOD_WINDOW(cur + 1);
			if (look > 0 && !addone(cur, what, call++, &match))
				return 0;
			if (call%256 < 2 && !sametree(what, call))
				return 0;
		}
	}
	return sametree(what, call);
}

/* n random bytes of the kind k: any, of few values, runs, repeats, or a text of a few words */
static void
rnddata(uint8_t *b, uint32_t n, int k)
{
	static const char *words[] = { "Twinsen ", "Zoe ", "the ", "Dark Monk ", "of ", "Citadel ", "\r\n" };
	uint32_t i, j, run, period, w;
	uint8_t v;

	switch (k) {
	case 0:
		rndbytes(b, n);
		break;
	case 1:
		for (i = 0; i < n; i++)
			b[i] = rnd() % 3;
		break;
	case 2:
		for (i = 0; i < n; i += run) {
			run = rndin(1, 300);
			v = rnd();
			for (j = 0; j < run && i + j < n; j++)
				b[i + j] = v;
		}
		break;
	case 3:
		period = rndin(1, 40);
		rndbytes(b, period < n ? period : n);
		for (i = period; i < n; i++)
			b[i] = b[i - period];
		if (n > 0)
			b[rnd() % n] ^= 1;
		break;
	default:
		for (i = 0; i < n; i += j) {
			w = rnd() % nelem(words);
			for (j = 0; words[w][j] != '\0' && i + j < n; j++)
				b[i + j] = words[w][j];
			if (j == 0)
				j = 1;
		}
		break;
	}
}

static void
lzsstest(void)
{
	static uint8_t b[20000];
	static const uint32_t sizes[] = { 0, 1, 2, 16, 17, 18, 100, 4095, 4096, 4097, 4113, 4114, 8200, 20000 };
	char what[64];
	uint32_t n;
	size_t j;
	int k;

	keep("Current_position", 4, &Current_position, sizeof Current_position);
	keep("Match_position", 4, &Match_position, sizeof Match_position);
	for (k = 0; k < 5; k++) {
		for (j = 0; j < nelem(sizes); j++) {
			n = sizes[j];
			if (j%3 == 1)
				n = rndin(0, sizeof b);
			rnddata(b, n, k);
			snprintf(what, sizeof what, "LZSS of %u bytes of kind %d", n, k);
			if (!lzss(b, n, what))
				goto out;
		}
	}
	memset(b, 0, sizeof b);
	lzss(b, sizeof b, "LZSS of 20000 zeros");
out:
	restore();
}

static void
lzssgame(void)
{
	static const struct { char *file; int first, step, count; } sets[] = {
		{ "RESS.HQR", 0, 2, 25 },
		{ "SCENE.HQR", 0, 23, 8 },
		{ "SCREEN.HQR", 1, 19, 4 },
		{ "LBA_BKG.HQR", 1, 1499, 12 },
	};
	char what[64];
	uint8_t *b, *e;
	uint32_t n, size;
	size_t j;
	int i, k;

	keep("Current_position", 4, &Current_position, sizeof Current_position);
	keep("Match_position", 4, &Match_position, sizeof Match_position);
	for (j = 0; j < nelem(sets); j++) {
		b = gamefile(sets[j].file, &n);
		if (b == NULL)
			break;
		for (k = 0, i = sets[j].first; k < sets[j].count; k++, i += sets[j].step) {
			e = hqrentry(b, n, i, &size);
			if (e == NULL)
				continue;
			if (size > 16384)
				size = 16384;
			snprintf(what, sizeof what, "LZSS of %s's entry %d, %u bytes", sets[j].file, i, size);
			if (!lzss(e, size, what)) {
				free(e);
				free(b);
				goto out;
			}
			free(e);
		}
		free(b);
	}
out:
	restore();
}

/* the image's long at a symbol, any address */
static uint32_t
getvar(char *name)
{
	uint32_t v;

	memcpy(&v, (void*)img(name), sizeof v);
	return v;
}

static void
setvar(char *name, uint32_t v)
{
	memcpy((void*)img(name), &v, sizeof v);
}

/*
 * The cube and the blocks of the assembly and ours, between guard
 * bands: a block library of 256 blocks, its table of offsets then each
 * block's sizes and 256 bricks.
 */
enum
{
	Cubebytes = SIZE_CUBE_X*SIZE_CUBE_Y*SIZE_CUBE_Z*2,
	Nblocks = 256,
	Blockbytes = 3 + 4*256 + 1,
	Libbytes = 4*Nblocks + Nblocks*Blockbytes,
	Columnmax = 256*64*2,	/* the most a column's runs cover */
};

static uint8_t	acube[Guard + Cubebytes + Guard], ccube[Guard + Cubebytes + Guard];
static uint8_t	alib[Guard + Libbytes + Guard], clib[Guard + Libbytes + Guard];
static uint8_t	amap[Guard + 65536 + Guard], cmap[Guard + 65536 + Guard];

/* grille_a.asm's globals, both sides', kept for restore */
static void
keepgrille(void)
{
	keep("CodeJeu", 1, &CodeJeu, sizeof CodeJeu);
	keep("XMap", 4, &XMap, sizeof XMap);
	keep("YMap", 4, &YMap, sizeof YMap);
	keep("ZMap", 4, &ZMap, sizeof ZMap);
	keep("XScreen", 4, &XScreen, sizeof XScreen);
	keep("YScreen", 4, &YScreen, sizeof YScreen);
	keep("BufCube", 4, &BufCube, sizeof BufCube);
	keep("BufMap", 4, &BufMap, sizeof BufMap);
	keep("TabBlock", 4, &TabBlock, sizeof TabBlock);
	keep("BufferBrick", 4, &BufferBrick, sizeof BufferBrick);
}

/* Both sides' BufCube, BufMap and TabBlock on their buffers. */
static void
setgrille(void)
{
	setvar("BufCube", (uint32_t)(uintptr_t)(acube + Guard));
	setvar("BufMap", (uint32_t)(uintptr_t)(amap + Guard));
	setvar("TabBlock", (uint32_t)(uintptr_t)(alib + Guard));
	BufCube = ccube + Guard;
	BufMap = cmap + Guard;
	TabBlock = clib + Guard;
}

/* Whether both sides' XMap, YMap, ZMap, XScreen and YScreen agree. */
static int
samemap(char *what)
{
	static char *names[] = { "XMap", "YMap", "ZMap", "XScreen", "YScreen" };
	S32 a[5], c[5];
	int i;

	for (i = 0; i < 5; i++)
		a[i] = getvar(names[i]);
	c[0] = XMap;
	c[1] = YMap;
	c[2] = ZMap;
	c[3] = XScreen;
	c[4] = YScreen;
	if (same(a, c, sizeof c))
		return 1;
	for (i = 0; a[i] == c[i]; i++)
		;
	fail("%s: %s %d, want %d", what, names[i], c[i], a[i]);
	return 0;
}

/* Both sides' XMap, YMap and ZMap at random, for a routine's writes to show. */
static void
rndmap(void)
{
	U32 v;

	v = rnd();
	XMap = v;
	setvar("XMap", v);
	v = rnd();
	YMap = v;
	setvar("YMap", v);
	v = rnd();
	ZMap = v;
	setvar("ZMap", v);
}

/* the collisions and codes of the point xw, yw, zw on both sides, ymax for WorldColBrickFull */
static int
pointone(S32 xw, S32 yw, S32 zw, S32 ymax)
{
	char what[96];
	U8 a, c;

	rndmap();
	snprintf(what, sizeof what, "WorldColBrick(%d, %d, %d)", xw, yw, zw);
	a = asm_WorldColBrick(xw, yw, zw);
	c = WorldColBrick(xw, yw, zw);
	if (!same(&a, &c, 1) || !samemap(what))
		goto bad;
	rndmap();
	snprintf(what, sizeof what, "WorldColBrickFull(%d, %d, %d, %d)", xw, yw, zw, ymax);
	a = asm_WorldColBrickFull(xw, yw, zw, ymax);
	c = WorldColBrickFull(xw, yw, zw, ymax);
	if (!same(&a, &c, 1) || !samemap(what))
		goto bad;
	rndmap();
	snprintf(what, sizeof what, "WorldCodeBrick(%d, %d, %d)", xw, yw, zw);
	if (yw < 0 || ((U32)xw >> 9 < SIZE_CUBE_X && (U32)yw >> 8 < SIZE_CUBE_Y && (U32)zw >> 9 < SIZE_CUBE_Z))
		a = asm_WorldCodeBrick(xw, yw, zw);
	else {
		a = 0;
		setvar("XMap", (U32)xw >> 9);
		setvar("YMap", (U32)yw >> 8);
		setvar("ZMap", (U32)zw >> 9);
	}
	c = WorldCodeBrick(xw, yw, zw);
	if (!same(&a, &c, 1) || !samemap(what))
		goto bad;
	rndmap();
	snprintf(what, sizeof what, "GetBlockBrick(%d, %d, %d)", xw, yw, zw);
	a = asm_GetBlockBrick(xw, yw, zw);
	c = GetBlockBrick(xw, yw, zw);
	if (!same(&a, &c, 1) || !samemap(what))
		goto bad;
	rndmap();
	snprintf(what, sizeof what, "GetWorldColBrickVisible(%d, %d, %d)", xw, yw, zw);
	a = asm_GetWorldColBrickVisible(xw, yw, zw);
	c = GetWorldColBrickVisible(xw, yw, zw);
	if (!same(&a, &c, 1) || !samemap(what))
		goto bad;
	return 1;
bad:
	fail("%s = %u, want %u", what, c, a);
	return 0;
}

/* A random point: in the cube, about it, at its edges, or anywhere. */
static void
rndpoint(int k, S32 *x, S32 *y, S32 *z)
{
	static const S32 edges[] = { -1, 0, 1, 255, 256, 511, 512, 6399, 6400, 32767, 32768, -256, -257, -512 };

	switch (k%4) {
	case 0:
		*x = rndin(0, SIZE_BRICK_XZ*SIZE_CUBE_X - 1);
		*y = rndin(0, SIZE_BRICK_Y*SIZE_CUBE_Y - 1);
		*z = rndin(0, SIZE_BRICK_XZ*SIZE_CUBE_Z - 1);
		break;
	case 1:
		*x = rndin(-2000, SIZE_BRICK_XZ*SIZE_CUBE_X + 2000);
		*y = rndin(-2000, SIZE_BRICK_Y*SIZE_CUBE_Y + 2000);
		*z = rndin(-2000, SIZE_BRICK_XZ*SIZE_CUBE_Z + 2000);
		break;
	case 2:
		*x = edges[rnd() % nelem(edges)];
		*y = edges[rnd() % nelem(edges)];
		*z = edges[rnd() % nelem(edges)];
		break;
	default:
		*x = rnd();
		*y = rnd();
		*z = rnd();
		break;
	}
}

/*
 * DecompColonne on both sides, the column at off of the maps to the
 * cubes at to, then whether they agree on the span bytes from to, and
 * 16 more on each side.
 */
static int
columnone(uint32_t off, uint32_t to, uint32_t span, char *what)
{
	uint32_t lo;

	asm_DecompColonne(amap + Guard + off, acube + Guard + to);
	DecompColonne(cmap + Guard + off, ccube + Guard + to);
	lo = Guard + to - 16;
	return samebytes(what, acube + lo, ccube + lo, span + 32, Guard - lo);
}

/* Whether both sides' cubes and maps agree whole. */
static int
samecube(char *what)
{
	return samebytes(what, acube, ccube, sizeof ccube, Guard)
		&& samebytes(what, amap, cmap, sizeof cmap, Guard);
}

/* A random column of runs at p, its runs' count first, of n runs, 0 for 256. */
static void
rndcolumn(uint8_t *p, int n)
{
	int r, k, c;

	*p++ = n;
	for (r = 0; r < (n == 0 ? 256 : n); r++) {
		*p = rnd();
		c = (*p & 0x3f) + 1;
		switch (*p++ >> 6) {
		case 0:
			break;
		case 1:
			for (k = 0; k < c; k++, p += 2)
				put16(p, rnd());
			break;
		default:
			put16(p, rnd());
			p += 2;
			break;
		}
	}
}

static void
grille(void)
{
	char what[64];
	S32 x, y, z, ymax;
	int n, i;
	const void *ap;
	uint32_t ao, co;

	keepgrille();
	setgrille();
	rndbytes(alib, sizeof alib);
	for (i = 0; i < Nblocks; i++)
		put32(alib + Guard + 4*i, 4*Nblocks + i*Blockbytes);
	memcpy(clib, alib, sizeof clib);
	for (i = 0; i < Nblocks; i++) {
		ap = asm_GetAdrBlock(i);
		ao = (uint32_t)((uintptr_t)ap - (uintptr_t)(alib + Guard));
		co = GetAdrBlock(i) - (clib + Guard);
		if (!same(&ao, &co, sizeof co)) {
			fail("GetAdrBlock(%d) at %u, want %u", i, co, ao);
			goto out;
		}
	}
	for (n = 0; n < 4000; n++) {
		if (n%500 == 0) {
			rndbytes(acube, sizeof acube);
			memcpy(ccube, acube, sizeof ccube);
			rndbytes(amap, sizeof amap);
			memcpy(cmap, amap, sizeof cmap);
		}
		if (n%4 == 0) {
			rndcolumn(amap + Guard, n%256);
			memcpy(cmap, amap, sizeof cmap);
			snprintf(what, sizeof what, "DecompColonne of %d runs", n%256 == 0 ? 256 : n%256);
			if (!columnone(0, rndin(0, Cubebytes - Columnmax), Columnmax, what))
				goto out;
		}
		if (n%500 == 499 && !samecube("grille"))
			goto out;
		rndpoint(n, &x, &y, &z);
		ymax = n%3 == 0 ? (S32)rnd() : rndin(-300, 7000);
		if (!pointone(x, y, z, ymax))
			goto out;
		x = rnd();
		y = rnd();
		z = rnd();
		asm_Map2Screen(x, y, z);
		Map2Screen(x, y, z);
		snprintf(what, sizeof what, "Map2Screen(%d, %d, %d)", x, y, z);
		if (!samemap(what))
			goto out;
	}
out:
	restore();
}

/* LBA_BKG.HQR's header, words: the indexes of its first cube, first GRM and first block library */
enum
{
	Grifirst = 0,
	Grmfirst = 1,
	Bllfirst = 2,
	Grihead = 34,	/* a cube's header: its library, its GRM, its blocks used */
};

/* the word i of p */
static int
word(const uint8_t *p, int i)
{
	return p[2*i] | p[2*i+1]<<8;
}

static void
grillegame(void)
{
	char what[80];
	uint8_t *b, *head, *gri, *bll;
	uint32_t n, size, gsize, bsize, off;
	int g, ngri, x, z, k;
	S32 xw, yw, zw;

	b = gamefile("LBA_BKG.HQR", &n);
	if (b == NULL)
		return;
	head = hqrentry(b, n, 0, &size);
	if (head == NULL || size < 6) {
		fail("LBA_BKG.HQR: no header");
		free(head);
		free(b);
		return;
	}
	keepgrille();
	setgrille();
	ngri = word(head, Grmfirst) - word(head, Grifirst);
	for (g = 0; g < ngri; g++) {
		gri = hqrentry(b, n, word(head, Grifirst) + g, &gsize);
		if (gri == NULL)
			continue;
		bll = hqrentry(b, n, word(head, Bllfirst) + gri[0], &bsize);
		if (bll == NULL || gsize > 65536 || bsize > Libbytes) {
			free(gri);
			free(bll);
			continue;
		}
		memset(amap, 0, sizeof amap);
		memcpy(amap + Guard, gri, gsize);
		memcpy(cmap, amap, sizeof cmap);
		memset(alib, 0, sizeof alib);
		memcpy(alib + Guard, bll, bsize);
		memcpy(clib, alib, sizeof clib);
		memset(acube, 0, sizeof acube);
		memcpy(ccube, acube, sizeof ccube);
		free(gri);
		free(bll);
		for (z = 0; z < SIZE_CUBE_Z; z++) {
			for (x = 0; x < SIZE_CUBE_X; x++) {
				off = word(amap + Guard + Grihead, x + z*SIZE_CUBE_Z);
				snprintf(what, sizeof what, "cube %d: DecompColonne of column %d, %d", g, x, z);
				if (!columnone(Grihead + off, 2*SIZE_CUBE_Y*(x + z*SIZE_CUBE_X), 2*SIZE_CUBE_Y, what))
					goto out;
			}
		}
		snprintf(what, sizeof what, "cube %d", g);
		if (!samecube(what))
			goto out;
		for (k = 0; k < 2000; k++) {
			rndpoint(k%2 == 0 ? 0 : k, &xw, &yw, &zw);
			snprintf(what, sizeof what, "cube %d", g);
			if (!pointone(xw, yw, zw, rndin(0, 4000)))
				goto out;
		}
	}
out:
	restore();
	free(head);
	free(b);
}

/* the Z buffers of the assembly and ours, a word a pixel, between guard bands */
static U16	azbuf[Screenbytes], czbuf[Screenbytes];

/* ZBufBoxOverWrite2's globals, both sides', kept for restore */
static void
keepzbuf(void)
{
	keep("Log", 4, &Log, sizeof Log);
	keep("Screen", 4, &Screen, sizeof Screen);
	keep("PtrZBuffer", 4, &PtrZBuffer, sizeof PtrZBuffer);
	keep("Fill_ZBuffer_Factor", 4, &Fill_ZBuffer_Factor, sizeof Fill_ZBuffer_Factor);
	keep("ScreenPitch", 4, &ScreenPitch, sizeof ScreenPitch);
	keep("TabOffLine", 4*MAX_SCREEN_Y_RES, TabOffLine, 4*MAX_SCREEN_Y_RES);
}

/* Both sides' Screen and Z buffer on their buffers, Log on the screens. */
static void
setzbuf(void)
{
	setvar("Log", (uint32_t)(uintptr_t)(ascreen + Guard));
	setvar("Screen", (uint32_t)(uintptr_t)(asrc + Guard));
	setvar("PtrZBuffer", (uint32_t)(uintptr_t)(azbuf + Guard));
	Log = cscreen + Guard;
	Screen = csrc + Guard;
	PtrZBuffer = czbuf + Guard;
}

/* Whether the Z buffers, the sources and the screens agree whole. */
static int
samezwhole(char *what)
{
	return samebytes(what, (uint8_t*)azbuf, (uint8_t*)czbuf, sizeof czbuf, 2*Guard)
		&& samewhole(what);
}

/*
 * ZBufBoxOverWrite2 on both sides, then whether they agree, on the
 * screens' bytes from the box's first line to its last. Ours runs alone
 * on a box of no line, and the assembly's box of 2^31 columns is one
 * whose xmax comes before its xmin, the column the C runs.
 */
static int
zbufone(S32 z0, S32 z1, S32 xmin, S32 ymin, S32 xmax, S32 ymax)
{
	char what[96];
	S32 a, c, dy;
	long lo, hi;

	dy = (S32)((U32)ymax - (U32)ymin + 1);
	a = 1;
	if (dy > 0 && (U32)xmax - (U32)xmin + 1 == 0x80000000)
		a = asm_ZBufBoxOverWrite2(z0, z1, xmin, ymin, xmin - 1, ymax);
	else if (dy > 0)
		a = asm_ZBufBoxOverWrite2(z0, z1, xmin, ymin, xmax, ymax);
	c = ZBufBoxOverWrite2(z0, z1, xmin, ymin, xmax, ymax);
	snprintf(what, sizeof what, "ZBufBoxOverWrite2(%d, %d, %d, %d, %d, %d)", z0, z1, xmin, ymin, xmax, ymax);
	if (!same(&a, &c, sizeof c)) {
		fail("%s = %d, want %d", what, c, a);
		return 0;
	}
	if (dy <= 0)
		dy = 1;
	lo = Guard + (long)TabOffLine[ymin] + xmin - 8;
	hi = Guard + (long)TabOffLine[ymin] + (long)(dy - 1)*ScreenPitch + xmax + 1 + 8;
	if (xmax < xmin || (U32)xmax - (U32)xmin + 1 == 0x80000000)
		hi = Guard + (long)TabOffLine[ymin] + (long)(dy - 1)*ScreenPitch + xmin + 8;
	if (lo < 0)
		lo = 0;
	if (hi > Screenbytes)
		hi = Screenbytes;
	return lo >= hi || samebytes(what, ascreen + lo, cscreen + lo, hi - lo, Guard - lo);
}

static void
zbuf(void)
{
	int n, pitch, w, h, xmin, ymin, xmax, ymax, k, x;
	S32 z0, z1, top;
	U32 f;

	keepzbuf();
	setzbuf();
	pitch = Screenx;
	for (n = 0; n < 3000; n++) {
		if (n%100 == 0) {
			if (n > 0 && !samezwhole("zbuf"))
				goto out;
			pitch = n%300 == 0 ? Screenx : rndin(Screenx, Pitchmax);
			setlines(pitch);
			ScreenPitch = n%800 == 700 ? (U32)rndin(Screenx, Pitchmax) : (U32)pitch;
			setvar("ScreenPitch", ScreenPitch);
			f = n%200 == 0 ? rnd() : (U32)rndin(1, 0x40000);
			Fill_ZBuffer_Factor = f;
			setvar("Fill_ZBuffer_Factor", f);
			screens();
			rndbytes(asrc, sizeof asrc);
			memcpy(csrc, asrc, sizeof csrc);
			rndbytes(azbuf, sizeof azbuf);
			memcpy(czbuf, azbuf, sizeof czbuf);
		}
		w = rndin(1, Screenx - 1);
		h = rndin(1, 200);
		xmin = rndin(0, Screenx - 1 - w);
		ymin = rndin(0, 280 - h);
		xmax = xmin + w - 1;
		ymax = ymin + h - 1;
		switch (n%8) {
		case 0:
			xmax = xmin - rndin(1, 1000);
			break;
		case 1:
			ymax = ymin - rndin(1, 1000);
			break;
		case 2:
			ymax = ymin - 1;
			break;
		case 3:
			xmax = (S32)((U32)xmin + 0x7fffffff);
			break;
		}
		z0 = n%4 == 0 ? (S32)rnd() : rndin(0, 30000);
		z1 = n%5 == 0 ? (S32)rnd() : rndin(0, 30000);
		if (n%2 == 0) {
			top = (S32)((U32)z1*Fill_ZBuffer_Factor >> 16);
			for (k = 0; k < 64; k++) {
				x = rndin(0, w);
				azbuf[Guard + TabOffLine[ymin] + xmin + x] = top + rndin(-2, 2);
			}
			memcpy(czbuf, azbuf, sizeof czbuf);
		}
		if (!zbufone(z0, z1, xmin, ymin, xmax, ymax))
			goto out;
	}
	samezwhole("zbuf");
out:
	restore();
}

/*
 * LineRain's patch sites: each instruction's offset in the routine, its
 * opcode's bytes, which the address or the immediate follows, and ours.
 * The pointers, Log's and the Z buffer's, are held as offsets from them.
 */
typedef struct Site Site;
struct Site
{
	char	*name;
	int	off;
	uint8_t	op[4];
	int	n;
	U32	*ours;		/* an immediate */
	U8	**log;		/* a pointer into Log */
	U16	**zbuf;		/* a pointer into the Z buffer */
};

static Site	rainsites[] = {
	{ "PtrZBuf", 0x1a1, { 0x66, 0x8b, 0x0c, 0x5d }, 4, NULL, NULL, &patch_PtrZBuf },
	{ "PtrLog", 0x1bb, { 0x88, 0x83 }, 2, NULL, &patch_PtrLog, NULL },
	{ "DELTA_Y", 0x1c1, { 0x81, 0xc2 }, 2, &patch_DELTA_Y, NULL, NULL },
	{ "DELTA_X", 0x1c7, { 0x81, 0xfa }, 2, &patch_DELTA_X, NULL, NULL },
	{ "DELTA_X1", 0x1cf, { 0x81, 0xea }, 2, &patch_DELTA_X1, NULL, NULL },
	{ "Line", 0x1d5, { 0x81, 0xc3 }, 2, &patch_Line, NULL, NULL },
	{ "Col", 0x1db, { 0x81, 0xc3 }, 2, &patch_Col, NULL, NULL },
	{ "DELTA_Z", 0x1e3, { 0x81, 0xc6 }, 2, &patch_DELTA_Z, NULL, NULL },
	{ "IZ", 0x1e9, { 0x81, 0xd7 }, 2, &patch_IZ, NULL, NULL },
	{ "YPtrZBuf", 0x279, { 0x66, 0x8b, 0x2c, 0x5d }, 4, NULL, NULL, &patch_YPtrZBuf },
	{ "YPtrLog", 0x293, { 0x88, 0x83 }, 2, NULL, &patch_YPtrLog, NULL },
	{ "YDELTA_X", 0x299, { 0x81, 0xc2 }, 2, &patch_YDELTA_X, NULL, NULL },
	{ "YDELTA_Y", 0x29f, { 0x81, 0xfa }, 2, &patch_YDELTA_Y, NULL, NULL },
	{ "YDELTA_Y1", 0x2a7, { 0x81, 0xea }, 2, &patch_YDELTA_Y1, NULL, NULL },
	{ "Col2", 0x2ad, { 0x81, 0xc3 }, 2, &patch_Col2, NULL, NULL },
	{ "Line2", 0x2b3, { 0x81, 0xc3 }, 2, &patch_Line2, NULL, NULL },
	{ "YDELTA_Z", 0x2bb, { 0x81, 0xc6 }, 2, &patch_YDELTA_Z, NULL, NULL },
	{ "YIZ", 0x2c1, { 0x81, 0xd7 }, 2, &patch_YIZ, NULL, NULL },
};

/* the patch sites' values, the image's and ours, as keeprain found them */
static uint32_t	asaved[nelem(rainsites)];
static U32	cnum[nelem(rainsites)];
static U8	*clog[nelem(rainsites)];
static U16	*czb[nelem(rainsites)];

/* A site's value: the image's immediate, or its address less Log's or the Z buffer's. */
static uint32_t
asite(Site *t)
{
	uint32_t v;

	memcpy(&v, immediate("LineRain", t->off, t->op, t->n), 4);
	if (t->log != NULL)
		v -= getvar("Log");
	if (t->zbuf != NULL)
		v -= getvar("PtrZBuffer");
	return v;
}

static uint32_t
csite(Site *t)
{
	if (t->log != NULL)
		return (uint32_t)(*t->log - (U8*)Log);
	if (t->zbuf != NULL)
		return (uint32_t)((U8*)*t->zbuf - (U8*)PtrZBuffer);
	return *t->ours;
}

/* Both sides' sites at their assembler's value, the pointers at Log and the Z buffer. */
static void
setsites(void)
{
	uint32_t v;
	size_t i;

	for (i = 0; i < nelem(rainsites); i++) {
		v = 0x12345678;
		if (rainsites[i].log != NULL) {
			v = getvar("Log");
			*rainsites[i].log = Log;
		} else if (rainsites[i].zbuf != NULL) {
			v = getvar("PtrZBuffer");
			*rainsites[i].zbuf = PtrZBuffer;
		} else
			*rainsites[i].ours = 0x12345678;
		memcpy(immediate("LineRain", rainsites[i].off, rainsites[i].op, rainsites[i].n), &v, 4);
	}
}

/*
 * Both sides' patch sites at random, the pointers a few bytes past Log
 * and the Z buffer: a site LineRain leaves shows.
 */
static void
rndsites(void)
{
	uint32_t v, k;
	size_t i;

	for (i = 0; i < nelem(rainsites); i++) {
		v = rnd();
		k = v & 0x7e;
		if (rainsites[i].log != NULL) {
			*rainsites[i].log = (U8*)Log + k;
			v = getvar("Log") + k;
		} else if (rainsites[i].zbuf != NULL) {
			*rainsites[i].zbuf = PtrZBuffer + k/2;
			v = getvar("PtrZBuffer") + k;
		} else
			*rainsites[i].ours = v;
		memcpy(immediate("LineRain", rainsites[i].off, rainsites[i].op, rainsites[i].n), &v, 4);
	}
}

/* Whether both sides' patch sites agree. */
static int
samesites(char *what)
{
	uint32_t a[nelem(rainsites)], c[nelem(rainsites)];
	size_t i;

	for (i = 0; i < nelem(rainsites); i++) {
		a[i] = asite(&rainsites[i]);
		c[i] = csite(&rainsites[i]);
	}
	if (same(a, c, sizeof c))
		return 1;
	for (i = 0; a[i] == c[i]; i++)
		;
	fail("%s: patch site %s %#x, want %#x", what, rainsites[i].name, c[i], a[i]);
	return 0;
}

/* LineRain's globals, both sides', kept for restore, and its patch sites */
static void
keeprain(void)
{
	size_t i;

	keep("Log", 4, &Log, sizeof Log);
	keep("PtrZBuffer", 4, &PtrZBuffer, sizeof PtrZBuffer);
	keep("PTR_TabOffLine", 4, &PTR_TabOffLine, sizeof PTR_TabOffLine);
	keep("ScreenPitch", 4, &ScreenPitch, sizeof ScreenPitch);
	keep("TabOffLine", 4*MAX_SCREEN_Y_RES, TabOffLine, 4*MAX_SCREEN_Y_RES);
	keep("ClipXMin", 4, &ClipXMin, sizeof ClipXMin);
	keep("ClipYMin", 4, &ClipYMin, sizeof ClipYMin);
	keep("ClipXMax", 4, &ClipXMax, sizeof ClipXMax);
	keep("ClipYMax", 4, &ClipYMax, sizeof ClipYMax);
	keep("Fill_Flag_Fog", 1, &Fill_Flag_Fog, sizeof Fill_Flag_Fog);
	keep("Fill_Logical_Palette", 256, Fill_Logical_Palette, sizeof Fill_Logical_Palette);
	keep("ScreenXMin", 4, &ScreenXMin, sizeof ScreenXMin);
	keep("ScreenYMin", 4, &ScreenYMin, sizeof ScreenYMin);
	keep("ScreenXMax", 4, &ScreenXMax, sizeof ScreenXMax);
	keep("ScreenYMax", 4, &ScreenYMax, sizeof ScreenYMax);
	for (i = 0; i < nelem(rainsites); i++) {
		memcpy(&asaved[i], immediate("LineRain", rainsites[i].off, rainsites[i].op, rainsites[i].n), 4);
		if (rainsites[i].ours != NULL)
			cnum[i] = *rainsites[i].ours;
		if (rainsites[i].log != NULL)
			clog[i] = *rainsites[i].log;
		if (rainsites[i].zbuf != NULL)
			czb[i] = *rainsites[i].zbuf;
	}
}

/* The patch sites as keeprain found them. */
static void
restoresites(void)
{
	size_t i;

	for (i = 0; i < nelem(rainsites); i++) {
		memcpy(immediate("LineRain", rainsites[i].off, rainsites[i].op, rainsites[i].n), &asaved[i], 4);
		if (rainsites[i].ours != NULL)
			*rainsites[i].ours = cnum[i];
		if (rainsites[i].log != NULL)
			*rainsites[i].log = clog[i];
		if (rainsites[i].zbuf != NULL)
			*rainsites[i].zbuf = czb[i];
	}
}

/* Whether both sides' ScreenXMin to ScreenYMax agree. */
static int
samescreenxy(char *what)
{
	static char *names[] = { "ScreenXMin", "ScreenYMin", "ScreenXMax", "ScreenYMax" };
	S32 a[4], c[4];
	int i;

	for (i = 0; i < 4; i++)
		a[i] = getvar(names[i]);
	c[0] = ScreenXMin;
	c[1] = ScreenYMin;
	c[2] = ScreenXMax;
	c[3] = ScreenYMax;
	if (same(a, c, sizeof c))
		return 1;
	for (i = 0; a[i] == c[i]; i++)
		;
	fail("%s: %s %d, want %d", what, names[i], c[i], a[i]);
	return 0;
}

/* LineRain on both sides, then whether they agree, about the drop's box on lines of pitch bytes. */
static int
rainone(S32 x0, S32 y0, S32 z0, S32 x1, S32 y1, S32 z1, S32 coul, int pitch)
{
	char what[128];
	S32 a, c, xa, xb, ya, yb;

	rndsites();
	a = asm_LineRain(x0, y0, z0, x1, y1, z1, coul);
	c = LineRain(x0, y0, z0, x1, y1, z1, coul);
	snprintf(what, sizeof what, "LineRain(%d, %d, %d, %d, %d, %d, %#x), clip %d %d %d %d",
		x0, y0, z0, x1, y1, z1, coul, ClipXMin, ClipYMin, ClipXMax, ClipYMax);
	if (!same(&a, &c, sizeof c)) {
		fail("%s = %d, want %d", what, c, a);
		return 0;
	}
	xa = x0 < x1 ? x0 : x1;
	xb = x0 < x1 ? x1 : x0;
	ya = y0 < y1 ? y0 : y1;
	yb = y0 < y1 ? y1 : y0;
	if (xa < 0)
		xa = 0;
	if (ya < 0)
		ya = 0;
	if (xb > Screenx)
		xb = Screenx;
	if (yb > Screeny)
		yb = Screeny;
	return samescreenxy(what) && samesites(what)
		&& (xa > xb || ya > yb || sameblock(what, xa, ya, xb - xa + 1, yb - ya + 1, pitch));
}

/* Both sides' Z buffers, every word about z, within 300, or any where z is below 0. */
static void
zbufabout(S32 z)
{
	size_t i;

	for (i = 0; i < nelem(azbuf); i++)
		azbuf[i] = z < 0 ? (U16)rnd() : (U16)(z + rndin(-300, 300));
	memcpy(czbuf, azbuf, sizeof czbuf);
}

/* A drop's Z: about the Z buffer's zb mostly, any at times. */
static S32
rndz(int n, S32 zb)
{
	if (n%4 == 3)
		return rndin(-16384, 16383);
	return zb + rndin(-400, 400);
}

static void
rainline(void)
{
	static const S32 edges[] = { -1, 0, 1, 99, 100, 101, 199, 200, 201 };
	int n, k, pitch;
	S32 x0, y0, z0, x1, y1, z1, coul, zb;
	uint32_t f;

	keeprain();
	setvar("Log", (uint32_t)(uintptr_t)(ascreen + Guard));
	setvar("PtrZBuffer", (uint32_t)(uintptr_t)(azbuf + Guard));
	setvar("PTR_TabOffLine", (uint32_t)img("TabOffLine"));
	Log = cscreen + Guard;
	PtrZBuffer = czbuf + Guard;
	PTR_TabOffLine = TabOffLine;
	setsites();
	/* the sources, which samezwhole compares, as zeros whatever test ran before */
	memset(asrc, 0, sizeof asrc);
	memset(csrc, 0, sizeof csrc);
	pitch = Screenx;
	zb = 0;
	for (n = 0; n < 20000; n++) {
		if (n%200 == 0) {
			if (n > 0 && !samezwhole("rain"))
				goto out;
			pitch = n%600 == 0 ? Screenx : rndin(Screenx, Pitchmax);
			setlines(pitch);
			ScreenPitch = n%1000 == 400 ? 0 : pitch;
			setvar("ScreenPitch", ScreenPitch);
			screens();
			zb = n%800 == 600 ? -1 : rndin(0, 16000);
			zbufabout(zb);
			rndbytes(Fill_Logical_Palette, sizeof Fill_Logical_Palette);
			memcpy((void*)img("Fill_Logical_Palette"), Fill_Logical_Palette, sizeof Fill_Logical_Palette);
			f = rnd() % 3;
			Fill_Flag_Fog = f;
			*(uint8_t*)img("Fill_Flag_Fog") = f;
		}
		rndclip(n);
		x0 = rndin(-200, Screenx + 200);
		y0 = rndin(-200, Screeny + 200);
		x1 = rndin(-200, Screenx + 200);
		y1 = rndin(-200, Screeny + 200);
		switch (n%10) {
		case 0:
			x1 = x0;
			break;
		case 1:
			y1 = y0;
			break;
		case 2:
			x1 = x0;
			y1 = y0;
			break;
		case 3:
			x1 = x0 + rndin(-20, 20);
			y1 = y0 + rndin(-40, 40);
			break;
		}
		z0 = rndz(n, zb);
		z1 = n%3 == 0 ? z0 + rndin(-200, 200) : rndz(n/3, zb);
		if (ClipXMin > ClipXMax || ClipYMin > ClipYMax)
			z1 = z0 + rndin(-50, 50);
		coul = rnd();
		if (!rainone(x0, y0, z0, x1, y1, z1, coul, pitch))
			goto out;
	}
	if (!samezwhole("rain"))
		goto out;

	/*
	 * drops flat or upright from out of the window to 0 to 2 pixels in,
	 * both ways, and slanting ones ending on its edges
	 */
	zb = rndin(0, 16000);
	zbufabout(zb);
	for (k = 0; k < 800; k++) {
		rndclip(1 + 7*(k%5));
		z0 = zb + rndin(-400, 400);
		z1 = z0 + rndin(-300, 300);
		x0 = rndin(ClipXMin, ClipXMax);
		y0 = rndin(ClipYMin, ClipYMax);
		x1 = x0;
		y1 = y0;
		switch (k%12) {
		case 8:
			x0 = ClipXMin - rndin(1, 60);
			x1 = ClipXMin;
			y1 = y0 + rndin(-40, 40);
			break;
		case 9:
			x0 = ClipXMax + rndin(1, 60);
			x1 = ClipXMax;
			y1 = y0 + rndin(-40, 40);
			break;
		case 10:
			y0 = ClipYMin - rndin(1, 60);
			y1 = ClipYMin;
			x1 = x0 + rndin(-40, 40);
			break;
		case 11:
			y0 = ClipYMax + rndin(1, 60);
			y1 = ClipYMax;
			x1 = x0 + rndin(-40, 40);
			break;
		case 0:
			x0 = ClipXMin - rndin(1, 60);
			x1 = ClipXMin + rndin(0, 2);
			break;
		case 1:
			x0 = ClipXMax + rndin(1, 60);
			x1 = ClipXMax - rndin(0, 2);
			break;
		case 2:
			y0 = ClipYMin - rndin(1, 60);
			y1 = ClipYMin + rndin(0, 2);
			break;
		case 3:
			y0 = ClipYMax + rndin(1, 60);
			y1 = ClipYMax - rndin(0, 2);
			break;
		case 4:
			x1 = ClipXMin - rndin(1, 60);
			x0 = ClipXMin + rndin(0, 2);
			break;
		case 5:
			x1 = ClipXMax + rndin(1, 60);
			x0 = ClipXMax - rndin(0, 2);
			break;
		case 6:
			y1 = ClipYMin - rndin(1, 60);
			y0 = ClipYMin + rndin(0, 2);
			break;
		default:
			y1 = ClipYMax + rndin(1, 60);
			y0 = ClipYMax - rndin(0, 2);
			break;
		}
		coul = rnd();
		if (!rainone(x0, y0, z0, x1, y1, z1, coul, pitch))
			goto out;
	}

	/* drops across windows of one column or one line, flat and upright */
	for (k = 0; k < 800; k++) {
		x0 = rndin(1, Screenx - 2);
		y0 = rndin(1, Screeny - 2);
		z0 = rndin(0, k%2 == 0 ? y0 : x0);
		z1 = rndin(k%2 == 0 ? y0 : x0, k%2 == 0 ? Screeny - 1 : Screenx - 1);
		if (k%2 == 0)
			setclip(x0, z0, x0, z1);
		else
			setclip(z0, y0, z1, y0);
		x1 = x0;
		y1 = y0;
		switch (k%8) {
		case 0:
		case 1:
			x0 += rndin(1, 60);
			x1 = k%4 == 0 ? x1 : x1 - rndin(1, 60);
			break;
		case 2:
		case 3:
			x0 -= rndin(1, 60);
			x1 = k%4 == 2 ? x1 : x1 + rndin(1, 60);
			break;
		case 4:
		case 5:
			y0 += rndin(1, 60);
			y1 = k%4 == 0 ? y1 : y1 - rndin(1, 60);
			break;
		default:
			y0 -= rndin(1, 60);
			y1 = k%4 == 2 ? y1 : y1 + rndin(1, 60);
			break;
		}
		z0 = zb + rndin(-400, 400);
		z1 = z0 + rndin(-300, 300);
		coul = rnd();
		if (!rainone(x0, y0, z0, x1, y1, z1, coul, pitch))
			goto out;
	}

	/* points whose Z buffer's word lies about the edges of their display */
	setclip(0, 0, Screenx - 1, Screeny - 1);
	for (k = 0; k < 800; k++) {
		x0 = rndin(0, Screenx - 1);
		y0 = rndin(0, Screeny - 1);
		z0 = k%2 == 0 ? rndin(100, 16383) : rndin(-16384, -1);
		f = edges[k/2 % nelem(edges)];
		azbuf[Guard + TabOffLine[y0] + x0] = z0 - 100 + (S32)f;
		czbuf[Guard + TabOffLine[y0] + x0] = z0 - 100 + (S32)f;
		z1 = z0 + rndin(-5, 5);
		coul = rnd();
		if (!rainone(x0, y0, z0, x0, y0, z1, coul, pitch))
			goto out;
	}
	if (!samezwhole("rain"))
		goto out;

	for (k = 0; k < 64; k++) {
		x0 = -rndin(1, 100);
		y0 = rndin(0, Screeny - 1);
		y1 = rndin(0, Screeny - 1);
		z0 = rndin(-16384, 16383);
		z1 = z0 + (k%2 == 0 ? 32768 : -32768);
		coul = LineRain(x0, y0, z0, 0, y1, z1, k);
		digest(&coul, sizeof coul);
		digest(&ScreenXMin, sizeof ScreenXMin);
		digest(&ScreenYMax, sizeof ScreenYMax);
	}
	digest(cscreen, sizeof cscreen);
out:
	restoresites();
	restore();
}

/*
 * The frames of XCF: the frame before and the data, which both sides
 * read alone, and the frames to come, the assembly's and ours, between
 * guard bands wide enough for the motions' reach.
 */
enum
{
	Xcfline = 320,
	Xcflines = 256,
	Xcfbefore = 1<<16,
	Xcfafter = 1<<17,
	Xcfregion = 96*1024,	/* the most a frame reads of either kind of its data */
	Xcfcodes = 4 + 30*(Xcflines/8),
	Xcfdata = Xcfcodes + 2*Xcfregion,
};

static uint8_t	xold[Xcfbefore + Xcfline*Xcflines + Xcfafter], xoldsaved[sizeof xold];
static uint8_t	xdata[Xcfdata + 16], xdatasaved[sizeof xdata];
static uint8_t	anew[Guard + Xcfline*Xcflines + Guard], cnew[Guard + Xcfline*Xcflines + Guard];

/* the image's Patterns, which XCF_InitDecompressor fills 41 bytes in */
static uint8_t*
apatterns(void)
{
	static const uint8_t op[] = { 0x89, 0x14, 0x85 };

	return (uint8_t*)operand("XCF_InitDecompressor", 0x29, op, sizeof op);
}

/* the image's patch sites: XCF_Patch_MaxLine's cmp al, and XCF_Patch_CodeLen's lea edi */
static uint8_t*
amaxline(void)
{
	static const uint8_t op[] = { 0x3c };

	return immediate("XCF_Decompressor", 0x10b, op, sizeof op);
}

static uint8_t*
acodelen(void)
{
	static const uint8_t op[] = { 0x8d, 0xbb };

	return immediate("XCF_Decompressor", 0x17, op, sizeof op);
}

/* Whether both sides' Patterns and patch sites agree. */
static int
samexcf(char *what)
{
	uint8_t a[sizeof Patterns + 5], c[sizeof Patterns + 5];
	S32 *p;
	int i;

	memcpy(a, apatterns(), sizeof Patterns);
	a[sizeof Patterns] = *amaxline();
	memcpy(a + sizeof Patterns + 1, acodelen(), 4);
	for (i = 0, p = Patterns; i < 256; i++)
		put32(c + 4*i, p[i]);
	c[sizeof Patterns] = patch_XCF_Patch_MaxLine;
	put32(c + sizeof Patterns + 1, patch_XCF_Patch_CodeLen);
	return samebytes(what, a, c, sizeof c, 0);
}

/* A random frame's data of lines lines: opcodes of every kind, or op alone. */
static void
rndxcf(int lines, int op)
{
	uint8_t *codes;
	int b, n;

	rndbytes(xdata, sizeof xdata);
	put32(xdata, Xcfcodes + Xcfregion);
	codes = xdata + 4;
	n = 40*lines;
	for (b = 0; b < n; b += 4) {
		if (op >= 0)
			put32(codes + 3*(b/4), (U32)op*0x41041);
		else
			put32(codes + 3*(b/4), rnd());
		codes[3*(b/4) + 3] = rnd();
	}
}

/* XCF_Decompressor on both sides, then whether they agree, and the data and the frame before as they were. */
static int
xcfone(char *what)
{
	setvar("XCF_BaseOldScr", (uint32_t)(uintptr_t)(xold + Xcfbefore));
	setvar("XCF_BaseNewScr", (uint32_t)(uintptr_t)(anew + Guard));
	setvar("XCF_BaseData", (uint32_t)(uintptr_t)xdata);
	XCF_BaseOldScr = xold + Xcfbefore;
	XCF_BaseNewScr = cnew + Guard;
	XCF_BaseData = xdata;
	memcpy(xoldsaved, xold, sizeof xold);
	memcpy(xdatasaved, xdata, sizeof xdata);
	asm_XCF_Decompressor();
	if (memcmp(xold, xoldsaved, sizeof xold) != 0 || memcmp(xdata, xdatasaved, sizeof xdata) != 0) {
		fail("%s: the assembly writes the data or the frame before", what);
		return 0;
	}
	XCF_Decompressor();
	if (memcmp(xold, xoldsaved, sizeof xold) != 0 || memcmp(xdata, xdatasaved, sizeof xdata) != 0) {
		fail("%s: ours writes the data or the frame before", what);
		return 0;
	}
	return samebytes(what, anew, cnew, sizeof cnew, Guard);
}

static void
xcf(void)
{
	static uint8_t apat[sizeof Patterns];
	static S32 cpat[256];
	char what[96];
	uint8_t amax, acode[4], cmax;
	U32 ccode, h;
	int n, k, op;

	memcpy(apat, apatterns(), sizeof apat);
	amax = *amaxline();
	memcpy(acode, acodelen(), 4);
	memcpy(cpat, Patterns, sizeof cpat);
	cmax = patch_XCF_Patch_MaxLine;
	ccode = patch_XCF_Patch_CodeLen;
	keep("XCF_BaseOldScr", 4, &XCF_BaseOldScr, sizeof XCF_BaseOldScr);
	keep("XCF_BaseNewScr", 4, &XCF_BaseNewScr, sizeof XCF_BaseNewScr);
	keep("XCF_BaseData", 4, &XCF_BaseData, sizeof XCF_BaseData);
	memset(apatterns(), 0, sizeof Patterns);
	*amaxline() = 23;
	put32(acodelen(), 720 + 4);
	memset(Patterns, 0, sizeof Patterns);
	patch_XCF_Patch_MaxLine = 23;
	patch_XCF_Patch_CodeLen = 720 + 4;
	rndbytes(xold, sizeof xold);
	rndxcf(24, -1);
	rndbytes(anew, sizeof anew);
	memcpy(cnew, anew, sizeof cnew);
	if (!xcfone("XCF_Decompressor before XCF_InitDecompressor"))
		goto out;
	asm_XCF_InitDecompressor();
	XCF_InitDecompressor();
	if (!samexcf("XCF_InitDecompressor"))
		goto out;
	for (n = 0; n < 400; n++) {
		h = n%20 == 0 ? 192 : (U32)rndin(8, Xcflines);
		asm_XCF_DecompressorHeight(h);
		XCF_DecompressorHeight(h);
		snprintf(what, sizeof what, "XCF_DecompressorHeight(%u)", h);
		if (!samexcf(what))
			goto out;
		if (n%10 == 0)
			rndbytes(xold, sizeof xold);
		op = n%3 == 0 ? rndin(0, 63) : -1;
		rndxcf(h/8, op);
		rndbytes(anew, sizeof anew);
		memcpy(cnew, anew, sizeof cnew);
		snprintf(what, sizeof what, "XCF_Decompressor, %u lines, opcodes %d", h, op);
		if (!xcfone(what))
			goto out;
		for (k = 0; k < 2; k++) {
			rndxcf(h/8, op);
			snprintf(what, sizeof what, "XCF_Decompressor, %u lines, opcodes %d, frame %d", h, op, k + 2);
			if (!xcfone(what))
				goto out;
		}
	}
out:
	restore();
	memcpy(apatterns(), apat, sizeof apat);
	*amaxline() = amax;
	memcpy(acodelen(), acode, 4);
	memcpy(Patterns, cpat, sizeof cpat);
	patch_XCF_Patch_MaxLine = cmax;
	patch_XCF_Patch_CodeLen = ccode;
}

Test asrctests[] = {
	{ "searchcol", searchcol, NULL },
	{ "searchcolgame", searchcolgame, "RESS.HQR SCREEN.HQR" },
	{ "copyframe", copyframe, NULL },
	{ "fire", fire, NULL },
	{ "firegame", firegame, "RESS.HQR" },
	{ "plasma", plasma, NULL },
	{ "plasmagame", plasmagame, "RESS.HQR" },
	{ "flow", flow, NULL },
	{ "flowgame", flowgame, "RESS.HQR SCREEN.HQR" },
	{ "lzss", lzsstest, NULL },
	{ "lzssgame", lzssgame, "RESS.HQR SCENE.HQR SCREEN.HQR LBA_BKG.HQR" },
	{ "grille", grille, NULL },
	{ "grillegame", grillegame, "LBA_BKG.HQR" },
	{ "zbuf", zbuf, NULL },
	{ "rain", rainline, NULL },
	{ "xcf", xcf, NULL },
};
int nasrctests = nelem(asrctests);
