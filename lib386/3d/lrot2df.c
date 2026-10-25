#include <stdint.h>
#include <x87.h>
#include <system/adeline.h>
#include <3d/sintabf.h>
#include <3d/camera.h>
#include <3d/lrot2d.h>

/*
 * LongRotateF is lrot2df.asm LongRotateF: (X0, Z0) the point (x, z)
 * turned by angle in the plane, in floats on the 387, which loads the
 * point from X0 and Z0.
 */
void
LongRotateF(S32 x, S32 z, S32 angle)
{
	X0 = x;
	Z0 = z;
	angle &= 4095;
	if (angle == 0)
		return;
	fild32(&X0);
	fild32(&Z0);
	fldst(1);
	fmul32(&CosTabF[angle]);
	fldst(1);
	fmul32(&SinTabF[angle]);
	fxch(3);
	fmul32(&SinTabF[angle]);
	fxch(1);
	faddp(3);
	fxch(1);
	fmul32(&CosTabF[angle]);
	fxch(1);
	fsubp(1);
	fxch(1);
	fistp32(&X0);
	fistp32(&Z0);
}
