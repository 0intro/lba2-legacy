#include <stdint.h>
#include <system/adeline.h>
#include <3d/camera.h>
#include <3d/lirot3d.h>
#include <3d/fix14.h>

/* a column of 2.14 times (x, y, z), its sum in 64 bits rounded by the bit shifted out */
static S32
col(S32 m1, S32 m2, S32 m3, S32 x, S32 y, S32 z)
{
	uint64_t s;

	s = (uint64_t)((int64_t)m1 * x);
	s += (uint64_t)((int64_t)m2 * y);
	s += (uint64_t)((int64_t)m3 * z);
	return shrd14c(s);
}

/*
 * LongInverseRotatePointI is lirot3di.asm LongInverseRotatePointI:
 * (X0, Y0, Z0) the point (x, y, z) turned by the transpose of Mat's
 * rotation, in 64 bits. The assembly keeps x in Z0 until Z0 takes its
 * result.
 */
void
LongInverseRotatePointI(TYPE_MAT *Mat, S32 x, S32 y, S32 z)
{
	Z0 = x;
	X0 = col(Mat->I.M11, Mat->I.M21, Mat->I.M31, x, y, z);
	Y0 = col(Mat->I.M12, Mat->I.M22, Mat->I.M32, x, y, z);
	Z0 = col(Mat->I.M13, Mat->I.M23, Mat->I.M33, x, y, z);
}
