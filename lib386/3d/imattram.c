#include <system/adeline.h>
#include <3d/datamat.h>
#include <3d/imattra.h>

/*
 * InitMatrixTransM is imattram.asm InitMatrixTransM: MatDst's
 * translation set in the MMX layout, in longs at bytes 32 to 43 (I.M33,
 * I.TX, I.TY) and in words at 24 to 29, 0 at 30 (I.M31, I.M32).
 */
void
InitMatrixTransM(TYPE_MAT *MatDst, S32 tx, S32 ty, S32 tz)
{
	MatDst->I.M33 = tx;
	MatDst->I.TX = ty;
	MatDst->I.TY = tz;
	MatDst->I.M31 = (S32)(((U32)tx & 0xffff) | (U32)ty<<16);
	MatDst->I.M32 = tz & 0xffff;
}
