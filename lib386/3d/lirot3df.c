#include <stdint.h>
#include <x87.h>
#include <system/adeline.h>
#include <3d/camera.h>
#include <3d/lirot3d.h>

/*
 * LongInverseRotatePointF is lirot3df.asm LongInverseRotatePointF: (X0,
 * Y0, Z0) the point (x, y, z) turned by the transpose of Mat's rotation
 * in floats, on the 387, which loads the point from X0, Y0 and Z0.
 */
void
LongInverseRotatePointF(TYPE_MAT *Mat, S32 x, S32 y, S32 z)
{
	X0 = x;
	Y0 = y;
	Z0 = z;
	fild32(&X0);
	fild32(&Y0);
	fild32(&Z0);
	fldst(2);
	fmul32(&Mat->F.M11);
	fldst(2);
	fmul32(&Mat->F.M21);
	fldst(2);
	fmul32(&Mat->F.M31);
	fldst(5);
	fmul32(&Mat->F.M12);
	fldst(5);
	fmul32(&Mat->F.M22);
	fxch(3);
	faddp(4);
	fxch(6);
	fmul32(&Mat->F.M13);
	fxch(6);
	fldst(4);
	fmul32(&Mat->F.M32);
	fxch(1);
	faddp(3);
	fxch(5);
	fmul32(&Mat->F.M23);
	fxch(1);
	faddp(3);
	fxch(3);
	fmul32(&Mat->F.M33);
	fxch(3);
	faddp(5);
	faddp(3);
	fistp32(&X0);
	faddp(2);
	fistp32(&Y0);
	fistp32(&Z0);
}
