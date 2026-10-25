#include <stdint.h>
#include <x87.h>
#include <system/adeline.h>
#include <3d/datamat.h>
#include <3d/imattra.h>

/* InitMatrixTransF is imattraf.asm InitMatrixTransF: MatDst's translation set in floats, rounded by the 387 */
void
InitMatrixTransF(TYPE_MAT *MatDst, S32 tx, S32 ty, S32 tz)
{
	fild32(&tz);
	fild32(&ty);
	fild32(&tx);
	fstp32(&MatDst->F.TX);
	fstp32(&MatDst->F.TY);
	fstp32(&MatDst->F.TZ);
}
