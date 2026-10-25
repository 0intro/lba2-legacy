#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <anim.h>
#include <system/timerdos.h>
#include <3d/datamat.h>
#include <3d/camera.h>
#include <3d/imatstd.h>
#include <3d/rot3d.h>
#include <3d/mulmat.h>
#include "abi.h"
#include "asmoracle.h"
#include "thunks.h"

/*
 * The tests of lib386/anim's assembly:
 *
 *	anim	ObjectClear, ObjectInitBody, ObjectInitTexture,
 *		ObjectInitAnim, ObjectSetFrame, ObjectSetInterFrame,
 *		ObjectSetInterDep and ObjectSetInterAnim on objects run
 *		through random animations in random turns, the clock moved
 *		on or anywhere, the state, the interpolator and the next
 *		frame's number random, at times the fields the routines set
 *		or count by too, TransFctAnim none or a number's translation,
 *		each object's life on a CPU of cpus and under a control word
 *		of cws, the objects, the buffer of frames and its pointers
 *		and the calls of TransFctAnim compared after each call, and
 *		after a move MatrixLib2, X0, Y0, Z0 and the 387
 *	initobj	InitObjects on random buffers, sizes and translations, on
 *		none where it holds one, and on none where it holds none,
 *		the image's malloc_ and atexit_ stood in for
 *	animdata
 *		anim's turns on the animations of ANIM.HQR and the bodies of
 *		BODY.HQR
 */

enum
{
	Guard = 4096,	/* bytes about the buffers of frames, which a frame may run into */
	Nframes = 1<<14,	/* the bytes of a buffer of frames */
	Npool = 8<<20,	/* the bytes of the animations and bodies */
	Nanims = 4096,	/* the animations and bodies of the pool */
	Header = 8,	/* an animation's words before its frames, and a frame's before its groups */
	Group = 8,
	Maxgroups = 31,	/* the groups an object holds, the first apart */
	Tail = 16384,	/* the random bytes after a random animation, which a move past its last frame reads */
};

static const uint32_t	Top = (uint32_t)1<<31;	/* the mark of an address in a word of canon's */

extern U8	*Lib3DBufferAnim, *EndLib3DBufferAnim, *PtrLib3DBufferAnim;
extern Func_TransNumPtr	*TransFctAnim, *TransFctBody;

static uint8_t	*pool;	/* the animations and bodies, apart and alike for both sides */
static size_t	npool;
static int	nanims;
static uint8_t	*anims[Nanims];	/* each in the pool */
uint32_t	animwords[Nanims];	/* their addresses as the image's code reads them */
static int	animgroups[Nanims];
static int	animframes[Nanims];
static int	body0, nbodies;	/* the bodies of the pool, after its animations */
static int	wildframes;	/* whether moves take NextFrame at random, past an animation's last frame too */

/* the buffers of frames, the image's and ours, Guard bytes about each, below 2 GB */
static uint8_t	*abuf, *cbuf;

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

/* the calls of TransFctAnim, the image's and ours */
uint32_t	transcalls[2];

/* The address of the animation numbered num, ours: TransFctAnim's. */
static void*
transanimc(S32 num)
{
	transcalls[1]++;
	return anims[num];
}

/*
 * transanim: the image's TransFctAnim, ESI an animation's number made
 * its address, as the game's GivePtrAnim makes it, the call counted.
 * mallocstub and atexitstub stand in for the image's malloc_, which
 * gives stubbuf and keeps the size asked in stubsize, and atexit_,
 * which keeps the function in stubexit. A replay runs no image: there
 * they stand in alone.
 */
void	transanim(void);
void	mallocstub(void);
void	atexitstub(void);
uint32_t	stubbuf, stubsize, stubexit;
#ifndef REPLAY
__asm__(
	".text\n"
	".globl transanim\n"
	"transanim:\n"
	"	incl transcalls\n"
	"	movl animwords(,%esi,4), %esi\n"
	"	ret\n"
	".globl mallocstub\n"
	"mallocstub:\n"
	"	movl %eax, stubsize\n"
	"	movl stubbuf, %eax\n"
	"	ret\n"
	".globl atexitstub\n"
	"atexitstub:\n"
	"	movl %eax, stubexit\n"
	"	xorl %eax, %eax\n"
	"	ret\n"
);
#else
void
transanim(void)
{
}

