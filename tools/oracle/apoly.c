#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <system/adeline.h>
#include <svga/logphys.h>
#include <svga/clip.h>
#include <polygon/poly.h>
#include <polygon/filler.h>
#include <polygon/fillstep.h>
#include "abi.h"
#include "asmoracle.h"
#include "thunks.h"

/*
 * The tests of lib386/pol_work's assembly:
 *
 *	polyset	SetScreenPitch on random pitches and CPUs, SetFog, SetCLUT
 *		and Switch_Fillers on random values
 *	flatfill	polyflat.asm's fillers alone, as Triangle_ReadNextEdge
 *		calls them, the screen's pitch theirs, on random lines,
 *		slopes, colors and Z, a triangle's first lines and later ones,
 *		then Z 0 and flat, and Filler_FlagZBuffer on a Z buffer along
 *		its Z
 *	polyflat	whole polygons of the flat types in each mode of
 *		Switch_Fillers: random polygons, convex and concave, on and
 *		across the clipping window, flat and thin ones among them,
 *		the slopes from the 387 under each control word of cws and
 *		from integers, and Fill_Poly through Chooser for each CPU
 *		of cpus, from MMX's state on those that have it, then
 *		Fill_PolyFast's first call, on a screen of another pitch,
 *		an upright segment left of x 0 and a triangle of W about
 *		2^31
 *	gourfill	polygour.asm's fillers alone, as flatfill, the light, its
 *		slopes and the CLUT random
 *	polygour	whole polygons of the types of light, as polyflat, the
 *		lights at times on the dithered types' bounds
 *	textfill	polytext.asm's fillers alone, as gourfill, the texture's
 *		coordinates, slopes and repeat random
 *	polytext	whole polygons of the types of a texture, as polyflat
 *	tzfill	polytexz.asm's fillers alone, as textfill, W and its slopes
 *		random, small at times, the perspective from integers or the
 *		387 under each control word of cws, chosen or set
 *	polytexz	whole polygons of the types of a texture in perspective,
 *		as polyflat, the perspective chosen again at times
 *	tzgfill	polytzg.asm's fillers alone, as tzfill, the light as
 *		gourfill's, under 2^24 on every line for the fillers that
 *		index the CLUT with its fourth byte
 *	polytzg	whole polygons of the types of a texture in perspective and
 *		in the light, as polytexz, the lights under 0x8000
 *	tzffill	polytzf.asm's fillers alone, as tzfill, the fog's CLUT,
 *		nearest Z and factor random
 *	polytzf	whole polygons of the type of a texture in perspective in the
 *		fog, as polytexz
 *	polybody	BODY.HQR's bodies, each turned and projected onto the
 *		screen, its polygons of the game's types, colors, textures
 *		and repeats drawn in a mode of Switch_Fillers on a CPU of
 *		cpus, under -g
 *	gtexfill	polygtex.asm's fillers alone, as textfill and gourfill
 *	polygtex	whole polygons of the types of a texture in the light, as
 *		polygour
 *	edgeclip	poly.asm's clippers through Clipper_Jmp on random pairs of
 *		points, Fill_ClipFlag each type's or any, W any of 32 bits
 *		among them, the assembly kept from its idivs' faults, then
 *		edges across more than 32768 pixels the X sides meet where Y
 *		carries
 *
 * Each polygon's lights, Z, texture and W lie within 2^14 of each
 * other, W under 2^18 (or about 2^31, the texture and Z under 4, on
 * polychoose's last triangle), which keeps the slopes from integers in
 * idiv's 32 bits on the window, as the game's, and at times Z is flat,
 * and the Z buffer about it, so that the depth test meets equal values.
 *
 * Both sides draw in the same buffers, the assembly first: the screen
 * and the Z buffer with guard bytes about them, the points, the CLUTs.
 * After each call every byte of them is compared, every datum of the
 * library and every site of its code the assembly patches, pointers by
 * what they point into and where, and the 387.
 */

/* a3d.c's control words of the 387 and its CPUs, as cpu.asm finds them */
static const uint16_t cws[] = { 0x037f, 0x027f, 0x0f7f, 0x007f, 0x077f, 0x0b7f };

typedef struct Cpu Cpu;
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
setcpu(const Cpu *c)
{
	memcpy((void*)sym("ProcessorSignature"), &c->sig, 4);
	memcpy((void*)sym("ProcessorFeatureFlags"), &c->flags, 4);
	cpuwords(c->sig, c->flags);
}

enum
{
	Width = 320,	/* the screen */
	Height = 240,
	Maxpitch = 400,
	Guard = 2048,	/* the bytes before and after each buffer */
	Npoints = 32,	/* the points of the list a polygon has */
	Nclut = 2*256*256,	/* the CLUTs: PtrCLUTFog's lines, and the CLUT's types' 256 past them */
	Ntex = 256*256,	/* the texture */
};

/*
 * The buffers, in one block that a case snapshots before the assembly
 * runs, then puts back for ours: the screen, the Z buffer, the points,
 * the CLUTs and the texture, each between guard bytes.
 */
static U8	*arena, *snap, *after;
static U8	jumpimg[5];	/* Fill_PolyFast's first bytes as the image starts, the jump to InitFillPoly_DOS */
static FUNC_FILL_POLY	*jumpours;	/* ours, patch_Fill_PolyFast as it starts */
static size_t	narena;
static U8	*scr;	/* the screen, Height lines of pitch */
static U16	*zbuf;	/* the Z buffer, as the screen */
static Struc_Point	*pts;	/* the polygons' points */
static U8	*clut;	/* PtrCLUTFog's 256 lines */
static U8	*tex;	/* the texture, PtrMap's */
static U32	*tab;	/* lines' offsets apart from TabOffLine, as the screen's */
static U32	pitch;

/* n random bytes, four of each rnd */
static void
rndbytes(void *p, size_t n)
{
	uint8_t *b;
	uint32_t v;
	size_t i;

	b = p;
	v = 0;
	for (i = 0; i < n; i++) {
		if (i%4 == 0)
			v = rnd();
		b[i] = (uint8_t)(v >> 8*(i%4));
	}
}

/* The arena, its buffers placed. */
static void
arenainit(void)
{
	size_t o;

	if (arena != NULL)
		return;
	o = Guard;
	o += Maxpitch*Height + Guard;
	o += 2*Maxpitch*Height + Guard;
	o += Npoints*sizeof(Struc_Point) + Guard;
	o += Nclut + Guard;
	o += Ntex + Guard;
	o += 4*MAX_SCREEN_Y_RES + Guard;
	narena = o;
	arena = malloc(narena);
	snap = malloc(narena);
	after = malloc(narena);
	if (arena == NULL || snap == NULL || after == NULL) {
		fail("out of memory");
		exit(2);
	}
	o = Guard;
	scr = arena + o;
	o += Maxpitch*Height + Guard;
	zbuf = (U16*)(arena + o);
	o += 2*Maxpitch*Height + Guard;
	pts = (Struc_Point*)(arena + o);
	o += Npoints*sizeof(Struc_Point) + Guard;
	clut = arena + o;
	o += Nclut + Guard;
	tex = arena + o;
	o += Ntex + Guard;
	tab = (U32*)(arena + o);
}

/* which buffer of the arena an offset lies in, for messages */
static char*
whose(size_t o)
{
	static char buf[64];
	size_t b;

	b = (U8*)scr - arena;
	if (o >= b && o < b + Maxpitch*Height) {
		snprintf(buf, sizeof buf, "screen byte %zu (line %zu)", o - b, (o - b)/pitch);
		return buf;
	}
	b = (U8*)zbuf - arena;
	if (o >= b && o < b + 2*Maxpitch*Height) {
		snprintf(buf, sizeof buf, "Z buffer byte %zu (line %zu)", o - b, (o - b)/2/pitch);
		return buf;
	}
	b = (U8*)pts - arena;
	if (o >= b && o < b + Npoints*sizeof(Struc_Point)) {
		snprintf(buf, sizeof buf, "point %zu byte %zu", (o - b)/16, (o - b)%16);
		return buf;
	}
	b = clut - arena;
	if (o >= b && o < b + Nclut) {
		snprintf(buf, sizeof buf, "CLUT byte %zu", o - b);
		return buf;
	}
	b = tex - arena;
	if (o >= b && o < b + Ntex) {
		snprintf(buf, sizeof buf, "texture byte %zu", o - b);
		return buf;
	}
	snprintf(buf, sizeof buf, "guard byte %zu", o);
	return buf;
}

/*
 * What a pointer names, as the same on every host: an object of the
 * image's and ours (a buffer, a table) and an offset in it, or a code's
 * index, or else its low 32 bits.
 */
typedef struct Id Id;
struct Id
{
	int32_t	what;	/* a region's index, -2 a code's, -1 neither */
	uint32_t	off;	/* the offset, the code's index, or the bits */
};

typedef struct Region Region;
struct Region
{
	char	*name;
	uintptr_t	img;	/* the image's */
	const void	*c;	/* ours */
	uint32_t	n;	/* its bytes in the image */
	uint32_t	nc;	/* ours */
};

typedef struct Code Code;
struct Code
{
	char	*name;
	int32_t	off;	/* from the image's symbol */
	VOID_FUNC	*c;
	uint32_t	a;	/* the image's address */
};

static Region	regions[32];
static int	nregions;
static Code	codes[256];
static int	ncodes;
static int	perspcode;	/* the perspective's routines, Choose_Init's first, in polytexz.asm's order */
static int	perspfogcode;	/* polytzf.asm's, in its order */

static void
region(char *name, uintptr_t img, const void *c, uint32_t n, uint32_t nc)
{
	Region *r;

	r = &regions[nregions++];
	r->name = name;
	r->img = img;
	r->c = c;
	r->n = n;
	r->nc = nc;
}

static void
code(char *name, int32_t off, VOID_FUNC *c)
{
	codes[ncodes].name = name;
	codes[ncodes].off = off;
	codes[ncodes].c = c;
	codes[ncodes].a = (uint32_t)(sym(name) + off);
	ncodes++;
}

/* the 4 bytes at an address of the image, or ours */
static uint32_t
get32(uintptr_t a)
{
	uint32_t v;

	memcpy(&v, (void*)a, sizeof v);
	return v;
}

static void
put32(uintptr_t a, uint32_t v)
{
	memcpy((void*)a, &v, sizeof v);
}

static Id
imgptr(uint32_t v)
{
	Id id;
	int i;

	for (i = 0; i < nregions; i++)
		if (v - (uint32_t)regions[i].img < regions[i].n) {
			id.what = i;
			id.off = v - (uint32_t)regions[i].img;
			return id;
		}
	id.what = -1;
	id.off = v;
	return id;
}

static Id
ourptr(const void *p)
{
	Id id;
	int i;

	for (i = 0; i < nregions; i++)
		if ((uintptr_t)p - (uintptr_t)regions[i].c < regions[i].nc) {
			id.what = i;
			id.off = (uint32_t)((uintptr_t)p - (uintptr_t)regions[i].c);
			return id;
		}
	id.what = -1;
	id.off = (uint32_t)(uintptr_t)p;
	return id;
}

static Id
imgcode(uint32_t v)
{
	Id id;
	int i;

	id.what = -2;
	for (i = 0; i < ncodes; i++)
		if (v == codes[i].a) {
			id.off = i;
			return id;
		}
	id.what = -1;
	id.off = v;
	return id;
}

static Id
ourcode(VOID_FUNC *f)
{
	Id id;
	int i;

	id.what = -2;
	for (i = 0; i < ncodes; i++)
		if (f == codes[i].c) {
			id.off = i;
			return id;
		}
	id.what = -1;
	id.off = 0;
	return id;
}

/* how a datum or a site compares */
enum
{
	Raw,	/* its bytes */
	Ptr,	/* a pointer of ours, a long of the image's */
	Fn,	/* a pointer to a function */
	Jump,	/* Fill_PolyFast's first bytes: the jump to InitFillPoly_DOS, or its code */
	Color,	/* Fill_Color: a pointer for the CLUT's types, colorptr says, its bytes otherwise */
};

static int	colorptr;	/* whether Fill_Color holds a pointer */
static S32	curmode;	/* the mode of Switch_Fillers both sides are in */

typedef struct Var Var;

/* a datum of the library, or a site of its code: the image's at a symbol plus an offset, and ours */
struct Var
{
	char	*name;
	int32_t	off;
	int	n;	/* its bytes in the image */
	void	*c;
	int	nc;	/* ours */
	int	kind;
	char	*what;	/* ours's name, for messages */
	uintptr_t	a;	/* the image's address, found once */
};

#define V(sym, off, n, var, kind)	{ sym, off, n, &var, sizeof (var), kind, #var, 0 }
#define A(sym, off, n, var, kind)	{ sym, off, n, var, sizeof (var), kind, #var, 0 }

/* poly.asm's data the library writes, in its order, and the svga data it reads */
static Var vars[] = {
	V("Fill_Poly", 0, 4, Fill_Poly, Fn),
	V("PtrZBuffer", 0, 4, PtrZBuffer, Ptr),
	V("ScreenPitch", 0, 4, ScreenPitch, Raw),
	V("PTR_TabOffLine", 0, 4, PTR_TabOffLine, Ptr),
	V("PtrCLUTGouraud", 0, 4, PtrCLUTGouraud, Ptr),
	V("PtrCLUTFog", 0, 4, PtrCLUTFog, Ptr),
	V("PtrTruePal", 0, 4, PtrTruePal, Ptr),
	V("RepMask", 0, 4, RepMask, Raw),
	V("PtrMap", 0, 4, PtrMap, Ptr),
	V("Fill_Z_Fog_Near", 0, 4, Fill_Z_Fog_Near, Raw),
	V("Fill_Z_Fog_Far", 0, 4, Fill_Z_Fog_Far, Raw),
	V("Fill_ZBuffer_Factor", 0, 4, Fill_ZBuffer_Factor, Raw),
	V("Fill_Fog_Factor", 0, 4, Fill_Fog_Factor, Raw),
	V("Fill_ScaledFogNear", 0, 4, Fill_ScaledFogNear, Raw),
	V("IsPolygonHidden", 0, 4, IsPolygonHidden, Raw),
	V("IsPolygonHidden", 4, 4, F_65536, Raw),
	V("F_256", 0, 4, F_256, Raw),
	V("F_1", 0, 4, F_1, Raw),
	V("F_1", 4, 4, FInv_65536, Raw),
	V("F_1", 8, 4, FInv_256, Raw),
	V("F_1", 12, 4, FInv_2, Raw),
	V("Fill_Restart", 0, 4, Fill_Restart, Fn),
	V("Fill_Filler", 0, 4, Fill_Filler, Fn),
	V("Fill_Patch", 0, 4, Fill_Patch, Raw),
	V("Fill_Color", 0, 4, Fill_Color, Color),
	V("Fill_Trame_Parity", 0, 4, Fill_Trame_Parity, Raw),
	V("Fill_Trame_Parity", 4, 4, Fill_Type, Raw),
	V("Fill_FirstPoint", 0, 4, Fill_FirstPoint, Ptr),
	V("Fill_LastPoint", 0, 4, Fill_LastPoint, Ptr),
	V("Fill_LeftPoint", 0, 4, Fill_LeftPoint, Ptr),
	V("Fill_RightPoint", 0, 4, Fill_RightPoint, Ptr),
	V("Fill_LeftSlope", 0, 4, Fill_LeftSlope, Raw),
	V("Fill_RightSlope", 0, 4, Fill_RightSlope, Raw),
	V("Fill_Gouraud_LeftSlope", 0, 4, Fill_Gouraud_LeftSlope, Raw),
	V("Fill_Gouraud_XSlope", 0, 4, Fill_Gouraud_XSlope, Raw),
	V("Fill_CurGouraudMin", 0, 4, Fill_CurGouraudMin, Raw),
	V("Fill_MapU_LeftSlope", 0, 4, Fill_MapU_LeftSlope, Raw),
	V("Fill_MapU_XSlope", 0, 4, Fill_MapU_XSlope, Raw),
	V("Fill_CurMapUMin", 0, 4, Fill_CurMapUMin, Raw),
	V("Fill_MapV_LeftSlope", 0, 4, Fill_MapV_LeftSlope, Raw),
	V("Fill_MapV_XSlope", 0, 4, Fill_MapV_XSlope, Raw),
	V("Fill_CurMapVMin", 0, 4, Fill_CurMapVMin, Raw),
	V("Fill_W_LeftSlope", 0, 4, Fill_W_LeftSlope, Raw),
	V("Fill_W_XSlope", 0, 4, Fill_W_XSlope, Raw),
	V("Fill_CurWMin", 0, 4, Fill_CurWMin, Raw),
	V("Fill_ZBuf_LeftSlope", 0, 4, Fill_ZBuf_LeftSlope, Raw),
	V("Fill_ZBuf_XSlope", 0, 4, Fill_ZBuf_XSlope, Raw),
	V("Fill_CurZBufMin", 0, 4, Fill_CurZBufMin, Raw),
	V("Fill_CurZBuf", 0, 4, Fill_CurZBuf, Raw),
	V("Fill_CurY", 0, 4, Fill_CurY, Raw),
	V("Fill_CurXMin", 0, 4, Fill_CurXMin, Raw),
	V("Fill_CurXMax", 0, 4, Fill_CurXMax, Raw),
	V("Fill_CurOffLine", 0, 4, Fill_CurOffLine, Ptr),
	V("Fill_Cur_W", 0, 4, Fill_Cur_W, Raw),
	V("Fill_Next_W", 0, 4, Fill_Next_W, Raw),
	V("Fill_Cur_MapU", 0, 4, Fill_Cur_MapU, Raw),
	V("Fill_Next_MapU", 0, 4, Fill_Next_MapU, Raw),
	V("Fill_Cur_MapV", 0, 4, Fill_Cur_MapV, Raw),
	V("Fill_Next_MapV", 0, 4, Fill_Next_MapV, Raw),
	V("Fill_Cur_MapUOverW", 0, 4, Fill_Cur_MapUOverW, Raw),
	V("Fill_Next_MapUOverW", 0, 4, Fill_Next_MapUOverW, Raw),
	V("Fill_Cur_MapVOverW", 0, 4, Fill_Cur_MapVOverW, Raw),
	V("Fill_Next_MapVOverW", 0, 4, Fill_Next_MapVOverW, Raw),
	V("Fill_ReadFlag", 0, 4, Fill_ReadFlag, Raw),
	V("Fill_ClipFlag", 0, 4, Fill_ClipFlag, Raw),
	V("Fill_Flag_Fog", 0, 1, Fill_Flag_Fog, Raw),
	V("Fill_Flag_ZBuffer", 0, 1, Fill_Flag_ZBuffer, Raw),
	V("Fill_Flag_NZW", 0, 1, Fill_Flag_NZW, Raw),
	V("Fill_UseFPU", 0, 1, Fill_UseFPU, Raw),
	A("Fill_Logical_Palette", 0, 256, Fill_Logical_Palette, Raw),
	A("Fill_Logical_Palette", 0x110, 256, List_Clip_XMin, Raw),
	A("Fill_Logical_Palette", 0x210, 256, List_Clip_XMax, Raw),
	A("Fill_Logical_Palette", 0x310, 256, List_Clip_YMin, Raw),
	A("Fill_Logical_Palette", 0x410, 256, List_Clip_YMax, Raw),
	V("Fill_Logical_Palette", 0x510, 4, YB_YA, Raw),
	V("Fill_Logical_Palette", 0x514, 4, YC_YA, Raw),
	V("Fill_Logical_Palette", 0x518, 4, Denom, Raw),
	V("Fill_Logical_Palette", 0x51c, 4, Clip_Num, Raw),
	V("Status_Int", 0, 2, Status_Int, Raw),
	V("Status_Float", 0, 2, Status_Float, Raw),
	V("Fill_Init_Perspective", -0x10, 4, Precalc_Inc, Raw),
	V("Fill_Init_Perspective", 0, 4, Fill_Init_Perspective, Fn),
	V("Fill_Loop_Perspective", 0, 4, Fill_Loop_Perspective, Fn),
	V("Fill_Loop_Perspective", 0xc, 4, Cur_Gouraud, Raw),
	V("Fill_Loop_Perspective", 0x1c, 4, Fill_Cur_ZBufOverW, Raw),
	V("Fill_Loop_Perspective", 0x20, 4, Fill_Next_ZBufOverW, Raw),
	V("Fill_Loop_Perspective", 0x24, 4, Fill_Next_ZBuf, Raw),
	V("Fill_Loop_Perspective", 0x28, 4, Fill_Init_PerspectiveFog, Fn),
	V("Fill_Loop_Perspective", 0x2c, 4, Fill_Loop_PerspectiveFog, Fn),
	V("Log", 0, 4, Log, Ptr),
	{ "TabOffLine", 0, 4*MAX_SCREEN_Y_RES, TabOffLine, 4*MAX_SCREEN_Y_RES, Raw, "TabOffLine", 0 },
	V("ClipXMin", 0, 4, ClipXMin, Raw),
	V("ClipYMin", 0, 4, ClipYMin, Raw),
	V("ClipXMax", 0, 4, ClipXMax, Raw),
	V("ClipYMax", 0, 4, ClipYMax, Raw),
};

/* the sites the assembly patches local to each module: polyflat.asm's */
extern U16	*patch_Filler_FlatZBuf_PtrZBuffer, *patch_Filler_FlatZBuf_PtrZBuffer1;
extern U8	*patch_Filler_FlatZBuf_PtrLog;
extern U16	*patch_Filler_TransparentZBuf_PtrZBuffer, *patch_Filler_TransparentZBuf_PtrZBuffer1;
extern U8	*patch_Filler_TransparentZBuf_PtrLog, *patch_Filler_TransparentZBuf_PtrLog1;
extern U16	*patch_Filler_TrameZBuf_PtrZBuffer, *patch_Filler_TrameZBuf_PtrZBuffer1;
extern U16	*patch_Filler_TrameZBuf_PtrZBuffer2, *patch_Filler_TrameZBuf_PtrZBuffer3;
extern U8	*patch_Filler_TrameZBuf_PtrLog, *patch_Filler_TrameZBuf_PtrLog2;
extern U16	*patch_Filler_FlatNZW_PtrZBuffer;
extern U8	*patch_Filler_FlatNZW_PtrLog;
extern U16	*patch_Filler_TransparentNZW_PtrZBuffer;
extern U8	*patch_Filler_TransparentNZW_PtrLog, *patch_Filler_TransparentNZW_PtrLog1;
extern U16	*patch_Filler_TrameNZW_PtrZBuffer, *patch_Filler_TrameNZW_PtrZBuffer2;
extern U8	*patch_Filler_TrameNZW_PtrLog, *patch_Filler_TrameNZW_PtrLog2;
extern U16	*patch_Filler_FlagZBuffer_PtrZBuffer;

/* polygour.asm's */
extern U32	patch_Filler_GouraudZBuf_DecGour, patch_Filler_GouraudZBuf_DecZBuf;
extern U32	patch_Filler_GouraudZBuf_IntZBuf;
extern U16	*patch_Filler_GouraudZBuf_PtrZBuffer, *patch_Filler_GouraudZBuf_PtrZBuffer1;
extern U8	*patch_Filler_GouraudZBuf_PtrLog;
extern U32	patch_Filler_DitherZBuf_AddGour, patch_Filler_DitherZBuf_AddGour1;
extern U32	patch_Filler_DitherZBuf_AddGour2, patch_Filler_DitherZBuf_AddGour3;
extern U32	patch_Filler_DitherZBuf_IntZBuf, patch_Filler_DitherZBuf_IntZBuf1;
extern U32	patch_Filler_DitherZBuf_IntZBuf2, patch_Filler_DitherZBuf_IntZBuf3;
extern U32	patch_Filler_DitherZBuf_DecZBuf, patch_Filler_DitherZBuf_DecZBuf1;
extern U32	patch_Filler_DitherZBuf_DecZBuf2, patch_Filler_DitherZBuf_DecZBuf3;
extern U16	*patch_Filler_DitherZBuf_PtrZBuffer, *patch_Filler_DitherZBuf_PtrZBuffer1;
extern U16	*patch_Filler_DitherZBuf_PtrZBuffer2, *patch_Filler_DitherZBuf_PtrZBuffer3;
extern U16	*patch_Filler_DitherZBuf_PtrZBuffer4, *patch_Filler_DitherZBuf_PtrZBuffer5;
extern U16	*patch_Filler_DitherZBuf_PtrZBuffer_1, *patch_Filler_DitherZBuf_PtrZBuffer1_1;
extern U16	*patch_Filler_DitherZBuf_PtrZBuffer2_1, *patch_Filler_DitherZBuf_PtrZBuffer3_1;
extern U8	*patch_Filler_DitherZBuf_PtrLog, *patch_Filler_DitherZBuf_PtrLog2;
extern U8	*patch_Filler_DitherZBuf_PtrLog4, *patch_Filler_DitherZBuf_PtrLog_1;
extern U8	*patch_Filler_DitherZBuf_PtrLog2_1;
extern U16	*patch_Filler_GouraudTableZBuf_PtrZBuffer, *patch_Filler_GouraudTableZBuf_PtrZBuffer1;
extern U8	*patch_Filler_GouraudTableZBuf_PtrLog;
extern U32	patch_Filler_GouraudTableZBuf_AddGour, patch_Filler_GouraudTableZBuf_IntZBuf;
extern U32	patch_Filler_GouraudTableZBuf_DecZBuf;
extern U16	*patch_Filler_DitherTableZBuf_PtrZBuffer, *patch_Filler_DitherTableZBuf_PtrZBuffer1;
extern U16	*patch_Filler_DitherTableZBuf_PtrZBuffer2, *patch_Filler_DitherTableZBuf_PtrZBuffer3;
extern U16	*patch_Filler_DitherTableZBuf_PtrZBuffer4, *patch_Filler_DitherTableZBuf_PtrZBuffer5;
extern U16	*patch_Filler_DitherTableZBuf_PtrZBuffer_1, *patch_Filler_DitherTableZBuf_PtrZBuffer1_1;
extern U16	*patch_Filler_DitherTableZBuf_PtrZBuffer2_1;
extern U16	*patch_Filler_DitherTableZBuf_PtrZBuffer3_1;
extern U8	*patch_Filler_DitherTableZBuf_PtrLog, *patch_Filler_DitherTableZBuf_PtrLog2;
extern U8	*patch_Filler_DitherTableZBuf_PtrLog4, *patch_Filler_DitherTableZBuf_PtrLog_1;
extern U8	*patch_Filler_DitherTableZBuf_PtrLog2_1, *patch_Filler_DitherTableZBuf_PtrColor;
extern U8	*patch_Filler_DitherTableZBuf_PtrColor1, *patch_Filler_DitherTableZBuf_PtrColor2;
extern U8	*patch_Filler_DitherTableZBuf_PtrColor3, *patch_Filler_DitherTableZBuf_PtrColor4;
extern U32	patch_Filler_DitherTableZBuf_AddGour, patch_Filler_DitherTableZBuf_AddGour1;
extern U32	patch_Filler_DitherTableZBuf_AddGour2, patch_Filler_DitherTableZBuf_AddGour3;
extern U32	patch_Filler_DitherTableZBuf_IntZBuf, patch_Filler_DitherTableZBuf_IntZBuf1;
extern U32	patch_Filler_DitherTableZBuf_IntZBuf2, patch_Filler_DitherTableZBuf_IntZBuf3;
extern U32	patch_Filler_DitherTableZBuf_DecZBuf, patch_Filler_DitherTableZBuf_DecZBuf1;
extern U32	patch_Filler_DitherTableZBuf_DecZBuf2, patch_Filler_DitherTableZBuf_DecZBuf3;
extern U16	*patch_Filler_GouraudFogZBuf_PtrZBuffer, *patch_Filler_GouraudFogZBuf_PtrZBuffer1;
extern U8	*patch_Filler_GouraudFogZBuf_PtrLog;
extern U8	patch_Filler_GouraudFogZBuf_IntGour;
extern U32	patch_Filler_GouraudFogZBuf_DecGour, patch_Filler_GouraudFogZBuf_IntZBuf;
extern U32	patch_Filler_GouraudFogZBuf_DecZBuf;
extern U32	patch_Filler_DitherFogZBuf_DecZBuf_AddGour, patch_Filler_DitherFogZBuf_DecZBuf_AddGour1;
extern U32	patch_Filler_DitherFogZBuf_DecZBuf_AddGour2;
extern U32	patch_Filler_DitherFogZBuf_DecZBuf_AddGour3, patch_Filler_DitherFogZBuf_IntZBuf;
extern U32	patch_Filler_DitherFogZBuf_IntZBuf1, patch_Filler_DitherFogZBuf_IntZBuf2;
extern U32	patch_Filler_DitherFogZBuf_IntZBuf3;
extern U8	*patch_Filler_DitherFogZBuf_PtrLog, *patch_Filler_DitherFogZBuf_PtrLog2;
extern U8	*patch_Filler_DitherFogZBuf_PtrLog4, *patch_Filler_DitherFogZBuf_PtrLog_1;
extern U8	*patch_Filler_DitherFogZBuf_PtrLog2_1;
extern U32	patch_Filler_GouraudNZW_DecGour, patch_Filler_GouraudNZW_DecZBuf;
extern U32	patch_Filler_GouraudNZW_IntZBuf;
extern U16	*patch_Filler_GouraudNZW_PtrZBuffer;
extern U8	*patch_Filler_GouraudNZW_PtrLog;
extern U32	patch_Filler_DitherNZW_AddGour, patch_Filler_DitherNZW_AddGour1;
extern U32	patch_Filler_DitherNZW_AddGour2, patch_Filler_DitherNZW_AddGour3;
extern U32	patch_Filler_DitherNZW_IntZBuf, patch_Filler_DitherNZW_IntZBuf1;
extern U32	patch_Filler_DitherNZW_IntZBuf2, patch_Filler_DitherNZW_IntZBuf3;
extern U32	patch_Filler_DitherNZW_DecZBuf, patch_Filler_DitherNZW_DecZBuf1;
extern U32	patch_Filler_DitherNZW_DecZBuf2, patch_Filler_DitherNZW_DecZBuf3;
extern U16	*patch_Filler_DitherNZW_PtrZBuffer, *patch_Filler_DitherNZW_PtrZBuffer1;
extern U16	*patch_Filler_DitherNZW_PtrZBuffer2, *patch_Filler_DitherNZW_PtrZBuffer3;
extern U16	*patch_Filler_DitherNZW_PtrZBuffer4;
extern U8	*patch_Filler_DitherNZW_PtrLog, *patch_Filler_DitherNZW_PtrLog2;
extern U8	*patch_Filler_DitherNZW_PtrLog4, *patch_Filler_DitherNZW_PtrLog_1;
extern U8	*patch_Filler_DitherNZW_PtrLog2_1;
extern U16	*patch_Filler_GouraudTableNZW_PtrZBuffer;
extern U8	*patch_Filler_GouraudTableNZW_PtrLog;
extern U32	patch_Filler_GouraudTableNZW_AddGour, patch_Filler_GouraudTableNZW_IntZBuf;
extern U32	patch_Filler_GouraudTableNZW_DecZBuf;
extern U16	*patch_Filler_DitherTableNZW_PtrZBuffer, *patch_Filler_DitherTableNZW_PtrZBuffer1;
extern U16	*patch_Filler_DitherTableNZW_PtrZBuffer2, *patch_Filler_DitherTableNZW_PtrZBuffer3;
extern U16	*patch_Filler_DitherTableNZW_PtrZBuffer4;
extern U8	*patch_Filler_DitherTableNZW_PtrLog, *patch_Filler_DitherTableNZW_PtrLog2;
extern U8	*patch_Filler_DitherTableNZW_PtrLog4, *patch_Filler_DitherTableNZW_PtrLog_1;
extern U8	*patch_Filler_DitherTableNZW_PtrLog2_1, *patch_Filler_DitherTableNZW_PtrColor;
extern U8	*patch_Filler_DitherTableNZW_PtrColor1, *patch_Filler_DitherTableNZW_PtrColor2;
extern U8	*patch_Filler_DitherTableNZW_PtrColor3, *patch_Filler_DitherTableNZW_PtrColor4;
extern U32	patch_Filler_DitherTableNZW_AddGour, patch_Filler_DitherTableNZW_AddGour1;
extern U32	patch_Filler_DitherTableNZW_AddGour2, patch_Filler_DitherTableNZW_AddGour3;
extern U32	patch_Filler_DitherTableNZW_IntZBuf, patch_Filler_DitherTableNZW_IntZBuf1;
extern U32	patch_Filler_DitherTableNZW_IntZBuf2, patch_Filler_DitherTableNZW_IntZBuf3;
extern U32	patch_Filler_DitherTableNZW_DecZBuf, patch_Filler_DitherTableNZW_DecZBuf1;
extern U32	patch_Filler_DitherTableNZW_DecZBuf2, patch_Filler_DitherTableNZW_DecZBuf3;
extern U16	*patch_Filler_GouraudFogNZW_PtrZBuffer;
extern U8	*patch_Filler_GouraudFogNZW_PtrLog;
extern U8	patch_Filler_GouraudFogNZW_IntGour;
extern U32	patch_Filler_GouraudFogNZW_DecGour, patch_Filler_GouraudFogNZW_IntZBuf;
extern U32	patch_Filler_GouraudFogNZW_DecZBuf;
extern U32	patch_Filler_DitherFogNZW_DecZBuf_AddGour, patch_Filler_DitherFogNZW_DecZBuf_AddGour1;
extern U32	patch_Filler_DitherFogNZW_DecZBuf_AddGour2, patch_Filler_DitherFogNZW_DecZBuf_AddGour3;
extern U32	patch_Filler_DitherFogNZW_IntZBuf, patch_Filler_DitherFogNZW_IntZBuf1;
extern U32	patch_Filler_DitherFogNZW_IntZBuf2, patch_Filler_DitherFogNZW_IntZBuf3;
extern U8	*patch_Filler_DitherFogNZW_PtrLog, *patch_Filler_DitherFogNZW_PtrLog2;
extern U8	*patch_Filler_DitherFogNZW_PtrLog4, *patch_Filler_DitherFogNZW_PtrLog_1;
extern U8	*patch_Filler_DitherFogNZW_PtrLog2_1;

