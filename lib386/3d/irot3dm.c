#include <stdint.h>
#include <mmx.h>
#include <system/adeline.h>
#include <3d/camera.h>
#include <3d/irot3d.h>

extern S32	MMX_DEMI[2];

/* the long at p, its first byte the lowest */
static S32
get32(const U8 *p)
{
	return (S32)((U32)p[0] | (U32)p[1]<<8 | (U32)p[2]<<16 | (U32)p[3]<<24);
}

/*
 * InverseRotatePointM is irot3dm.asm InverseRotatePointM: (X0, Y0, Z0)
 * the point (x, y, z) in words turned by the transpose of the rotation
 * of Mat in words on MMX, MMX_DEMI rounding.
 */
void
InverseRotatePointM(TYPE_MAT *Mat, S32 x, S32 y, S32 z)
{
	U8 *m, b[8];
	U32 v;

	m = (U8*)Mat;
	movqld(0, m);
	pxor(6, 6);
	movqld(2, m+8);
	movq(4, 0);
	movqld(3, m+16);
	punpckhwd(4, 2);
	movq(1, 3);
	psrlq(3, 32);
	punpcklwd(1, 6);
	punpcklwd(0, 2);
	movq(2, 0);
	v = ((U32)x & 0xffff) | (U32)y<<16;
	movdt(5, v);
	punpckldq(0, 1);
	movdt(6, (U32)z);
	punpckhdq(2, 1);
	punpckldq(5, 6);
	pmaddwd(0, 5);
	punpckldq(4, 3);
	pmaddwd(2, 5);
	pmaddwd(4, 5);
	movq(1, 0);
	punpckldq(0, 2);
	punpckhdq(1, 2);
	movq(3, 4);
	paddd(0, 1);
	psrlq(3, 32);
	padddm(0, MMX_DEMI);
	paddd(4, 3);
	padddm(4, MMX_DEMI);
	psrad(0, 14);
	psrad(4, 14);
	movqst(b, 0);
	X0 = get32(b);
	Y0 = get32(b+4);
	Z0 = (S32)movdf(4);
}
