#include <stdint.h>
#include <x87.h>
#include <system/adeline.h>
#include <3d/camera.h>
#include <3d/datamat.h>
#include <3d/lproj.h>

/*
 * LongProjectPoint3DF is lproj3df.asm LongProjectPoint3DF: (Xp, Yp) the
 * point (x, y, z) of the camera's frame projected in perspective on the
 * 387 by FRatioX and FRatioY, 1, or 0 and (Xp, Yp) both 0x80000000
 * behind the near plane. s is the two longs the assembly pushes.
 */
S32
LongProjectPoint3DF(S32 x, S32 y, S32 z)
{
	S32 s[2];

	if (z > CameraZrClip) {
		Xp = INT32_MIN;
		Yp = INT32_MIN;
		return 0;
	}
	s[1] = (S32)((U32)CameraZr - (U32)z);
	fild32(&s[1]);
	fdivr32(&FRatioX);
	s[1] = (S32)((U32)x - (U32)CameraXr);
	s[0] = (S32)((U32)y - (U32)CameraYr);
	fild32(&s[0]);
	fild32(&s[1]);
	fxch(2);
	fmulsti(1);
	fmulp(2);
	fmul32(&FRatioY);
	fxch(1);
	fistp32(&s[1]);
	fistp32(&s[0]);
	Xp = (S32)((U32)s[1] + (U32)XCentre);
	Yp = (S32)((U32)s[0] + (U32)YCentre);
	return 1;
}
