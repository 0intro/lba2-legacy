#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <system/adeline.h>
#include <system/cpu.h>
#include <system/chooser.h>
#include <svga/logphys.h>
#include <svga/screenxy.h>
#include <svga/clip.h>
#include <3d/datamat.h>
#include <3d/camera.h>
#include <3d/proj.h>
#include <3d/mat.h>
#include <3d/copymat.h>
#include <3d/imattra.h>
#include <3d/lrot3d.h>
#include <3d/rot3d.h>
#include <3d/rotmat.h>
#include <3d/rotralis.h>
#include <3d/lproj.h>
#include <3d/light.h>
#include <polygon/poly.h>
#include <polygon/filler.h>
#include <object/aff_obj.h>
#include <anim/libinit.h>
#include "abi.h"
#include "asmoracle.h"
#include "thunks.h"

/*
 * The tests of lib386/object/aff_obj.asm:
 *
 *	affobj	BodyDisplay, BodyDisplay_AlphaBeta and ObjectDisplay on
 *		random bodies, still and animated, of points in groups,
 *		polygons of every type and kind, lines and spheres, at
 *		random places and angles before cameras in perspective and
 *		in isometry, the near plane and the screen's edges among
 *		them, random lights, clip windows and modes of
 *		Switch_Fillers, each CPU of cpus in turn, TestVisible and
 *		the 3D library's pointers through Chooser from their start,
 *		the 387 under each control word of cws, ObjectDisplay
 *		finding its body through TransFctBody at times, bodies at
 *		odd offsets and spheres on the camera's plane or as large
 *		as their words hold among them
 *	affgame	the same on BODY.HQR's bodies, under -g
 *
 * Both sides draw into apoly.c's arena, the screen and the Z buffer
 * between guard bytes and the textures, from the same state: the
 * module's data and the libraries' random, or as the case before left
 * them. After each call the value returned, the screen and the Z
 * buffer, every datum of the module, of lib386/3d and of
 * lib386/pol_work, ScreenXMin to ScreenYMax among them, the pointers
 * Chooser sets, the code they patch and the 387 are compared. Ours
 * runs alone first, its state kept and put back, Fill_Poly weighing
 * each polygon: a case where the assembly would fault runs on neither
 * side, a polygon whose slopes idiv cannot hold in its fillers, a
 * projection by integers whose quotient leaves the longs, or in
 * isometry a point of depth 0, which divides 2^30 for W. The factors
 * of the projection stay within 2^11, which keeps a sphere's radius
 * within idiv's quotient, and a line's Z in the Z buffer comes in
 * perspective alone, where aff_obj.asm computes it.
 */

/* aff_obj.c's data, in aff_obj.asm's order, and its forms of TestVisible */
typedef S32	Func_TestVisible(const U8*);
extern Func_TestVisible	*TestVisible;
Func_TestVisible	Init_TestVisible, TestVisibleI, TestVisibleF;
extern U8	*PtrTextures, *lBody;
extern U32	*Off_Sort, Nb_Sort;
extern S32	PosXWr, PosYWr, PosZWr;
extern TYPE_MAT	TabMat[30];
extern T_OBJ_POINT	Obj_ListRotatedPoints[550];
extern TYPE_PT	Obj_ListProjectedPoints[550];
extern TYPE_VT16	ListNormEnv[8];
extern S16	ListLights[1100];
extern U32	ListSort[1100];
extern Struc_Point	ListFillPoly[4];
extern S32	TransX, TransY, TransZ;
extern T_GROUP_INFO	*ListGroupAnim;
extern U8	*PtrPoints, *PtrNormales, *PtrNormFaces;
extern T_OBJ_POINT	*PtrRotPoints;
extern S16	*PtrListLights, *PtrListLightsFaces;
extern S32	NbGroupes;
extern U8	*PtrGroupes;
extern TYPE_MAT	*Current_Matrix;
extern Func_TransNumPtr	*TransFctBody;
extern TYPE_MAT	*Table_Matrix[30];

/* rotlisti.c's code that RotTransListI patches */
extern S32	patch_Delta0, patch_Delta1, patch_Delta2;
extern S32	patch_M11, patch_M12, patch_M13, patch_M21, patch_M23, patch_M22_M32;
extern S32	patch_M31, patch_M32, patch_M33, patch_MTX, patch_MTY, patch_MTZ;
extern uintptr_t	patch_End;

/* litlist.c's LightList and its forms */
typedef void	Func_LightList(TYPE_MAT*, S16*, TYPE_VT16*, S32);
extern Func_LightList	*LightList;
Func_LightList	LightListI, LightListF, LightListM;

enum
{
	Npts = 550,	/* aff_obj.asm's points, and its sort list's entities */
	Nlights = 1100,	/* its lights */
	Nmat = 30,	/* its matrices */
	Width = 320,	/* apoly.c's screen, its widest line, and the arena's tables */
	Height = 240,
	Maxpitch = 400,
	Guard = 2048,
	Ntex = 256*256,
	Nclut = 2*256*256,
	Hdr = 96,	/* a body's header */
	Maxbody = 64*1024,	/* the bytes of a random body */
	Nbody = 4,	/* the bodies TransFctBody finds by number */
	Ncases = 3000,	/* the random cases */
	Block = 50,	/* the cases on a CPU */
};

/* the kinds of a random body, and of the view the case takes */
enum
{
	Plain,	/* about a target the camera follows */
	Wide,	/* before viewwide's camera, across the words */
	Far,	/* 2^15 before viewwide's camera, its factors past 2^16 */
};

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

/* the word or long v at p, its first byte the lowest */
static void
put16(U8 *p, U32 v)
{
	p[0] = (U8)v;
	p[1] = (U8)(v >> 8);
}

static void
put32(U8 *p, U32 v)
{
	put16(p, v);
	put16(p + 2, v >> 16);
}

static U32
get32(const U8 *p)
{
	return (U32)p[0] | (U32)p[1]<<8 | (U32)p[2]<<16 | (U32)p[3]<<24;
}

/* how a datum compares */
enum
{
	Raw,	/* its bytes */
	Ptr,	/* its pointers, by the region each points into and where */
	Fn,	/* a pointer to code, by the routine */
};

/*
 * The regions the module's pointers point into, the image's and ours:
 * the body, an object's frames from the group before the first, the
 * textures, and the module's tables. A pointer one past a region's
 * end lies in it, unless another region starts there.
 */
enum
{
	Rbody,
	Rframes,
	Rtex,
	Rmat,
	Rrot,
	Rlights,
	Rsort,
	Nregions,
};

typedef struct Region Region;
struct Region
{
	char	*name;
	uintptr_t	img;
	const void	*c;
	uint32_t	n;	/* its bytes in the image */
	uint32_t	nc;	/* ours */
};

static Region	regions[Nregions] = {
	{ "the body", 0, NULL, 0, 0 },
	{ "the frames", 0, NULL, 0, 0 },
	{ "the textures", 0, NULL, 0, 0 },
	{ "TabMat", 0, NULL, 0, 0 },
	{ "Obj_ListRotatedPoints", 0, NULL, 0, 0 },
	{ "ListLights", 0, NULL, 0, 0 },
	{ "ListSort", 0, NULL, 0, 0 },
};

/* the routines a pointer to code of the module holds, the image's address of each and ours */
enum
{
	Cnone,
	Cinit,
	Cvisi,
	Cvisf,
	Ctrans,
	Ncodes,
};

