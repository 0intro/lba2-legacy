#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifndef REPLAY
#include <sys/mman.h>
#endif
#include <system/adeline.h>
#include <3d/sqrroot.h>
#include <3d/sintab.h>
#include <3d/sintabf.h>
#include <3d/tantab.h>
#include <3d/datamat.h>
#include <3d/mulmat.h>
#include <3d/copymat.h>
#include <3d/camera.h>
#include <3d/imattra.h>
#include <3d/imatstd.h>
#include <3d/imat3ds.h>
#include <3d/imat.h>
#include <3d/lrot3d.h>
#include <3d/rot3d.h>
#include <3d/lirot3d.h>
#include <3d/irot3d.h>
#include <3d/lrot2d.h>
#include <3d/rot2d.h>
#include <3d/distance.h>
#include <3d/getang2d.h>
#include <3d/getang3d.h>
#include <3d/rotmat.h>
#include <3d/rotvect.h>
#include <3d/light.h>
#include <3d/lproj.h>
#include <svga/screenxy.h>
#include <3d/proj.h>
#include <3d/rotlist.h>
#include <3d/rotralis.h>
#include "abi.h"
#include "asmoracle.h"
#include "thunks.h"

/*
 * The tests of lib386/3d's assembly:
 *
 *	tables	SinTab, SinTabF and TanTab byte for byte, and CosTab and
 *		CosTabF where the image has them
 *	mulmat	MulMatrixI, F and M on random matrices of their forms, the
 *		destination apart or one of the sources, F under each control
 *		word of cws, MulMatrix through Chooser for each CPU of cpus,
 *		and M from MMX's state, every register random
 *	copymat	CopyMatrixI, F and M on random matrices, F's with doubles
 *		of every kind, the destination apart or the source, and
 *		CopyMatrix through Chooser for each CPU
 *	imattra	InitMatrixTransI, F and M on random matrices and numbers, F
 *		under each control word, the matrices after the case's
 *		compared, and InitMatrixTrans through Chooser for each CPU, M
 *		allowed the EAX, EBX and ECX it changes
 *	imatstd	InitMatrixStdI, F and M on random matrices and angles, F
 *		under each control word, the library's variables and the
 *		matrices after the case's compared, and InitMatrixStd through
 *		Chooser for each CPU
 *	imat3ds	InitMatrix3DSI, F and M the same, F given ESI as EDI, and M
 *		beta's sine where it reads it, at SinTab plus 1<<30
 *	imat	for each CPU, InitMatrix from its start and through the form
 *		it takes, Matrix3DS and MatrixStd, and InitMatrixInit3DS
 *	lrot3d	LongRotatePointI, F and M on random matrices, any or the
 *		game's, and points, F under each control word, X0, Y0, Z0 and
 *		the other variables compared, and LongRotatePoint through
 *		Chooser for each CPU
 *	rot3d	RotatePointI, F and M the same, and RotatePoint and
 *		RotatePointNoMMX through Chooser for each CPU
 *	lirot3d	LongInverseRotatePointI, F and M the same
 *	irot3d	InverseRotatePointI, F and M the same
 *	lrot2d	LongRotateI, F and M on random points and angles, any and
 *		about the quarters, F under each control word, the variables
 *		compared, and LongRotate through Chooser for each CPU
 *	rot2d	RotateI, F and M the same, and Rotate
 *	distance
 *		Distance2D and Distance3D on random points
 *	getang2d
 *		GetAngleVector2D on the vectors of every side from -256 to
 *		256 (with -x, 2048), at the longs' edges, and on random ones,
 *		about the diagonals among them
 *	getang3d
 *		GetAngleVector3D on random vectors, X0 and Y0 compared, the
 *		EDI it changes allowed
 *	rotmat	RotateMatrixI and RotateMatrixU on random matrices and
 *		angles, the destination the source or MatrixLib1, U on each
 *		CPU, and RotateMatrix through Chooser for each CPU
 *	rotvect	RotateVector on random lengths and angles on each CPU
 *	light	the library's data as it starts, and SetPosLight,
 *		SetTargetLight, SetLightVector and RecomputeLight on random
 *		points and angles and state, on each CPU
 *	camera	InitCamera, SetTargetCamera, SetAngleCamera, SetPosCamera and
 *		SetFollowCamera the same, in 3D, in isometry and with
 *		another TypeProj
 *	lproj3d	LongProjectPoint3DI and F on random points and states, the
 *		game's and any, F under each control word, I kept from the
 *		assembly where its idiv faults, LongProjectPoint3D and
 *		LongProjectPoint through Chooser for each CPU, and both forms
 *		at the edges of idiv's quotients
 *	lprojiso
 *		LongProjectPointIso and LongWorldRotateProjectPointIso on
 *		random points and states
 *	lrpro3d	LongRotateProjectPoint3DI, F and M and their forms by
 *		MatriceWorld on random matrices, points and states, F under
 *		each control word, I and M kept from the assembly where its
 *		idiv faults, their pointers and LongWorldRotateProjectPoint
 *		through Chooser for each CPU, and I and M on points turned to
 *		the edges of idiv's quotients
 *	lrprois	LongRotateProjectPointIsoI, F and M the same
 *	lrpro	LongRotateProjectPoint from its start, in 3D and in
 *		isometry, for each CPU
 *	prli3d	ProjectList3DI, F and MF on random lists of 0 to 40 points,
 *		states and origins, the game's and any, and of a point at the
 *		edges of idiv's quotients, F and MF under each control word,
 *		MF at times from MMX's state, I kept from the assembly where
 *		its idiv faults, the lists and the guards about them compared,
 *		and ProjectList3D and ProjectList through Chooser for each CPU
 *	lprli3d	LongProjectList3DI, F and MF the same on lists of longs
 *	prliiso	ProjectListIso and LongProjectListIso on random lists
 *	proj	SetProjection and SetIsoProjection on random centres, planes
 *		and factors, on each CPU and a 386, under each control word,
 *		at times from MMX's state on MMX's, the pointers they set
 *		compared
 *	litlist	LightListI, F and M on random lists of 0 to 40 normals,
 *		matrices and lights, the game's and any, F under each control
 *		word, and LightList through Chooser for each CPU
 *	rotrali	RotateListI and RotTransListI, F and M on random matrices and
 *		lists of 1 to 40 points, M of none too, the destination apart,
 *		before the source or the source, the code the integers' forms
 *		patch compared, and RotTransList through Chooser for each CPU
 *	sqr	Sqr on every number below 2^24, the squares and powers of two
 *		and the numbers about them, and as many random ones (with -x,
 *		on every 32-bit number), and QSqr on as many 64-bit numbers
 *		picked the same ways, each high half from 0 to 3 among them
 */

static int
sqrone(U32 x)
{
	U32 a, c;

	a = asm_Sqr(x);
	c = Sqr(x);
	if (!same(&a, &c, sizeof c)) {
		fail("Sqr(%#x) = %#x, want %#x", x, c, a);
		return 0;
	}
	return 1;
}

static int
qsqrone(U32 lo, U32 hi)
{
	U32 a, c;

	a = asm_QSqr(lo, hi);
	c = QSqr(lo, hi);
	if (!same(&a, &c, sizeof c)) {
		fail("QSqr(%#x, %#x) = %#x, want %#x", lo, hi, c, a);
		return 0;
	}
	return 1;
}

/* the numbers about i*i and 2^i */
static void
edges(int (*one)(U32))
{
	uint64_t s;
	U32 i;
	int d;

	for (i = 0; i < 65536; i++) {
		s = (uint64_t)i * i;
		for (d = -2; d <= 2; d++)
			one((U32)(s + d));
	}
	for (i = 0; i < 32; i++)
		for (d = -2; d <= 2; d++)
			one((1u << i) + d);
}

static void
sqr(void)
{
	uint64_t x, s;
	U32 i, lo, hi;
	int d, n;

	if (exhaustive) {
		x = 0;
		do
			sqrone((U32)x);
		while (++x != (uint64_t)1 << 32);
	} else {
		for (i = 0; i < 1u<<24; i++)
			sqrone(i);
		edges(sqrone);
		for (n = 0; n < 1<<24; n++)
			sqrone(rnd());
	}
	for (hi = 0; hi < 4; hi++)
		for (n = 0; n < 1<<20; n++)
			qsqrone(rnd(), hi);
	for (i = 0; i < 1u<<16; i++) {
		s = (uint64_t)i << 16 | i;
		s *= s;
		for (d = -2; d <= 2; d++) {
			x = s + d;
			qsqrone((U32)x, (U32)(x >> 32));
		}
	}
	for (i = 0; i < 64; i++)
		for (d = -2; d <= 2; d++) {
			x = ((uint64_t)1 << i) + d;
			qsqrone((U32)x, (U32)(x >> 32));
		}
	qsqrone(0xffffffff, 0xffffffff);
	for (n = 0; n < 1<<22; n++) {
		lo = rnd();
		hi = rnd();
		qsqrone(lo, hi);
	}
}

/* whether n bytes of ours at c are the image's at its symbol name */
static void
table(char *name, const void *c, size_t n)
{
	if (!same((void*)sym(name), c, n))
		fail("%s differs from the image's", name);
}

static void
tables(void)
{
	table("SinTab", SinTab, 5120*sizeof SinTab[0]);
	table("SinTabF", SinTabF, 5121*sizeof SinTabF[0]);
	table("TanTab", TanTab, 513*sizeof TanTab[0]);
	if (replaying)
		return;
	if (sym("CosTab") != sym("SinTab") + 1024*sizeof SinTab[0])
		fail("CosTab is not SinTab's 1024th word in the image");
	if (sym("CosTabF") != sym("SinTabF") + 1024*sizeof SinTabF[0])
		fail("CosTabF is not SinTabF's 1024th float in the image");
}

/* the 387's control words the game runs with, and some it might */
static const uint16_t cws[] = { 0x037f, 0x027f, 0x0f7f, 0x007f, 0x077f, 0x0b7f };

/* a CPU as cpu.asm finds it: signature, feature flags */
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

/* n random bytes */
static void
rndbytes(void *p, size_t n)
{
	uint8_t *b;

	for (b = p; n-- > 0; b++)
		*b = (uint8_t)rnd();
}

/* litlist.c's LightList and its forms, declared as aff_obj.asm calls them */
typedef void	Func_LightList(TYPE_MAT*, S16*, TYPE_VT16*, S32);
extern Func_LightList	*LightList;
Func_LightList	LightListI, LightListF, LightListM;

/*
 * The pointers the assembly sets at their first call to the form that
 * suits the CPU, the image's by name and ours by address, with the
 * values both start from, taken by ptrinit before any test calls
 * through them. A test that calls through one sets it back after.
 */
typedef struct Ptr Ptr;

struct Ptr
{
	char	*name;
	void	*ours;
};

static const Ptr ptrs[] = {
	{ "MulMatrix", &MulMatrix },
	{ "CopyMatrix", &CopyMatrix },
	{ "InitMatrixTrans", &InitMatrixTrans },
	{ "InitMatrixStd", &InitMatrixStd },
	{ "InitMatrix3DS", &InitMatrix3DS },
	{ "InitMatrix", &InitMatrix },
	{ "LongRotatePoint", &LongRotatePoint },
	{ "RotatePoint", &RotatePoint },
	{ "RotatePointNoMMX", &RotatePointNoMMX },
	{ "LongInverseRotatePoint", &LongInverseRotatePoint },
	{ "InverseRotatePoint", &InverseRotatePoint },
	{ "LongRotate", &LongRotate },
	{ "Rotate", &Rotate },
	{ "RotateMatrix", &RotateMatrix },
	{ "LongProjectPoint", &LongProjectPoint },
	{ "LongProjectPoint3D", &LongProjectPoint3D },
	{ "LongRotateProjectPoint", &LongRotateProjectPoint },
	{ "LongRotateProjectPoint3D", &LongRotateProjectPoint3D },
	{ "LongRotateProjectPointIso", &LongRotateProjectPointIso },
	{ "LongWorldRotateProjectPoint", &LongWorldRotateProjectPoint },
	{ "LongWorldRotateProjectPoint3D", &LongWorldRotateProjectPoint3D },
	{ "ProjectList", &ProjectList },
	{ "ProjectList3D", &ProjectList3D },
	{ "LongProjectList", &LongProjectList },
	{ "LongProjectList3D", &LongProjectList3D },
	{ "LightList", &LightList },
	{ "RotTransList", &RotTransList },
};

static uint32_t	ptrasm0[nelem(ptrs)];
static uint8_t	ptrours0[nelem(ptrs)][sizeof (VOID_FUNC*)];

static void
ptrinit(void)
{
	static int done;
	size_t i;

	if (done)
		return;
	done = 1;
	for (i = 0; i < nelem(ptrs); i++) {
		ptrasm0[i] = *(uint32_t*)sym(ptrs[i].name);
		memcpy(ptrours0[i], ptrs[i].ours, sizeof ptrours0[i]);
	}
}

static const Ptr*
ptr(char *name)
{
	size_t i;

	for (i = 0; i < nelem(ptrs); i++)
		if (strcmp(ptrs[i].name, name) == 0)
			return &ptrs[i];
	fail("no pointer %s in ptrs", name);
	return &ptrs[0];
}

/* The pointer name set back on both sides to what it started from. */
static void
ptrreset(char *name)
{
	const Ptr *p;

	ptrinit();
	p = ptr(name);
	*(uint32_t*)sym(name) = ptrasm0[p - ptrs];
	memcpy(p->ours, ptrours0[p - ptrs], sizeof ptrours0[0]);
}

/*
 * Whether the pointer name holds the same form of n in the image and in
 * ours: the image's named by forms, ours in cforms, an array of pointers
 * of the type of name's. The forms' indices go through same.
 */
static int
chose(char *name, char **forms, const void *cforms, int n, const Cpu *cpu)
{
	uintptr_t a;
	int theirs, ours;

	a = *(uint32_t*)sym(name);
	for (theirs = 0; theirs < n; theirs++)
		if (a == sym(forms[theirs]))
			break;
	for (ours = 0; ours < n; ours++)
		if (memcmp(ptr(name)->ours, (const uint8_t*)cforms + ours*sizeof (VOID_FUNC*), sizeof (VOID_FUNC*)) == 0)
			break;
	if (!same(&theirs, &ours, sizeof ours)) {
		fail("%s on %s: ours is %s, the image's %s", name, cpu->name,
			ours < n ? forms[ours] : "none", theirs < n ? forms[theirs] : "none");
		return 0;
	}
	return 1;
}

