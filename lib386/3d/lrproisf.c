#include <stdint.h>
#include <x87.h>
#include <system/adeline.h>
#include <3d/datamat.h>
#include <3d/camera.h>
#include <3d/lproj.h>

/* (Xp, Yp) the point (x, y, z) about the camera projected in isometry, as LongProjectPointIso projects it */
static void
iso(U32 x, U32 y, U32 z)
{
	Xp = (S32)((U32)((S32)((x - z)*3) >> 6) + (U32)XCentre);
	Yp = (S32)((U32)((S32)((z + x)*6 - y*15) >> 8) + (U32)YCentre + 1);
}

/*
 * LongRotateProjectPointIsoF is lrproisf.asm LongRotateProjectPointIsoF:
 * the point (x, y, z) turned by Mat as LongRotatePointF turns it, from
 * Xp, Yp and t, the long the assembly pushes, then projected in
 * isometry into (Xp, Yp).
 */
void
LongRotateProjectPointIsoF(TYPE_MAT *Mat, S32 x, S32 y, S32 z)
{
	S32 t;

	Xp = x;
	Yp = y;
	t = z;
	fild32(&Xp);
	fild32(&Yp);
	fild32(&t);
	fldst(2);
	fmul32(&Mat->F.M11);
	fldst(2);
	fmul32(&Mat->F.M12);
	fldst(2);
	fmul32(&Mat->F.M13);
	fldst(5);
	fmul32(&Mat->F.M21);
	fldst(5);
	fmul32(&Mat->F.M22);
	fxch(3);
	faddp(4);
	fxch(6);
	fmul32(&Mat->F.M31);
	fxch(6);
	fldst(4);
	fmul32(&Mat->F.M23);
	fxch(1);
	faddp(3);
	fxch(5);
	fmul32(&Mat->F.M32);
	fxch(1);
	faddp(3);
	fxch(3);
	fmul32(&Mat->F.M33);
	fxch(3);
	faddp(5);
	faddp(3);
	fistp32(&Xp);
	faddp(2);
	fistp32(&Yp);
	fistp32(&t);
	iso((U32)Xp - (U32)CameraX, (U32)Yp - (U32)CameraY, (U32)t - (U32)CameraZ);
}