typedef struct Code Code;
struct Code
{
	char	*name;
	uint32_t	img;
	VOID_FUNC	*c;
};

static Code	codes[Ncodes];

/* a datum of the module, or one it writes: the image's at a symbol and an offset, and ours */
typedef struct Datum Datum;
struct Datum
{
	char	*name;
	char	*sym;
	uint32_t	off;
	void	*ours;
	uint32_t	n;	/* its bytes in the image */
	int	kind;
	int	count;	/* its pointers */
	uintptr_t	a;	/* the image's address */
};

#define D(var, sym, off, kind)	{ #var, sym, off, &var, 4, kind, 1, 0 }
#define A(var, sym, off, n)	{ #var, sym, off, var, n, Raw, 1, 0 }

static Datum	data[] = {
	D(TestVisible, "LongRotate", 8, Fn),
	D(PtrTextures, "LongRotate", 12, Ptr),
	D(ObjPtrMap, "ObjPtrMap", 0, Ptr),
	D(lBody, "ObjPtrMap", 4, Ptr),
	D(Off_Sort, "ObjPtrMap", 8, Ptr),
	D(Nb_Sort, "ObjPtrMap", 12, Raw),
	D(PosXWr, "ObjPtrMap", 16, Raw),
	D(PosYWr, "ObjPtrMap", 20, Raw),
	D(PosZWr, "ObjPtrMap", 24, Raw),
	A(TabMat, "ObjPtrMap", 32, sizeof TabMat),
	A(Obj_ListRotatedPoints, "Obj_ListRotatedPoints", 0, 8*Npts),
	A(Obj_ListProjectedPoints, "Obj_ListRotatedPoints", 4400, 4*Npts),
	A(ListNormEnv, "Obj_ListRotatedPoints", 6600, 64),
	A(ListLights, "Obj_ListRotatedPoints", 6664, 2*Nlights),
	A(ListSort, "Obj_ListRotatedPoints", 8864, 4*Nlights),
	A(ListFillPoly, "Obj_ListRotatedPoints", 13264, 64),
	D(TransX, "Obj_ListRotatedPoints", 13328, Raw),
	D(TransY, "Obj_ListRotatedPoints", 13332, Raw),
	D(TransZ, "Obj_ListRotatedPoints", 13336, Raw),
	D(ListGroupAnim, "Obj_ListRotatedPoints", 13340, Ptr),
	D(PtrPoints, "Obj_ListRotatedPoints", 13344, Ptr),
	D(PtrNormales, "Obj_ListRotatedPoints", 13348, Ptr),
	D(PtrNormFaces, "Obj_ListRotatedPoints", 13352, Ptr),
	D(PtrRotPoints, "Obj_ListRotatedPoints", 13356, Ptr),
	D(PtrListLights, "Obj_ListRotatedPoints", 13360, Ptr),
	D(PtrListLightsFaces, "Obj_ListRotatedPoints", 13364, Ptr),
	D(NbGroupes, "Obj_ListRotatedPoints", 13368, Raw),
	D(PtrGroupes, "Obj_ListRotatedPoints", 13372, Ptr),
	D(Current_Matrix, "Obj_ListRotatedPoints", 13376, Ptr),
	D(TransFctBody, "TransFctBody", 0, Fn),
	{ "Table_Matrix", "TransFctBody", 4, Table_Matrix, 4, Ptr, Nmat, 0 },
	D(Chooser_RtnI, "Chooser_RtnI", 0, Fn),
	D(Chooser_RtnF, "Chooser_RtnF", 0, Fn),
	D(Chooser_RtnM, "Chooser_RtnM", 0, Fn),
	D(Chooser_RtnMF, "Chooser_RtnMF", 0, Fn),
};

/* a datum's bytes in the image, and ours */
static size_t
imgsize(const Datum *d)
{
	return d->kind == Raw ? d->n : 4*(size_t)d->count;
}

static size_t
oursize(const Datum *d)
{
	if (d->kind == Raw)
		return d->n;
	if (d->kind == Fn)
		return sizeof (VOID_FUNC*);
	return (size_t)d->count*sizeof (void*);
}

/* where a pointer, the image's or ours, points */
typedef struct Id Id;
struct Id
{
	int32_t	what;	/* a region's index, or -1 */
	uint32_t	off;	/* the offset, or the pointer's low 32 bits */
};

static Id
ptrid(uintptr_t v, int img)
{
	uintptr_t b;
	uint32_t n;
	Id id;
	int i, past;

	for (past = 0; past < 2; past++)
		for (i = 0; i < Nregions; i++) {
			b = img ? regions[i].img : (uintptr_t)regions[i].c;
			n = img ? regions[i].n : regions[i].nc;
			if (b != 0 && (past ? v - b == n : v - b < n)) {
				id.what = i;
				id.off = (uint32_t)(v - b);
				return id;
			}
		}
	id.what = -1;
	id.off = (uint32_t)v;
	return id;
}

/* which routine of codes a pointer to code holds, -1 for none of them */
static int32_t
imgcode(uint32_t v)
{
	int32_t i;

	for (i = 0; i < Ncodes; i++)
		if (v == codes[i].img)
			return i;
	return -1;
}

static int32_t
ourcode(VOID_FUNC *f)
{
	int32_t i;

	for (i = 0; i < Ncodes; i++)
		if (f == codes[i].c)
			return i;
	return -1;
}

/* the image's pointer k of a datum, and ours */
static uint32_t
imgptr(const Datum *d, int k)
{
	return get32((const U8*)d->a + 4*k);
}

static uintptr_t
ourptr(const Datum *d, int k)
{
	void *p;

	memcpy(&p, (const U8*)d->ours + k*sizeof p, sizeof p);
	return (uintptr_t)p;
}

static VOID_FUNC*
ourfn(const Datum *d)
{
	VOID_FUNC *f;

	memcpy(&f, d->ours, sizeof f);
	return f;
}

/* Whether the image's datum and ours agree, a failure said for each one apart. */
static int
datumsame(const Datum *d, char *what)
{
	const U8 *a, *c;
	int32_t x, y;
	Id ia, ic;
	int k, ok;
	size_t i;

	switch (d->kind) {
	case Raw:
		a = (const U8*)d->a;
		c = d->ours;
		if (same(a, c, d->n))
			return 1;
		for (i = 0; i < d->n && a[i] == c[i]; i++)
			;
		fail("%s: %s byte %zu %#x, want %#x", what, d->name, i, c[i], a[i]);
		return 0;
	case Fn:
		x = imgcode(imgptr(d, 0));
		y = ourcode(ourfn(d));
		if (same(&x, &y, sizeof y))
			return 1;
		fail("%s: %s %s, want %s", what, d->name, y < 0 ? "another" : codes[y].name,
			x < 0 ? "another" : codes[x].name);
		return 0;
	}
	ok = 1;
	for (k = 0; k < d->count; k++) {
		ia = ptrid(imgptr(d, k), 1);
		ic = ptrid(ourptr(d, k), 0);
		if (same(&ia, &ic, sizeof ic))
			continue;
		fail("%s: %s[%d] %s+%#x, want %s+%#x", what, d->name, k,
			ic.what < 0 ? "address" : regions[ic.what].name, ic.off,
			ia.what < 0 ? "address" : regions[ia.what].name, ia.off);
		ok = 0;
	}
	return ok;
}

