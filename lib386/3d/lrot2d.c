#include <stddef.h>
#include <system/adeline.h>
#include <system/chooser.h>
#include <3d/lrot2d.h>

static Func_LongRotate	LongRotateInit;

/* lrot2d.asm's LongRotate, set at its first call to the form Chooser picks */
Func_LongRotate	*LongRotate = LongRotateInit;

/* LongRotateInit is lrot2d.asm LongRotateInit: LongRotate set to its form for the CPU, then called */
static void
LongRotateInit(S32 x, S32 z, S32 angle)
{
	Chooser_RtnI = (VOID_FUNC*)LongRotateI;
	Chooser_RtnF = (VOID_FUNC*)LongRotateF;
	Chooser_RtnM = (VOID_FUNC*)LongRotateM;
	LongRotate = (Func_LongRotate*)Chooser();
	LongRotate(x, z, angle);
}
