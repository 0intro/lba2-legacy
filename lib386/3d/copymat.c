#include <stddef.h>
#include <system/adeline.h>
#include <system/chooser.h>
#include <3d/copymat.h>

static Func_CopyFlipMatrix	CopyMatrixInit;

/* copymat.asm's CopyMatrix, set at its first call to the form Chooser picks */
Func_CopyFlipMatrix	*CopyMatrix = CopyMatrixInit;

/* CopyMatrixInit is copymat.asm CopyMatrixInit: CopyMatrix set to its form for the CPU, then called */
static void
CopyMatrixInit(TYPE_MAT *MatDst, TYPE_MAT *MatSrc)
{
	Chooser_RtnI = (VOID_FUNC*)CopyMatrixI;
	Chooser_RtnF = (VOID_FUNC*)CopyMatrixF;
	Chooser_RtnM = (VOID_FUNC*)CopyMatrixM;
	CopyMatrix = (Func_CopyFlipMatrix*)Chooser();
	CopyMatrix(MatDst, MatSrc);
}