/* Whether every datum agrees. */
static int
datasame(char *what)
{
	size_t i;
	int ok;

	ok = 1;
	for (i = 0; i < nelem(data); i++)
		ok &= datumsame(&data[i], what);
	return ok;
}

/* The pointer k of a datum of both sides set into region r at off, or to NULL where r is -1. */
static void
setptr(Datum *d, int k, int r, uint32_t off)
{
	uint32_t a;
	void *p;

	a = 0;
	p = NULL;
	if (r >= 0) {
		a = (uint32_t)(regions[r].img + off);
		p = (U8*)regions[r].c + off;
	}
	put32((U8*)d->a + 4*k, a);
	memcpy((U8*)d->ours + k*sizeof p, &p, sizeof p);
}

/* A pointer to code of both sides set to the routine k of codes. */
static void
setfn(Datum *d, int k)
{
	put32((U8*)d->a, codes[k].img);
	memcpy(d->ours, &codes[k].c, sizeof codes[k].c);
}

/* A raw datum of both sides set to random bytes. */
static void
setrnd(Datum *d)
{
	rndbytes(d->ours, d->n);
	memcpy((void*)d->a, d->ours, d->n);
}

/* the datum of ours at c */
static Datum*
datum(const void *c)
{
	size_t i;

	for (i = 0; i < nelem(data); i++)
		if (data[i].ours == c)
			return &data[i];
	fail("no datum at %p", c);
	exit(2);
}

/*
 * The data as both sides start, which the test puts back at its end,
 * and ours alone kept about a run of ours.
 */
static U8	*dimg, *dours, *dprobe;

static void
datakeep(U8 *img, U8 *ours)
{
	size_t i;

	for (i = 0; i < nelem(data); i++) {
		if (img != NULL) {
			memcpy(img, (void*)data[i].a, imgsize(&data[i]));
			img += imgsize(&data[i]);
		}
		memcpy(ours, data[i].ours, oursize(&data[i]));
		ours += oursize(&data[i]);
	}
}

static void
databack(const U8 *img, const U8 *ours)
{
	size_t i;

	for (i = 0; i < nelem(data); i++) {
		if (img != NULL) {
			memcpy((void*)data[i].a, img, imgsize(&data[i]));
			img += imgsize(&data[i]);
		}
		memcpy(data[i].ours, ours, oursize(&data[i]));
		ours += oursize(&data[i]);
	}
}

/*
 * The 3D library's pointers to the forms Chooser picks, which the
 * module calls through: each one's forms, the image's by symbol and
 * ours, and both as they start.
 */
typedef struct Form Form;
struct Form
{
	char	*name;
	void	*ours;
	char	*forms[5];
	VOID_FUNC	*c[5];
};

static const Form	forms[] = {
	{ "LongRotatePoint", &LongRotatePoint, { "LongRotatePointI", "LongRotatePointF", "LongRotatePointM" },
		{ (VOID_FUNC*)LongRotatePointI, (VOID_FUNC*)LongRotatePointF, (VOID_FUNC*)LongRotatePointM } },
	{ "RotatePoint", &RotatePoint, { "RotatePointI", "LongRotatePointF", "RotatePointM" },
		{ (VOID_FUNC*)RotatePointI, (VOID_FUNC*)LongRotatePointF, (VOID_FUNC*)RotatePointM } },
	{ "RotatePointNoMMX", &RotatePointNoMMX, { "RotatePointI", "LongRotatePointF" },
		{ (VOID_FUNC*)RotatePointI, (VOID_FUNC*)LongRotatePointF } },
	{ "RotateMatrix", &RotateMatrix, { "RotateMatrixI", "RotateMatrixU" },
		{ (VOID_FUNC*)RotateMatrixI, (VOID_FUNC*)RotateMatrixU } },
	{ "CopyMatrix", &CopyMatrix, { "CopyMatrixI", "CopyMatrixF", "CopyMatrixM" },
		{ (VOID_FUNC*)CopyMatrixI, (VOID_FUNC*)CopyMatrixF, (VOID_FUNC*)CopyMatrixM } },
	{ "InitMatrixTrans", &InitMatrixTrans, { "InitMatrixTransI", "InitMatrixTransF", "InitMatrixTransM" },
		{ (VOID_FUNC*)InitMatrixTransI, (VOID_FUNC*)InitMatrixTransF, (VOID_FUNC*)InitMatrixTransM } },
	{ "RotTransList", &RotTransList, { "RotTransListI", "RotTransListF", "RotTransListM" },
		{ (VOID_FUNC*)RotTransListI, (VOID_FUNC*)RotTransListF, (VOID_FUNC*)RotTransListM } },
	{ "ProjectList", &ProjectList,
		{ "ProjectListInit", "ProjectList3DI", "ProjectList3DF", "ProjectList3DMF", "ProjectListIso" },
		{ (VOID_FUNC*)ProjectListInit, (VOID_FUNC*)ProjectList3DI, (VOID_FUNC*)ProjectList3DF,
			(VOID_FUNC*)ProjectList3DMF, (VOID_FUNC*)ProjectListIso } },
	{ "ProjectList3D", &ProjectList3D, { "ProjectList3DI", "ProjectList3DF", "ProjectList3DMF" },
		{ (VOID_FUNC*)ProjectList3DI, (VOID_FUNC*)ProjectList3DF, (VOID_FUNC*)ProjectList3DMF } },
	{ "LightList", &LightList, { "LightListI", "LightListF", "LightListM" },
		{ (VOID_FUNC*)LightListI, (VOID_FUNC*)LightListF, (VOID_FUNC*)LightListM } },
};

static uint32_t	form0img[nelem(forms)];	/* as each starts */
static VOID_FUNC	*form0c[nelem(forms)];

/* which form a pointer holds, 0 its start, -1 none of them */
static int32_t
formof(int i, int img)
{
	VOID_FUNC *f;
	uint32_t v;
	int32_t k;

	if (img) {
		v = get32((const U8*)sym(forms[i].name));
		if (v == form0img[i])
			return 0;
		for (k = 0; k < 5 && forms[i].forms[k] != NULL; k++)
			if (v == (uint32_t)sym(forms[i].forms[k]))
				return k + 1;
		return -1;
	}
	memcpy(&f, forms[i].ours, sizeof f);
	if (f == form0c[i])
		return 0;
	for (k = 0; k < 5 && forms[i].c[k] != NULL; k++)
		if (f == forms[i].c[k])
			return k + 1;
	return -1;
}

/* Whether each pointer holds the same form on both sides. */
static int
formssame(char *what)
{
	int32_t a, c;
	size_t i;
	int ok;

	ok = 1;
	for (i = 0; i < nelem(forms); i++) {
		a = formof((int)i, 1);
		c = formof((int)i, 0);
		if (same(&a, &c, sizeof c))
			continue;
		fail("%s: %s holds %s, want %s", what, forms[i].name,
			c <= 0 ? (c == 0 ? "its start" : "another") : forms[i].forms[c - 1],
			a <= 0 ? (a == 0 ? "its start" : "another") : forms[i].forms[a - 1]);
		ok = 0;
	}
	return ok;
}

/*
 * Whether the code RotTransListI patched holds what ours do, each site
 * at its label's offset: the deltas from Dst to Src by the region Src
 * lies in, Src being Dst plus them, the end as its distance from
 * Obj_ListRotatedPoints, the rest as they are.
 */
