#include <stddef.h>
#include <system/adeline.h>
#include <system/chooser.h>
#include <3d/irot3d.h>

static Func_InverseRotatePoint	InverseRotatePointInit;

/* irot3d.asm's InverseRotatePoint, set at its first call to the form Chooser picks */
Func_InverseRotatePoint	*InverseRotatePoint = InverseRotatePointInit;

/* InverseRotatePointInit is irot3d.asm InverseRotatePointInit: InverseRotatePoint set to its form for the CPU, then called */
static void
InverseRotatePointInit(TYPE_MAT *Mat, S32 x, S32 y, S32 z)
{
	Chooser_RtnI = (VOID_FUNC*)InverseRotatePointI;
	Chooser_RtnF = (VOID_FUNC*)LongInverseRotatePointF;
	Chooser_RtnM = (VOID_FUNC*)InverseRotatePointM;
	InverseRotatePoint = (Func_InverseRotatePoint*)Chooser();
	InverseRotatePoint(Mat, x, y, z);
}
