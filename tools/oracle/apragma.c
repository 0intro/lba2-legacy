#include <stddef.h>
#include <stdint.h>
#include <system/adeline.h>
#include <system.h>
#include <system/hqrress.h>
#include <3d/regle3.h>
#include <3d/move.h>
#include <polygon/poly.h>
#include "abi.h"
#include "asmoracle.h"
#include "thunks.h"

/*
 * The tests of the code the pragmas put in place of each call (the
 * pragma.c files), against that code as thunks.py assembles it:
 *
 *	regle3	RegleTrois and BoundRegleTrois on random values and the
 *		game's, the assembly kept from the quotients that fault it
 *	move	GetDeltaAccMove and AdjustSpeedAngle
 *	muldiv	MULDIV64 and INV64, the assembly kept from a division by 0
 *		and from the quotients that fault it, which the C's FIXED
 *		gives as their low 32 bits
 *	minmax	Min3 and Max3, among them equal values
 *	mask	MaskVisible on random bytes
 *	hqrbloc	HQR_GiveBloc on tables of up to 40 entries, the index sought
 *		among them, twice or not at all
 */

S32	Min3(S32, S32, S32);
S32	Max3(S32, S32, S32);
U32	MaskVisible(U8*);
T_HQR_BLOC	*HQR_GiveBloc(S32, S32, T_HQR_BLOC*);

/* a random number, often one at an edge of 32 bits or of the game's ranges */
static S32
rndedge(void)
{
	static const U32 edges[] = {
		0, 1, 2, 0xffffffff, 0xfffffffe, 0x7fffffff, 0x80000000, 0x80000001,
		999, 1000, 1001, 0xfffffc19, 0xfffffc18, 0xfffffc17, 2047, 2048, 4095, 4096,
	};

	if (rnd() % 4 == 0)
		return (S32)edges[rnd() % nelem(edges)];
	if (rnd() % 2 == 0)
		return rndin(-70000, 70000);
	return (S32)rnd();
}

/* whether (a-b)*s/n, the assembly's quotient, fits in 32 bits */
static int
fits(S32 a, S32 b, S32 s, S32 n)
{
	int64_t q;

	q = (int64_t)(S32)((U32)a - (U32)b) * s / n;
	return q >= INT32_MIN && q <= INT32_MAX;
}

static void
regle3(void)
{
	S32 v1, v2, n, s, a, c;
	int k;

	for (k = 0; k < 1<<20; k++) {
		v1 = rndedge();
		v2 = rndedge();
		n = rndedge();
		s = rndedge();
		c = RegleTrois(v1, v2, n, s);
		a = n <= 0 || fits(v2, v1, s, n) ? asm_RegleTrois(v1, v2, n, s) : c;
		if (!same(&a, &c, sizeof c)) {
			fail("RegleTrois(%d, %d, %d, %d) = %d, want %d", v1, v2, n, s, c, a);
			return;
		}
		a = asm_BoundRegleTrois(v1, v2, n, s);
		c = BoundRegleTrois(v1, v2, n, s);
		if (!same(&a, &c, sizeof c)) {
			fail("BoundRegleTrois(%d, %d, %d, %d) = %d, want %d", v1, v2, n, s, c, a);
			return;
		}
	}
}

static void
move(void)
{
	S32 acc, aacc, cacc, a, c, speed, start, end;
	int k;

	for (k = 0; k < 1<<20; k++) {
		acc = rndedge();
		aacc = acc;
		cacc = acc;
		a = asm_GetDeltaAccMove(&aacc);
		c = GetDeltaAccMove(&cacc);
		if (!same(&a, &c, sizeof c) || !same(&aacc, &cacc, sizeof cacc)) {
			fail("GetDeltaAccMove(%d) = %d, %d, want %d, %d", acc, c, cacc, a, aacc);
			return;
		}
		speed = rndedge();
		start = rndedge();
		end = rndedge();
		a = asm_AdjustSpeedAngle(speed, start, end);
		c = AdjustSpeedAngle(speed, start, end);
		if (!same(&a, &c, sizeof c)) {
			fail("AdjustSpeedAngle(%d, %d, %d) = %d, want %d", speed, start, end, c, a);
			return;
		}
	}
}