/*
 * The library's variables, the image's by name and ours by address:
 * varsrnd gives both the same random bytes and varssame compares them.
 * varsinit takes both as they start, before any test changes them, and
 * varsback puts them back, as a test does after.
 */
typedef struct Var Var;

/* light.c's FactorLight and camera.c's MMX_DEMI and MMX_DEMI2, declared here */
extern float	FactorLight;
extern S32	MMX_DEMI[2];
extern S32	MMX_DEMI2[2];

struct Var
{
	char	*name;
	void	*ours;
	size_t	n;
};

static const Var vars[] = {
	{ "Xp", &Xp, 4 },
	{ "Yp", &Yp, 4 },
	{ "XCentre", &XCentre, 4 },
	{ "YCentre", &YCentre, 4 },
	{ "X0", &X0, 4 },
	{ "Y0", &Y0, 4 },
	{ "Z0", &Z0, 4 },
	{ "NearClip", &NearClip, 4 },
	{ "LFactorX", &LFactorX, 4 },
	{ "LFactorY", &LFactorY, 4 },
	{ "FRatioX", &FRatioX, 4 },
	{ "FRatioY", &FRatioY, 4 },
	{ "CameraXr", &CameraXr, 4 },
	{ "CameraYr", &CameraYr, 4 },
	{ "CameraZr", &CameraZr, 4 },
	{ "TypeProj", &TypeProj, 4 },
	{ "CameraX", &CameraX, 4 },
	{ "CameraY", &CameraY, 4 },
	{ "CameraZ", &CameraZ, 4 },
	{ "CameraZrClip", &CameraZrClip, 4 },
	{ "CameraAlpha", &CameraAlpha, 4 },
	{ "CameraBeta", &CameraBeta, 4 },
	{ "CameraGamma", &CameraGamma, 4 },
	{ "MatriceWorld", &MatriceWorld, sizeof MatriceWorld },
	{ "MatrixLib1", &MatrixLib1, sizeof MatrixLib1 },
	{ "MatrixLib2", &MatrixLib2, sizeof MatrixLib2 },
	{ "MatriceRot", &MatriceRot, sizeof MatriceRot },
	{ "AlphaLight", &AlphaLight, 4 },
	{ "BetaLight", &BetaLight, 4 },
	{ "CameraXLight", &CameraXLight, 4 },
	{ "CameraYLight", &CameraYLight, 4 },
	{ "CameraZLight", &CameraZLight, 4 },
	{ "NormalXLight", &NormalXLight, 4 },
	{ "NormalYLight", &NormalYLight, 4 },
	{ "NormalZLight", &NormalZLight, 4 },
	{ "FactorLight", &FactorLight, 4 },
	{ "PosXLight", &PosXLight, 4 },
	{ "PosYLight", &PosYLight, 4 },
	{ "PosZLight", &PosZLight, 4 },
	{ "TargetXLight", &TargetXLight, 4 },
	{ "TargetYLight", &TargetYLight, 4 },
	{ "TargetZLight", &TargetZLight, 4 },
	{ "LightNormalUnit", &LightNormalUnit, 4 },
	{ "MMX_DEMI", MMX_DEMI, sizeof MMX_DEMI },
	{ "MMX_DEMI2", MMX_DEMI2, sizeof MMX_DEMI2 },
	{ "ScreenXMin", &ScreenXMin, 4 },
	{ "ScreenYMin", &ScreenYMin, 4 },
	{ "ScreenXMax", &ScreenXMax, 4 },
	{ "ScreenYMax", &ScreenYMax, 4 },
};

static uint8_t	*varsasm[nelem(vars)];	/* the image's, by vars's names */
static uint8_t	vars0[2][1024];	/* ours and the image's, as they started */

static void
varsinit(void)
{
	static int done;
	size_t i, o;

	if (done)
		return;
	done = 1;
	for (i = 0, o = 0; i < nelem(vars); o += vars[i++].n) {
		varsasm[i] = (uint8_t*)sym(vars[i].name);
		if (o + vars[i].n > sizeof vars0[0]) {
			fail("vars0 holds too few bytes for %s", vars[i].name);
			exit(2);
		}
		memcpy(vars0[0] + o, vars[i].ours, vars[i].n);
		memcpy(vars0[1] + o, varsasm[i], vars[i].n);
	}
}

static void
varsback(void)
{
	size_t i, o;

	for (i = 0, o = 0; i < nelem(vars); o += vars[i++].n) {
		memcpy(vars[i].ours, vars0[0] + o, vars[i].n);
		memcpy(varsasm[i], vars0[1] + o, vars[i].n);
	}
}

static void
varsrnd(void)
{
	size_t i;

	varsinit();
	for (i = 0; i < nelem(vars); i++) {
		rndbytes(vars[i].ours, vars[i].n);
		memcpy(varsasm[i], vars[i].ours, vars[i].n);
	}
}

/* The index in vars of the variable name. */
static size_t
varindex(char *name)
{
	size_t i;

	varsinit();
	for (i = 0; i < nelem(vars); i++)
		if (strcmp(vars[i].name, name) == 0)
			return i;
	fail("no variable %s in vars", name);
	exit(2);
}

/* The variable name set to the n bytes at v on both sides. */
static void
varset(char *name, const void *v, size_t n)
{
	size_t i;

	i = varindex(name);
	if (vars[i].n != n) {
		fail("variable %s holds %zu bytes, not %zu", name, vars[i].n, n);
		exit(2);
	}
	memcpy(vars[i].ours, v, n);
	memcpy(varsasm[i], v, n);
}

/* Whether each variable is the same on both sides, a failure reported for each one apart. */
static int
varssame(char *what)
{
	const uint8_t *a, *c;
	size_t i, j;
	int ok;

	varsinit();
	ok = 1;
	for (i = 0; i < nelem(vars); i++) {
		a = varsasm[i];
		c = vars[i].ours;
		if (same(a, c, vars[i].n))
			continue;
		for (j = 0; j < vars[i].n && a[j] == c[j]; j++)
			;
		fail("%s: %s apart from byte %zu", what, vars[i].name, j);
		ok = 0;
	}
	return ok;
}

/*
 * A random number: any, or in the game's range of coordinates, or a
 * small one, or at an edge of the words, the floats' precision and the
 * longs.
 */
static S32
rndval(void)
{
	static const U32 edges[] = {
		0, 1, 0xffffffff, 0x7fff, 0x8000, 0xffff, 0x10000, 0xffff8000, 0xffff7fff,
		0x7fffffff, 0x80000000, 0x80000001, 1<<24, (1<<24) + 1, 0xff000000, 0xfeffffff,
		0x1fff, 0x2000, 0x2001, 0x3fff, 0x4000, 0x4001, 4095, 4096, 0xffffc000,
	};
	U32 v;

	switch (rnd() % 5) {
	case 0:
		return (S32)rnd();
	case 1:
		return rndin(-32768, 32767);
	case 2:
		return rndin(-1024, 1024);
	case 3:
		v = edges[rnd() % nelem(edges)];
		return (S32)(v + rndin(-1, 1));
	default:
		return rndin(-(1<<20), 1<<20);
	}
}

/*
 * The bits of a random float: any, or one of the game's magnitudes. They
 * stay in an integer: a float holding a signaling NaN can pass through
 * the 387, which quiets it, as one compiler and not another has it do.
 */
static uint32_t
rndfloat(void)
{
	int32_t i;
	float f;
	uint32_t u;

	if (rnd() % 4 == 0)
		return rnd();
	i = (int32_t)rnd();
	f = (float)i / (float)(1 << (rnd() % 31));
	memcpy(&u, &f, sizeof u);
	return u;
}

/* a random matrix in a form: 0 integers, 1 floats, 2 words */
static void
rndmat(TYPE_MAT *m, int form)
{
	uint32_t u;
	int i;

	rndbytes(m, sizeof *m);
	if (form != 1)
		return;
	for (i = 0; i < 12; i++) {
		u = rndfloat();
		memcpy((uint8_t*)m + 4*i, &u, sizeof u);
	}
}

/* the longs where n bytes at a and c differ */
static void
matdiff(const void *a, const void *c, size_t n)
{
	const uint32_t *x, *y;
	float f, g;
	size_t i;

	x = a;
	y = c;
	for (i = 0; i < n/4; i++) {
		if (x[i] == y[i])
			continue;
		memcpy(&f, &y[i], 4);
		memcpy(&g, &x[i], 4);
		fprintf(stderr, "\tlong %zu: %08x (%g), want %08x (%g)\n", i, y[i], (double)f, x[i], (double)g);
	}
}

/* The n matrices a case started from, their longs in hexadecimal. */
static void
matdump(const TYPE_MAT *m, int n)
{
	uint32_t v;
	int k, j;

	for (k = 0; k < n; k++) {
		fprintf(stderr, "\tfrom matrix %d:", k);
		for (j = 0; j < 12; j++) {
			memcpy(&v, (const uint8_t*)&m[k] + 4*j, 4);
			fprintf(stderr, " %08x", v);
		}
		fprintf(stderr, "\n");
	}
}

typedef void Mul(const void*, const void*, const void*);

static void
mulmat(void)
{
	static Mul *asmmul[] = { asm_MulMatrixI, asm_MulMatrixF, asm_MulMatrixM };
	static Func_MulMatrix *cmul[] = { MulMatrixI, MulMatrixF, MulMatrixM };
	static char *names[] = { "MulMatrixI", "MulMatrixF", "MulMatrixM" };
	TYPE_MAT a[3], c[3], orig[3];
	Func_MulMatrix *init;
	uint32_t ainit;
	uintptr_t chose;
	int form, n, alias, d, s1, s2, k, failed, theirs, ours;
	size_t j;

	failed = 0;
	for (form = 0; form < 3; form++) {
		for (n = 0; n < 200000 && !failed; n++) {
			alias = n % 4;
			for (k = 0; k < 3; k++)
				rndmat(&a[k], form);
			memcpy(c, a, sizeof c);
			memcpy(orig, a, sizeof orig);
			d = 0;
			s1 = alias == 1 ? 0 : 1;
			s2 = alias == 2 ? 0 : alias == 3 ? s1 : 2;
			fpucw = cws[n % nelem(cws)];
			x87reset();
			asmmul[form](&a[d], &a[s1], &a[s2]);
			cmul[form]((S32*)&c[d], (S32*)&c[s1], (S32*)&c[s2]);
			if (!same(a, c, sizeof a)) {
				fail("%s: matrices apart, alias %d, control word %#x", names[form], alias, fpucw);
				matdiff(a, c, sizeof a);
				matdump(orig, 3);
				failed = 1;
			}
			if (!fpusame(names[form]))
				failed = 1;
		}
	}
	fpucw = 0x037f;
	ainit = *(uint32_t*)sym("MulMatrix");
	init = MulMatrix;
	for (j = 0; j < nelem(cpus); j++) {
		setcpu(&cpus[j]);
		*(uint32_t*)sym("MulMatrix") = ainit;
		MulMatrix = init;
		for (k = 0; k < 3; k++)
			rndmat(&a[k], 2);
		memcpy(c, a, sizeof c);
		x87reset();
		asmp_MulMatrix(&a[0], &a[1], &a[2]);
		MulMatrix((S32*)&c[0], (S32*)&c[1], (S32*)&c[2]);
		chose = *(uint32_t*)sym("MulMatrix");
		for (theirs = 0; theirs < 3; theirs++)
			if (chose == sym(names[theirs]))
				break;
		for (ours = 0; ours < 3; ours++)
			if (MulMatrix == cmul[ours])
				break;
		if (!same(&theirs, &ours, sizeof ours))
			fail("MulMatrix on %s: ours is %s, the image's %s", cpus[j].name,
				ours < 3 ? names[ours] : "none", theirs < 3 ? names[theirs] : "none");
		else if (!same(a, c, sizeof a))
			fail("MulMatrix on %s: matrices apart", cpus[j].name);
		fpusame("MulMatrix");
	}
	*(uint32_t*)sym("MulMatrix") = ainit;
	MulMatrix = init;
	for (n = 0; n < 20000 && !failed; n++) {
		alias = n % 4;
		for (k = 0; k < 3; k++)
			rndmat(&a[k], 2);
		memcpy(c, a, sizeof c);
		s1 = alias == 1 ? 0 : 1;
		s2 = alias == 2 ? 0 : alias == 3 ? s1 : 2;
		rndbytes(fpuregs, sizeof fpuregs);
		fpummx = 1;
		x87reset();
		asmmul[2](&a[0], &a[s1], &a[s2]);
		cmul[2]((S32*)&c[0], (S32*)&c[s1], (S32*)&c[s2]);
		fpummx = 0;
		if (!same(a, c, sizeof a)) {
			fail("MulMatrixM from MMX's state: matrices apart, alias %d", alias);
			failed = 1;
		}
		if (!fpusame("MulMatrixM"))
			failed = 1;
	}
}

typedef void Copy(const void*, const void*);

/* The bits of a double of every kind: zeros, infinities, NaNs quiet and signaling, denormals. */
static void
rnddouble(void *p)
{
	static const uint64_t special[] = {
		0, 0x7ff0000000000000, 0x7ff8000000000000, 0x7ff0000000000001,
		0x7ff4000000000000, 0x7fffffffffffffff, 0x0000000000000001,
		0x000fffffffffffff, 0x0010000000000000, 0x7fefffffffffffff,
	};
	uint64_t v;

	v = special[rnd() % nelem(special)];
	v |= (uint64_t)(rnd() & 1) << 63;
	memcpy(p, &v, sizeof v);
}