/* polytext.asm's */
extern U32	patch_Filler_Texture_DecMapU, patch_Filler_Texture_DecMapV;
extern U32	patch_Filler_Texture_RepMask;
extern U32	patch_Filler_TextureChromaKey_DecMapU, patch_Filler_TextureChromaKey_DecMapV;
extern U32	patch_Filler_TextureChromaKey_RepMask;
extern U8	*patch_Filler_TextureFlat_PtrCLUT, *patch_Filler_TextureFlat_PtrMap;
extern U32	patch_Filler_TextureFlat_DecMapU, patch_Filler_TextureFlat_DecMapV;
extern U32	patch_Filler_TextureFlat_RepMask;
extern U8	*patch_Filler_TextureFlatChromaKey_PtrCLUT, *patch_Filler_TextureFlatChromaKey_PtrMap;
extern U32	patch_Filler_TextureFlatChromaKey_DecMapU, patch_Filler_TextureFlatChromaKey_DecMapV;
extern U32	patch_Filler_TextureFlatChromaKey_RepMask;
extern U8	*patch_Filler_TextureFog_PtrMap;
extern U32	patch_Filler_TextureFog_DecMapU, patch_Filler_TextureFog_DecMapV;
extern U32	patch_Filler_TextureFog_RepMask;
extern U8	*patch_Filler_TextureChromaKeyFog_PtrMap;
extern U32	patch_Filler_TextureChromaKeyFog_DecMapU, patch_Filler_TextureChromaKeyFog_DecMapV;
extern U32	patch_Filler_TextureChromaKeyFog_RepMask;
extern U8	*patch_Filler_TextureZBuf_PtrMap, *patch_Filler_TextureZBuf_PtrLog;
extern U32	patch_Filler_TextureZBuf_DecMapU, patch_Filler_TextureZBuf_DecMapV;
extern U32	patch_Filler_TextureZBuf_RepMask, patch_Filler_TextureZBuf_DecZBuf;
extern U32	patch_Filler_TextureZBuf_IntZBuf;
extern U8	patch_Filler_TextureZBuf_IntMapU;
extern U16	*patch_Filler_TextureZBuf_PtrZBuffer, *patch_Filler_TextureZBuf_PtrZBuffer1;
extern U8	*patch_Filler_TextureChromaKeyZBuf_PtrMap, *patch_Filler_TextureChromaKeyZBuf_PtrLog;
extern U32	patch_Filler_TextureChromaKeyZBuf_DecMapU, patch_Filler_TextureChromaKeyZBuf_DecMapV;
extern U32	patch_Filler_TextureChromaKeyZBuf_RepMask, patch_Filler_TextureChromaKeyZBuf_DecZBuf;
extern U32	patch_Filler_TextureChromaKeyZBuf_IntZBuf;
extern U8	patch_Filler_TextureChromaKeyZBuf_IntMapU;
extern U16	*patch_Filler_TextureChromaKeyZBuf_PtrZBuffer;
extern U16	*patch_Filler_TextureChromaKeyZBuf_PtrZBuffer1;
extern U8	*patch_Filler_TextureFlatZBuf_PtrCLUT, *patch_Filler_TextureFlatZBuf_PtrMap;
extern U8	*patch_Filler_TextureFlatZBuf_PtrLog;
extern U32	patch_Filler_TextureFlatZBuf_DecMapV, patch_Filler_TextureFlatZBuf_RepMask;
extern U32	patch_Filler_TextureFlatZBuf_DecZBuf, patch_Filler_TextureFlatZBuf_DecMapUIntZBuf;
extern U8	patch_Filler_TextureFlatZBuf_IntMapU, patch_Filler_TextureFlatZBuf_IntMapV;
extern U16	*patch_Filler_TextureFlatZBuf_PtrZBuffer, *patch_Filler_TextureFlatZBuf_PtrZBuffer1;
extern U8	*patch_Filler_TextureFlatChromaKeyZBuf_PtrCLUT;
extern U8	*patch_Filler_TextureFlatChromaKeyZBuf_PtrMap;
extern U8	*patch_Filler_TextureFlatChromaKeyZBuf_PtrLog;
extern U32	patch_Filler_TextureFlatChromaKeyZBuf_DecMapV;
extern U32	patch_Filler_TextureFlatChromaKeyZBuf_RepMask;
extern U32	patch_Filler_TextureFlatChromaKeyZBuf_DecZBuf;
extern U32	patch_Filler_TextureFlatChromaKeyZBuf_DecMapUIntZBuf;
extern U8	patch_Filler_TextureFlatChromaKeyZBuf_IntMapU;
extern U8	patch_Filler_TextureFlatChromaKeyZBuf_IntMapV;
extern U16	*patch_Filler_TextureFlatChromaKeyZBuf_PtrZBuffer;
extern U16	*patch_Filler_TextureFlatChromaKeyZBuf_PtrZBuffer1;
extern U8	*patch_Filler_TextureFogZBuf_PtrMap, *patch_Filler_TextureFogZBuf_PtrLog;
extern U32	patch_Filler_TextureFogZBuf_DecMapV, patch_Filler_TextureFogZBuf_RepMask;
extern U32	patch_Filler_TextureFogZBuf_DecZBuf, patch_Filler_TextureFogZBuf_DecMapUIntZBuf;
extern U8	patch_Filler_TextureFogZBuf_IntMapU, patch_Filler_TextureFogZBuf_IntMapV;
extern U16	*patch_Filler_TextureFogZBuf_PtrZBuffer, *patch_Filler_TextureFogZBuf_PtrZBuffer1;
extern U8	*patch_Filler_TextureChromaKeyFogZBuf_PtrMap;
extern U8	*patch_Filler_TextureChromaKeyFogZBuf_PtrLog;
extern U32	patch_Filler_TextureChromaKeyFogZBuf_DecMapV;
extern U32	patch_Filler_TextureChromaKeyFogZBuf_RepMask;
extern U32	patch_Filler_TextureChromaKeyFogZBuf_DecZBuf;
extern U32	patch_Filler_TextureChromaKeyFogZBuf_DecMapUIntZBuf;
extern U8	patch_Filler_TextureChromaKeyFogZBuf_IntMapU;
extern U8	patch_Filler_TextureChromaKeyFogZBuf_IntMapV;
extern U16	*patch_Filler_TextureChromaKeyFogZBuf_PtrZBuffer;
extern U16	*patch_Filler_TextureChromaKeyFogZBuf_PtrZBuffer1;
extern U8	*patch_Filler_TextureNZW_PtrMap, *patch_Filler_TextureNZW_PtrLog;
extern U32	patch_Filler_TextureNZW_DecMapU, patch_Filler_TextureNZW_DecMapV;
extern U32	patch_Filler_TextureNZW_RepMask, patch_Filler_TextureNZW_DecZBuf;
extern U32	patch_Filler_TextureNZW_IntZBuf;
extern U8	patch_Filler_TextureNZW_IntMapU;
extern U16	*patch_Filler_TextureNZW_PtrZBuffer;
extern U8	*patch_Filler_TextureChromaKeyNZW_PtrMap, *patch_Filler_TextureChromaKeyNZW_PtrLog;
extern U32	patch_Filler_TextureChromaKeyNZW_DecMapU, patch_Filler_TextureChromaKeyNZW_DecMapV;
extern U32	patch_Filler_TextureChromaKeyNZW_RepMask, patch_Filler_TextureChromaKeyNZW_DecZBuf;
extern U32	patch_Filler_TextureChromaKeyNZW_IntZBuf;
extern U8	patch_Filler_TextureChromaKeyNZW_IntMapU;
extern U16	*patch_Filler_TextureChromaKeyNZW_PtrZBuffer;
extern U8	*patch_Filler_TextureFlatNZW_PtrCLUT, *patch_Filler_TextureFlatNZW_PtrMap;
extern U8	*patch_Filler_TextureFlatNZW_PtrLog;
extern U32	patch_Filler_TextureFlatNZW_DecMapV, patch_Filler_TextureFlatNZW_RepMask;
extern U32	patch_Filler_TextureFlatNZW_DecZBuf, patch_Filler_TextureFlatNZW_DecMapUIntZBuf;
extern U8	patch_Filler_TextureFlatNZW_IntMapU, patch_Filler_TextureFlatNZW_IntMapV;
extern U16	*patch_Filler_TextureFlatNZW_PtrZBuffer;
extern U8	*patch_Filler_TextureFlatChromaKeyNZW_PtrCLUT;
extern U8	*patch_Filler_TextureFlatChromaKeyNZW_PtrMap;
extern U8	*patch_Filler_TextureFlatChromaKeyNZW_PtrLog;
extern U32	patch_Filler_TextureFlatChromaKeyNZW_DecMapV;
extern U32	patch_Filler_TextureFlatChromaKeyNZW_RepMask;
extern U32	patch_Filler_TextureFlatChromaKeyNZW_DecZBuf;
extern U32	patch_Filler_TextureFlatChromaKeyNZW_DecMapUIntZBuf;
extern U8	patch_Filler_TextureFlatChromaKeyNZW_IntMapU;
extern U8	patch_Filler_TextureFlatChromaKeyNZW_IntMapV;
extern U16	*patch_Filler_TextureFlatChromaKeyNZW_PtrZBuffer;
extern U8	*patch_Filler_TextureFogNZW_PtrMap, *patch_Filler_TextureFogNZW_PtrLog;
extern U32	patch_Filler_TextureFogNZW_DecMapV, patch_Filler_TextureFogNZW_RepMask;
extern U32	patch_Filler_TextureFogNZW_DecZBuf, patch_Filler_TextureFogNZW_DecMapUIntZBuf;
extern U8	patch_Filler_TextureFogNZW_IntMapU, patch_Filler_TextureFogNZW_IntMapV;
extern U16	*patch_Filler_TextureFogNZW_PtrZBuffer;
extern U8	*patch_Filler_TextureChromaKeyFogNZW_PtrMap, *patch_Filler_TextureChromaKeyFogNZW_PtrLog;
extern U32	patch_Filler_TextureChromaKeyFogNZW_DecMapV;
extern U32	patch_Filler_TextureChromaKeyFogNZW_RepMask;
extern U32	patch_Filler_TextureChromaKeyFogNZW_DecZBuf;
extern U32	patch_Filler_TextureChromaKeyFogNZW_DecMapUIntZBuf;
extern U8	patch_Filler_TextureChromaKeyFogNZW_IntMapU, patch_Filler_TextureChromaKeyFogNZW_IntMapV;
extern U16	*patch_Filler_TextureChromaKeyFogNZW_PtrZBuffer;

/* polytexz.asm's */
extern U8	*patch_Filler_TextureZFlat_PtrCLUT;
extern U32	patch_Filler_TextureZFlat_RepMask;
extern U8	*patch_Filler_TextureZFlatChromaKey_PtrCLUT;
extern U32	patch_Filler_TextureZFlatChromaKey_RepMask, patch_Filler_TextureZFlatChromaKey_RepMask1;
extern U32	patch_Filler_TextureZFog_RepMask;
extern U32	patch_Filler_TextureZChromaKeyFog_RepMask;
extern U16	*patch_Filler_TextureZZBuf_PtrZBuffer, *patch_Filler_TextureZZBuf_PtrZBuffer1;
extern U8	*patch_Filler_TextureZZBuf_PtrLog, *patch_Filler_TextureZZBuf_PtrMap;
extern U32	patch_Filler_TextureZZBuf_IntZBuf, patch_Filler_TextureZZBuf_DecZBuf;
extern U32	patch_Filler_TextureZZBuf_RepMask;
extern U16	*patch_Filler_TextureZChromaKeyZBuf_PtrZBuffer;
extern U16	*patch_Filler_TextureZChromaKeyZBuf_PtrZBuffer1;
extern U8	*patch_Filler_TextureZChromaKeyZBuf_PtrLog, *patch_Filler_TextureZChromaKeyZBuf_PtrMap;
extern U32	patch_Filler_TextureZChromaKeyZBuf_IntZBuf, patch_Filler_TextureZChromaKeyZBuf_DecZBuf;
extern U32	patch_Filler_TextureZChromaKeyZBuf_RepMask;
extern U16	*patch_Filler_TextureZFlatZBuf_PtrZBuffer, *patch_Filler_TextureZFlatZBuf_PtrZBuffer1;
extern U16	*patch_Filler_TextureZFlatZBuf_PtrZBuffer2;
extern U8	*patch_Filler_TextureZFlatZBuf_PtrLog, *patch_Filler_TextureZFlatZBuf_PtrMap;
extern U8	*patch_Filler_TextureZFlatZBuf_PtrCLUT;
extern U32	patch_Filler_TextureZFlatZBuf_IntZBuf, patch_Filler_TextureZFlatZBuf_IntZBuf2;
extern U32	patch_Filler_TextureZFlatZBuf_DecZBuf, patch_Filler_TextureZFlatZBuf_DecZBuf2;
extern U32	patch_Filler_TextureZFlatZBuf_RepMask, patch_Filler_TextureZFlatZBuf_RepMask2;
extern U16	*patch_Filler_TextureZFlatChromaKeyZBuf_PtrZBuffer;
extern U16	*patch_Filler_TextureZFlatChromaKeyZBuf_PtrZBuffer1;
extern U8	*patch_Filler_TextureZFlatChromaKeyZBuf_PtrLog;
extern U8	*patch_Filler_TextureZFlatChromaKeyZBuf_PtrMap;
extern U8	*patch_Filler_TextureZFlatChromaKeyZBuf_PtrCLUT;
extern U32	patch_Filler_TextureZFlatChromaKeyZBuf_IntZBuf;
extern U32	patch_Filler_TextureZFlatChromaKeyZBuf_DecZBuf;
extern U32	patch_Filler_TextureZFlatChromaKeyZBuf_RepMask;
extern U16	*patch_Filler_TextureZFogZBuf_PtrZBuffer, *patch_Filler_TextureZFogZBuf_PtrZBuffer1;
extern U16	*patch_Filler_TextureZFogZBuf_PtrZBuffer2;
extern U8	*patch_Filler_TextureZFogZBuf_PtrLog, *patch_Filler_TextureZFogZBuf_PtrMap;
extern U32	patch_Filler_TextureZFogZBuf_IntZBuf, patch_Filler_TextureZFogZBuf_IntZBuf2;
extern U32	patch_Filler_TextureZFogZBuf_DecZBuf, patch_Filler_TextureZFogZBuf_DecZBuf2;
extern U32	patch_Filler_TextureZFogZBuf_RepMask, patch_Filler_TextureZFogZBuf_RepMask2;
extern U16	*patch_Filler_TextureZChromaKeyFogZBuf_PtrZBuffer;
extern U16	*patch_Filler_TextureZChromaKeyFogZBuf_PtrZBuffer1;
extern U8	*patch_Filler_TextureZChromaKeyFogZBuf_PtrLog;
extern U8	*patch_Filler_TextureZChromaKeyFogZBuf_PtrMap;
extern U32	patch_Filler_TextureZChromaKeyFogZBuf_IntZBuf;
extern U32	patch_Filler_TextureZChromaKeyFogZBuf_DecZBuf;
extern U32	patch_Filler_TextureZChromaKeyFogZBuf_RepMask;
extern U16	*patch_Filler_TextureZNZW_PtrZBuffer;
extern U8	*patch_Filler_TextureZNZW_PtrLog, *patch_Filler_TextureZNZW_PtrMap;
extern U32	patch_Filler_TextureZNZW_IntZBuf, patch_Filler_TextureZNZW_DecZBuf;
extern U32	patch_Filler_TextureZNZW_RepMask;
extern U16	*patch_Filler_TextureZChromaKeyNZW_PtrZBuffer;
extern U8	*patch_Filler_TextureZChromaKeyNZW_PtrLog, *patch_Filler_TextureZChromaKeyNZW_PtrMap;
extern U32	patch_Filler_TextureZChromaKeyNZW_IntZBuf, patch_Filler_TextureZChromaKeyNZW_DecZBuf;
extern U32	patch_Filler_TextureZChromaKeyNZW_RepMask;
extern U16	*patch_Filler_TextureZFlatNZW_PtrZBuffer, *patch_Filler_TextureZFlatNZW_PtrZBuffer2;
extern U8	*patch_Filler_TextureZFlatNZW_PtrLog, *patch_Filler_TextureZFlatNZW_PtrMap;
extern U8	*patch_Filler_TextureZFlatNZW_PtrCLUT;
extern U32	patch_Filler_TextureZFlatNZW_IntZBuf, patch_Filler_TextureZFlatNZW_IntZBuf2;
extern U32	patch_Filler_TextureZFlatNZW_DecZBuf, patch_Filler_TextureZFlatNZW_DecZBuf2;
extern U32	patch_Filler_TextureZFlatNZW_RepMask, patch_Filler_TextureZFlatNZW_RepMask2;
extern U16	*patch_Filler_TextureZFlatChromaKeyNZW_PtrZBuffer;
extern U8	*patch_Filler_TextureZFlatChromaKeyNZW_PtrLog;
extern U8	*patch_Filler_TextureZFlatChromaKeyNZW_PtrMap;
extern U8	*patch_Filler_TextureZFlatChromaKeyNZW_PtrCLUT;
extern U32	patch_Filler_TextureZFlatChromaKeyNZW_IntZBuf;
extern U32	patch_Filler_TextureZFlatChromaKeyNZW_DecZBuf;
extern U32	patch_Filler_TextureZFlatChromaKeyNZW_RepMask;
extern U16	*patch_Filler_TextureZFogNZW_PtrZBuffer, *patch_Filler_TextureZFogNZW_PtrZBuffer2;
extern U8	*patch_Filler_TextureZFogNZW_PtrLog, *patch_Filler_TextureZFogNZW_PtrMap;
extern U32	patch_Filler_TextureZFogNZW_IntZBuf, patch_Filler_TextureZFogNZW_IntZBuf2;
extern U32	patch_Filler_TextureZFogNZW_DecZBuf, patch_Filler_TextureZFogNZW_DecZBuf2;
extern U32	patch_Filler_TextureZFogNZW_RepMask, patch_Filler_TextureZFogNZW_RepMask2;
extern U16	*patch_Filler_TextureZChromaKeyFogNZW_PtrZBuffer;
extern U8	*patch_Filler_TextureZChromaKeyFogNZW_PtrLog;
extern U8	*patch_Filler_TextureZChromaKeyFogNZW_PtrMap;
extern U32	patch_Filler_TextureZChromaKeyFogNZW_IntZBuf;
extern U32	patch_Filler_TextureZChromaKeyFogNZW_DecZBuf;
extern U32	patch_Filler_TextureZChromaKeyFogNZW_RepMask;

/* polytzg.asm's */
extern U8	*patch_Filler_TextureZGouraud_PtrCLUT, *patch_Filler_TextureZGouraud_PtrMap;
extern U32	patch_Filler_TextureZGouraud_RepMask, patch_Filler_TextureZGouraud_DecGour;
extern U8	patch_Filler_TextureZGouraud_IntGour;
extern U8	*patch_Filler_TextureZGouraudChromaKey_PtrCLUT;
extern U8	*patch_Filler_TextureZGouraudChromaKey_PtrMap;
extern U8	*patch_Filler_TextureZGouraudChromaKey_PtrMap2;
extern U32	patch_Filler_TextureZGouraudChromaKey_RepMask;
extern U32	patch_Filler_TextureZGouraudChromaKey_RepMask2;
extern U32	patch_Filler_TextureZGouraudChromaKey_DecGour;
extern U32	patch_Filler_TextureZGouraudChromaKey_DecGour2;
extern U8	patch_Filler_TextureZGouraudChromaKey_IntGour;
extern U8	patch_Filler_TextureZGouraudChromaKey_IntGour2;
extern U8	*patch_Filler_TextureZGouraudZBuf_PtrCLUT, *patch_Filler_TextureZGouraudZBuf_PtrMap;
extern U8	*patch_Filler_TextureZGouraudZBuf_PtrLog;
extern U32	patch_Filler_TextureZGouraudZBuf_RepMask, patch_Filler_TextureZGouraudZBuf_RepMask2;
extern U32	patch_Filler_TextureZGouraudZBuf_DecZBuf_AddGour;
extern U32	patch_Filler_TextureZGouraudZBuf_DecZBuf_AddGour2;
extern U32	patch_Filler_TextureZGouraudZBuf_IntZBuf, patch_Filler_TextureZGouraudZBuf_IntZBuf2;
extern U16	*patch_Filler_TextureZGouraudZBuf_PtrZBuffer;
extern U16	*patch_Filler_TextureZGouraudZBuf_PtrZBuffer1;
extern U16	*patch_Filler_TextureZGouraudZBuf_PtrZBuffer2;
extern U8	*patch_Filler_TextureZGouraudChromaKeyZBuf_PtrCLUT;
extern U8	*patch_Filler_TextureZGouraudChromaKeyZBuf_PtrMap;
extern U8	*patch_Filler_TextureZGouraudChromaKeyZBuf_PtrLog;
extern U32	patch_Filler_TextureZGouraudChromaKeyZBuf_RepMask;
extern U32	patch_Filler_TextureZGouraudChromaKeyZBuf_DecZBuf_AddGour;
extern U32	patch_Filler_TextureZGouraudChromaKeyZBuf_IntZBuf;
extern U16	*patch_Filler_TextureZGouraudChromaKeyZBuf_PtrZBuffer;
extern U16	*patch_Filler_TextureZGouraudChromaKeyZBuf_PtrZBuffer1;
extern U8	*patch_Filler_TextureZGouraudNZW_PtrCLUT, *patch_Filler_TextureZGouraudNZW_PtrMap;
extern U8	*patch_Filler_TextureZGouraudNZW_PtrLog;
extern U32	patch_Filler_TextureZGouraudNZW_RepMask, patch_Filler_TextureZGouraudNZW_RepMask2;
extern U32	patch_Filler_TextureZGouraudNZW_DecZBuf_AddGour;
extern U32	patch_Filler_TextureZGouraudNZW_DecZBuf_AddGour2;
extern U32	patch_Filler_TextureZGouraudNZW_IntZBuf, patch_Filler_TextureZGouraudNZW_IntZBuf2;
extern U16	*patch_Filler_TextureZGouraudNZW_PtrZBuffer;
extern U16	*patch_Filler_TextureZGouraudNZW_PtrZBuffer2;
extern U8	*patch_Filler_TextureZGouraudChromaKeyNZW_PtrCLUT;
extern U8	*patch_Filler_TextureZGouraudChromaKeyNZW_PtrMap;
extern U8	*patch_Filler_TextureZGouraudChromaKeyNZW_PtrLog;
extern U32	patch_Filler_TextureZGouraudChromaKeyNZW_RepMask;
extern U32	patch_Filler_TextureZGouraudChromaKeyNZW_DecZBuf_AddGour;
extern U32	patch_Filler_TextureZGouraudChromaKeyNZW_IntZBuf;
extern U16	*patch_Filler_TextureZGouraudChromaKeyNZW_PtrZBuffer;

/* polytzf.asm's */
extern U8	*patch_Filler_TextureZFogSmooth_PtrCLUT;
extern U32	patch_Filler_TextureZFogSmooth_RepMask;
extern U8	*patch_Filler_TextureZFogSmoothZBuf_PtrCLUT, *patch_Filler_TextureZFogSmoothZBuf_PtrMap;
extern U8	*patch_Filler_TextureZFogSmoothZBuf_PtrLog;
extern U32	patch_Filler_TextureZFogSmoothZBuf_RepMask, patch_Filler_TextureZFogSmoothZBuf_RepMask2;
extern U32	patch_Filler_TextureZFogSmoothZBuf_DecZBuf, patch_Filler_TextureZFogSmoothZBuf_DecZBuf2;
extern U32	patch_Filler_TextureZFogSmoothZBuf_IntZBuf, patch_Filler_TextureZFogSmoothZBuf_IntZBuf2;
extern U16	*patch_Filler_TextureZFogSmoothZBuf_PtrZBuffer;
extern U16	*patch_Filler_TextureZFogSmoothZBuf_PtrZBuffer1;
extern U16	*patch_Filler_TextureZFogSmoothZBuf_PtrZBuffer2;
extern U8	*patch_Filler_TextureZFogSmoothNZW_PtrCLUT, *patch_Filler_TextureZFogSmoothNZW_PtrMap;
extern U8	*patch_Filler_TextureZFogSmoothNZW_PtrLog;
extern U32	patch_Filler_TextureZFogSmoothNZW_RepMask, patch_Filler_TextureZFogSmoothNZW_RepMask2;
extern U32	patch_Filler_TextureZFogSmoothNZW_DecZBuf, patch_Filler_TextureZFogSmoothNZW_DecZBuf2;
extern U32	patch_Filler_TextureZFogSmoothNZW_IntZBuf, patch_Filler_TextureZFogSmoothNZW_IntZBuf2;
extern U16	*patch_Filler_TextureZFogSmoothNZW_PtrZBuffer;
extern U16	*patch_Filler_TextureZFogSmoothNZW_PtrZBuffer2;

/* polygtex.asm's */
extern U8	*patch_Filler_TextureGouraud_PtrMap, *patch_Filler_TextureGouraud_PtrCLUT;
extern U32	patch_Filler_TextureGouraud_DecMapU, patch_Filler_TextureGouraud_DecMapV_Gour;
extern U8	patch_Filler_TextureGouraud_IntMapU, patch_Filler_TextureGouraud_IntMapV;
extern U8	*patch_Filler_TextureDither_PtrMap, *patch_Filler_TextureDither_PtrCLUT;
extern U32	patch_Filler_TextureDither_DecMapU, patch_Filler_TextureDither_DecMapV_Gour;
extern U32	patch_Filler_TextureDither_RepMask;
extern U8	patch_Filler_TextureDither_IntMapU, patch_Filler_TextureDither_IntMapV;
extern U8	*patch_Filler_TextureGouraudChromaKey_PtrMap;
extern U8	*patch_Filler_TextureGouraudChromaKey_PtrMap2;
extern U8	*patch_Filler_TextureGouraudChromaKey_PtrCLUT;
extern U32	patch_Filler_TextureGouraudChromaKey_DecMapU;
extern U32	patch_Filler_TextureGouraudChromaKey_DecMapU2;
extern U32	patch_Filler_TextureGouraudChromaKey_DecMapV_Gour;
extern U32	patch_Filler_TextureGouraudChromaKey_DecMapV_Gour2;
extern U8	patch_Filler_TextureGouraudChromaKey_IntMapU;
extern U8	patch_Filler_TextureGouraudChromaKey_IntMapU2;
extern U8	patch_Filler_TextureGouraudChromaKey_IntMapV;
extern U8	patch_Filler_TextureGouraudChromaKey_IntMapV2;
extern U8	*patch_Filler_TextureDitherChromaKey_PtrMap;
extern U8	*patch_Filler_TextureDitherChromaKey_PtrMap2;
extern U8	*patch_Filler_TextureDitherChromaKey_PtrCLUT;
extern U32	patch_Filler_TextureDitherChromaKey_DecMapU;
extern U32	patch_Filler_TextureDitherChromaKey_DecMapU2;
extern U32	patch_Filler_TextureDitherChromaKey_DecMapV_Gour;
extern U32	patch_Filler_TextureDitherChromaKey_DecMapV_Gour2;
extern U32	patch_Filler_TextureDitherChromaKey_RepMask;
extern U32	patch_Filler_TextureDitherChromaKey_RepMask2;
extern U8	patch_Filler_TextureDitherChromaKey_IntMapU;
extern U8	patch_Filler_TextureDitherChromaKey_IntMapU2;
extern U8	patch_Filler_TextureDitherChromaKey_IntMapV;
extern U8	patch_Filler_TextureDitherChromaKey_IntMapV2;
extern U16	*patch_Filler_TextureGouraudZBuf_PtrZBuffer;
extern U16	*patch_Filler_TextureGouraudZBuf_PtrZBuffer1;
extern U8	*patch_Filler_TextureGouraudZBuf_PtrLog, *patch_Filler_TextureGouraudZBuf_PtrMap;
extern U8	*patch_Filler_TextureGouraudZBuf_PtrCLUT;
extern U32	patch_Filler_TextureGouraudZBuf_RepMask, patch_Filler_TextureGouraudZBuf_DecMapU;
extern U32	patch_Filler_TextureGouraudZBuf_DecZBuf_Gour;
extern U32	patch_Filler_TextureGouraudZBuf_DecMapV_IntZBuf;
extern U8	patch_Filler_TextureGouraudZBuf_IntMapU, patch_Filler_TextureGouraudZBuf_IntMapV;
extern U16	*patch_Filler_TextureGouraudChromaKeyZBuf_PtrZBuffer;
extern U16	*patch_Filler_TextureGouraudChromaKeyZBuf_PtrZBuffer1;
extern U8	*patch_Filler_TextureGouraudChromaKeyZBuf_PtrLog;
extern U8	*patch_Filler_TextureGouraudChromaKeyZBuf_PtrMap;
extern U8	*patch_Filler_TextureGouraudChromaKeyZBuf_PtrCLUT;
extern U32	patch_Filler_TextureGouraudChromaKeyZBuf_RepMask;
extern U32	patch_Filler_TextureGouraudChromaKeyZBuf_DecMapU;
extern U32	patch_Filler_TextureGouraudChromaKeyZBuf_DecZBuf_Gour;
extern U32	patch_Filler_TextureGouraudChromaKeyZBuf_DecMapV_IntZBuf;
extern U8	patch_Filler_TextureGouraudChromaKeyZBuf_IntMapU;
extern U8	patch_Filler_TextureGouraudChromaKeyZBuf_IntMapV;
extern U16	*patch_Filler_TextureGouraudNZW_PtrZBuffer;
extern U8	*patch_Filler_TextureGouraudNZW_PtrLog, *patch_Filler_TextureGouraudNZW_PtrMap;
extern U8	*patch_Filler_TextureGouraudNZW_PtrCLUT;
extern U32	patch_Filler_TextureGouraudNZW_RepMask, patch_Filler_TextureGouraudNZW_DecMapU;
extern U32	patch_Filler_TextureGouraudNZW_DecZBuf_Gour;
extern U32	patch_Filler_TextureGouraudNZW_DecMapV_IntZBuf;
extern U8	patch_Filler_TextureGouraudNZW_IntMapU, patch_Filler_TextureGouraudNZW_IntMapV;
extern U16	*patch_Filler_TextureGouraudChromaKeyNZW_PtrZBuffer;
extern U8	*patch_Filler_TextureGouraudChromaKeyNZW_PtrLog;
extern U8	*patch_Filler_TextureGouraudChromaKeyNZW_PtrMap;
extern U8	*patch_Filler_TextureGouraudChromaKeyNZW_PtrCLUT;
extern U32	patch_Filler_TextureGouraudChromaKeyNZW_RepMask;
extern U32	patch_Filler_TextureGouraudChromaKeyNZW_DecMapU;
extern U32	patch_Filler_TextureGouraudChromaKeyNZW_DecZBuf_Gour;
extern U32	patch_Filler_TextureGouraudChromaKeyNZW_DecMapV_IntZBuf;
extern U8	patch_Filler_TextureGouraudChromaKeyNZW_IntMapU;
extern U8	patch_Filler_TextureGouraudChromaKeyNZW_IntMapV;

/*
 * The sites of the code the assembly patches: the patched field's
 * offset from the public symbol below it, its bytes, and ours.
 */
