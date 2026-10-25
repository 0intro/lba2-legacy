#include <stddef.h>
#include <system/adeline.h>
#include <system/chooser.h>
#include <3d/rot3d.h>

static Func_RotatePoint	RotatePointInit;
static Func_RotatePoint	RotatePointInitNoMMX;

/* rot3d.asm's RotatePoint, set at its first call to the form Chooser picks */
Func_RotatePoint	*RotatePoint = RotatePointInit;

/* rot3d.asm's RotatePointNoMMX, the same but for MMX, which the 387's users take to spare an emms */
Func_RotatePoint	*RotatePointNoMMX = RotatePointInitNoMMX;

/* RotatePointInit is rot3d.asm RotatePointInit: RotatePoint set to its form for the CPU, then called */
static void
RotatePointInit(TYPE_MAT *Mat, S32 x, S32 y, S32 z)
{
	Chooser_RtnI = (VOID_FUNC*)RotatePointI;
	Chooser_RtnF = (VOID_FUNC*)LongRotatePointF;
	Chooser_RtnM = (VOID_FUNC*)RotatePointM;
	RotatePoint = (Func_RotatePoint*)Chooser();
	RotatePoint(Mat, x, y, z);
}

/* RotatePointInitNoMMX is rot3d.asm RotatePointInitNoMMX: RotatePointNoMMX set to its form for the CPU, the integers' or the 387's, then called */
static void
RotatePointInitNoMMX(TYPE_MAT *Mat, S32 x, S32 y, S32 z)
{
	Chooser_RtnI = (VOID_FUNC*)RotatePointI;
	Chooser_RtnF = (VOID_FUNC*)LongRotatePointF;
	RotatePointNoMMX = (Func_RotatePoint*)Chooser();
	RotatePointNoMMX(Mat, x, y, z);
}