static int
patchsame(char *what)
{
	static const struct
	{
		char	*label;
		int	off;
		S32	*ours;
	} sites[] = {
		{ "patch_Delta0", 3, &patch_Delta0 },
		{ "patch_Delta1", 3, &patch_Delta1 },
		{ "patch_Delta2", 3, &patch_Delta2 },
		{ "patch_M11", 2, &patch_M11 },
		{ "patch_M12", 2, &patch_M12 },
		{ "patch_M13", 2, &patch_M13 },
		{ "patch_M21", 2, &patch_M21 },
		{ "patch_M22_M32", 1, &patch_M22_M32 },
		{ "patch_M23", 2, &patch_M23 },
		{ "patch_M31", 2, &patch_M31 },
		{ "patch_M32", 1, &patch_M32 },
		{ "patch_M33", 2, &patch_M33 },
		{ "patch_MTX", 3, &patch_MTX },
		{ "patch_MTY", 3, &patch_MTY },
		{ "patch_MTZ", 3, &patch_MTZ },
	};
	uintptr_t ad, cd;
	uint32_t a, c;
	Id ia, ic;
	size_t i;
	int ok;

	ok = 1;
	ad = regions[Rrot].img;
	cd = (uintptr_t)regions[Rrot].c;
	for (i = 0; i < nelem(sites); i++) {
		a = get32((const U8*)sym(sites[i].label) + sites[i].off);
		c = (uint32_t)*sites[i].ours;
		if (i < 3) {
			ia = ptrid(ad + (uintptr_t)(intptr_t)(S32)a, 1);
			ic = ptrid(cd + (uintptr_t)(intptr_t)(S32)c, 0);
			if (same(&ia, &ic, sizeof ic))
				continue;
			fail("%s: %s Dst plus %s+%#x, want %s+%#x", what, sites[i].label,
				ic.what < 0 ? "address" : regions[ic.what].name, ic.off,
				ia.what < 0 ? "address" : regions[ia.what].name, ia.off);
			ok = 0;
			continue;
		}
		if (!same(&a, &c, sizeof c)) {
			fail("%s: %s %#x, want %#x", what, sites[i].label, c, a);
			ok = 0;
		}
	}
	a = get32((const U8*)sym("patch_End") + 2) - (uint32_t)ad;
	c = (uint32_t)(patch_End - cd);
	if (!same(&a, &c, sizeof c)) {
		fail("%s: patch_End Obj_ListRotatedPoints plus %#x, want %#x", what, c, a);
		ok = 0;
	}
	return ok;
}

/* the bodies TransFctBody finds by number, ours and as the image's code reads them */
static U8	*bodies[Nbody];
uint32_t	bodywords[Nbody];

/* The address of the body numbered num, ours: TransFctBody's. */
static void*
transbodyc(S32 num)
{
	return bodies[num];
}

/*
 * transbody: the image's TransFctBody, ESI a body's number made its
 * address, as the game's GivePtrBody makes it. A replay runs no image:
 * there it stands in alone.
 */
void	transbody(void);
#ifndef REPLAY
__asm__(
	".text\n"
	".globl transbody\n"
	"transbody:\n"
	"	movl bodywords(,%esi,4), %esi\n"
	"	ret\n"
);
#else
void
transbody(void)
{
}
#endif

/* the arena's buffers, apoly.c's */
static U8	*scr, *clut, *tex;
static U16	*zbuf;

/* The module's data, its codes, the regions and the forms, found once, and the state kept as both sides start. */
static void
objstart(void)
{
	static int done;
	size_t i, n, m;
	U32 init;

	polyenter();
	a3dstart();
	polybufs(&scr, &zbuf, &clut, &tex);
	if (!done) {
		done = 1;
		n = 0;
		m = 0;
		for (i = 0; i < nelem(data); i++) {
			data[i].a = sym(data[i].sym) + data[i].off;
			n += imgsize(&data[i]);
			m += oursize(&data[i]);
		}
		dimg = malloc(n);
		dours = malloc(m);
		dprobe = malloc(m);
		if (dimg == NULL || dours == NULL || dprobe == NULL) {
			fail("out of memory");
			exit(2);
		}
		init = get32((const U8*)datum(&TestVisible)->a);
		codes[Cnone].name = "none";
		codes[Cinit].name = "Init_TestVisible";
		codes[Cinit].img = init;
		codes[Cinit].c = (VOID_FUNC*)Init_TestVisible;
		codes[Cvisi].name = "TestVisibleI";
		codes[Cvisi].c = (VOID_FUNC*)TestVisibleI;
		codes[Cvisf].name = "TestVisibleF";
		codes[Cvisf].c = (VOID_FUNC*)TestVisibleF;
		codes[Ctrans].name = "transbody";
		codes[Ctrans].img = (uint32_t)(uintptr_t)transbody;
		codes[Ctrans].c = (VOID_FUNC*)transbodyc;
		if (!replaying) {
			codes[Cvisi].img = get32((const U8*)(uintptr_t)init + 6);
			codes[Cvisf].img = get32((const U8*)(uintptr_t)init + 16);
			if (sym("ObjPtrMap") - sym("LongRotate") != 16
			|| sym("Obj_ListRotatedPoints") - sym("ObjPtrMap") != 32 + sizeof TabMat
			|| sym("TransFctBody") - sym("Obj_ListRotatedPoints") != 13380)
				fail("aff_obj.asm's data lie elsewhere in the image");
		}
		for (i = 0; i < nelem(forms); i++) {
			form0img[i] = get32((const U8*)sym(forms[i].name));
			memcpy(&form0c[i], forms[i].ours, sizeof form0c[i]);
		}
		regions[Rmat].img = datum(TabMat)->a;
		regions[Rmat].c = TabMat;
		regions[Rmat].n = regions[Rmat].nc = sizeof TabMat;
		regions[Rrot].img = datum(Obj_ListRotatedPoints)->a;
		regions[Rrot].c = Obj_ListRotatedPoints;
		regions[Rrot].n = regions[Rrot].nc = 8*Npts;
		regions[Rlights].img = datum(ListLights)->a;
		regions[Rlights].c = ListLights;
		regions[Rlights].n = regions[Rlights].nc = 2*Nlights;
		regions[Rsort].img = datum(ListSort)->a;
		regions[Rsort].c = ListSort;
		regions[Rsort].n = regions[Rsort].nc = 4*Nlights;
	}
	regions[Rtex].img = (uintptr_t)tex;
	regions[Rtex].c = tex;
	regions[Rtex].n = regions[Rtex].nc = Ntex + Guard;
	polyregion("ListFillPoly", datum(ListFillPoly)->a, ListFillPoly, 64, 64);
	datakeep(dimg, dours);
}

/* The state both sides started from put back. */
static void
objend(void)
{
	fpucw = 0x037f;
	databack(dimg, dours);
	a3dback();
	polyleave();
	regions[Rbody].img = 0;
	regions[Rbody].c = NULL;
	regions[Rframes].img = 0;
	regions[Rframes].c = NULL;
}

/* An angle: often within the game's 4096, at times any. */
static S32
rndangle(void)
{
	U32 v;

	v = rnd();
	if (v % 8 == 0)
		return (S32)(v >> 3);
	return (S32)(v >> 3 & 4095);
}

