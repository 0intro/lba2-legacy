#include <stddef.h>
#include <system/adeline.h>
#include <system/chooser.h>
#include <3d/rotmat.h>

Func_RotateMatrix	RotateMatrixInit;

/* rotmat.asm's RotateMatrix, set at its first call to the form Chooser picks */
Func_RotateMatrix	*RotateMatrix = RotateMatrixInit;

/*
 * RotateMatrixInit is rotmat.asm RotateMatrixInit: RotateMatrix set to
 * its form for the CPU, then called, RotateMatrixU for the 387 and MMX.
 */
void
RotateMatrixInit(TYPE_MAT *MatDst, TYPE_MAT *MatSrc, S32 x, S32 y, S32 z)
{
	Chooser_RtnI = (VOID_FUNC*)RotateMatrixI;
	Chooser_RtnF = (VOID_FUNC*)RotateMatrixU;
	Chooser_RtnM = (VOID_FUNC*)RotateMatrixU;
	RotateMatrix = (Func_RotateMatrix*)Chooser();
	RotateMatrix(MatDst, MatSrc, x, y, z);
}
