#include <stdint.h>
#include <mmx.h>
#include <system/adeline.h>
#include <3d/sintab.h>
#include <3d/camera.h>
#include <3d/rot2d.h>

extern S32	MMX_DEMI[2];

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
 * RotateM is rot2dm.asm RotateM: (X0, Z0) the point (x, z) in words
 * turned by angle in the plane on MMX, MMX_DEMI rounding.
 */
void
RotateM(S32 x, S32 z, S32 angle)
{
	angle &= 4095;
	if (angle == 0) {
		X0 = x;
		Z0 = z;
		return;
	}
	pxor(2, 2);
	movdt(7, (U32)x);
	movdt(6, (U32)z);
	movdt(0, tabpair(angle));
	punpcklwd(7, 6);
	movdt(1, tabpair(1024 + angle));
	punpckldq(7, 7);
	psubw(2, 0);
	punpcklwd(2, 1);
	punpcklwd(1, 0);
	punpckldq(2, 1);
	pmaddwd(7, 2);
	padddm(7, MMX_DEMI);
	psrad(7, 14);
	Z0 = (S32)movdf(7);
	psrlq(7, 32);
	X0 = (S32)movdf(7);
}
