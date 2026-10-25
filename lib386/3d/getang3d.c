#include <stdint.h>
#include <system/adeline.h>
#include <3d/camera.h>
#include <3d/sqrroot.h>
#include <3d/getang2d.h>
#include <3d/getang3d.h>

/*
 * GetAngleVector3D is getang3d.asm GetAngleVector3D: the angles of the
 * vector (x, y, z), Y0 about y and X0, which it returns too, about x.
 */
S32
GetAngleVector3D(S32 x, S32 y, S32 z)
{
	uint64_t s;
	U32 d;

	Y0 = (S32)((2048 - (U32)GetAngleVector2D(x, z)) & 4095);
	s = (uint64_t)((int64_t)z * z) + (uint64_t)((int64_t)x * x);
	d = QSqr((U32)s, (U32)(s >> 32));
	X0 = (S32)((0 - (U32)GetAngleVector2D(y, (S32)d)) & 4095);
	return X0;
}
