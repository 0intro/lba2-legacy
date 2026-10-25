#include <stdbool.h>
#include <stdint.h>
#include <string.h>
#include "softfloat/softfloat.h"
#include "x87reg.h"
#include "x87.h"

/*
 * The 387 as fninit leaves it: precision 64 bits, rounding to nearest,
 * every exception masked, every register empty.
 */
X87	x87 = { .cw = 0x037f, .tag = 0xffff };

enum
{
	Empty = 3,	/* a register's tag */
	Fistnan16 = -0x8000,	/* what fist stores of what fits no word */
};

static extFloat80_t*
st(int i)
{
	return &x87.r[(x87.top + i) & 7];
}

/* SoftFloat's precision and rounding, as the control word sets them */
static void
mode(void)
{
	static const uint_fast8_t prec[4] = { 32, 80, 64, 80 };	/* 01, reserved, computes as 11 */
	static const uint_fast8_t round[4] = {
		softfloat_round_near_even,
		softfloat_round_min,
		softfloat_round_max,
		softfloat_round_minMag,
	};

	extF80_roundingPrecision = prec[x87.cw>>8 & 3];
	softfloat_roundingMode = round[x87.cw>>10 & 3];
}

/* the QNaN the 387 writes for an invalid operation, exceptions masked */
static extFloat80_t
indefinite(void)
{
	extFloat80_t v;

	v.signExp = 0xffff;
	v.signif = UINT64_C(0xc000000000000000);
	return v;
}

static int
empty(int i)
{
	return (x87.tag >> 2*((x87.top + i) & 7) & 3) == Empty;
}

/* ST(i), or the indefinite where it is empty: a stack underflow */
static extFloat80_t
get(int i)
{
	return empty(i) ? indefinite() : *st(i);
}

/* ST(i) set to v, full */
static void
set(int i, extFloat80_t v)
{
	*st(i) = v;
	x87.tag &= ~(Empty << 2*((x87.top + i) & 7));
}

/* v pushed, or the indefinite where the register below is full: an overflow */
static void
push(extFloat80_t v)
{
	x87.top = (x87.top - 1) & 7;
	x87.r[x87.top] = empty(0) ? v : indefinite();
	x87.tag &= ~(Empty << 2*x87.top);
}

static void
pop(void)
{
	x87.tag |= Empty << 2*x87.top;
	x87.top = (x87.top + 1) & 7;
}

void
fninit(void)
{
	x87.cw = 0x037f;
	x87.tag = 0xffff;
	x87.top = 0;
}

/* The control word, its bits 7 and 13 to 15 cleared and bit 6 set, as the processor reads them. */
void
fldcw(const uint16_t *m)
{
	x87.cw = (*m & 0x1f7f) | 0x40;
}

void
fnstcw(uint16_t *m)
{
	*m = x87.cw;
}

void
fld32(const float *m)
{
	float32_t f;

	memcpy(&f.v, m, sizeof f.v);
	push(f32_to_extF80(f));
}

void
fld64(const double *m)
{
	float64_t f;

	memcpy(&f.v, m, sizeof f.v);
	push(f64_to_extF80(f));
}

void
fldst(int i)
{
	push(get(i));
}

void
fild16(const int16_t *m)
{
	push(i32_to_extF80(*m));
}

void
fild32(const int32_t *m)
{
	push(i32_to_extF80(*m));
}

void
fild64(const int64_t *m)
{
	int64_t v;

	memcpy(&v, m, sizeof v);
	push(i64_to_extF80(v));
}

void
fldz(void)
{
	extFloat80_t v;

	v.signExp = 0;
	v.signif = 0;
	push(v);
}

void
fld1(void)
{
	extFloat80_t v;

	v.signExp = 0x3fff;
	v.signif = UINT64_C(0x8000000000000000);
	push(v);
}

