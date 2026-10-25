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
 * then InitMatrix set to the form it took. Its linkage is external so
 * that the tests call it.
 */
void
InitMatrixInit3DS(TYPE_MAT *MatDst, S32 alpha, S32 beta, S32 gamma)
{
	InitMatrix3DS(MatDst, alpha, beta, gamma);
	InitMatrix = InitMatrix3DS;
}

/* MatrixStd is imat.asm MatrixStd: InitMatrix back to InitMatrixInitStd */
void
MatrixStd(void)
{
	InitMatrix = InitMatrixInitStd;
}

/* Matrix3DS is imat.asm Matrix3DS: InitMatrix to InitMatrixInit3DS */
void
Matrix3DS(void)
{
	/*
	 * FIXED: LBA2.DOS and LBA2.EXE set InitMatrix to InitMatrixInitStd,
	 * as MatrixStd does, so that a 3DS matrix is never computed. The
	 * assembly and the C set InitMatrixInit3DS.
	 */
	InitMatrix = InitMatrixInit3DS;
}
