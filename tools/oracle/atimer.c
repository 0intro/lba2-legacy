#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <system/adeline.h>
#include <system/timerdos.h>
#include "abi.h"
#include "asmoracle.h"
#include "thunks.h"

/*
 * The tests of lib386/system/timerdos.c:
 *
 *	timer	NewProc08, SaveTimer, RestoreTimer and SetTimerHR from random
 *		counts, and NewProc08 a thousand times in a row: every count
 *		after each call, those timerdos.asm keeps private among them
 */

extern volatile U32	TimerRef;
extern S32	WaitNbTicks;
extern U32	MemoTimerRefHR;
extern U32	MemoTimerRef;
extern U8	Cmpt_50Hz;

enum
{
	Ncount = 11,	/* the counts, in timerdos.asm's order from TimerSystemHR */
	Nbytes = 41,	/* their bytes in the image, Cmpt_50Hz the last */
};

/* the image's counts, the 41 bytes from TimerSystemHR */
static void
getimage(uint8_t *b)
{
	memcpy(b, (void*)sym("TimerSystemHR"), Nbytes);
}

static void
setimage(const uint8_t *b)
{
	memcpy((void*)sym("TimerSystemHR"), b, Nbytes);
}

/* ours, laid out as the image's */
static void
getours(uint8_t *b)
{
	U32 v[Ncount - 1];

	v[0] = TimerSystemHR;
	v[1] = TimerRefHR;
	v[2] = TimerRef;
	v[3] = (U32)TimerLock;
	v[4] = (U32)NbFramePerSecond;
	v[5] = (U32)WaitNbTicks;
	v[6] = (U32)CmptFrame;
	v[7] = (U32)CmptMemoTimerRef;
	v[8] = MemoTimerRefHR;
	v[9] = MemoTimerRef;
	memcpy(b, v, sizeof v);
	b[40] = Cmpt_50Hz;
}

static void
setours(const uint8_t *b)
{
	U32 v[Ncount - 1];

	memcpy(v, b, sizeof v);
	TimerSystemHR = v[0];
	TimerRefHR = v[1];
	TimerRef = v[2];
	TimerLock = (S32)v[3];
	NbFramePerSecond = (S32)v[4];
	WaitNbTicks = (S32)v[5];
	CmptFrame = (S32)v[6];
	CmptMemoTimerRef = (S32)v[7];
	MemoTimerRefHR = v[8];
	MemoTimerRef = v[9];
	Cmpt_50Hz = b[40];
}

/* a random count, often a small one or one of 0, 1 and -1 */
static U32
rndcount(void)
{
	switch (rnd() % 4) {
	case 0:
		return (U32)rndin(-1, 1);
	case 1:
		return (U32)rndin(0, 300);
	default:
		return rnd();
	}
}

/* Whether the image's counts are ours after the call named what, from the counts at b. */
static int
compare(char *what, const uint8_t *b)
{
	static char *names[Ncount] = {
		"TimerSystemHR", "TimerRefHR", "TimerRef", "TimerLock", "NbFramePerSecond", "WaitNbTicks",
		"CmptFrame", "CmptMemoTimerRef", "MemoTimerRefHR", "MemoTimerRef", "Cmpt_50Hz",
	};
	uint8_t a[Nbytes], c[Nbytes];
	U32 x, y, z;
	int i;

	getimage(a);
	getours(c);
	if (same(a, c, sizeof c))
		return 1;
	fail("%s: the counts differ", what);
	for (i = 0; i < Ncount; i++) {
		x = y = z = 0;
		memcpy(&x, a + 4*i, i < Ncount - 1 ? 4 : 1);
		memcpy(&y, c + 4*i, i < Ncount - 1 ? 4 : 1);
		memcpy(&z, b + 4*i, i < Ncount - 1 ? 4 : 1);
		if (x != y)
			fail("\t%s from %#x: %#x, want %#x", names[i], z, y, x);
	}
	return 0;
}

static void
timer(void)
{
	uint8_t b[Nbytes], saved[Nbytes];
	U32 v;
	int k, i;

	getimage(saved);
	for (k = 0; k < 200000; k++) {
		for (i = 0; i < Ncount - 1; i++) {
			v = rndcount();
			memcpy(b + 4*i, &v, 4);
		}
		b[40] = (uint8_t)rnd();
		setimage(b);
		setours(b);
		switch (rnd() % 4) {
		case 0:
			v = rnd();
			asm_NewProc08(v);
			NewProc08(v);
			if (!compare("NewProc08", b))
				return;
			break;
		case 1:
			asm_SaveTimer();
			SaveTimer();
			if (!compare("SaveTimer", b))
				return;
			break;
		case 2:
			asm_RestoreTimer();
			RestoreTimer();
			if (!compare("RestoreTimer", b))
				return;
			break;
		default:
			v = rndcount();
			asm_SetTimerHR(v);
			SetTimerHR(v);
			if (!compare("SetTimerHR", b))
				return;
			break;
		}
		if (k % 1000 != 0)
			continue;
		for (i = 0; i < 1000; i++) {
			asm_NewProc08(0);
			NewProc08(0);
		}
		if (!compare("NewProc08 in a row", b))
			return;
	}
	setimage(saved);
	setours(saved);
}

Test atimertests[] = {
	{ "timer", timer, NULL },
};
int natimertests = nelem(atimertests);
