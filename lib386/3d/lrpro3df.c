#include <stdint.h>
#include <x87.h>
#include <system/adeline.h>
#include <3d/datamat.h>
#include <3d/camera.h>
#include <3d/lproj.h>

Func_LongWorldRotateProjectPoint	LongWorldRotateProjectPoint3DF;

/*
 * LongRotateProjectPoint3DF is lrpro3df.asm LongRotateProjectPoint3DF:
 * the point (x, y, z) turned by Mat on the 387 and projected in
 * perspective into (Xp, Yp), Xp and Yp both 0x80000000 behind the near
 * plane. t is the long the assembly pushes, z then the depth as a
 * float.
 */
void
LongRotateProjectPoint3DF(TYPE_MAT *Mat, S32 x, S32 y, S32 z)
{
	S32 t;

	t = z;
	Yp = y;
	Xp = x;
	/*
	 * FIXED: LBA2.DOS and LBA2.EXE pair x with the matrix's third column
	 * and z with its first, add into registers they have emptied, and
	 * leave the 387's stack deeper than they found it. The assembly and
	 * the C turn the point by the matrix's rows, as LongRotatePointF
	 * does, and leave Z", Y' and X' alone on the stack.
	 */
	fild32(&Xp);
	fild32(&Yp);
	fild32(&t);
	fldst(2);
	fmul32(&Mat->F.M11);
	fldst(2);
	fmul32(&Mat->F.M12);
	faddp(1);
	fldst(1);
	fmul32(&Mat->F.M13);
	faddp(1);
	fldst(3);
	fmul32(&Mat->F.M21);
	fldst(3);
	fmul32(&Mat->F.M22);
	faddp(1);
	fldst(2);
	fmul32(&Mat->F.M23);
	faddp(1);
	fxch(4);
	fmul32(&Mat->F.M31);
	fxch(3);
	fmul32(&Mat->F.M32);
	faddp(3);
	fxch(1);
	fmul32(&Mat->F.M33);
	faddp(2);
	fild32(&CameraZrClip);
	fsubrp(2);
	fxch(2);
	fxch(1);
	fst32((float*)&t);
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
