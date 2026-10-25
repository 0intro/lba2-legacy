#include <stdbool.h>
#include <stdint.h>
#include "softfloat/softfloat.h"
#include "x87reg.h"
#include "x87.h"
#include "mmx.h"

/* MMn's bits, the processor in its MMX state */
static uint64_t
get(int n)
{
	x87.top = 0;
	x87.tag = 0;
	return x87.r[n].signif;
}

static void
put(int n, uint64_t v)
{
	x87.top = 0;
	x87.tag = 0;
	x87.r[n].signif = v;
	x87.r[n].signExp = 0xffff;
}

/* 8 bytes at p, the first the lowest */
static uint64_t
load(const void *p)
{
	const uint8_t *b;
	uint64_t v;
	int i;

	b = p;
	v = 0;
	for (i = 7; i >= 0; i--)
		v = v<<8 | b[i];
	return v;
}

static void
store(void *p, uint64_t v)
{
	uint8_t *b;
	int i;

	b = p;
	for (i = 0; i < 8; i++)
		b[i] = (uint8_t)(v >> 8*i);
}

static uint64_t
byte(uint64_t v, int i)
{
	return v >> 8*i & 0xff;
}

static uint64_t
word(uint64_t v, int i)
{
	return v >> 16*i & 0xffff;
}

static uint64_t
dword(uint64_t v, int i)
{
	return v >> 32*i & 0xffffffff;
}

static int32_t
sword(uint64_t v, int i)
{
	return (int16_t)word(v, i);
}

static int64_t
sdword(uint64_t v, int i)
{
	return (int32_t)dword(v, i);
}

void
emms(void)
{
	x87.top = 0;
	x87.tag = 0xffff;
}

void
movq(int d, int s)
{
	put(d, get(s));
}

void
movqld(int d, const void *m)
{
	put(d, load(m));
}

void
movqst(void *m, int s)
{
	store(m, get(s));
}

void
movdt(int d, uint32_t v)
{
	put(d, v);
}

uint32_t
movdf(int s)
{
	return (uint32_t)get(s);
}

static uint64_t
addb(uint64_t a, uint64_t b)
{
	uint64_t r;
	int i;

	r = 0;
	for (i = 0; i < 8; i++)
		r |= ((byte(a, i) + byte(b, i)) & 0xff) << 8*i;
	return r;
}

static uint64_t
addw(uint64_t a, uint64_t b)
{
	uint64_t r;
	int i;

	r = 0;
	for (i = 0; i < 4; i++)
		r |= ((word(a, i) + word(b, i)) & 0xffff) << 16*i;
	return r;
}

static uint64_t
addd(uint64_t a, uint64_t b)
{
	return ((dword(a, 0) + dword(b, 0)) & 0xffffffff) | ((dword(a, 1) + dword(b, 1)) & 0xffffffff) << 32;
}

static uint64_t
maddwd(uint64_t a, uint64_t b)
{
	uint64_t r;
	int64_t s;
	int i;

	r = 0;
	for (i = 0; i < 2; i++) {
		s = (int64_t)sword(a, 2*i) * sword(b, 2*i) + (int64_t)sword(a, 2*i+1) * sword(b, 2*i+1);
		r |= ((uint64_t)s & 0xffffffff) << 32*i;
	}
	return r;
}

void
paddb(int d, int s)
{
	put(d, addb(get(d), get(s)));
}

void
paddw(int d, int s)
{
	put(d, addw(get(d), get(s)));
}

void
paddwm(int d, const void *m)
{
	put(d, addw(get(d), load(m)));
}

void
paddd(int d, int s)
{
	put(d, addd(get(d), get(s)));
}

void
padddm(int d, const void *m)
{
	put(d, addd(get(d), load(m)));
}

void
psubw(int d, int s)
{
	uint64_t a, b, r;
	int i;

	a = get(d);
	b = get(s);
	r = 0;
	for (i = 0; i < 4; i++)
		r |= ((word(a, i) - word(b, i)) & 0xffff) << 16*i;
	put(d, r);
}

void
psubd(int d, int s)
{
	uint64_t a, b;

	a = get(d);
	b = get(s);
	put(d, ((dword(a, 0) - dword(b, 0)) & 0xffffffff) | ((dword(a, 1) - dword(b, 1)) & 0xffffffff) << 32);
}

void
psubusw(int d, int s)
{
	uint64_t a, b, r;
	int i;

	a = get(d);
	b = get(s);
	r = 0;
	for (i = 0; i < 4; i++)
		if (word(a, i) > word(b, i))
			r |= (word(a, i) - word(b, i)) << 16*i;
	put(d, r);
}

void
pmaddwd(int d, int s)
{
	put(d, maddwd(get(d), get(s)));
}

void
pmaddwdm(int d, const void *m)
{
	put(d, maddwd(get(d), load(m)));
}

void
pmulhw(int d, int s)
{
	uint64_t a, b, r;
	int i;

	a = get(d);
	b = get(s);
	r = 0;
	for (i = 0; i < 4; i++)
		r |= ((uint64_t)((int64_t)sword(a, i) * sword(b, i)) >> 16 & 0xffff) << 16*i;
	put(d, r);
}

void
pmullw(int d, int s)
{
	uint64_t a, b, r;
	int i;

	a = get(d);
	b = get(s);
	r = 0;
	for (i = 0; i < 4; i++)
		r |= ((uint64_t)((int64_t)sword(a, i) * sword(b, i)) & 0xffff) << 16*i;
	put(d, r);
}

void
pand(int d, int s)
{
	put(d, get(d) & get(s));
}