/* A texture's repeat, the game's: often whole, at times a power of two less one in each way, or any. */
static U32
rndmask(void)
{
	U32 v;

	v = rnd();
	switch (v % 4) {
	case 0:
		return 0xffff;
	case 1:
		return (0xff00u << (v >> 8 & 7) & 0xff00) | (0xffu >> (v >> 16 & 7));
	case 2:
		return v >> 8 & 0x3f3f;
	default:
		return v >> 16;
	}
}

/* a random normal: within the unit's 2^14, at times any */
static void
rndnormal(U8 *p, U32 group)
{
	U32 v;
	int k;

	v = rnd();
	for (k = 0; k < 3; k++)
		if (v%8 == 0)
			put16(p + 2*k, rnd());
		else
			put16(p + 2*k, (U32)rndin(-16384, 16384));
	put16(p + 6, group);
}

/*
 * A random body at b: points in groups, a normal each, faces' normals,
 * blocks of polygons of every type and kind, lines, spheres and
 * textures, of animated's Info, its sorting and transparency random,
 * its points and its polygons at odd offsets at times. Where kind is
 * Wide, its points lie across the words at one depth before
 * viewwide's camera, but four about the camera, the centres of half
 * its spheres. Where kind is Far, its points lie 2^15 away, about the
 * axis at times, its spheres as large as their words hold. Its bytes.
 */
static U32
rndbody(U8 *b, int animated, int kind)
{
	U32 cnt[Nmat], nfs[Nmat], first[Nmat];
	U32 npts, ng, nf, nt, ne, np, nl, ns, o, k, i, n, w, type, size, mask, quad, env, flat, near, pad;
	U32 og, op, on, onf, opo, ol, os, ot;
	S32 r, z, zflat;
	U8 *p;

	if (rnd()%8 == 0)
		npts = (U32)rndin(150, Npts);
	else
		npts = (U32)rndin(3, 100);
	if (animated)
		ng = (U32)rndin(1, npts < Nmat ? (S32)npts : Nmat);
	else
		ng = (U32)rndin(1, 3);
	for (k = 0; k < ng; k++) {
		cnt[k] = 1;
		nfs[k] = 0;
	}
	for (i = ng; i < npts; i++)
		cnt[rnd() % ng]++;
	nf = 0;
	if (rnd()%4 != 0)
		nf = (U32)rndin(0, 200);
	for (i = 0; i < nf; i++)
		nfs[rnd() % ng]++;
	nt = (U32)rndin(1, 8);
	if (rnd()%8 == 0)
		ne = (U32)rndin(200, Npts);
	else
		ne = (U32)rndin(1, 120);
	nl = 0;
	if (rnd()%3 == 0)
		nl = (U32)rndin(0, (S32)ne/4);
	ns = 0;
	if (rnd()%3 == 0)
		ns = (U32)rndin(0, (S32)ne/4);
	np = ne - nl - ns;
	pad = 0;
	if (rnd()%4 == 0)
		pad = (U32)rndin(1, 3);
	og = Hdr + pad;
	op = og + 8*ng;
	on = op + 8*npts;
	onf = on + 8*npts;
	pad = 0;
	if (rnd()%4 == 0)
		pad = (U32)rndin(1, 3);
	opo = onf + 8*nf + pad;
	near = kind == Wide && npts > 8 ? 4 : 0;

	r = 32767;
	if (rnd()%16 != 0)
		r = rndin(20, 2000);
	flat = rnd()%8 == 0;
	zflat = rndin(-r, r);
	if (kind == Wide)
		zflat = -rndin(980, 1020);
	o = op;
	for (k = 0, i = 0; k < ng; k++) {
		first[k] = i;
		for (n = 0; n < cnt[k]; n++, i++, o += 8) {
			put16(b + o, (U32)rndin(-r, r));
			put16(b + o + 2, (U32)rndin(-r, r));
			z = flat ? zflat : rndin(-r, r);
			if (kind == Wide && i + near < npts) {
				put16(b + o, (U32)rndin(-15000, 15000));
				put16(b + o + 2, (U32)rndin(-15000, 15000));
				z = zflat;
			} else if (kind == Wide) {
				put16(b + o, (U32)rndin(-3, 3));
				put16(b + o + 2, (U32)rndin(-3, 3));
				z = rndin(-2, 2);
			} else if (kind == Far) {
				if (rnd()%2 == 0) {
					put16(b + o, (U32)rndin(-4, 4));
					put16(b + o + 2, (U32)rndin(-4, 4));
				}
				z = -32768 + rndin(0, 64);
			}
			put16(b + o + 4, (U32)z);
			put16(b + o + 6, k);
			if (rnd()%8 == 0)
				rndnormal(b + on + 8*i, rnd() % Nmat);
			else
				rndnormal(b + on + 8*i, k);
		}
	}
	for (i = 0; i < nf; i++)
		rndnormal(b + onf + 8*i, rnd() % Nmat);
	for (k = 0; k < ng; k++) {
		p = b + og + 8*k;
		put16(p, k == 0 ? 0 : rnd() % k);
		if (k == 0)
			put16(p + 2, 0);
		else if (rnd()%4 == 0)
			put16(p + 2, rnd() % npts);
		else
			put16(p + 2, first[PeekU16(p)] + rnd() % cnt[PeekU16(p)]);
		put16(p + 4, cnt[k]);
		put16(p + 6, nfs[k]);
	}

	o = opo;
	while (np > 0) {
		n = (U32)rndin(1, 30);
		if (n > np)
			n = np;
		np -= n;
		quad = rnd() % 2;
		env = rnd()%4 == 0;
		if (env)
			type = (U32)rndin(8, 23);
		else
			type = (U32)rndin(0, 23);
		if (env && rnd()%8 == 0)
			type = (U32)rndin(0, 7);
		w = type | (quad ? 0x8000 : 0) | (env ? 0x4000 : 0);
		if (rnd()%8 == 0)
			w |= rnd() & 0x3f00;
		put16(b + o, w);
		put16(b + o + 2, n);
		put32(b + o + 4, rnd());
		o += 8;
		if (env)
			size = 16;
		else if (type <= 7)
			size = 12;
		else
			size = quad ? 32 : 24;
		for (i = 0; i < n; i++, o += size) {
			rndbytes(b + o, size);
			for (k = 0; k < 3 + quad; k++)
				put16(b + o + 2*k, rnd() % (npts - near));
			put16(b + o + 10, rnd() % (npts + nf));
			if (env)
				put16(b + o + (quad ? 14 : 6), rnd() % nt);
			else if (type > 7 && quad) {
				put16(b + o + 28, rnd() % nt);
				put16(b + o + 30, 0);
			} else if (type > 7)
				put16(b + o + 6, rnd() % nt);
		}
	}
	ol = o;
	for (i = 0; i < nl; i++, o += 8) {
		put16(b + o, 0);
		if (rnd()%16 == 0)
			put16(b + o, (U32)rndin(1, 2));
		put16(b + o + 2, rnd());
		put16(b + o + 4, rnd() % npts);
		put16(b + o + 6, rnd() % npts);
	}
	os = o;
	for (i = 0; i < ns; i++, o += 8) {
		put16(b + o, rnd()%4 == 0);
		put16(b + o + 2, rnd());
		put16(b + o + 4, rnd() % npts);
		if (near > 0 && rnd()%2 == 0)
			put16(b + o + 4, npts - 1 - rnd() % near);
		if (rnd()%8 == 0)
			put16(b + o + 6, rnd());
		else if (kind == Far)
			put16(b + o + 6, (U32)rndin(16384, 32767));
		else
			put16(b + o + 6, (U32)rndin(1, 300));
	}
	ot = o;
	for (i = 0; i < nt; i++, o += 4) {
		mask = rndmask();
		put16(b + o, rnd() % (0x10000 - mask));
		put16(b + o + 2, mask);
	}

	w = rnd() & 0xff;
	if (animated)
		w |= MASK_OBJECT_ANIMATED;
	if (rnd()%8 == 0)
		w |= MASK_OBJECT_NO_SORT;
	if (rnd()%4 == 0)
		w |= MASK_OBJECT_TRANSPARENT;
	rndbytes(b, Hdr);
	put32(b, w);
	put16(b + 4, Hdr);
	put32(b + 32, ng);
	put32(b + 36, og);
	put32(b + 40, npts);
	put32(b + 44, op);
	put32(b + 48, npts);
	put32(b + 52, on);
	put32(b + 56, nf);
	put32(b + 60, onf);
	put32(b + 64, ne - nl - ns);
	put32(b + 68, opo);
	put32(b + 72, nl);
	put32(b + 76, ol);
	put32(b + 80, ns);
	put32(b + 84, os);
	put32(b + 88, nt);
	put32(b + 92, ot);
	return o;
}

