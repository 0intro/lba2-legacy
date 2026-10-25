#include <stdint.h>
#include <system/adeline.h>
#include <3d/sintab.h>
#include <3d/camera.h>
#include <3d/rot2d.h>
#include <3d/fix14.h>

/*
 * RotateI is rot2di.asm RotateI: (X0, Z0) the point (x, z) turned by
 * angle in the plane, in 32 bits, X0 rounded by 2^13 added, Z0 by the
 * bit shifted out.
 */
void
RotateI(S32 x, S32 z, S32 angle)
{
	S32 s, c;

	angle &= 4095;
	if (angle == 0) {
		X0 = x;
		Z0 = z;
		return;
	}
	c = CosTab[angle];
	s = SinTab[angle];
	X0 = sar14h((U32)x*(U32)c + (U32)z*(U32)s);
	Z0 = sar14c((U32)z*(U32)c - (U32)x*(U32)s);
}
