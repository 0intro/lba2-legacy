#include <stdint.h>
#include <mmx.h>
#include <system/adeline.h>
#include <3d/datamat.h>
#include <3d/camera.h>
#include <3d/lproj.h>

Func_LongWorldRotateProjectPoint	LongWorldRotateProjectPoint3DM;

extern S32	MMX_DEMI2[2];

/*
 * Whether LongIDiv divides the 64 bits n by d, its quotient in *q: it
 * sets the carry where d is 0 or the quotient leaves the longs.
 */
static int
idiv(int64_t n, S32 d, S32 *q)
{
	int64_t r;

	if (d == 0)
		return 0;
	r = n / d;
	if (r < INT32_MIN || r > INT32_MAX)
		return 0;
	*q = (S32)r;
	return 1;
}

/*
 * (Xp, Yp) the point (x, y, z) of the camera's frame projected in
 * perspective, as LongProjectPoint3DI projects it.
 */
static void
project(S32 x, S32 y, S32 z)
{
	S32 dx, dy, dz, qx, qy;

	if (z > CameraZrClip)
		goto behind;
	dx = (S32)(0 - ((U32)x - (U32)CameraXr));
	dy = (S32)((U32)y - (U32)CameraYr);
	dz = (S32)((U32)z - (U32)CameraZr);
	/*
	 * FIXED: LBA2.DOS and LBA2.EXE divide by idiv, which faults where
	 * dz is 0 or the quotient leaves the longs, which the game's points
	 * keep away from. The assembly, through LongIDiv, and the C take
	 * the point as behind.
	 */
	if (!idiv((int64_t)dx * LFactorX, dz, &qx) || !idiv((int64_t)dy * LFactorY, dz, &qy))
		goto behind;
	Xp = (S32)((U32)qx + (U32)XCentre);
	Yp = (S32)((U32)qy + (U32)YCentre);
	return;
behind:
	Xp = INT32_MIN;
	Yp = INT32_MIN;
}

/*
 * LongRotateProjectPoint3DM is lrpro3dm.asm LongRotateProjectPoint3DM:
 * the point (x, y, z) turned by Mat as LongRotatePointM turns it, then
 * projected in perspective into (Xp, Yp).
 */
void
LongRotateProjectPoint3DM(TYPE_MAT *Mat, S32 x, S32 y, S32 z)
{
	U8 *m;
	S32 xr, yr, zr;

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
	pmaddwd(2, 6);
	padddm(0, MMX_DEMI2);
	pmaddwd(3, 7);
	pmaddwdm(7, m+16);
	psrad(0, 13);
	padddm(2, MMX_DEMI2);
	pslld(1, 2);
	psrad(2, 13);
	paddd(0, 1);
	pmaddwdm(6, m+16);
	pslld(3, 2);
	paddd(2, 3);
	movq(3, 0);
	punpckldq(0, 2);
	padddm(6, MMX_DEMI2);
	punpckhdq(3, 2);
	paddd(0, 3);
	pslld(7, 2);
	xr = (S32)movdf(0);
	psrad(6, 13);
	psrlq(0, 32);
	paddd(6, 7);
	movq(7, 6);
	psrlq(6, 32);
	yr = (S32)movdf(0);
	paddd(7, 6);
	zr = (S32)movdf(7);
	project(xr, yr, zr);
}

/* LongWorldRotateProjectPoint3DM is lrpro3dm.asm LongWorldRotateProjectPoint3DM: LongRotateProjectPoint3DM by MatriceWorld */
void
LongWorldRotateProjectPoint3DM(S32 x, S32 y, S32 z)
{
	LongRotateProjectPoint3DM(&MatriceWorld, x, y, z);
}
