#include <system/adeline.h>
#include <3d/imat.h>
#include <3d/imatstd.h>
#include <3d/imat3ds.h>

static Func_InitMatrix	InitMatrixInitStd;

/* imat.asm's InitMatrix: the camera's rotation, at first InitMatrixStd's */
Func_InitMatrix	*InitMatrix = InitMatrixInitStd;

/* InitMatrixInitStd is imat.asm InitMatrixInitStd: InitMatrixStd called, then InitMatrix set to the form it took */
static void
InitMatrixInitStd(TYPE_MAT *MatDst, S32 alpha, S32 beta, S32 gamma)
{
	InitMatrixStd(MatDst, alpha, beta, gamma);
	InitMatrix = InitMatrixStd;
}

/*
 * InitMatrixInit3DS is imat.asm InitMatrixInit3DS: InitMatrix3DS called,
 * then InitMatrix set to the form it took. Matrix3DS, which was to set
 * InitMatrix to it, sets InitMatrixInitStd, so that it is dead in the
 * game. Its linkage is external so that the tests call it.
 */
void
InitMatrixInit3DS(TYPE_MAT *MatDst, S32 alpha, S32 beta, S32 gamma)
{
	InitMatrix3DS(MatDst, alpha, beta, gamma);
	InitMatrix = InitMatrix3DS;
}

/* MatrixStd is imat.asm MatrixStd, imat.h's MatrixSTD: InitMatrix back to InitMatrixInitStd */
void
MatrixStd(void)
{
	InitMatrix = InitMatrixInitStd;
}

/* Matrix3DS is imat.asm Matrix3DS: InitMatrix back to InitMatrixInitStd too */
void
Matrix3DS(void)
{
	InitMatrix = InitMatrixInitStd;
}