static Var sites[] = {
	V("Fill_PolyFast", 0, 5, patch_Fill_PolyFast, Jump),
	V("Fill_PolyFast", 0x17, 4, patch_Fill_Saut_Normal, Ptr),
	V("Fill_PolyClip", 0x210, 4, patch_Patch_Jmp_XSlopeFPU, Ptr),
	V("Triangle_ReadNextEdge", 0x92, 4, patch_Patch_Jmp_LeftSlopeFPU, Ptr),
	V("Fill_PolyClip", 0x27b, 4, patch_Patch_Jmp_XSlope, Ptr),
	V("Triangle_ReadNextEdge", 0xc9, 4, patch_Patch_Jmp_LeftSlope, Ptr),
	V("Fill_VLDisc1", 3, 4, patch_Fill_VLDisc1, Ptr),
	V("Fill_VLDisc2", 3, 4, patch_Fill_VLDisc2, Ptr),
	V("Fill_VLDisc3", 3, 4, patch_Fill_VLDisc3, Ptr),
	V("Fill_VLDisc4", 3, 4, patch_Fill_VLDisc4, Ptr),
	V("Fill_VLFlat1", 0x2, 4, patch_Fill_VLFlat1, Raw),
	V("Fill_VLFlat2", 0x2, 4, patch_Fill_VLFlat2, Raw),
	V("Fill_VLFlat3", 0x2, 4, patch_Fill_VLFlat3, Raw),
	V("Fill_VLFlat4", 0x2, 4, patch_Fill_VLFlat4, Raw),
	V("Fill_VLFlat5", 0x2, 4, patch_Fill_VLFlat5, Raw),
	V("Fill_VLFlat6", 0x2, 4, patch_Fill_VLFlat6, Raw),
	V("Fill_VLFlat7", 0x2, 4, patch_Fill_VLFlat7, Raw),
	V("Fill_VLFlat8", 0x2, 4, patch_Fill_VLFlat8, Raw),
	V("Fill_VLFlat9", 0x2, 4, patch_Fill_VLFlat9, Raw),
	V("Fill_VLFlat10", 0x2, 4, patch_Fill_VLFlat10, Raw),
	V("Fill_VLFlat4", 0x6c, 4, patch_Filler_FlatZBuf_PtrZBuffer, Ptr),
	V("Fill_VLFlat4", 0x76, 4, patch_Filler_FlatZBuf_PtrZBuffer1, Ptr),
	V("Fill_VLFlat4", 0x7c, 4, patch_Filler_FlatZBuf_PtrLog, Ptr),
	V("Fill_VLFlat5", 0x52, 4, patch_Filler_TransparentZBuf_PtrZBuffer, Ptr),
	V("Fill_VLFlat5", 0x5c, 4, patch_Filler_TransparentZBuf_PtrZBuffer1, Ptr),
	V("Fill_VLFlat5", 0x62, 4, patch_Filler_TransparentZBuf_PtrLog, Ptr),
	V("Fill_VLFlat5", 0x6c, 4, patch_Filler_TransparentZBuf_PtrLog1, Ptr),
	V("Fill_VLFlat6", 0xa1, 4, patch_Filler_TrameZBuf_PtrZBuffer, Ptr),
	V("Fill_VLFlat6", 0xab, 4, patch_Filler_TrameZBuf_PtrZBuffer1, Ptr),
	V("Fill_VLFlat6", 0xc0, 4, patch_Filler_TrameZBuf_PtrZBuffer2, Ptr),
	V("Fill_VLFlat6", 0xca, 4, patch_Filler_TrameZBuf_PtrZBuffer3, Ptr),
	V("Fill_VLFlat6", 0xb1, 4, patch_Filler_TrameZBuf_PtrLog, Ptr),
	V("Fill_VLFlat6", 0xd0, 4, patch_Filler_TrameZBuf_PtrLog2, Ptr),
	V("Fill_VLFlat7", 0x6c, 4, patch_Filler_FlatNZW_PtrZBuffer, Ptr),
	V("Fill_VLFlat7", 0x74, 4, patch_Filler_FlatNZW_PtrLog, Ptr),
	V("Fill_VLFlat8", 0x52, 4, patch_Filler_TransparentNZW_PtrZBuffer, Ptr),
	V("Fill_VLFlat8", 0x5a, 4, patch_Filler_TransparentNZW_PtrLog, Ptr),
	V("Fill_VLFlat8", 0x64, 4, patch_Filler_TransparentNZW_PtrLog1, Ptr),
	V("Fill_VLFlat9", 0x9d, 4, patch_Filler_TrameNZW_PtrZBuffer, Ptr),
	V("Fill_VLFlat9", 0xb4, 4, patch_Filler_TrameNZW_PtrZBuffer2, Ptr),
	V("Fill_VLFlat9", 0xa5, 4, patch_Filler_TrameNZW_PtrLog, Ptr),
	V("Fill_VLFlat9", 0xbc, 4, patch_Filler_TrameNZW_PtrLog2, Ptr),
	V("Fill_VLFlat10", 0x4e, 4, patch_Filler_FlagZBuffer_PtrZBuffer, Ptr),
	V("Fill_VLGouraud1", 0x2, 4, patch_Fill_VLGouraud1, Raw),
	V("Fill_VLGouraud2", 0x2, 4, patch_Fill_VLGouraud2, Raw),
	V("Fill_VLGouraud3", 0x2, 4, patch_Fill_VLGouraud3, Raw),
	V("Fill_VLGouraud4", 0x2, 4, patch_Fill_VLGouraud4, Raw),
	V("Fill_VLGouraud5", 0x2, 4, patch_Fill_VLGouraud5, Raw),
	V("Fill_VLGouraud6", 0x2, 4, patch_Fill_VLGouraud6, Raw),
	V("Fill_VLGouraud7", 0x2, 4, patch_Fill_VLGouraud7, Raw),
	V("Fill_VLGouraud8", 0x2, 4, patch_Fill_VLGouraud8, Raw),
	V("Fill_VLGouraud9", 0x2, 4, patch_Fill_VLGouraud9, Raw),
	V("Fill_VLGouraud10", 0x2, 4, patch_Fill_VLGouraud10, Raw),
	V("Fill_VLGouraud11", 0x2, 4, patch_Fill_VLGouraud11, Raw),
	V("Fill_VLGouraud12", 0x2, 4, patch_Fill_VLGouraud12, Raw),
	V("Fill_VLGouraud13", 0x2, 4, patch_Fill_VLGouraud13, Raw),
	V("Fill_VLGouraud14", 0x2, 4, patch_Fill_VLGouraud14, Raw),
	V("Fill_VLGouraud15", 0x2, 4, patch_Fill_VLGouraud15, Raw),
	V("Fill_VLGouraud16", 0x2, 4, patch_Fill_VLGouraud16, Raw),
	V("Fill_VLGouraud17", 0x2, 4, patch_Fill_VLGouraud17, Raw),
	V("Fill_VLGouraud18", 0x2, 4, patch_Fill_VLGouraud18, Raw),
	V("Fill_VLGouraud7", 0xb6, 4, patch_Filler_GouraudZBuf_DecGour, Raw),
	V("Fill_VLGouraud7", 0xbe, 4, patch_Filler_GouraudZBuf_DecZBuf, Raw),
	V("Fill_VLGouraud7", 0xc4, 4, patch_Filler_GouraudZBuf_IntZBuf, Raw),
	V("Fill_VLGouraud7", 0xa0, 4, patch_Filler_GouraudZBuf_PtrZBuffer, Ptr),
	V("Fill_VLGouraud7", 0xb0, 4, patch_Filler_GouraudZBuf_PtrLog, Ptr),
	V("Fill_VLGouraud7", 0xaa, 4, patch_Filler_GouraudZBuf_PtrZBuffer1, Ptr),
	V("Fill_VLGouraud8", 0x92, 4, patch_Filler_DitherZBuf_AddGour, Raw),
	V("Fill_VLGouraud8", 0xdb, 4, patch_Filler_DitherZBuf_AddGour1, Raw),
	V("Fill_VLGouraud8", 0x123, 4, patch_Filler_DitherZBuf_AddGour2, Raw),
	V("Fill_VLGouraud8", 0x16c, 4, patch_Filler_DitherZBuf_AddGour3, Raw),
	V("Fill_VLGouraud8", 0x9a, 4, patch_Filler_DitherZBuf_PtrZBuffer, Ptr),
	V("Fill_VLGouraud8", 0xa4, 4, patch_Filler_DitherZBuf_PtrZBuffer1, Ptr),
	V("Fill_VLGouraud8", 0x12b, 4, patch_Filler_DitherZBuf_PtrZBuffer2, Ptr),
	V("Fill_VLGouraud8", 0x135, 4, patch_Filler_DitherZBuf_PtrZBuffer3, Ptr),
	V("Fill_VLGouraud8", 0xf7, 4, patch_Filler_DitherZBuf_PtrZBuffer4, Ptr),
	V("Fill_VLGouraud8", 0x105, 4, patch_Filler_DitherZBuf_PtrZBuffer5, Ptr),
	V("Fill_VLGouraud8", 0xaa, 4, patch_Filler_DitherZBuf_PtrLog, Ptr),
	V("Fill_VLGouraud8", 0x13b, 4, patch_Filler_DitherZBuf_PtrLog2, Ptr),
	V("Fill_VLGouraud8", 0x112, 4, patch_Filler_DitherZBuf_PtrLog4, Ptr),
	V("Fill_VLGouraud8", 0xc5, 4, patch_Filler_DitherZBuf_PtrZBuffer_1, Ptr),
	V("Fill_VLGouraud8", 0xcf, 4, patch_Filler_DitherZBuf_PtrZBuffer1_1, Ptr),
	V("Fill_VLGouraud8", 0x156, 4, patch_Filler_DitherZBuf_PtrZBuffer2_1, Ptr),
	V("Fill_VLGouraud8", 0x160, 4, patch_Filler_DitherZBuf_PtrZBuffer3_1, Ptr),
	V("Fill_VLGouraud8", 0xd5, 4, patch_Filler_DitherZBuf_PtrLog_1, Ptr),
	V("Fill_VLGouraud8", 0x166, 4, patch_Filler_DitherZBuf_PtrLog2_1, Ptr),
	V("Fill_VLGouraud8", 0xbb, 4, patch_Filler_DitherZBuf_IntZBuf, Raw),
	V("Fill_VLGouraud8", 0xe7, 4, patch_Filler_DitherZBuf_IntZBuf1, Raw),
	V("Fill_VLGouraud8", 0x14c, 4, patch_Filler_DitherZBuf_IntZBuf2, Raw),
	V("Fill_VLGouraud8", 0x178, 4, patch_Filler_DitherZBuf_IntZBuf3, Raw),
	V("Fill_VLGouraud8", 0xb5, 4, patch_Filler_DitherZBuf_DecZBuf, Raw),
	V("Fill_VLGouraud8", 0xe1, 4, patch_Filler_DitherZBuf_DecZBuf1, Raw),
	V("Fill_VLGouraud8", 0x146, 4, patch_Filler_DitherZBuf_DecZBuf2, Raw),
	V("Fill_VLGouraud8", 0x172, 4, patch_Filler_DitherZBuf_DecZBuf3, Raw),
	V("Fill_VLGouraud9", 0xa5, 4, patch_Filler_GouraudTableZBuf_PtrZBuffer, Ptr),
	V("Fill_VLGouraud9", 0xaf, 4, patch_Filler_GouraudTableZBuf_PtrZBuffer1, Ptr),
	V("Fill_VLGouraud9", 0xb8, 4, patch_Filler_GouraudTableZBuf_PtrLog, Ptr),
	V("Fill_VLGouraud9", 0xbe, 4, patch_Filler_GouraudTableZBuf_AddGour, Raw),
	V("Fill_VLGouraud9", 0xca, 4, patch_Filler_GouraudTableZBuf_IntZBuf, Raw),
	V("Fill_VLGouraud9", 0xc4, 4, patch_Filler_GouraudTableZBuf_DecZBuf, Raw),
	V("Fill_VLGouraud10", 0xa1, 4, patch_Filler_DitherTableZBuf_PtrZBuffer, Ptr),
	V("Fill_VLGouraud10", 0xab, 4, patch_Filler_DitherTableZBuf_PtrZBuffer1, Ptr),
	V("Fill_VLGouraud10", 0x158, 4, patch_Filler_DitherTableZBuf_PtrZBuffer2, Ptr),
	V("Fill_VLGouraud10", 0x162, 4, patch_Filler_DitherTableZBuf_PtrZBuffer3, Ptr),
	V("Fill_VLGouraud10", 0x12b, 4, patch_Filler_DitherTableZBuf_PtrZBuffer4, Ptr),
	V("Fill_VLGouraud10", 0x139, 4, patch_Filler_DitherTableZBuf_PtrZBuffer5, Ptr),
	V("Fill_VLGouraud10", 0xb7, 4, patch_Filler_DitherTableZBuf_PtrLog, Ptr),
	V("Fill_VLGouraud10", 0xe0, 4, patch_Filler_DitherTableZBuf_PtrZBuffer_1, Ptr),
	V("Fill_VLGouraud10", 0xea, 4, patch_Filler_DitherTableZBuf_PtrZBuffer1_1, Ptr),
	V("Fill_VLGouraud10", 0x197, 4, patch_Filler_DitherTableZBuf_PtrZBuffer2_1, Ptr),
	V("Fill_VLGouraud10", 0x16e, 4, patch_Filler_DitherTableZBuf_PtrLog2, Ptr),
	V("Fill_VLGouraud10", 0x145, 4, patch_Filler_DitherTableZBuf_PtrLog4, Ptr),
	V("Fill_VLGouraud10", 0xf6, 4, patch_Filler_DitherTableZBuf_PtrLog_1, Ptr),
	V("Fill_VLGouraud10", 0x1a1, 4, patch_Filler_DitherTableZBuf_PtrZBuffer3_1, Ptr),
	V("Fill_VLGouraud10", 0x1ad, 4, patch_Filler_DitherTableZBuf_PtrLog2_1, Ptr),
	V("Fill_VLGouraud10", 0xc2, 4, patch_Filler_DitherTableZBuf_AddGour, Raw),
	V("Fill_VLGouraud10", 0xfc, 4, patch_Filler_DitherTableZBuf_AddGour1, Raw),
	V("Fill_VLGouraud10", 0x179, 4, patch_Filler_DitherTableZBuf_AddGour2, Raw),
	V("Fill_VLGouraud10", 0x1b3, 4, patch_Filler_DitherTableZBuf_AddGour3, Raw),
	V("Fill_VLGouraud10", 0xd0, 4, patch_Filler_DitherTableZBuf_IntZBuf, Raw),
	V("Fill_VLGouraud10", 0x10f, 4, patch_Filler_DitherTableZBuf_IntZBuf1, Raw),
	V("Fill_VLGouraud10", 0x187, 4, patch_Filler_DitherTableZBuf_IntZBuf2, Raw),
	V("Fill_VLGouraud10", 0x1c6, 4, patch_Filler_DitherTableZBuf_IntZBuf3, Raw),
	V("Fill_VLGouraud10", 0xca, 4, patch_Filler_DitherTableZBuf_DecZBuf, Raw),
	V("Fill_VLGouraud10", 0x109, 4, patch_Filler_DitherTableZBuf_DecZBuf1, Raw),
	V("Fill_VLGouraud10", 0x181, 4, patch_Filler_DitherTableZBuf_DecZBuf2, Raw),
	V("Fill_VLGouraud10", 0x1c0, 4, patch_Filler_DitherTableZBuf_DecZBuf3, Raw),
	V("Fill_VLGouraud10", 0xb1, 4, patch_Filler_DitherTableZBuf_PtrColor, Ptr),
	V("Fill_VLGouraud10", 0xf0, 4, patch_Filler_DitherTableZBuf_PtrColor1, Ptr),
	V("Fill_VLGouraud10", 0x168, 4, patch_Filler_DitherTableZBuf_PtrColor2, Ptr),
	V("Fill_VLGouraud10", 0x1a7, 4, patch_Filler_DitherTableZBuf_PtrColor3, Ptr),
	V("Fill_VLGouraud10", 0x13f, 4, patch_Filler_DitherTableZBuf_PtrColor4, Ptr),
	V("Fill_VLGouraud11", 0xa6, 4, patch_Filler_GouraudFogZBuf_PtrZBuffer, Ptr),
	V("Fill_VLGouraud11", 0xb0, 4, patch_Filler_GouraudFogZBuf_PtrZBuffer1, Ptr),
	V("Fill_VLGouraud11", 0xbc, 4, patch_Filler_GouraudFogZBuf_PtrLog, Ptr),
	V("Fill_VLGouraud11", 0xc8, 1, patch_Filler_GouraudFogZBuf_IntGour, Raw),
	V("Fill_VLGouraud11", 0xc3, 4, patch_Filler_GouraudFogZBuf_DecGour, Raw),
	V("Fill_VLGouraud11", 0xd1, 4, patch_Filler_GouraudFogZBuf_IntZBuf, Raw),
	V("Fill_VLGouraud11", 0xcb, 4, patch_Filler_GouraudFogZBuf_DecZBuf, Raw),
	V("Fill_VLGouraud12", 0xbc, 4, patch_Filler_DitherFogZBuf_DecZBuf_AddGour, Raw),
	V("Fill_VLGouraud12", 0xe9, 4, patch_Filler_DitherFogZBuf_DecZBuf_AddGour1, Raw),
	V("Fill_VLGouraud12", 0x13a, 4, patch_Filler_DitherFogZBuf_DecZBuf_AddGour2, Raw),
	V("Fill_VLGouraud12", 0x167, 4, patch_Filler_DitherFogZBuf_DecZBuf_AddGour3, Raw),
	V("Fill_VLGouraud12", 0xb1, 4, patch_Filler_DitherFogZBuf_PtrLog, Ptr),
	V("Fill_VLGouraud12", 0x12f, 4, patch_Filler_DitherFogZBuf_PtrLog2, Ptr),
	V("Fill_VLGouraud12", 0x113, 4, patch_Filler_DitherFogZBuf_PtrLog4, Ptr),
	V("Fill_VLGouraud12", 0xde, 4, patch_Filler_DitherFogZBuf_PtrLog_1, Ptr),
	V("Fill_VLGouraud12", 0x15c, 4, patch_Filler_DitherFogZBuf_PtrLog2_1, Ptr),
	V("Fill_VLGouraud12", 0xc2, 4, patch_Filler_DitherFogZBuf_IntZBuf, Raw),
	V("Fill_VLGouraud12", 0xef, 4, patch_Filler_DitherFogZBuf_IntZBuf1, Raw),
	V("Fill_VLGouraud12", 0x140, 4, patch_Filler_DitherFogZBuf_IntZBuf2, Raw),
	V("Fill_VLGouraud12", 0x16d, 4, patch_Filler_DitherFogZBuf_IntZBuf3, Raw),
	V("Fill_VLGouraud13", 0xae, 4, patch_Filler_GouraudNZW_DecGour, Raw),
	V("Fill_VLGouraud13", 0xb6, 4, patch_Filler_GouraudNZW_DecZBuf, Raw),
	V("Fill_VLGouraud13", 0xbc, 4, patch_Filler_GouraudNZW_IntZBuf, Raw),
	V("Fill_VLGouraud13", 0xa0, 4, patch_Filler_GouraudNZW_PtrZBuffer, Ptr),
	V("Fill_VLGouraud13", 0xa8, 4, patch_Filler_GouraudNZW_PtrLog, Ptr),
	V("Fill_VLGouraud14", 0x8e, 4, patch_Filler_DitherNZW_AddGour, Raw),
	V("Fill_VLGouraud14", 0xc7, 4, patch_Filler_DitherNZW_AddGour1, Raw),
	V("Fill_VLGouraud14", 0x103, 4, patch_Filler_DitherNZW_AddGour2, Raw),
	V("Fill_VLGouraud14", 0x13c, 4, patch_Filler_DitherNZW_AddGour3, Raw),
	V("Fill_VLGouraud14", 0x96, 4, patch_Filler_DitherNZW_PtrZBuffer, Ptr),
	V("Fill_VLGouraud14", 0xb9, 4, patch_Filler_DitherNZW_PtrZBuffer1, Ptr),
	V("Fill_VLGouraud14", 0x10b, 4, patch_Filler_DitherNZW_PtrZBuffer2, Ptr),
	V("Fill_VLGouraud14", 0x12e, 4, patch_Filler_DitherNZW_PtrZBuffer3, Ptr),
	V("Fill_VLGouraud14", 0xe3, 4, patch_Filler_DitherNZW_PtrZBuffer4, Ptr),
	V("Fill_VLGouraud14", 0x9e, 4, patch_Filler_DitherNZW_PtrLog, Ptr),
	V("Fill_VLGouraud14", 0x113, 4, patch_Filler_DitherNZW_PtrLog2, Ptr),
	V("Fill_VLGouraud14", 0xf2, 4, patch_Filler_DitherNZW_PtrLog4, Ptr),
	V("Fill_VLGouraud14", 0xc1, 4, patch_Filler_DitherNZW_PtrLog_1, Ptr),
	V("Fill_VLGouraud14", 0x136, 4, patch_Filler_DitherNZW_PtrLog2_1, Ptr),
	V("Fill_VLGouraud14", 0xaf, 4, patch_Filler_DitherNZW_IntZBuf, Raw),
	V("Fill_VLGouraud14", 0xd3, 4, patch_Filler_DitherNZW_IntZBuf1, Raw),
	V("Fill_VLGouraud14", 0x124, 4, patch_Filler_DitherNZW_IntZBuf2, Raw),
	V("Fill_VLGouraud14", 0x148, 4, patch_Filler_DitherNZW_IntZBuf3, Raw),
	V("Fill_VLGouraud14", 0xa9, 4, patch_Filler_DitherNZW_DecZBuf, Raw),
	V("Fill_VLGouraud14", 0xcd, 4, patch_Filler_DitherNZW_DecZBuf1, Raw),
	V("Fill_VLGouraud14", 0x11e, 4, patch_Filler_DitherNZW_DecZBuf2, Raw),
	V("Fill_VLGouraud14", 0x142, 4, patch_Filler_DitherNZW_DecZBuf3, Raw),
	V("Fill_VLGouraud15", 0xa5, 4, patch_Filler_GouraudTableNZW_PtrZBuffer, Ptr),
	V("Fill_VLGouraud15", 0xb0, 4, patch_Filler_GouraudTableNZW_PtrLog, Ptr),
	V("Fill_VLGouraud15", 0xb6, 4, patch_Filler_GouraudTableNZW_AddGour, Raw),
	V("Fill_VLGouraud15", 0xc2, 4, patch_Filler_GouraudTableNZW_IntZBuf, Raw),
	V("Fill_VLGouraud15", 0xbc, 4, patch_Filler_GouraudTableNZW_DecZBuf, Raw),
	V("Fill_VLGouraud16", 0x9d, 4, patch_Filler_DitherTableNZW_PtrZBuffer, Ptr),
	V("Fill_VLGouraud16", 0xd4, 4, patch_Filler_DitherTableNZW_PtrZBuffer1, Ptr),
	V("Fill_VLGouraud16", 0x131, 4, patch_Filler_DitherTableNZW_PtrZBuffer2, Ptr),
	V("Fill_VLGouraud16", 0x168, 4, patch_Filler_DitherTableNZW_PtrZBuffer3, Ptr),
	V("Fill_VLGouraud16", 0x113, 4, patch_Filler_DitherTableNZW_PtrZBuffer4, Ptr),
	V("Fill_VLGouraud16", 0xab, 4, patch_Filler_DitherTableNZW_PtrLog, Ptr),
	V("Fill_VLGouraud16", 0x13f, 4, patch_Filler_DitherTableNZW_PtrLog2, Ptr),
	V("Fill_VLGouraud16", 0x125, 4, patch_Filler_DitherTableNZW_PtrLog4, Ptr),
	V("Fill_VLGouraud16", 0xe2, 4, patch_Filler_DitherTableNZW_PtrLog_1, Ptr),
	V("Fill_VLGouraud16", 0x176, 4, patch_Filler_DitherTableNZW_PtrLog2_1, Ptr),
	V("Fill_VLGouraud16", 0xb6, 4, patch_Filler_DitherTableNZW_AddGour, Raw),
	V("Fill_VLGouraud16", 0xe8, 4, patch_Filler_DitherTableNZW_AddGour1, Raw),
	V("Fill_VLGouraud16", 0x14a, 4, patch_Filler_DitherTableNZW_AddGour2, Raw),
	V("Fill_VLGouraud16", 0x17c, 4, patch_Filler_DitherTableNZW_AddGour3, Raw),
	V("Fill_VLGouraud16", 0xc4, 4, patch_Filler_DitherTableNZW_IntZBuf, Raw),
	V("Fill_VLGouraud16", 0xfb, 4, patch_Filler_DitherTableNZW_IntZBuf1, Raw),
	V("Fill_VLGouraud16", 0x158, 4, patch_Filler_DitherTableNZW_IntZBuf2, Raw),
	V("Fill_VLGouraud16", 0x18f, 4, patch_Filler_DitherTableNZW_IntZBuf3, Raw),
	V("Fill_VLGouraud16", 0xbe, 4, patch_Filler_DitherTableNZW_DecZBuf, Raw),
	V("Fill_VLGouraud16", 0xf5, 4, patch_Filler_DitherTableNZW_DecZBuf1, Raw),
	V("Fill_VLGouraud16", 0x152, 4, patch_Filler_DitherTableNZW_DecZBuf2, Raw),
	V("Fill_VLGouraud16", 0x189, 4, patch_Filler_DitherTableNZW_DecZBuf3, Raw),
	V("Fill_VLGouraud16", 0xa5, 4, patch_Filler_DitherTableNZW_PtrColor, Ptr),
	V("Fill_VLGouraud16", 0xdc, 4, patch_Filler_DitherTableNZW_PtrColor1, Ptr),
	V("Fill_VLGouraud16", 0x139, 4, patch_Filler_DitherTableNZW_PtrColor2, Ptr),
	V("Fill_VLGouraud16", 0x170, 4, patch_Filler_DitherTableNZW_PtrColor3, Ptr),
	V("Fill_VLGouraud16", 0x11f, 4, patch_Filler_DitherTableNZW_PtrColor4, Ptr),
	V("Fill_VLGouraud17", 0xa6, 4, patch_Filler_GouraudFogNZW_PtrZBuffer, Ptr),
	V("Fill_VLGouraud17", 0xb4, 4, patch_Filler_GouraudFogNZW_PtrLog, Ptr),
	V("Fill_VLGouraud17", 0xc0, 1, patch_Filler_GouraudFogNZW_IntGour, Raw),
	V("Fill_VLGouraud17", 0xbb, 4, patch_Filler_GouraudFogNZW_DecGour, Raw),
	V("Fill_VLGouraud17", 0xc9, 4, patch_Filler_GouraudFogNZW_IntZBuf, Raw),
	V("Fill_VLGouraud17", 0xc3, 4, patch_Filler_GouraudFogNZW_DecZBuf, Raw),
	V("Fill_VLGouraud18", 0xb3, 4, patch_Filler_DitherFogNZW_DecZBuf_AddGour, Raw),
	V("Fill_VLGouraud18", 0xdb, 4, patch_Filler_DitherFogNZW_DecZBuf_AddGour1, Raw),
	V("Fill_VLGouraud18", 0x122, 4, patch_Filler_DitherFogNZW_DecZBuf_AddGour2, Raw),
	V("Fill_VLGouraud18", 0x14a, 4, patch_Filler_DitherFogNZW_DecZBuf_AddGour3, Raw),
	V("Fill_VLGouraud18", 0xa8, 4, patch_Filler_DitherFogNZW_PtrLog, Ptr),
	V("Fill_VLGouraud18", 0x117, 4, patch_Filler_DitherFogNZW_PtrLog2, Ptr),
	V("Fill_VLGouraud18", 0x100, 4, patch_Filler_DitherFogNZW_PtrLog4, Ptr),
	V("Fill_VLGouraud18", 0xd0, 4, patch_Filler_DitherFogNZW_PtrLog_1, Ptr),
	V("Fill_VLGouraud18", 0x13f, 4, patch_Filler_DitherFogNZW_PtrLog2_1, Ptr),
	V("Fill_VLGouraud18", 0xb9, 4, patch_Filler_DitherFogNZW_IntZBuf, Raw),
	V("Fill_VLGouraud18", 0xe1, 4, patch_Filler_DitherFogNZW_IntZBuf1, Raw),
	V("Fill_VLGouraud18", 0x128, 4, patch_Filler_DitherFogNZW_IntZBuf2, Raw),
	V("Fill_VLGouraud18", 0x150, 4, patch_Filler_DitherFogNZW_IntZBuf3, Raw),
	V("Fill_VLTexture1", 0x2, 4, patch_Fill_VLTexture1, Raw),
	V("Fill_VLTexture2", 0x2, 4, patch_Fill_VLTexture2, Raw),
	V("Fill_VLTexture3", 0x2, 4, patch_Fill_VLTexture3, Raw),
	V("Fill_VLTexture4", 0x2, 4, patch_Fill_VLTexture4, Raw),
	V("Fill_VLTexture5", 0x2, 4, patch_Fill_VLTexture5, Raw),
	V("Fill_VLTexture6", 0x2, 4, patch_Fill_VLTexture6, Raw),
	V("Fill_VLTexture7", 0x2, 4, patch_Fill_VLTexture7, Raw),
	V("Fill_VLTexture8", 0x2, 4, patch_Fill_VLTexture8, Raw),
	V("Fill_VLTexture9", 0x2, 4, patch_Fill_VLTexture9, Raw),
	V("Fill_VLTexture10", 0x2, 4, patch_Fill_VLTexture10, Raw),
	V("Fill_VLTexture11", 0x2, 4, patch_Fill_VLTexture11, Raw),
	V("Fill_VLTexture12", 0x2, 4, patch_Fill_VLTexture12, Raw),
	V("Fill_VLTexture13", 0x2, 4, patch_Fill_VLTexture13, Raw),
	V("Fill_VLTexture14", 0x2, 4, patch_Fill_VLTexture14, Raw),
	V("Fill_VLTexture15", 0x2, 4, patch_Fill_VLTexture15, Raw),
	V("Fill_VLTexture16", 0x2, 4, patch_Fill_VLTexture16, Raw),
	V("Fill_VLTexture17", 0x2, 4, patch_Fill_VLTexture17, Raw),
	V("Fill_VLTexture18", 0x2, 4, patch_Fill_VLTexture18, Raw),
	V("Fill_VLTexture1", 0xc0, 4, patch_Filler_Texture_DecMapU, Raw),
	V("Fill_VLTexture1", 0xb8, 4, patch_Filler_Texture_DecMapV, Raw),
	V("Fill_VLTexture1", 0xca, 4, patch_Filler_Texture_RepMask, Raw),
	V("Fill_VLTexture3", 0xc0, 4, patch_Filler_TextureChromaKey_DecMapU, Raw),
	V("Fill_VLTexture3", 0xb8, 4, patch_Filler_TextureChromaKey_DecMapV, Raw),
	V("Fill_VLTexture3", 0xcf, 4, patch_Filler_TextureChromaKey_RepMask, Raw),
	V("Fill_VLTexture2", 0xc9, 4, patch_Filler_TextureFlat_PtrCLUT, Ptr),
	V("Fill_VLTexture2", 0xb3, 4, patch_Filler_TextureFlat_PtrMap, Ptr),
	V("Fill_VLTexture2", 0xc1, 4, patch_Filler_TextureFlat_DecMapU, Raw),
	V("Fill_VLTexture2", 0xb9, 4, patch_Filler_TextureFlat_DecMapV, Raw),
	V("Fill_VLTexture2", 0xd1, 4, patch_Filler_TextureFlat_RepMask, Raw),
	V("Fill_VLTexture4", 0xce, 4, patch_Filler_TextureFlatChromaKey_PtrCLUT, Ptr),
	V("Fill_VLTexture4", 0xb3, 4, patch_Filler_TextureFlatChromaKey_PtrMap, Ptr),
	V("Fill_VLTexture4", 0xc1, 4, patch_Filler_TextureFlatChromaKey_DecMapU, Raw),
	V("Fill_VLTexture4", 0xb9, 4, patch_Filler_TextureFlatChromaKey_DecMapV, Raw),
	V("Fill_VLTexture4", 0xd6, 4, patch_Filler_TextureFlatChromaKey_RepMask, Raw),
	V("Fill_VLTexture5", 0xaf, 4, patch_Filler_TextureFog_PtrMap, Ptr),
	V("Fill_VLTexture5", 0xbd, 4, patch_Filler_TextureFog_DecMapU, Raw),
	V("Fill_VLTexture5", 0xb5, 4, patch_Filler_TextureFog_DecMapV, Raw),
	V("Fill_VLTexture5", 0xcd, 4, patch_Filler_TextureFog_RepMask, Raw),
	V("Fill_VLTexture6", 0xaf, 4, patch_Filler_TextureChromaKeyFog_PtrMap, Ptr),
	V("Fill_VLTexture6", 0xbd, 4, patch_Filler_TextureChromaKeyFog_DecMapU, Raw),
	V("Fill_VLTexture6", 0xb5, 4, patch_Filler_TextureChromaKeyFog_DecMapV, Raw),
	V("Fill_VLTexture6", 0xd2, 4, patch_Filler_TextureChromaKeyFog_RepMask, Raw),
	V("Fill_VLTexture7", 0xee, 4, patch_Filler_TextureZBuf_PtrMap, Ptr),
	V("Fill_VLTexture7", 0xfb, 4, patch_Filler_TextureZBuf_DecMapU, Raw),
	V("Fill_VLTexture7", 0x103, 4, patch_Filler_TextureZBuf_DecMapV, Raw),
	V("Fill_VLTexture7", 0x116, 4, patch_Filler_TextureZBuf_RepMask, Raw),
	V("Fill_VLTexture7", 0x100, 1, patch_Filler_TextureZBuf_IntMapU, Raw),
	V("Fill_VLTexture7", 0xde, 4, patch_Filler_TextureZBuf_PtrZBuffer, Ptr),
	V("Fill_VLTexture7", 0xe8, 4, patch_Filler_TextureZBuf_PtrZBuffer1, Ptr),
	V("Fill_VLTexture7", 0x10b, 4, patch_Filler_TextureZBuf_DecZBuf, Raw),
	V("Fill_VLTexture7", 0x111, 4, patch_Filler_TextureZBuf_IntZBuf, Raw),
	V("Fill_VLTexture7", 0xf4, 4, patch_Filler_TextureZBuf_PtrLog, Ptr),
	V("Fill_VLTexture8", 0xee, 4, patch_Filler_TextureChromaKeyZBuf_PtrMap, Ptr),
	V("Fill_VLTexture8", 0xff, 4, patch_Filler_TextureChromaKeyZBuf_DecMapU, Raw),
	V("Fill_VLTexture8", 0x107, 4, patch_Filler_TextureChromaKeyZBuf_DecMapV, Raw),
	V("Fill_VLTexture8", 0x11a, 4, patch_Filler_TextureChromaKeyZBuf_RepMask, Raw),
	V("Fill_VLTexture8", 0x104, 1, patch_Filler_TextureChromaKeyZBuf_IntMapU, Raw),
	V("Fill_VLTexture8", 0xde, 4, patch_Filler_TextureChromaKeyZBuf_PtrZBuffer, Ptr),
	V("Fill_VLTexture8", 0xe8, 4, patch_Filler_TextureChromaKeyZBuf_PtrZBuffer1, Ptr),
	V("Fill_VLTexture8", 0x10f, 4, patch_Filler_TextureChromaKeyZBuf_DecZBuf, Raw),
	V("Fill_VLTexture8", 0x115, 4, patch_Filler_TextureChromaKeyZBuf_IntZBuf, Raw),
	V("Fill_VLTexture8", 0xf8, 4, patch_Filler_TextureChromaKeyZBuf_PtrLog, Ptr),
	V("Fill_VLTexture9", 0xf1, 4, patch_Filler_TextureFlatZBuf_PtrCLUT, Ptr),
	V("Fill_VLTexture9", 0xe3, 4, patch_Filler_TextureFlatZBuf_PtrMap, Ptr),
	V("Fill_VLTexture9", 0x10c, 4, patch_Filler_TextureFlatZBuf_DecMapV, Raw),
	V("Fill_VLTexture9", 0x114, 4, patch_Filler_TextureFlatZBuf_RepMask, Raw),
	V("Fill_VLTexture9", 0x109, 1, patch_Filler_TextureFlatZBuf_IntMapU, Raw),
	V("Fill_VLTexture9", 0x112, 1, patch_Filler_TextureFlatZBuf_IntMapV, Raw),
	V("Fill_VLTexture9", 0xdb, 4, patch_Filler_TextureFlatZBuf_PtrZBuffer, Ptr),
	V("Fill_VLTexture9", 0xeb, 4, patch_Filler_TextureFlatZBuf_PtrZBuffer1, Ptr),
	V("Fill_VLTexture9", 0xfd, 4, patch_Filler_TextureFlatZBuf_DecZBuf, Raw),
	V("Fill_VLTexture9", 0xf7, 4, patch_Filler_TextureFlatZBuf_PtrLog, Ptr),
	V("Fill_VLTexture9", 0x103, 4, patch_Filler_TextureFlatZBuf_DecMapUIntZBuf, Raw),
	V("Fill_VLTexture10", 0xf5, 4, patch_Filler_TextureFlatChromaKeyZBuf_PtrCLUT, Ptr),
	V("Fill_VLTexture10", 0xe3, 4, patch_Filler_TextureFlatChromaKeyZBuf_PtrMap, Ptr),
	V("Fill_VLTexture10", 0x110, 4, patch_Filler_TextureFlatChromaKeyZBuf_DecMapV, Raw),
	V("Fill_VLTexture10", 0x118, 4, patch_Filler_TextureFlatChromaKeyZBuf_RepMask, Raw),
	V("Fill_VLTexture10", 0x10d, 1, patch_Filler_TextureFlatChromaKeyZBuf_IntMapU, Raw),
	V("Fill_VLTexture10", 0x116, 1, patch_Filler_TextureFlatChromaKeyZBuf_IntMapV, Raw),
	V("Fill_VLTexture10", 0xdb, 4, patch_Filler_TextureFlatChromaKeyZBuf_PtrZBuffer, Ptr),
	V("Fill_VLTexture10", 0xef, 4, patch_Filler_TextureFlatChromaKeyZBuf_PtrZBuffer1, Ptr),
	V("Fill_VLTexture10", 0x101, 4, patch_Filler_TextureFlatChromaKeyZBuf_DecZBuf, Raw),
	V("Fill_VLTexture10", 0xfb, 4, patch_Filler_TextureFlatChromaKeyZBuf_PtrLog, Ptr),
	V("Fill_VLTexture10", 0x107, 4, patch_Filler_TextureFlatChromaKeyZBuf_DecMapUIntZBuf, Raw),
	V("Fill_VLTexture11", 0xe3, 4, patch_Filler_TextureFogZBuf_PtrMap, Ptr),
	V("Fill_VLTexture11", 0x10c, 4, patch_Filler_TextureFogZBuf_DecMapV, Raw),
	V("Fill_VLTexture11", 0x114, 4, patch_Filler_TextureFogZBuf_RepMask, Raw),
	V("Fill_VLTexture11", 0x109, 1, patch_Filler_TextureFogZBuf_IntMapU, Raw),
	V("Fill_VLTexture11", 0x112, 1, patch_Filler_TextureFogZBuf_IntMapV, Raw),
	V("Fill_VLTexture11", 0xdb, 4, patch_Filler_TextureFogZBuf_PtrZBuffer, Ptr),
	V("Fill_VLTexture11", 0xeb, 4, patch_Filler_TextureFogZBuf_PtrZBuffer1, Ptr),
	V("Fill_VLTexture11", 0xfd, 4, patch_Filler_TextureFogZBuf_DecZBuf, Raw),
	V("Fill_VLTexture11", 0xf7, 4, patch_Filler_TextureFogZBuf_PtrLog, Ptr),
	V("Fill_VLTexture11", 0x103, 4, patch_Filler_TextureFogZBuf_DecMapUIntZBuf, Raw),
	V("Fill_VLTexture12", 0xe3, 4, patch_Filler_TextureChromaKeyFogZBuf_PtrMap, Ptr),
	V("Fill_VLTexture12", 0x110, 4, patch_Filler_TextureChromaKeyFogZBuf_DecMapV, Raw),
	V("Fill_VLTexture12", 0x118, 4, patch_Filler_TextureChromaKeyFogZBuf_RepMask, Raw),
	V("Fill_VLTexture12", 0x10d, 1, patch_Filler_TextureChromaKeyFogZBuf_IntMapU, Raw),
	V("Fill_VLTexture12", 0x116, 1, patch_Filler_TextureChromaKeyFogZBuf_IntMapV, Raw),
	V("Fill_VLTexture12", 0xdb, 4, patch_Filler_TextureChromaKeyFogZBuf_PtrZBuffer, Ptr),
	V("Fill_VLTexture12", 0xef, 4, patch_Filler_TextureChromaKeyFogZBuf_PtrZBuffer1, Ptr),
	V("Fill_VLTexture12", 0x101, 4, patch_Filler_TextureChromaKeyFogZBuf_DecZBuf, Raw),
	V("Fill_VLTexture12", 0xfb, 4, patch_Filler_TextureChromaKeyFogZBuf_PtrLog, Ptr),
	V("Fill_VLTexture12", 0x107, 4, patch_Filler_TextureChromaKeyFogZBuf_DecMapUIntZBuf, Raw),
	V("Fill_VLTexture13", 0xe6, 4, patch_Filler_TextureNZW_PtrMap, Ptr),
	V("Fill_VLTexture13", 0xf3, 4, patch_Filler_TextureNZW_DecMapU, Raw),
	V("Fill_VLTexture13", 0xfb, 4, patch_Filler_TextureNZW_DecMapV, Raw),
	V("Fill_VLTexture13", 0x10e, 4, patch_Filler_TextureNZW_RepMask, Raw),
	V("Fill_VLTexture13", 0xf8, 1, patch_Filler_TextureNZW_IntMapU, Raw),
	V("Fill_VLTexture13", 0xde, 4, patch_Filler_TextureNZW_PtrZBuffer, Ptr),
	V("Fill_VLTexture13", 0x103, 4, patch_Filler_TextureNZW_DecZBuf, Raw),
	V("Fill_VLTexture13", 0x109, 4, patch_Filler_TextureNZW_IntZBuf, Raw),
	V("Fill_VLTexture13", 0xec, 4, patch_Filler_TextureNZW_PtrLog, Ptr),
	V("Fill_VLTexture14", 0xe6, 4, patch_Filler_TextureChromaKeyNZW_PtrMap, Ptr),
	V("Fill_VLTexture14", 0xf7, 4, patch_Filler_TextureChromaKeyNZW_DecMapU, Raw),
	V("Fill_VLTexture14", 0xff, 4, patch_Filler_TextureChromaKeyNZW_DecMapV, Raw),
	V("Fill_VLTexture14", 0x112, 4, patch_Filler_TextureChromaKeyNZW_RepMask, Raw),
	V("Fill_VLTexture14", 0xfc, 1, patch_Filler_TextureChromaKeyNZW_IntMapU, Raw),
	V("Fill_VLTexture14", 0xde, 4, patch_Filler_TextureChromaKeyNZW_PtrZBuffer, Ptr),
	V("Fill_VLTexture14", 0x107, 4, patch_Filler_TextureChromaKeyNZW_DecZBuf, Raw),
	V("Fill_VLTexture14", 0x10d, 4, patch_Filler_TextureChromaKeyNZW_IntZBuf, Raw),
	V("Fill_VLTexture14", 0xf0, 4, patch_Filler_TextureChromaKeyNZW_PtrLog, Ptr),
	V("Fill_VLTexture15", 0xe9, 4, patch_Filler_TextureFlatNZW_PtrCLUT, Ptr),
	V("Fill_VLTexture15", 0xe3, 4, patch_Filler_TextureFlatNZW_PtrMap, Ptr),
	V("Fill_VLTexture15", 0x104, 4, patch_Filler_TextureFlatNZW_DecMapV, Raw),
	V("Fill_VLTexture15", 0x10c, 4, patch_Filler_TextureFlatNZW_RepMask, Raw),
	V("Fill_VLTexture15", 0x101, 1, patch_Filler_TextureFlatNZW_IntMapU, Raw),
	V("Fill_VLTexture15", 0x10a, 1, patch_Filler_TextureFlatNZW_IntMapV, Raw),
	V("Fill_VLTexture15", 0xdb, 4, patch_Filler_TextureFlatNZW_PtrZBuffer, Ptr),
	V("Fill_VLTexture15", 0xf5, 4, patch_Filler_TextureFlatNZW_DecZBuf, Raw),
	V("Fill_VLTexture15", 0xef, 4, patch_Filler_TextureFlatNZW_PtrLog, Ptr),
	V("Fill_VLTexture15", 0xfb, 4, patch_Filler_TextureFlatNZW_DecMapUIntZBuf, Raw),
	V("Fill_VLTexture16", 0xed, 4, patch_Filler_TextureFlatChromaKeyNZW_PtrCLUT, Ptr),
	V("Fill_VLTexture16", 0xe3, 4, patch_Filler_TextureFlatChromaKeyNZW_PtrMap, Ptr),
	V("Fill_VLTexture16", 0x108, 4, patch_Filler_TextureFlatChromaKeyNZW_DecMapV, Raw),
	V("Fill_VLTexture16", 0x110, 4, patch_Filler_TextureFlatChromaKeyNZW_RepMask, Raw),
	V("Fill_VLTexture16", 0x105, 1, patch_Filler_TextureFlatChromaKeyNZW_IntMapU, Raw),
	V("Fill_VLTexture16", 0x10e, 1, patch_Filler_TextureFlatChromaKeyNZW_IntMapV, Raw),
	V("Fill_VLTexture16", 0xdb, 4, patch_Filler_TextureFlatChromaKeyNZW_PtrZBuffer, Ptr),
	V("Fill_VLTexture16", 0xf9, 4, patch_Filler_TextureFlatChromaKeyNZW_DecZBuf, Raw),
	V("Fill_VLTexture16", 0xf3, 4, patch_Filler_TextureFlatChromaKeyNZW_PtrLog, Ptr),
	V("Fill_VLTexture16", 0xff, 4, patch_Filler_TextureFlatChromaKeyNZW_DecMapUIntZBuf, Raw),
	V("Fill_VLTexture17", 0xe3, 4, patch_Filler_TextureFogNZW_PtrMap, Ptr),
	V("Fill_VLTexture17", 0x104, 4, patch_Filler_TextureFogNZW_DecMapV, Raw),
	V("Fill_VLTexture17", 0x10c, 4, patch_Filler_TextureFogNZW_RepMask, Raw),
	V("Fill_VLTexture17", 0x101, 1, patch_Filler_TextureFogNZW_IntMapU, Raw),
	V("Fill_VLTexture17", 0x10a, 1, patch_Filler_TextureFogNZW_IntMapV, Raw),
	V("Fill_VLTexture17", 0xdb, 4, patch_Filler_TextureFogNZW_PtrZBuffer, Ptr),
	V("Fill_VLTexture17", 0xf5, 4, patch_Filler_TextureFogNZW_DecZBuf, Raw),
	V("Fill_VLTexture17", 0xef, 4, patch_Filler_TextureFogNZW_PtrLog, Ptr),
	V("Fill_VLTexture17", 0xfb, 4, patch_Filler_TextureFogNZW_DecMapUIntZBuf, Raw),
	V("Fill_VLTexture18", 0xe3, 4, patch_Filler_TextureChromaKeyFogNZW_PtrMap, Ptr),
	V("Fill_VLTexture18", 0x108, 4, patch_Filler_TextureChromaKeyFogNZW_DecMapV, Raw),
	V("Fill_VLTexture18", 0x110, 4, patch_Filler_TextureChromaKeyFogNZW_RepMask, Raw),
	V("Fill_VLTexture18", 0x105, 1, patch_Filler_TextureChromaKeyFogNZW_IntMapU, Raw),
	V("Fill_VLTexture18", 0x10e, 1, patch_Filler_TextureChromaKeyFogNZW_IntMapV, Raw),
	V("Fill_VLTexture18", 0xdb, 4, patch_Filler_TextureChromaKeyFogNZW_PtrZBuffer, Ptr),
	V("Fill_VLTexture18", 0xf9, 4, patch_Filler_TextureChromaKeyFogNZW_DecZBuf, Raw),
	V("Fill_VLTexture18", 0xf3, 4, patch_Filler_TextureChromaKeyFogNZW_PtrLog, Ptr),
	V("Fill_VLTexture18", 0xff, 4, patch_Filler_TextureChromaKeyFogNZW_DecMapUIntZBuf, Raw),
	V("Fill_VLTextureZ1", 0x2, 4, patch_Fill_VLTextureZ1, Raw),
	V("Fill_VLTextureZ2", 0x2, 4, patch_Fill_VLTextureZ2, Raw),
	V("Fill_VLTextureZ3", 0x2, 4, patch_Fill_VLTextureZ3, Raw),
	V("Fill_VLTextureZ4", 0x2, 4, patch_Fill_VLTextureZ4, Raw),
	V("Fill_VLTextureZ5", 0x2, 4, patch_Fill_VLTextureZ5, Raw),
	V("Fill_VLTextureZ6", 0x2, 4, patch_Fill_VLTextureZ6, Raw),
	V("Fill_VLTextureZ7", 0x2, 4, patch_Fill_VLTextureZ7, Raw),
	V("Fill_VLTextureZ8", 0x2, 4, patch_Fill_VLTextureZ8, Raw),
	V("Fill_VLTextureZ9", 0x2, 4, patch_Fill_VLTextureZ9, Raw),
	V("Fill_VLTextureZ10", 0x2, 4, patch_Fill_VLTextureZ10, Raw),
	V("Fill_VLTextureZ11", 0x2, 4, patch_Fill_VLTextureZ11, Raw),
	V("Fill_VLTextureZ12", 0x2, 4, patch_Fill_VLTextureZ12, Raw),
	V("Fill_VLTextureZ13", 0x2, 4, patch_Fill_VLTextureZ13, Raw),
	V("Fill_VLTextureZ14", 0x2, 4, patch_Fill_VLTextureZ14, Raw),
	V("Fill_VLTextureZ15", 0x2, 4, patch_Fill_VLTextureZ15, Raw),
	V("Fill_VLTextureZ16", 0x2, 4, patch_Fill_VLTextureZ16, Raw),
	V("Fill_VLTextureZ17", 0x2, 4, patch_Fill_VLTextureZ17, Raw),
	V("Fill_VLTextureZ18", 0x2, 4, patch_Fill_VLTextureZ18, Raw),
	V("Fill_VLTextureZ2", 0x13e, 4, patch_Filler_TextureZFlat_PtrCLUT, Ptr),
	V("Fill_VLTextureZ2", 0x148, 4, patch_Filler_TextureZFlat_RepMask, Raw),
	V("Fill_VLTextureZ4", 0x142, 4, patch_Filler_TextureZFlatChromaKey_PtrCLUT, Ptr),
	V("Fill_VLTextureZ4", 0x14c, 4, patch_Filler_TextureZFlatChromaKey_RepMask, Raw),
	V("Fill_VLTextureZ4", 0x168, 4, patch_Filler_TextureZFlatChromaKey_RepMask1, Raw),
	V("Fill_VLTextureZ5", 0x140, 4, patch_Filler_TextureZFog_RepMask, Raw),
	V("Fill_VLTextureZ6", 0x13c, 4, patch_Filler_TextureZChromaKeyFog_RepMask, Raw),
	V("Fill_VLTextureZ7", 0x14e, 4, patch_Filler_TextureZZBuf_PtrZBuffer, Ptr),
	V("Fill_VLTextureZ7", 0x158, 4, patch_Filler_TextureZZBuf_PtrZBuffer1, Ptr),
	V("Fill_VLTextureZ7", 0x164, 4, patch_Filler_TextureZZBuf_PtrLog, Ptr),
	V("Fill_VLTextureZ7", 0x15e, 4, patch_Filler_TextureZZBuf_PtrMap, Ptr),
	V("Fill_VLTextureZ7", 0x17c, 4, patch_Filler_TextureZZBuf_IntZBuf, Raw),
	V("Fill_VLTextureZ7", 0x176, 4, patch_Filler_TextureZZBuf_DecZBuf, Raw),
	V("Fill_VLTextureZ7", 0x181, 4, patch_Filler_TextureZZBuf_RepMask, Raw),
	V("Fill_VLTextureZ8", 0x158, 4, patch_Filler_TextureZChromaKeyZBuf_PtrZBuffer, Ptr),
	V("Fill_VLTextureZ8", 0x162, 4, patch_Filler_TextureZChromaKeyZBuf_PtrZBuffer1, Ptr),
	V("Fill_VLTextureZ8", 0x168, 4, patch_Filler_TextureZChromaKeyZBuf_PtrLog, Ptr),
	V("Fill_VLTextureZ8", 0x14c, 4, patch_Filler_TextureZChromaKeyZBuf_PtrMap, Ptr),
	V("Fill_VLTextureZ8", 0x180, 4, patch_Filler_TextureZChromaKeyZBuf_IntZBuf, Raw),
	V("Fill_VLTextureZ8", 0x17a, 4, patch_Filler_TextureZChromaKeyZBuf_DecZBuf, Raw),
	V("Fill_VLTextureZ8", 0x185, 4, patch_Filler_TextureZChromaKeyZBuf_RepMask, Raw),
	V("Fill_VLTextureZ9", 0x14e, 4, patch_Filler_TextureZFlatZBuf_PtrZBuffer, Ptr),
	V("Fill_VLTextureZ9", 0x165, 4, patch_Filler_TextureZFlatZBuf_PtrZBuffer1, Ptr),
	V("Fill_VLTextureZ9", 0x197, 4, patch_Filler_TextureZFlatZBuf_PtrZBuffer2, Ptr),
	V("Fill_VLTextureZ9", 0x171, 4, patch_Filler_TextureZFlatZBuf_PtrLog, Ptr),
	V("Fill_VLTextureZ9", 0x156, 4, patch_Filler_TextureZFlatZBuf_PtrMap, Ptr),
	V("Fill_VLTextureZ9", 0x185, 4, patch_Filler_TextureZFlatZBuf_IntZBuf, Raw),
	V("Fill_VLTextureZ9", 0x1b1, 4, patch_Filler_TextureZFlatZBuf_IntZBuf2, Raw),
	V("Fill_VLTextureZ9", 0x17f, 4, patch_Filler_TextureZFlatZBuf_DecZBuf, Raw),
	V("Fill_VLTextureZ9", 0x1ab, 4, patch_Filler_TextureZFlatZBuf_DecZBuf2, Raw),
	V("Fill_VLTextureZ9", 0x18a, 4, patch_Filler_TextureZFlatZBuf_RepMask, Raw),
	V("Fill_VLTextureZ9", 0x1b6, 4, patch_Filler_TextureZFlatZBuf_RepMask2, Raw),
	V("Fill_VLTextureZ9", 0x16b, 4, patch_Filler_TextureZFlatZBuf_PtrCLUT, Ptr),
	V("Fill_VLTextureZ10", 0x15d, 4, patch_Filler_TextureZFlatChromaKeyZBuf_PtrZBuffer, Ptr),
	V("Fill_VLTextureZ10", 0x167, 4, patch_Filler_TextureZFlatChromaKeyZBuf_PtrZBuffer1, Ptr),
	V("Fill_VLTextureZ10", 0x173, 4, patch_Filler_TextureZFlatChromaKeyZBuf_PtrLog, Ptr),
	V("Fill_VLTextureZ10", 0x14c, 4, patch_Filler_TextureZFlatChromaKeyZBuf_PtrMap, Ptr),
	V("Fill_VLTextureZ10", 0x187, 4, patch_Filler_TextureZFlatChromaKeyZBuf_IntZBuf, Raw),
	V("Fill_VLTextureZ10", 0x181, 4, patch_Filler_TextureZFlatChromaKeyZBuf_DecZBuf, Raw),
	V("Fill_VLTextureZ10", 0x18c, 4, patch_Filler_TextureZFlatChromaKeyZBuf_RepMask, Raw),
	V("Fill_VLTextureZ10", 0x16d, 4, patch_Filler_TextureZFlatChromaKeyZBuf_PtrCLUT, Ptr),
	V("Fill_VLTextureZ11", 0x14e, 4, patch_Filler_TextureZFogZBuf_PtrZBuffer, Ptr),
	V("Fill_VLTextureZ11", 0x165, 4, patch_Filler_TextureZFogZBuf_PtrZBuffer1, Ptr),
	V("Fill_VLTextureZ11", 0x197, 4, patch_Filler_TextureZFogZBuf_PtrZBuffer2, Ptr),
	V("Fill_VLTextureZ11", 0x171, 4, patch_Filler_TextureZFogZBuf_PtrLog, Ptr),
	V("Fill_VLTextureZ11", 0x156, 4, patch_Filler_TextureZFogZBuf_PtrMap, Ptr),
	V("Fill_VLTextureZ11", 0x185, 4, patch_Filler_TextureZFogZBuf_IntZBuf, Raw),
	V("Fill_VLTextureZ11", 0x1b1, 4, patch_Filler_TextureZFogZBuf_IntZBuf2, Raw),
	V("Fill_VLTextureZ11", 0x17f, 4, patch_Filler_TextureZFogZBuf_DecZBuf, Raw),
	V("Fill_VLTextureZ11", 0x1ab, 4, patch_Filler_TextureZFogZBuf_DecZBuf2, Raw),
	V("Fill_VLTextureZ11", 0x18a, 4, patch_Filler_TextureZFogZBuf_RepMask, Raw),
	V("Fill_VLTextureZ11", 0x1b6, 4, patch_Filler_TextureZFogZBuf_RepMask2, Raw),
	V("Fill_VLTextureZ12", 0x15d, 4, patch_Filler_TextureZChromaKeyFogZBuf_PtrZBuffer, Ptr),
	V("Fill_VLTextureZ12", 0x167, 4, patch_Filler_TextureZChromaKeyFogZBuf_PtrZBuffer1, Ptr),
	V("Fill_VLTextureZ12", 0x173, 4, patch_Filler_TextureZChromaKeyFogZBuf_PtrLog, Ptr),
	V("Fill_VLTextureZ12", 0x14c, 4, patch_Filler_TextureZChromaKeyFogZBuf_PtrMap, Ptr),
	V("Fill_VLTextureZ12", 0x187, 4, patch_Filler_TextureZChromaKeyFogZBuf_IntZBuf, Raw),
	V("Fill_VLTextureZ12", 0x181, 4, patch_Filler_TextureZChromaKeyFogZBuf_DecZBuf, Raw),
	V("Fill_VLTextureZ12", 0x18c, 4, patch_Filler_TextureZChromaKeyFogZBuf_RepMask, Raw),
	V("Fill_VLTextureZ13", 0x14e, 4, patch_Filler_TextureZNZW_PtrZBuffer, Ptr),
	V("Fill_VLTextureZ13", 0x15c, 4, patch_Filler_TextureZNZW_PtrLog, Ptr),
	V("Fill_VLTextureZ13", 0x156, 4, patch_Filler_TextureZNZW_PtrMap, Ptr),
	V("Fill_VLTextureZ13", 0x174, 4, patch_Filler_TextureZNZW_IntZBuf, Raw),
	V("Fill_VLTextureZ13", 0x16e, 4, patch_Filler_TextureZNZW_DecZBuf, Raw),
	V("Fill_VLTextureZ13", 0x179, 4, patch_Filler_TextureZNZW_RepMask, Raw),
	V("Fill_VLTextureZ14", 0x158, 4, patch_Filler_TextureZChromaKeyNZW_PtrZBuffer, Ptr),
	V("Fill_VLTextureZ14", 0x160, 4, patch_Filler_TextureZChromaKeyNZW_PtrLog, Ptr),
	V("Fill_VLTextureZ14", 0x14c, 4, patch_Filler_TextureZChromaKeyNZW_PtrMap, Ptr),
	V("Fill_VLTextureZ14", 0x178, 4, patch_Filler_TextureZChromaKeyNZW_IntZBuf, Raw),
	V("Fill_VLTextureZ14", 0x172, 4, patch_Filler_TextureZChromaKeyNZW_DecZBuf, Raw),
	V("Fill_VLTextureZ14", 0x17d, 4, patch_Filler_TextureZChromaKeyNZW_RepMask, Raw),
	V("Fill_VLTextureZ15", 0x14e, 4, patch_Filler_TextureZFlatNZW_PtrZBuffer, Ptr),
	V("Fill_VLTextureZ15", 0x18f, 4, patch_Filler_TextureZFlatNZW_PtrZBuffer2, Ptr),
	V("Fill_VLTextureZ15", 0x169, 4, patch_Filler_TextureZFlatNZW_PtrLog, Ptr),
	V("Fill_VLTextureZ15", 0x156, 4, patch_Filler_TextureZFlatNZW_PtrMap, Ptr),
	V("Fill_VLTextureZ15", 0x17d, 4, patch_Filler_TextureZFlatNZW_IntZBuf, Raw),
	V("Fill_VLTextureZ15", 0x1a9, 4, patch_Filler_TextureZFlatNZW_IntZBuf2, Raw),
	V("Fill_VLTextureZ15", 0x177, 4, patch_Filler_TextureZFlatNZW_DecZBuf, Raw),
	V("Fill_VLTextureZ15", 0x1a3, 4, patch_Filler_TextureZFlatNZW_DecZBuf2, Raw),
	V("Fill_VLTextureZ15", 0x182, 4, patch_Filler_TextureZFlatNZW_RepMask, Raw),
	V("Fill_VLTextureZ15", 0x1ae, 4, patch_Filler_TextureZFlatNZW_RepMask2, Raw),
	V("Fill_VLTextureZ15", 0x163, 4, patch_Filler_TextureZFlatNZW_PtrCLUT, Ptr),
	V("Fill_VLTextureZ16", 0x15d, 4, patch_Filler_TextureZFlatChromaKeyNZW_PtrZBuffer, Ptr),
	V("Fill_VLTextureZ16", 0x16b, 4, patch_Filler_TextureZFlatChromaKeyNZW_PtrLog, Ptr),
	V("Fill_VLTextureZ16", 0x14c, 4, patch_Filler_TextureZFlatChromaKeyNZW_PtrMap, Ptr),
	V("Fill_VLTextureZ16", 0x17f, 4, patch_Filler_TextureZFlatChromaKeyNZW_IntZBuf, Raw),
	V("Fill_VLTextureZ16", 0x179, 4, patch_Filler_TextureZFlatChromaKeyNZW_DecZBuf, Raw),
	V("Fill_VLTextureZ16", 0x184, 4, patch_Filler_TextureZFlatChromaKeyNZW_RepMask, Raw),
	V("Fill_VLTextureZ16", 0x165, 4, patch_Filler_TextureZFlatChromaKeyNZW_PtrCLUT, Ptr),
	V("Fill_VLTextureZ17", 0x14e, 4, patch_Filler_TextureZFogNZW_PtrZBuffer, Ptr),
	V("Fill_VLTextureZ17", 0x18f, 4, patch_Filler_TextureZFogNZW_PtrZBuffer2, Ptr),
	V("Fill_VLTextureZ17", 0x169, 4, patch_Filler_TextureZFogNZW_PtrLog, Ptr),
	V("Fill_VLTextureZ17", 0x156, 4, patch_Filler_TextureZFogNZW_PtrMap, Ptr),
	V("Fill_VLTextureZ17", 0x17d, 4, patch_Filler_TextureZFogNZW_IntZBuf, Raw),
	V("Fill_VLTextureZ17", 0x1a9, 4, patch_Filler_TextureZFogNZW_IntZBuf2, Raw),
	V("Fill_VLTextureZ17", 0x177, 4, patch_Filler_TextureZFogNZW_DecZBuf, Raw),
	V("Fill_VLTextureZ17", 0x1a3, 4, patch_Filler_TextureZFogNZW_DecZBuf2, Raw),
	V("Fill_VLTextureZ17", 0x182, 4, patch_Filler_TextureZFogNZW_RepMask, Raw),
	V("Fill_VLTextureZ17", 0x1ae, 4, patch_Filler_TextureZFogNZW_RepMask2, Raw),
	V("Fill_VLTextureZ18", 0x15d, 4, patch_Filler_TextureZChromaKeyFogNZW_PtrZBuffer, Ptr),
	V("Fill_VLTextureZ18", 0x16b, 4, patch_Filler_TextureZChromaKeyFogNZW_PtrLog, Ptr),
	V("Fill_VLTextureZ18", 0x14c, 4, patch_Filler_TextureZChromaKeyFogNZW_PtrMap, Ptr),
	V("Fill_VLTextureZ18", 0x17f, 4, patch_Filler_TextureZChromaKeyFogNZW_IntZBuf, Raw),
	V("Fill_VLTextureZ18", 0x179, 4, patch_Filler_TextureZChromaKeyFogNZW_DecZBuf, Raw),
	V("Fill_VLTextureZ18", 0x184, 4, patch_Filler_TextureZChromaKeyFogNZW_RepMask, Raw),
	V("Fill_VLTextureZGouraud1", 0x2, 4, patch_Fill_VLTextureZGouraud1, Raw),
	V("Fill_VLTextureZGouraud2", 0x2, 4, patch_Fill_VLTextureZGouraud2, Raw),
	V("Fill_VLTextureZGouraud3", 0x2, 4, patch_Fill_VLTextureZGouraud3, Raw),
	V("Fill_VLTextureZGouraud4", 0x2, 4, patch_Fill_VLTextureZGouraud4, Raw),
	V("Fill_VLTextureZGouraud5", 0x2, 4, patch_Fill_VLTextureZGouraud5, Raw),
	V("Fill_VLTextureZGouraud6", 0x2, 4, patch_Fill_VLTextureZGouraud6, Raw),
	V("Fill_VLTextureZGouraud1", 0x16f, 4, patch_Filler_TextureZGouraud_PtrCLUT, Ptr),
	V("Fill_VLTextureZGouraud1", 0x182, 4, patch_Filler_TextureZGouraud_RepMask, Raw),
	V("Fill_VLTextureZGouraud1", 0x17a, 4, patch_Filler_TextureZGouraud_DecGour, Raw),
	V("Fill_VLTextureZGouraud1", 0x180, 1, patch_Filler_TextureZGouraud_IntGour, Raw),
	V("Fill_VLTextureZGouraud1", 0x160, 4, patch_Filler_TextureZGouraud_PtrMap, Ptr),
	V("Fill_VLTextureZGouraud2", 0x173, 4, patch_Filler_TextureZGouraudChromaKey_PtrCLUT, Ptr),
	V("Fill_VLTextureZGouraud2", 0x186, 4, patch_Filler_TextureZGouraudChromaKey_RepMask, Raw),
	V("Fill_VLTextureZGouraud2", 0x1ae, 4, patch_Filler_TextureZGouraudChromaKey_RepMask2, Raw),
	V("Fill_VLTextureZGouraud2", 0x17e, 4, patch_Filler_TextureZGouraudChromaKey_DecGour, Raw),
	V("Fill_VLTextureZGouraud2", 0x1a6, 4, patch_Filler_TextureZGouraudChromaKey_DecGour2, Raw),
	V("Fill_VLTextureZGouraud2", 0x184, 1, patch_Filler_TextureZGouraudChromaKey_IntGour, Raw),
	V("Fill_VLTextureZGouraud2", 0x1ac, 1, patch_Filler_TextureZGouraudChromaKey_IntGour2, Raw),
	V("Fill_VLTextureZGouraud2", 0x160, 4, patch_Filler_TextureZGouraudChromaKey_PtrMap, Ptr),
	V("Fill_VLTextureZGouraud2", 0x191, 4, patch_Filler_TextureZGouraudChromaKey_PtrMap2, Ptr),
	V("Fill_VLTextureZGouraud3", 0x194, 4, patch_Filler_TextureZGouraudZBuf_PtrCLUT, Ptr),
	V("Fill_VLTextureZGouraud3", 0x1b3, 4, patch_Filler_TextureZGouraudZBuf_RepMask, Raw),
	V("Fill_VLTextureZGouraud3", 0x1df, 4, patch_Filler_TextureZGouraudZBuf_RepMask2, Raw),
	V("Fill_VLTextureZGouraud3", 0x182, 4, patch_Filler_TextureZGouraudZBuf_PtrMap, Ptr),
	V("Fill_VLTextureZGouraud3", 0x17a, 4, patch_Filler_TextureZGouraudZBuf_PtrZBuffer, Ptr),
	V("Fill_VLTextureZGouraud3", 0x18e, 4, patch_Filler_TextureZGouraudZBuf_PtrZBuffer1, Ptr),
	V("Fill_VLTextureZGouraud3", 0x1c0, 4, patch_Filler_TextureZGouraudZBuf_PtrZBuffer2, Ptr),
	V("Fill_VLTextureZGouraud3", 0x1a8, 4, patch_Filler_TextureZGouraudZBuf_DecZBuf_AddGour, Raw),
	V("Fill_VLTextureZGouraud3", 0x1d4, 4, patch_Filler_TextureZGouraudZBuf_DecZBuf_AddGour2, Raw),
	V("Fill_VLTextureZGouraud3", 0x1ae, 4, patch_Filler_TextureZGouraudZBuf_IntZBuf, Raw),
	V("Fill_VLTextureZGouraud3", 0x1da, 4, patch_Filler_TextureZGouraudZBuf_IntZBuf2, Raw),
	V("Fill_VLTextureZGouraud3", 0x19a, 4, patch_Filler_TextureZGouraudZBuf_PtrLog, Ptr),
	V("Fill_VLTextureZGouraud4", 0x198, 4, patch_Filler_TextureZGouraudChromaKeyZBuf_PtrCLUT, Ptr),
	V("Fill_VLTextureZGouraud4", 0x1b7, 4, patch_Filler_TextureZGouraudChromaKeyZBuf_RepMask, Raw),
	V("Fill_VLTextureZGouraud4", 0x178, 4, patch_Filler_TextureZGouraudChromaKeyZBuf_PtrMap, Ptr),
	V("Fill_VLTextureZGouraud4", 0x186, 4, patch_Filler_TextureZGouraudChromaKeyZBuf_PtrZBuffer, Ptr),
	V("Fill_VLTextureZGouraud4", 0x192, 4, patch_Filler_TextureZGouraudChromaKeyZBuf_PtrZBuffer1, Ptr),
	V("Fill_VLTextureZGouraud4", 0x1ac, 4, patch_Filler_TextureZGouraudChromaKeyZBuf_DecZBuf_AddGour, Raw),
	V("Fill_VLTextureZGouraud4", 0x1b2, 4, patch_Filler_TextureZGouraudChromaKeyZBuf_IntZBuf, Raw),
	V("Fill_VLTextureZGouraud4", 0x19e, 4, patch_Filler_TextureZGouraudChromaKeyZBuf_PtrLog, Ptr),
	V("Fill_VLTextureZGouraud5", 0x18c, 4, patch_Filler_TextureZGouraudNZW_PtrCLUT, Ptr),
	V("Fill_VLTextureZGouraud5", 0x1ab, 4, patch_Filler_TextureZGouraudNZW_RepMask, Raw),
	V("Fill_VLTextureZGouraud5", 0x1d7, 4, patch_Filler_TextureZGouraudNZW_RepMask2, Raw),
	V("Fill_VLTextureZGouraud5", 0x182, 4, patch_Filler_TextureZGouraudNZW_PtrMap, Ptr),
	V("Fill_VLTextureZGouraud5", 0x17a, 4, patch_Filler_TextureZGouraudNZW_PtrZBuffer, Ptr),
	V("Fill_VLTextureZGouraud5", 0x1b8, 4, patch_Filler_TextureZGouraudNZW_PtrZBuffer2, Ptr),
	V("Fill_VLTextureZGouraud5", 0x1a0, 4, patch_Filler_TextureZGouraudNZW_DecZBuf_AddGour, Raw),
	V("Fill_VLTextureZGouraud5", 0x1cc, 4, patch_Filler_TextureZGouraudNZW_DecZBuf_AddGour2, Raw),
	V("Fill_VLTextureZGouraud5", 0x1a6, 4, patch_Filler_TextureZGouraudNZW_IntZBuf, Raw),
	V("Fill_VLTextureZGouraud5", 0x1d2, 4, patch_Filler_TextureZGouraudNZW_IntZBuf2, Raw),
	V("Fill_VLTextureZGouraud5", 0x192, 4, patch_Filler_TextureZGouraudNZW_PtrLog, Ptr),
	V("Fill_VLTextureZGouraud6", 0x190, 4, patch_Filler_TextureZGouraudChromaKeyNZW_PtrCLUT, Ptr),
	V("Fill_VLTextureZGouraud6", 0x1af, 4, patch_Filler_TextureZGouraudChromaKeyNZW_RepMask, Raw),
	V("Fill_VLTextureZGouraud6", 0x178, 4, patch_Filler_TextureZGouraudChromaKeyNZW_PtrMap, Ptr),
	V("Fill_VLTextureZGouraud6", 0x186, 4, patch_Filler_TextureZGouraudChromaKeyNZW_PtrZBuffer, Ptr),
	V("Fill_VLTextureZGouraud6", 0x1a4, 4, patch_Filler_TextureZGouraudChromaKeyNZW_DecZBuf_AddGour, Raw),
	V("Fill_VLTextureZGouraud6", 0x1aa, 4, patch_Filler_TextureZGouraudChromaKeyNZW_IntZBuf, Raw),
	V("Fill_VLTextureZGouraud6", 0x196, 4, patch_Filler_TextureZGouraudChromaKeyNZW_PtrLog, Ptr),
	V("Fill_VLTextureZFog1", 0x2, 4, patch_Fill_VLTextureZFog1, Raw),
	V("Fill_VLTextureZFog2", 0x2, 4, patch_Fill_VLTextureZFog2, Raw),
	V("Fill_VLTextureZFog3", 0x2, 4, patch_Fill_VLTextureZFog3, Raw),
	V("Fill_VLTextureZFog1", 0x171, 4, patch_Filler_TextureZFogSmooth_PtrCLUT, Ptr),
	V("Fill_VLTextureZFog1", 0x17b, 4, patch_Filler_TextureZFogSmooth_RepMask, Raw),
	V("Fill_VLTextureZFog2", 0x18b, 4, patch_Filler_TextureZFogSmoothZBuf_PtrCLUT, Ptr),
	V("Fill_VLTextureZFog2", 0x198, 4, patch_Filler_TextureZFogSmoothZBuf_RepMask, Raw),
	V("Fill_VLTextureZFog2", 0x1d1, 4, patch_Filler_TextureZFogSmoothZBuf_RepMask2, Raw),
	V("Fill_VLTextureZFog2", 0x17c, 4, patch_Filler_TextureZFogSmoothZBuf_PtrMap, Ptr),
	V("Fill_VLTextureZFog2", 0x191, 4, patch_Filler_TextureZFogSmoothZBuf_PtrLog, Ptr),
	V("Fill_VLTextureZFog2", 0x16c, 4, patch_Filler_TextureZFogSmoothZBuf_PtrZBuffer, Ptr),
	V("Fill_VLTextureZFog2", 0x176, 4, patch_Filler_TextureZFogSmoothZBuf_PtrZBuffer1, Ptr),
	V("Fill_VLTextureZFog2", 0x1b2, 4, patch_Filler_TextureZFogSmoothZBuf_PtrZBuffer2, Ptr),
	V("Fill_VLTextureZFog2", 0x19e, 4, patch_Filler_TextureZFogSmoothZBuf_DecZBuf, Raw),
	V("Fill_VLTextureZFog2", 0x1c6, 4, patch_Filler_TextureZFogSmoothZBuf_DecZBuf2, Raw),
	V("Fill_VLTextureZFog2", 0x1a4, 4, patch_Filler_TextureZFogSmoothZBuf_IntZBuf, Raw),
	V("Fill_VLTextureZFog2", 0x1cc, 4, patch_Filler_TextureZFogSmoothZBuf_IntZBuf2, Raw),
	V("Fill_VLTextureZFog3", 0x183, 4, patch_Filler_TextureZFogSmoothNZW_PtrCLUT, Ptr),
	V("Fill_VLTextureZFog3", 0x190, 4, patch_Filler_TextureZFogSmoothNZW_RepMask, Raw),
	V("Fill_VLTextureZFog3", 0x1c9, 4, patch_Filler_TextureZFogSmoothNZW_RepMask2, Raw),
	V("Fill_VLTextureZFog3", 0x174, 4, patch_Filler_TextureZFogSmoothNZW_PtrMap, Ptr),
	V("Fill_VLTextureZFog3", 0x18b, 4, patch_Filler_TextureZFogSmoothNZW_PtrLog, Ptr),
	V("Fill_VLTextureZFog3", 0x16c, 4, patch_Filler_TextureZFogSmoothNZW_PtrZBuffer, Ptr),
	V("Fill_VLTextureZFog3", 0x1aa, 4, patch_Filler_TextureZFogSmoothNZW_PtrZBuffer2, Ptr),
	V("Fill_VLTextureZFog3", 0x196, 4, patch_Filler_TextureZFogSmoothNZW_DecZBuf, Raw),
	V("Fill_VLTextureZFog3", 0x1be, 4, patch_Filler_TextureZFogSmoothNZW_DecZBuf2, Raw),
	V("Fill_VLTextureZFog3", 0x19c, 4, patch_Filler_TextureZFogSmoothNZW_IntZBuf, Raw),
	V("Fill_VLTextureZFog3", 0x1c4, 4, patch_Filler_TextureZFogSmoothNZW_IntZBuf2, Raw),
	V("Fill_VLGouraudTexture1", 0x2, 4, patch_Fill_VLGouraudTexture1, Raw),
	V("Fill_VLGouraudTexture2", 0x2, 4, patch_Fill_VLGouraudTexture2, Raw),
	V("Fill_VLGouraudTexture3", 0x2, 4, patch_Fill_VLGouraudTexture3, Raw),
	V("Fill_VLGouraudTexture4", 0x2, 4, patch_Fill_VLGouraudTexture4, Raw),
	V("Fill_VLGouraudTexture5", 0x2, 4, patch_Fill_VLGouraudTexture5, Raw),
	V("Fill_VLGouraudTexture6", 0x2, 4, patch_Fill_VLGouraudTexture6, Raw),
	V("Fill_VLGouraudTexture7", 0x2, 4, patch_Fill_VLGouraudTexture7, Raw),
	V("Fill_VLGouraudTexture8", 0x2, 4, patch_Fill_VLGouraudTexture8, Raw),
	V("Fill_VLGouraudTexture1", 0xe0, 4, patch_Filler_TextureGouraud_PtrMap, Ptr),
	V("Fill_VLGouraudTexture1", 0xf7, 4, patch_Filler_TextureGouraud_PtrCLUT, Ptr),
	V("Fill_VLGouraudTexture1", 0xe6, 4, patch_Filler_TextureGouraud_DecMapU, Raw),
	V("Fill_VLGouraudTexture1", 0xeb, 1, patch_Filler_TextureGouraud_IntMapU, Raw),
	V("Fill_VLGouraudTexture1", 0xf4, 1, patch_Filler_TextureGouraud_IntMapV, Raw),
	V("Fill_VLGouraudTexture1", 0xee, 4, patch_Filler_TextureGouraud_DecMapV_Gour, Raw),
	V("Fill_VLGouraudTexture2", 0xcb, 4, patch_Filler_TextureDither_PtrMap, Ptr),
	V("Fill_VLGouraudTexture2", 0xe2, 4, patch_Filler_TextureDither_PtrCLUT, Ptr),
	V("Fill_VLGouraudTexture2", 0xd1, 4, patch_Filler_TextureDither_DecMapU, Raw),
	V("Fill_VLGouraudTexture2", 0xd6, 1, patch_Filler_TextureDither_IntMapU, Raw),
	V("Fill_VLGouraudTexture2", 0xdf, 1, patch_Filler_TextureDither_IntMapV, Raw),
	V("Fill_VLGouraudTexture2", 0xd9, 4, patch_Filler_TextureDither_DecMapV_Gour, Raw),
	V("Fill_VLGouraudTexture2", 0xf0, 4, patch_Filler_TextureDither_RepMask, Raw),
	V("Fill_VLGouraudTexture3", 0xe0, 4, patch_Filler_TextureGouraudChromaKey_PtrMap, Ptr),
	V("Fill_VLGouraudTexture3", 0x10e, 4, patch_Filler_TextureGouraudChromaKey_PtrMap2, Ptr),
	V("Fill_VLGouraudTexture3", 0xfc, 4, patch_Filler_TextureGouraudChromaKey_PtrCLUT, Ptr),
	V("Fill_VLGouraudTexture3", 0xe6, 4, patch_Filler_TextureGouraudChromaKey_DecMapU, Raw),
	V("Fill_VLGouraudTexture3", 0x114, 4, patch_Filler_TextureGouraudChromaKey_DecMapU2, Raw),
	V("Fill_VLGouraudTexture3", 0xeb, 1, patch_Filler_TextureGouraudChromaKey_IntMapU, Raw),
	V("Fill_VLGouraudTexture3", 0x119, 1, patch_Filler_TextureGouraudChromaKey_IntMapU2, Raw),
	V("Fill_VLGouraudTexture3", 0xf4, 1, patch_Filler_TextureGouraudChromaKey_IntMapV, Raw),
	V("Fill_VLGouraudTexture3", 0x122, 1, patch_Filler_TextureGouraudChromaKey_IntMapV2, Raw),
	V("Fill_VLGouraudTexture3", 0xee, 4, patch_Filler_TextureGouraudChromaKey_DecMapV_Gour, Raw),
	V("Fill_VLGouraudTexture3", 0x11c, 4, patch_Filler_TextureGouraudChromaKey_DecMapV_Gour2, Raw),
	V("Fill_VLGouraudTexture4", 0xcb, 4, patch_Filler_TextureDitherChromaKey_PtrMap, Ptr),
	V("Fill_VLGouraudTexture4", 0x100, 4, patch_Filler_TextureDitherChromaKey_PtrMap2, Ptr),
	V("Fill_VLGouraudTexture4", 0xe7, 4, patch_Filler_TextureDitherChromaKey_PtrCLUT, Ptr),
	V("Fill_VLGouraudTexture4", 0xd1, 4, patch_Filler_TextureDitherChromaKey_DecMapU, Raw),
	V("Fill_VLGouraudTexture4", 0x106, 4, patch_Filler_TextureDitherChromaKey_DecMapU2, Raw),
	V("Fill_VLGouraudTexture4", 0xd6, 1, patch_Filler_TextureDitherChromaKey_IntMapU, Raw),
	V("Fill_VLGouraudTexture4", 0x10b, 1, patch_Filler_TextureDitherChromaKey_IntMapU2, Raw),
	V("Fill_VLGouraudTexture4", 0xdf, 1, patch_Filler_TextureDitherChromaKey_IntMapV, Raw),
	V("Fill_VLGouraudTexture4", 0x114, 1, patch_Filler_TextureDitherChromaKey_IntMapV2, Raw),
	V("Fill_VLGouraudTexture4", 0xd9, 4, patch_Filler_TextureDitherChromaKey_DecMapV_Gour, Raw),
	V("Fill_VLGouraudTexture4", 0x10e, 4, patch_Filler_TextureDitherChromaKey_DecMapV_Gour2, Raw),
	V("Fill_VLGouraudTexture4", 0xf5, 4, patch_Filler_TextureDitherChromaKey_RepMask, Raw),
	V("Fill_VLGouraudTexture4", 0x11d, 4, patch_Filler_TextureDitherChromaKey_RepMask2, Raw),
	V("Fill_VLGouraudTexture5", 0x104, 4, patch_Filler_TextureGouraudZBuf_PtrZBuffer, Ptr),
	V("Fill_VLGouraudTexture5", 0x114, 4, patch_Filler_TextureGouraudZBuf_PtrZBuffer1, Ptr),
	V("Fill_VLGouraudTexture5", 0x120, 4, patch_Filler_TextureGouraudZBuf_PtrLog, Ptr),
	V("Fill_VLGouraudTexture5", 0x10c, 4, patch_Filler_TextureGouraudZBuf_PtrMap, Ptr),
	V("Fill_VLGouraudTexture5", 0x11a, 4, patch_Filler_TextureGouraudZBuf_PtrCLUT, Ptr),
	V("Fill_VLGouraudTexture5", 0x13f, 4, patch_Filler_TextureGouraudZBuf_RepMask, Raw),
	V("Fill_VLGouraudTexture5", 0x12b, 1, patch_Filler_TextureGouraudZBuf_IntMapU, Raw),
	V("Fill_VLGouraudTexture5", 0x126, 4, patch_Filler_TextureGouraudZBuf_DecMapU, Raw),
	V("Fill_VLGouraudTexture5", 0x12e, 4, patch_Filler_TextureGouraudZBuf_DecZBuf_Gour, Raw),
	V("Fill_VLGouraudTexture5", 0x134, 4, patch_Filler_TextureGouraudZBuf_DecMapV_IntZBuf, Raw),
	V("Fill_VLGouraudTexture5", 0x13b, 1, patch_Filler_TextureGouraudZBuf_IntMapV, Raw),
	V("Fill_VLGouraudTexture6", 0x10e, 4, patch_Filler_TextureGouraudChromaKeyZBuf_PtrZBuffer, Ptr),
	V("Fill_VLGouraudTexture6", 0x118, 4, patch_Filler_TextureGouraudChromaKeyZBuf_PtrZBuffer1, Ptr),
	V("Fill_VLGouraudTexture6", 0x124, 4, patch_Filler_TextureGouraudChromaKeyZBuf_PtrLog, Ptr),
	V("Fill_VLGouraudTexture6", 0x102, 4, patch_Filler_TextureGouraudChromaKeyZBuf_PtrMap, Ptr),
	V("Fill_VLGouraudTexture6", 0x11e, 4, patch_Filler_TextureGouraudChromaKeyZBuf_PtrCLUT, Ptr),
	V("Fill_VLGouraudTexture6", 0x143, 4, patch_Filler_TextureGouraudChromaKeyZBuf_RepMask, Raw),
	V("Fill_VLGouraudTexture6", 0x12f, 1, patch_Filler_TextureGouraudChromaKeyZBuf_IntMapU, Raw),
	V("Fill_VLGouraudTexture6", 0x12a, 4, patch_Filler_TextureGouraudChromaKeyZBuf_DecMapU, Raw),
	V("Fill_VLGouraudTexture6", 0x132, 4, patch_Filler_TextureGouraudChromaKeyZBuf_DecZBuf_Gour, Raw),
	V("Fill_VLGouraudTexture6", 0x138, 4, patch_Filler_TextureGouraudChromaKeyZBuf_DecMapV_IntZBuf, Raw),
	V("Fill_VLGouraudTexture6", 0x13f, 1, patch_Filler_TextureGouraudChromaKeyZBuf_IntMapV, Raw),
	V("Fill_VLGouraudTexture7", 0x104, 4, patch_Filler_TextureGouraudNZW_PtrZBuffer, Ptr),
	V("Fill_VLGouraudTexture7", 0x118, 4, patch_Filler_TextureGouraudNZW_PtrLog, Ptr),
	V("Fill_VLGouraudTexture7", 0x10c, 4, patch_Filler_TextureGouraudNZW_PtrMap, Ptr),
	V("Fill_VLGouraudTexture7", 0x112, 4, patch_Filler_TextureGouraudNZW_PtrCLUT, Ptr),
	V("Fill_VLGouraudTexture7", 0x137, 4, patch_Filler_TextureGouraudNZW_RepMask, Raw),
	V("Fill_VLGouraudTexture7", 0x123, 1, patch_Filler_TextureGouraudNZW_IntMapU, Raw),
	V("Fill_VLGouraudTexture7", 0x11e, 4, patch_Filler_TextureGouraudNZW_DecMapU, Raw),
	V("Fill_VLGouraudTexture7", 0x126, 4, patch_Filler_TextureGouraudNZW_DecZBuf_Gour, Raw),
	V("Fill_VLGouraudTexture7", 0x12c, 4, patch_Filler_TextureGouraudNZW_DecMapV_IntZBuf, Raw),
	V("Fill_VLGouraudTexture7", 0x133, 1, patch_Filler_TextureGouraudNZW_IntMapV, Raw),
	V("Fill_VLGouraudTexture8", 0x10e, 4, patch_Filler_TextureGouraudChromaKeyNZW_PtrZBuffer, Ptr),
	V("Fill_VLGouraudTexture8", 0x11c, 4, patch_Filler_TextureGouraudChromaKeyNZW_PtrLog, Ptr),
	V("Fill_VLGouraudTexture8", 0x102, 4, patch_Filler_TextureGouraudChromaKeyNZW_PtrMap, Ptr),
	V("Fill_VLGouraudTexture8", 0x116, 4, patch_Filler_TextureGouraudChromaKeyNZW_PtrCLUT, Ptr),
	V("Fill_VLGouraudTexture8", 0x13b, 4, patch_Filler_TextureGouraudChromaKeyNZW_RepMask, Raw),
	V("Fill_VLGouraudTexture8", 0x127, 1, patch_Filler_TextureGouraudChromaKeyNZW_IntMapU, Raw),
	V("Fill_VLGouraudTexture8", 0x122, 4, patch_Filler_TextureGouraudChromaKeyNZW_DecMapU, Raw),
	V("Fill_VLGouraudTexture8", 0x12a, 4, patch_Filler_TextureGouraudChromaKeyNZW_DecZBuf_Gour, Raw),
	V("Fill_VLGouraudTexture8", 0x130, 4, patch_Filler_TextureGouraudChromaKeyNZW_DecMapV_IntZBuf, Raw),
	V("Fill_VLGouraudTexture8", 0x137, 1, patch_Filler_TextureGouraudChromaKeyNZW_IntMapV, Raw),
};

