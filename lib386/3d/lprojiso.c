#include <system/adeline.h>
#include <3d/camera.h>
#include <3d/datamat.h>
#include <3d/lproj.h>

/*
 * LongProjectPointIso is lprojiso.asm LongProjectPointIso: (Xp, Yp) the
 * point (x, y, z) about the camera projected in isometry, its result -1.
 */
S32
LongProjectPointIso(S32 x, S32 y, S32 z)
{
	U32 dx, dy, dz;

	dx = (U32)x - (U32)CameraX;
	dy = (U32)y - (U32)CameraY;
	dz = (U32)z - (U32)CameraZ;
	Xp = (S32)((U32)((S32)((dx - dz)*3) >> 6) + (U32)XCentre);
	Yp = (S32)((U32)((S32)((dz + dx)*6 - dy*15) >> 8) + (U32)YCentre + 1);
	return -1;
}

/* LongWorldRotateProjectPointIso is lprojiso.asm LongWorldRotateProjectPointIso, LongProjectPointIso's entry by another name */
void
LongWorldRotateProjectPointIso(S32 x, S32 y, S32 z)
{
	LongProjectPointIso(x, y, z);
}
