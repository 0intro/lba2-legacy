#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifndef REPLAY
#include <sys/mman.h>
#endif
#include "softfloat/softfloat.h"
#include "x87reg.h"
#include "x87.h"
#include "mmx.h"
#include "abi.h"
#include "asmoracle.h"

/*
 * The 387 of the assembly against the model of the translations
 * (sys/x87.c): x87reset gives the model what fpuenter gives the 387,
 * and fpusame compares what fpuleave saved with the model.
 */

static uint64_t
get64(const uint8_t *p)
{
	uint64_t v;
	int i;

	v = 0;
	for (i = 7; i >= 0; i--)
		v = v<<8 | p[i];
	return v;
}

/*
 * The model as fpuenter leaves the 387: initialized, its control word
 * fpucw, and where fpummx says its registers fpuregs and in MMX's state.
 */
void
x87reset(void)
{
	int i;

	if (fpummx)
		for (i = 0; i < 8; i++) {
			x87.r[i].signif = get64(fpuregs[i]);
			x87.r[i].signExp = (uint16_t)(fpuregs[i][8] | fpuregs[i][9]<<8);
		}
	fninit();
	fldcw(&fpucw);
	if (fpummx)
		movdf(0);
}

/*
 * The 387 and the model with their eight registers 0, as each test
 * starts: an MMX form fills every tag, and the registers it leaves as
 * it found them would otherwise hold what the tests before it left.
 */
void
fpuclean(void)
{
	int i;

#ifndef REPLAY
	__asm__ volatile("fninit\n\tfldz\n\tfldz\n\tfldz\n\tfldz\n\tfldz\n\tfldz\n\tfldz\n\tfldz\n\tfninit");
#endif
	for (i = 0; i < 8; i++) {
		x87.r[i].signExp = 0;
		x87.r[i].signif = 0;
	}
	fpummx = 0;
	x87reset();
}

/* The model's state digested: its control word, top, full registers and their 80 bits. */
static void
digestmodel(void)
{
	uint8_t b[4 + 8*10], *p;
	unsigned j;
	int i;

	memset(b, 0, sizeof b);
	b[0] = (uint8_t)x87.cw;
	b[1] = (uint8_t)(x87.cw >> 8);
	b[2] = (uint8_t)x87.top;
	for (j = 0; j < 8; j++) {
		if ((x87.tag>>2*j & 3) == 3)
			continue;
		b[3] |= 1u << j;
		p = b + 4 + 10*j;
		for (i = 0; i < 8; i++)
			p[i] = (uint8_t)(x87.r[j].signif >> 8*i);
		p[8] = (uint8_t)x87.r[j].signExp;
		p[9] = (uint8_t)(x87.r[j].signExp >> 8);
	}
	digest(b, sizeof b);
}

/*
 * Whether the 387 saved after a call is the model's: its control word,
 * its stack's top, which registers are empty and the 80 bits of the
 * others. A failure is reported for each difference. The model goes
 * into the test's digest, and a replay, which has the model alone, takes
 * it as the same.
 */
int
fpusame(char *what)
{
	uint16_t cw, sw, tw, se;
	uint64_t signif;
	unsigned top, j;
	const uint8_t *p;
	int ok, empty;

	digestmodel();
	if (replaying)
		return 1;
	cw = fpusaved[0] | fpusaved[1]<<8;
	sw = fpusaved[4] | fpusaved[5]<<8;
	tw = fpusaved[8] | fpusaved[9]<<8;
	top = sw>>11 & 7;
	ok = 1;
	if (cw != x87.cw) {
		fail("%s: control word %#x, want %#x", what, x87.cw, cw);
		ok = 0;
	}
	if (top != x87.top) {
		fail("%s: stack's top %u, want %u", what, x87.top, top);
		ok = 0;
	}
	for (j = 0; j < 8; j++) {
		empty = (tw>>2*j & 3) == 3;
		if (empty != ((x87.tag>>2*j & 3) == 3)) {
			fail("%s: R%u %s, want %s", what, j, empty ? "full" : "empty", empty ? "empty" : "full");
			ok = 0;
			continue;
		}
		if (empty)
			continue;
		p = fpusaved + 28 + 10*((j - top) & 7);
		signif = get64(p);
		se = p[8] | p[9]<<8;
		if (signif != x87.r[j].signif || se != x87.r[j].signExp) {
			fail("%s: R%u %04x:%016llx, want %04x:%016llx", what, j,
				x87.r[j].signExp, (unsigned long long)x87.r[j].signif, se, (unsigned long long)signif);
			ok = 0;
		}
	}
	return ok;
}