/* what a filler takes in Fill_Color */
enum
{
	Anycolor,
	Clutptr,	/* a pointer into the CLUT */
	Clutline,	/* a line of the CLUT, the color times 256 */
};

/* the fillers, by the symbol of each in the image, and their Fill_Color */
typedef struct Filler Filler;
struct Filler
{
	char	*name;
	FUNC_FILLER	*c;
	int	color;
};

static const Filler flatfillers[] = {
	{ "Filler_Flat", Filler_Flat, 0 },
	{ "Filler_Transparent", Filler_Transparent, 0 },
	{ "Filler_Trame", Filler_Trame, 0 },
	{ "Filler_FlatZBuf", Filler_FlatZBuf, 0 },
	{ "Filler_TransparentZBuf", Filler_TransparentZBuf, 0 },
	{ "Filler_TrameZBuf", Filler_TrameZBuf, 0 },
	{ "Filler_FlatNZW", Filler_FlatNZW, 0 },
	{ "Filler_TransparentNZW", Filler_TransparentNZW, 0 },
	{ "Filler_TrameNZW", Filler_TrameNZW, 0 },
	{ "Filler_FlagZBuffer", Filler_FlagZBuffer, 0 },
};

static const Filler gourfillers[] = {
	{ "Filler_Gouraud", Filler_Gouraud, 0 },
	{ "Filler_Dither", Filler_Dither, 0 },
	{ "Filler_GouraudTable", Filler_GouraudTable, 1 },
	{ "Filler_DitherTable", Filler_DitherTable, 1 },
	{ "Filler_GouraudFog", Filler_GouraudFog, 0 },
	{ "Filler_DitherFog", Filler_DitherFog, 0 },
	{ "Filler_GouraudZBuf", Filler_GouraudZBuf, 0 },
	{ "Filler_DitherZBuf", Filler_DitherZBuf, 0 },
	{ "Filler_GouraudTableZBuf", Filler_GouraudTableZBuf, 1 },
	{ "Filler_DitherTableZBuf", Filler_DitherTableZBuf, 1 },
	{ "Filler_GouraudFogZBuf", Filler_GouraudFogZBuf, 0 },
	{ "Filler_DitherFogZBuf", Filler_DitherFogZBuf, 0 },
	{ "Filler_GouraudNZW", Filler_GouraudNZW, 0 },
	{ "Filler_DitherNZW", Filler_DitherNZW, 0 },
	{ "Filler_GouraudTableNZW", Filler_GouraudTableNZW, 1 },
	{ "Filler_DitherTableNZW", Filler_DitherTableNZW, 1 },
	{ "Filler_GouraudFogNZW", Filler_GouraudFogNZW, 0 },
	{ "Filler_DitherFogNZW", Filler_DitherFogNZW, 0 },
};

