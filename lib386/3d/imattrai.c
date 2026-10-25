#include <system/adeline.h>
#include <3d/datamat.h>
#include <3d/imattra.h>

/* InitMatrixTransI is imattrai.asm InitMatrixTransI: MatDst's translation set */
void
InitMatrixTransI(TYPE_MAT *MatDst, S32 tx, S32 ty, S32 tz)
{
	MatDst->I.TX = tx;
	MatDst->I.TY = ty;
	MatDst->I.TZ = tz;
}