/*
 * The models against the processor, an instruction at a time: each
 * function of x87.h and mmx.h on random states and operands, the
 * processor running the instruction it stands for from the same state
 * (FRSTOR, the instruction, FNSAVE). The MMX instructions' registers
 * and operands take words at the limits of signed and unsigned bytes,
 * words and longs at times, where saturation turns.
 */

enum
{
	Empty = 3,	/* a register's tag */
	Nsave = 108,	/* FNSAVE's bytes: the environment, then ST(0) to ST(7) */
	Ncases = 20000,	/* random cases of an instruction, 50 times as many with -x */
	Ninsn = 14,	/* where the instruction goes in the code */
};

/* how a test calls a model's function, and where its operands go */
enum
{
	None,	/* f() */
	Sti,	/* f(i), i added to the last byte */
	Ldw,	/* f(m), a word read at [ecx] */
	Ldl,	/* a long read */
	Ldf,	/* a float read */
	Ldd,	/* a double read */
	Ldq,	/* a quad read */
	Stw,	/* f(m), a word written at [ecx] */
	Stl,	/* a long written */
	Stf,	/* a float written */
	Std,	/* a double written */
	Stq,	/* a quad written */
	Ldcw,	/* f(m), the control word read */
	Stcw,	/* the control word written */
	Mm,	/* f(d, s) on MMX registers, d<<3 | s added to the last byte */
	Mmld,	/* f(d, m), 8 bytes read at [ecx], d<<3 added */
	Mmst,	/* f(m, s), 8 bytes written, s<<3 added */
	Mmsh,	/* f(d, n), d added and the count n the byte after */
	Mmtod,	/* movd from a long at [ecx], d<<3 added */
	Mmfromd,	/* movd to a long at [ecx], s<<3 added */
};

typedef struct Insn Insn;

/* a function of the models, called as its kind says, and the instruction's bytes */
struct Insn
{
	char	*name;
	int	kind;
	uint8_t	code[3];
	int	ncode;
	union {
		void	(*none)(void);
		void	(*sti)(int);
		void	(*ldw)(const int16_t*);
		void	(*ldl)(const int32_t*);
		void	(*ldf)(const float*);
		void	(*ldd)(const double*);
		void	(*ldq)(const int64_t*);
		void	(*stw)(int16_t*);
		void	(*stl)(int32_t*);
		void	(*stf)(float*);
		void	(*std)(double*);
		void	(*stq)(int64_t*);
		void	(*ldcw)(const uint16_t*);
		void	(*stcw)(uint16_t*);
		void	(*mm)(int, int);
		void	(*mmld)(int, const void*);
		void	(*mmst)(void*, int);
		void	(*mmtod)(int, uint32_t);
		uint32_t	(*mmfromd)(int);
	} f;
};

#define X87(name, kind, m, fn, b0, b1)	{ name, kind, { b0, b1 }, 2, { .m = fn } }
#define MMX(name, kind, m, fn, b1, b2)	{ name, kind, { 0x0f, b1, b2 }, 3, { .m = fn } }

