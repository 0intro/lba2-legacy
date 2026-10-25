#include <stdint.h>
#include <mmx.h>
#include <system/adeline.h>
#include <3d/camera.h>
#include <3d/lirot3d.h>

extern S32	MMX_DEMI2[2];

/* the long at p, its first byte the lowest */
static S32
get32(const U8 *p)
{
	return (S32)((U32)p[0] | (U32)p[1]<<8 | (U32)p[2]<<16 | (U32)p[3]<<24);
}

/*
 * LongInverseRotatePointM is lirot3dm.asm LongInverseRotatePointM: (X0,
 * Y0, Z0) the point (x, y, z) turned by the transpose of the rotation of
 * Mat in words on MMX, the point's longs in halves, the low ones shifted
 * down a bit, MMX_DEMI2 rounding the low halves' products.
 */
void
LongInverseRotatePointM(TYPE_MAT *Mat, S32 x, S32 y, S32 z)
{
	U8 *m, b[8];

	m = (U8*)Mat;
	movqld(0, m);
	pxor(6, 6);
	movqld(2, m+8);
	movq(4, 0);
	movqld(3, m+16);
	punpckhwd(4, 2);
	movq(1, 3);
	punpcklwd(0, 2);
	movq(2, 0);
	psrlq(3, 32);
	movdt(5, (U32)z);
	punpcklwd(1, 6);
	movdt(6, (U32)x);
	punpckldq(0, 1);
	movdt(7, (U32)y);
	punpckhdq(2, 1);
	punpckldq(4, 3);
	movq(3, 5);
	movq(1, 0);
	psllq(5, 16);
	punpcklwd(6, 7);
	movq(7, 6);
	punpckldq(6, 3);
	psrlw(6, 1);
	movq(3, 2);
	punpckhdq(7, 5);
	pmaddwd(0, 6);
	movq(5, 4);
	pmaddwd(1, 7);
	pmaddwd(2, 6);
	padddm(0, MMX_DEMI2);
	pmaddwd(3, 7);
	psrad(0, 13);
	pmaddwd(5, 7);
	pslld(1, 2);
	padddm(2, MMX_DEMI2);
	psrad(2, 13);
	paddd(0, 1);
	pslld(3, 2);
	pmaddwd(4, 6);
	paddd(2, 3);
	movq(3, 0);
	punpckldq(0, 2);
	punpckhdq(3, 2);
	padddm(4, MMX_DEMI2);
	paddd(0, 3);
	pslld(5, 2);
	psrad(4, 13);
	movqst(b, 0);
	X0 = get32(b);
	Y0 = get32(b+4);
	paddd(4, 5);
	movq(5, 4);
	psrlq(4, 32);
	paddd(5, 4);
	Z0 = (S32)movdf(5);
}
