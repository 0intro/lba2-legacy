#include <stdint.h>
#include <system/adeline.h>
#include <3d/datamat.h>
#include <3d/camera.h>
#include <3d/lproj.h>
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

/* (Xp, Yp) the point (x, y, z) about the camera projected in isometry, as LongProjectPointIso projects it */
static void
iso(U32 x, U32 y, U32 z)
{
	Xp = (S32)((U32)((S32)((x - z)*3) >> 6) + (U32)XCentre);
	Yp = (S32)((U32)((S32)((z + x)*6 - y*15) >> 8) + (U32)YCentre + 1);
}

/*
 * LongRotateProjectPointIsoI is lrproisi.asm LongRotateProjectPointIsoI:
 * the point (x, y, z) turned by Mat as LongRotatePointI turns it, then
 * projected in isometry into (Xp, Yp). The assembly keeps x in Yp and
 * the point turned in Xp and Yp on the way.
 */
void
LongRotateProjectPointIsoI(TYPE_MAT *Mat, S32 x, S32 y, S32 z)
{
	S32 zr;

	Yp = x;
	Xp = row(Mat->I.M11, Mat->I.M12, Mat->I.M13, x, y, z);
	Yp = row(Mat->I.M21, Mat->I.M22, Mat->I.M23, x, y, z);
	zr = row(Mat->I.M31, Mat->I.M32, Mat->I.M33, x, y, z);
	iso((U32)Xp - (U32)CameraX, (U32)Yp - (U32)CameraY, (U32)zr - (U32)CameraZ);
}
