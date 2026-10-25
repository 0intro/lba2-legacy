#include <stdint.h>
#include <system/adeline.h>
#include <3d/sqrroot.h>
#include <3d/distance.h>

/* the square of d, a long, in 64 bits */
static uint64_t
square(S32 d)
{
	return (uint64_t)((int64_t)d * d);
}

/* Distance2D is distance.asm Distance2D: the distance from (x0, y0) to (x1, y1), its differences taken in 32 bits */
U32
Distance2D(S32 x0, S32 y0, S32 x1, S32 y1)
{
	uint64_t s;

	s = square((S32)((U32)x0 - (U32)x1)) + square((S32)((U32)y0 - (U32)y1));
	return QSqr((U32)s, (U32)(s >> 32));
}

/* Distance3D is distance.asm Distance3D: the distance from (x0, y0, z0) to (x1, y1, z1), as Distance2D */
U32
Distance3D(S32 x0, S32 y0, S32 z0, S32 x1, S32 y1, S32 z1)
{
	uint64_t s;

	s = square((S32)((U32)x0 - (U32)x1)) + square((S32)((U32)y0 - (U32)y1));
	s += square((S32)((U32)z0 - (U32)z1));
	return QSqr((U32)s, (U32)(s >> 32));
}
