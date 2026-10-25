#include <stdint.h>
#include <mmx.h>
#include <system/adeline.h>
#include <3d/camera.h>
#include <3d/rot3d.h>

extern S32	MMX_DEMI[2];

/* the long at p, its first byte the lowest */
static S32
get32(const U8 *p)
{
	return (S32)((U32)p[0] | (U32)p[1]<<8 | (U32)p[2]<<16 | (U32)p[3]<<24);
}

/*
 * RotatePointM is rot3dm.asm RotatePointM: (X0, Y0, Z0) the point (x, y,
 * z) in words turned by the rotation of Mat in words on MMX, MMX_DEMI
 * rounding.
 */
void
RotatePointM(TYPE_MAT *Mat, S32 x, S32 y, S32 z)
{
	U8 *m, b[8];

	m = (U8*)Mat;
	movdt(0, (U32)x);
	movdt(1, (U32)y);
	movdt(2, (U32)z);
	punpcklwd(0, 1);
	movqld(5, m);
	punpckldq(0, 2);
	movqld(6, m+8);
	pmaddwd(5, 0);
	pmaddwd(6, 0);
	pmaddwdm(0, m+16);
	movq(1, 5);
	punpckldq(5, 6);
	movq(2, 0);
	punpckhdq(1, 6);
	paddd(5, 1);
	psrlq(0, 32);
	padddm(5, MMX_DEMI);
	paddd(2, 0);
	padddm(2, MMX_DEMI);
	psrad(5, 14);
	psrad(2, 14);
	movqst(b, 5);
	X0 = get32(b);
	Y0 = get32(b+4);
	Z0 = (S32)movdf(2);
}
