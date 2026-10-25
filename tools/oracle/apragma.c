#include <stddef.h>
#include <stdint.h>
#include <string.h>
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
 * pragma.c files), against that code as thunks.py assembles it, and of
 * regle3.asm's RegleTrois and LongIDiv, routines in the image:
 *
 *	regle3	RegleTrois and BoundRegleTrois on random values and the
 *		game's
 *	longidiv
 *		LongIDiv on random dividends of 64 bits, products of two
 *		longs and longs among them, and divisors, its carry compared,
 *		and the registers and the stack it keeps
 *	move	GetDeltaAccMove and AdjustSpeedAngle
 *	muldiv	MULDIV64 and INV64, a division by 0 and quotients past 32
 *		bits among them
 *	minmax	Min3 and Max3, among them equal values
 *	mask	MaskVisible on random bytes
 *	hqrbloc	HQR_GiveBloc on tables of up to 40 entries, the index sought
 *		among them, twice or not at all, and on counts below 0
 */

S32	LongIDiv(int64_t, S32, S32*, int*);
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
		a = asm_RegleTrois(v1, v2, n, s);
		c = RegleTrois(v1, v2, n, s);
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
longidiv(void)
{
	Regs r, in;
	int64_t n;
	uint32_t s[1], a[3], c[3];
	S32 x, y, d, rem;
	int over, k;

	for (k = 0; k < 1<<20; k++) {
		x = rndedge();
		y = rndedge();
		n = (int64_t)x * y;
		if (k % 4 == 1)
			n = (int64_t)((uint64_t)(uint32_t)x << 32 | (uint32_t)y);
		if (k % 4 == 3)
			n = x;
		d = rndedge();
		if (k % 16 == 0)
			d = rndin(-2, 2);
		regsinit(&r);
		r.eax = (uint32_t)n;
		r.edx = (uint32_t)((uint64_t)n >> 32);
		in = r;
		s[0] = (uint32_t)d;
		memset(a, 0, sizeof a);
		if (!replaying) {
			regcalls(sym("LongIDiv"), &r, 1, s);
			if (regesp1 != regesp0 + 4) {
				fail("LongIDiv: ESP %+d", (int)(regesp1 - regesp0));
				return;
			}
			if (!regsame("LongIDiv", &r, &in, REBX|RECX|RESI|REDI|REBP))
				return;
			a[0] = r.eax;
			a[1] = r.edx;
			a[2] = regflags & 1;
		}
		c[0] = (uint32_t)LongIDiv(n, d, &rem, &over);
		c[1] = (uint32_t)rem;
		c[2] = (uint32_t)over;
		if (!same(a, c, sizeof c)) {
			fail("LongIDiv(%#llx, %d) = %#x, %#x, carry %u, want %#x, %#x, carry %u",
				(unsigned long long)n, d, c[0], c[1], c[2], a[0], a[1], a[2]);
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
	int k;

	for (k = 0; k < 1<<20; k++) {
		x = rndedge();
		m = rndedge();
		d = rndedge();
		a = asm_MULDIV64(x, m, d);
		c = MULDIV64(x, m, d);
		if (!same(&a, &c, sizeof c)) {
			fail("MULDIV64(%d, %d, %d) = %d, want %d", x, m, d, c, a);
			return;
		}
		a = asm_INV64(x);
		c = INV64(x);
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
		if (k % 8 == 0)
			n = rndin(-3, -1);
		if (k % 64 == 0)
			n = INT32_MIN;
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
	{ "longidiv", longidiv, NULL },
	{ "move", move, NULL },
	{ "muldiv", muldiv, NULL },
	{ "minmax", minmax, NULL },
	{ "mask", mask, NULL },
	{ "hqrbloc", hqrbloc, NULL },
};
int napragmatests = nelem(apragmatests);
