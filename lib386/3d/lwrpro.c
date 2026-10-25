#include <system/adeline.h>
#include <3d/datamat.h>
#include <3d/lproj.h>

/* lwrpro.asm's LongWorldRotateProjectPoint, at first LongWorldRotateProjectPoint3D's, as SetProjection and SetIsoProjection set it */
Func_LongWorldRotateProjectPoint	*LongWorldRotateProjectPoint = LongWorldRotateProjectPointInit;

/*
 * LongWorldRotateProjectPointInit is lwrpro.asm
 * LongWorldRotateProjectPointInit: LongWorldRotateProjectPoint3D called,
 * then LongWorldRotateProjectPoint set to it. The assembly keeps its
 * caller's return address in temp across the call.
 */
void
LongWorldRotateProjectPointInit(S32 x, S32 y, S32 z)
{
	LongWorldRotateProjectPoint3D(x, y, z);
	LongWorldRotateProjectPoint = LongWorldRotateProjectPoint3D;
}
