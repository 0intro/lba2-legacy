#include <stddef.h>
#include <system/adeline.h>
#include <system/chooser.h>
#include <3d/lirot3d.h>

static Func_LongInverseRotatePoint	LongInverseRotatePointInit;

/* lirot3d.asm's LongInverseRotatePoint, set at its first call to the form Chooser picks */
Func_LongInverseRotatePoint	*LongInverseRotatePoint = LongInverseRotatePointInit;

/* LongInverseRotatePointInit is lirot3d.asm LongInverseRotatePointInit: LongInverseRotatePoint set to its form for the CPU, then called */
static void
LongInverseRotatePointInit(TYPE_MAT *Mat, S32 x, S32 y, S32 z)
{
	Chooser_RtnI = (VOID_FUNC*)LongInverseRotatePointI;
	Chooser_RtnF = (VOID_FUNC*)LongInverseRotatePointF;
	Chooser_RtnM = (VOID_FUNC*)LongInverseRotatePointM;
	LongInverseRotatePoint = (Func_LongInverseRotatePoint*)Chooser();
	LongInverseRotatePoint(Mat, x, y, z);
}