/* Intel's encodings, ModR/M 0x01 (an opcode's /digit in its reg field) for [ecx] */
static const Insn x87insns[] = {
	X87("fldcw", Ldcw, ldcw, fldcw, 0xd9, 0x29),
	X87("fnstcw", Stcw, stcw, fnstcw, 0xd9, 0x39),
	X87("fld dword", Ldf, ldf, fld32, 0xd9, 0x01),
	X87("fld qword", Ldd, ldd, fld64, 0xdd, 0x01),
	X87("fld st(i)", Sti, sti, fldst, 0xd9, 0xc0),
	X87("fild word", Ldw, ldw, fild16, 0xdf, 0x01),
	X87("fild dword", Ldl, ldl, fild32, 0xdb, 0x01),
	X87("fild qword", Ldq, ldq, fild64, 0xdf, 0x29),
	X87("fldz", None, none, fldz, 0xd9, 0xee),
	X87("fld1", None, none, fld1, 0xd9, 0xe8),
	X87("fst dword", Stf, stf, fst32, 0xd9, 0x11),
	X87("fstp dword", Stf, stf, fstp32, 0xd9, 0x19),
	X87("fst qword", Std, std, fst64, 0xdd, 0x11),
	X87("fstp qword", Std, std, fstp64, 0xdd, 0x19),
	X87("fst st(i)", Sti, sti, fstst, 0xdd, 0xd0),
	X87("fstp st(i)", Sti, sti, fstpst, 0xdd, 0xd8),
	X87("fist word", Stw, stw, fist16, 0xdf, 0x11),
	X87("fistp word", Stw, stw, fistp16, 0xdf, 0x19),
	X87("fist dword", Stl, stl, fist32, 0xdb, 0x11),
	X87("fistp dword", Stl, stl, fistp32, 0xdb, 0x19),
	X87("fistp qword", Stq, stq, fistp64, 0xdf, 0x39),
	X87("fadd dword", Ldf, ldf, fadd32, 0xd8, 0x01),
	X87("fadd qword", Ldd, ldd, fadd64, 0xdc, 0x01),
	X87("fadd st, st(i)", Sti, sti, faddst, 0xd8, 0xc0),
	X87("fadd st(i), st", Sti, sti, faddsti, 0xdc, 0xc0),
	X87("faddp st(i), st", Sti, sti, faddp, 0xde, 0xc0),
	X87("fsub dword", Ldf, ldf, fsub32, 0xd8, 0x21),
	X87("fsub qword", Ldd, ldd, fsub64, 0xdc, 0x21),
	X87("fsub st, st(i)", Sti, sti, fsubst, 0xd8, 0xe0),
	X87("fsub st(i), st", Sti, sti, fsubsti, 0xdc, 0xe8),
	X87("fsubp st(i), st", Sti, sti, fsubp, 0xde, 0xe8),
	X87("fsubr dword", Ldf, ldf, fsubr32, 0xd8, 0x29),
	X87("fsubr qword", Ldd, ldd, fsubr64, 0xdc, 0x29),
	X87("fsubr st, st(i)", Sti, sti, fsubrst, 0xd8, 0xe8),
	X87("fsubr st(i), st", Sti, sti, fsubrsti, 0xdc, 0xe0),
	X87("fsubrp st(i), st", Sti, sti, fsubrp, 0xde, 0xe0),
	X87("fmul dword", Ldf, ldf, fmul32, 0xd8, 0x09),
	X87("fmul qword", Ldd, ldd, fmul64, 0xdc, 0x09),
	X87("fmul st, st(i)", Sti, sti, fmulst, 0xd8, 0xc8),
	X87("fmul st(i), st", Sti, sti, fmulsti, 0xdc, 0xc8),
	X87("fmulp st(i), st", Sti, sti, fmulp, 0xde, 0xc8),
	X87("fdiv dword", Ldf, ldf, fdiv32, 0xd8, 0x31),
	X87("fdiv qword", Ldd, ldd, fdiv64, 0xdc, 0x31),
	X87("fdiv st, st(i)", Sti, sti, fdivst, 0xd8, 0xf0),
	X87("fdiv st(i), st", Sti, sti, fdivsti, 0xdc, 0xf8),
	X87("fdivp st(i), st", Sti, sti, fdivp, 0xde, 0xf8),
	X87("fdivr dword", Ldf, ldf, fdivr32, 0xd8, 0x39),
	X87("fdivr qword", Ldd, ldd, fdivr64, 0xdc, 0x39),
	X87("fdivr st, st(i)", Sti, sti, fdivrst, 0xd8, 0xf8),
	X87("fdivr st(i), st", Sti, sti, fdivrsti, 0xdc, 0xf0),
	X87("fdivrp st(i), st", Sti, sti, fdivrp, 0xde, 0xf0),
	X87("fxch st(i)", Sti, sti, fxch, 0xd9, 0xc8),
	X87("fchs", None, none, fchs, 0xd9, 0xe0),
	X87("fninit", None, none, fninit, 0xdb, 0xe3),
};

