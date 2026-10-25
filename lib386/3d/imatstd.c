#include <stddef.h>
#include <system/adeline.h>
#include <system/chooser.h>
#include <3d/imatstd.h>

static Func_InitMatrix	InitMatrixStdInit;

/* imatstd.asm's InitMatrixStd, set at its first call to the form Chooser picks */
Func_InitMatrix	*InitMatrixStd = InitMatrixStdInit;

/* InitMatrixStdInit is imatstd.asm InitMatrixStdInit: InitMatrixStd set to its form for the CPU, then called */
static void
InitMatrixStdInit(TYPE_MAT *MatDst, S32 alpha, S32 beta, S32 gamma)
{
	Chooser_RtnI = (VOID_FUNC*)InitMatrixStdI;
	Chooser_RtnF = (VOID_FUNC*)InitMatrixStdF;
	Chooser_RtnM = (VOID_FUNC*)InitMatrixStdM;
	InitMatrixStd = (Func_InitMatrix*)Chooser();
	InitMatrixStd(MatDst, alpha, beta, gamma);
}