void
fst32(float *m)
{
	float32_t f;

	mode();
	f = extF80_to_f32(get(0));
	memcpy(m, &f.v, sizeof f.v);
}

void
fstp32(float *m)
{
	fst32(m);
	pop();
}

void
fst64(double *m)
{
	float64_t f;

	mode();
	f = extF80_to_f64(get(0));
	memcpy(m, &f.v, sizeof f.v);
}

void
fstp64(double *m)
{
	fst64(m);
	pop();
}

void
fstst(int i)
{
	set(i, get(0));
}

void
fstpst(int i)
{
	fstst(i);
	pop();
}

void
fist16(int16_t *m)
{
	int32_t v;

	mode();
	v = extF80_to_i32(get(0), softfloat_roundingMode, false);
	*m = v < -0x8000 || v > 0x7fff ? Fistnan16 : (int16_t)v;
}

void
fistp16(int16_t *m)
{
	fist16(m);
	pop();
}

void
fist32(int32_t *m)
{
	mode();
	*m = extF80_to_i32(get(0), softfloat_roundingMode, false);
}

void
fistp32(int32_t *m)
{
	fist32(m);
	pop();
}

void
fistp64(int64_t *m)
{
	int64_t v;

	mode();
	v = extF80_to_i64(get(0), softfloat_roundingMode, false);
	memcpy(m, &v, sizeof v);
	pop();
}

typedef extFloat80_t	(*Arith)(extFloat80_t, extFloat80_t);

/*
 * The operand of an arithmetic instruction in memory, as the 387 takes
 * it: a NaN keeps its payload and its signal, which decide the NaN the
 * operation gives, where a load (fld32, fld64) quiets it.
 */
static extFloat80_t
from32(const float *m)
{
	float32_t f;
	extFloat80_t v;

	memcpy(&f.v, m, sizeof f.v);
	if ((f.v & 0x7f800000) != 0x7f800000 || (f.v & 0x7fffff) == 0)
		return f32_to_extF80(f);
	v.signExp = (uint16_t)(f.v >> 16 | 0x7fff);
	v.signif = UINT64_C(1)<<63 | (uint64_t)(f.v & 0x7fffff) << 40;
	return v;
}

static extFloat80_t
from64(const double *m)
{
	float64_t f;
	extFloat80_t v;

	memcpy(&f.v, m, sizeof f.v);
	if ((f.v & UINT64_C(0x7ff0000000000000)) != UINT64_C(0x7ff0000000000000)
	|| (f.v & UINT64_C(0xfffffffffffff)) == 0)
		return f64_to_extF80(f);
	v.signExp = (uint16_t)(f.v >> 48 | 0x7fff);
	v.signif = UINT64_C(1)<<63 | (f.v & UINT64_C(0xfffffffffffff)) << 11;
	return v;
}

static int
zero(extFloat80_t v)
{
	return (v.signExp & 0x7fff) == 0 && v.signif == 0;
}

/*
 * The zero two zeros of the signs a and b add to: their sign where they
 * agree, else +0, or -0 rounding down, as IEEE 754 and the 387 give it.
 */
static extFloat80_t
zerosum(uint16_t a, uint16_t b)
{
	extFloat80_t v;

	v.signExp = a;
	if (a != b)
		v.signExp = softfloat_roundingMode == softfloat_round_min ? 0x8000 : 0;
	v.signif = 0;
	return v;
}

/*
 * extF80_add and extF80_sub, but for two zeros, whose sum SoftFloat 3e
 * normalizes, where their signs agree, by a shift of 64 bits, which C
 * leaves undefined.
 */
static extFloat80_t
add(extFloat80_t a, extFloat80_t b)
{
	if (zero(a) && zero(b))
		return zerosum(a.signExp & 0x8000, b.signExp & 0x8000);
	return extF80_add(a, b);
}

