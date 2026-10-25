#include <system/adeline.h>
#include <3d/datamat.h>
#include <3d/imatstd.h>
#include <3d/mulmat.h>
#include <3d/rotmat.h>

/*
 * RotateMatrixU is rotmatu.asm RotateMatrixU: MatDst = MatSrc times the
 * rotation InitMatrixStd builds in MatrixLib2, both through their
 * pointers.
 */
void
RotateMatrixU(TYPE_MAT *MatDst, TYPE_MAT *MatSrc, S32 alpha, S32 beta, S32 gamma)
{
	InitMatrixStd(&MatrixLib2, alpha, beta, gamma);
	MulMatrix((S32*)MatDst, (S32*)&MatrixLib2, (S32*)MatSrc);
}