static const Filler textfillers[] = {
	{ "Filler_Texture", Filler_Texture, Anycolor },
	{ "Filler_TextureFlat", Filler_TextureFlat, Clutline },
	{ "Filler_TextureChromaKey", Filler_TextureChromaKey, Anycolor },
	{ "Filler_TextureFlatChromaKey", Filler_TextureFlatChromaKey, Clutline },
	{ "Filler_TextureFog", Filler_TextureFog, Anycolor },
	{ "Filler_TextureChromaKeyFog", Filler_TextureChromaKeyFog, Anycolor },
	{ "Filler_TextureZBuf", Filler_TextureZBuf, Anycolor },
	{ "Filler_TextureChromaKeyZBuf", Filler_TextureChromaKeyZBuf, Anycolor },
	{ "Filler_TextureFlatZBuf", Filler_TextureFlatZBuf, Clutptr },
	{ "Filler_TextureFlatChromaKeyZBuf", Filler_TextureFlatChromaKeyZBuf, Clutptr },
	{ "Filler_TextureFogZBuf", Filler_TextureFogZBuf, Anycolor },
	{ "Filler_TextureChromaKeyFogZBuf", Filler_TextureChromaKeyFogZBuf, Anycolor },
	{ "Filler_TextureNZW", Filler_TextureNZW, Anycolor },
	{ "Filler_TextureChromaKeyNZW", Filler_TextureChromaKeyNZW, Anycolor },
	{ "Filler_TextureFlatNZW", Filler_TextureFlatNZW, Clutptr },
	{ "Filler_TextureFlatChromaKeyNZW", Filler_TextureFlatChromaKeyNZW, Clutptr },
	{ "Filler_TextureFogNZW", Filler_TextureFogNZW, Anycolor },
	{ "Filler_TextureChromaKeyFogNZW", Filler_TextureChromaKeyFogNZW, Anycolor },
};

static const Filler tzfillers[] = {
	{ "Filler_TextureZ", Filler_TextureZ, Anycolor },
	{ "Filler_TextureZFlat", Filler_TextureZFlat, Clutptr },
	{ "Filler_TextureZChromaKey", Filler_TextureZChromaKey, Anycolor },
	{ "Filler_TextureZFlatChromaKey", Filler_TextureZFlatChromaKey, Clutptr },
	{ "Filler_TextureZFog", Filler_TextureZFog, Anycolor },
	{ "Filler_TextureZChromaKeyFog", Filler_TextureZChromaKeyFog, Anycolor },
	{ "Filler_TextureZZBuf", Filler_TextureZZBuf, Anycolor },
	{ "Filler_TextureZChromaKeyZBuf", Filler_TextureZChromaKeyZBuf, Anycolor },
	{ "Filler_TextureZFlatZBuf", Filler_TextureZFlatZBuf, Clutptr },
	{ "Filler_TextureZFlatChromaKeyZBuf", Filler_TextureZFlatChromaKeyZBuf, Clutptr },
	{ "Filler_TextureZFogZBuf", Filler_TextureZFogZBuf, Anycolor },
	{ "Filler_TextureZChromaKeyFogZBuf", Filler_TextureZChromaKeyFogZBuf, Anycolor },
	{ "Filler_TextureZNZW", Filler_TextureZNZW, Anycolor },
	{ "Filler_TextureZChromaKeyNZW", Filler_TextureZChromaKeyNZW, Anycolor },
	{ "Filler_TextureZFlatNZW", Filler_TextureZFlatNZW, Clutptr },
	{ "Filler_TextureZFlatChromaKeyNZW", Filler_TextureZFlatChromaKeyNZW, Clutptr },
	{ "Filler_TextureZFogNZW", Filler_TextureZFogNZW, Anycolor },
	{ "Filler_TextureZChromaKeyFogNZW", Filler_TextureZChromaKeyFogNZW, Anycolor },
};

static const Filler tzgfillers[] = {
	{ "Filler_TextureZGouraud", Filler_TextureZGouraud, Anycolor },
	{ "Filler_TextureZGouraudChromaKey", Filler_TextureZGouraudChromaKey, Anycolor },
	{ "Filler_TextureZGouraudZBuf", Filler_TextureZGouraudZBuf, Anycolor },
	{ "Filler_TextureZGouraudChromaKeyZBuf", Filler_TextureZGouraudChromaKeyZBuf, Anycolor },
	{ "Filler_TextureZGouraudNZW", Filler_TextureZGouraudNZW, Anycolor },
	{ "Filler_TextureZGouraudChromaKeyNZW", Filler_TextureZGouraudChromaKeyNZW, Anycolor },
};

static const Filler tzffillers[] = {
	{ "Filler_TextureZFogSmooth", Filler_TextureZFogSmooth, Anycolor },
	{ "Filler_TextureZFogSmoothZBuf", Filler_TextureZFogSmoothZBuf, Anycolor },
	{ "Filler_TextureZFogSmoothNZW", Filler_TextureZFogSmoothNZW, Anycolor },
};

static const Filler gtexfillers[] = {
	{ "Filler_TextureGouraud", Filler_TextureGouraud, Anycolor },
	{ "Filler_TextureDither", Filler_TextureDither, Anycolor },
	{ "Filler_TextureGouraudChromaKey", Filler_TextureGouraudChromaKey, Anycolor },
	{ "Filler_TextureDitherChromaKey", Filler_TextureDitherChromaKey, Anycolor },
	{ "Filler_TextureGouraudZBuf", Filler_TextureGouraudZBuf, Anycolor },
	{ "Filler_TextureGouraudChromaKeyZBuf", Filler_TextureGouraudChromaKeyZBuf, Anycolor },
	{ "Filler_TextureGouraudNZW", Filler_TextureGouraudNZW, Anycolor },
	{ "Filler_TextureGouraudChromaKeyNZW", Filler_TextureGouraudChromaKeyNZW, Anycolor },
};

/* the fillers of each family */
static const struct
{
	const Filler	*f;
	int	n;
} families[] = {
	{ flatfillers, nelem(flatfillers) },
	{ gourfillers, nelem(gourfillers) },
	{ textfillers, nelem(textfillers) },
	{ tzfillers, nelem(tzfillers) },
	{ tzgfillers, nelem(tzgfillers) },
	{ tzffillers, nelem(tzffillers) },
	{ gtexfillers, nelem(gtexfillers) },
};

static uintptr_t
vaddr(const Var *v)
{
	return v->a;
}

/* the image's datum or site as an Id */
static Id
imgid(const Var *v)
{
	uintptr_t a;
	Id id;

	a = vaddr(v);
	switch (v->kind) {
	case Ptr:
	case Color:
		return imgptr(get32(a));
	case Fn:
		return imgcode(get32(a));
	default:
		id.what = -3;
		id.off = *(uint8_t*)a == 0xe9;
		return id;
	}
}

/* ours as an Id */
static Id
ourid(const Var *v)
{
	void *p;
	VOID_FUNC *f;
	Id id;

	switch (v->kind) {
	case Ptr:
		memcpy(&p, v->c, sizeof p);
		return ourptr(p);
	case Color:
		return ourptr((void*)Fill_Color);
	case Fn:
		memcpy(&f, v->c, sizeof f);
		return ourcode(f);
	default:
		memcpy(&f, v->c, sizeof f);
		id.what = -3;
		id.off = f != NULL;
		return id;
	}
}

static void
idprint(char *s, size_t n, Id id)
{
	if (id.what >= 0)
		snprintf(s, n, "%s+%#x", regions[id.what].name, id.off);
	else if (id.what == -2)
		snprintf(s, n, "%s%+d", codes[id.off].name, codes[id.off].off);
	else
		snprintf(s, n, "%#x", id.off);
}

/* Whether the image's datum or site and ours agree, a failure said for each one apart. */
static int
varsame(const Var *v, char *what)
{
	Id a, c;
	char sa[64], sc[64];
	uint32_t x, y;
	int i;

	if (v->kind == Raw || (v->kind == Color && !colorptr)) {
		if (same((void*)vaddr(v), v->c, v->n))
			return 1;
		if (v->n > 4) {
			for (i = 0; ((U8*)vaddr(v))[i] == ((U8*)v->c)[i]; i++)
				;
			fail("%s: %s byte %d %#x, want %#x", what, v->what, i, ((U8*)v->c)[i], ((U8*)vaddr(v))[i]);
			return 0;
		}
		x = y = 0;
		memcpy(&x, (void*)vaddr(v), v->n);
		memcpy(&y, v->c, v->n);
		fail("%s: %s %#x, want %#x", what, v->what, y, x);
		return 0;
	}
	a = imgid(v);
	c = ourid(v);
	if (same(&a, &c, sizeof c))
		return 1;
	idprint(sa, sizeof sa, a);
	idprint(sc, sizeof sc, c);
	fail("%s: %s %s, want %s", what, v->what, sc, sa);
	return 0;
}

/* Whether every datum and site agrees. */
static int
statesame(char *what)
{
	size_t i;
	int ok;

	ok = 1;
	for (i = 0; i < nelem(vars); i++)
		ok &= varsame(&vars[i], what);
	for (i = 0; i < nelem(sites); i++)
		ok &= varsame(&sites[i], what);
	return ok;
}

/*
 * The state a test starts from, the image's and ours, which it puts
 * back at its end: every datum and site, the bytes of each.
 */
static U8	*savedimg, *savedours;
static uint32_t	savedsig, savedflags;

static size_t
oursize(const Var *v)
{
	return v->nc;
}

static void
saveall(Var *t, size_t n, U8 **img, U8 **ours)
{
	size_t i;

	for (i = 0; i < n; i++) {
		memcpy(*img, (void*)vaddr(&t[i]), t[i].n);
		*img += t[i].n;
		memcpy(*ours, t[i].c, oursize(&t[i]));
		*ours += oursize(&t[i]);
	}
}

static void
restoreall(Var *t, size_t n, U8 **img, U8 **ours)
{
	size_t i;

	for (i = 0; i < n; i++) {
		memcpy((void*)vaddr(&t[i]), *img, t[i].n);
		*img += t[i].n;
		memcpy(t[i].c, *ours, oursize(&t[i]));
		*ours += oursize(&t[i]);
	}
}

/* The regions, the codes and the images' addresses, found once. */
static void
polyinit(void)
{
	VOID_FUNC *f;
	size_t i, n;
	int j;
	uintptr_t pal;

	arenainit();
	if (savedimg != NULL)
		return;
	memcpy(jumpimg, (void*)sym("Fill_PolyFast"), sizeof jumpimg);
	jumpours = patch_Fill_PolyFast;
	n = 0;
	for (i = 0; i < nelem(vars); i++) {
		vars[i].a = sym(vars[i].name) + vars[i].off;
		n += vars[i].n + oursize(&vars[i]);
	}
	for (i = 0; i < nelem(sites); i++) {
		sites[i].a = sym(sites[i].name) + sites[i].off;
		n += sites[i].n + oursize(&sites[i]);
	}
	savedimg = malloc(n);
	savedours = malloc(n);
	if (savedimg == NULL || savedours == NULL) {
		fail("out of memory");
		exit(2);
	}
	pal = sym("Fill_Logical_Palette");
	region("arena", (uintptr_t)arena, arena, (uint32_t)narena, (uint32_t)narena);
	region("TabOffLine", sym("TabOffLine"), TabOffLine, 4*MAX_SCREEN_Y_RES, 4*MAX_SCREEN_Y_RES);
	region("List_Clip_XMin", pal + 0x110, List_Clip_XMin, 256, sizeof List_Clip_XMin);
	region("List_Clip_XMax", pal + 0x210, List_Clip_XMax, 256, sizeof List_Clip_XMax);
	region("List_Clip_YMin", pal + 0x310, List_Clip_YMin, 256, sizeof List_Clip_YMin);
	region("List_Clip_YMax", pal + 0x410, List_Clip_YMax, 256, sizeof List_Clip_YMax);
	region("Jmp_XSlope", pal + 0x520, Jmp_XSlope, 104, sizeof Jmp_XSlope);
	region("Jmp_LeftSlope", pal + 0x588, Jmp_LeftSlope, 104, sizeof Jmp_LeftSlope);
	region("Jmp_XSlopeZBuf", pal + 0x5f0, Jmp_XSlopeZBuf, 104, sizeof Jmp_XSlopeZBuf);
	region("Jmp_LeftSlopeZBuf", pal + 0x658, Jmp_LeftSlopeZBuf, 104, sizeof Jmp_LeftSlopeZBuf);
	region("Jmp_XSlopeFPU", pal + 0x6c0, Jmp_XSlopeFPU, 104, sizeof Jmp_XSlopeFPU);
	region("Jmp_LeftSlopeFPU", pal + 0x728, Jmp_LeftSlopeFPU, 104, sizeof Jmp_LeftSlopeFPU);
	region("Jmp_XSlopeZBufFPU", pal + 0x790, Jmp_XSlopeZBufFPU, 104, sizeof Jmp_XSlopeZBufFPU);
	region("Jmp_LeftSlopeZBufFPU", pal + 0x7f8, Jmp_LeftSlopeZBufFPU, 104, sizeof Jmp_LeftSlopeZBufFPU);
	region("Fill_N_Table_Jumps", sym("Fill_N_Table_Jumps"), Fill_N_Table_Jumps, 104, sizeof Fill_N_Table_Jumps);
	region("Fill_Fog_Table_Jumps", sym("Fill_Fog_Table_Jumps"), Fill_Fog_Table_Jumps, 104, sizeof Fill_Fog_Table_Jumps);
	region("Fill_ZBuf_Table_Jumps", sym("Fill_ZBuf_Table_Jumps"), Fill_ZBuf_Table_Jumps, 104, sizeof Fill_ZBuf_Table_Jumps);
	region("Fill_FogZBuf_Table_Jumps", sym("Fill_FogZBuf_Table_Jumps"), Fill_FogZBuf_Table_Jumps, 104,
		sizeof Fill_FogZBuf_Table_Jumps);
	region("Fill_NZW_Table_Jumps", sym("Fill_NZW_Table_Jumps"), Fill_NZW_Table_Jumps, 104, sizeof Fill_NZW_Table_Jumps);
	region("Fill_FogNZW_Table_Jumps", sym("Fill_FogNZW_Table_Jumps"), Fill_FogNZW_Table_Jumps, 104,
		sizeof Fill_FogNZW_Table_Jumps);
	for (i = 0; i < nelem(families); i++)
		for (j = 0; j < families[i].n; j++)
			code(families[i].f[j].name, 0, (VOID_FUNC*)families[i].f[j].c);
	code("Fill_PolyClip", 11, (VOID_FUNC*)Fill_PolyClip);
	perspcode = ncodes;
	code("First_POLYTEXTUREZPatch", 0, (VOID_FUNC*)Choose_Init);
	code("First_POLYTEXTUREZPatch", 0x23, (VOID_FUNC*)Choose_Loop);
	code("First_POLYTEXTUREZPatch", 0x46, (VOID_FUNC*)Init_PerspINT);
	code("First_POLYTEXTUREZPatch", 0x9b, (VOID_FUNC*)Loop_PerspINT);
	code("First_POLYTEXTUREZPatch", 0x11d, (VOID_FUNC*)Init_PerspFPU);
	code("First_POLYTEXTUREZPatch", 0x1ce, (VOID_FUNC*)Loop_PerspFPU);
	perspfogcode = ncodes;
	code("First_POLYTEXTUREZFOGPatch", 0, (VOID_FUNC*)Choose_InitFog);
	code("First_POLYTEXTUREZFOGPatch", 0x23, (VOID_FUNC*)Choose_LoopFog);
	code("First_POLYTEXTUREZFOGPatch", 0x46, (VOID_FUNC*)Init_PerspINTFog);
	code("First_POLYTEXTUREZFOGPatch", 0xb5, (VOID_FUNC*)Loop_PerspINTFog);
	code("First_POLYTEXTUREZFOGPatch", 0x16d, (VOID_FUNC*)Init_PerspFPUFog);
	code("First_POLYTEXTUREZFOGPatch", 0x246, (VOID_FUNC*)Loop_PerspFPUFog);
	code("Fill_PolyFast", 0, (VOID_FUNC*)Fill_PolyFast);
	code("Fill_PolyFast", -2, (VOID_FUNC*)Fill_PolyMMX);
	/* Fill_PolyInit, which neither side names, as Fill_Poly holds it before its first call */
	memcpy(&f, &Fill_Poly, sizeof f);
	code("Fill_Poly", (int32_t)(get32(sym("Fill_Poly")) - (uint32_t)sym("Fill_Poly")), f);
}

/* The state the test starts from, kept, and the buffers cleared. */
static void
polysave(void)
{
	U8 *img, *ours;

	polyinit();
	memset(arena, 0, narena);
	img = savedimg;
	ours = savedours;
	saveall(vars, nelem(vars), &img, &ours);
	saveall(sites, nelem(sites), &img, &ours);
	memcpy(&savedsig, (void*)sym("ProcessorSignature"), 4);
	memcpy(&savedflags, (void*)sym("ProcessorFeatureFlags"), 4);
}

/* The state the test started from put back. */
static void
polyrestore(void)
{
	U8 *img, *ours;

	img = savedimg;
	ours = savedours;
	restoreall(vars, nelem(vars), &img, &ours);
	restoreall(sites, nelem(sites), &img, &ours);
	memcpy((void*)sym("ProcessorSignature"), &savedsig, 4);
	memcpy((void*)sym("ProcessorFeatureFlags"), &savedflags, 4);
	cpuwords(savedsig, savedflags);
}

/* the datum of ours at c */
static Var*
varof(void *c)
{
	size_t i;

	for (i = 0; i < nelem(vars); i++)
		if (vars[i].c == c)
			return &vars[i];
	fail("no datum at %p", c);
	exit(2);
}

/* A raw datum of both sides set, ours by its size. */
static void
setraw(void *c, uint32_t v)
{
	Var *d;

	d = varof(c);
	memcpy((void*)d->a, &v, d->n);
	memset(c, 0, d->nc);
	memcpy(c, &v, d->n);
}

#define SET(var, v)	setraw(&(var), (uint32_t)(v))

/* A datum of both sides set to random bytes. */
static void
setrnd(void *c)
{
	Var *d;

	d = varof(c);
	rndbytes(c, d->n);
	memcpy((void*)d->a, c, d->n);
}

/* A pointer of both sides set to p, which both share. */
static void
setptr(void *c, void *p)
{
	put32(varof(c)->a, (uint32_t)(uintptr_t)p);
	memcpy(c, &p, sizeof p);
}

#define SETP(var, p)	setptr(&(var), (p))

/*
 * The perspective's routines of both sides, Fill_Init_Perspective's and
 * Fill_Loop_Perspective's: the choosers (0), from integers (1) or on
 * the 387 (2).
 */
static void
setpersp(int k)
{
	Code *i, *l;

	i = &codes[perspcode + 2*k];
	l = &codes[perspcode + 2*k + 1];
	put32(varof(&Fill_Init_Perspective)->a, i->a);
	put32(varof(&Fill_Loop_Perspective)->a, l->a);
	Fill_Init_Perspective = (FUNC_PERSP_INIT*)i->c;
	Fill_Loop_Perspective = (FUNC_PERSP_LOOP*)l->c;
}

/* polytzf.asm's perspective's routines of both sides, as setpersp's */
static void
setperspfog(int k)
{
	Code *i, *l;

	i = &codes[perspfogcode + 2*k];
	l = &codes[perspfogcode + 2*k + 1];
	put32(varof(&Fill_Init_PerspectiveFog)->a, i->a);
	put32(varof(&Fill_Loop_PerspectiveFog)->a, l->a);
	Fill_Init_PerspectiveFog = (FUNC_PERSP_INIT*)i->c;
	Fill_Loop_PerspectiveFog = (FUNC_PERSP_LOOP*)l->c;
}

/*
 * The screen: lines of pitch at scr, TabOffLine's in both, which runs
 * on past the screen as it would, and the clipping window in it.
 */
static void
setscreen(U32 p)
{
	uint32_t i;
	uintptr_t t;

	pitch = p;
	t = varof(TabOffLine)->a;
	for (i = 0; i < MAX_SCREEN_Y_RES; i++) {
		put32(t + 4*i, i*p);
		TabOffLine[i] = i*p;
		tab[i] = i*p;
	}
	SETP(Log, scr);
	SETP(PtrZBuffer, zbuf);
}

/* a window in the screen, at times the whole of it */
static void
setclip(void)
{
	S32 x0, y0, x1, y1;

	if (rnd() % 2 == 0) {
		x0 = 0;
		y0 = 0;
		x1 = Width - 1;
		y1 = Height - 1;
	} else {
		x0 = rndin(0, Width - 2);
		x1 = rndin(x0 + 1, Width - 1);
		y0 = rndin(0, Height - 2);
		y1 = rndin(y0 + 1, Height - 1);
	}
	SET(ClipXMin, x0);
	SET(ClipXMax, x1);
	SET(ClipYMin, y0);
	SET(ClipYMax, y1);
}

/*
 * The parts of the arena a call may write, with guard bytes about them:
 * those both sides' runs start alike from and are compared on.
 */
typedef struct Part Part;
struct Part
{
	size_t	off;
	size_t	n;
};

static Part	parts[4];
static int	nparts;

/* the whole screen, the Z buffer and the points, between their guards */
static void
partsall(void)
{
	parts[0].off = 0;
	parts[0].n = (size_t)(clut - arena) - Guard;
	nparts = 1;
}

/* the screen's and the Z buffer's lines y0 to y1, a line more on each side */
static void
partslines(U32 y0, U32 y1)
{
	parts[0].off = (size_t)(scr - arena) + (y0 - 1)*pitch;
	parts[0].n = (y1 - y0 + 3)*pitch;
	parts[1].off = (size_t)((U8*)zbuf - arena) + 2*(y0 - 1)*pitch;
	parts[1].n = 2*(y1 - y0 + 3)*pitch;
	nparts = 2;
}

/*
 * A call of both: the parts snapshot, the assembly run, its parts kept
 * and the snapshot put back, ours run, then everything compared. call
 * runs the assembly when asm says so, ours otherwise.
 */
static int
both(void (*call)(int, void*), void *arg, char *what)
{
	size_t i, o, n;
	int ok, j;

	for (j = 0; j < nparts; j++)
		memcpy(snap + parts[j].off, arena + parts[j].off, parts[j].n);
	call(1, arg);
	for (j = 0; j < nparts; j++) {
		o = parts[j].off;
		memcpy(after + o, arena + o, parts[j].n);
		memcpy(arena + o, snap + o, parts[j].n);
	}
	x87reset();
	call(0, arg);
	ok = 1;
	for (j = 0; j < nparts; j++) {
		o = parts[j].off;
		n = parts[j].n;
		if (!same(after + o, arena + o, n)) {
			for (i = o; i < o + n && after[i] == arena[i]; i++)
				;
			fail("%s: %s %#x, want %#x", what, whose(i), arena[i], after[i]);
			ok = 0;
		}
	}
	ok &= statesame(what);
	ok &= fpusame(what);
	return ok;
}