static extFloat80_t
sub(extFloat80_t a, extFloat80_t b)
{
	if (zero(a) && zero(b))
		return zerosum(a.signExp & 0x8000, (b.signExp & 0x8000) ^ 0x8000);
	return extF80_sub(a, b);
}

/* ST(0) = ST(0) op x, or x op ST(0) when rev */
static void
op0(Arith op, extFloat80_t x, int rev)
{
	mode();
	set(0, empty(0) ? indefinite() : rev ? op(x, *st(0)) : op(*st(0), x));
}

/* ST(0) = ST(0) op ST(i), or ST(i) op ST(0) when rev */
static void
op0i(Arith op, int i, int rev)
{
	mode();
	set(0, empty(0) || empty(i) ? indefinite() : rev ? op(*st(i), *st(0)) : op(*st(0), *st(i)));
}

/* ST(i) = ST(i) op ST(0), or ST(0) op ST(i) when rev */
static void
opi(Arith op, int i, int rev)
{
	mode();
	set(i, empty(0) || empty(i) ? indefinite() : rev ? op(*st(0), *st(i)) : op(*st(i), *st(0)));
}

void
fadd32(const float *m)
{
	op0(add, from32(m), 0);
}

void
fadd64(const double *m)
{
	op0(add, from64(m), 0);
}

void
faddst(int i)
{
	op0i(add, i, 0);
}

void
faddsti(int i)
{
	opi(add, i, 0);
}

void
faddp(int i)
{
	opi(add, i, 0);
	pop();
}

void
fsub32(const float *m)
{
	op0(sub, from32(m), 0);
}

void
fsub64(const double *m)
{
	op0(sub, from64(m), 0);
}

void
fsubst(int i)
{
	op0i(sub, i, 0);
}

void
fsubsti(int i)
{
	opi(sub, i, 0);
}

void
fsubp(int i)
{
	opi(sub, i, 0);
	pop();
}

void
fsubr32(const float *m)
{
	op0(sub, from32(m), 1);
}

void
fsubr64(const double *m)
{
	op0(sub, from64(m), 1);
}

void
fsubrst(int i)
{
	op0i(sub, i, 1);
}

void
fsubrsti(int i)
{
	opi(sub, i, 1);
}

void
fsubrp(int i)
{
	opi(sub, i, 1);
	pop();
}

void
fmul32(const float *m)
{
	op0(extF80_mul, from32(m), 0);
}

void
fmul64(const double *m)
{
	op0(extF80_mul, from64(m), 0);
}

void
fmulst(int i)
{
	op0i(extF80_mul, i, 0);
}

void
fmulsti(int i)
{
	opi(extF80_mul, i, 0);
}

void
fmulp(int i)
{
	opi(extF80_mul, i, 0);
	pop();
}

void
fdiv32(const float *m)
{
	op0(extF80_div, from32(m), 0);
}

void
fdiv64(const double *m)
{
	op0(extF80_div, from64(m), 0);
}

void
fdivst(int i)
{
	op0i(extF80_div, i, 0);
}

void
fdivsti(int i)
{
	opi(extF80_div, i, 0);
}

void
fdivp(int i)
{
	opi(extF80_div, i, 0);
	pop();
}

void
fdivr32(const float *m)
{
	op0(extF80_div, from32(m), 1);
}

void
fdivr64(const double *m)
{
	op0(extF80_div, from64(m), 1);
}

void
fdivrst(int i)
{
	op0i(extF80_div, i, 1);
}

void
fdivrsti(int i)
{
	opi(extF80_div, i, 1);
}

void
fdivrp(int i)
{
	opi(extF80_div, i, 1);
	pop();
}

/* Swap ST(0) and ST(i), an empty one taking the indefinite first. */
void
fxch(int i)
{
	extFloat80_t t;

	t = get(0);
	set(0, get(i));
	set(i, t);
}

void
fchs(void)
{
	if (empty(0))
		set(0, indefinite());
	else
		st(0)->signExp ^= 0x8000;
}
