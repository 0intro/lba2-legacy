#include <stddef.h>
#include <system/adeline.h>
#include <system/chooser.h>
#include <3d/datamat.h>
#include <3d/lproj.h>

Func_LongWorldRotateProjectPoint	LongWorldRotateProjectPoint3DI;
Func_LongWorldRotateProjectPoint	LongWorldRotateProjectPoint3DF;

static Func_LongWorldRotateProjectPoint	LongWorldRotateProjectPoint3DInit;

/* lwrpro3d.asm's LongWorldRotateProjectPoint3D, set at its first call to the form Chooser picks */
Func_LongWorldRotateProjectPoint	*LongWorldRotateProjectPoint3D = LongWorldRotateProjectPoint3DInit;

/* LongWorldRotateProjectPoint3DInit is lwrpro3d.asm LongWorldRotateProjectPoint3DInit: LongWorldRotateProjectPoint3D set to its form for the CPU, the integers' or the 387's, then called */
static void
LongWorldRotateProjectPoint3DInit(S32 x, S32 y, S32 z)
{
	Chooser_RtnI = (VOID_FUNC*)LongWorldRotateProjectPoint3DI;
	Chooser_RtnF = (VOID_FUNC*)LongWorldRotateProjectPoint3DF;
	LongWorldRotateProjectPoint3D = (Func_LongWorldRotateProjectPoint*)Chooser();
	LongWorldRotateProjectPoint3D(x, y, z);
}