static void
copymat(void)
{
	static Copy *asmcopy[] = { asm_CopyMatrixI, asm_CopyMatrixF, asm_CopyMatrixM };
	static Func_CopyFlipMatrix *ccopy[] = { CopyMatrixI, CopyMatrixF, CopyMatrixM };
	static char *names[] = { "CopyMatrixI", "CopyMatrixF", "CopyMatrixM" };
	TYPE_MAT a[3], c[3], orig[3];
	int form, n, k, s, failed;
	size_t j;

	ptrinit();
	failed = 0;
	for (form = 0; form < 3; form++) {
		for (n = 0; n < 100000 && !failed; n++) {
			for (k = 0; k < 3; k++)
				rndmat(&a[k], form);
			if (form == 1)
				for (k = 0; k < 6; k++)
					if (rnd() % 4 == 0)
						rnddouble((uint8_t*)&a[1] + 8*k);
			memcpy(c, a, sizeof c);
			memcpy(orig, a, sizeof orig);
			s = n%2 == 0 ? 1 : 0;
			fpucw = cws[n % nelem(cws)];
			x87reset();
			asmcopy[form](&a[0], &a[s]);
			ccopy[form](&c[0], &c[s]);
			if (!same(a, c, sizeof a)) {
				fail("%s: source %d, control word %#x", names[form], s, fpucw);
				matdiff(a, c, sizeof a);
				matdump(orig, 3);
				failed = 1;
			}
			if (!fpusame(names[form]))
				failed = 1;
		}
	}
	fpucw = 0x037f;
	for (j = 0; j < nelem(cpus); j++) {
		setcpu(&cpus[j]);
		ptrreset("CopyMatrix");
		for (k = 0; k < 3; k++)
			rndmat(&a[k], 2);
		memcpy(c, a, sizeof c);
		x87reset();
		asmp_CopyMatrix(&a[0], &a[1]);
		CopyMatrix(&c[0], &c[1]);
		if (chose("CopyMatrix", names, ccopy, 3, &cpus[j]) && !same(a, c, sizeof a))
			fail("CopyMatrix on %s: matrices apart", cpus[j].name);
		fpusame("CopyMatrix");
	}
	ptrreset("CopyMatrix");
}

typedef void Mat3(const void*, S32, S32, S32);
typedef void CMat3(TYPE_MAT*, S32, S32, S32);

/*
 * A random matrix in a form (rndmat's) of the game's: its rotation in
 * 2.14 from -1 to 1, as floats for the 387's.
 */
static void
rndgame(TYPE_MAT *m, int form)
{
	float f;
	int i;
	S32 v;

	rndmat(m, form);
	for (i = 0; i < 12; i++) {
		if (form == 2 && i == 6)
			break;
		if (form != 2 && i == 9)
			break;
		v = rndin(-16384, 16384);
		switch (form) {
		case 0:
			memcpy((uint8_t*)m + 4*i, &v, 4);
			break;
		case 1:
			f = (float)v / 16384.0f;
			memcpy((uint8_t*)m + 4*i, &f, 4);
			break;
		default:
			((S16*)m)[2*i] = (S16)v;
			((S16*)m)[2*i+1] = (S16)rndin(-16384, 16384);
			break;
		}
	}
}

enum
{
	Nmat = 48,	/* a case's three matrices and those after them, which the routines leave */
};

/*
 * The forms of a routine of a matrix and three numbers, the image's
 * names[k], asmf[k] and ours cf[k], on random matrices of their forms,
 * any or the game's, and numbers from num, the x87 forms under each
 * control word, the library's variables compared, and the matrices
 * after the case's, which hold a pattern. extra, where given, sets more
 * of the state before each case.
 */
static void
mat3forms(char **names, Mat3 **asmf, CMat3 **cf, int nforms, S32 (*num)(void), void (*extra)(void))
{
	TYPE_MAT a[Nmat], c[Nmat], orig[3];
	S32 x, y, z;
	int form, n, k, failed;

	ptrinit();
	varsinit();
	memset(a, 0xa5, sizeof a);
	failed = 0;
	for (form = 0; form < nforms; form++) {
		for (n = 0; n < 50000 && !failed; n++) {
			for (k = 0; k < 3; k++)
				if (n%2 == 0)
					rndmat(&a[k], form);
				else
					rndgame(&a[k], form);
			memcpy(c, a, sizeof c);
			memcpy(orig, a, sizeof orig);
			x = num();
			y = num();
			z = num();
			varsrnd();
			if (extra != NULL)
				extra();
			fpucw = cws[n % nelem(cws)];
			x87reset();
			asmf[form](&a[1], x, y, z);
			cf[form](&c[1], x, y, z);
			if (!same(a, c, sizeof a)) {
				fail("%s(%d, %d, %d): control word %#x", names[form], x, y, z, fpucw);
				matdiff(a, c, sizeof a);
				matdump(orig, 3);
				failed = 1;
			}
			if (!varssame(names[form]) || !fpusame(names[form]))
				failed = 1;
		}
	}
	fpucw = 0x037f;
	varsback();
}

/* The routine through the pointer name, asmp and ours, for each CPU, as mat3forms calls a form. */
static void
mat3ptr(char *name, Mat3 *asmp, char **names, CMat3 **cf, int nforms, S32 (*num)(void), void (*extra)(void))
{
	TYPE_MAT a[3], c[3];
	CMat3 *p;
	S32 x, y, z;
	int k;
	size_t j;

	ptrinit();
	varsinit();
	for (j = 0; j < nelem(cpus); j++) {
		setcpu(&cpus[j]);
		ptrreset(name);
		for (k = 0; k < 3; k++)
			rndmat(&a[k], 0);
		memcpy(c, a, sizeof c);
		x = num();
		y = num();
		z = num();
		varsrnd();
		if (extra != NULL)
			extra();
		x87reset();
		asmp(&a[1], x, y, z);
		memcpy(&p, ptr(name)->ours, sizeof p);
		p(&c[1], x, y, z);
		if (chose(name, names, cf, nforms, &cpus[j]) && !same(a, c, sizeof a))
			fail("%s on %s: matrices apart", name, cpus[j].name);
		varssame(name);
		fpusame(name);
	}
	ptrreset(name);
	varsback();
}

static void
mat3(char *name, Mat3 *asmp, char **names, Mat3 **asmf, CMat3 **cf, int nforms,
	S32 (*num)(void), void (*extra)(void))
{
	mat3forms(names, asmf, cf, nforms, num, extra);
	mat3ptr(name, asmp, names, cf, nforms, num, extra);
}

/*
 * fn called as InitMatrixTrans is, but for EAX, EBX and ECX, which
 * InitMatrixTransM changes where its pragma keeps every register.
 */
static void
calltrans(uintptr_t fn, const void *m, S32 x, S32 y, S32 z)
{
	Regs r, in;

	regsinit(&r);
	r.edi = (uint32_t)(uintptr_t)m;
	r.eax = (uint32_t)x;
	r.ebx = (uint32_t)y;
	r.ecx = (uint32_t)z;
	in = r;
	fpuenter();
	regcall(fn, &r);
	fpuleave();
	regsame("InitMatrixTrans", &r, &in, REDX|RESI|REDI|REBP);
}

static void
asmtransm(const void *m, S32 x, S32 y, S32 z)
{
	static uintptr_t fn;

	if (fn == 0)
		fn = sym("InitMatrixTransM");
	calltrans(fn, m, x, y, z);
}

static void
asmptrans(const void *m, S32 x, S32 y, S32 z)
{
	calltrans(*(uint32_t*)sym("InitMatrixTrans"), m, x, y, z);
}

static void
imattra(void)
{
	static Mat3 *asmf[] = { asm_InitMatrixTransI, asm_InitMatrixTransF, asmtransm };
	static CMat3 *cf[] = { InitMatrixTransI, InitMatrixTransF, InitMatrixTransM };
	static char *names[] = { "InitMatrixTransI", "InitMatrixTransF", "InitMatrixTransM" };

	mat3("InitMatrixTrans", asmptrans, names, asmf, cf, 3, rndval, NULL);
}

static void
imatstd(void)
{
	static Mat3 *asmf[] = { asm_InitMatrixStdI, asm_InitMatrixStdF, asm_InitMatrixStdM };
	static CMat3 *cf[] = { InitMatrixStdI, InitMatrixStdF, InitMatrixStdM };
	static char *names[] = { "InitMatrixStdI", "InitMatrixStdF", "InitMatrixStdM" };

	mat3("InitMatrixStd", asmp_InitMatrixStd, names, asmf, cf, 3, rndval, NULL);
}

#ifndef REPLAY
/*
 * The word InitMatrix3DSM reads as beta's sine, at SinTab plus 1<<30,
 * in a page the oracle maps for it.
 */
static uint16_t*
sin3dsm(void)
{
	static uint16_t *w;
	uintptr_t a;
	void *m;

	if (w != NULL)
		return w;
	a = sym("SinTab") + ((uintptr_t)1 << 30);
	m = mmap((void*)(a & ~(uintptr_t)0xfff), 0x2000, PROT_READ|PROT_WRITE,
		MAP_PRIVATE|MAP_ANONYMOUS|MAP_FIXED_NOREPLACE, -1, 0);
	if (m == MAP_FAILED) {
		fail("cannot map the page InitMatrix3DSM reads");
		exit(2);
	}
	w = (uint16_t*)a;
	return w;
}
#else
static uint16_t*
sin3dsm(void)
{
	static uint16_t w;

	return &w;
}
#endif

/*
 * fn called as InitMatrix3DS is, ESI pointing at the matrix as EDI
 * does, for InitMatrix3DSF, and beta's sine where InitMatrix3DSM reads
 * it, which is what their translations take instead.
 */
static void
call3ds(uintptr_t fn, const void *m, S32 alpha, S32 beta, S32 gamma)
{
	Regs r, in;

	*sin3dsm() = (uint16_t)SinTab[beta & 4095];
	regsinit(&r);
	r.edi = (uint32_t)(uintptr_t)m;
	r.esi = r.edi;
	r.eax = (uint32_t)alpha;
	r.ebx = (uint32_t)beta;
	r.ecx = (uint32_t)gamma;
	in = r;
	fpuenter();
	regcall(fn, &r);
	fpuleave();
	regsame("InitMatrix3DS", &r, &in, REDI|REBP);
}

static void
asm3dsf(const void *m, S32 alpha, S32 beta, S32 gamma)
{
	static uintptr_t fn;

	if (fn == 0)
		fn = sym("InitMatrix3DSF");
	call3ds(fn, m, alpha, beta, gamma);
}

static void
asm3dsm(const void *m, S32 alpha, S32 beta, S32 gamma)
{
	static uintptr_t fn;

	if (fn == 0)
		fn = sym("InitMatrix3DSM");
	call3ds(fn, m, alpha, beta, gamma);
}

static void
asmp3ds(const void *m, S32 alpha, S32 beta, S32 gamma)
{
	call3ds(*(uint32_t*)sym("InitMatrix3DS"), m, alpha, beta, gamma);
}

static void
imat3ds(void)
{
	static Mat3 *asmf[] = { asm_InitMatrix3DSI, asm3dsf, asm3dsm };
	static CMat3 *cf[] = { InitMatrix3DSI, InitMatrix3DSF, InitMatrix3DSM };
	static char *names[] = { "InitMatrix3DSI", "InitMatrix3DSF", "InitMatrix3DSM" };

	mat3("InitMatrix3DS", asmp3ds, names, asmf, cf, 3, rndval, NULL);
}

/* imat.c's InitMatrixInit3DS, and MatrixStd, which imat.h names MatrixSTD */
Func_InitMatrix	InitMatrixInit3DS;
void	MatrixStd(void);

/* Whether the pointer name holds on both sides what it started from, through same. */
static int
atstart(char *name)
{
	const Ptr *p;
	int theirs, ours;

	p = ptr(name);
	theirs = *(uint32_t*)sym(name) == ptrasm0[p - ptrs];
	ours = memcmp(p->ours, ptrours0[p - ptrs], sizeof ptrours0[0]) == 0;
	if (!same(&theirs, &ours, sizeof ours)) {
		fail("%s: ours %s at its start, the image's %s", name, ours ? "is" : "is not", theirs ? "is" : "is not");
		return 0;
	}
	return 1;
}

static void
asmmatrixstd(void)
{
	Regs r;

	regsinit(&r);
	regcall(sym("MatrixStd"), &r);
}

/* One call of the image's routine asmf and of ours cf on a random matrix and angles, compared. */
static void
imatone(char *what, Mat3 *asmf, CMat3 *cf, int form)
{
	TYPE_MAT a[3], c[3];
	S32 x, y, z;
	int k;

	for (k = 0; k < 3; k++)
		rndmat(&a[k], form);
	memcpy(c, a, sizeof c);
	x = rndval();
	y = rndval();
	z = rndval();
	varsrnd();
	x87reset();
	asmf(&a[1], x, y, z);
	cf(&c[1], x, y, z);
	if (!same(a, c, sizeof a))
		fail("%s(%d, %d, %d): matrices apart", what, x, y, z);
	varssame(what);
	fpusame(what);
}

static void
asmpinit(const void *m, S32 x, S32 y, S32 z)
{
	call3ds(*(uint32_t*)sym("InitMatrix"), m, x, y, z);
}

static void
asminit3ds(const void *m, S32 x, S32 y, S32 z)
{
	call3ds(sym("InitMatrixInit3DS"), m, x, y, z);
}

static void
cpinit(TYPE_MAT *m, S32 x, S32 y, S32 z)
{
	InitMatrix(m, x, y, z);
}

/*
 * For each CPU: InitMatrix from its start, which takes InitMatrixStd's
 * form, then that form through it, Matrix3DS and MatrixStd setting it
 * back to its start, and InitMatrixInit3DS, dead in the game, the
 * form InitMatrix3DS takes.
 */
static void
imat(void)
{
	static CMat3 *stdf[] = { InitMatrixStdI, InitMatrixStdF, InitMatrixStdM };
	static CMat3 *dsf[] = { InitMatrix3DSI, InitMatrix3DSF, InitMatrix3DSM };
	static char *stdnames[] = { "InitMatrixStdI", "InitMatrixStdF", "InitMatrixStdM" };
	static char *dsnames[] = { "InitMatrix3DSI", "InitMatrix3DSF", "InitMatrix3DSM" };
	size_t j;

	ptrinit();
	varsinit();
	for (j = 0; j < nelem(cpus); j++) {
		setcpu(&cpus[j]);
		ptrreset("InitMatrix");
		ptrreset("InitMatrixStd");
		ptrreset("InitMatrix3DS");
		imatone("InitMatrix", asmpinit, cpinit, j % 3);
		chose("InitMatrixStd", stdnames, stdf, 3, &cpus[j]);
		chose("InitMatrix", stdnames, stdf, 3, &cpus[j]);
		imatone("InitMatrix", asmpinit, cpinit, j % 3);
		asm_Matrix3DS();
		Matrix3DS();
		atstart("InitMatrix");
		imatone("InitMatrix", asmpinit, cpinit, j % 3);
		chose("InitMatrix", stdnames, stdf, 3, &cpus[j]);
		imatone("InitMatrixInit3DS", asminit3ds, InitMatrixInit3DS, j % 3);
		chose("InitMatrix3DS", dsnames, dsf, 3, &cpus[j]);
		chose("InitMatrix", dsnames, dsf, 3, &cpus[j]);
		asmmatrixstd();
		MatrixStd();
		atstart("InitMatrix");
	}
	ptrreset("InitMatrix");
	ptrreset("InitMatrixStd");
	ptrreset("InitMatrix3DS");
	varsback();
}