/* The image's filler at sym name, called as Triangle_ReadNextEdge calls it, which returns at once. */
static void
asmfiller(char *name, U32 nblines, U32 xmin, U32 xmax)
{
	uint8_t *rne;
	uint8_t save;
	Regs r;

	rne = (uint8_t*)sym("Triangle_ReadNextEdge");
	save = *rne;
	*rne = 0xc3;
	regsinit(&r);
	r.ecx = nblines;
	r.ebx = xmin;
	r.edx = xmax;
	fpuenter();
	regcall(sym(name), &r);
	fpuleave();
	*rne = save;
}

typedef struct Fillcase Fillcase;

/* a filler's call */
struct Fillcase
{
	const Filler	*f;
	U32	nblines;
	U32	xmin;
	U32	xmax;
	U32	y0;	/* its first line on the screen */
};

static void
fillcall(int asm, void *arg)
{
	Fillcase *c;

	c = arg;
	if (asm)
		asmfiller(c->f->name, c->nblines, c->xmin, c->xmax);
	else
		c->f->c(c->nblines, c->xmin, c->xmax);
}

/* a random 32-bit value: often one of small magnitude, at times any */
static U32
rndval(U32 small)
{
	U32 v;

	if (rnd() % 8 == 0)
		return rnd();
	v = rnd() % (2*small + 1);
	return v - small;
}

/* The Z buffer's lines y0 to y1 about z, a step on either side. */
static void
zabout(U32 y0, U32 y1, U32 z)
{
	U16 *p, *e;

	e = zbuf + (y1 + 1)*pitch;
	for (p = zbuf + y0*pitch; p < e; p++)
		*p = (U16)(z + rnd()%3 - 1);
}

/*
 * A texture's repeat: often its whole, at times a power of two in each
 * way, at times any of 16 bits, as the game's are.
 */
static U32
rndmask(void)
{
	U32 v;

	v = rnd();
	switch (v % 4) {
	case 0:
		return 0xffff;
	case 1:
		return (v >> 8 & 0xff00) | (0xffu >> (v >> 16 & 7));
	case 2:
		return (0xff00u << (v >> 8 & 7) & 0xff00) | 0xff;
	default:
		return rnd() & 0xffff;
	}
}

/* The lines y0 to y1 of the screen and the Z buffer, random. */
static void
rndlines(U32 y0, U32 y1)
{
	rndbytes(scr + y0*pitch, (y1 - y0 + 1)*pitch);
	rndbytes(zbuf + y0*pitch, 2*(y1 - y0 + 1)*pitch);
}

/* The fog of polytzf.asm's fillers: its CLUT, its nearest Z and its factor. */
static void
fogcase(void)
{
	SETP(PtrCLUTFog, clut + rnd() % (Nclut - 0x10000));
	SET(Fill_ScaledFogNear, rndval(0x10000));
	SET(Fill_Fog_Factor, rndval(0x10000));
}

/*
 * A random case of a filler: its lines in the screen, their ends moving
 * by the slopes and kept on it, the triangle's first lines when first
 * says so, which the filler's first case is, as Draw_Triangle's first
 * call patches the filler's code, at times otherwise, Z and the colors
 * random, the screen's and the Z buffer's lines random.
 */
static void
fillcase(Fillcase *c, int first)
{
	U32 n, k, y0, patch, parity;
	S32 ls, rs, x0, x1, l, r, lo, hi;

	n = rnd() % 24;
	y0 = 1 + rnd() % (Height - n - 2);
	if (rnd() % 3 == 0)
		first = 1;
	for (;;) {
		x0 = rndin(0, Width << 16);
		x1 = rndin(0, Width << 16);
		ls = rndin(-4 << 16, 4 << 16);
		rs = rndin(-4 << 16, 4 << 16);
		if (rnd() % 4 == 0)
			ls = rs;
		lo = Width << 16;
		hi = 0;
		l = x0;
		r = x1;
		for (k = 0; k <= n; k++) {
			if (k > 0 || !first) {
				l += ls;
				r += rs;
			}
			if (l < lo)
				lo = l;
			if (r < lo)
				lo = r;
			if (l > hi)
				hi = l;
			if (r > hi)
				hi = r;
		}
		if (lo >= 0 && hi < (Width << 16))
			break;
	}
	rndlines(y0, y0 + n);
	c->nblines = n;
	c->xmin = (U32)x0;
	c->xmax = (U32)x1;
	c->y0 = y0;
	patch = 1;
	if (!first) {
		patch = rnd() % 4;
		if (patch == 1)
			patch = 0;
	}
	SET(Fill_Patch, patch);
	SET(Fill_LeftSlope, ls);
	SET(Fill_RightSlope, rs);
	SET(Fill_CurY, rndin(-100, Height));
	SETP(Fill_CurOffLine, scr + y0*pitch);
	colorptr = c->f->color == Clutptr;
	if (colorptr) {
		k = rnd() % (Nclut/2);
		SETP(Fill_Color, clut + k);
	} else if (c->f->color == Clutline)
		SET(Fill_Color, (rnd() & 0xff) << 8);
	else
		SET(Fill_Color, rnd());
	SETP(PtrCLUTGouraud, clut + rnd() % (Nclut/2 - 256));
	SETP(PtrMap, tex);
	SET(RepMask, rndmask());
	SET(Fill_CurMapUMin, rnd());
	SET(Fill_CurMapVMin, rnd());
	SET(Fill_MapU_LeftSlope, rndval(0x40000));
	SET(Fill_MapV_LeftSlope, rndval(0x40000));
	SET(Fill_MapU_XSlope, rndval(0x40000));
	SET(Fill_MapV_XSlope, rndval(0x40000));
	partslines(y0, y0 + n);
	setrnd(Fill_Logical_Palette);
	SET(Fill_CurGouraudMin, rnd());
	SET(Fill_Gouraud_LeftSlope, rndval(0x40000));
	SET(Fill_Gouraud_XSlope, rndval(0x40000));
	if (c->f->c == Filler_TextureZGouraud || c->f->c == Filler_TextureZGouraudChromaKey) {
		SET(Fill_CurGouraudMin, 0x400000 + (U32)Fill_CurGouraudMin % 0x800000);
		SET(Fill_Gouraud_LeftSlope, Fill_Gouraud_LeftSlope % 0x10000);
	}
	parity = rnd();
	if (rnd() % 4 != 0)
		parity %= 2;
	SET(Fill_Trame_Parity, parity);
	SET(Fill_CurZBufMin, rnd());
	SET(Fill_ZBuf_LeftSlope, rndval(0x8000));
	SET(Fill_ZBuf_XSlope, rndval(0x8000));
	if (rnd() % 4 == 0) {
		k = rnd() & 0xffff;
		SET(Fill_CurZBufMin, k << 8 | 0x80);
		SET(Fill_ZBuf_LeftSlope, 0);
		SET(Fill_ZBuf_XSlope, 0);
		zabout(y0, y0 + n, k);
	}
	SET(IsPolygonHidden, rnd() % 2);
	SET(Fill_CurWMin, rnd());
	SET(Fill_W_LeftSlope, rndval(0x40000));
	SET(Fill_W_XSlope, rndval(0x40000));
	if (rnd() % 4 == 0) {
		SET(Fill_CurWMin, rnd() % 35 - 17);
		SET(Fill_W_LeftSlope, rnd() % 3 - 1);
		SET(Fill_W_XSlope, rnd() % 3 - 1);
	}
	SET(Fill_UseFPU, rnd() % 2);
	setpersp(rnd() % 3);
	setperspfog(rnd() % 3);
	fpucw = cws[rnd() % nelem(cws)];
	fogcase();
}

/*
 * Each filler of a family alone, on random cases, then on as many
 * eighths of them more with Z 0 and flat, the Z buffer about it.
 */
static void
filltest(const Filler *f, int nf)
{
	Fillcase c;
	int j, n, ncases;

	polysave();
	setscreen(Width + rnd() % (Maxpitch - Width + 1));
	asm_SetScreenPitch(tab);
	SetScreenPitch(tab);
	rndbytes(clut, Nclut);
	rndbytes(tex, Ntex);
	ncases = exhaustive ? 20000 : 1000;
	for (j = 0; j < nf; j++) {
		c.f = &f[j];
		for (n = 0; n < ncases; n++) {
			fillcase(&c, n == 0);
			if (!both(fillcall, &c, c.f->name)) {
				fprintf(stderr, "\tfrom %u lines, x %#x to %#x\n", c.nblines, c.xmin, c.xmax);
				break;
			}
		}
	}
	for (j = 0; j < nf; j++) {
		c.f = &f[j];
		for (n = 0; n < ncases/8; n++) {
			fillcase(&c, 0);
			SET(Fill_CurZBufMin, 0);
			SET(Fill_ZBuf_LeftSlope, 0);
			SET(Fill_ZBuf_XSlope, 0);
			zabout(c.y0, c.y0 + c.nblines, 0);
			if (!both(fillcall, &c, c.f->name)) {
				fprintf(stderr, "\tfrom %u lines, x %#x to %#x, Z 0\n", c.nblines, c.xmin, c.xmax);
				break;
			}
		}
	}
	colorptr = 0;
	fpucw = 0x037f;
	polyrestore();
}

/*
 * The Z buffer along the lines of the case c, as Filler_FlagZBuffer steps
 * Z: 1 below each pixel's Z, so that the polygon shows nowhere, or where
 * at says at one pixel its Z, so that it shows there alone.
 */
static void
zalong(const Fillcase *c, int at)
{
	static U32 offs[24*Width];
	static U16 zs[24*Width];
	U32 xmin, xmax, zmin, z, f, si, sf, off, k, m;
	S32 w, j;

	xmin = c->xmin;
	xmax = c->xmax;
	zmin = (U32)Fill_CurZBufMin;
	off = (U32)(Fill_CurOffLine - scr);
	si = (U32)Fill_ZBuf_XSlope >> 8;
	sf = (U32)Fill_ZBuf_XSlope << 24;
	m = 0;
	for (k = 0; k <= c->nblines; k++) {
		if (k > 0 || Fill_Patch != 1) {
			off += pitch;
			xmin += (U32)Fill_LeftSlope;
			xmax += (U32)Fill_RightSlope;
			zmin += (U32)Fill_ZBuf_LeftSlope;
		}
		w = (S32)(xmax >> 16) - (S32)(xmin >> 16);
		z = zmin >> 8;
		f = zmin << 24;
		for (j = 0; j < w; j++) {
			offs[m] = off + (xmin >> 16) + (U32)j;
			zs[m] = (U16)z;
			zbuf[offs[m]] = (U16)(zs[m] - 1);
			m++;
			zstep(&z, &f, si, sf);
		}
	}
	if (at && m > 0) {
		k = rnd() % m;
		zbuf[offs[k]] = zs[k];
	}
}

/*
 * Filler_FlagZBuffer on cases whose Z buffer holds each pixel's Z less
 * 1, and every other case its Z at one pixel, IsPolygonHidden set
 * before: whether the polygon shows hangs on each pixel's Z.
 */
static void
flagtest(void)
{
	Fillcase c;
	int n;

	polysave();
	setscreen(Width + rnd() % (Maxpitch - Width + 1));
	asm_SetScreenPitch(tab);
	SetScreenPitch(tab);
	c.f = &flatfillers[nelem(flatfillers) - 1];
	for (n = 0; n < 1000; n++) {
		fillcase(&c, n == 0);
		zalong(&c, n % 2);
		SET(IsPolygonHidden, 1);
		if (!both(fillcall, &c, c.f->name)) {
			fprintf(stderr, "\tfrom %u lines, x %#x to %#x, the Z buffer along Z\n", c.nblines, c.xmin, c.xmax);
			break;
		}
	}
	fpucw = 0x037f;
	polyrestore();
}

static void
flatfill(void)
{
	filltest(flatfillers, nelem(flatfillers));
	flagtest();
}

static void
gourfill(void)
{
	filltest(gourfillers, nelem(gourfillers));
}

static void
textfill(void)
{
	filltest(textfillers, nelem(textfillers));
}

static void
tzfill(void)
{
	filltest(tzfillers, nelem(tzfillers));
}

static void
tzgfill(void)
{
	filltest(tzgfillers, nelem(tzgfillers));
}

static void
tzffill(void)
{
	filltest(tzffillers, nelem(tzffillers));
}

static void
gtexfill(void)
{
	filltest(gtexfillers, nelem(gtexfillers));
}

typedef struct Setcase Setcase;

/* a call of a routine that sets the library up */
struct Setcase
{
	int	which;	/* SetScreenPitch, SetFog, SetCLUT, Switch_Fillers */
	S32	a;
	S32	b;
};

static void
setcall(int asm, void *arg)
{
	Setcase *c;

	c = arg;
	switch (c->which) {
	case 0:
		if (c->a && asm)
			asm_SetScreenPitch(tab);
		else if (c->a)
			SetScreenPitch(tab);
		else if (asm)
			asm_SetScreenPitch((void*)varof(TabOffLine)->a);
		else
			SetScreenPitch(TabOffLine);
		break;
	case 1:
		if (asm)
			asm_SetFog(c->a, c->b);
		else
			SetFog(c->a, c->b);
		break;
	case 2:
		if (asm)
			asm_SetCLUT((U32)c->a);
		else
			SetCLUT((U32)c->a);
		break;
	default:
		if (asm)
			asm_Switch_Fillers((U32)c->a);
		else
			Switch_Fillers((U32)c->a);
		break;
	}
}

static void
polyset(void)
{
	static char *names[] = { "SetScreenPitch", "SetFog", "SetCLUT", "Switch_Fillers" };
	Setcase c;
	int n, ncases, failed;
	U32 line;

	polysave();
	ncases = exhaustive ? 20000 : 500;
	rndbytes(clut, Nclut);
	partsall();
	failed = 0;
	for (n = 0; n < ncases && !failed; n++) {
		setcpu(&cpus[rnd() % nelem(cpus)]);
		setscreen((U32)rndin(Width, Maxpitch));
		c.which = 0;
		c.a = (S32)(rnd() % 2);
		if (!both(setcall, &c, names[0])) {
			fprintf(stderr, "\tpitch %u, CPU %#x\n", pitch, get32(sym("ProcessorSignature")));
			failed = 1;
		}
		c.which = 1;
		c.a = (S32)rndval(0x10000);
		c.b = (S32)rnd();
		if (rnd() % 2 == 0)
			c.b = (S32)rnd() % 0x10000;
		if ((U32)c.b < 2)
			c.b = 2;
		if (!both(setcall, &c, names[1])) {
			fprintf(stderr, "\tz_near %d, z_far %d\n", c.a, c.b);
			failed = 1;
		}
		c.which = 2;
		line = rnd() % 256;
		c.a = (S32)line;
		SETP(PtrCLUTFog, clut);
		if (rnd() % 4 == 0)
			SETP(PtrTruePal, clut + (line << 8));
		else
			SETP(PtrTruePal, clut + (rnd() % 256 << 8));
		if (!both(setcall, &c, names[2])) {
			fprintf(stderr, "\tline %u\n", line);
			failed = 1;
		}
		c.which = 3;
		c.a = (S32)(rnd() % 8);
		if (!both(setcall, &c, names[3])) {
			fprintf(stderr, "\tbank %d\n", c.a);
			failed = 1;
		}
	}
	polyrestore();
}

typedef struct Polycase Polycase;

/* a polygon's call of Fill_Poly, of Fill_PolyFast unless through says so */
struct Polycase
{
	S32	type;
	S32	color;
	S32	n;
	int	through;
	S32	ret[2];	/* what ours and the assembly returned */
};

static void
polycall(int asm, void *arg)
{
	Polycase *c;
	Regs r, in;

	c = arg;
	if (!asm) {
		if (c->through)
			c->ret[0] = Fill_Poly(c->type, c->color, c->n, pts);
		else
			c->ret[0] = Fill_PolyFast(c->type, c->color, c->n, pts);
		return;
	}
	regsinit(&r);
	r.eax = (uint32_t)c->type;
	r.ebx = (uint32_t)c->color;
	r.ecx = (uint32_t)c->n;
	r.esi = (uint32_t)(uintptr_t)pts;
	in = r;
	fpuenter();
	if (c->through)
		regcall(get32(varof(&Fill_Poly)->a), &r);
	else
		regcall(sym("Fill_PolyFast"), &r);
	fpuleave();
	regsame("Fill_Poly", &r, &in, REBP);
	c->ret[1] = (S32)r.eax;
}

/* Whether both returned alike. */
static int
retsame(Polycase *c, char *what)
{
	if (same(&c->ret[1], &c->ret[0], sizeof c->ret[0]))
		return 1;
	fail("%s: returns %d, want %d", what, c->ret[0], c->ret[1]);
	return 0;
}

/*
 * The bases of a polygon's values at its points: each point's light, Z
 * and texture its base plus up to Nspan, so that their slopes from
 * integers fit idiv on the window, as the game's do.
 */
enum
{
	Nspan = 1<<14,
};

static U32	lbase, zbase, ubase, vbase, wbase;
static U32	lspan = 0x10000;	/* the lights lie under it */
static int	ledges;	/* whether the lights take the dithered types' bounds */
static int	zflat;	/* whether Z is the same at every point */

static void
rndbases(void)
{
	lbase = rnd() % (lspan - Nspan);
	zbase = rnd() % (0x10000 - Nspan);
	ubase = rnd() % (0x10000 - Nspan);
	vbase = rnd() % (0x10000 - Nspan);
	wbase = 256 + rnd() % (0x40000 - 256 - Nspan);
	ledges = rnd() % 4 == 0;
	if (ledges)
		lbase = 0;
	zflat = rnd() % 8 == 0;
}

/* the lights about the dithered types' bounds */
static const U16 lightedges[] = { 0, 255, 256, 257, 3582, 3583, 3584, 3585 };

/* a point at x, y, the rest of it random about the polygon's bases */
static void
setpt(Struc_Point *p, S32 x, S32 y)
{
	U32 v;

	p->Pt_XE = (S16)x;
	p->Pt_YE = (S16)y;
	v = rnd();
	p->Pt_MapU = (U16)(ubase + v%Nspan);
	p->Pt_MapV = (U16)(vbase + (v>>16)%Nspan);
	v = rnd();
	p->Pt_Light = (U16)(lbase + v%Nspan);
	p->Pt_ZO = (U16)(zbase + (v>>16)%Nspan);
	if (zflat)
		p->Pt_ZO = (U16)zbase;
	p->Pt_W = wbase + rnd()%Nspan;
	v = rnd();
	if (ledges && v%2 == 0)
		p->Pt_Light = lightedges[v/2 % nelem(lightedges)];
}


typedef struct Xy Xy;
struct Xy
{
	S32	x;
	S32	y;
};

/* the cross product of ab and ac, its sign the turn */
static int64_t
cross(Xy a, Xy b, Xy c)
{
	return (int64_t)(b.x - a.x)*(c.y - a.y) - (int64_t)(b.y - a.y)*(c.x - a.x);
}

static int
xycmp(const void *a, const void *b)
{
	const Xy *p, *q;

	p = a;
	q = b;
	if (p->x != q->x)
		return p->x < q->x ? -1 : 1;
	if (p->y != q->y)
		return p->y < q->y ? -1 : 1;
	return 0;
}

/* the convex hull of the n points at p into h, Andrew's monotone chain, its size */
static int
hull(Xy *p, int n, Xy *h)
{
	int i, k, t;

	qsort(p, n, sizeof p[0], xycmp);
	k = 0;
	for (i = 0; i < n; i++) {
		while (k >= 2 && cross(h[k-2], h[k-1], p[i]) <= 0)
			k--;
		h[k++] = p[i];
	}
	t = k + 1;
	for (i = n - 2; i >= 0; i--) {
		while (k >= t && cross(h[k-2], h[k-1], p[i]) <= 0)
			k--;
		h[k++] = p[i];
	}
	return k - 1;
}

/*
 * A random polygon in pts, its number of points: convex, of up to 12
 * points from the hull of random ones, anywhere about the screen and
 * crossing the window, or a triangle of any three, or a polygon of any
 * points inside the window, which clipping leaves, or a flat triangle or
 * one about it.
 */
static S32
rndpoly(void)
{
	Xy p[40], h[41];
	S32 cx, cy, rx, ry, n, i, k, m, step;

	rndbases();
	switch (rnd() % 8) {
	case 0:
		n = 3;
		for (i = 0; i < 3; i++) {
			cx = rndin(ClipXMin - 100, ClipXMax + 100);
			cy = rndin(ClipYMin - 100, ClipYMax + 100);
			setpt(&pts[i], cx, cy);
		}
		return n;
	case 1:
		n = rndin(3, 8);
		for (i = 0; i < n; i++) {
			cx = rndin(ClipXMin, ClipXMax + 1);
			cy = rndin(ClipYMin, ClipYMax);
			setpt(&pts[i], cx, cy);
		}
		return n;
	case 2:
		cx = rndin(-50, Width + 50);
		cy = rndin(-50, Height + 50);
		rx = rndin(-200, 200);
		ry = rndin(-200, 200);
		if (rnd() % 2 == 0)
			ry = 0;
		setpt(&pts[0], cx, cy);
		setpt(&pts[1], cx + rx, cy + ry);
		k = rndin(0, 4);
		m = rndin(-1, 1);
		step = rndin(-1, 1);
		setpt(&pts[2], cx + rx*k/4 + m, cy + ry*k/4 + step);
		return 3;
	default:
		break;
	}
	for (;;) {
		cx = rndin(ClipXMin - 20, ClipXMax + 20);
		cy = rndin(ClipYMin - 20, ClipYMax + 20);
		rx = rndin(1, ClipXMax - ClipXMin + 40);
		ry = rndin(1, ClipYMax - ClipYMin + 40);
		if (rnd() % 4 == 0)
			ry = rx;
		m = rndin(3, 40);
		for (i = 0; i < m; i++) {
			p[i].x = rndin(cx - rx, cx + rx);
			p[i].y = rndin(cy - ry, cy + ry);
		}
		k = hull(p, m, h);
		if (k >= 3)
			break;
	}
	n = k;
	step = 1;
	if (n > 12) {
		step = (n + 11) / 12;
		n = k / step;
	}
	if (n < 3) {
		n = 3;
		step = 1;
	}
	for (i = 0; i < n; i++)
		setpt(&pts[i], h[i*step].x, h[i*step].y);
	if (rnd() % 2 == 0)
		for (i = 0; i < n/2; i++) {
			Struc_Point t;

			t = pts[i];
			pts[i] = pts[n-1-i];
			pts[n-1-i] = t;
		}
	return n;
}

/* the points of a case, for messages */
static void
ptsdump(const Struc_Point *p, S32 n)
{
	S32 i;

	for (i = 0; i < n; i++)
		fprintf(stderr, "\tpoint %d: %d %d, map %#x %#x, light %#x, Z %#x, W %#x\n", i,
			p[i].Pt_XE, p[i].Pt_YE, p[i].Pt_MapU, p[i].Pt_MapV, p[i].Pt_Light,
			p[i].Pt_ZO, p[i].Pt_W);
}

/* the flat types, and the type of a polygon wholly hidden in the Z buffer */
static const S32 flattypes[] = { POLY_SOLID, POLY_FLAT, POLY_TRANS, POLY_TRAME, POLY_FLAG_ZBUFFER };

/* the types of light */
static const S32 gourtypes[] = { POLY_GOURAUD, POLY_DITHER, POLY_GOURAUD_TABLE, POLY_DITHER_TABLE };

/* the types of a texture */
static const S32 texttypes[] = { POLY_TEXTURE, POLY_TEXTURE_FLAT, POLY_TEXTURE_INCRUST, POLY_TEXTURE_INCRUST_FLAT };

/* the types of a texture in perspective */
static const S32 tztypes[] = { POLY_TEXTURE_Z, POLY_TEXTURE_Z_FLAT, POLY_TEXTURE_Z_INCRUST, POLY_TEXTURE_Z_INCRUST_FLAT };

/* the type of a texture in perspective in the fog */
static const S32 tzftypes[] = { POLY_TEXTURE_Z_FOG };

/* the types of a texture in perspective and in the light */
static const S32 tzgtypes[] = {
	POLY_TEXTURE_Z_GOURAUD, POLY_TEXTURE_Z_DITHER, POLY_TEXTURE_Z_INCRUST_GOURAUD, POLY_TEXTURE_Z_INCRUST_DITHER,
};

/* the types of a texture in the light */
static const S32 gtextypes[] = {
	POLY_TEXTURE_GOURAUD, POLY_TEXTURE_DITHER, POLY_TEXTURE_INCRUST_GOURAUD, POLY_TEXTURE_INCRUST_DITHER,
};

/*
 * Whether Fill_Color points into the CLUT after a polygon of the type in
 * the mode of Switch_Fillers: was, for the types that leave Fill_Color
 * as it is.
 */
static int
colorof(S32 type, S32 mode, int was)
{
	switch (type) {
	case POLY_GOURAUD_TABLE:
	case POLY_DITHER_TABLE:
		return 1;
	case POLY_TEXTURE:
	case POLY_TEXTURE_INCRUST:
	case POLY_TEXTURE_GOURAUD:
	case POLY_TEXTURE_DITHER:
	case POLY_TEXTURE_INCRUST_GOURAUD:
	case POLY_TEXTURE_INCRUST_DITHER:
		return was;
	case POLY_TEXTURE_FLAT:
	case POLY_TEXTURE_INCRUST_FLAT:
		return mode >= FILL_POLY_ZBUFFER;
	case POLY_TEXTURE_Z_FLAT:
	case POLY_TEXTURE_Z_INCRUST_FLAT:
		return 1;
	case POLY_TEXTURE_Z:
	case POLY_TEXTURE_Z_INCRUST:
	case POLY_TEXTURE_Z_GOURAUD:
	case POLY_TEXTURE_Z_DITHER:
	case POLY_TEXTURE_Z_INCRUST_GOURAUD:
	case POLY_TEXTURE_Z_INCRUST_DITHER:
	case POLY_TEXTURE_Z_FOG:
		return was;
	default:
		return 0;
	}
}

/*
 * Random polygons of the types, a case in each mode of Switch_Fillers
 * and a CPU of cpus, which SetScreenPitch reads, the 387 under one of
 * cws, Fill_ClipFlag, which each type's entry sets, every bit set
 * before.
 */
static void
polytypes(const S32 *types, int ntypes)
{
	Polycase c;
	Setcase s;
	Struc_Point orig[Npoints];
	int n, ncases;
	char what[64];

	ncases = exhaustive ? 100000 : 4000;
	setscreen((U32)rndin(Width, Maxpitch));
	rndbytes(clut, Nclut);
	rndbytes(tex, Ntex);
	partsall();
	c.through = 0;
	for (n = 0; n < ncases; n++) {
		setcpu(&cpus[rnd() % nelem(cpus)]);
		s.which = 0;
		s.a = 0;
		setcall(1, &s);
		setcall(0, &s);
		s.which = 3;
		s.a = (S32)(rnd() % 8);
		setcall(1, &s);
		setcall(0, &s);
		curmode = s.a;
		if (rnd() % 4 == 0)
			setpersp(0);
		if (rnd() % 4 == 0)
			setperspfog(0);
		fogcase();
		setclip();
		setrnd(Fill_Logical_Palette);
		SETP(PtrCLUTGouraud, clut + rnd() % (Nclut/2 - 256));
		SETP(PtrMap, tex);
		SET(RepMask, rndmask());
		c.type = types[rnd() % ntypes];
		colorptr = colorof(c.type, s.a, colorptr);
		c.color = (S32)rnd();
		c.n = rndpoly();
		rndlines(0, Height - 1);
		if (zflat)
			zabout(0, Height - 1, zbase);
		memcpy(orig, pts, sizeof orig);
		SET(Fill_ClipFlag, 0xffffffff);
		fpucw = cws[n % nelem(cws)];
		snprintf(what, sizeof what, "Fill_PolyFast, type %d, mode %d", c.type, s.a);
		if (!both(polycall, &c, what) || !retsame(&c, what)) {
			fprintf(stderr, "\tcolor %#x, control word %#x, clip %d %d %d %d, FPU %d\n",
				c.color, fpucw, ClipXMin, ClipYMin, ClipXMax, ClipYMax, Fill_UseFPU);
			ptsdump(orig, c.n);
			break;
		}
	}
	fpucw = 0x037f;
}

/*
 * Fill_Poly through Chooser for each CPU of cpus, on random polygons of
 * the types, from MMX's state on those that have it, then Fill_PolyFast
 * on a screen of another pitch, its jump to InitFillPoly_DOS, which sets
 * the pitch, put back on both sides, on an upright segment left of x 0,
 * in a clip that starts at -64, as SetClipWindow allows: a triangle of
 * no area, whose Xs the integers' slopes read as words, and on a
 * triangle whose W lie about 2^31, its texture and Z under 4, the slopes
 * from integers.
 */
static void
polychoose(const S32 *types, int ntypes)
{
	Polycase c;
	size_t j;
	S32 x;
	char what[64];

	c.through = 1;
	for (j = 0; j < nelem(cpus); j++) {
		setcpu(&cpus[j]);
		put32(varof(&Fill_Poly)->a, codes[ncodes-1].a);
		Fill_Poly = (FUNC_FILL_POLY*)codes[ncodes-1].c;
		setclip();
		SETP(PtrCLUTGouraud, clut + rnd() % (Nclut/2 - 256));
		SETP(PtrMap, tex);
		SET(RepMask, rndmask());
		c.type = types[rnd() % ntypes];
		colorptr = colorof(c.type, curmode, colorptr);
		c.color = (S32)rnd();
		c.n = rndpoly();
		rndlines(0, Height - 1);
		snprintf(what, sizeof what, "Fill_Poly on %s", cpus[j].name);
		fpummx = (cpus[j].flags & 1<<23) != 0;
		if (!both(polycall, &c, what) || !retsame(&c, what))
			ptsdump(pts, c.n);
		fpummx = 0;
	}
	setscreen(pitch == Maxpitch ? Width : pitch + 1);
	memcpy((void*)sym("Fill_PolyFast"), jumpimg, sizeof jumpimg);
	patch_Fill_PolyFast = jumpours;
	c.through = 0;
	setclip();
	c.type = types[rnd() % ntypes];
	colorptr = colorof(c.type, curmode, colorptr);
	c.color = (S32)rnd();
	c.n = rndpoly();
	rndlines(0, Height - 1);
	snprintf(what, sizeof what, "Fill_PolyFast's first call");
	if (!both(polycall, &c, what) || !retsame(&c, what))
		ptsdump(pts, c.n);
	SET(ClipXMin, -64);
	SET(ClipYMin, 0);
	SET(ClipXMax, Width - 1);
	SET(ClipYMax, Height - 1);
	SET(Fill_UseFPU, 0);
	c.type = types[rnd() % ntypes];
	colorptr = colorof(c.type, curmode, colorptr);
	c.color = (S32)rnd();
	c.n = 3;
	x = -1 - (S32)(rnd() % 64);
	for (j = 0; j < 3; j++) {
		rndbytes(&pts[j], sizeof pts[j]);
		pts[j].Pt_XE = (S16)x;
		pts[j].Pt_YE = (S16)(10 + 40*j);
	}
	rndlines(0, Height - 1);
	snprintf(what, sizeof what, "Fill_PolyFast on an upright segment left of x 0");
	if (!both(polycall, &c, what) || !retsame(&c, what))
		ptsdump(pts, c.n);
	setclip();
	SET(Fill_UseFPU, 0);
	c.type = types[rnd() % ntypes];
	colorptr = colorof(c.type, curmode, colorptr);
	c.color = (S32)rnd();
	for (j = 0; j < 3; j++) {
		rndbytes(&pts[j], sizeof pts[j]);
		pts[j].Pt_XE = (S16)(ClipXMin + (S32)(j == 1 ? 100 : 20*j) % (ClipXMax - ClipXMin + 1));
		pts[j].Pt_YE = (S16)(ClipYMin + (S32)(15*j) % (ClipYMax - ClipYMin + 1));
		pts[j].Pt_MapU = (U16)(rnd() % 4);
		pts[j].Pt_MapV = (U16)(rnd() % 4);
		pts[j].Pt_ZO = (U16)(rnd() % 4);
		pts[j].Pt_W = 0x80000000u + rnd() % 4;
	}
	rndlines(0, Height - 1);
	snprintf(what, sizeof what, "Fill_PolyFast on a triangle of W about 2^31");
	if (!both(polycall, &c, what) || !retsame(&c, what))
		ptsdump(pts, c.n);
}

static void
polyflat(void)
{
	polysave();
	polytypes(flattypes, nelem(flattypes));
	polychoose(flattypes, nelem(flattypes));
	colorptr = 0;
	polyrestore();
}

static void
polygour(void)
{
	polysave();
	polytypes(gourtypes, nelem(gourtypes));
	polychoose(gourtypes, nelem(gourtypes));
	colorptr = 0;
	polyrestore();
}

static void
polytext(void)
{
	polysave();
	polytypes(texttypes, nelem(texttypes));
	polychoose(texttypes, nelem(texttypes));
	colorptr = 0;
	polyrestore();
}

static void
polytexz(void)
{
	polysave();
	polytypes(tztypes, nelem(tztypes));
	polychoose(tztypes, nelem(tztypes));
	colorptr = 0;
	polyrestore();
}

static void
polytzg(void)
{
	polysave();
	lspan = 0x8000;
	polytypes(tzgtypes, nelem(tzgtypes));
	polychoose(tzgtypes, nelem(tzgtypes));
	lspan = 0x10000;
	colorptr = 0;
	polyrestore();
}

static void
polytzf(void)
{
	polysave();
	polytypes(tzftypes, nelem(tzftypes));
	polychoose(tzftypes, nelem(tzftypes));
	colorptr = 0;
	polyrestore();
}

/*
 * The game's bodies, BODY.HQR's: each body at rest, its groups placed
 * on their origins, turned and projected onto the screen, its polygons
 * drawn by Fill_PolyFast in a mode of Switch_Fillers on a CPU of cpus,
 * a body's polygons one call of both. A point's light comes from its
 * normal, a flat polygon's color from its face's, an environment's
 * texture coordinates from the points' normals, as the game's do.
 */

/* a little-endian word or long of the bytes at p */
static U32
le16(const U8 *p)
{
	return (U32)p[0] | (U32)p[1]<<8;
}

static U32
le32(const U8 *p)
{
	return (U32)p[0] | (U32)p[1]<<8 | (U32)p[2]<<16 | (U32)p[3]<<24;
}

/* n bytes from s, which ends at e, expanded into d, as lz.asm's ExpandLZ, min the shortest copy */
static void
expandlz(U8 *d, const U8 *s, const U8 *e, U32 n, U32 min)
{
	U8 *d0;
	U32 w, len, i, k;
	U8 flags;

	d0 = d;
	while (n > 0 && s < e) {
		flags = *s++;
		for (k = 0; k < 8 && n > 0 && s < e; k++, flags >>= 1) {
			if (flags & 1) {
				*d++ = *s++;
				n--;
				continue;
			}
			w = le16(s);
			s += 2;
			if ((U32)(d - d0) < (w >> 4) + 1)
				return;
			len = (w & 0xf) + min;
			if (len > n)
				len = n;
			for (i = 0; i < len; i++)
				d[i] = d[(S32)i - (S32)(w >> 4) - 1];
			d += len;
			n -= len;
		}
	}
}

/* the file at path, whole, its size in *n */
static U8*
readfile(char *path, U32 *n)
{
	FILE *f;
	U8 *b;
	long m;

	f = fopen(path, "rb");
	if (f == NULL)
		return NULL;
	b = NULL;
	if (fseek(f, 0, SEEK_END) == 0 && (m = ftell(f)) > 0 && fseek(f, 0, SEEK_SET) == 0) {
		b = malloc((size_t)m);
		if (b != NULL && fread(b, 1, (size_t)m, f) != (size_t)m) {
			free(b);
			b = NULL;
		}
		*n = (U32)m;
	}
	fclose(f);
	return b;
}