static const Insn mmxinsns[] = {
	MMX("emms", None, none, emms, 0x77, 0x90),
	MMX("movq mm, mm", Mm, mm, movq, 0x6f, 0xc0),
	MMX("movq mm, qword", Mmld, mmld, movqld, 0x6f, 0x01),
	MMX("movq qword, mm", Mmst, mmst, movqst, 0x7f, 0x01),
	MMX("movd mm, dword", Mmtod, mmtod, movdt, 0x6e, 0x01),
	MMX("movd dword, mm", Mmfromd, mmfromd, movdf, 0x7e, 0x01),
	MMX("paddb", Mm, mm, paddb, 0xfc, 0xc0),
	MMX("paddw", Mm, mm, paddw, 0xfd, 0xc0),
	MMX("paddw mm, qword", Mmld, mmld, paddwm, 0xfd, 0x01),
	MMX("paddd", Mm, mm, paddd, 0xfe, 0xc0),
	MMX("paddd mm, qword", Mmld, mmld, padddm, 0xfe, 0x01),
	MMX("psubw", Mm, mm, psubw, 0xf9, 0xc0),
	MMX("psubd", Mm, mm, psubd, 0xfa, 0xc0),
	MMX("psubusw", Mm, mm, psubusw, 0xd9, 0xc0),
	MMX("pmaddwd", Mm, mm, pmaddwd, 0xf5, 0xc0),
	MMX("pmaddwd mm, qword", Mmld, mmld, pmaddwdm, 0xf5, 0x01),
	MMX("pmulhw", Mm, mm, pmulhw, 0xe5, 0xc0),
	MMX("pmullw", Mm, mm, pmullw, 0xd5, 0xc0),
	MMX("pand", Mm, mm, pand, 0xdb, 0xc0),
	MMX("pand mm, qword", Mmld, mmld, pandm, 0xdb, 0x01),
	MMX("por", Mm, mm, por, 0xeb, 0xc0),
	MMX("pxor", Mm, mm, pxor, 0xef, 0xc0),
	MMX("pcmpeqd", Mm, mm, pcmpeqd, 0x76, 0xc0),
	MMX("pcmpgtd", Mm, mm, pcmpgtd, 0x66, 0xc0),
	MMX("psllw", Mmsh, mm, psllw, 0x71, 0xf0),
	MMX("pslld", Mmsh, mm, pslld, 0x72, 0xf0),
	MMX("psllq", Mmsh, mm, psllq, 0x73, 0xf0),
	MMX("psrlw", Mmsh, mm, psrlw, 0x71, 0xd0),
	MMX("psrld", Mmsh, mm, psrld, 0x72, 0xd0),
	MMX("psrlq", Mmsh, mm, psrlq, 0x73, 0xd0),
	MMX("psraw", Mmsh, mm, psraw, 0x71, 0xe0),
	MMX("psrad", Mmsh, mm, psrad, 0x72, 0xe0),
	MMX("punpcklbw", Mm, mm, punpcklbw, 0x60, 0xc0),
	MMX("punpckhbw", Mm, mm, punpckhbw, 0x68, 0xc0),
	MMX("punpcklwd", Mm, mm, punpcklwd, 0x61, 0xc0),
	MMX("punpckhwd", Mm, mm, punpckhwd, 0x69, 0xc0),
	MMX("punpckldq", Mm, mm, punpckldq, 0x62, 0xc0),
	MMX("punpckhdq", Mm, mm, punpckhdq, 0x6a, 0xc0),
	MMX("packssdw", Mm, mm, packssdw, 0x6b, 0xc0),
	MMX("packuswb", Mm, mm, packuswb, 0x67, 0xc0),
};

typedef void	Hw(const uint8_t*, void*, uint8_t*);

static uint8_t	*hwbytes;	/* the code of hw, Ninsn on the instruction */
static Hw	*hw;	/* hw(state, m, saved): FRSTOR state, the instruction on m, FNSAVE to saved */

#ifndef REPLAY
static void
hwinit(void)
{
	static const uint8_t code[] = {
		0x8b, 0x44, 0x24, 0x04,	/* mov eax, [esp+4] */
		0x8b, 0x4c, 0x24, 0x08,	/* mov ecx, [esp+8] */
		0x8b, 0x54, 0x24, 0x0c,	/* mov edx, [esp+12] */
		0xdd, 0x20,	/* frstor [eax] */
		0x90, 0x90, 0x90, 0x90,	/* the instruction, NOPs after it */
		0xdd, 0x32,	/* fnsave [edx] */
		0xc3,	/* ret */
	};
	void *p;

	if (hwbytes != NULL)
		return;
	p = mmap(NULL, sizeof code, PROT_READ|PROT_WRITE|PROT_EXEC, MAP_PRIVATE|MAP_ANONYMOUS, -1, 0);
	if (p == MAP_FAILED) {
		fail("cannot map the code that runs an instruction");
		exit(2);
	}
	hwbytes = p;
	memcpy(hwbytes, code, sizeof code);
	memcpy(&hw, &p, sizeof hw);
}
#else
static void
hwinit(void)
{
}
#endif

