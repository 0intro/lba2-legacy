#include <system/adeline.h>
#include <3d/datamat.h>
#include <3d/proj.h>
#include <3d/camera.h>
#include <3d/lproj.h>

/* lrpro.asm's LongRotateProjectPoint, at first the form for the projection, as SetProjection and SetIsoProjection set it */
Func_LongRotateProjectPoint	*LongRotateProjectPoint = LongRotateProjectPointInit;

/*
 * LongRotateProjectPointInit is lrpro.asm LongRotateProjectPointInit:
 * LongRotateProjectPoint3D called in 3D, LongRotateProjectPointIso
 * otherwise, then LongRotateProjectPoint set to it. The assembly keeps
 * its caller's return address in temp across the call.
 */
void
LongRotateProjectPointInit(TYPE_MAT *Mat, S32 x, S32 y, S32 z)
{
	if (TypeProj == TYPE_3D) {
		LongRotateProjectPoint3D(Mat, x, y, z);
		LongRotateProjectPoint = LongRotateProjectPoint3D;
	} else {
		LongRotateProjectPointIso(Mat, x, y, z);
		LongRotateProjectPoint = LongRotateProjectPointIso;
	}
}
