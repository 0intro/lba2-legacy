#include <stdint.h>
#include <mmx.h>
#include <system/adeline.h>
#include <3d/camera.h>
#include <3d/lrot3d.h>

extern S32	MMX_DEMI2[2];

/* the long at p, its first byte the lowest */
static S32
get32(const U8 *p)
{
	return (S32)((U32)p[0] | (U32)p[1]<<8 | (U32)p[2]<<16 | (U32)p[3]<<24);
}

/*
 * LongRotatePointM is lrot3dm.asm LongRotatePointM: (X0, Y0, Z0) the
 * point (x, y, z) turned by the rotation of Mat in words on MMX, the
 * point's longs in halves, the low ones shifted down a bit, MMX_DEMI2
 * rounding the low halves' products.
 */
void
LongRotatePointM(TYPE_MAT *Mat, S32 x, S32 y, S32 z)
{
	U8 *m, b[8];

	m = (U8*)Mat;
	movdt(5, (U32)z);
	movdt(6, (U32)x);
	movq(4, 5);
	movdt(7, (U32)y);
	psllq(5, 16);
	movqld(0, m);
	punpcklwd(6, 7);
	movq(7, 6);
	punpckldq(6, 4);
	movq(1, 0);
	punpckhdq(7, 5);
	movqld(2, m+8);
	psrlw(6, 1);
	movq(3, 2);
	pmaddwd(0, 6);
	pmaddwd(1, 7);
	padddm(0, MMX_DEMI2);
	pmaddwd(2, 6);
	psrad(0, 13);
	pmaddwd(3, 7);
	pmaddwdm(7, m+16);
	pslld(1, 2);
	padddm(2, MMX_DEMI2);
	paddd(0, 1);
	psrad(2, 13);
	pmaddwdm(6, m+16);
	pslld(3, 2);
	paddd(2, 3);
	movq(3, 0);
	punpckldq(0, 2);
	padddm(6, MMX_DEMI2);
	punpckhdq(3, 2);
	paddd(0, 3);
	pslld(7, 2);
	psrad(6, 13);
	movqst(b, 0);
	X0 = get32(b);
	Y0 = get32(b+4);
	paddd(6, 7);
	movq(7, 6);
	psrlq(6, 32);
	paddd(7, 6);
	Z0 = (S32)movdf(7);
}
