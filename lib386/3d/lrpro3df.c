#include <stdint.h>
#include <x87.h>
#include <system/adeline.h>
#include <3d/datamat.h>
#include <3d/camera.h>
#include <3d/lproj.h>

Func_LongWorldRotateProjectPoint	LongWorldRotateProjectPoint3DF;

/*
 * LongRotateProjectPoint3DF is lrpro3df.asm LongRotateProjectPoint3DF:
 * meant to turn the point (x, y, z) by Mat on the 387 and project it in
 * perspective into (Xp, Yp), Xp and Yp both 0x80000000 behind the near
 * plane. Its stack goes astray: it pairs x with the matrix's third
 * column and z with its first, adds into registers it has emptied, and
 * leaves the 387's stack deeper than it found it. The C computes the
 * same. t is the long the assembly pushes, z then the depth as a float.
 */
void
LongRotateProjectPoint3DF(TYPE_MAT *Mat, S32 x, S32 y, S32 z)
{
	S32 t;

	t = z;
	Yp = y;
	Xp = x;
	fild32(&t);
	fild32(&Yp);
	fild32(&Xp);
	fldst(2);
	fmul32(&Mat->F.M31);
	fldst(2);
	fmul32(&Mat->F.M32);
	fldst(2);
	fmul32(&Mat->F.M33);
	fldst(5);
	fmul32(&Mat->F.M21);
	fldst(5);
	fmul32(&Mat->F.M22);
	fxch(3);
	faddp(4);
	fxch(6);
	fmul32(&Mat->F.M11);
	fxch(6);
	fldst(4);
	fmul32(&Mat->F.M23);
	fxch(1);
	faddp(3);
	fxch(5);
	fmul32(&Mat->F.M12);
	fild32(&CameraZrClip);
	fxch(2);
	faddp(4);
	fxch(4);
	fmul32(&Mat->F.M13);
	fxch(4);
	faddp(6);
	fsubrp(2);
	faddp(5);
	faddp(3);
	fst32((float*)&t);
	fxch(1);
	faddp(3);
	if (t < 0) {
		Xp = INT32_MIN;
		Yp = INT32_MIN;
		fsubp(0);
		fsubp(0);
		fsubp(0);
		return;
	}
	fild32(&NearClip);
	fild32(&CameraYr);
	fild32(&CameraXr);
	fxch(2);
	faddp(3);
	fsubp(3);
	fsubp(3);
	fdivr32(&FRatioX);
	fmulsti(1);
	fmulp(2);
	fmul32(&FRatioY);
	fxch(1);
	fistp32(&Xp);
	fistp32(&Yp);
	Xp = (S32)((U32)Xp + (U32)XCentre);
	Yp = (S32)((U32)Yp + (U32)YCentre);
}

/* LongWorldRotateProjectPoint3DF is lrpro3df.asm LongWorldRotateProjectPoint3DF: LongRotateProjectPoint3DF by MatriceWorld */
void
LongWorldRotateProjectPoint3DF(S32 x, S32 y, S32 z)
{
	LongRotateProjectPoint3DF(&MatriceWorld, x, y, z);
}
