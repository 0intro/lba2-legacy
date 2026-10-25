#include <system/adeline.h>
#include <3d/datamat.h>
#include <3d/imatstd.h>
#include <3d/lrot3d.h>
#include <3d/rotvect.h>

/*
 * RotateVector is rotvect.asm RotateVector: (X0, Y0, Z0) the vector of
 * length norme along z turned by alpha, beta and gamma, its rotation
 * built by InitMatrixStd in MatrixLib2, both through their pointers.
 */
void
RotateVector(S32 norme, S32 alpha, S32 beta, S32 gamma)
{
	InitMatrixStd(&MatrixLib2, alpha, beta, gamma);
	LongRotatePoint(&MatrixLib2, 0, 0, norme);
}
