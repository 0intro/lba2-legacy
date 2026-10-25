#include <stdint.h>
#include <system/adeline.h>
#include <3d/camera.h>
#include <3d/lrot3d.h>
#include <3d/fix14.h>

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
 * LongRotatePointI is lrot3di.asm LongRotatePointI: (X0, Y0, Z0) the
 * point (x, y, z) turned by Mat's rotation, in 64 bits. The assembly
 * keeps x in Z0 until Z0 takes its result.
 */
void
LongRotatePointI(TYPE_MAT *Mat, S32 x, S32 y, S32 z)
{
	Z0 = x;
	X0 = row(Mat->I.M11, Mat->I.M12, Mat->I.M13, x, y, z);
	Y0 = row(Mat->I.M21, Mat->I.M22, Mat->I.M23, x, y, z);
	Z0 = row(Mat->I.M31, Mat->I.M32, Mat->I.M33, x, y, z);
}