static uint64_t
rnd64(void)
{
	uint64_t v;

	v = rnd();
	return v<<32 | rnd();
}

/*
 * A random value the 387 can come to hold from the game's loads and
 * arithmetic: zeros, infinities, quiet NaNs, the indefinite's among
 * them, denormals, the values of floats, doubles and integers with their
 * halves and quarters, values at and about a tie of the precisions of
 * floats and doubles, values at the limits of floats, doubles and
 * integers, the integers at the limits of the word and the long and those
 * a half and one past them, and normals of any exponent.
 */
static extFloat80_t
rndext(void)
{
	static const int prec[] = { 24, 53 };
	static const int limits[] = {
		127, 128, -126, -127, -149, -150, 1023, 1024, -1022, -1023, -1074, -1075, 14, 15, 30, 31,
	};
	static const int64_t ints[] = { 0x7fff, 0x8000, 0x7fffffff, 0x80000000 };
	extFloat80_t v;
	float32_t f;
	float64_t d;
	uint64_t s, half;
	int64_t n;

	s = rnd64();
	switch (rnd() % 11) {
	case 0:
		v.signExp = 0;
		v.signif = 0;
		break;
	case 1:
		v.signExp = 0x7fff;
		v.signif = UINT64_C(1)<<63;
		break;
	case 2:
		v.signExp = 0x7fff;
		v.signif = s | UINT64_C(3)<<62;
		if (rnd() % 4 == 0)
			v.signif = UINT64_C(3)<<62;
		break;
	case 3:
		v.signExp = 0;
		v.signif = s >> 1;
		break;
	case 4:
		f.v = rnd();
		v = f32_to_extF80(f);
		break;
	case 5:
		d.v = s;
		v = f64_to_extF80(d);
		break;
	case 6:
		v = i64_to_extF80((int64_t)(s >> rnd() % 64));
		if ((v.signExp & 0x7fff) > 2)
			v.signExp -= rnd() % 3;
		break;
	case 7:
		half = UINT64_C(1) << (63 - prec[rnd() % nelem(prec)]);
		v.signif = ((s | UINT64_C(1)<<63) & ~(2*half - 1)) | (half - 1 + rnd() % 3);
		v.signExp = (uint16_t)(0x3fff + rndin(-160, 160));
		break;
	case 8:
		v.signExp = (uint16_t)(0x3fff + limits[rnd() % nelem(limits)]);
		v.signif = rnd() % 2 ? ~UINT64_C(0) : s | UINT64_C(1)<<63;
		break;
	case 9:
		n = ints[rnd() % nelem(ints)];
		n = 2*n + (int64_t)(rnd() % 5) - 2;
		v = i64_to_extF80(n);
		v.signExp--;
		break;
	default:
		v.signExp = (uint16_t)(rnd() % 0x7ffe + 1);
		v.signif = s | UINT64_C(1)<<63;
		break;
	}
	v.signExp |= (uint16_t)((rnd() & 1) << 15);
	return v;
}

/* random bits of a float: often a special one, or one of the game's magnitudes */
static uint32_t
rndf32(void)
{
	static const uint32_t special[] = {
		0, 0x7f800000, 0x7fc00000, 0x7f800001, 0x7fa00000, 0x7fffffff,
		0x00000001, 0x007fffff, 0x00800000, 0x7f7fffff, 0x3f800000,
		0x3f000000, 0x46fffe00, 0x47000000, 0x4effffff, 0x4f000000,
	};
	int32_t i;
	float x;
	uint32_t u;

	switch (rnd() % 4) {
	case 0:
		u = special[rnd() % nelem(special)];
		return u | (rnd() & 1)<<31;
	case 1:
		i = (int32_t)rnd();
		x = (float)i / (float)(1u << rnd() % 31);
		memcpy(&u, &x, sizeof u);
		return u;
	default:
		return rnd();
	}
}

