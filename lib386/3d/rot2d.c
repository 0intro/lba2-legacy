#include <stddef.h>
#include <system/adeline.h>
#include <system/chooser.h>
#include <3d/rot2d.h>

static Func_Rotate	RotateInit;

/* rot2d.asm's Rotate, set at its first call to the form Chooser picks */
Func_Rotate	*Rotate = RotateInit;

/* RotateInit is rot2d.asm RotateInit: Rotate set to its form for the CPU, then called */
static void
RotateInit(S32 x, S32 z, S32 angle)
{
	Chooser_RtnI = (VOID_FUNC*)RotateI;
	Chooser_RtnF = (VOID_FUNC*)LongRotateF;
	Chooser_RtnM = (VOID_FUNC*)RotateM;
	Rotate = (Func_Rotate*)Chooser();
	Rotate(x, z, angle);
}