/* a call's case: the routine, its arguments, the object, and what each side returned */
typedef struct Case Case;
struct Case
{
	int	which;	/* BodyDisplay, BodyDisplay_AlphaBeta, ObjectDisplay */
	S32	x, y, z, a, b, g;
	U8	*body;
	U32	n;	/* its bytes */
	T_OBJ_3D	*obj;
	S32	ret[2];	/* ours, the image's */
	S32	mode;	/* of Switch_Fillers */
	S32	t[3];	/* the camera's target */
};

static char	*names[] = { "BodyDisplay", "BodyDisplay_AlphaBeta", "ObjectDisplay" };

static void
objcall(int asm, void *arg)
{
	Case *c;

	c = arg;
	switch (c->which) {
	case 0:
		if (asm)
			c->ret[1] = asm_BodyDisplay(c->x, c->y, c->z, c->a, c->b, c->g, c->body);
		else
			c->ret[0] = BodyDisplay(c->x, c->y, c->z, c->a, c->b, c->g, c->body);
		break;
	case 1:
		if (asm)
			c->ret[1] = asm_BodyDisplay_AlphaBeta(c->x, c->y, c->z, c->a, c->b, c->g, c->body);
		else
			c->ret[0] = BodyDisplay_AlphaBeta(c->x, c->y, c->z, c->a, c->b, c->g, c->body);
		break;
	default:
		if (asm)
			c->ret[1] = asm_ObjectDisplay(c->obj);
		else
			c->ret[0] = ObjectDisplay(c->obj);
		break;
	}
}

/*
 * Fill_Poly as ours runs alone: each polygon weighed, its type kept for
 * the kind of Fill_Color it leaves, nothing drawn. A polygon of a
 * texture in perspective takes Ws within 2^20, the product of which by
 * a coordinate, shifted 8 bits down, Draw_Triangle's slopes hold in 32
 * bits.
 */
static int	unsafe;
static S32	types[Npts];
static int	ntypes;

static S32
weigh(S32 type, S32 color, S32 n, Struc_Point *p)
{
	S32 k;

	(void)color;
	if (ntypes < (int)nelem(types))
		types[ntypes++] = type;
	if (!polysafe(p, (int)n, type))
		unsafe = 1;
	for (k = 0; k < n && type >= POLY_TEXTURE_Z; k++)
		if ((S32)p[k].Pt_W > 1<<20 || (S32)p[k].Pt_W < -(1<<20))
			unsafe = 1;
	return 0;
}

/* whether idiv faults dividing n by d */
static int
idivfaults(int64_t n, S32 d)
{
	int64_t q;

	if (d == 0)
		return 1;
	q = n / d;
	return q < INT32_MIN || q > INT32_MAX;
}

/*
 * Whether the assembly would fault on the body's points as ours turned
 * them: ProjectList3DI's idiv, or in isometry a point of depth 0 for W.
 */
static int
pointsfault(const U8 *body)
{
	T_OBJ_POINT *p;
	S32 n, k, x, y, z;

	n = (S32)get32(body + 40);
	for (k = 0; k < n && k < Npts; k++) {
		p = &Obj_ListRotatedPoints[k];
		if (TypeProj != TYPE_3D) {
			if ((S32)((U32)p->Z + (U32)PosZWr) == 0)
				return 1;
			continue;
		}
		if (ProjectList != ProjectList3DI)
			continue;
		z = (S32)(0 - (U32)PosZWr - (U32)p->Z);
		if (z < NearClip)
			continue;
		x = (S32)((U32)p->X + (U32)PosXWr);
		y = (S32)(0 - ((U32)p->Y + (U32)PosYWr));
		if (idivfaults((int64_t)x*LFactorX, z) || idivfaults((int64_t)y*LFactorY, z))
			return 1;
	}
	return 0;
}

/*
 * Whether the case runs on both sides: ours alone first, its state
 * kept and put back about it, the screen and the Z buffer which its
 * lines and spheres draw in, Fill_Poly weighing its polygons.
 */
static int
weighcase(Case *c)
{
	static U8 *s, *zb;
	int k, bad;

	if (s == NULL) {
		s = malloc(Maxpitch*Height);
		zb = malloc(2*Maxpitch*Height);
		if (s == NULL || zb == NULL) {
			fail("out of memory");
			exit(2);
		}
	}
	memcpy(s, scr, Maxpitch*Height);
	memcpy(zb, zbuf, 2*Maxpitch*Height);
	polyours(1);
	a3dours(1);
	datakeep(NULL, dprobe);
	unsafe = 0;
	ntypes = 0;
	Fill_Poly = weigh;
	x87reset();
	objcall(0, c);
	bad = unsafe || pointsfault(lBody);
	databack(NULL, dprobe);
	a3dours(0);
	polyours(0);
	memcpy(scr, s, Maxpitch*Height);
	memcpy(zbuf, zb, 2*Maxpitch*Height);
	if (bad)
		return 0;
	for (k = 0; k < ntypes; k++)
		polycolor(types[k], c->mode);
	return 1;
}

/*
 * The case run on both sides, the assembly first, from a clean 387:
 * whether everything agrees after it.
 */
static int
runcase(Case *c, char *what)
{
	int ok;

	fpuclean();
	ok = polyboth(objcall, c, what);
	if (!same(&c->ret[1], &c->ret[0], sizeof c->ret[0])) {
		fail("%s: returned %d, want %d", what, c->ret[0], c->ret[1]);
		ok = 0;
	}
	ok &= datasame(what);
	ok &= a3dsame(what);
	ok &= formssame(what);
	if (RotTransList == RotTransListI)
		ok &= patchsame(what);
	return ok;
}

/*
 * The projection, the camera, its target in t, and the light of both
 * sides, isometric where iso says so, the camera on its target at the
 * near plane of 1 and the factors of 2^11 where edge says so, where
 * points of a large body project to the words' ends.
 */