void
mallocstub(void)
{
}

void
atexitstub(void)
{
}
#endif

/* a function's address as the thunks take a pointer */
static const void*
fnword(void (*f)(void))
{
	return (const void*)(uintptr_t)f;
}

/* the image's 32 bits at symbol name */
static uint32_t*
img(char *name)
{
	return (uint32_t*)sym(name);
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

/* The n bytes at p added to the pool, tail random bytes after them, its number returned. */
static int
addanim(const uint8_t *p, size_t n, size_t tail)
{
	uint8_t *a;

	if (pool == NULL && (pool = malloc(Npool)) == NULL) {
		fail("no memory for the animations");
		exit(2);
	}
	if (nanims == Nanims || npool + n + tail > Npool) {
		fail("the animations pass the pool");
		exit(2);
	}
	a = pool + npool;
	memcpy(a, p, n);
	rndfill(a + n, tail);
	npool += n + tail;
	anims[nanims] = a;
	animwords[nanims] = (uint32_t)(uintptr_t)a;
	animframes[nanims] = a[0] | a[1]<<8;
	animgroups[nanims] = a[2] | a[3]<<8;
	return nanims++;
}

/* a group's three words at p, each an edge of a word or of an angle of 12 bits */
static void
rndedges(uint8_t *p)
{
	static const uint16_t edges[] = { 0, 1, 0x7ff, 0x800, 0x801, 0xfff, 0x1000, 0x7fff, 0x8000, 0xf800, 0xffff };
	uint16_t v;
	int i;

	for (i = 0; i < 3; i++) {
		v = edges[rnd() % nelem(edges)];
		p[2*i] = (uint8_t)v;
		p[2*i + 1] = (uint8_t)(v >> 8);
	}
}

/*
 * A random animation added to the pool: up to 20 frames of up to
 * Maxgroups groups, its times short mostly, its groups of either type,
 * their words at the edges at times.
 */
static void
rndanim(void)
{
	static uint8_t a[Header + 20*(Header + Maxgroups*Group)];
	uint8_t *p;
	int frames, groups, f, g;

	frames = rndin(1, 20);
	groups = rndin(1, Maxgroups);
	rndfill(a, Header);
	a[0] = (uint8_t)frames;
	a[1] = 0;
	a[2] = (uint8_t)groups;
	a[3] = 0;
	f = rndin(0, frames - 1);
	a[4] = (uint8_t)f;
	a[5] = 0;
	p = a + Header;
	for (f = 0; f < frames; f++) {
		rndfill(p, Header + groups*Group);
		if (rnd() % 4 != 0) {
			p[0] = (uint8_t)rndin(1, 200);
			p[1] = 0;
		}
		for (g = 0; g < groups; g++) {
			if (rnd() % 8 == 0)
				continue;
			p[Header + g*Group] = (uint8_t)(rnd() % 2);
			p[Header + g*Group + 1] = 0;
			if (rnd() % 4 == 0)
				rndedges(p + Header + g*Group + 2);
		}
		p += Header + groups*Group;
	}
	addanim(a, (size_t)(p - a), Tail);
}

/* a pointer field of an object as a word: within the pool its offset, marked, else its low 32 bits */
static uint32_t
ptrword(uintptr_t v)
{
	if (v >= (uintptr_t)pool && v < (uintptr_t)pool + Npool)
		return Top | (uint32_t)(v - (uintptr_t)pool);
	return (uint32_t)v;
}

/*
 * The fields of an object as words, those that hold addresses as
 * offsets, so that a replay on another host digests the same: the
 * frame it left within its buffer of frames buf, or the pool.
 */
static void
canon(const T_OBJ_3D *o, const uint8_t *buf, uint32_t *w)
{
	const T_GROUP_INFO *g;
	uintptr_t last;
	int i;

	*w++ = (uint32_t)o->X;
	*w++ = (uint32_t)o->Y;
	*w++ = (uint32_t)o->Z;
	*w++ = (uint32_t)o->Alpha;
	*w++ = (uint32_t)o->Beta;
	*w++ = (uint32_t)o->Gamma;
	*w++ = ptrword((uintptr_t)o->Body.Ptr);
	*w++ = ptrword((uintptr_t)o->NextBody.Ptr);
	*w++ = ptrword((uintptr_t)o->Anim.Ptr);
	*w++ = ptrword((uintptr_t)o->Texture);
	*w++ = ptrword((uintptr_t)o->NextTexture);
	*w++ = o->LastOfsIsPtr;
	*w++ = (uint32_t)o->LastFrame;
	last = o->LastOfsFrame;
	if (o->LastOfsIsPtr == 1)
		last = Top | (uint32_t)(last - (uint32_t)(uintptr_t)buf);
	*w++ = (uint32_t)last;
	*w++ = o->LastTimer;
	*w++ = o->LastNbGroups;
	*w++ = (uint32_t)o->NextFrame;
	*w++ = o->NextOfsFrame;
	*w++ = o->NextTimer;
	*w++ = o->NextNbGroups;
	*w++ = (uint32_t)o->LoopFrame;
	*w++ = o->LoopOfsFrame;
	*w++ = o->NbFrames;
	*w++ = (uint32_t)o->LastAnimStepX;
	*w++ = (uint32_t)o->LastAnimStepY;
	*w++ = (uint32_t)o->LastAnimStepZ;
	*w++ = (uint32_t)o->LastAnimStepAlpha;
	*w++ = (uint32_t)o->LastAnimStepBeta;
	*w++ = (uint32_t)o->LastAnimStepGamma;
	*w++ = o->Interpolator;
	*w++ = o->Time;
	*w++ = o->Status;
	*w++ = o->Master;
	*w++ = o->NbGroups;
	for (i = 0, g = o->CurrentFrame; i < 30; i++, g++) {
		*w++ = (uint16_t)g->Type | (uint32_t)(uint16_t)g->Alpha << 16;
		*w++ = (uint16_t)g->Beta | (uint32_t)(uint16_t)g->Gamma << 16;
	}
}

enum
{
	Ncanon = 34 + 60,	/* canon's words */
};

/* the names of canon's first 34 words, for a failure */
static char	*fields[] = {
	"X", "Y", "Z", "Alpha", "Beta", "Gamma", "Body", "NextBody", "Anim", "Texture", "NextTexture",
	"LastOfsIsPtr", "LastFrame", "LastOfsFrame", "LastTimer", "LastNbGroups", "NextFrame",
	"NextOfsFrame", "NextTimer", "NextNbGroups", "LoopFrame", "LoopOfsFrame", "NbFrames",
	"LastAnimStepX", "LastAnimStepY", "LastAnimStepZ", "LastAnimStepAlpha", "LastAnimStepBeta",
	"LastAnimStepGamma", "Interpolator", "Time", "Status", "Master", "NbGroups",
};

/* the pointers of the buffer of frames as offsets from its start: the image's, or ours */
static void
bufwords(uint32_t *w, int theirs)
{
	if (theirs) {
		w[0] = *img("Lib3DBufferAnim") - (uint32_t)(uintptr_t)(abuf + Guard);
		w[1] = *img("EndLib3DBufferAnim") - (uint32_t)(uintptr_t)(abuf + Guard);
		w[2] = *img("PtrLib3DBufferAnim") - (uint32_t)(uintptr_t)(abuf + Guard);
		return;
	}
	w[0] = (uint32_t)(Lib3DBufferAnim - (cbuf + Guard));
	w[1] = (uint32_t)(EndLib3DBufferAnim - (cbuf + Guard));
	w[2] = (uint32_t)(PtrLib3DBufferAnim - (cbuf + Guard));
}

/*
 * Whether the objects agree, and where buf is set the buffers of frames
 * and their pointers, the first apart reported.
 */
static int
objsame(T_OBJ_3D *a, T_OBJ_3D *c, char *what, int buf)
{
	uint32_t aw[Ncanon], cw[Ncanon], ab[3], cb[3];
	int i;

	canon(a, abuf + Guard, aw);
	canon(c, cbuf + Guard, cw);
	if (!same(aw, cw, sizeof cw)) {
		for (i = 0; aw[i] == cw[i]; i++)
			;
		if (i < (int)nelem(fields))
			fail("%s: %s %#x, want %#x", what, fields[i], cw[i], aw[i]);
		else
			fail("%s: CurrentFrame's word %d %#x, want %#x", what, i - (int)nelem(fields), cw[i], aw[i]);
		return 0;
	}
	if (!same(&transcalls[0], &transcalls[1], sizeof transcalls[1])) {
		fail("%s: TransFctAnim called %u times, want %u", what, transcalls[1], transcalls[0]);
		return 0;
	}
	if (!buf)
		return 1;
	if (!same(abuf, cbuf, Nframes + 2*Guard)) {
		for (i = 0; abuf[i] == cbuf[i]; i++)
			;
		fail("%s: the buffer of frames' byte %d %#x, want %#x", what, i - Guard, cbuf[i], abuf[i]);
		return 0;
	}
	bufwords(ab, 1);
	bufwords(cb, 0);
	if (!same(ab, cb, sizeof cb)) {
		fail("%s: the buffer of frames' pointers %#x %#x %#x, want %#x %#x %#x", what,
			cb[0], cb[1], cb[2], ab[0], ab[1], ab[2]);
		return 0;
	}
	return 1;
}

/*
 * The buffers of frames set anew, random and alike, through InitObjects
 * on both sides, TransFctAnim the number's translation where trans is
 * set, else none: small at times, so that the frames start over often,
 * their sizes of every remainder by 8, so that a frame's end meets
 * EndLib3DBufferAnim.
 */
static void
setbuffers(int trans)
{
	U32 size;

	if (abuf == NULL) {
		abuf = lowalloc(Nframes + 2*Guard);
		cbuf = lowalloc(Nframes + 2*Guard);
	}
	if (rnd() % 2 == 0)
		size = (U32)rndin(300, 2048);
	else
		size = (U32)rndin(Nframes - 64, Nframes);
	rndfill(abuf, Nframes + 2*Guard);
	memcpy(cbuf, abuf, Nframes + 2*Guard);
	if (trans) {
		asm_InitObjects(abuf + Guard, size, NULL, fnword(transanim));
		InitObjects(cbuf + Guard, size, NULL, transanimc);
	} else {
		asm_InitObjects(abuf + Guard, size, NULL, NULL);
		InitObjects(cbuf + Guard, size, NULL, NULL);
	}
}

/* the clock alike on both sides */
static void
settimer(U32 t)
{
	TimerRefHR = t;
	*img("TimerRefHR") = t;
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

/* the image's words of the state Animstate keeps */
static char	*statenames[] = {
	"Lib3DBufferAnim", "EndLib3DBufferAnim", "PtrLib3DBufferAnim", "TransFctBody", "TransFctAnim",
	"TimerRefHR", "InitMatrixStd", "RotatePoint", "X0", "Y0", "Z0",
};

/*
 * The state of the libraries the tests set, kept and put back on both
 * sides: the buffer of frames and its pointers, the translations, the
 * clock, InitMatrixStd and RotatePoint as they start, before their
 * forms are chosen, the matrix and point they write, the CPU and the
 * 387's control word.
 */
typedef struct Animstate Animstate;

struct Animstate
{
	U8	*buf, *end, *ptr;
	Func_TransNumPtr	*body, *anim;
	U32	timer;
	Func_InitMatrix	*imat;
	Func_RotatePoint	*rot;
	S32	x0, y0, z0;
	TYPE_MAT	mat, amat;
	uint32_t	sig, flags;
	uint16_t	cw;
	uint32_t	a[nelem(statenames)];
};

static Animstate	kept;

static void
animkeep(void)
{
	size_t i;

	transcalls[0] = 0;
	transcalls[1] = 0;
	kept.buf = Lib3DBufferAnim;
	kept.end = EndLib3DBufferAnim;
	kept.ptr = PtrLib3DBufferAnim;
	kept.body = TransFctBody;
	kept.anim = TransFctAnim;
	kept.timer = TimerRefHR;
	kept.imat = InitMatrixStd;
	kept.rot = RotatePoint;
	kept.x0 = X0;
	kept.y0 = Y0;
	kept.z0 = Z0;
	kept.mat = MatrixLib2;
	memcpy(&kept.amat, (void*)sym("MatrixLib2"), sizeof kept.amat);
	memcpy(&kept.sig, (void*)sym("ProcessorSignature"), 4);
	memcpy(&kept.flags, (void*)sym("ProcessorFeatureFlags"), 4);
	kept.cw = fpucw;
	for (i = 0; i < nelem(statenames); i++)
		kept.a[i] = *img(statenames[i]);
}

static void
animback(void)
{
	size_t i;

	Lib3DBufferAnim = kept.buf;
	EndLib3DBufferAnim = kept.end;
	PtrLib3DBufferAnim = kept.ptr;
	TransFctBody = kept.body;
	TransFctAnim = kept.anim;
	TimerRefHR = kept.timer;
	InitMatrixStd = kept.imat;
	RotatePoint = kept.rot;
	X0 = kept.x0;
	Y0 = kept.y0;
	Z0 = kept.z0;
	MatrixLib2 = kept.mat;
	memcpy((void*)sym("MatrixLib2"), &kept.amat, sizeof kept.amat);
	setcpu(kept.sig, kept.flags);
	fpucw = kept.cw;
	for (i = 0; i < nelem(statenames); i++)
		*img(statenames[i]) = kept.a[i];
}

/*
 * The CPU cpu on both sides, InitMatrixStd and RotatePoint set back to
 * their start, so that their next calls choose their forms for it.
 */
static void
setforms(const Cpu *cpu)
{
	setcpu(cpu->sig, cpu->flags);
	InitMatrixStd = kept.imat;
	RotatePoint = kept.rot;
	*img("InitMatrixStd") = kept.a[6];
	*img("RotatePoint") = kept.a[7];
}

/* a random body or texture: a body of the pool where it holds any, a small number, or -1 */
static void*
rndthing(void)
{
	switch (rnd() % 4) {
	case 0:
		return (void*)(intptr_t)-1;
	case 1:
		if (nbodies > 0)
			return anims[body0 + rndin(0, nbodies - 1)];
		/* fall through */
	default:
		return (void*)(uintptr_t)rndin(0, 1000);
	}
}

/* an animation for ObjectInitAnim: its address, or its number where TransFctAnim translates */
static void*
animarg(int k, int trans)
{
	if (trans)
		return (void*)(uintptr_t)k;
	return anims[k];
}

/* Whether MatrixLib2, X0, Y0 and Z0 agree, which a move writes. */
static int
movesame(char *what)
{
	uint32_t aw[3], cw[3];

	if (!same((void*)sym("MatrixLib2"), &MatrixLib2, sizeof MatrixLib2)) {
		fail("%s: MatrixLib2 apart", what);
		return 0;
	}
	aw[0] = *img("X0");
	aw[1] = *img("Y0");
	aw[2] = *img("Z0");
	cw[0] = (uint32_t)X0;
	cw[1] = (uint32_t)Y0;
	cw[2] = (uint32_t)Z0;
	if (!same(aw, cw, sizeof cw)) {
		fail("%s: X0, Y0, Z0 %#x %#x %#x, want %#x %#x %#x", what, cw[0], cw[1], cw[2], aw[0], aw[1], aw[2]);
		return 0;
	}
	return 1;
}

/*
 * A move of the image's a and ours c, by ObjectSetInterAnim where anim
 * is set, else ObjectSetInterDep: whether they agree after it, the
 * status they return, MatrixLib2, X0, Y0, Z0 and the 387 too. At times
 * NextFrame is random, where wildframes is set, and ours moves past a
 * next frame of time 0 that the clock lies behind, where the assembly
 * faults and the C takes the frame for reached, the image's from the
 * same frame at the clock, which the assembly takes for reached.
 */
static int
move(T_OBJ_3D *a, T_OBJ_3D *c, int anim)
{
	S32 ra, rc;
	U32 t;
	char *what;

	what = anim ? "ObjectSetInterAnim" : "ObjectSetInterDep";
	if (wildframes && rnd() % 8 == 0) {
		c->NextFrame = (S32)rnd();
		a->NextFrame = c->NextFrame;
	}
	if (TimerRefHR > c->Time && rnd() % 16 == 0) {
		t = TimerRefHR + (U32)rndin(1, 1000);
		c->LastTimer = t;
		c->NextTimer = t;
		a->LastTimer = TimerRefHR;
		a->NextTimer = TimerRefHR;
		what = anim ? "ObjectSetInterAnim behind a frame of time 0" : "ObjectSetInterDep behind a frame of time 0";
	}
	mmxsync();
	x87reset();
	if (anim) {
		ra = asm_ObjectSetInterAnim(a);
		rc = ObjectSetInterAnim(c);
	} else {
		ra = asm_ObjectSetInterDep(a);
		rc = ObjectSetInterDep(c);
	}
	if (!objsame(a, c, what, 0))
		return 0;
	if (!same(&ra, &rc, sizeof rc)) {
		fail("%s: returned %d, want %d", what, rc, ra);
		return 0;
	}
	return movesame(what) && fpusame(what);
}

/*
 * The fields of a and c that the routines set without reading them, or
 * read as numbers and counts, made random and alike: the frames'
 * numbers, the steps, Master, LastNbGroups, NbGroups and NextNbGroups
 * from 1 to Maxgroups where the object has an animation, and
 * LastOfsIsPtr where it holds no frame.
 */
static void
rndstate(T_OBJ_3D *a, T_OBJ_3D *c)
{
	c->LastFrame = (S32)rnd();
	c->NextFrame = (S32)rnd();
	c->LastAnimStepX = (S32)rnd();
	c->LastAnimStepY = (S32)rnd();
	c->LastAnimStepZ = (S32)rnd();
	c->LastAnimStepAlpha = (S32)rnd();
	c->LastAnimStepBeta = (S32)rnd();
	c->LastAnimStepGamma = (S32)rnd();
	c->Master = rnd();
	c->LastNbGroups = rnd();
	if (c->NbGroups != 0) {
		c->NbGroups = (U32)rndin(1, Maxgroups);
		c->NextNbGroups = (U32)rndin(1, Maxgroups);
	}
	if (c->LastOfsFrame == 0)
		c->LastOfsIsPtr = rnd();
	a->LastFrame = c->LastFrame;
	a->NextFrame = c->NextFrame;
	a->LastAnimStepX = c->LastAnimStepX;
	a->LastAnimStepY = c->LastAnimStepY;
	a->LastAnimStepZ = c->LastAnimStepZ;
	a->LastAnimStepAlpha = c->LastAnimStepAlpha;
	a->LastAnimStepBeta = c->LastAnimStepBeta;
	a->LastAnimStepGamma = c->LastAnimStepGamma;
	a->Master = c->Master;
	a->LastNbGroups = c->LastNbGroups;
	a->NbGroups = c->NbGroups;
	a->NextNbGroups = c->NextNbGroups;
	a->LastOfsIsPtr = c->LastOfsIsPtr;
}

/*
 * One turn of an object's life, the same on the image's a and ours c,
 * from the animations first to first+n: whether they agree after it.
 * A turn is random: a clear, a body or a texture, a new animation, a
 * frame, a step between frames from a random state and interpolator,
 * or a move, the clock moved on or anywhere, and where wildframes is
 * set rndstate's fields random at times before.
 */
static int
turn(T_OBJ_3D *a, T_OBJ_3D *c, int first, int n, int trans)
{
	void *v;
	U32 frame, status, interp;
	int k;

	if (wildframes && rnd() % 8 == 0)
		rndstate(a, c);
	switch (rnd() % 4) {
	case 0:
		settimer(rnd());
		break;
	case 1:
	case 2:
		settimer(TimerRefHR + (U32)rndin(0, 300));
		break;
	}
	switch (rnd() % 12) {
	case 0:
		if (rnd() % 4 != 0)
			return 1;
		asm_ObjectClear(a);
		ObjectClear(c);
		return objsame(a, c, "ObjectClear", 0);
	case 1:
		v = rndthing();
		asm_ObjectInitBody(a, v);
		ObjectInitBody(c, v);
		return objsame(a, c, "ObjectInitBody", 0);
	case 2:
		v = rndthing();
		asm_ObjectInitTexture(a, v);
		ObjectInitTexture(c, v);
		return objsame(a, c, "ObjectInitTexture", 0);
	case 3:
	case 4:
		k = first + rndin(0, n - 1);
		v = animarg(k, trans);
		asm_ObjectInitAnim(a, v);
		ObjectInitAnim(c, v);
		return objsame(a, c, "ObjectInitAnim", 1);
	case 5:
		if (c->NbGroups == 0)
			return 1;
		frame = c->NbFrames == 0 ? 0 : (U32)rndin(0, (S32)c->NbFrames);
		if (rnd() % 8 == 0)
			frame = rnd();
		asm_ObjectSetFrame(a, frame);
		ObjectSetFrame(c, frame);
		return objsame(a, c, "ObjectSetFrame", 0);
	case 6:
	case 7:
		if (c->NbGroups == 0)
			return 1;
		status = rnd() & 15;
		interp = (U32)rndin(0, 0x10000);
		if (rnd() % 8 == 0)
			interp = rnd();
		a->Status = c->Status = status;
		a->Interpolator = c->Interpolator = interp;
		asm_ObjectSetInterFrame(a);
		ObjectSetInterFrame(c);
		return objsame(a, c, "ObjectSetInterFrame", 0);
	default:
		if (c->NbGroups == 0)
			return 1;
		return move(a, c, rnd() % 2);
	}
}

/*
 * An object's life: turns of both from a clear object at a random place
 * and angles, on a random CPU of cpus and control word of cws.
 */
static int
life(int turns, int first, int n, int trans)
{
	T_OBJ_3D a, c;
	const Cpu *cpu;
	int t;

	cpu = &cpus[rnd() % nelem(cpus)];
	setforms(cpu);
	fpucw = cws[rnd() % nelem(cws)];
	memset(&a, 0, sizeof a);
	memset(&c, 0, sizeof c);
	asm_ObjectClear(&a);
	ObjectClear(&c);
	c.X = (S32)rnd();
	c.Y = (S32)rnd();
	c.Z = (S32)rnd();
	c.Alpha = rndin(-8192, 8191);
	c.Beta = rndin(-8192, 8191);
	c.Gamma = rndin(-8192, 8191);
	a.X = c.X;
	a.Y = c.Y;
	a.Z = c.Z;
	a.Alpha = c.Alpha;
	a.Beta = c.Beta;
	a.Gamma = c.Gamma;
	for (t = 0; t < turns; t++) {
		if (!turn(&a, &c, first, n, trans)) {
			fprintf(stderr, "\tturn %d of an object's life over the animations %d to %d,"
				" TransFctAnim %s, on %s, control word %#x\n",
				t, first, first + n - 1, trans ? "set" : "none", cpu->name, fpucw);
			return 0;
		}
	}
	return 1;
}

static void
anim(void)
{
	int n, k;

	animkeep();
	npool = 0;
	nanims = 0;
	nbodies = 0;
	for (k = 0; k < 64; k++)
		rndanim();
	wildframes = 1;
	for (n = 0; n < 2000; n++) {
		if (n % 10 == 0)
			setbuffers(n % 200 >= 100);
		if (!life(rndin(1, 60), 0, nanims, n % 200 >= 100))
			break;
	}
	wildframes = 0;
	animback();
}

/*
 * The 5 bytes at the image's routine name made a jump to stub, those
 * they held kept in old, or put back from old where stub is NULL.
 */
static void
divert(char *name, void (*stub)(void), uint8_t *old)
{
	uint8_t *p;
	uint32_t rel;

	p = (uint8_t*)sym(name);
	if (stub == NULL) {
		memcpy(p, old, 5);
		return;
	}
	memcpy(old, p, 5);
	rel = (uint32_t)(uintptr_t)stub - (uint32_t)(uintptr_t)(p + 5);
	p[0] = 0xe9;
	memcpy(p + 1, &rel, 4);
}

/*
 * InitObjects on no buffer where it holds none: the image's takes one
 * of malloc_, here mallocstub's, and leaves ClearObjects to atexit_,
 * here atexitstub's, ours of malloc and atexit. Whether the buffers'
 * pointers agree, from each one's start, and the size each asked.
 */
static int
ownbuffer(U32 size, Func_TransNumPtr *fb, Func_TransNumPtr *fa)
{
	static uint8_t oldmalloc[5], oldatexit[5];
	uint32_t ab[4], cb[4], aexit, cexit;

	Lib3DBufferAnim = NULL;
	*img("Lib3DBufferAnim") = 0;
	stubbuf = (uint32_t)(uintptr_t)(abuf + Guard);
	stubsize = 0;
	stubexit = 0;
	if (!replaying) {
		divert("malloc_", mallocstub, oldmalloc);
		divert("atexit_", atexitstub, oldatexit);
	}
	asm_InitObjects(NULL, size, fnword((void(*)(void))fb), fnword((void(*)(void))fa));
	InitObjects(NULL, size, fb, fa);
	if (!replaying) {
		divert("malloc_", NULL, oldmalloc);
		divert("atexit_", NULL, oldatexit);
	}
	ab[0] = *img("Lib3DBufferAnim") - stubbuf;
	ab[1] = *img("EndLib3DBufferAnim") - stubbuf;
	ab[2] = *img("PtrLib3DBufferAnim") - stubbuf;
	ab[3] = stubsize;
	cb[0] = 0;
	cb[1] = (uint32_t)(EndLib3DBufferAnim - Lib3DBufferAnim);
	cb[2] = (uint32_t)(PtrLib3DBufferAnim - Lib3DBufferAnim);
	cb[3] = size;
	aexit = stubexit == (uint32_t)sym("ClearObjects");
	cexit = Lib3DBufferAnim != NULL;
	if (!same(ab, cb, sizeof cb) || !same(&aexit, &cexit, sizeof cexit)) {
		fail("InitObjects on its own buffer: %#x %#x %#x of %u bytes, want %#x %#x %#x of %u",
			cb[0], cb[1], cb[2], cb[3], ab[0], ab[1], ab[2], ab[3]);
		return 0;
	}
	return 1;
}

static void
initobj(void)
{
	Func_TransNumPtr *fb, *fa;
	uint32_t ab[3], cb[3], set[4];
	U32 size;
	int n;

	animkeep();
	if (abuf == NULL) {
		abuf = lowalloc(Nframes + 2*Guard);
		cbuf = lowalloc(Nframes + 2*Guard);
	}
	for (n = 0; n < 1000; n++) {
		size = (U32)rndin(0, Nframes);
		fb = NULL;
		fa = NULL;
		if (n % 2 == 0)
			fb = transanimc;
		if (n % 4 < 2)
			fa = transanimc;
		if (n % 8 == 7) {
			asm_InitObjects(NULL, size, fnword((void(*)(void))fb), fnword((void(*)(void))fa));
			InitObjects(NULL, size, fb, fa);
		} else {
			asm_InitObjects(abuf + Guard, size, fnword((void(*)(void))fb), fnword((void(*)(void))fa));
			InitObjects(cbuf + Guard, size, fb, fa);
		}
		bufwords(ab, 1);
		bufwords(cb, 0);
		set[0] = *img("TransFctBody") == (uint32_t)(uintptr_t)fb;
		set[1] = TransFctBody == fb;
		set[2] = *img("TransFctAnim") == (uint32_t)(uintptr_t)fa;
		set[3] = TransFctAnim == fa;
		if (!same(ab, cb, sizeof cb) || !same(&set[0], &set[1], sizeof set[1])
		|| !same(&set[2], &set[3], sizeof set[3])) {
			fail("InitObjects: the buffer %#x %#x %#x, want %#x %#x %#x, translations kept %u %u, want %u %u",
				cb[0], cb[1], cb[2], ab[0], ab[1], ab[2], set[1], set[3], set[0], set[2]);
			fprintf(stderr, "\tfrom %u bytes\n", size);
			break;
		}
	}
	if (n == 1000)
		ownbuffer((U32)rndin(Maxgroups*Group, Nframes), transanimc, transanimc);
	animback();
}

static void
animdata(void)
{
	uint8_t *e;
	uint32_t size;
	int k, n, nent, first;

	animkeep();
	npool = 0;
	nanims = 0;
	nent = hqrentries("ANIM.HQR");
	for (k = 0; k < nent; k++) {
		if ((e = hqr("ANIM.HQR", k, &size)) == NULL)
			continue;
		if (size >= Header && (e[2] | e[3]<<8) >= 1 && (e[2] | e[3]<<8) <= Maxgroups)
			addanim(e, size, 64);
		free(e);
	}
	first = nanims;
	body0 = nanims;
	nent = hqrentries("BODY.HQR");
	for (k = 0; k < nent; k++) {
		if ((e = hqr("BODY.HQR", k, &size)) == NULL)
			continue;
		addanim(e, size, 64);
		free(e);
	}
	nbodies = nanims - body0;
	for (n = 0; n < first; n++) {
		if (n % 10 == 0)
			setbuffers(n % 200 >= 100);
		if (!life(40, n, __min(8, first - n), n % 200 >= 100)) {
			fprintf(stderr, "\tANIM.HQR's animations from %d\n", n);
			break;
		}
	}
	nbodies = 0;
	animback();
}

Test aanimtests[] = {
	{ "anim", anim, NULL },
	{ "initobj", initobj, NULL },
	{ "animdata", animdata, "ANIM.HQR BODY.HQR" },
};
int naanimtests = nelem(aanimtests);
