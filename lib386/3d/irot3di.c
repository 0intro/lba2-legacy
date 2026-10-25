#include <stdint.h>
#include <system/adeline.h>
#include <3d/camera.h>
#include <3d/irot3d.h>
#include <3d/fix14.h>

/* a column of 2.14 times (x, y, z), in 32 bits, 2^13 added before the shift */
static S32
col(S32 m1, S32 m2, S32 m3, S32 x, S32 y, S32 z)
{
	return sar14h((U32)m1*(U32)x + (U32)m2*(U32)y + (U32)m3*(U32)z);
}

/* InverseRotatePointI is irot3di.asm InverseRotatePointI: (X0, Y0, Z0) the point (x, y, z) turned by the transpose of Mat's rotation, in 32 bits */
void
InverseRotatePointI(TYPE_MAT *Mat, S32 x, S32 y, S32 z)
{
	X0 = col(Mat->I.M11, Mat->I.M21, Mat->I.M31, x, y, z);
	Y0 = col(Mat->I.M12, Mat->I.M22, Mat->I.M32, x, y, z);
	Z0 = col(Mat->I.M13, Mat->I.M23, Mat->I.M33, x, y, z);
}
