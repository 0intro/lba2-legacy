#include <stddef.h>
#include <system/adeline.h>
#include <system/chooser.h>
#include <3d/datamat.h>
#include <3d/imattra.h>

static Func_InitMatrixTrans	InitMatrixTransInit;

/* imattra.asm's InitMatrixTrans, set at its first call to the form Chooser picks */
Func_InitMatrixTrans	*InitMatrixTrans = InitMatrixTransInit;

/* InitMatrixTransInit is imattra.asm InitMatrixTransInit: InitMatrixTrans set to its form for the CPU, then called */
static void
InitMatrixTransInit(TYPE_MAT *MatDst, S32 tx, S32 ty, S32 tz)
{
	Chooser_RtnI = (VOID_FUNC*)InitMatrixTransI;
	Chooser_RtnF = (VOID_FUNC*)InitMatrixTransF;
	Chooser_RtnM = (VOID_FUNC*)InitMatrixTransM;
	InitMatrixTrans = (Func_InitMatrixTrans*)Chooser();
	InitMatrixTrans(MatDst, tx, ty, tz);
}
