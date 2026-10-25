#include <stddef.h>
#include <system/adeline.h>
#include <system/chooser.h>
#include <3d/lrot3d.h>

static Func_LongRotatePoint	LongRotatePointInit;

/* lrot3d.asm's LongRotatePoint, set at its first call to the form Chooser picks */
Func_LongRotatePoint	*LongRotatePoint = LongRotatePointInit;

/* LongRotatePointInit is lrot3d.asm LongRotatePointInit: LongRotatePoint set to its form for the CPU, then called */
static void
LongRotatePointInit(TYPE_MAT *Mat, S32 x, S32 y, S32 z)
{
	Chooser_RtnI = (VOID_FUNC*)LongRotatePointI;
	Chooser_RtnF = (VOID_FUNC*)LongRotatePointF;
	Chooser_RtnM = (VOID_FUNC*)LongRotatePointM;
	LongRotatePoint = (Func_LongRotatePoint*)Chooser();
	LongRotatePoint(Mat, x, y, z);
}
