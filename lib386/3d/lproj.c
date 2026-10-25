#include <system/adeline.h>
#include <3d/datamat.h>
#include <3d/lproj.h>

/* lproj.asm's LongProjectPoint, at first LongProjectPoint3D's, as SetProjection and SetIsoProjection set it */
Func_LongProjectPoint	*LongProjectPoint = LongProjectPointInit;

/* LongProjectPointInit is lproj.asm LongProjectPointInit: LongProjectPoint3D called, then LongProjectPoint set to it */
S32
LongProjectPointInit(S32 x, S32 y, S32 z)
{
	S32 r;

	r = LongProjectPoint3D(x, y, z);
	LongProjectPoint = LongProjectPoint3D;
	return r;
}
