#include <stddef.h>
#include <stdint.h>
#include <mmx.h>
#include <system/adeline.h>
#include <system/chooser.h>
#include <svga/logphys.h>
#include "playacf.h"

enum
{
	Ymin640x480 = 40,	/* the first line of the picture on the screen */
	Dyimage = 200,		/* the picture's lines */
	Dximage = 320,		/* its columns */
};

static Func_CopyFrameDoubleXY	CopyFrameDoubleXYInit;
static Func_CopyFrameDoubleXY	CopyFrameDoubleXYI;
static Func_CopyFrameDoubleXY	CopyFrameDoubleXYM;

/* copy.asm's CopyFrameDoubleXY, set at its first call to the form Chooser picks */
Func_CopyFrameDoubleXY	*CopyFrameDoubleXY = CopyFrameDoubleXYInit;

/* CopyFrameDoubleXYInit is copy.asm CopyFrameDoubleXYInit: CopyFrameDoubleXY set to its form for the CPU, then called */
static void
CopyFrameDoubleXYInit(void *src)
{
	Chooser_RtnI = (VOID_FUNC*)CopyFrameDoubleXYI;
	Chooser_RtnM = (VOID_FUNC*)CopyFrameDoubleXYM;
	CopyFrameDoubleXY = (Func_CopyFrameDoubleXY*)Chooser();
	CopyFrameDoubleXY(src);
}

/*
 * CopyFrameDoubleXYI is copy.asm CopyFrameDoubleXYI: the 320 by 200
 * picture src on Log from line 40, each pixel doubled across and down,
 * four of them read at a time.
 *
 * FEATURE: Log's lines ModeDesiredX bytes apart, the wide screen's,
 * where copy.asm takes them 640 apart. The port's own.
 */
static void
CopyFrameDoubleXYI(void *src)
{
	U8 *s, *d;
	U32 q, lo, hi;
	int y, x;

	s = src;
	d = (U8*)Log + Ymin640x480*ModeDesiredX;
	for (y = 0; y < Dyimage; y++) {
		for (x = 0; x < Dximage/4; x++) {
			q = PeekU32(s);
			s += 4;
			lo = (q & 0xff)*0x0101 | (q>>8 & 0xff)*0x01010000;
			hi = (q>>16 & 0xff)*0x0101 | (q>>24)*0x01010000;
			PokeU32(d, lo);
			PokeU32(d+ModeDesiredX, lo);
			PokeU32(d+4, hi);
			PokeU32(d+ModeDesiredX+4, hi);
			d += 8;
		}
		d += 2*ModeDesiredX - 2*Dximage;
	}
}

/*
 * CopyFrameDoubleXYM is copy.asm CopyFrameDoubleXYM: CopyFrameDoubleXYI
 * on MMX, eight pixels at a time.
 *
 * FIXED: LBA2.DOS and LBA2.EXE return in the MMX state, the 387's
 * registers all taken, so that the 387's next load overflows its stack.
 * The assembly and the C empty them.
 *
 * FEATURE: Log's lines ModeDesiredX bytes apart, as CopyFrameDoubleXYI
 * takes them. The port's own.
 */
static void
CopyFrameDoubleXYM(void *src)
{
	U8 *s, *d;
	int y, x;

	s = src;
	d = (U8*)Log + Ymin640x480*ModeDesiredX;
	for (y = 0; y < Dyimage; y++) {
		for (x = 0; x < Dximage/8; x++) {
			movqld(0, s);
			s += 8;
			movq(1, 0);
			punpcklbw(0, 0);
			movqst(d, 0);
			punpckhbw(1, 1);
			movqst(d+8, 1);
			movqst(d+ModeDesiredX, 0);
			movqst(d+ModeDesiredX+8, 1);
			d += 16;
		}
		d += 2*ModeDesiredX - 2*Dximage;
	}
	emms();
}
