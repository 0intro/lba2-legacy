#include <stdint.h>
#include <system/adeline.h>
#include <3d/datamat.h>
#include <3d/camera.h>
#include <3d/lproj.h>
#include <3d/fix14.h>

Func_LongWorldRotateProjectPoint	LongWorldRotateProjectPoint3DI;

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

/* a row of 2.14 times (x, y, z), its sum in 64 bits rounded by the bit shifted out */
static S32
row(S32 m1, S32 m2, S32 m3, S32 x, S32 y, S32 z)
{
	uint64_t s;

	s = (uint64_t)((int64_t)m1 * x);
	s += (uint64_t)((int64_t)m2 * y);
	s += (uint64_t)((int64_t)m3 * z);
	return shrd14c(s);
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
 * LongRotateProjectPoint3DI is lrpro3di.asm LongRotateProjectPoint3DI:
 * the point (x, y, z) turned by Mat as LongRotatePointI turns it, then
 * projected in perspective into (Xp, Yp). The assembly keeps x in Yp and
 * the point turned in Xp and Yp on the way.
 */
void
LongRotateProjectPoint3DI(TYPE_MAT *Mat, S32 x, S32 y, S32 z)
{
	S32 zr;

	Yp = x;
	Xp = row(Mat->I.M11, Mat->I.M12, Mat->I.M13, x, y, z);
	Yp = row(Mat->I.M21, Mat->I.M22, Mat->I.M23, x, y, z);
	zr = row(Mat->I.M31, Mat->I.M32, Mat->I.M33, x, y, z);
	project(Xp, Yp, zr);
}

/* LongWorldRotateProjectPoint3DI is lrpro3di.asm LongWorldRotateProjectPoint3DI: LongRotateProjectPoint3DI by MatriceWorld */
void
LongWorldRotateProjectPoint3DI(S32 x, S32 y, S32 z)
{
	LongRotateProjectPoint3DI(&MatriceWorld, x, y, z);
}