static void
lrot3d(void)
{
	static Mat3 *asmf[] = { asm_LongRotatePointI, asm_LongRotatePointF, asm_LongRotatePointM };
	static CMat3 *cf[] = { LongRotatePointI, LongRotatePointF, LongRotatePointM };
	static char *names[] = { "LongRotatePointI", "LongRotatePointF", "LongRotatePointM" };

	mat3("LongRotatePoint", asmp_LongRotatePoint, names, asmf, cf, 3, rndval, NULL);
}

static void
rot3d(void)
{
	static Mat3 *asmf[] = { asm_RotatePointI, asm_LongRotatePointF, asm_RotatePointM };
	static CMat3 *cf[] = { RotatePointI, LongRotatePointF, RotatePointM };
	static char *names[] = { "RotatePointI", "LongRotatePointF", "RotatePointM" };

	mat3("RotatePoint", asmp_RotatePoint, names, asmf, cf, 3, rndval, NULL);
	mat3ptr("RotatePointNoMMX", asmp_RotatePointNoMMX, names, cf, 3, rndval, NULL);
}

static void
lirot3d(void)
{
	static Mat3 *asmf[] = { asm_LongInverseRotatePointI, asm_LongInverseRotatePointF, asm_LongInverseRotatePointM };
	static CMat3 *cf[] = { LongInverseRotatePointI, LongInverseRotatePointF, LongInverseRotatePointM };
	static char *names[] = { "LongInverseRotatePointI", "LongInverseRotatePointF", "LongInverseRotatePointM" };

	mat3("LongInverseRotatePoint", asmp_LongInverseRotatePoint, names, asmf, cf, 3, rndval, NULL);
}

static void
irot3d(void)
{
	static Mat3 *asmf[] = { asm_InverseRotatePointI, asm_LongInverseRotatePointF, asm_InverseRotatePointM };
	static CMat3 *cf[] = { InverseRotatePointI, LongInverseRotatePointF, InverseRotatePointM };
	static char *names[] = { "InverseRotatePointI", "LongInverseRotatePointF", "InverseRotatePointM" };

	mat3("InverseRotatePoint", asmp_InverseRotatePoint, names, asmf, cf, 3, rndval, NULL);
}

typedef void Num3(S32, S32, S32);

/* an angle: any, or about the quarters, 0 and 4095 among them */
static S32
rndangle(void)
{
	static const S32 edges[] = { 0, 1024, 2048, 3072, 4096, -4096, 4095, -1 };
	S32 a;

	switch (rnd() % 3) {
	case 0:
		a = edges[rnd() % nelem(edges)];
		return a + rndin(-2, 2);
	case 1:
		return rndin(0, 4095);
	default:
		return rndval();
	}
}

/*
 * The forms of a routine of three numbers, the last an angle, the
 * image's names[k], asmf[k] and ours cf[k], on random numbers, the x87
 * forms under each control word, the library's variables compared, and
 * the routine through the pointer name, asmp and ours, for each CPU.
 */
static void
num3(char *name, Num3 *asmp, char **names, Num3 **asmf, Num3 **cf, int nforms)
{
	Num3 *p;
	S32 x, z, a;
	int form, n, failed;
	size_t j;

	ptrinit();
	varsinit();
	failed = 0;
	for (form = 0; form < nforms; form++) {
		for (n = 0; n < 50000 && !failed; n++) {
			x = rndval();
			z = rndval();
			a = rndangle();
			varsrnd();
			fpucw = cws[n % nelem(cws)];
			x87reset();
			asmf[form](x, z, a);
			cf[form](x, z, a);
			if (!varssame(names[form]) || !fpusame(names[form])) {
				fail("%s(%d, %d, %d): control word %#x", names[form], x, z, a, fpucw);
				failed = 1;
			}
		}
	}
	fpucw = 0x037f;
	for (j = 0; j < nelem(cpus); j++) {
		setcpu(&cpus[j]);
		ptrreset(name);
		x = rndval();
		z = rndval();
		a = rndangle();
		varsrnd();
		x87reset();
		asmp(x, z, a);
		memcpy(&p, ptr(name)->ours, sizeof p);
		p(x, z, a);
		chose(name, names, cf, nforms, &cpus[j]);
		varssame(name);
		fpusame(name);
	}
	ptrreset(name);
	varsback();
}

static void
lrot2d(void)
{
	static Num3 *asmf[] = { asm_LongRotateI, asm_LongRotateF, asm_LongRotateM };
	static Num3 *cf[] = { LongRotateI, LongRotateF, LongRotateM };
	static char *names[] = { "LongRotateI", "LongRotateF", "LongRotateM" };

	num3("LongRotate", asmp_LongRotate, names, asmf, cf, 3);
}

static void
rot2d(void)
{
	static Num3 *asmf[] = { asm_RotateI, asm_LongRotateF, asm_RotateM };
	static Num3 *cf[] = { RotateI, LongRotateF, RotateM };
	static char *names[] = { "RotateI", "LongRotateF", "RotateM" };

	num3("Rotate", asmp_Rotate, names, asmf, cf, 3);
}

static int
distone(S32 x0, S32 y0, S32 z0, S32 x1, S32 y1, S32 z1)
{
	U32 a, c;

	a = asm_Distance2D(x0, y0, x1, y1);
	c = Distance2D(x0, y0, x1, y1);
	if (!same(&a, &c, sizeof c)) {
		fail("Distance2D(%d, %d, %d, %d) = %u, want %u", x0, y0, x1, y1, c, a);
		return 0;
	}
	a = asm_Distance3D(x0, y0, z0, x1, y1, z1);
	c = Distance3D(x0, y0, z0, x1, y1, z1);
	if (!same(&a, &c, sizeof c)) {
		fail("Distance3D(%d, %d, %d, %d, %d, %d) = %u, want %u", x0, y0, z0, x1, y1, z1, c, a);
		return 0;
	}
	return 1;
}

static void
distance(void)
{
	S32 v[6];
	int n, k;

	for (n = 0; n < 200000; n++) {
		for (k = 0; k < 6; k++)
			v[k] = rndval();
		if (!distone(v[0], v[1], v[2], v[3], v[4], v[5]))
			break;
	}
}

/* GetAngleVector2D on (x, z), the image's and ours */
static int
ang2one(S32 x, S32 z)
{
	S32 a, c;

	a = asm_GetAngleVector2D(x, z);
	c = GetAngleVector2D(x, z);
	if (!same(&a, &c, sizeof c)) {
		fail("GetAngleVector2D(%d, %d) = %d, want %d", x, z, c, a);
		return 0;
	}
	return 1;
}

/*
 * The vectors of every side from -256 to 256 (with -x, from -2048 to
 * 2048), on the axes and the diagonals, at the longs' edges, then as
 * many random ones, and as many whose quotient of sides falls within 2
 * of the middle of two steps of TanTab, in each octant.
 */
static void
getang2d(void)
{
	static const S32 edges[] = { 0, 1, -1, 2, 0x7fffffff, -0x7fffffff - 1, 0x40000000, -0x40000000, 0x7ffffffe };
	S32 r, x, z, s, i0;
	U32 a, b, m;
	size_t i, j;
	int n;

	r = exhaustive ? 2048 : 256;
	for (x = -r; x <= r; x++)
		for (z = -r; z <= r; z++)
			if (!ang2one(x, z))
				return;
	for (i = 0; i < nelem(edges); i++)
		for (j = 0; j < nelem(edges); j++)
			if (!ang2one(edges[i], edges[j]))
				return;
	for (n = 0; n < 200000; n++) {
		x = rndval();
		z = rndval();
		s = rndin(-3, 3);
		if (n%4 == 0)
			z = (S32)((U32)x + (U32)s);
		else if (n%4 == 1)
			z = (S32)(0 - (U32)x + (U32)s);
		if (!ang2one(x, z))
			return;
	}
	for (n = 0; n < 200000; n++) {
		i0 = rndin(0, 511);
		b = (U32)rndin(1<<20, 0x7fffffff);
		m = (U32)((TanTab[i0] + TanTab[i0+1]) / 2);
		m += (U32)rndin(-2, 2);
		a = (U32)((uint64_t)m * b >> 30);
		a += (U32)rndin(-1, 1);
		if (a > b)
			a = b;
		x = (S32)a;
		z = (S32)b;
		if (n & 1)
			x = -x;
		if (n & 2)
			z = -z;
		if (n & 4) {
			s = x;
			x = z;
			z = s;
		}
		if (!ang2one(x, z))
			return;
	}
}

/*
 * GetAngleVector3D called as its pragma says, but for EDI, which it
 * changes where the pragma keeps it.
 */
static S32
asmang3(S32 x, S32 y, S32 z)
{
	static uintptr_t fn;
	Regs r, in;

	if (fn == 0)
		fn = sym("GetAngleVector3D");
	regsinit(&r);
	r.eax = (uint32_t)x;
	r.ebx = (uint32_t)y;
	r.ecx = (uint32_t)z;
	in = r;
	regcall(fn, &r);
	regsame("GetAngleVector3D", &r, &in, REBP);
	return (S32)r.eax;
}

static void
getang3d(void)
{
	S32 x, y, z, a, c;
	int n;

	varsinit();
	for (n = 0; n < 200000; n++) {
		x = rndval();
		y = rndval();
		z = rndval();
		varsrnd();
		a = asmang3(x, y, z);
		c = GetAngleVector3D(x, y, z);
		if (!same(&a, &c, sizeof c) || !varssame("GetAngleVector3D")) {
			fail("GetAngleVector3D(%d, %d, %d) = %d, want %d", x, y, z, c, a);
			break;
		}
	}
	varsback();
}

typedef void Rot(const void*, const void*, S32, S32, S32);
typedef void CRot(TYPE_MAT*, TYPE_MAT*, S32, S32, S32);

/* The form of the matrices the CPU's forms take: integers, floats or words, as Chooser picks for MulMatrix. */
static int
cpuform(const Cpu *c)
{
	if ((c->sig>>8 & 0x4f) < 0x45)
		return 0;
	if (c->flags & 1<<23)
		return 2;
	if ((c->sig>>16 & 0xf) != 1)
		return 0;
	return 1;
}

/*
 * RotateMatrixI and RotateMatrixU on random matrices and angles, any and
 * about the quarters, the destination apart from the source, the source
 * itself, or MatrixLib1, which RotateMatrixI works in, or the source
 * MatrixLib1. RotateMatrixU on each CPU in turn, InitMatrixStd and
 * MulMatrix from their start. Then RotateMatrix through Chooser.
 */
static void
rotmat(void)
{
	static Rot *asmf[] = { asm_RotateMatrixI, asm_RotateMatrixU };
	static CRot *cf[] = { RotateMatrixI, RotateMatrixU, RotateMatrixU };
	static char *names[] = { "RotateMatrixI", "RotateMatrixU", "RotateMatrixU" };
	TYPE_MAT a[3], c[3];
	const Cpu *cpu;
	CRot *p;
	void *ad, *as;
	TYPE_MAT *cd, *cs;
	S32 x, y, z;
	int n, k, form, alias, mform, failed;
	size_t j;

	ptrinit();
	varsinit();
	failed = 0;
	for (n = 0; n < 100000 && !failed; n++) {
		form = n % 2;
		cpu = &cpus[n/2 % nelem(cpus)];
		setcpu(cpu);
		ptrreset("InitMatrixStd");
		ptrreset("MulMatrix");
		mform = form == 0 ? 0 : cpuform(cpu);
		for (k = 0; k < 3; k++)
			if (n/2 % 2 == 0)
				rndmat(&a[k], mform);
			else
				rndgame(&a[k], mform);
		memcpy(c, a, sizeof c);
		varsrnd();
		if (n % 8 == 7) {
			rndgame(&MatrixLib1, mform);
			memcpy(varsasm[varindex("MatrixLib1")], &MatrixLib1, sizeof MatrixLib1);
		}
		x = rndangle();
		y = rndangle();
		z = rndangle();
		alias = n/4 % 4;
		ad = &a[0];
		as = &a[1];
		cd = &c[0];
		cs = &c[1];
		if (alias == 1) {
			ad = as;
			cd = cs;
		} else if (alias == 2) {
			ad = varsasm[varindex("MatrixLib1")];
			cd = &MatrixLib1;
		} else if (alias == 3) {
			as = varsasm[varindex("MatrixLib1")];
			cs = &MatrixLib1;
		}
		fpucw = cws[n/16 % nelem(cws)];
		x87reset();
		asmf[form](ad, as, x, y, z);
		cf[form](cd, cs, x, y, z);
		if (!same(a, c, sizeof a) || !varssame(names[form]) || !fpusame(names[form])) {
			fail("%s(%d, %d, %d) on %s: aliases %d", names[form], x, y, z, cpu->name, alias);
			matdiff(a, c, sizeof a);
			failed = 1;
		}
	}
	fpucw = 0x037f;
	for (j = 0; j < nelem(cpus); j++) {
		setcpu(&cpus[j]);
		ptrreset("RotateMatrix");
		ptrreset("InitMatrixStd");
		ptrreset("MulMatrix");
		for (k = 0; k < 3; k++)
			rndgame(&a[k], cpuform(&cpus[j]));
		memcpy(c, a, sizeof c);
		varsrnd();
		x = rndangle();
		y = rndangle();
		z = rndangle();
		x87reset();
		asmp_RotateMatrix(&a[0], &a[1], x, y, z);
		memcpy(&p, ptr("RotateMatrix")->ours, sizeof p);
		p(&c[0], &c[1], x, y, z);
		if (chose("RotateMatrix", names, cf, 3, &cpus[j]) && !same(a, c, sizeof a))
			fail("RotateMatrix on %s: matrices apart", cpus[j].name);
		varssame("RotateMatrix");
		fpusame("RotateMatrix");
	}
	ptrreset("RotateMatrix");
	ptrreset("InitMatrixStd");
	ptrreset("MulMatrix");
	varsback();
}

