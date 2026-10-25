#include <stddef.h>
#include <system/adeline.h>
#include <system/chooser.h>
#include <3d/imat3ds.h>

static Func_InitMatrix	InitMatrix3DSInit;

/* imat3ds.asm's InitMatrix3DS, set at its first call to the form Chooser picks */
Func_InitMatrix	*InitMatrix3DS = InitMatrix3DSInit;

/* InitMatrix3DSInit is imat3ds.asm InitMatrix3DSInit: InitMatrix3DS set to its form for the CPU, then called */
static void
InitMatrix3DSInit(TYPE_MAT *MatDst, S32 alpha, S32 beta, S32 gamma)
{
	Chooser_RtnI = (VOID_FUNC*)InitMatrix3DSI;
	Chooser_RtnF = (VOID_FUNC*)InitMatrix3DSF;
	Chooser_RtnM = (VOID_FUNC*)InitMatrix3DSM;
	InitMatrix3DS = (Func_InitMatrix*)Chooser();
	InitMatrix3DS(MatDst, alpha, beta, gamma);
}