/* entry i of the HQR hqr of n bytes, expanded into a block of its own, its size in *size, or NULL */
static U8*
hqrentry(const U8 *hqr, U32 n, U32 i, U32 *size)
{
	U32 off, m, c, mode;
	U8 *b;

	if (4*i + 4 > n || 4*i >= le32(hqr))
		return NULL;
	off = le32(hqr + 4*i);
	if (off == 0 || off + 10 > n)
		return NULL;
	m = le32(hqr + off);
	c = le32(hqr + off + 4);
	mode = le16(hqr + off + 8);
	if (off + 10 + c > n || m == 0)
		return NULL;
	b = calloc(1, m);
	if (b == NULL)
		return NULL;
	if (mode == 0)
		memcpy(b, hqr + off + 10, c < m ? c : m);
	else
		expandlz(b, hqr + off + 10, hqr + off + 10 + c, m, mode == 1 ? 2 : 3);
	*size = m;
	return b;
}

enum
{
	Maxbodypts = 512,
	Bodytypes = 24,	/* aff_obj.inc's MAX_POLYS_TYPE, the types of a body's polygons */
	Sin1 = 16384,	/* the sines' 1 */
};

/* the sines of 16 angles, a 16th of a turn apart, 2.14 */
static const S32 sines[16] = {
	0, 6270, 11585, 15137, 16384, 15137, 11585, 6270,
	0, -6270, -11585, -15137, -16384, -15137, -11585, -6270,
};

typedef struct Bodypt Bodypt;

/* a point of a body: at rest, turned, and its light */
struct Bodypt
{
	S32	x, y, z;
	S32	nx, ny, nz;	/* its normal, turned */
	U16	light;
};

typedef struct Bodycase Bodycase;

/* a body's call: its bytes and its points, turned and projected */
struct Bodycase
{
	U8	*b;
	U32	n;
	Bodypt	p[Maxbodypts];
	Struc_Point	sp[Maxbodypts];
	U16	facelight[Maxbodypts];
	Struc_Point	scratch[4];	/* a polygon's points where it is weighed */
	S32	npts;
	U32	nfaces;	/* its faces' normals */
};

/* v turned by the angles a about Y and b about X, 2.14 */
static void
turn(S32 *x, S32 *y, S32 *z, int a, int b)
{
	S32 x1, z1, y1, z2;

	x1 = (S32)(((int64_t)*x*sines[(a+4)%16] - (int64_t)*z*sines[a]) >> 14);
	z1 = (S32)(((int64_t)*x*sines[a] + (int64_t)*z*sines[(a+4)%16]) >> 14);
	y1 = (S32)(((int64_t)*y*sines[(b+4)%16] - (int64_t)z1*sines[b]) >> 14);
	z2 = (S32)(((int64_t)*y*sines[b] + (int64_t)z1*sines[(b+4)%16]) >> 14);
	*x = x1;
	*y = y1;
	*z = z2;
}

/* a light from a normal turned, about 14 lines of the CLUT across the half facing the eye */
static U16
lightof(S32 nz)
{
	S32 l;

	l = 0x100 + (nz > 0 ? (S32)((int64_t)nz * 0xd00 >> 14) : 0);
	if (l > 0xfff)
		l = 0xfff;
	return (U16)l;
}

/*
 * The body's points at rest, its groups on their origins, turned and
 * projected about cx, cy, their lights from their normals: whether
 * they fit.
 */
static int
bodyplace(Bodycase *c, int a, int b, S32 cx, S32 cy)
{
	const U8 *h, *g, *p, *nm, *nf;
	U32 ng, np, nn, nnf, i, k, first, org;
	S32 r, dist, focal, z;

	h = c->b;
	if (c->n < 96)
		return 0;
	ng = le32(h + 32);
	g = h + le32(h + 36);
	np = le32(h + 40);
	p = h + le32(h + 44);
	nn = le32(h + 48);
	nm = h + le32(h + 52);
	nnf = le32(h + 56);
	nf = h + le32(h + 60);
	if (np == 0 || np > Maxbodypts || nnf > Maxbodypts || nn > np)
		return 0;
	r = 1;
	for (i = 0; i < 6; i++) {
		z = (S32)le32(h + 8 + 4*i);
		if (z < 0)
			z = -z;
		if (z > r)
			r = z;
	}
	first = 0;
	for (k = 0; k < ng; k++) {
		org = le16(g + 8*k + 2);
		for (i = first; i < first + le16(g + 8*k + 4) && i < np; i++) {
			c->p[i].x = (S16)le16(p + 8*i);
			c->p[i].y = (S16)le16(p + 8*i + 2);
			c->p[i].z = (S16)le16(p + 8*i + 4);
			if (k > 0 && org < i) {
				c->p[i].x += c->p[org].x;
				c->p[i].y += c->p[org].y;
				c->p[i].z += c->p[org].z;
			}
		}
		first += le16(g + 8*k + 4);
	}
	c->npts = (S32)np;
	dist = 4096 + 4*r;
	focal = 50 * dist / r;
	for (i = 0; i < np; i++) {
		turn(&c->p[i].x, &c->p[i].y, &c->p[i].z, a, b);
		c->p[i].nx = c->p[i].ny = c->p[i].nz = 0;
		if (i < nn) {
			c->p[i].nx = (S16)le16(nm + 8*i);
			c->p[i].ny = (S16)le16(nm + 8*i + 2);
			c->p[i].nz = (S16)le16(nm + 8*i + 4);
			turn(&c->p[i].nx, &c->p[i].ny, &c->p[i].nz, a, b);
		}
		c->p[i].light = lightof(-c->p[i].nz);
		z = c->p[i].z + dist;
		memset(&c->sp[i], 0, sizeof c->sp[i]);
		c->sp[i].Pt_XE = (S16)(cx + (S32)((int64_t)c->p[i].x * focal / z));
		c->sp[i].Pt_YE = (S16)(cy - (S32)((int64_t)c->p[i].y * focal / z));
		c->sp[i].Pt_ZO = (U16)z;
		c->sp[i].Pt_W = (U32)((1u<<30) / (U32)z);
		c->sp[i].Pt_Light = c->p[i].light;
	}
	c->nfaces = nnf;
	for (i = 0; i < nnf; i++) {
		S32 x, y, zz;

		x = (S16)le16(nf + 8*i);
		y = (S16)le16(nf + 8*i + 2);
		zz = (S16)le16(nf + 8*i + 4);
		turn(&x, &y, &zz, a, b);
		c->facelight[i] = lightof(-zz);
	}
	return 1;
}

/* a value of the point the slopes of the type take, the k-th of them, with its shift */
static S32
bodyval(const Struc_Point *p, S32 type, int k, int *shift)
{
	*shift = 8;
	switch (k) {
	case 0:
		return p->Pt_Light;
	case 1:
		return p->Pt_MapU;
	case 2:
		return p->Pt_MapV;
	case 3:
		return p->Pt_ZO;
	}
	*shift = 0;
	if (type < POLY_TEXTURE_Z)
		return 0;
	switch (k) {
	case 4:
		return (S32)p->Pt_W;
	case 5:
		return (S32)((uint64_t)((int64_t)p->Pt_MapU * (S32)p->Pt_W) >> 8);
	case 6:
		return (S32)((uint64_t)((int64_t)p->Pt_MapV * (S32)p->Pt_W) >> 8);
	default:
		return (S32)((uint64_t)((int64_t)p->Pt_ZO * (S32)p->Pt_W) >> 8);
	}
}

/*
 * Whether the slopes from integers of every three of the polygon's
 * points lie well within idiv's 32 bits, as the game's thin triangles
 * of real bodies at times overrun them: a value's cross with Y, 8 bits
 * more but for the texture in perspective, under 2^30 times X's, a
 * cross of X's of 0 passing, as Draw_Triangle skips such a triangle.
 */
static int
bodysafe(const Struc_Point *p, int n, S32 type)
{
	int i, j, k, v, shift;
	int64_t den, num;
	S32 vi, vj, vk;

	for (i = 0; i < n; i++)
	for (j = 0; j < n; j++)
	for (k = 0; k < n; k++) {
		if (i == j || j == k || i == k)
			continue;
		den = (int64_t)(p[j].Pt_YE - p[i].Pt_YE) * (p[k].Pt_XE - p[i].Pt_XE)
			- (int64_t)(p[k].Pt_YE - p[i].Pt_YE) * (p[j].Pt_XE - p[i].Pt_XE);
		if (den < 0)
			den = -den;
		if (den == 0)
			continue;
		for (v = 0; v < 8; v++) {
			vi = bodyval(&p[i], type, v, &shift);
			vj = bodyval(&p[j], type, v, &shift);
			vk = bodyval(&p[k], type, v, &shift);
			num = (int64_t)(p[j].Pt_YE - p[i].Pt_YE) * (S32)((U32)vk - (U32)vi)
				- (int64_t)(p[k].Pt_YE - p[i].Pt_YE) * (S32)((U32)vj - (U32)vi);
			if (num < 0)
				num = -num;
			if ((num << shift) >= den << 30)
				return 0;
		}
	}
	return 1;
}

/*
 * The polygons of the body, each drawn by the side's Fill_PolyFast, its
 * texture set on that side first, the image's 387 entered once for the
 * body, or when draw is 0 their types' effect on what Fill_Color holds,
 * in colorptr.
 */
static void
bodypolys(Bodycase *c, int asm, int draw)
{
	const U8 *h, *q, *e, *texs;
	U32 tp, nb, size, i, j, k, np, nt, handle, base;
	S32 type, color, n;
	Struc_Point *d;
	Regs r, in;

	h = c->b;
	q = h + le32(h + 68);
	e = h + le32(h + 76);
	nt = le32(h + 88);
	texs = h + le32(h + 92);
	if (q < h || e > h + c->n)
		return;
	if (asm && draw)
		fpuenter();
	while (q + 8 <= e) {
		tp = le16(q);
		nb = le16(q + 2);
		size = le32(q + 4);
		if (size < 8 || q + size > e)
			break;
		type = (S32)(tp & 0xff);
		np = tp & 0x8000 ? 4 : 3;
		if (type >= Bodytypes || nb == 0 || (size - 8) % nb != 0) {
			q += size;
			continue;
		}
		k = (size - 8) / nb;
		for (i = 0; i < nb; i++) {
			const U8 *s;

			s = q + 8 + k*i;
			d = draw ? pts : c->scratch;
			n = (S32)np;
			for (j = 0; j < np; j++) {
				U32 pi;

				pi = le16(s + 2*j);
				if (pi >= (U32)c->npts)
					pi = 0;
				d[j] = c->sp[pi];
			}
			color = (S32)(le16(s + 8) & 0xff);
			handle = 0;
			if (type == POLY_FLAT || type == POLY_TRANS || type == POLY_TRAME || type == POLY_SOLID) {
				if (type == POLY_FLAT && le16(s + 10) < c->nfaces)
					color = (S32)(((U32)color + (c->facelight[le16(s + 10)] >> 8)) & 0xff);
			} else if (type >= POLY_TEXTURE) {
				if (tp & 0x4000) {
					handle = np == 3 ? le16(s + 6) : le16(s + 14);
					for (j = 0; j < np; j++) {
						U32 pi;

						pi = le16(s + 2*j);
						if (pi >= (U32)c->npts)
							pi = 0;
						d[j].Pt_MapU = (U16)((U32)(c->p[pi].nx + Sin1) << 1);
						d[j].Pt_MapV = (U16)((U32)(c->p[pi].ny + Sin1) << 1);
					}
				} else {
					handle = np == 3 ? le16(s + 6) : le16(s + 28);
					for (j = 0; j < np; j++) {
						d[j].Pt_MapU = (U16)le16(s + 12 + 4*j);
						d[j].Pt_MapV = (U16)le16(s + 14 + 4*j);
					}
				}
			}
			if (!bodysafe(d, (int)n, type))
				continue;
			if (!draw) {
				colorptr = colorof(type, curmode, colorptr);
				continue;
			}
			base = 0;
			if (handle < nt) {
				base = le16(texs + 4*handle);
				if (asm)
					put32(varof(&RepMask)->a, le16(texs + 4*handle + 2));
				else
					RepMask = (S32)le16(texs + 4*handle + 2);
			}
			if (asm) {
				put32(varof(&PtrMap)->a, (uint32_t)(uintptr_t)(tex + base));
				regsinit(&r);
				r.eax = (uint32_t)type;
				r.ebx = (uint32_t)color;
				r.ecx = (uint32_t)n;
				r.esi = (uint32_t)(uintptr_t)pts;
				in = r;
				regcall(sym("Fill_PolyFast"), &r);
				regsame("Fill_PolyFast", &r, &in, REBP);
			} else {
				PtrMap = tex + base;
				Fill_PolyFast(type, color, n, pts);
			}
		}
		q += size;
	}
	if (asm && draw)
		fpuleave();
}

static void
bodycall(int asm, void *arg)
{
	bodypolys(arg, asm, 1);
}

/*
 * Each body of BODY.HQR, turned by angles at random about its center
 * placed near the screen's, its points at rest, in a mode of
 * Switch_Fillers at random on a CPU of cpus, the Z buffer farthest.
 */
static void
polybody(void)
{
	char path[1024], what[64];
	U8 *hqr;
	U32 n, i, nb;
	Bodycase *c;
	Setcase s;
	int a, b;
	S32 cx, cy;

	snprintf(path, sizeof path, "%s/BODY.HQR", gamedir);
	hqr = readfile(path, &n);
	c = calloc(1, sizeof *c);
	if (hqr == NULL || c == NULL || n < 4) {
		fail("%s: unreadable", path);
		free(hqr);
		free(c);
		return;
	}
	polysave();
	setscreen(Width);
	rndbytes(clut, Nclut);
	rndbytes(tex, Ntex);
	partsall();
	nb = le32(hqr)/4 - 1;
	for (i = 0; i < nb; i++) {
		c->b = hqrentry(hqr, n, i, &c->n);
		if (c->b == NULL)
			continue;
		a = (int)(rnd() % 16);
		b = (int)(rnd() % 16);
		cx = Width/2 + (S32)(rnd() % 101) - 50;
		cy = Height/2 + (S32)(rnd() % 61) - 30;
		if (!bodyplace(c, a, b, cx, cy)) {
			free(c->b);
			continue;
		}
		setcpu(&cpus[rnd() % nelem(cpus)]);
		s.which = 0;
		s.a = 0;
		setcall(1, &s);
		setcall(0, &s);
		s.which = 3;
		s.a = (S32)(rnd() % 8);
		setcall(1, &s);
		setcall(0, &s);
		curmode = s.a;
		SET(ClipXMin, 0);
		SET(ClipYMin, 0);
		SET(ClipXMax, Width - 1);
		SET(ClipYMax, Height - 1);
		setrnd(Fill_Logical_Palette);
		SETP(PtrCLUTGouraud, clut + rnd() % (Nclut/2 - 256));
		fogcase();
		if (rnd() % 4 == 0)
			setpersp(0);
		if (rnd() % 4 == 0)
			setperspfog(0);
		rndlines(0, Height - 1);
		memset(zbuf, 0xff, 2*pitch*Height);
		bodypolys(c, 0, 0);
		fpucw = cws[i % nelem(cws)];
		snprintf(what, sizeof what, "BODY.HQR body %u, mode %d", i, s.a);
		both(bodycall, c, what);
		free(c->b);
	}
	fpucw = 0x037f;
	colorptr = 0;
	polyrestore();
	free(c);
	free(hqr);
}

static void
polygtex(void)
{
	polysave();
	polytypes(gtextypes, nelem(gtextypes));
	polychoose(gtextypes, nelem(gtextypes));
	colorptr = 0;
	polyrestore();
}

/* whether idiv faults dividing n by d */
static int
divfaults(int64_t n, S32 d)
{
	int64_t q;

	if (d == 0)
		return 1;
	q = n / d;
	return q < INT32_MIN || q > INT32_MAX;
}

/* bits 8 to 39 of the word w times the long l, as EnterClip's imul, shr and shl make them */
static U32
mulw8(U32 w, S32 l)
{
	return (U32)((uint64_t)((int64_t)(S32)w * l) >> 8);
}

/*
 * Whether EnterClip's interpolation of the words u of a and v of b
 * through W, cn over den of the way, faults: its two idivs, the second
 * by the new point's W, dw.
 */
static int
perspfaults(U32 u, U32 v, const Struc_Point *a, const Struc_Point *b, S32 cn, S32 den, S32 dw)
{
	U32 la, lb;
	int64_t q;

	la = mulw8(u, (S32)a->Pt_W);
	lb = mulw8(v, (S32)b->Pt_W);
	if (divfaults((int64_t)(S32)(lb - la) * cn, den))
		return 1;
	q = (int64_t)(S32)(lb - la) * cn / den;
	return divfaults((int64_t)(S32)((U32)q + la) * 256, dw);
}

/*
 * Whether one of the assembly's idivs faults clipping a toward b by the
 * side, as Generic_ClipXMin to Generic_ClipYMax and EnterClip divide,
 * Fill_ClipFlag saying what EnterClip interpolates.
 */
static int
edgefaults(int side, const Struc_Point *a, const Struc_Point *b)
{
	U32 pa, pb, num;
	S32 den, cn, dw;
	int64_t q;

	pa = (U32)(U16)a->Pt_XE | (U32)(U16)a->Pt_YE << 16;
	pb = (U32)(U16)b->Pt_XE | (U32)(U16)b->Pt_YE << 16;
	if (side < 2) {
		den = (S32)(S16)pb - (S32)(S16)pa;
		cn = (side == 0 ? ClipXMin : ClipXMax + 1) - (S32)(S16)pa;
		num = (pb & 0xffff0000) - (pa & 0xffff0000);
	} else {
		den = ((S32)pb >> 16) - ((S32)pa >> 16);
		cn = (side == 2 ? ClipYMin : ClipYMax) - ((S32)pa >> 16);
		num = (pb << 16) - (pa << 16);
	}
	if (divfaults((int64_t)(S32)num * cn, den))
		return 1;
	if ((Fill_ClipFlag & CLIP_LIGHT) && divfaults((int64_t)((S32)b->Pt_Light - a->Pt_Light) * cn, den))
		return 1;
	if ((Fill_ClipFlag & CLIP_TEXTURE)
	&& (divfaults((int64_t)((S32)b->Pt_MapU - a->Pt_MapU) * cn, den)
	|| divfaults((int64_t)((S32)b->Pt_MapV - a->Pt_MapV) * cn, den)))
		return 1;
	if (Fill_ClipFlag & CLIP_TEXTUREZ) {
		if (divfaults((int64_t)(S32)(b->Pt_W - a->Pt_W) * cn, den))
			return 1;
		q = (int64_t)(S32)(b->Pt_W - a->Pt_W) * cn / den;
		dw = (S32)((U32)q + a->Pt_W);
		if (perspfaults(a->Pt_MapU, b->Pt_MapU, a, b, cn, den, dw)
		|| perspfaults(a->Pt_MapV, b->Pt_MapV, a, b, cn, den, dw))
			return 1;
		return (Fill_ClipFlag & CLIP_ZBUFFER) && perspfaults(a->Pt_ZO, b->Pt_ZO, a, b, cn, den, dw);
	}
	return (Fill_ClipFlag & CLIP_ZBUFFER) && divfaults((int64_t)((S32)b->Pt_ZO - a->Pt_ZO) * cn, den);
}

typedef struct Edgecase Edgecase;

/* a clipper's call of edgeclip: a toward b by the side, the new point at d */
struct Edgecase
{
	int	side;
	Struc_Point	*a;
	Struc_Point	*b;
	Struc_Point	*d;
};

static void
edgecall(int asm, void *arg)
{
	Edgecase *c;
	Regs r, in;

	c = arg;
	if (!asm) {
		Clipper_Jmp[c->side](c->a, c->b, c->d);
		return;
	}
	regsinit(&r);
	r.esi = (uint32_t)(uintptr_t)c->a;
	r.ebx = (uint32_t)(uintptr_t)c->b;
	r.edi = (uint32_t)(uintptr_t)c->d;
	in = r;
	fpuenter();
	regcall(get32(sym("Fill_Logical_Palette") + 0x100 + 4*c->side), &r);
	fpuleave();
	regsame("Clipper_Jmp", &r, &in, REBX|RECX|RESI|REDI|REBP);
}

/*
 * Points a and b of an edge across more than 32768 pixels and the clip
 * by the side, 0 ClipXMin or 1 ClipXMax, that meets it where its Y,
 * going up, lies just past a multiple of 65536 in 16.16: the edge's den
 * and Clip_Num cn of Generic_ClipXMin and Generic_ClipXMax, cn above
 * 65536 - den, and dy, |dy| times cn 1 modulo den, where rounding toward
 * 0 meets the carry into Y.
 */
static void
faredge(int side, Struc_Point *a, Struc_Point *b)
{
	S32 den, cn, xa, ya;
	int64_t t, nt, r, nr, q, x;

	for (;;) {
		den = rndin(32769, 65535);
		cn = rndin(65537 - den, den - 1);
		t = 0;
		nt = 1;
		r = den;
		nr = cn;
		while (nr != 0) {
			q = r / nr;
			x = t - q*nt;
			t = nt;
			nt = x;
			x = r - q*nr;
			r = nr;
			nr = x;
		}
		if (r == 1)
			break;
	}
	if (t < 0)
		t += den;
	xa = rndin(-32768, 32767 - den);
	ya = rndin((S32)t - 32768, 32767);
	rndbytes(a, sizeof *a);
	rndbytes(b, sizeof *b);
	a->Pt_XE = (S16)xa;
	a->Pt_YE = (S16)ya;
	b->Pt_XE = (S16)(xa + den);
	b->Pt_YE = (S16)(ya - (S32)t);
	if (side == 0)
		SET(ClipXMin, xa + cn);
	else
		SET(ClipXMax, xa + cn - 1);
}

/* a random point of a clipping: on the screen or about it, or any, its W any or the game's */
static void
rndclippt(Struc_Point *p)
{
	rndbytes(p, sizeof *p);
	if (rnd() % 2 == 0) {
		p->Pt_XE = (S16)rndin(-400, Width + 400);
		p->Pt_YE = (S16)rndin(-400, Height + 400);
	}
	switch (rnd() % 4) {
	case 0:
		p->Pt_W = (U32)rndin(1, 1<<18);
		break;
	case 1:
		p->Pt_W = 0x80000000u + (U32)rndin(-2, 2);
		break;
	default:
		break;
	}
}

/*
 * poly.asm's clippers, Generic_ClipXMin to Generic_ClipYMax, through
 * Clipper_Jmp: a random point toward another by a random side of a
 * random window, Fill_ClipFlag each type's or any bits, W any of 32 bits
 * among them, kept from the assembly where its idiv faults. Then edges
 * across more than 32768 pixels that the X sides meet where Y carries.
 */
static void
edgeclip(void)
{
	static const U32 flags[] = {
		CLIP_FLAT, CLIP_FLAT + CLIP_LIGHT, CLIP_FLAT + CLIP_TEXTURE, CLIP_FLAT + CLIP_TEXTURE + CLIP_LIGHT,
		CLIP_FLAT + CLIP_TEXTUREZ, CLIP_FLAT + CLIP_TEXTUREZ + CLIP_LIGHT, CLIP_FLAT + CLIP_ZBUFFER,
		CLIP_FLAT + CLIP_LIGHT + CLIP_ZBUFFER, CLIP_FLAT + CLIP_TEXTURE + CLIP_ZBUFFER,
		CLIP_FLAT + CLIP_TEXTUREZ + CLIP_ZBUFFER, CLIP_FLAT + CLIP_TEXTUREZ + CLIP_LIGHT + CLIP_ZBUFFER,
	};
	static char *names[] = { "Generic_ClipXMin", "Generic_ClipXMax", "Generic_ClipYMin", "Generic_ClipYMax" };
	Edgecase c;
	int n, ncases;

	polysave();
	parts[0].off = (size_t)((U8*)pts - arena) - Guard;
	parts[0].n = 3*sizeof *pts + 2*Guard;
	nparts = 1;
	c.a = &pts[0];
	c.b = &pts[1];
	c.d = &pts[2];
	ncases = exhaustive ? 2000000 : 200000;
	for (n = 0; n < ncases; n++) {
		c.side = n % 4;
		setclip();
		if (rnd() % 8 == 0)
			SET(Fill_ClipFlag, rnd());
		else
			SET(Fill_ClipFlag, flags[rnd() % nelem(flags)]);
		rndclippt(c.a);
		rndclippt(c.b);
		rndbytes(c.d, sizeof *c.d);
		if (edgefaults(c.side, c.a, c.b))
			continue;
		if (!both(edgecall, &c, names[c.side])) {
			fprintf(stderr, "\tFill_ClipFlag %#x\n", Fill_ClipFlag);
			ptsdump(pts, 3);
			break;
		}
	}
	for (n = 0; n < ncases/8; n++) {
		c.side = n % 2;
		SET(Fill_ClipFlag, CLIP_FLAT);
		faredge(c.side, c.a, c.b);
		rndbytes(c.d, sizeof *c.d);
		if (edgefaults(c.side, c.a, c.b))
			continue;
		if (!both(edgecall, &c, names[c.side])) {
			fprintf(stderr, "\tan edge across more than 32768 pixels\n");
			ptsdump(pts, 3);
			break;
		}
	}
	polyrestore();
}

static void	testvue(void), clipperz(void), sphere(void), line(void);

Test apolytests[] = {
	{ "polyset", polyset, NULL },
	{ "flatfill", flatfill, NULL },
	{ "polyflat", polyflat, NULL },
	{ "gourfill", gourfill, NULL },
	{ "polygour", polygour, NULL },
	{ "textfill", textfill, NULL },
	{ "polytext", polytext, NULL },
	{ "tzfill", tzfill, NULL },
	{ "polytexz", polytexz, NULL },
	{ "tzgfill", tzgfill, NULL },
	{ "polytzg", polytzg, NULL },
	{ "tzffill", tzffill, NULL },
	{ "polytzf", polytzf, NULL },
	{ "polybody", polybody, "BODY.HQR" },
	{ "gtexfill", gtexfill, NULL },
	{ "polygtex", polygtex, NULL },
	{ "edgeclip", edgeclip, NULL },
	{ "testvue", testvue, NULL },
	{ "clipperz", clipperz, NULL },
	{ "sphere", sphere, NULL },
	{ "line", line, NULL },
};
int napolytests = nelem(apolytests);

#include <polygon/testvue.h>
#include <polygon/clipperz.h>
#include <svga/fil_line.h>

/*
 * The tests of testvue*.asm, polyclip.asm, polydisc.asm and
 * polyline.asm:
 *
 *	testvue	TestVuePolyI, F and M on random triangles: anywhere in
 *		the points' range, on the screen, flat, and about flat with
 *		products far above their difference, F under each control
 *		word of cws, then TestVuePoly through Chooser for each CPU
 *		of cpus
 *	clipperz	ClipperZ on random polygons of 1 to 16 vertices about
 *		the plane, on it and far off it, at times of any Z but those
 *		on which Clipping_Z faults, in each half space, for a CPU of
 *		cpus each, Clip_Funct at times its Init_Clip again, under
 *		random control words, at times the MMX registers full, then
 *		ours alone on the counts the C turns back
 *	sphere	Fill_Sphere on random discs about the window, from a point
 *		to wider than the screen, of each type and mode, in random
 *		windows, crossed ones among them, and Z buffers, at times on
 *		its Z, and each line of polydisc.asm alone on random ends
 *	line	Line, LineZBuf, LineZBufNZW and Line_A in each mode on
 *		random lines about the window and far off it, horizontal,
 *		vertical, of a point, or ending on its edges, in random
 *		windows, colors and Z buffers, about Z or across it, at times
 *		on a ScreenPitch of 0, which steps a line along its first row,
 *		then in each mode the lines along each axis whose ends lie a
 *		step before the window, on its edges, in its middle and a step
 *		past it
 */

/* the forms testvue.h leaves undeclared */
Func_TestVuePoly	TestVuePolyF, TestVuePolyM;

/* polyclip.asm's clipper of the CPU */
typedef void	Func_ClipZ(STRUC_CLIPVERTEX*, STRUC_CLIPVERTEX*, STRUC_CLIPVERTEX*, S32);
extern Func_ClipZ	*Clip_Funct;

/* polydisc.asm's lines and data, and the Z its assembly takes in EDI */
typedef void	Func_SphLine(S32);
Func_SphLine	Sph_Line_Flat, Sph_Line_FlatZBuf, Sph_Line_FlatNZW, Sph_Line_Transp;
extern S32	Z_Value, Sph_YMin, Sph_YMax, Sph_XMin, Sph_XMax, Fill_Sphere_Z;
extern U8	Sph_Coul;

/* polyline.asm's lines, data and sites */
void	LineZBufNZW(S32, S32, S32, S32, S32, S32, S32);
void	LineZBuf(S32, S32, S32, S32, S32, S32, S32);
void	Line_A(S32, S32, S32, S32, S32, S32, S32);
extern U32	Z1, Z2, DZ, s_eax, s_ebx, s_ecx, s_edx, s_esi, s_edi, s_ebp;
extern U8	patch_Line_A_ColorX, patch_Line_A_ColorY;
extern U32	patch_Line_ZBuffer_DY, patch_Line_ZBuffer_DX, patch_Line_ZBuffer_DX1, patch_Line_ZBuffer_Line;
extern U32	patch_Line_ZBuffer_DZ, patch_Line_ZBuffer_IZ;
extern U8	*patch_Line_ZBuffer_PtrLog;
extern U16	*patch_Line_ZBuffer_PtrZBuf, *patch_Line_ZBuffer_PtrZBuf1;
extern U32	patch_Line_ZBuffer_YDX, patch_Line_ZBuffer_YDY, patch_Line_ZBuffer_YDY1, patch_Line_ZBuffer_Row;
extern U32	patch_Line_ZBuffer_YDZ, patch_Line_ZBuffer_YIZ;
extern U8	*patch_Line_ZBuffer_YPtrLog;
extern U16	*patch_Line_ZBuffer_YPtrZBuf, *patch_Line_ZBuffer_YPtrZBuf1;
extern U32	patch_Line_ZBuffer_NZW_DY, patch_Line_ZBuffer_NZW_DX, patch_Line_ZBuffer_NZW_DX1;
extern U32	patch_Line_ZBuffer_NZW_Line, patch_Line_ZBuffer_NZW_DZ, patch_Line_ZBuffer_NZW_IZ;
extern U8	*patch_Line_ZBuffer_NZW_PtrLog;
extern U16	*patch_Line_ZBuffer_NZW_PtrZBuf;
extern U32	patch_Line_ZBuffer_NZW_YDX, patch_Line_ZBuffer_NZW_YDY, patch_Line_ZBuffer_NZW_YDY1;
extern U32	patch_Line_ZBuffer_NZW_Row, patch_Line_ZBuffer_NZW_YDZ, patch_Line_ZBuffer_NZW_YIZ;
extern U8	*patch_Line_ZBuffer_NZW_YPtrLog;
extern U16	*patch_Line_ZBuffer_NZW_YPtrZBuf;

/* the data these modules write, and the sites of their code they patch */
static Var morevars[] = {
	V("TestVuePoly", 0, 4, TestVuePoly, Fn),
	V("___NFiles", -0x44, 4, Clip_Funct, Fn),
	V("Fill_FogNZW_Table_Jumps", 104, 4, Z_Value, Raw),
	V("Fill_FogNZW_Table_Jumps", 108, 4, Sph_YMin, Raw),
	V("Fill_FogNZW_Table_Jumps", 112, 4, Sph_YMax, Raw),
	V("Fill_FogNZW_Table_Jumps", 116, 4, Sph_XMin, Raw),
	V("Fill_FogNZW_Table_Jumps", 120, 4, Sph_XMax, Raw),
	V("Fill_FogNZW_Table_Jumps", 124, 1, Sph_Coul, Raw),
	V("Fill_VLDisc1", 3, 4, patch_Fill_VLDisc1, Ptr),
	V("Fill_VLDisc2", 3, 4, patch_Fill_VLDisc2, Ptr),
	V("Fill_VLDisc3", 3, 4, patch_Fill_VLDisc3, Ptr),
	V("Fill_VLDisc4", 3, 4, patch_Fill_VLDisc4, Ptr),
	V("CosTab", 0x2000, 4, Z1, Raw),
	V("CosTab", 0x2004, 4, Z2, Raw),
	V("CosTab", 0x2008, 4, DZ, Raw),
	V("CosTab", 0x200d, 4, s_eax, Raw),
	V("CosTab", 0x2011, 4, s_ebx, Raw),
	V("CosTab", 0x2015, 4, s_ecx, Raw),
	V("CosTab", 0x2019, 4, s_edx, Raw),
	V("CosTab", 0x201d, 4, s_esi, Raw),
	V("CosTab", 0x2021, 4, s_edi, Raw),
	V("CosTab", 0x2025, 4, s_ebp, Raw),
	V("Line_A", 0x1d4, 1, patch_Line_A_ColorX, Raw),
	V("Line_A", 0x1ed, 1, patch_Line_A_ColorY, Raw),
	V("Line_ZBuffer", 0x2c4, 4, patch_Line_ZBuffer_PtrZBuf, Ptr),
	V("Line_ZBuffer", 0x2ce, 4, patch_Line_ZBuffer_PtrZBuf1, Ptr),
	V("Line_ZBuffer", 0x2d4, 4, patch_Line_ZBuffer_PtrLog, Ptr),
	V("Line_ZBuffer", 0x2da, 4, patch_Line_ZBuffer_DY, Raw),
	V("Line_ZBuffer", 0x2e0, 4, patch_Line_ZBuffer_DX, Raw),
	V("Line_ZBuffer", 0x2e8, 4, patch_Line_ZBuffer_DX1, Raw),
	V("Line_ZBuffer", 0x2ee, 4, patch_Line_ZBuffer_Line, Raw),
	V("Line_ZBuffer", 0x2f6, 4, patch_Line_ZBuffer_DZ, Raw),
	V("Line_ZBuffer", 0x2fc, 4, patch_Line_ZBuffer_IZ, Raw),
	V("Line_ZBuffer", 0x379, 4, patch_Line_ZBuffer_YPtrZBuf, Ptr),
	V("Line_ZBuffer", 0x383, 4, patch_Line_ZBuffer_YPtrZBuf1, Ptr),
	V("Line_ZBuffer", 0x389, 4, patch_Line_ZBuffer_YPtrLog, Ptr),
	V("Line_ZBuffer", 0x38f, 4, patch_Line_ZBuffer_YDX, Raw),
	V("Line_ZBuffer", 0x395, 4, patch_Line_ZBuffer_YDY, Raw),
	V("Line_ZBuffer", 0x39d, 4, patch_Line_ZBuffer_YDY1, Raw),
	V("Line_ZBuffer", 0x3a3, 4, patch_Line_ZBuffer_Row, Raw),
	V("Line_ZBuffer", 0x3a9, 4, patch_Line_ZBuffer_YDZ, Raw),
	V("Line_ZBuffer", 0x3af, 4, patch_Line_ZBuffer_YIZ, Raw),
	V("Line_ZBuffer_NZW", 0x2bf, 4, patch_Line_ZBuffer_NZW_PtrZBuf, Ptr),
	V("Line_ZBuffer_NZW", 0x2c7, 4, patch_Line_ZBuffer_NZW_PtrLog, Ptr),
	V("Line_ZBuffer_NZW", 0x2cd, 4, patch_Line_ZBuffer_NZW_DY, Raw),
	V("Line_ZBuffer_NZW", 0x2d3, 4, patch_Line_ZBuffer_NZW_DX, Raw),
	V("Line_ZBuffer_NZW", 0x2db, 4, patch_Line_ZBuffer_NZW_DX1, Raw),
	V("Line_ZBuffer_NZW", 0x2e1, 4, patch_Line_ZBuffer_NZW_Line, Raw),
	V("Line_ZBuffer_NZW", 0x2e9, 4, patch_Line_ZBuffer_NZW_DZ, Raw),
	V("Line_ZBuffer_NZW", 0x2ef, 4, patch_Line_ZBuffer_NZW_IZ, Raw),
	V("Line_ZBuffer_NZW", 0x367, 4, patch_Line_ZBuffer_NZW_YPtrZBuf, Ptr),
	V("Line_ZBuffer_NZW", 0x36f, 4, patch_Line_ZBuffer_NZW_YPtrLog, Ptr),
	V("Line_ZBuffer_NZW", 0x375, 4, patch_Line_ZBuffer_NZW_YDX, Raw),
	V("Line_ZBuffer_NZW", 0x37b, 4, patch_Line_ZBuffer_NZW_YDY, Raw),
	V("Line_ZBuffer_NZW", 0x383, 4, patch_Line_ZBuffer_NZW_YDY1, Raw),
	V("Line_ZBuffer_NZW", 0x389, 4, patch_Line_ZBuffer_NZW_Row, Raw),
	V("Line_ZBuffer_NZW", 0x38f, 4, patch_Line_ZBuffer_NZW_YDZ, Raw),
	V("Line_ZBuffer_NZW", 0x395, 4, patch_Line_ZBuffer_NZW_YIZ, Raw),
};

