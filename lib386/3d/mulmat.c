#include <stddef.h>
#include <system/adeline.h>
#include <system/chooser.h>
#include <3d/mulmat.h>

static Func_MulMatrix	MulMatrixInit;

/* mulmat.asm's MulMatrix, set at its first call to the form Chooser picks */
Func_MulMatrix	*MulMatrix = MulMatrixInit;

/* MulMatrixInit is mulmat.asm MulMatrixInit: MulMatrix set to its form for the CPU, then called */
static void
MulMatrixInit(S32 *MatDst, S32 *MatSrc1, S32 *MatSrc2)
{
	Chooser_RtnI = (VOID_FUNC*)MulMatrixI;
	Chooser_RtnF = (VOID_FUNC*)MulMatrixF;
	Chooser_RtnM = (VOID_FUNC*)MulMatrixM;
	MulMatrix = (Func_MulMatrix*)Chooser();
	MulMatrix(MatDst, MatSrc1, MatSrc2);
}