void
pandm(int d, const void *m)
{
	put(d, get(d) & load(m));
}

void
por(int d, int s)
{
	put(d, get(d) | get(s));
}

void
pxor(int d, int s)
{
	put(d, get(d) ^ get(s));
}

void
pcmpeqd(int d, int s)
{
	uint64_t a, b, r;
	int i;

	a = get(d);
	b = get(s);
	r = 0;
	for (i = 0; i < 2; i++)
		if (sdword(a, i) == sdword(b, i))
			r |= (uint64_t)0xffffffff << 32*i;
	put(d, r);
}

void
pcmpgtd(int d, int s)
{
	uint64_t a, b, r;
	int i;

	a = get(d);
	b = get(s);
	r = 0;
	for (i = 0; i < 2; i++)
		if (sdword(a, i) > sdword(b, i))
			r |= (uint64_t)0xffffffff << 32*i;
	put(d, r);
}

void
psllw(int d, int n)
{
	uint64_t a, r;
	int i;

	a = get(d);
	r = 0;
	if (n < 16)
		for (i = 0; i < 4; i++)
			r |= (word(a, i) << n & 0xffff) << 16*i;
	put(d, r);
}

void
pslld(int d, int n)
{
	uint64_t a, r;
	int i;

	a = get(d);
	r = 0;
	if (n < 32)
		for (i = 0; i < 2; i++)
			r |= (dword(a, i) << n & 0xffffffff) << 32*i;
	put(d, r);
}

void
psllq(int d, int n)
{
	uint64_t a;

	a = get(d);
	put(d, n < 64 ? a << n : 0);
}

void
psrlw(int d, int n)
{
	uint64_t a, r;
	int i;

	a = get(d);
	r = 0;
	if (n < 16)
		for (i = 0; i < 4; i++)
			r |= (word(a, i) >> n) << 16*i;
	put(d, r);
}

void
psrld(int d, int n)
{
	uint64_t a, r;
	int i;

	a = get(d);
	r = 0;
	if (n < 32)
		for (i = 0; i < 2; i++)
			r |= (dword(a, i) >> n) << 32*i;
	put(d, r);
}

void
psrlq(int d, int n)
{
	uint64_t a;

	a = get(d);
	put(d, n < 64 ? a >> n : 0);
}

/* x shifted right by n with its sign, n past the width giving all signs */
static uint64_t
sar(int64_t x, int n, int width)
{
	if (n >= width)
		n = width - 1;
	return (uint64_t)(x < 0 ? ~(~x >> n) : x >> n);
}

void
psraw(int d, int n)
{
	uint64_t a, r;
	int i;

	a = get(d);
	r = 0;
	for (i = 0; i < 4; i++)
		r |= (sar(sword(a, i), n, 16) & 0xffff) << 16*i;
	put(d, r);
}

void
psrad(int d, int n)
{
	uint64_t a, r;
	int i;

	a = get(d);
	r = 0;
	for (i = 0; i < 2; i++)
		r |= (sar(sdword(a, i), n, 32) & 0xffffffff) << 32*i;
	put(d, r);
}

void
punpcklbw(int d, int s)
{
	uint64_t a, b, r;
	int i;

	a = get(d);
	b = get(s);
	r = 0;
	for (i = 0; i < 4; i++)
		r |= byte(a, i) << 16*i | byte(b, i) << (16*i + 8);
	put(d, r);
}

void
punpckhbw(int d, int s)
{
	uint64_t a, b, r;
	int i;

	a = get(d);
	b = get(s);
	r = 0;
	for (i = 0; i < 4; i++)
		r |= byte(a, i+4) << 16*i | byte(b, i+4) << (16*i + 8);
	put(d, r);
}

void
punpcklwd(int d, int s)
{
	uint64_t a, b;

	a = get(d);
	b = get(s);
	put(d, word(a, 0) | word(b, 0) << 16 | word(a, 1) << 32 | word(b, 1) << 48);
}

void
punpckhwd(int d, int s)
{
	uint64_t a, b;

	a = get(d);
	b = get(s);
	put(d, word(a, 2) | word(b, 2) << 16 | word(a, 3) << 32 | word(b, 3) << 48);
}

void
punpckldq(int d, int s)
{
	uint64_t a, b;

	a = get(d);
	b = get(s);
	put(d, dword(a, 0) | dword(b, 0) << 32);
}

void
punpckhdq(int d, int s)
{
	uint64_t a, b;

	a = get(d);
	b = get(s);
	put(d, dword(a, 1) | dword(b, 1) << 32);
}

/* x saturated to a signed word */
static uint64_t
satw(int64_t x)
{
	if (x > 0x7fff)
		x = 0x7fff;
	if (x < -0x8000)
		x = -0x8000;
	return (uint64_t)x & 0xffff;
}

/* x saturated to an unsigned byte */
static uint64_t
satub(int32_t x)
{
	if (x > 0xff)
		x = 0xff;
	if (x < 0)
		x = 0;
	return (uint64_t)x;
}

void
packssdw(int d, int s)
{
	uint64_t a, b;

	a = get(d);
	b = get(s);
	put(d, satw(sdword(a, 0)) | satw(sdword(a, 1)) << 16 | satw(sdword(b, 0)) << 32 | satw(sdword(b, 1)) << 48);
}

void
packuswb(int d, int s)
{
	uint64_t a, b, r;
	int i;

	a = get(d);
	b = get(s);
	r = 0;
	for (i = 0; i < 4; i++)
		r |= satub(sword(a, i)) << 8*i | satub(sword(b, i)) << (8*i + 32);
	put(d, r);
}