/* random bits of a double, often a special one */
static uint64_t
rndf64(void)
{
	static const uint64_t special[] = {
		0, 0x7ff0000000000000, 0x7ff8000000000000, 0x7ff0000000000001,
		0x7ff4000000000000, 0x7fffffffffffffff, 0x0000000000000001,
		0x000fffffffffffff, 0x0010000000000000, 0x7fefffffffffffff,
		0x3ff0000000000000, 0x47efffffe0000000, 0x47efffff10000000,
		0x36a0000000000000, 0x41dfffffffc00000, 0x41e0000000000000,
	};
	uint64_t u;

	if (rnd() % 4 != 0)
		return rnd64();
	u = special[rnd() % nelem(special)];
	return u | (uint64_t)(rnd() & 1)<<63;
}

/* a random integer, often one at a limit of the word or the long */
static uint32_t
rndint(void)
{
	static const uint32_t special[] = {
		0, 1, 0xffffffff, 0x7fff, 0x8000, 0xffff8000, 0xffff7fff, 0x7fffffff, 0x80000000,
	};

	uint32_t u;

	if (rnd() % 4 == 0)
		return special[rnd() % nelem(special)];
	u = rnd();
	return u >> rnd() % 32;
}

/*
 * A random MMX register or operand: half the time each of its words one
 * at a limit of a byte or a word, signed or not, or of a long with its
 * neighbour, or a random one.
 */
static uint64_t
rndlanes(void)
{
	static const uint16_t edge[] = {
		0x0000, 0x0001, 0x007f, 0x0080, 0x00ff, 0x0100, 0x7fff, 0x8000,
		0x8001, 0xff00, 0xff7f, 0xff80, 0xffff,
	};
	uint64_t v;
	uint16_t w;
	int i;

	if (rnd() % 2 == 0)
		return rnd64();
	v = 0;
	for (i = 0; i < 4; i++) {
		w = edge[rnd() % nelem(edge)];
		if (rnd() % 4 == 0)
			w = (uint16_t)rnd();
		v |= (uint64_t)w << 16*i;
	}
	return v;
}

/* A random state of the model: its control word, its stack and registers. */
static void
rndstate(void)
{
	int i, depth;

	x87.cw = (uint16_t)(0x7f | (rnd() & 0xf)<<8);
	x87.top = rnd() & 7;
	depth = rnd() % 9;
	x87.tag = 0xffff;
	for (i = 0; i < depth; i++)
		x87.tag &= ~(Empty << 2*((x87.top + i) & 7));
	for (i = 0; i < 8; i++)
		x87.r[i] = rndext();
}

static void
put64(uint8_t *p, uint64_t v)
{
	int i;

	for (i = 0; i < 8; i++)
		p[i] = (uint8_t)(v >> 8*i);
}

/* The model's state as FNSAVE writes it. */
static void
save(uint8_t *b)
{
	unsigned i, j;
	uint8_t *p;

	memset(b, 0, Nsave);
	b[0] = (uint8_t)x87.cw;
	b[1] = (uint8_t)(x87.cw >> 8);
	b[5] = (uint8_t)(x87.top << 3);
	b[8] = (uint8_t)x87.tag;
	b[9] = (uint8_t)(x87.tag >> 8);
	for (i = 0; i < 8; i++) {
		j = (x87.top + i) & 7;
		p = b + 28 + 10*i;
		put64(p, x87.r[j].signif);
		p[8] = (uint8_t)x87.r[j].signExp;
		p[9] = (uint8_t)(x87.r[j].signExp >> 8);
	}
}

/* The state and memory a case started from. */
static void
dumpstate(const uint8_t *b, const uint8_t *m)
{
	unsigned tw, top, i, j;
	const uint8_t *p;

	tw = b[8] | b[9]<<8;
	top = b[5]>>3 & 7;
	fprintf(stderr, "\tfrom control word %#x, top %u, memory %016llx\n", b[0] | b[1]<<8, top,
		(unsigned long long)get64(m));
	for (i = 0; i < 8; i++) {
		j = (top + i) & 7;
		p = b + 28 + 10*i;
		fprintf(stderr, "\tST(%u) R%u %s %04x:%016llx\n", i, j, (tw>>2*j & 3) == Empty ? "empty" : "full",
			p[8] | p[9]<<8, (unsigned long long)get64(p));
	}
}

/*
 * Whether the model's function and the processor's instruction leave the
 * same state and memory from a random state, a being ST(i) or the first
 * MMX register, b the second or a shift's count.
 */