/* RotateVector on random lengths and angles, each CPU in turn, InitMatrixStd and LongRotatePoint from their start */
static void
rotvect(void)
{
	const Cpu *cpu;
	S32 l, x, y, z;
	int n;

	ptrinit();
	varsinit();
	for (n = 0; n < 50000; n++) {
		cpu = &cpus[n % nelem(cpus)];
		setcpu(cpu);
		ptrreset("InitMatrixStd");
		ptrreset("LongRotatePoint");
		l = rndval();
		x = rndangle();
		y = rndangle();
		z = rndangle();
		varsrnd();
		fpucw = cws[n % nelem(cws)];
		x87reset();
		asm_RotateVector(l, x, y, z);
		RotateVector(l, x, y, z);
		if (!varssame("RotateVector") || !fpusame("RotateVector")) {
			fail("RotateVector(%d, %d, %d, %d) on %s", l, x, y, z, cpu->name);
			break;
		}
	}
	fpucw = 0x037f;
	ptrreset("InitMatrixStd");
	ptrreset("LongRotatePoint");
	varsback();
}

/* the pointers the light's and the camera's routines call, set back to their start on both sides */
static void
viewptrs(void)
{
	ptrreset("InitMatrix");
	ptrreset("InitMatrixStd");
	ptrreset("RotatePoint");
	ptrreset("InverseRotatePoint");
	ptrreset("LongRotatePoint");
	ptrreset("LongInverseRotatePoint");
}

/*
 * The library's data as both sides start, where its translations give
 * it values: the image's is the assembly's.
 */
static void
startdata(void)
{
	size_t i, o;

	varsinit();
	if (replaying)
		return;
	for (i = 0, o = 0; i < nelem(vars); o += vars[i++].n)
		if (memcmp(vars0[0] + o, vars0[1] + o, vars[i].n) != 0)
			fail("%s starts apart from the image's", vars[i].name);
}

/*
 * SetPosLight, SetTargetLight, SetLightVector and RecomputeLight in turn
 * on random points and angles and a random state, each CPU in turn, the
 * pointers they call from their start.
 */
static void
light(void)
{
	static char *names[] = { "SetPosLight", "SetTargetLight", "SetLightVector", "RecomputeLight" };
	const Cpu *cpu;
	S32 x, y, z;
	int n, k;

	ptrinit();
	startdata();
	for (n = 0; n < 50000; n++) {
		k = n % 4;
		cpu = &cpus[n/4 % nelem(cpus)];
		setcpu(cpu);
		viewptrs();
		varsrnd();
		if (n/4 % 2 == 0) {
			rndgame(&MatriceWorld, cpuform(cpu));
			memcpy(varsasm[varindex("MatriceWorld")], &MatriceWorld, sizeof MatriceWorld);
		}
		x = rndval();
		y = rndval();
		z = rndval();
		fpucw = cws[n/8 % nelem(cws)];
		x87reset();
		switch (k) {
		case 0:
			asm_SetPosLight(x, y, z);
			SetPosLight(x, y, z);
			break;
		case 1:
			asm_SetTargetLight(x, y, z);
			SetTargetLight(x, y, z);
			break;
		case 2:
			asm_SetLightVector(x, y, z);
			SetLightVector(x, y, z);
			break;
		default:
			asm_RecomputeLight();
			RecomputeLight();
			break;
		}
		if (!varssame(names[k]) || !fpusame(names[k])) {
			fail("%s(%d, %d, %d) on %s", names[k], x, y, z, cpu->name);
			break;
		}
	}
	fpucw = 0x037f;
	viewptrs();
	varsback();
}

/*
 * InitCamera, SetTargetCamera, SetAngleCamera, SetPosCamera and
 * SetFollowCamera in turn on random points and angles and a random
 * state, the projection in 3D, in isometry or with another TypeProj,
 * each CPU in turn, the pointers they call from their start.
 */
static void
camera(void)
{
	static char *names[] = { "InitCamera", "SetTargetCamera", "SetAngleCamera", "SetPosCamera", "SetFollowCamera" };
	const Cpu *cpu;
	S32 v[7], t;
	int n, k, i;

	ptrinit();
	varsinit();
	for (n = 0; n < 50000; n++) {
		k = n % 5;
		cpu = &cpus[n/5 % nelem(cpus)];
		setcpu(cpu);
		viewptrs();
		varsrnd();
		if (n/5 % 2 == 0) {
			rndgame(&MatriceWorld, cpuform(cpu));
			memcpy(varsasm[varindex("MatriceWorld")], &MatriceWorld, sizeof MatriceWorld);
		}
		t = n/35 % 3 == 2 ? (S32)rnd() : n/35 % 3;
		varset("TypeProj", &t, sizeof t);
		for (i = 0; i < 7; i++)
			v[i] = rndval();
		fpucw = cws[n % nelem(cws)];
		x87reset();
		switch (k) {
		case 0:
			asm_InitCamera(v[0], v[1], v[2], v[3], v[4], v[5], v[6]);
			InitCamera(v[0], v[1], v[2], v[3], v[4], v[5], v[6]);
			break;
		case 1:
			asm_SetTargetCamera(v[0], v[1], v[2], v[3]);
			SetTargetCamera(v[0], v[1], v[2], v[3]);
			break;
		case 2:
			asm_SetAngleCamera(v[0], v[1], v[2]);
			SetAngleCamera(v[0], v[1], v[2]);
			break;
		case 3:
			asm_SetPosCamera(v[0], v[1], v[2]);
			SetPosCamera(v[0], v[1], v[2]);
			break;
		default:
			asm_SetFollowCamera(v[0], v[1], v[2], v[3], v[4], v[5], v[6]);
			SetFollowCamera(v[0], v[1], v[2], v[3], v[4], v[5], v[6]);
			break;
		}
		if (!varssame(names[k]) || !fpusame(names[k])) {
			fail("%s(%d, %d, %d, %d, %d, %d, %d) on %s, TypeProj %d", names[k],
				v[0], v[1], v[2], v[3], v[4], v[5], v[6], cpu->name, t);
			break;
		}
	}
	fpucw = 0x037f;
	viewptrs();
	varsback();
}

/* lrpro3d*.c's forms by MatriceWorld, declared here */
Func_LongWorldRotateProjectPoint	LongWorldRotateProjectPoint3DI;
Func_LongWorldRotateProjectPoint	LongWorldRotateProjectPoint3DF;
Func_LongWorldRotateProjectPoint	LongWorldRotateProjectPoint3DM;

static void
varset32(char *name, S32 v)
{
	varset(name, &v, sizeof v);
}

/*
 * A projection's state of the game: the camera's frame within 2^17,
 * NearClip from 1 to 1024 before CameraZr, the factors to 2^11 and the
 * ratios of floats from them, the centre within the words. With points
 * and the camera there idiv divides by 1 or more, its quotients within
 * the longs.
 */