static void
view(S32 *t, int iso, int edge)
{
	S32 v[7], xc, yc, clip, fx, fy;
	int k;

	xc = Width/2 + rndin(-80, 80);
	yc = Height/2 + rndin(-60, 60);
	x87reset();
	if (iso) {
		asm_SetIsoProjection(xc, yc);
		SetIsoProjection(xc, yc);
	} else {
		if (rnd()%16 == 0)
			clip = rndin(-4, 4);
		else
			clip = rndin(1, 1024);
		if (rnd()%8 == 0)
			fx = rndin(0, 2048);
		else
			fx = rndin(100, 600);
		if (rnd()%8 == 0)
			fy = rndin(0, 2048);
		else
			fy = rndin(100, 600);
		if (edge) {
			clip = 1;
			fx = 2048;
			fy = 2048;
		}
		asm_SetProjection(xc, yc, clip, fx, fy);
		x87reset();
		SetProjection(xc, yc, clip, fx, fy);
	}
	for (k = 0; k < 3; k++)
		if (rnd()%8 == 0)
			v[k] = (S32)rnd();
		else
			v[k] = rndin(-(1<<15), 1<<15);
	for (k = 3; k < 6; k++)
		v[k] = rndangle();
	if (rnd()%8 == 0)
		v[6] = rndin(0, 600);
	else
		v[6] = rndin(1000, 20000);
	if (edge)
		v[6] = rndin(0, 50);
	t[0] = v[0];
	t[1] = v[1];
	t[2] = v[2];
	asm_SetFollowCamera(v[0], v[1], v[2], v[3], v[4], v[5], v[6]);
	x87reset();
	SetFollowCamera(v[0], v[1], v[2], v[3], v[4], v[5], v[6]);
	for (k = 0; k < 3; k++)
		v[k] = rndangle();
	asm_SetLightVector(v[0], v[1], v[2]);
	x87reset();
	SetLightVector(v[0], v[1], v[2]);
	if (rnd()%4 == 0) {
		v[0] = rndin(0, 16384);
		a3dset("LightNormalUnit", &v[0], sizeof v[0]);
	}
}

/*
 * The projection in perspective of both sides about the screen's
 * centre, its near plane at 1 and its factors f, the camera at 0
 * looking along Z, its matrix the identity, and a random light: the
 * points of a wide body at a depth of 1000 project to the words' ends
 * under factors of 2^11, and a far body's spheres take radii whose
 * products by factors past 2^16 leave the longs.
 */
static void
viewwide(S32 f)
{
	S32 a, b, g;

	x87reset();
	asm_SetProjection(Width/2, Height/2, 1, f, f);
	x87reset();
	SetProjection(Width/2, Height/2, 1, f, f);
	asm_SetPosCamera(0, 0, 0);
	x87reset();
	SetPosCamera(0, 0, 0);
	asm_SetAngleCamera(0, 0, 0);
	x87reset();
	SetAngleCamera(0, 0, 0);
	a = rndangle();
	b = rndangle();
	g = rndangle();
	asm_SetLightVector(a, b, g);
	x87reset();
	SetLightVector(a, b, g);
}

/*
 * The screen, the fillers and their mode, the clip window, the Z
 * buffer's factor, the CLUTs and the fog of both sides, the Z buffer at
 * its farthest or random, the screen random. A body with lines takes a
 * mode without the Z buffer in isometry.
 */
static void
fill(Case *c, int iso, int lines)
{
	S32 x0, x1, y0, y1;
	U32 pitch;

	pitch = Width;
	if (rnd()%4 == 0)
		pitch = (U32)rndin(Width, Maxpitch);
	polyscreen(pitch);
	asm_SetScreenPitch((void*)sym("TabOffLine"));
	SetScreenPitch(TabOffLine);
	c->mode = (S32)(rnd() % 8);
	if (iso && lines)
		c->mode &= 3;
	asm_Switch_Fillers((U32)c->mode);
	Switch_Fillers((U32)c->mode);
	x0 = 0;
	y0 = 0;
	x1 = Width - 1;
	y1 = Height - 1;
	if (rnd()%2 == 0) {
		x0 = rndin(0, Width - 2);
		x1 = rndin(x0 + 1, Width - 1);
		y0 = rndin(0, Height - 2);
		y1 = rndin(y0 + 1, Height - 1);
	}
	polysetraw(&ClipXMin, (U32)x0);
	polysetraw(&ClipXMax, (U32)x1);
	polysetraw(&ClipYMin, (U32)y0);
	polysetraw(&ClipYMax, (U32)y1);
	if (rnd()%4 == 0)
		polysetraw(&Fill_ZBuffer_Factor, rnd());
	else
		polysetraw(&Fill_ZBuffer_Factor, (U32)rndin(0, 0x40000));
	polysetptr(&PtrCLUTGouraud, clut + rnd() % (Nclut/2 - 256));
	polysetptr(&PtrCLUTFog, clut + rnd() % (Nclut - 0x10000));
	polysetraw(&Fill_ScaledFogNear, rnd());
	polysetraw(&Fill_Fog_Factor, rnd() & 0xfffff);
	polysetrnd(Fill_Logical_Palette);
	rndbytes(scr, pitch*Height);
	if (rnd()%2 == 0)
		memset(zbuf, 0xff, 2*pitch*Height);
	else
		rndbytes(zbuf, 2*pitch*Height);
}

/*
 * The module's data of both sides random, as calls before would leave
 * them: TabMat's translation that of InitMatrixTrans's 0 at times, the
 * pointers into their regions, TransFctBody where obj says so.
 */
static void
stale(int trans)
{
	size_t i;
	int k;

	for (i = 0; i < nelem(data); i++)
		if (data[i].kind == Raw)
			setrnd(&data[i]);
	if (rnd()%4 != 0) {
		memset((U8*)TabMat + 24, 0, 24);
		memset((U8*)datum(TabMat)->a + 24, 0, 24);
	}
	setptr(datum(&PtrTextures), 0, Rbody, rnd() % regions[Rbody].nc);
	setptr(datum(&ObjPtrMap), 0, Rtex, 0);
	if (rnd()%2 == 0)
		setptr(datum(&ObjPtrMap), 0, Rtex, (U32)rndin(0, Guard - 1));
	setptr(datum(&lBody), 0, Rbody, rnd() % regions[Rbody].nc);
	setptr(datum(&Off_Sort), 0, Rsort, 4*(rnd() % Npts));
	setptr(datum(&ListGroupAnim), 0, -1, 0);
	setptr(datum(&PtrPoints), 0, Rbody, rnd() % regions[Rbody].nc);
	setptr(datum(&PtrNormales), 0, Rbody, rnd() % regions[Rbody].nc);
	setptr(datum(&PtrNormFaces), 0, Rbody, rnd() % regions[Rbody].nc);
	setptr(datum(&PtrRotPoints), 0, Rrot, 8*(rnd() % Npts));
	setptr(datum(&PtrListLights), 0, Rlights, 2*(rnd() % Nlights));
	setptr(datum(&PtrListLightsFaces), 0, Rlights, 2*(rnd() % Nlights));
	setptr(datum(&PtrGroupes), 0, Rbody, rnd() % regions[Rbody].nc);
	setptr(datum(&Current_Matrix), 0, Rmat, 48*(rnd() % Nmat));
	for (k = 0; k < Nmat; k++)
		setptr(datum(Table_Matrix), k, Rmat, 48*(U32)k);
	setfn(datum(&TransFctBody), trans ? Ctrans : Cnone);
	setfn(datum(&Chooser_RtnI), Cnone);
	setfn(datum(&Chooser_RtnF), Cnone);
	setfn(datum(&Chooser_RtnM), Cnone);
	setfn(datum(&Chooser_RtnMF), Cnone);
}

