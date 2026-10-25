#include <stddef.h>
#include <system/adeline.h>
#include <system/chooser.h>
#include <3d/datamat.h>
#include <3d/lproj.h>

static Func_LongProjectPoint	LongProjectPoint3DInit;

/* lproj3d.asm's LongProjectPoint3D, set at its first call to the form Chooser picks */
Func_LongProjectPoint	*LongProjectPoint3D = LongProjectPoint3DInit;

/* LongProjectPoint3DInit is lproj3d.asm LongProjectPoint3DInit: LongProjectPoint3D set to its form for the CPU, the integers' for MMX, then called */
static S32
LongProjectPoint3DInit(S32 x, S32 y, S32 z)
{
	Chooser_RtnI = (VOID_FUNC*)LongProjectPoint3DI;
	Chooser_RtnF = (VOID_FUNC*)LongProjectPoint3DF;
	Chooser_RtnM = (VOID_FUNC*)LongProjectPoint3DI;
	LongProjectPoint3D = (Func_LongProjectPoint*)Chooser();
	return LongProjectPoint3D(x, y, z);
}