static int
insnone(const Insn *t, int a, int b)
{
	uint8_t in[Nsave], out[Nsave], code[4], m[8], hwm[8], ourm[8];
	int ncode, ok, i;

	memcpy(code, t->code, sizeof t->code);
	ncode = t->ncode;
	switch (t->kind) {
	case Sti:
		code[ncode-1] += a;
		break;
	case Mm:
		code[ncode-1] += a<<3 | b;
		break;
	case Mmld:
	case Mmst:
	case Mmtod:
	case Mmfromd:
		code[ncode-1] += a<<3;
		break;
	case Mmsh:
		code[ncode-1] += a;
		code[ncode++] = (uint8_t)b;
		break;
	}
	switch (t->kind) {
	case Ldw:
	case Ldl:
		put64(m, rndint());
		break;
	case Ldf:
		put64(m, rndf32());
		break;
	case Ldd:
		put64(m, rndf64());
		break;
	default:
		put64(m, rnd64());
		break;
	}
	rndstate();
	if (t->code[0] == 0x0f) {
		for (i = 0; i < 8; i++)
			x87.r[i].signif = rndlanes();
		put64(m, rndlanes());
	}
	save(in);
	memcpy(hwm, m, sizeof m);
	memcpy(ourm, m, sizeof m);
	if (!replaying) {
		memcpy(hwbytes + Ninsn, code, ncode);
		memset(hwbytes + Ninsn + ncode, 0x90, 4 - ncode);
		hw(in, hwm, out);
		memcpy(fpusaved, out, sizeof out);
	}
	switch (t->kind) {
	case None:
		t->f.none();
		break;
	case Sti:
		t->f.sti(a);
		break;
	case Ldw:
		t->f.ldw((int16_t*)ourm);
		break;
	case Ldl:
		t->f.ldl((int32_t*)ourm);
		break;
	case Ldf:
		t->f.ldf((float*)ourm);
		break;
	case Ldd:
		t->f.ldd((double*)ourm);
		break;
	case Ldq:
		t->f.ldq((int64_t*)ourm);
		break;
	case Stw:
		t->f.stw((int16_t*)ourm);
		break;
	case Stl:
		t->f.stl((int32_t*)ourm);
		break;
	case Stf:
		t->f.stf((float*)ourm);
		break;
	case Std:
		t->f.std((double*)ourm);
		break;
	case Stq:
		t->f.stq((int64_t*)ourm);
		break;
	case Ldcw:
		t->f.ldcw((uint16_t*)ourm);
		break;
	case Stcw:
		t->f.stcw((uint16_t*)ourm);
		break;
	case Mm:
	case Mmsh:
		t->f.mm(a, b);
		break;
	case Mmld:
		t->f.mmld(a, ourm);
		break;
	case Mmst:
		t->f.mmst(ourm, a);
		break;
	case Mmtod:
		t->f.mmtod(a, (uint32_t)get64(ourm));
		break;
	case Mmfromd:
		put64(ourm, get64(ourm) >> 32 << 32 | t->f.mmfromd(a));
		break;
	}
	ok = fpusame(t->name);
	if (!same(hwm, ourm, sizeof ourm)) {
		fail("%s: memory %016llx, want %016llx", t->name,
			(unsigned long long)get64(ourm), (unsigned long long)get64(hwm));
		ok = 0;
	}
	if (!ok)
		dumpstate(in, m);
	return ok;
}

/* Each instruction of a table on random cases, up to its first failure. */
static void
insns(const Insn *t, int n)
{
	int i, k, ncases, b;

	hwinit();
	ncases = exhaustive ? 50*Ncases : Ncases;
	for (i = 0; i < n; i++) {
		for (k = 0; k < ncases; k++) {
			b = t[i].kind == Mmsh ? (int)(rnd() % 2 ? rnd() % 72 : rnd() & 0xff) : (int)(rnd() & 7);
			if (!insnone(&t[i], rnd() & 7, b))
				break;
		}
	}
}

static void
x87test(void)
{
	insns(x87insns, nelem(x87insns));
}

static void
mmxtest(void)
{
	insns(mmxinsns, nelem(mmxinsns));
}

Test fputests[] = {
	{ "x87", x87test, NULL },
	{ "mmx", mmxtest, NULL },
};
int nfputests = nelem(fputests);