static void
rndproj(void)
{
	S32 fx, fy, zr, clip;
	float f;

	varset32("CameraXr", rndin(-(1<<17), 1<<17));
	varset32("CameraYr", rndin(-(1<<17), 1<<17));
	zr = rndin(-(1<<17), 1<<17);
	clip = rndin(1, 1024);
	varset32("CameraZr", zr);
	varset32("NearClip", clip);
	varset32("CameraZrClip", zr - clip);
	fx = rndin(0, 2048);
	fy = rndin(0, 2048);
	varset32("LFactorX", fx);
	varset32("LFactorY", fy);
	f = (float)fx;
	varset("FRatioX", &f, sizeof f);
	f = (float)-fy / 1024.0f;
	varset("FRatioY", &f, sizeof f);
	varset32("XCentre", rndin(-32768, 32767));
	varset32("YCentre", rndin(-32768, 32767));
	varset32("CameraX", rndin(-(1<<17), 1<<17));
	varset32("CameraY", rndin(-(1<<17), 1<<17));
	varset32("CameraZ", rndin(-(1<<17), 1<<17));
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

/* Whether the assembly's idiv faults projecting (x, y, z) of the camera's frame, from our state. */
static int
projfaults(S32 x, S32 y, S32 z)
{
	S32 dx, dy, dz;

	if (z > CameraZrClip)
		return 0;
	dx = (S32)(0 - ((U32)x - (U32)CameraXr));
	dy = (S32)((U32)y - (U32)CameraYr);
	dz = (S32)((U32)z - (U32)CameraZr);
	return idivfaults((int64_t)dx * LFactorX, dz) || idivfaults((int64_t)dy * LFactorY, dz);
}

/* Whether ours took (x, y, z) as behind, as it does where the assembly faults: a case of FIXED. */
static int
behind(char *what, S32 x, S32 y, S32 z)
{
	S32 want[2], got[2];

	want[0] = INT32_MIN;
	want[1] = INT32_MIN;
	got[0] = Xp;
	got[1] = Yp;
	if (!same(want, got, sizeof got)) {
		fail("%s(%d, %d, %d): (%d, %d) where the assembly faults, want behind", what, x, y, z, Xp, Yp);
		return 0;
	}
	return 1;
}

/* a point: in the game's range, or any */
static S32
rndpoint(int game)
{
	if (game)
		return rndin(-(1<<17), 1<<17);
	return rndval();
}

/*
 * A state that puts the point (x, y, z) of the camera's frame at an edge
 * of idiv's: the depth 1 or 2 either way from CameraZr, CameraZrClip the
 * point's own or past it, and x's or y's quotient INT32_MIN, INT32_MAX,
 * or 2^31, where the assembly faults, or any, the other's small.
 */
static void
projat(S32 x, S32 y, S32 z)
{
	static const S32 dzs[] = { -2, -1, 1, 2 };
	S32 dz, d[2], f[2], clip;
	int k;

	dz = dzs[rnd() % nelem(dzs)];
	k = rnd() % 2;
	switch (rnd() % 4) {
	case 0:
		d[k] = INT32_MIN;
		f[k] = dz;
		break;
	case 1:
		d[k] = INT32_MAX;
		f[k] = dz;
		break;
	case 2:
		d[k] = INT32_MIN;
		f[k] = -dz;
		break;
	default:
		d[k] = rndval();
		f[k] = rndin(-3, 3);
		break;
	}
	d[1-k] = rndin(-(1<<20), 1<<20);
	f[1-k] = rndin(-3, 3);
	clip = z;
	if (rnd() % 2 == 0)
		clip = (S32)((U32)z + (U32)rndin(0, 1024));
	varset32("CameraZr", (S32)((U32)z - (U32)dz));
	varset32("CameraZrClip", clip);
	varset32("CameraXr", (S32)((U32)x + (U32)d[0]));
	varset32("CameraYr", (S32)((U32)y - (U32)d[1]));
	varset32("LFactorX", f[0]);
	varset32("LFactorY", f[1]);
}

typedef S32 Proj(S32, S32, S32);

/*
 * LongProjectPoint3DI or F, form, on (x, y, z), I's idiv kept from the
 * assembly where it faults: whether ours agrees.
 */
static int
lproj1(int form, S32 x, S32 y, S32 z)
{
	static Proj *asmf[] = { asm_LongProjectPoint3DI, asm_LongProjectPoint3DF };
	static Proj *cf[] = { LongProjectPoint3DI, LongProjectPoint3DF };
	static char *names[] = { "LongProjectPoint3DI", "LongProjectPoint3DF" };
	S32 a, c;

	if (form == 0 && projfaults(x, y, z)) {
		cf[form](x, y, z);
		return behind(names[form], x, y, z);
	}
	a = asmf[form](x, y, z);
	c = cf[form](x, y, z);
	if (!same(&a, &c, sizeof c) || !varssame(names[form]) || !fpusame(names[form])) {
		fail("%s(%d, %d, %d) = %d, want %d", names[form], x, y, z, c, a);
		return 0;
	}
	return 1;
}

/*
 * LongProjectPoint3DI and F on random points and states, the game's or
 * any, I's idiv kept from the assembly where it faults. Then
 * LongProjectPoint3D through Chooser and LongProjectPoint from its start
 * for each CPU, and both forms at the edges of idiv's quotients.
 */
static void
lproj3d(void)
{
	static char *names[] = { "LongProjectPoint3DI", "LongProjectPoint3DF", "LongProjectPoint3DI" };
	static Proj *cforms[] = { LongProjectPoint3DI, LongProjectPoint3DF, LongProjectPoint3DI };
	S32 x, y, z, a, c;
	int n, form, game, failed;
	size_t j;

	ptrinit();
	varsinit();
	failed = 0;
	for (n = 0; n < 100000 && !failed; n++) {
		form = n % 2;
		game = n/2 % 4 != 0;
		varsrnd();
		if (game)
			rndproj();
		x = rndpoint(game);
		y = rndpoint(game);
		z = rndpoint(game);
		if (n/2 % 16 == 1)
			z = (S32)((U32)CameraZrClip + (U32)rndin(-1, 1));
		fpucw = cws[n/32 % nelem(cws)];
		x87reset();
		failed = !lproj1(form, x, y, z);
	}
	fpucw = 0x037f;
	for (j = 0; j < nelem(cpus); j++) {
		setcpu(&cpus[j]);
		ptrreset("LongProjectPoint3D");
		ptrreset("LongProjectPoint");
		varsrnd();
		rndproj();
		x = rndpoint(1);
		y = rndpoint(1);
		z = rndpoint(1);
		x87reset();
		if (j%2 == 0) {
			a = asmp_LongProjectPoint3D(x, y, z);
			c = LongProjectPoint3D(x, y, z);
		} else {
			a = asmp_LongProjectPoint(x, y, z);
			c = LongProjectPoint(x, y, z);
			chose("LongProjectPoint", names, cforms, 3, &cpus[j]);
		}
		chose("LongProjectPoint3D", names, cforms, 3, &cpus[j]);
		if (!same(&a, &c, sizeof c))
			fail("LongProjectPoint on %s = %d, want %d", cpus[j].name, c, a);
		varssame("LongProjectPoint");
		fpusame("LongProjectPoint");
	}
	ptrreset("LongProjectPoint3D");
	ptrreset("LongProjectPoint");
	for (n = 0; n < 12000 && !failed; n++) {
		varsrnd();
		x = rndval();
		y = rndval();
		z = rndval();
		projat(x, y, z);
		fpucw = cws[n/2 % nelem(cws)];
		x87reset();
		failed = !lproj1(n % 2, x, y, z);
	}
	fpucw = 0x037f;
	varsback();
}

/* LongProjectPointIso and LongWorldRotateProjectPointIso on random points and states */
static void
lprojiso(void)
{
	S32 x, y, z, a, c;
	int n;

	varsinit();
	for (n = 0; n < 100000; n++) {
		varsrnd();
		x = rndval();
		y = rndval();
		z = rndval();
		if (n%2 == 0) {
			a = asm_LongProjectPointIso(x, y, z);
			c = LongProjectPointIso(x, y, z);
		} else {
			asm_LongWorldRotateProjectPointIso(x, y, z);
			LongWorldRotateProjectPointIso(x, y, z);
			a = 0;
			c = 0;
		}
		if (!same(&a, &c, sizeof c) || !varssame("LongProjectPointIso")) {
			fail("LongProjectPointIso(%d, %d, %d) = %d, want %d", x, y, z, c, a);
			break;
		}
	}
	varsback();
}

/* fn called as LongWorldRotateProjectPoint3D is, through regcall: lproj.h declares its pointer alone */
static void
callworld(uintptr_t fn, S32 x, S32 y, S32 z)
{
	Regs r, in;

	regsinit(&r);
	r.eax = (uint32_t)x;
	r.ebx = (uint32_t)y;
	r.ecx = (uint32_t)z;
	in = r;
	fpuenter();
	regcall(fn, &r);
	fpuleave();
	regsame("LongWorldRotateProjectPoint3D", &r, &in, REBP);
}

/*
 * In t the point (x, y, z) turned by m in form (0 integers, 2 MMX) by
 * ours, LongRotatePointI or M, which the lrot3d test holds to the
 * assembly, X0, Y0 and Z0 kept.
 */
static void
turned(TYPE_MAT *m, S32 x, S32 y, S32 z, int form, S32 *t)
{
	S32 s[3];

	s[0] = X0;
	s[1] = Y0;
	s[2] = Z0;
	if (form == 0)
		LongRotatePointI(m, x, y, z);
	else
		LongRotatePointM(m, x, y, z);
	t[0] = X0;
	t[1] = Y0;
	t[2] = Z0;
	X0 = s[0];
	Y0 = s[1];
	Z0 = s[2];
}

/* Whether the assembly's idiv faults turning (x, y, z) by m in form and projecting it, as turned turns it. */
static int
rotprojfaults(TYPE_MAT *m, S32 x, S32 y, S32 z, int form)
{
	S32 t[3];

	turned(m, x, y, z, form, t);
	return projfaults(t[0], t[1], t[2]);
}

typedef void World(S32, S32, S32);

/* A routine that turns a point and projects it, and its forms, for rotproj and rotproj1. */
typedef struct Rotproj Rotproj;

struct Rotproj
{
	char	**names;	/* the forms' of a matrix, the image's */
	Mat3	**asmf;
	CMat3	**cf;	/* ours */
	char	**wnames;	/* those of MatriceWorld, NULL for none */
	World	**cw;
};

/*
 * The form of r, by MatriceWorld where w says, on (x, y, z) and a[1],
 * c[1] ours, in perspective where r has forms of MatriceWorld, the
 * integers' and MMX's idiv kept from the assembly where it faults:
 * whether ours agrees.
 */
static int
rotproj1(const Rotproj *r, int form, int w, TYPE_MAT *a, TYPE_MAT *c, S32 x, S32 y, S32 z)
{
	if (r->wnames != NULL && form != 1 && rotprojfaults(&c[1], x, y, z, form)) {
		x87reset();
		if (w)
			r->cw[form](x, y, z);
		else
			r->cf[form](&c[1], x, y, z);
		return behind(r->names[form], x, y, z);
	}
	x87reset();
	if (w) {
		callworld(sym(r->wnames[form]), x, y, z);
		r->cw[form](x, y, z);
	} else {
		r->asmf[form](&a[1], x, y, z);
		r->cf[form](&c[1], x, y, z);
	}
	if (!same(a, c, 3*sizeof *a) || !varssame(r->names[form]) || !fpusame(r->names[form])) {
		fail("%s(%d, %d, %d)%s", r->names[form], x, y, z, w ? " by MatriceWorld" : "");
		return 0;
	}
	return 1;
}

/*
 * The forms of a routine that turns a point and projects it, of a
 * matrix (asmf, cf) or of MatriceWorld (asmw, cw), on random game's
 * matrices and points and states, and any, in perspective the integers'
 * and MMX's idiv kept from the assembly where it faults, and the
 * pointers name and world, of a matrix and of MatriceWorld, through
 * Chooser for each CPU. Then in perspective the integers' and MMX's
 * forms with the point turned at the edges of idiv's quotients.
 */
static void
rotproj(char *name, Mat3 *asmp, char **names, Mat3 **asmf, CMat3 **cf, char *world, World *asmpw,
	char **wnames, World **cw, int nworld)
{
	Rotproj r;
	TYPE_MAT a[3], c[3];
	CMat3 *p;
	World *pw;
	S32 x, y, z, t[3];
	int n, k, form, game, w, failed;
	size_t j;

	r.names = names;
	r.asmf = asmf;
	r.cf = cf;
	r.wnames = world != NULL ? wnames : NULL;
	r.cw = cw;
	ptrinit();
	varsinit();
	failed = 0;
	for (n = 0; n < 60000 && !failed; n++) {
		form = n % 3;
		w = world != NULL && n/3 % 2 != 0;
		game = n/6 % 4 != 0;
		varsrnd();
		if (game)
			rndproj();
		for (k = 0; k < 3; k++)
			if (game)
				rndgame(&a[k], form);
			else
				rndmat(&a[k], form);
		memcpy(c, a, sizeof c);
		if (w) {
			memcpy(&MatriceWorld, &a[1], sizeof MatriceWorld);
			memcpy(varsasm[varindex("MatriceWorld")], &a[1], sizeof MatriceWorld);
		}
		x = rndpoint(game);
		y = rndpoint(game);
		z = rndpoint(game);
		fpucw = cws[n/24 % nelem(cws)];
		failed = !rotproj1(&r, form, w, a, c, x, y, z);
	}
	fpucw = 0x037f;
	for (j = 0; j < nelem(cpus); j++) {
		setcpu(&cpus[j]);
		ptrreset(name);
		varsrnd();
		rndproj();
		for (k = 0; k < 3; k++)
			rndgame(&a[k], cpuform(&cpus[j]));
		memcpy(c, a, sizeof c);
		x = rndpoint(1);
		y = rndpoint(1);
		z = rndpoint(1);
		x87reset();
		asmp(&a[1], x, y, z);
		memcpy(&p, ptr(name)->ours, sizeof p);
		p(&c[1], x, y, z);
		if (chose(name, names, cf, 3, &cpus[j]) && !same(a, c, sizeof a))
			fail("%s on %s: matrices apart", name, cpus[j].name);
		varssame(name);
		fpusame(name);
		if (world == NULL)
			continue;
		ptrreset(world);
		ptrreset("LongWorldRotateProjectPoint");
		varsrnd();
		rndproj();
		rndgame(&MatriceWorld, cpuform(&cpus[j]));
		memcpy(varsasm[varindex("MatriceWorld")], &MatriceWorld, sizeof MatriceWorld);
		x87reset();
		if (j%2 == 0) {
			asmpw(x, y, z);
			memcpy(&pw, ptr(world)->ours, sizeof pw);
			pw(x, y, z);
		} else {
			asmp_LongWorldRotateProjectPoint(x, y, z);
			LongWorldRotateProjectPoint(x, y, z);
			chose("LongWorldRotateProjectPoint", wnames, cw, nworld, &cpus[j]);
		}
		chose(world, wnames, cw, nworld, &cpus[j]);
		varssame(world);
		fpusame(world);
	}
	ptrreset(name);
	if (world != NULL) {
		ptrreset(world);
		ptrreset("LongWorldRotateProjectPoint");
	}
	for (n = 0; world != NULL && n < 12000 && !failed; n++) {
		form = n%2 == 0 ? 0 : 2;
		w = n/2 % 2 != 0;
		varsrnd();
		for (k = 0; k < 3; k++)
			rndgame(&a[k], form);
		memcpy(c, a, sizeof c);
		if (w) {
			memcpy(&MatriceWorld, &a[1], sizeof MatriceWorld);
			memcpy(varsasm[varindex("MatriceWorld")], &a[1], sizeof MatriceWorld);
		}
		x = rndpoint(1);
		y = rndpoint(1);
		z = rndpoint(1);
		turned(&c[1], x, y, z, form, t);
		projat(t[0], t[1], t[2]);
		fpucw = cws[n/4 % nelem(cws)];
		failed = !rotproj1(&r, form, w, a, c, x, y, z);
	}
	fpucw = 0x037f;
	varsback();
}

static void
lrpro3d(void)
{
	static Mat3 *asmf[] = { asm_LongRotateProjectPoint3DI, asm_LongRotateProjectPoint3DF, asm_LongRotateProjectPoint3DM };
	static CMat3 *cf[] = { LongRotateProjectPoint3DI, LongRotateProjectPoint3DF, LongRotateProjectPoint3DM };
	static char *names[] = { "LongRotateProjectPoint3DI", "LongRotateProjectPoint3DF", "LongRotateProjectPoint3DM" };
	static World *cw[] = { LongWorldRotateProjectPoint3DI, LongWorldRotateProjectPoint3DF, LongWorldRotateProjectPoint3DM };
	static char *wnames[] = { "LongWorldRotateProjectPoint3DI", "LongWorldRotateProjectPoint3DF", "LongWorldRotateProjectPoint3DM" };

	rotproj("LongRotateProjectPoint3D", asmp_LongRotateProjectPoint3D, names, asmf, cf,
		"LongWorldRotateProjectPoint3D", asmp_LongWorldRotateProjectPoint3D, wnames, cw, 2);
}

static void
lrprois(void)
{
	static Mat3 *asmf[] = { asm_LongRotateProjectPointIsoI, asm_LongRotateProjectPointIsoF, asm_LongRotateProjectPointIsoM };
	static CMat3 *cf[] = { LongRotateProjectPointIsoI, LongRotateProjectPointIsoF, LongRotateProjectPointIsoM };
	static char *names[] = { "LongRotateProjectPointIsoI", "LongRotateProjectPointIsoF", "LongRotateProjectPointIsoM" };

	rotproj("LongRotateProjectPointIso", asmp_LongRotateProjectPointIso, names, asmf, cf,
		NULL, NULL, NULL, NULL, 0);
}

/*
 * LongRotateProjectPoint from its start, in 3D and in isometry, for
 * each CPU, the pointers it calls from theirs.
 */
static void
lrpro(void)
{
	static CMat3 *cf3d[] = { LongRotateProjectPoint3DI, LongRotateProjectPoint3DF, LongRotateProjectPoint3DM };
	static CMat3 *cfiso[] = { LongRotateProjectPointIsoI, LongRotateProjectPointIsoF, LongRotateProjectPointIsoM };
	static char *n3d[] = { "LongRotateProjectPoint3DI", "LongRotateProjectPoint3DF", "LongRotateProjectPoint3DM" };
	static char *niso[] = { "LongRotateProjectPointIsoI", "LongRotateProjectPointIsoF", "LongRotateProjectPointIsoM" };
	TYPE_MAT a[3], c[3];
	S32 x, y, z, t;
	size_t j;
	int iso, k;

	ptrinit();
	varsinit();
	for (iso = 0; iso < 2; iso++)
		for (j = 0; j < nelem(cpus); j++) {
			setcpu(&cpus[j]);
			ptrreset("LongRotateProjectPoint");
			ptrreset("LongRotateProjectPoint3D");
			ptrreset("LongRotateProjectPointIso");
			varsrnd();
			rndproj();
			t = iso;
			varset("TypeProj", &t, sizeof t);
			for (k = 0; k < 3; k++)
				rndgame(&a[k], cpuform(&cpus[j]));
			memcpy(c, a, sizeof c);
			x = rndpoint(1);
			y = rndpoint(1);
			z = rndpoint(1);
			x87reset();
			asmp_LongRotateProjectPoint(&a[1], x, y, z);
			LongRotateProjectPoint(&c[1], x, y, z);
			if (iso)
				chose("LongRotateProjectPoint", niso, cfiso, 3, &cpus[j]);
			else
				chose("LongRotateProjectPoint", n3d, cf3d, 3, &cpus[j]);
			if (!same(a, c, sizeof a))
				fail("LongRotateProjectPoint on %s: matrices apart", cpus[j].name);
			varssame("LongRotateProjectPoint");
			fpusame("LongRotateProjectPoint");
		}
	ptrreset("LongRotateProjectPoint");
	ptrreset("LongRotateProjectPoint3D");
	ptrreset("LongRotateProjectPointIso");
	varsback();
}

typedef S32 List(const void*, const void*, S32, S32, S32, S32);
typedef S32 CList(TYPE_PT*, TYPE_VT16*, S32, S32, S32, S32);

enum
{
	Npt = 40,	/* the most points of a list the tests project */
	Guard = 16,	/* the bytes about a list a routine leaves alone */
};

/* Whether both of idiv's divisions of the point run through, as projfaults asks. */
static int
divides(S32 x, S32 y, S32 z)
{
	return !idivfaults((int64_t)x * LFactorX, z) && !idivfaults((int64_t)y * LFactorY, z);
}

/*
 * Whether the assembly's idiv faults projecting a list of n points at
 * src, of words (ProjectList3DI) or of longs (LongProjectList3DI, which
 * after a point nearer than NearClip reads that one again), from our
 * state.
 */
static int
listfaults(const uint8_t *src, int n, int longs, S32 ox, S32 oy, S32 oz)
{
	TYPE_VT16 p16;
	TYPE_VT32 p32;
	S32 x, y, z;
	int k;

	for (k = 0; k < n; k++) {
		if (longs) {
			memcpy(&p32, src + 12*k, sizeof p32);
			x = p32.X;
			y = p32.Y;
			z = p32.Z;
		} else {
			memcpy(&p16, src + 8*k, sizeof p16);
			x = p16.X;
			y = p16.Y;
			z = p16.Z;
		}
		z = (S32)((U32)oz - (U32)z);
		if (z < NearClip) {
			if (longs)
				return 0;
			continue;
		}
		x = (S32)((U32)x - (U32)ox);
		if (longs)
			y = (S32)((U32)oy - (U32)y);
		else
			y = (S32)(0 - ((U32)y - (U32)oy));
		if (!divides(x, y, z))
			return 1;
	}
	return 0;
}

/*
 * A list of n points at src, of words or of longs: their depths about
 * oz, some nearer than NearClip and some at it, their x and y any or the
 * game's.
 */
static void
rndlist(uint8_t *src, int n, int longs, int game, S32 oz)
{
	TYPE_VT16 p16;
	TYPE_VT32 p32;
	S32 r, d;
	int k;

	for (k = 0; k < n; k++) {
		r = game ? 1<<16 : 0x7fffffff;
		d = rndin(-2048, game ? 1<<16 : 0x7ffffff);
		if (rnd()%8 == 0)
			d = (S32)((U32)NearClip + (U32)rndin(-1, 1));
		if (longs) {
			p32.X = rndin(-r, r);
			p32.Y = rndin(-r, r);
			p32.Z = (S32)((U32)oz - (U32)d);
			if (!game && rnd()%4 == 0)
				p32.Z = (S32)rnd();
			memcpy(src + 12*k, &p32, sizeof p32);
		} else {
			p16.X = (S16)rnd();
			p16.Y = (S16)rnd();
			p16.Z = (S16)((U32)oz - (U32)(d & 0x7fff));
			p16.Grp = (S16)rnd();
			memcpy(src + 8*k, &p16, sizeof p16);
		}
	}
}

/*
 * A list of one point at src, of words or of longs, and its origin
 * (*ox, *oy, *oz), with a state that puts its projection at an edge of
 * idiv's: the depth 1 or 2, NearClip at or below it, x's or y's
 * quotient INT32_MIN, INT32_MAX, or 2^31, where the assembly faults, or
 * any, the other's small, and at times the centre that brings both
 * within the words.
 */
static void
listat(uint8_t *src, int longs, S32 *ox, S32 *oy, S32 *oz)
{
	TYPE_VT16 p16;
	TYPE_VT32 p32;
	S32 z, d[2], f[2], c;
	int64_t q;
	int k;

	z = rndin(1, 2);
	k = rnd() % 2;
	switch (rnd() % 4) {
	case 0:
		d[k] = INT32_MIN;
		f[k] = z;
		break;
	case 1:
		d[k] = INT32_MAX;
		f[k] = z;
		break;
	case 2:
		d[k] = INT32_MIN;
		f[k] = -z;
		break;
	default:
		d[k] = rndval();
		f[k] = rndin(-3, 3);
		break;
	}
	d[1-k] = rndin(-(1<<20), 1<<20);
	f[1-k] = rndin(-3, 3);
	varset32("NearClip", z - rndin(0, 2));
	varset32("LFactorX", f[0]);
	varset32("LFactorY", f[1]);
	for (k = 0; k < 2; k++) {
		if (rnd() % 2 != 0)
			continue;
		q = (int64_t)d[k] * f[k] / z;
		c = (S32)(0 - (U32)q);
		c = (S32)((U32)c + (U32)rndin(-32767, 32767));
		varset32(k == 0 ? "XCentre" : "YCentre", c);
	}
	if (longs) {
		*ox = rndval();
		*oy = rndval();
		*oz = rndval();
		p32.X = (S32)((U32)*ox + (U32)d[0]);
		p32.Y = (S32)((U32)*oy - (U32)d[1]);
		p32.Z = (S32)((U32)*oz - (U32)z);
		memcpy(src, &p32, sizeof p32);
	} else {
		p16.X = (S16)rnd();
		p16.Y = (S16)rnd();
		p16.Z = (S16)rnd();
		p16.Grp = (S16)rnd();
		*ox = (S32)((U32)p16.X - (U32)d[0]);
		*oy = (S32)((U32)d[1] + (U32)p16.Y);
		*oz = (S32)((U32)z + (U32)p16.Z);
		memcpy(src, &p16, sizeof p16);
	}
}

/*
 * The forms of a projection of a list, the image's names[k], asmf[k]
 * and ours cf[k], on random lists, states and origins, the game's and
 * any, of 0 to Npt points, at times one point at an edge of idiv's
 * quotients, the x87 forms under each control word, the
 * lists and their guards compared, the routines that divide kept from
 * the assembly where its idiv faults, and the pointer name through
 * Chooser for each CPU, and the pointer from the start, as SetProjection
 * leaves it, through its Init, for each CPU. longs says the points are
 * TYPE_VT32's, divides which forms divide by idiv, nores which return
 * the caller's EAX for an empty list, and mmx which empty the MMX state
 * first, which run at times from it.
 */
static void
lists(char *name, List *asmp, char **names, List **asmf, CList **cf, int nforms, int longs,
	unsigned divides, unsigned nores, unsigned mmx, char *top, List *asmptop)
{
	uint8_t asrc[Npt*12 + 2*Guard], csrc[Npt*12 + 2*Guard];
	uint8_t adst[Npt*4 + 2*Guard], cdst[Npt*4 + 2*Guard];
	CList *p;
	S32 ox, oy, oz, a, c;
	int n, k, form, game, failed;
	size_t j;

	ptrinit();
	varsinit();
	failed = 0;
	for (k = 0; k < 120000 && !failed; k++) {
		form = k % nforms;
		game = k/nforms % 4 != 0;
		varsrnd();
		if (game)
			rndproj();
		n = k/nforms % 8 == 1 ? 0 : rndin(1, Npt);
		ox = rndpoint(game);
		oy = rndpoint(game);
		oz = rndpoint(game);
		rndbytes(asrc, sizeof asrc);
		rndlist(asrc + Guard, n, longs, game, oz);
		if (k/nforms % 8 == 5) {
			n = 1;
			listat(asrc + Guard, longs, &ox, &oy, &oz);
		}
		memcpy(csrc, asrc, sizeof csrc);
		rndbytes(adst, sizeof adst);
		memcpy(cdst, adst, sizeof cdst);
		fpucw = cws[k/nforms/8 % nelem(cws)];
		fpummx = (mmx>>form & 1) && k/nforms/48 % 2 == 1;
		x87reset();
		if (n == 0 && (divides>>form & 1)) {
			c = cf[form]((TYPE_PT*)(cdst + Guard), (TYPE_VT16*)(csrc + Guard), n, ox, oy, oz);
			continue;
		}
		if ((divides>>form & 1) && listfaults(csrc + Guard, n, longs, ox, oy, oz)) {
			c = cf[form]((TYPE_PT*)(cdst + Guard), (TYPE_VT16*)(csrc + Guard), n, ox, oy, oz);
			continue;
		}
		a = asmf[form](adst + Guard, asrc + Guard, n, ox, oy, oz);
		c = cf[form]((TYPE_PT*)(cdst + Guard), (TYPE_VT16*)(csrc + Guard), n, ox, oy, oz);
		if (n == 0 && (nores>>form & 1))
			a = c;
		if (!same(&a, &c, sizeof c) || !same(asrc, csrc, sizeof csrc) || !same(adst, cdst, sizeof cdst)
		|| !varssame(names[form]) || !fpusame(names[form])) {
			fail("%s of %d points about (%d, %d, %d) = %d, want %d, control word %#x",
				names[form], n, ox, oy, oz, c, a, fpucw);
			failed = 1;
		}
	}
	fpucw = 0x037f;
	fpummx = 0;
	for (j = 0; j < 2*nelem(cpus); j++) {
		setcpu(&cpus[j/2]);
		ptrreset(name);
		ptrreset(top);
		varsrnd();
		rndproj();
		n = rndin(1, Npt);
		ox = rndpoint(1);
		oy = rndpoint(1);
		oz = rndpoint(1);
		rndbytes(asrc, sizeof asrc);
		rndlist(asrc + Guard, n, longs, 1, oz);
		memcpy(csrc, asrc, sizeof csrc);
		rndbytes(adst, sizeof adst);
		memcpy(cdst, adst, sizeof cdst);
		x87reset();
		if (j%2 == 0) {
			a = asmp(adst + Guard, asrc + Guard, n, ox, oy, oz);
			memcpy(&p, ptr(name)->ours, sizeof p);
		} else {
			a = asmptop(adst + Guard, asrc + Guard, n, ox, oy, oz);
			memcpy(&p, ptr(top)->ours, sizeof p);
		}
		c = p((TYPE_PT*)(cdst + Guard), (TYPE_VT16*)(csrc + Guard), n, ox, oy, oz);
		chose(name, names, cf, nforms, &cpus[j/2]);
		if (j%2 == 1)
			chose(top, names, cf, nforms, &cpus[j/2]);
		if (!same(&a, &c, sizeof c) || !same(asrc, csrc, sizeof csrc) || !same(adst, cdst, sizeof cdst))
			fail("%s on %s: lists apart", name, cpus[j/2].name);
		varssame(name);
		fpusame(name);
	}
	ptrreset(name);
	ptrreset(top);
	varsback();
}

static void
prli3d(void)
{
	static List *asmf[] = { asm_ProjectList3DI, asm_ProjectList3DF, asm_ProjectList3DMF };
	static CList *cf[] = { ProjectList3DI, ProjectList3DF, ProjectList3DMF };
	static char *names[] = { "ProjectList3DI", "ProjectList3DF", "ProjectList3DMF" };

	lists("ProjectList3D", asmp_ProjectList3D, names, asmf, cf, 3, 0, 1, 6, 4, "ProjectList", asmp_ProjectList);
}

static void
lprli3d(void)
{
	static List *asmf[] = { asm_LongProjectList3DI, asm_LongProjectList3DF, asm_LongProjectList3DMF };
	static CList *cf[] = { LongProjectList3DI, LongProjectList3DF, LongProjectList3DMF };
	static char *names[] = { "LongProjectList3DI", "LongProjectList3DF", "LongProjectList3DMF" };

	lists("LongProjectList3D", asmp_LongProjectList3D, names, asmf, cf, 3, 1, 1, 6, 4,
		"LongProjectList", asmp_LongProjectList);
}

/* ProjectListIso and LongProjectListIso on random lists, states and origins, the game's and any */
static void
prliiso(void)
{
	static List *asmf[] = { asm_ProjectListIso, asm_LongProjectListIso };
	static CList *cf[] = { ProjectListIso, LongProjectListIso };
	static char *names[] = { "ProjectListIso", "LongProjectListIso" };
	uint8_t asrc[Npt*12 + 2*Guard], csrc[Npt*12 + 2*Guard];
	uint8_t adst[Npt*4 + 2*Guard], cdst[Npt*4 + 2*Guard];
	S32 ox, oy, oz, a, c;
	int n, k, form, game;

	varsinit();
	for (k = 0; k < 100000; k++) {
		form = k % 2;
		game = k/2 % 4 != 0;
		varsrnd();
		if (game)
			rndproj();
		n = rndin(1, Npt);
		ox = rndpoint(game);
		oy = rndpoint(game);
		oz = rndpoint(game);
		rndbytes(asrc, sizeof asrc);
		rndlist(asrc + Guard, n, form, game, oz);
		memcpy(csrc, asrc, sizeof csrc);
		rndbytes(adst, sizeof adst);
		memcpy(cdst, adst, sizeof cdst);
		a = asmf[form](adst + Guard, asrc + Guard, n, ox, oy, oz);
		c = cf[form]((TYPE_PT*)(cdst + Guard), (TYPE_VT16*)(csrc + Guard), n, ox, oy, oz);
		if (!same(&a, &c, sizeof c) || !same(asrc, csrc, sizeof csrc) || !same(adst, cdst, sizeof cdst)
		|| !varssame(names[form])) {
			fail("%s of %d points about (%d, %d, %d) = %d, want %d", names[form], n, ox, oy, oz, c, a);
			break;
		}
	}
	varsback();
}

/* Whether the pointer name holds the image's routine asmname and ours the function at f, through same. */
static int
ptris(char *name, char *asmname, const void *f)
{
	int theirs, ours;

	theirs = *(uint32_t*)sym(name) == sym(asmname);
	ours = memcmp(ptr(name)->ours, f, sizeof (VOID_FUNC*)) == 0;
	if (!same(&theirs, &ours, sizeof ours)) {
		fail("%s: ours %s %s, the image's %s", name, ours ? "is" : "is not", asmname, theirs ? "is" : "is not");
		return 0;
	}
	return 1;
}

/* the projections' pointers, which SetProjection and SetIsoProjection set */
static char	*projptrs[] = {
	"LongProjectPoint", "LongRotateProjectPoint", "LongWorldRotateProjectPoint", "ProjectList", "LongProjectList",
};

/*
 * SetProjection and SetIsoProjection on random centres, planes and
 * factors, 0 among them, on each CPU and a 386, under each control word,
 * the projections' pointers cleared before.
 */
static void
proj(void)
{
	static const Cpu i386 = { "386", 1<<16 | 3<<8, 0 };
	Func_LongProjectPoint *lp;
	Func_LongRotateProjectPoint *lrp;
	Func_LongWorldRotateProjectPoint *lwrp;
	Func_ProjectList *pl;
	Func_LongProjectList *lpl;
	const Cpu *cpu;
	S32 v[5];
	size_t i;
	int n, k, iso;

	ptrinit();
	varsinit();
	for (n = 0; n < 40000; n++) {
		iso = n % 2;
		cpu = n/2 % (nelem(cpus) + 1) == nelem(cpus) ? &i386 : &cpus[n/2 % (nelem(cpus) + 1)];
		setcpu(cpu);
		varsrnd();
		for (k = 0; k < 5; k++)
			v[k] = n/2 % 8 == 0 ? rndin(-1, 1) : rndval();
		for (i = 0; i < nelem(projptrs); i++) {
			memset(ptr(projptrs[i])->ours, 0, sizeof (VOID_FUNC*));
			*(uint32_t*)sym(projptrs[i]) = 0;
		}
		fpucw = cws[n/16 % nelem(cws)];
		fpummx = !iso && (cpu->flags & 1<<23) && n/96 % 2 == 1;
		x87reset();
		if (iso) {
			asm_SetIsoProjection(v[0], v[1]);
			SetIsoProjection(v[0], v[1]);
			lp = LongProjectPointIso;
			lwrp = LongWorldRotateProjectPointIso;
			pl = ProjectListIso;
			lpl = LongProjectListIso;
		} else {
			asm_SetProjection(v[0], v[1], v[2], v[3], v[4]);
			SetProjection(v[0], v[1], v[2], v[3], v[4]);
			lp = LongProjectPointInit;
			lwrp = LongWorldRotateProjectPointInit;
			pl = ProjectListInit;
			lpl = LongProjectListInit;
		}
		lrp = LongRotateProjectPointInit;
		k = ptris("LongProjectPoint", iso ? "LongProjectPointIso" : "LongProjectPointInit", &lp);
		k &= ptris("LongRotateProjectPoint", "LongRotateProjectPointInit", &lrp);
		k &= ptris("LongWorldRotateProjectPoint", iso ? "LongWorldRotateProjectPointIso" : "LongWorldRotateProjectPointInit", &lwrp);
		k &= ptris("ProjectList", iso ? "ProjectListIso" : "ProjectListInit", &pl);
		k &= ptris("LongProjectList", iso ? "LongProjectListIso" : "LongProjectListInit", &lpl);
		if (!k || !varssame(iso ? "SetIsoProjection" : "SetProjection") || !fpusame("SetProjection")) {
			fail("%s(%d, %d, %d, %d, %d) on %s", iso ? "SetIsoProjection" : "SetProjection",
				v[0], v[1], v[2], v[3], v[4], cpu->name);
			break;
		}
	}
	fpucw = 0x037f;
	fpummx = 0;
	for (i = 0; i < nelem(projptrs); i++)
		ptrreset(projptrs[i]);
	varsback();
}

/* fn called as aff_obj.asm calls LightList: the matrix in EBX, the lights in EDI, the normals in ESI, their count in ECX */
static void
calllight(uintptr_t fn, const void *m, void *dst, const void *src, S32 n)
{
	Regs r, in;

	regsinit(&r);
	r.ebx = (uint32_t)(uintptr_t)m;
	r.edi = (uint32_t)(uintptr_t)dst;
	r.esi = (uint32_t)(uintptr_t)src;
	r.ecx = (uint32_t)n;
	in = r;
	fpuenter();
	regcall(fn, &r);
	fpuleave();
	regsame("LightList", &r, &in, REBP);
}

/* the light's vector in the camera's frame: any, or of the game's lengths */
static void
rndlight(int game)
{
	S32 v[3];
	int k;

	for (k = 0; k < 3; k++)
		v[k] = game ? rndin(-15360, 15360) : rndval();
	varset32("CameraXLight", v[0]);
	varset32("CameraYLight", v[1]);
	varset32("CameraZLight", v[2]);
}

/*
 * LightListI, F and M on random lists of 0 to 40 normals, matrices and
 * lights, the game's and any, the lists and the guards about them
 * compared, and LightList through Chooser for each CPU.
 */
static void
litlist(void)
{
	static Func_LightList *cf[] = { LightListI, LightListF, LightListM };
	static char *names[] = { "LightListI", "LightListF", "LightListM" };
	uint8_t asrc[Npt*8 + 2*Guard], csrc[Npt*8 + 2*Guard];
	uint8_t adst[Npt*2 + 2*Guard], cdst[Npt*2 + 2*Guard];
	TYPE_MAT a[3], c[3];
	Func_LightList *p;
	int n, k, form, game, failed;
	size_t j;

	ptrinit();
	varsinit();
	failed = 0;
	for (k = 0; k < 90000 && !failed; k++) {
		form = k % 3;
		game = k/3 % 4 != 0;
		varsrnd();
		rndlight(game);
		for (n = 0; n < 3; n++)
			if (game)
				rndgame(&a[n], form);
			else
				rndmat(&a[n], form);
		memcpy(c, a, sizeof c);
		n = k/3 % 8 == 1 ? 0 : rndin(1, Npt);
		rndbytes(asrc, sizeof asrc);
		if (game)
			rndlist(asrc + Guard, n, 0, 1, 0);
		memcpy(csrc, asrc, sizeof csrc);
		rndbytes(adst, sizeof adst);
		memcpy(cdst, adst, sizeof cdst);
		fpucw = cws[k/24 % nelem(cws)];
		x87reset();
		calllight(sym(names[form]), &a[1], adst + Guard, asrc + Guard, n);
		cf[form](&c[1], (S16*)(cdst + Guard), (TYPE_VT16*)(csrc + Guard), n);
		if (!same(adst, cdst, sizeof cdst) || !same(asrc, csrc, sizeof csrc) || !same(a, c, sizeof a)
		|| !varssame(names[form]) || !fpusame(names[form])) {
			fail("%s of %d normals, control word %#x", names[form], n, fpucw);
			failed = 1;
		}
	}
	fpucw = 0x037f;
	for (j = 0; j < nelem(cpus); j++) {
		setcpu(&cpus[j]);
		ptrreset("LightList");
		varsrnd();
		rndlight(1);
		for (n = 0; n < 3; n++)
			rndgame(&a[n], cpuform(&cpus[j]));
		memcpy(c, a, sizeof c);
		n = rndin(1, Npt);
		rndbytes(asrc, sizeof asrc);
		rndlist(asrc + Guard, n, 0, 1, 0);
		memcpy(csrc, asrc, sizeof csrc);
		rndbytes(adst, sizeof adst);
		memcpy(cdst, adst, sizeof cdst);
		x87reset();
		calllight(*(uint32_t*)sym("LightList"), &a[1], adst + Guard, asrc + Guard, n);
		memcpy(&p, ptr("LightList")->ours, sizeof p);
		p(&c[1], (S16*)(cdst + Guard), (TYPE_VT16*)(csrc + Guard), n);
		if (chose("LightList", names, cf, 3, &cpus[j]) && !same(adst, cdst, sizeof cdst))
			fail("LightList on %s: lights apart", cpus[j].name);
		varssame("LightList");
		fpusame("LightList");
	}
	ptrreset("LightList");
	varsback();
}

/* rotlisti.c's patched code */
extern S32	patch_Delta0, patch_Delta1, patch_Delta2;
extern S32	patch_M11, patch_M12, patch_M13, patch_M21, patch_M23, patch_M22_M32;
extern S32	patch_M31, patch_M32, patch_M33, patch_MTX, patch_MTY, patch_MTZ;
extern uintptr_t	patch_End;

/*
 * Whether the code the assembly patched holds what ours do, each site at
 * its label's offset, the end as its distance from Dst, ad the image's
 * and cd ours.
 */
static int
patches(char *what, const void *ad, const void *cd)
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
	uint32_t a, c;
	size_t i;
	int ok;

	ok = 1;
	for (i = 0; i < nelem(sites); i++) {
		memcpy(&a, (const uint8_t*)sym(sites[i].label) + sites[i].off, 4);
		c = (uint32_t)*sites[i].ours;
		if (!same(&a, &c, sizeof c)) {
			fail("%s: %s %#x, want %#x", what, sites[i].label, c, a);
			ok = 0;
		}
	}
	memcpy(&a, (const uint8_t*)sym("patch_End") + 2, 4);
	a -= (uint32_t)(uintptr_t)ad;
	c = (uint32_t)(patch_End - (uintptr_t)cd);
	if (!same(&a, &c, sizeof c)) {
		fail("%s: patch_End Dst plus %#x, want %#x", what, c, a);
		ok = 0;
	}
	return ok;
}