static void
muldiv(void)
{
	S32 x, m, d, a, c;
	int64_t q;
	int k;

	for (k = 0; k < 1<<20; k++) {
		x = rndedge();
		m = rndedge();
		d = rndedge();
		c = MULDIV64(x, m, d);
		if (d != 0) {
			q = (int64_t)x * m / d;
			a = q >= INT32_MIN && q <= INT32_MAX ? asm_MULDIV64(x, m, d) : (S32)(U32)q;
		} else
			a = 0;
		if (!same(&a, &c, sizeof c)) {
			fail("MULDIV64(%d, %d, %d) = %d, want %d", x, m, d, c, a);
			return;
		}
		c = INV64(x);
		if (x == 0)
			a = 0;
		else if (x == 1)
			a = INT32_MIN;
		else
			a = asm_INV64(x);
		if (!same(&a, &c, sizeof c)) {
			fail("INV64(%d) = %d, want %d", x, c, a);
			return;
		}
	}
}

static void
minmax(void)
{
	S32 v[3], a, c;
	int k, i;

	for (k = 0; k < 1<<20; k++) {
		for (i = 0; i < 3; i++)
			v[i] = rnd() % 4 == 0 ? rndin(-2, 2) : rndedge();
		a = asm_Min3(v[0], v[1], v[2]);
		c = Min3(v[0], v[1], v[2]);
		if (!same(&a, &c, sizeof c)) {
			fail("Min3(%d, %d, %d) = %d, want %d", v[0], v[1], v[2], c, a);
			return;
		}
		a = asm_Max3(v[0], v[1], v[2]);
		c = Max3(v[0], v[1], v[2]);
		if (!same(&a, &c, sizeof c)) {
			fail("Max3(%d, %d, %d) = %d, want %d", v[0], v[1], v[2], c, a);
			return;
		}
	}
}

static void
mask(void)
{
	U8 b[67];
	U32 a, c;
	int k, i;

	for (k = 0; k < 1<<20; k++) {
		for (i = 0; i < (int)sizeof b; i++)
			b[i] = (U8)rnd();
		a = asm_MaskVisible(b);
		c = MaskVisible(b);
		if (!same(&a, &c, sizeof c)) {
			fail("MaskVisible(%02x %02x %02x %02x) = %#x, want %#x", b[0], b[1], b[65], b[66], c, a);
			return;
		}
	}
}

static void
hqrbloc(void)
{
	T_HQR_BLOC t[40];
	S32 index, n, a, c;
	const void *pa;
	T_HQR_BLOC *pc;
	int k, i;

	for (k = 0; k < 1<<18; k++) {
		n = rndin(0, nelem(t));
		for (i = 0; i < (int)nelem(t); i++) {
			t[i].Index = rndin(0, 60);
			t[i].Ptr = NULL;
			t[i].Size = 0;
			t[i].Time = 0;
		}
		index = rndin(0, 60);
		pa = asm_HQR_GiveBloc(index, n, t);
		pc = HQR_GiveBloc(index, n, t);
		a = pa == NULL ? -1 : (S32)(((const U8*)pa - (const U8*)t) / 16);
		c = pc == NULL ? -1 : (S32)(pc - t);
		if (!same(&a, &c, sizeof c)) {
			fail("HQR_GiveBloc(%d, %d) gives entry %d, want %d", index, n, c, a);
			return;
		}
	}
}

Test apragmatests[] = {
	{ "regle3", regle3, NULL },
	{ "move", move, NULL },
	{ "muldiv", muldiv, NULL },
	{ "minmax", minmax, NULL },
	{ "mask", mask, NULL },
	{ "hqrbloc", hqrbloc, NULL },
};
int napragmatests = nelem(apragmatests);
