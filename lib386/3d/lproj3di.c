#include <stdint.h>
#include <system/adeline.h>
#include <3d/camera.h>
#include <3d/datamat.h>
#include <3d/lproj.h>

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
 * LongProjectPoint3DI is lproj3di.asm LongProjectPoint3DI: (Xp, Yp) the
 * point (x, y, z) of the camera's frame projected in perspective, 1, or
 * 0 and (Xp, Yp) both 0x80000000 behind the near plane.
 */
S32
LongProjectPoint3DI(S32 x, S32 y, S32 z)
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
	return 1;
behind:
	Xp = INT32_MIN;
	Yp = INT32_MIN;
	return 0;
}