typedef void List4(const void*, const void*, const void*, S32);
typedef void CList4(TYPE_MAT*, TYPE_VT16*, TYPE_VT16*, S32);

/*
 * RotateListI and RotTransListI, F and M on random matrices, any and the
 * game's, and lists of 1 to 40 points, the destination apart from the
 * source, before it, or the source itself, the lists and the guards
 * about them compared, and the code the integers' forms patch. The
 * integers' forms for a count of 0 or less ours alone, M for a count of
 * 0 both, which its assembly returns from. And RotTransList through
 * Chooser for each CPU.
 */
static void
rotrali(void)
{
	static List4 *asmf[] = { asm_RotateListI, asm_RotTransListI, asm_RotTransListF, asm_RotTransListM };
	static CList4 *cf[] = { RotateListI, RotTransListI, RotTransListF, RotTransListM };
	static char *names[] = { "RotateListI", "RotTransListI", "RotTransListF", "RotTransListM" };
	static uint8_t abuf[3*Npt*8 + 2*Guard], cbuf[3*Npt*8 + 2*Guard];
	TYPE_MAT a[3], c[3];
	CList4 *p;
	int n, k, form, game, so, dof, failed;
	size_t j;

	ptrinit();
	varsinit();
	failed = 0;
	for (k = 0; k < 100000 && !failed; k++) {
		form = k % 4;
		game = k/4 % 4 != 0;
		varsrnd();
		for (n = 0; n < 3; n++)
			if (game)
				rndgame(&a[n], form == 2 ? 1 : form == 3 ? 2 : 0);
			else
				rndmat(&a[n], form == 2 ? 1 : form == 3 ? 2 : 0);
		memcpy(c, a, sizeof c);
		n = k/4 % 16 == 1 ? -rndin(0, 2) : rndin(1, Npt);
		rndbytes(abuf, sizeof abuf);
		memcpy(cbuf, abuf, sizeof cbuf);
		so = Guard + Npt*8;
		switch (k/4 % 3) {
		case 0:
			dof = Guard + 2*Npt*8;
			break;
		case 1:
			dof = Guard;
			break;
		default:
			dof = so;
			break;
		}
		fpucw = cws[k/192 % nelem(cws)];
		x87reset();
		if (n < 0 || (n == 0 && form != 3)) {
			if (form < 2)
				cf[form](&c[1], (TYPE_VT16*)(cbuf + dof), (TYPE_VT16*)(cbuf + so), n);
			continue;
		}
		asmf[form](&a[1], abuf + dof, abuf + so, n);
		cf[form](&c[1], (TYPE_VT16*)(cbuf + dof), (TYPE_VT16*)(cbuf + so), n);
		if (!same(abuf, cbuf, sizeof cbuf) || !same(a, c, sizeof a) || !varssame(names[form])
		|| !fpusame(names[form]) || (form < 2 && !patches(names[form], abuf + dof, cbuf + dof))) {
			fail("%s of %d points, Dst at %d and Src at %d, control word %#x", names[form], n, dof, so, fpucw);
			failed = 1;
		}
	}
	fpucw = 0x037f;
	for (j = 0; j < nelem(cpus); j++) {
		setcpu(&cpus[j]);
		ptrreset("RotTransList");
		varsrnd();
		for (n = 0; n < 3; n++)
			rndgame(&a[n], cpuform(&cpus[j]));
		memcpy(c, a, sizeof c);
		n = rndin(1, Npt);
		rndbytes(abuf, sizeof abuf);
		memcpy(cbuf, abuf, sizeof cbuf);
		x87reset();
		asmp_RotTransList(&a[1], abuf + Guard, abuf + Guard + Npt*8, n);
		memcpy(&p, ptr("RotTransList")->ours, sizeof p);
		p(&c[1], (TYPE_VT16*)(cbuf + Guard), (TYPE_VT16*)(cbuf + Guard + Npt*8), n);
		if (chose("RotTransList", names + 1, cf + 1, 3, &cpus[j]) && !same(abuf, cbuf, sizeof cbuf))
			fail("RotTransList on %s: lists apart", cpus[j].name);
		varssame("RotTransList");
		fpusame("RotTransList");
	}
	ptrreset("RotTransList");
	varsback();
}

