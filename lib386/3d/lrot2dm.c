#include <stdint.h>
#include <mmx.h>
#include <system/adeline.h>
#include <3d/sintab.h>
#include <3d/camera.h>
#include <3d/lrot2d.h>

extern S32	MMX_DEMI2[2];

enum
{
	Nsintab = 5120,	/* SinTab's words */
};

/*
 * The two words from SinTab[i], as movd reads them. FIXED: at angle 4095
 * the assembly reads the cosine's second word past SinTab, at
 * SinTab[5120]: the C takes 0, which the DOS image holds there.
 */
static U32
tabpair(S32 i)
{
	U32 hi;

	hi = i+1 < Nsintab ? (U16)SinTab[i+1] : 0;
	return (U16)SinTab[i] | hi<<16;
}

/*
 * LongRotateM is lrot2dm.asm LongRotateM: (X0, Z0) the point (x, z)
 * turned by angle in the plane on MMX, the point's longs in halves, the
 * low ones shifted down a bit, MMX_DEMI2 rounding the low halves'
 * products.
 */
void
LongRotateM(S32 x, S32 z, S32 angle)
{
	angle &= 4095;
	if (angle == 0) {
		X0 = x;
		Z0 = z;
		return;
	}
	pxor(2, 2);
	movdt(6, (U32)x);
	movdt(7, (U32)z);
	movdt(0, tabpair(angle));
	punpcklwd(6, 7);
	movq(7, 6);
	psrlw(6, 1);
	movdt(1, tabpair(1024 + angle));
	psrlq(7, 32);
	punpckldq(6, 7);
	psubw(2, 0);
	punpcklwd(2, 1);
	punpcklwd(1, 0);
	punpckldq(1, 1);
	pmaddwd(1, 6);
	punpckldq(2, 2);
	pmaddwd(6, 2);
	movq(3, 1);
	punpckldq(1, 6);
	padddm(1, MMX_DEMI2);
	punpckhdq(3, 6);
	psrad(1, 13);
	pslld(3, 2);
	paddd(1, 3);
	movq(2, 1);
	psrlq(1, 32);
	X0 = (S32)movdf(2);
	Z0 = (S32)movdf(1);
}