/*
 * The object of an animated body of ng groups: its place and angles,
 * its body by pointer or by number where trans says so, its texture,
 * and each group's frame after the first, a rotation or a translation.
 */
static void
setobj(T_OBJ_3D *o, U8 *body, U32 ng, int trans, S32 x, S32 y, S32 z)
{
	U32 k, v;
	int i;

	memset(o, 0, sizeof *o);
	o->X = x;
	o->Y = y;
	o->Z = z;
	o->Alpha = rndangle();
	o->Beta = rndangle();
	o->Gamma = rndangle();
	i = (int)(rnd() % Nbody);
	bodies[i] = body;
	bodywords[i] = (uint32_t)(uintptr_t)body;
	if (trans)
		o->Body.Num = i;
	else
		o->Body.Ptr = body;
	switch (rnd() % 4) {
	case 0:
		o->Texture = NULL;
		break;
	case 1:
		o->Texture = (void*)-1;
		break;
	default:
		o->Texture = tex + rnd() % Guard;
		break;
	}
	for (k = 0; k + 1 < ng && k < Nmat; k++) {
		v = rnd();
		o->CurrentFrame[k].Type = (S16)(v%4 == 0 ? TYPE_TRANSLATE : v%16 == 1 ? (S16)(v >> 16) : TYPE_ROTATE);
		if (o->CurrentFrame[k].Type & TYPE_TRANSLATE) {
			o->CurrentFrame[k].Alpha = (S16)rndin(-500, 500);
			o->CurrentFrame[k].Beta = (S16)rndin(-500, 500);
			o->CurrentFrame[k].Gamma = (S16)rndin(-500, 500);
		} else {
			o->CurrentFrame[k].Alpha = (S16)rndangle();
			o->CurrentFrame[k].Beta = (S16)rndangle();
			o->CurrentFrame[k].Gamma = (S16)rndangle();
		}
	}
}

/*
 * A case of the body b of n bytes on both sides: the view, the fillers,
 * the module's data, a place near the camera's target, the routine at
 * random, ObjectDisplay for an animated body, then weighed and run, a
 * wide or far body by BodyDisplay or BodyDisplay_AlphaBeta still
 * before viewwide's camera. Whether it agreed, -1 where it did not run.
 */
static int
objcase(U8 *b, U32 n, T_OBJ_3D *obj, int k, int game, int kind)
{
	char what[160];
	Case c;
	int iso, edge, trans, lines;
	U32 ng;

	memset(&c, 0, sizeof c);
	c.body = b;
	c.n = n;
	c.obj = obj;
	fpucw = cws[k % nelem(cws)];
	iso = kind == Plain && rnd()%4 == 0;
	edge = rnd()%16 == 0;
	lines = get32(b + 72) != 0;
	if (kind == Wide)
		viewwide(2048);
	else if (kind == Far)
		viewwide(rndin(1<<17, 1<<20));
	else
		view(c.t, iso, edge);
	fill(&c, iso, lines);
	regions[Rbody].img = (uintptr_t)b;
	regions[Rbody].c = b;
	regions[Rbody].n = regions[Rbody].nc = n;
	regions[Rframes].img = (uintptr_t)obj->CurrentFrame - sizeof (T_GROUP_INFO);
	regions[Rframes].c = (U8*)obj->CurrentFrame - sizeof (T_GROUP_INFO);
	regions[Rframes].n = regions[Rframes].nc = (Nmat + 1)*sizeof (T_GROUP_INFO);
	trans = rnd()%2 == 0;
	stale(trans);
	c.x = (S32)((U32)c.t[0] + (U32)rndin(-600, 600));
	c.y = (S32)((U32)c.t[1] + (U32)rndin(-600, 600));
	c.z = (S32)((U32)c.t[2] + (U32)rndin(-600, 600));
	if (rnd()%8 == 0) {
		c.x = (S32)rnd();
		c.z = rndin(-(1<<20), 1<<20);
	}
	c.a = rndangle();
	c.b = rndangle();
	c.g = rndangle();
	ng = get32(b + 32);
	if ((get32(b) & MASK_OBJECT_ANIMATED) && rnd()%4 != 0)
		c.which = 2;
	else
		c.which = (int)(rnd() % 2);
	if (kind != Plain) {
		c.x = 0;
		c.y = 0;
		c.z = 0;
		c.a = 0;
		c.b = 0;
		c.g = 0;
		c.which = (int)(rnd() % 2);
	}
	if (c.which == 2)
		setobj(obj, b, ng, trans, c.x, c.y, c.z);
	if (!weighcase(&c))
		return -1;
	snprintf(what, sizeof what, "%s of %s %d, mode %d, %s, control word %#x", names[c.which],
		game ? "BODY.HQR's body" : "random body", k, c.mode, iso ? "isometry" : "perspective", fpucw);
	return runcase(&c, what);
}

/* A CPU of both sides, the pointers Chooser sets back to their start. */
static void
cpustart(const Cpu *cpu)
{
	setcpu(cpu);
	a3dback();
	setfn(datum(&TestVisible), Cinit);
}

/*
 * The body of a case and its object, static, the body near aff_obj.c's
 * lists: RotTransListI takes the distance from its points to them in 32
 * bits.
 */
static U8	body[Maxbody];
static T_OBJ_3D	obj;

static void
affobj(void)
{
	U32 n;
	int k, r, ran, kind, anim;

	objstart();
	rndbytes(tex, Ntex);
	rndbytes(clut, Nclut);
	ran = 0;
	for (k = 0; k < Ncases; k++) {
		if (k%Block == 0)
			cpustart(&cpus[k/Block % nelem(cpus)]);
		memset(body, 0, Maxbody);
		kind = Plain;
		if (rnd()%8 == 0)
			kind = Wide + (int)(rnd() % 2);
		anim = rnd()%4 != 0;
		n = rndbody(body, anim, kind);
		r = objcase(body, n, &obj, k, 0, kind);
		if (r == 0)
			break;
		ran += r > 0;
	}
	if (k == Ncases && ran < Ncases/2)
		fail("affobj: %d cases of %d ran", ran, Ncases);
	objend();
}

static void
affgame(void)
{
	U8 *b;
	U32 n;
	int k, i, r, nb, ran;

	nb = hqrentries("BODY.HQR");
	if (nb <= 0) {
		fail("BODY.HQR: unreadable");
		return;
	}
	objstart();
	rndbytes(tex, Ntex);
	rndbytes(clut, Nclut);
	ran = 0;
	r = 1;
	for (k = 0; k < nb && r != 0; k++) {
		b = hqr("BODY.HQR", k, &n);
		if (b == NULL)
			continue;
		if (n < Hdr || n > Maxbody) {
			free(b);
			continue;
		}
		memcpy(body, b, n);
		free(b);
		cpustart(&cpus[k % nelem(cpus)]);
		for (i = 0; i < 2 && r != 0; i++) {
			r = objcase(body, n, &obj, k, 1, Plain);
			ran += r > 0;
		}
	}
	if (r != 0 && ran < nb)
		fail("affgame: %d cases of %d ran", ran, 2*nb);
	objend();
}

Test aobjtests[] = {
	{ "affobj", affobj, NULL },
	{ "affgame", affgame, "BODY.HQR" },
};
int naobjtests = nelem(aobjtests);