/*
 * The library's state for the tests of the code that calls it, aobj.c's
 * of aff_obj.asm: both sides' as they start, taken once and set back,
 * a variable set or all compared, and ours alone, the code the
 * integers' lists patch among it, kept and put back about a run of
 * ours.
 */
void
a3dstart(void)
{
	ptrinit();
	varsinit();
}

void
a3dback(void)
{
	size_t i;

	for (i = 0; i < nelem(ptrs); i++)
		ptrreset(ptrs[i].name);
	varsback();
}

void
a3dset(char *name, const void *v, size_t n)
{
	varset(name, v, n);
}

int
a3dsame(char *what)
{
	return varssame(what);
}

void
a3dours(int keep)
{
	static uint8_t v[1024], p[nelem(ptrs)][sizeof (VOID_FUNC*)];
	static S32 s[15];
	static uintptr_t end;
	S32 *sites[15];
	size_t i, o;

	sites[0] = &patch_Delta0;
	sites[1] = &patch_Delta1;
	sites[2] = &patch_Delta2;
	sites[3] = &patch_M11;
	sites[4] = &patch_M12;
	sites[5] = &patch_M13;
	sites[6] = &patch_M21;
	sites[7] = &patch_M22_M32;
	sites[8] = &patch_M23;
	sites[9] = &patch_M31;
	sites[10] = &patch_M32;
	sites[11] = &patch_M33;
	sites[12] = &patch_MTX;
	sites[13] = &patch_MTY;
	sites[14] = &patch_MTZ;
	for (i = 0, o = 0; i < nelem(vars); o += vars[i++].n)
		if (keep)
			memcpy(v + o, vars[i].ours, vars[i].n);
		else
			memcpy(vars[i].ours, v + o, vars[i].n);
	for (i = 0; i < nelem(ptrs); i++)
		if (keep)
			memcpy(p[i], ptrs[i].ours, sizeof p[i]);
		else
			memcpy(ptrs[i].ours, p[i], sizeof p[i]);
	for (i = 0; i < nelem(sites); i++)
		if (keep)
			s[i] = *sites[i];
		else
			*sites[i] = s[i];
	if (keep)
		end = patch_End;
	else
		patch_End = end;
}

Test a3dtests[] = {
	{ "tables", tables, NULL },
	{ "mulmat", mulmat, NULL },
	{ "copymat", copymat, NULL },
	{ "imattra", imattra, NULL },
	{ "imatstd", imatstd, NULL },
	{ "imat3ds", imat3ds, NULL },
	{ "imat", imat, NULL },
	{ "lrot3d", lrot3d, NULL },
	{ "rot3d", rot3d, NULL },
	{ "lirot3d", lirot3d, NULL },
	{ "irot3d", irot3d, NULL },
	{ "lrot2d", lrot2d, NULL },
	{ "rot2d", rot2d, NULL },
	{ "distance", distance, NULL },
	{ "getang2d", getang2d, NULL },
	{ "getang3d", getang3d, NULL },
	{ "rotmat", rotmat, NULL },
	{ "rotvect", rotvect, NULL },
	{ "light", light, NULL },
	{ "camera", camera, NULL },
	{ "lproj3d", lproj3d, NULL },
	{ "lprojiso", lprojiso, NULL },
	{ "lrpro3d", lrpro3d, NULL },
	{ "lrprois", lrprois, NULL },
	{ "lrpro", lrpro, NULL },
	{ "prli3d", prli3d, NULL },
	{ "lprli3d", lprli3d, NULL },
	{ "prliiso", prliiso, NULL },
	{ "proj", proj, NULL },
	{ "litlist", litlist, NULL },
	{ "rotrali", rotrali, NULL },
	{ "sqr", sqr, NULL },
};
int na3dtests = nelem(a3dtests);
