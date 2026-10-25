#include <stddef.h>
#include <system/adeline.h>
#include <system/chooser.h>
#include <3d/datamat.h>
#include <3d/lproj.h>

static Func_LongRotateProjectPoint	LongRotateProjectPoint3DInit;

/* lrpro3d.asm's LongRotateProjectPoint3D, set at its first call to the form Chooser picks */
Func_LongRotateProjectPoint	*LongRotateProjectPoint3D = LongRotateProjectPoint3DInit;

/* LongRotateProjectPoint3DInit is lrpro3d.asm LongRotateProjectPoint3DInit: LongRotateProjectPoint3D set to its form for the CPU, then called */
static void
LongRotateProjectPoint3DInit(TYPE_MAT *Mat, S32 x, S32 y, S32 z)
{
	Chooser_RtnI = (VOID_FUNC*)LongRotateProjectPoint3DI;
	Chooser_RtnF = (VOID_FUNC*)LongRotateProjectPoint3DF;
	Chooser_RtnM = (VOID_FUNC*)LongRotateProjectPoint3DM;
	LongRotateProjectPoint3D = (Func_LongRotateProjectPoint*)Chooser();
	LongRotateProjectPoint3D(Mat, x, y, z);
}
