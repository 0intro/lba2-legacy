#include <stdint.h>
#include <system/adeline.h>
#include <3d/sintab.h>
#include <3d/camera.h>
#include <3d/lrot2d.h>
#include <3d/fix14.h>

/*
 * LongRotateI is lrot2di.asm LongRotateI: (X0, Z0) the point (x, z)
 * turned by angle in the plane, in 64 bits, rounded by the bit shifted
 * out.
 */
void
LongRotateI(S32 x, S32 z, S32 angle)
{
	S32 s, c;

	angle &= 4095;
	if (angle == 0) {
		X0 = x;
		Z0 = z;
		return;
	}
	s = SinTab[angle];
	c = CosTab[angle];
	X0 = shrd14c((uint64_t)((int64_t)x*c) + (uint64_t)((int64_t)z*s));
	Z0 = shrd14c((uint64_t)((int64_t)z*c) - (uint64_t)((int64_t)x*s));
}
