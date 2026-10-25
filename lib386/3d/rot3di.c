#include <stdint.h>
#include <system/adeline.h>
#include <3d/camera.h>
#include <3d/rot3d.h>
#include <3d/fix14.h>

/* a row of 2.14 times (x, y, z), in 32 bits, 2^13 added before the shift */
static S32
row(S32 m1, S32 m2, S32 m3, S32 x, S32 y, S32 z)
{
	return sar14h((U32)m1*(U32)x + (U32)m2*(U32)y + (U32)m3*(U32)z);
}

/* RotatePointI is rot3di.asm RotatePointI: (X0, Y0, Z0) the point (x, y, z) turned by Mat's rotation, in 32 bits */
void
RotatePointI(TYPE_MAT *Mat, S32 x, S32 y, S32 z)
{
	X0 = row(Mat->I.M11, Mat->I.M12, Mat->I.M13, x, y, z);
	Y0 = row(Mat->I.M21, Mat->I.M22, Mat->I.M23, x, y, z);
	Z0 = row(Mat->I.M31, Mat->I.M32, Mat->I.M33, x, y, z);
}