static U8	*moreimg, *moreours;
static int	moreready;
static int	vueinit;	/* the code of Init_TestVuePoly */
static int	clipinit;	/* the code of Init_Clip, then its three forms */

/* the datum or site of morevars of ours at c */
static Var*
moreof(void *c)
{
	size_t i;

	for (i = 0; i < nelem(morevars); i++)
		if (morevars[i].c == c)
			return &morevars[i];
	fail("no datum at %p", c);
	exit(2);
}

/* a CPU of each form of Clip_Funct: integers alone, the 387, MMX */
static const Cpu clipcpus[] = {
	{ "Pentium without FPU", 1<<16 | 5<<8, 0 },
	{ "Pentium", 1<<16 | 1<<14 | 5<<8, 0 },
	{ "Pentium MMX", 1<<16 | 1<<14 | 5<<8, 1<<23 },
};

/* The form of ours Init_Clip picks on c, which a clipped edge has it pick. */
static VOID_FUNC*
clipform(const Cpu *c, Func_ClipZ *init)
{
	STRUC_CLIPVERTEX v[2], d[4];

	cpuwords(c->sig, c->flags);
	Clip_Funct = init;
	memset(v, 0, sizeof v);
	v[1].V_Z0 = 2;
	x87reset();
	ClipperZ(d, v, 2, 1, 0);
	return (VOID_FUNC*)Clip_Funct;
}

/*
 * The images' addresses of morevars and the codes of these modules,
 * found once, Fill_PolyInit's code then the last again, as polychoose
 * takes it.
 */
static void
moreinit(void)
{
	Code initpoly;
	Func_ClipZ *init;
	size_t i, n;
	int j, k;

	polyinit();
	if (moreready)
		return;
	moreready = 1;
	initpoly = codes[ncodes-1];
	n = 0;
	for (i = 0; i < nelem(morevars); i++) {
		morevars[i].a = sym(morevars[i].name) + morevars[i].off;
		n += morevars[i].n + oursize(&morevars[i]);
	}
	moreimg = malloc(n);
	moreours = malloc(n);
	if (moreimg == NULL || moreours == NULL) {
		fail("out of memory");
		exit(2);
	}
	code("TestVuePolyI", 0, (VOID_FUNC*)TestVuePolyI);
	code("TestVuePolyF", 0, (VOID_FUNC*)TestVuePolyF);
	code("TestVuePolyM", 0, (VOID_FUNC*)TestVuePolyM);
	vueinit = ncodes;
	code("TestVuePoly", (int32_t)(get32(sym("TestVuePoly")) - (uint32_t)sym("TestVuePoly")),
		(VOID_FUNC*)TestVuePoly);
	clipinit = ncodes;
	init = Clip_Funct;
	code("ClipperZ", (int32_t)(get32(moreof(&Clip_Funct)->a) - (uint32_t)sym("ClipperZ")), (VOID_FUNC*)init);
	code("ClipperZ", 0x112, clipform(&clipcpus[0], init));
	code("ClipperZ", 0x1c3, clipform(&clipcpus[1], init));
	code("ClipperZ", 0x1c1, clipform(&clipcpus[2], init));
	Clip_Funct = init;
	cpuwords(savedsig, savedflags);
	for (j = clipinit; j < ncodes; j++)
		for (k = j + 1; k < ncodes; k++)
			if (codes[j].c == codes[k].c)
				fail("Init_Clip: %s%+d is %s%+d", codes[j].name, codes[j].off, codes[k].name, codes[k].off);
	code("Sph_Line_Flat", 0, (VOID_FUNC*)Sph_Line_Flat);
	code("Sph_Line_FlatZBuf", 0, (VOID_FUNC*)Sph_Line_FlatZBuf);
	code("Sph_Line_FlatNZW", 0, (VOID_FUNC*)Sph_Line_FlatNZW);
	code("Sph_Line_Transp", 0, (VOID_FUNC*)Sph_Line_Transp);
	codes[ncodes++] = initpoly;
}

/* The state of morevars kept, after polysave's. */
static void
moresave(void)
{
	U8 *img, *ours;

	moreinit();
	img = moreimg;
	ours = moreours;
	saveall(morevars, nelem(morevars), &img, &ours);
}

/* The state of morevars put back, before polyrestore's. */
static void
morerestore(void)
{
	U8 *img, *ours;

	img = moreimg;
	ours = moreours;
	restoreall(morevars, nelem(morevars), &img, &ours);
}

/* A call of both, as both runs it, morevars compared too. */
static int
bothmore(void (*call)(int, void*), void *arg, char *what)
{
	size_t i;
	int ok;

	ok = both(call, arg, what);
	for (i = 0; i < nelem(morevars); i++)
		ok &= varsame(&morevars[i], what);
	return ok;
}

/* Whether ours returned what the assembly did. */
static int
retok(S32 *ret, char *what)
{
	if (same(&ret[1], &ret[0], sizeof ret[0]))
		return 1;
	fail("%s: returns %d, want %d", what, ret[0], ret[1]);
	return 0;
}

/* the points and their guards */
static void
partspts(void)
{
	parts[0].off = (size_t)((U8*)pts - arena) - Guard;
	parts[0].n = Npoints*sizeof(Struc_Point) + 2*Guard;
	nparts = 1;
}

static char	*vuenames[] = { "TestVuePolyI", "TestVuePolyF", "TestVuePolyM" };
static Func_TestVuePoly	*vueforms[] = { TestVuePolyI, TestVuePolyF, TestVuePolyM };

typedef struct Vuecase Vuecase;

/*
 * a call of a form of vueforms, or of TestVuePoly where form is -1, on
 * pts, each side's 387 cleaned before it: TestVuePolyM leaves MM6 and
 * MM7 as it finds them, and the oracle's own code loads the 387 too
 */
struct Vuecase
{
	int	form;
	S32	ret[2];	/* what ours and the assembly returned */
};

static void
vuecall(int asm, void *arg)
{
	Vuecase *c;
	Regs r, in;

	c = arg;
	fpuclean();
	if (!asm) {
		if (c->form < 0)
			c->ret[0] = TestVuePoly(pts);
		else
			c->ret[0] = vueforms[c->form](pts);
		return;
	}
	regsinit(&r);
	r.esi = (uint32_t)(uintptr_t)pts;
	in = r;
	fpuenter();
	if (c->form < 0)
		regcall(get32(moreof(&TestVuePoly)->a), &r);
	else
		regcall(sym(vuenames[c->form]), &r);
	fpuleave();
	regsame("TestVuePoly", &r, &in, REBP);
	c->ret[1] = (S32)r.eax;
}

/*
 * A random triangle in pts: anywhere in the points' range, on the
 * screen, flat, or about flat, its edges two steps of Fibonacci's
 * numbers apart, the cross product 1 or -1 and its products up to 2^29.
 */
static void
rndvue(void)
{
	S32 fib[24], x, y, dx0, dy0, dx1, dy1, k, i, t;

	rndbytes(pts, 3*sizeof(Struc_Point));
	switch (rnd() % 4) {
	case 0:
		return;
	case 1:
		for (i = 0; i < 3; i++) {
			pts[i].Pt_XE = (S16)rndin(-100, Width + 100);
			pts[i].Pt_YE = (S16)rndin(-100, Height + 100);
		}
		return;
	case 2:
		x = rndin(-1000, 1000);
		y = rndin(-1000, 1000);
		dx0 = rndin(-200, 200);
		dy0 = rndin(-200, 200);
		k = rndin(-3, 3);
		dx1 = k*dx0;
		dy1 = k*dy0;
		break;
	default:
		fib[0] = 0;
		fib[1] = 1;
		for (i = 2; i < 24; i++)
			fib[i] = fib[i-1] + fib[i-2];
		k = rndin(2, 21);
		x = rndin(-2000, 2000);
		y = rndin(-2000, 2000);
		dx0 = fib[k];
		dy0 = fib[k+1];
		dx1 = fib[k+1];
		dy1 = fib[k+2];
		t = (S32)rnd();
		if (t & 1) {
			dx0 = -dx0;
			dx1 = -dx1;
		}
		if (t & 2) {
			dy0 = -dy0;
			dy1 = -dy1;
		}
		if (t & 4) {
			i = dx0;
			dx0 = dx1;
			dx1 = i;
			i = dy0;
			dy0 = dy1;
			dy1 = i;
		}
		break;
	}
	pts[0].Pt_XE = (S16)x;
	pts[0].Pt_YE = (S16)y;
	pts[1].Pt_XE = (S16)(x + dx0);
	pts[1].Pt_YE = (S16)(y + dy0);
	pts[2].Pt_XE = (S16)(x + dx1);
	pts[2].Pt_YE = (S16)(y + dy1);
}

static void
vuedump(void)
{
	int i;

	for (i = 0; i < 3; i++)
		fprintf(stderr, "\tpoint %d: %d %d\n", i, pts[i].Pt_XE, pts[i].Pt_YE);
}

static void
testvue(void)
{
	Vuecase c;
	int f, n, ncases;
	size_t j;
	char what[64];

	polysave();
	moresave();
	partspts();
	ncases = exhaustive ? 100000 : 3000;
	for (f = 0; f < (int)nelem(vueforms); f++) {
		c.form = f;
		for (n = 0; n < ncases; n++) {
			rndvue();
			fpucw = cws[n % nelem(cws)];
			if (!bothmore(vuecall, &c, vuenames[f]) || !retok(c.ret, vuenames[f])) {
				fprintf(stderr, "\tcontrol word %#x\n", fpucw);
				vuedump();
				break;
			}
		}
	}
	fpucw = 0x037f;
	c.form = -1;
	for (j = 0; j < nelem(cpus); j++) {
		setcpu(&cpus[j]);
		put32(moreof(&TestVuePoly)->a, codes[vueinit].a);
		TestVuePoly = (Func_TestVuePoly*)codes[vueinit].c;
		rndvue();
		snprintf(what, sizeof what, "TestVuePoly on %s", cpus[j].name);
		if (!bothmore(vuecall, &c, what) || !retok(c.ret, what))
			vuedump();
	}
	morerestore();
	polyrestore();
}

/* ClipperZ's vertices, and the most it makes of them */
enum
{
	Nclip = 16,
	Nclipped = 2*Nclip,
};

static STRUC_CLIPVERTEX	*csrc, *cdst;	/* its lists, in the screen's buffer */

/* the lists and their guards */
static void
partsclip(void)
{
	csrc = (STRUC_CLIPVERTEX*)scr;
	cdst = csrc + Nclip + 8;
	parts[0].off = (size_t)(scr - arena) - Guard;
	parts[0].n = Guard + (Nclip + 8 + Nclipped + 8)*sizeof(STRUC_CLIPVERTEX);
	nparts = 1;
}

typedef struct Clipcase Clipcase;

/*
 * a call of ClipperZ on csrc into cdst, after TestVuePolyM where dirty
 * says so, each side's 387 cleaned before it, as for Vuecase
 */
struct Clipcase
{
	U32	n;
	S32	zclip;
	S32	flag;
	int	dirty;
	S32	ret[2];	/* what ours and the assembly returned */
};

static void
clipcall(int asm, void *arg)
{
	Clipcase *c;
	Regs r, in, m;

	c = arg;
	fpuclean();
	if (!asm) {
		if (c->dirty)
			TestVuePolyM(pts);
		c->ret[0] = (S32)ClipperZ(cdst, csrc, c->n, c->zclip, c->flag);
		return;
	}
	regsinit(&r);
	r.edi = (uint32_t)(uintptr_t)cdst;
	r.esi = (uint32_t)(uintptr_t)csrc;
	r.ecx = c->n;
	r.eax = (uint32_t)c->zclip;
	r.ebx = (uint32_t)c->flag;
	in = r;
	fpuenter();
	if (c->dirty) {
		regsinit(&m);
		m.esi = (uint32_t)(uintptr_t)pts;
		regcall(sym("TestVuePolyM"), &m);
	}
	regcall(sym("ClipperZ"), &r);
	fpuleave();
	regsame("ClipperZ", &r, &in, REBP);
	c->ret[1] = (S32)r.eax;
}

/*
 * A random polygon in csrc about the plane of a random zclip, its Z
 * within 2^30 so that their differences keep to 32 bits, at times on
 * the plane or a step off it, or at times any, the rest of each vertex
 * random, and a half space: 0, -1 or any.
 */
static void
rndclip(Clipcase *c)
{
	STRUC_CLIPVERTEX *v;
	S32 zc, span;
	U32 i, k;
	int wide;

	c->n = (U32)rndin(1, Nclip);
	wide = rnd() % 8 == 0;
	if (wide)
		zc = (S32)rnd();
	else if (rnd() % 2 == 0)
		zc = rndin(-1000, 1000);
	else
		zc = rndin(-(1<<29), 1<<29);
	c->zclip = zc;
	k = rnd() % 3;
	c->flag = k == 0 ? 0 : k == 1 ? -1 : (S32)rnd();
	if (rnd() % 2 == 0)
		span = rndin(1, 2000);
	else
		span = rndin(1, (1<<29) - 1);
	rndbytes(csrc, Nclip*sizeof *csrc);
	for (i = 0; i < c->n; i++) {
		v = &csrc[i];
		k = rnd() % 8;
		if (wide)
			v->V_Z0 = (S32)rnd();
		else if (k == 0)
			v->V_Z0 = zc;
		else if (k == 1)
			v->V_Z0 = zc + rndin(-1, 1);
		else
			v->V_Z0 = zc + rndin(-span, span);
		if (rnd() % 2 == 0) {
			v->V_X0 = rndin(-5000, 5000);
			v->V_Y0 = rndin(-5000, 5000);
		}
	}
	c->dirty = rnd() % 4 == 0;
}

/*
 * Whether Clipping_Z's idiv faults on an edge of the polygon that
 * crosses the plane, as Z's differences that wrap make it: the case the
 * test keeps from the assembly.
 */
static int
clipfaults(Clipcase *c)
{
	STRUC_CLIPVERTEX *p, *last;
	int64_t q;
	U32 i;
	int out, was;

	last = &csrc[c->n - 1];
	was = c->flag == 0 ? last->V_Z0 < c->zclip : last->V_Z0 > c->zclip;
	for (i = 0; i < c->n; i++) {
		p = &csrc[i];
		out = c->flag == 0 ? p->V_Z0 < c->zclip : p->V_Z0 > c->zclip;
		if (out != was) {
			q = (int64_t)(S32)((U32)last->V_Z0 - (U32)c->zclip) * (1<<24);
			q /= (S32)((U32)p->V_Z0 - (U32)last->V_Z0);
			if (q < INT32_MIN || q > INT32_MAX)
				return 1;
		}
		last = p;
		was = out;
	}
	return 0;
}

static void
clipdump(Clipcase *c)
{
	U32 i;

	fprintf(stderr, "\t%u vertices, zclip %d, flag %d, MMX %s, CPU %#x, control words %#x %#x %#x\n",
		c->n, c->zclip, c->flag, c->dirty ? "full" : "empty", get32(sym("ProcessorSignature")),
		fpucw, Status_Int, Status_Float);
	for (i = 0; i < c->n; i++)
		fprintf(stderr, "\tvertex %u: %d %d %d, map %#x %#x, light %#x\n", i, csrc[i].V_X0,
			csrc[i].V_Y0, csrc[i].V_Z0, csrc[i].V_MapU, csrc[i].V_MapV, csrc[i].V_Light);
}

static void
clipperz(void)
{
	static const U32 counts[] = { 0, Nclip + 1, 100, 0xffffffff };
	Clipcase c;
	int k, ncases;
	size_t j;
	U32 zero, ret;

	polysave();
	moresave();
	setscreen(Width);
	partsclip();
	ncases = exhaustive ? 200000 : 20000;
	for (k = 0; k < ncases; k++) {
		setcpu(&cpus[rnd() % nelem(cpus)]);
		if (rnd() % 2 == 0) {
			put32(moreof(&Clip_Funct)->a, codes[clipinit].a);
			Clip_Funct = (Func_ClipZ*)codes[clipinit].c;
		}
		SET(Status_Int, cws[rnd() % nelem(cws)]);
		SET(Status_Float, cws[rnd() % nelem(cws)]);
		fpucw = cws[rnd() % nelem(cws)];
		do
			rndclip(&c);
		while (clipfaults(&c));
		rndbytes(cdst, Nclipped*sizeof *cdst);
		if (!bothmore(clipcall, &c, "ClipperZ") || !retok(c.ret, "ClipperZ")) {
			clipdump(&c);
			break;
		}
	}
	fpucw = 0x037f;
	zero = 0;
	for (j = 0; j < nelem(counts); j++) {
		ret = ClipperZ(cdst, csrc, counts[j], 0, 0);
		if (!same(&zero, &ret, sizeof ret))
			fail("ClipperZ: %u vertices give %u, want 0", counts[j], ret);
	}
	morerestore();
	polyrestore();
}

/* polydisc.asm's lines, ours alone and the image's, called as Fill_Sphere calls them */
static const struct
{
	char	*name;
	Func_SphLine	*c;
} sphlines[] = {
	{ "Sph_Line_Flat", Sph_Line_Flat },
	{ "Sph_Line_FlatZBuf", Sph_Line_FlatZBuf },
	{ "Sph_Line_FlatNZW", Sph_Line_FlatNZW },
	{ "Sph_Line_Transp", Sph_Line_Transp },
};

/* A datum or site of morevars of both sides set, ours by its size. */
static void
moreset(void *c, uint32_t v)
{
	Var *d;

	d = moreof(c);
	memcpy((void*)d->a, &v, d->n);
	memset(c, 0, d->nc);
	memcpy(c, &v, d->n);
}

#define MSET(var, v)	moreset(&(var), (uint32_t)(v))

/* a flag of the library: mostly FALSE or TRUE, at times any byte */
static U32
rndflag(void)
{
	if (rnd() % 8 == 0)
		return rnd() & 0xff;
	return rnd() % 2;
}

typedef struct Spherecase Spherecase;

/* a call of Fill_Sphere, its Z in EDI, or of the line of sphlines alone at y */
struct Spherecase
{
	S32	type;
	S32	color;
	S32	x;
	S32	y;
	S32	r;
	S32	z;
	int	line;	/* the line of sphlines, -1 for Fill_Sphere */
};

static void
spherecall(int asm, void *arg)
{
	Spherecase *c;
	Regs r;

	c = arg;
	if (!asm) {
		if (c->line >= 0)
			sphlines[c->line].c(c->y);
		else {
			Fill_Sphere_Z = c->z;
			Fill_Sphere(c->type, c->color, c->x, c->y, c->r);
		}
		return;
	}
	regsinit(&r);
	if (c->line >= 0)
		r.ebx = (uint32_t)c->y;
	else {
		r.esi = (uint32_t)c->type;
		r.edx = (uint32_t)c->color;
		r.eax = (uint32_t)c->x;
		r.ebx = (uint32_t)c->y;
		r.ecx = (uint32_t)c->r;
		r.edi = (uint32_t)c->z;
	}
	fpuenter();
	regcall(sym(c->line >= 0 ? sphlines[c->line].name : "Fill_Sphere"), &r);
	fpuleave();
}

/*
 * A random disc about the window, from a point to wider than the
 * screen, at times of a radius below 0, its Z in the Z buffer about z
 * or any, of the flat type, the transparent one, or any.
 */
static void
rndsphere(Spherecase *c, U32 z)
{
	S32 r, xlo, xhi, ylo, yhi;
	U32 k;

	c->line = -1;
	k = rnd() % 8;
	if (k < 4)
		c->type = 0;
	else if (k < 7)
		c->type = 2;
	else
		c->type = (S32)rnd();
	c->color = (S32)rnd();
	switch (rnd() % 4) {
	case 0:
		r = rndin(0, 8);
		break;
	case 1:
		r = rndin(0, 60);
		break;
	case 2:
		r = rndin(0, 300);
		break;
	default:
		r = rndin(-20, 0);
		break;
	}
	c->r = r;
	xlo = ClipXMin < ClipXMax ? ClipXMin : ClipXMax;
	xhi = ClipXMin < ClipXMax ? ClipXMax : ClipXMin;
	ylo = ClipYMin < ClipYMax ? ClipYMin : ClipYMax;
	yhi = ClipYMin < ClipYMax ? ClipYMax : ClipYMin;
	c->x = rndin(xlo - r - 20, xhi + r + 20);
	c->y = rndin(ylo - r - 20, yhi + r + 20);
	if (rnd() % 4 == 0)
		c->z = (S32)rnd();
	else
		c->z = (S32)(z + rnd() % 5 - 2);
}

/* A random line of a line of sphlines alone: its ends any about the screen's line, at times crossed. */
static void
rndsphline(Spherecase *c, U32 z)
{
	c->line = (int)(rnd() % nelem(sphlines));
	c->y = rndin(0, Height - 1);
	MSET(Sph_XMin, rndin(-2, Width));
	MSET(Sph_XMax, rndin(-2, Width + 2));
	MSET(Sph_Coul, rnd());
	if (rnd() % 4 == 0)
		MSET(Z_Value, rnd());
	else
		MSET(Z_Value, z + rnd() % 5 - 2);
}

static void
spheredump(Spherecase *c)
{
	if (c->line >= 0)
		fprintf(stderr, "\tline %d from %d to %d, color %#x, Z %#x\n", c->y, Sph_XMin, Sph_XMax,
			Sph_Coul, Z_Value);
	else
		fprintf(stderr, "\ttype %d, color %#x, centre %d %d, radius %d, Z %#x\n", c->type, c->color,
			c->x, c->y, c->r, c->z);
	fprintf(stderr, "\tclip %d %d %d %d, pitch %u, Z buffer %d, NZW %d, fog %d\n", ClipXMin, ClipYMin,
		ClipXMax, ClipYMax, pitch, Fill_Flag_ZBuffer, Fill_Flag_NZW, Fill_Flag_Fog);
}

/* a window of setclip's, at times crossed in X or in Y, its edges 1 to 30 apart */
static void
setcrossed(void)
{
	S32 a, d;
	U32 k;

	setclip();
	k = rnd() % 8;
	if (k > 1)
		return;
	d = rndin(1, 30);
	if (k == 0) {
		a = rndin(d, Width - 1);
		SET(ClipXMin, a);
		SET(ClipXMax, a - d);
	} else {
		a = rndin(d, Height - 1);
		SET(ClipYMin, a);
		SET(ClipYMax, a - d);
	}
}

static void
sphere(void)
{
	Spherecase c;
	S32 savez;
	int k, ncases;
	U32 z;

	polysave();
	moresave();
	savez = Fill_Sphere_Z;
	setscreen((U32)rndin(Width, Maxpitch));
	rndlines(0, Height - 1);
	partsall();
	ncases = exhaustive ? 50000 : 3000;
	for (k = 0; k < ncases; k++) {
		setcrossed();
		SET(Fill_Flag_ZBuffer, rndflag());
		SET(Fill_Flag_NZW, rndflag());
		SET(Fill_Flag_Fog, rndflag());
		setrnd(Fill_Logical_Palette);
		z = rnd() & 0xffff;
		if (k % 16 == 0)
			rndlines(0, Height - 1);
		if (rnd() % 2 == 0)
			zabout(0, Height - 1, z);
		if (rnd() % 4 == 0)
			rndsphline(&c, z);
		else
			rndsphere(&c, z);
		if (!bothmore(spherecall, &c, c.line >= 0 ? sphlines[c.line].name : "Fill_Sphere")) {
			spheredump(&c);
			break;
		}
	}
	Fill_Sphere_Z = savez;
	morerestore();
	polyrestore();
}

static char	*linenames[] = { "Line", "LineZBuf", "LineZBufNZW", "Line_A" };

typedef struct Linecase Linecase;

/* a call of Line, LineZBuf, LineZBufNZW or Line_A, as how says */
struct Linecase
{
	int	how;
	S32	x0;
	S32	y0;
	S32	z0;
	S32	x1;
	S32	y1;
	S32	z1;
	S32	col;
};

static void
linecall(int asm, void *arg)
{
	Linecase *c;
	Regs r, in;
	uint32_t s[7];

	c = arg;
	if (!asm) {
		switch (c->how) {
		case 0:
			Line(c->x0, c->y0, c->x1, c->y1, c->col);
			break;
		case 1:
			LineZBuf(c->x0, c->y0, c->z0, c->x1, c->y1, c->z1, c->col);
			break;
		case 2:
			LineZBufNZW(c->x0, c->y0, c->z0, c->x1, c->y1, c->z1, c->col);
			break;
		default:
			Line_A(c->x0, c->y0, c->z0, c->x1, c->y1, c->z1, c->col);
			break;
		}
		return;
	}
	regsinit(&r);
	if (c->how == 3) {
		r.eax = (uint32_t)c->x0;
		r.ebx = (uint32_t)c->y0;
		r.ecx = (uint32_t)c->x1;
		r.edx = (uint32_t)c->y1;
		r.ebp = (uint32_t)c->col;
		r.edi = (uint32_t)c->z0;
		r.esi = (uint32_t)c->z1;
		fpuenter();
		regcall(sym("Line_A"), &r);
		fpuleave();
		return;
	}
	s[0] = (uint32_t)c->x0;
	s[1] = (uint32_t)c->y0;
	if (c->how == 0) {
		s[2] = (uint32_t)c->x1;
		s[3] = (uint32_t)c->y1;
		s[4] = (uint32_t)c->col;
	} else {
		s[2] = (uint32_t)c->z0;
		s[3] = (uint32_t)c->x1;
		s[4] = (uint32_t)c->y1;
		s[5] = (uint32_t)c->z1;
		s[6] = (uint32_t)c->col;
	}
	in = r;
	fpuenter();
	regcalls(sym(linenames[c->how]), &r, c->how == 0 ? 5 : 7, s);
	fpuleave();
	if (regesp1 != regesp0)
		fail("%s: ESP %+d", linenames[c->how], (int)(regesp1 - regesp0));
	regsame(linenames[c->how], &r, &in, REBX|RESI|REDI|REBP);
}

/* a coordinate about the window's lo to hi: mostly near it, at times far off, at times as far as 2^29 */
static S32
rndcoord(S32 lo, S32 hi)
{
	switch (rnd() % 8) {
	case 0:
		return rndin(-5000, 5000);
	case 1:
		return rndin(-(1<<29), 1<<29);
	default:
		return rndin(lo - 60, hi + 60);
	}
}

/*
 * A random line about the window: at times an end on an edge of the
 * window or a step off it, the other at times past the edge, at times
 * horizontal, vertical or a point, its Z about z, at times any, kept
 * from a difference of 0x8000, whose DZ of -2^31 can fault the
 * assembly's idiv.
 */
static void
rndline(Linecase *c, U32 z)
{
	S32 *x[2], *y[2], edge, past;
	U32 k;
	int e;

	c->how = (int)(rnd() % nelem(linenames));
	c->x0 = rndcoord(ClipXMin, ClipXMax);
	c->y0 = rndcoord(ClipYMin, ClipYMax);
	c->x1 = rndcoord(ClipXMin, ClipXMax);
	c->y1 = rndcoord(ClipYMin, ClipYMax);
	x[0] = &c->x0;
	y[0] = &c->y0;
	x[1] = &c->x1;
	y[1] = &c->y1;
	e = 0;
	k = rnd();
	if (k % 2 == 0) {
		e = k >> 1 & 1;
		edge = (S32)(k >> 4 & 3) - 1;
		if (edge > 1)
			edge = 0;
		past = rndin(1, 100);
		if ((k >> 6 & 1) == 0)
			past = 0;
		switch (k >> 2 & 3) {
		case 0:
			*x[e] = ClipXMin + edge;
			if (past)
				*x[1-e] = ClipXMin - past;
			break;
		case 1:
			*x[e] = ClipXMax + edge;
			if (past)
				*x[1-e] = ClipXMax + past;
			break;
		case 2:
			*y[e] = ClipYMin + edge;
			if (past)
				*y[1-e] = ClipYMin - past;
			break;
		default:
			*y[e] = ClipYMax + edge;
			if (past)
				*y[1-e] = ClipYMax + past;
			break;
		}
	}
	switch (rnd() % 6) {
	case 0:
		*y[1-e] = *y[e];
		break;
	case 1:
		*x[1-e] = *x[e];
		break;
	case 2:
		*x[1-e] = *x[e];
		*y[1-e] = *y[e];
		break;
	}
	if (rnd() % 4 == 0)
		c->z0 = (S32)rnd();
	else
		c->z0 = (S32)(z + rnd() % 64 - 32);
	if (rnd() % 4 == 0)
		c->z1 = (S32)rnd();
	else
		c->z1 = (S32)(z + rnd() % 64 - 32);
	if ((((U32)c->z1 - (U32)c->z0) & 0xffff) == 0x8000)
		c->z1++;
	c->col = (S32)rnd();
}

static void
linedump(Linecase *c)
{
	fprintf(stderr, "\t%d %d Z %#x to %d %d Z %#x, color %#x, clip %d %d %d %d, pitch %u\n",
		c->x0, c->y0, c->z0, c->x1, c->y1, c->z1, c->col, ClipXMin, ClipYMin, ClipXMax,
		ClipYMax, pitch);
	fprintf(stderr, "\tZ buffer %d, NZW %d, fog %d\n", Fill_Flag_ZBuffer, Fill_Flag_NZW, Fill_Flag_Fog);
}

/* the modes of the lines between the window's edges: the line's call, Fill_Flag_ZBuffer, Fill_Flag_NZW */
static const int edgemodes[][3] = {
	{ 0, 0, 0 },
	{ 1, 0, 0 },
	{ 2, 0, 0 },
	{ 3, 0, 0 },
	{ 3, 1, 0 },
	{ 3, 1, 1 },
};

/* a place i of 5 along the window from lo to hi: a step before it, its edges, its middle, a step past it */
static S32
edgeplace(int i, S32 lo, S32 hi)
{
	switch (i) {
	case 0:
		return lo - 7;
	case 1:
		return lo;
	case 2:
		return (lo + hi) / 2;
	case 3:
		return hi;
	default:
		return hi + 7;
	}
}

static void
line(void)
{
	Linecase c;
	Setcase s;
	int k, m, ncases;
	U32 z;

	polysave();
	moresave();
	setscreen((U32)rndin(Width, Maxpitch));
	s.which = 0;
	s.a = 0;
	setcall(1, &s);
	setcall(0, &s);
	rndlines(0, Height - 1);
	partsall();
	ncases = exhaustive ? 100000 : 6000;
	for (k = 0; k < ncases; k++) {
		setclip();
		if (rnd() % 16 == 0)
			SET(ScreenPitch, 0);
		else
			SET(ScreenPitch, pitch);
		SET(Fill_Flag_ZBuffer, rndflag());
		SET(Fill_Flag_NZW, rndflag());
		SET(Fill_Flag_Fog, rndflag());
		setrnd(Fill_Logical_Palette);
		z = rnd() & 0xffff;
		if (k % 16 == 0)
			rndlines(0, Height - 1);
		if (rnd() % 2 == 0)
			zabout(0, Height - 1, z);
		rndline(&c, z);
		if (!bothmore(linecall, &c, linenames[c.how])) {
			linedump(&c);
			goto out;
		}
	}
	setclip();
	SET(ScreenPitch, pitch);
	SET(Fill_Flag_Fog, 0);
	z = rnd() & 0x7fff;
	zabout(0, Height - 1, z);
	for (m = 0; m < (int)nelem(edgemodes); m++)
		for (k = 0; k < 2*5*5; k++) {
			c.how = edgemodes[m][0];
			SET(Fill_Flag_ZBuffer, edgemodes[m][1]);
			SET(Fill_Flag_NZW, edgemodes[m][2]);
			if (k < 5*5) {
				c.y0 = (ClipYMin + ClipYMax) / 2;
				c.y1 = c.y0;
				c.x0 = edgeplace(k / 5, ClipXMin, ClipXMax);
				c.x1 = edgeplace(k % 5, ClipXMin, ClipXMax);
			} else {
				c.x0 = (ClipXMin + ClipXMax) / 2;
				c.x1 = c.x0;
				c.y0 = edgeplace(k / 5 - 5, ClipYMin, ClipYMax);
				c.y1 = edgeplace(k % 5, ClipYMin, ClipYMax);
			}
			c.z0 = (S32)(z + rnd() % 8);
			c.z1 = (S32)(z + rnd() % 8);
			c.col = (S32)rnd();
			if (!bothmore(linecall, &c, linenames[c.how])) {
				linedump(&c);
				goto out;
			}
		}
out:
	morerestore();
	polyrestore();
}

/*
 * The library's state for the tests of the code that draws through it,
 * aobj.c's of aff_obj.asm: the state taken and put back, the screen and
 * the arena's other buffers, a region of both sides' pointers, a datum
 * set on both sides, the kind of Fill_Color after a polygon of a type
 * (-1 for none drawn yet), whether a polygon's slopes stay within idiv,
 * ours alone kept and put back, and a call of both sides compared on
 * the whole arena, morevars too.
 */
void
polyenter(void)
{
	polysave();
	moresave();
}

void
polyleave(void)
{
	morerestore();
	colorptr = 0;
	polyrestore();
}

void
polyscreen(uint32_t p)
{
	polyinit();
	setscreen(p);
}

void
polybufs(uint8_t **s, uint16_t **z, uint8_t **c, uint8_t **t)
{
	polyinit();
	*s = scr;
	*z = zbuf;
	*c = clut;
	*t = tex;
}

void
polyregion(char *name, uintptr_t img, const void *c, uint32_t n, uint32_t nc)
{
	int i;

	for (i = 0; i < nregions; i++)
		if (strcmp(regions[i].name, name) == 0) {
			regions[i].img = img;
			regions[i].c = c;
			regions[i].n = n;
			regions[i].nc = nc;
			return;
		}
	region(name, img, c, n, nc);
}

void
polysetraw(void *c, uint32_t v)
{
	setraw(c, v);
}

void
polysetptr(void *c, void *p)
{
	setptr(c, p);
}

void
polysetrnd(void *c)
{
	setrnd(c);
}

void
polycolor(int32_t type, int32_t mode)
{
	colorptr = type < 0 ? 0 : colorof(type, mode, colorptr);
}

int
polysafe(const void *p, int n, int32_t type)
{
	return bodysafe(p, n, type);
}

/* ours of every datum and site kept, or put back, about a run of ours alone */
void
polyours(int keep)
{
	static U8 *buf;
	static size_t n;
	Var *t[3];
	size_t nt[3], i, j;
	U8 *p;

	moreinit();
	t[0] = vars;
	nt[0] = nelem(vars);
	t[1] = sites;
	nt[1] = nelem(sites);
	t[2] = morevars;
	nt[2] = nelem(morevars);
	if (buf == NULL) {
		for (j = 0; j < 3; j++)
			for (i = 0; i < nt[j]; i++)
				n += oursize(&t[j][i]);
		buf = malloc(n);
		if (buf == NULL) {
			fail("out of memory");
			exit(2);
		}
	}
	p = buf;
	for (j = 0; j < 3; j++)
		for (i = 0; i < nt[j]; i++) {
			if (keep)
				memcpy(p, t[j][i].c, oursize(&t[j][i]));
			else
				memcpy(t[j][i].c, p, oursize(&t[j][i]));
			p += oursize(&t[j][i]);
		}
}

int
polyboth(void (*call)(int, void*), void *arg, char *what)
{
	partsall();
	return bothmore(call, arg, what);
}
