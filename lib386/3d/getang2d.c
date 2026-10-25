#include <stdint.h>
#include <system/adeline.h>
#include <3d/tantab.h>
#include <3d/getang2d.h>

/*
 * GetAngleVector2D is getang2d.asm GetAngleVector2D: the angle of the
 * vector (x, z), 0 along z and 1024 along x, from 0 to 4095. The
 * smaller side over the larger in 1.1.30, rounded, is sought in TanTab
 * by halves, offsets in bytes as the assembly keeps them, then the
 * nearer of the two steps about it taken and turned into its octant.
 */
S32
GetAngleVector2D(S32 x, S32 z)
{
	U32 a, b, t, q, mid, lo, hi, s0, s1, angle, flags;

	flags = 0;
	a = (U32)x;
	b = (U32)z;
	if (a == 0)
		return (S32)b < 0 ? 2048 : 0;
	if ((S32)a < 0) {
		a = 0 - a;
		flags |= 1;
	}
	if (b == 0)
		return flags & 1 ? 4096 - 1024 : 1024;
	if ((S32)b < 0) {
		b = 0 - b;
		flags |= 2;
	}
	if (a > b) {
		t = a;
		a = b;
		b = t;
		flags |= 4;
	}
	q = (U32)((((uint64_t)a << 30) + (b >> 1)) / b);
	mid = 512/2*4;
	lo = 0;
	hi = 512*2;
	if ((S32)q >= TanTab[mid/4])
		goto up;
down:
	mid >>= 1;
	hi = mid;
	mid += lo;
next:
	if (mid & 2)
		goto found;
	if ((S32)q < TanTab[mid/4])
		goto down;
up:
	mid >>= 1;
	lo = mid;
	mid += hi;
	goto next;
found:
	s0 = (U32)TanTab[lo/2];
	s1 = (U32)TanTab[lo/2 + 1];
	angle = lo >> 1;
	if (q - s0 > s1 - q)
		angle++;
	if (flags & 4)
		angle = 1024 - angle;
	if (flags & 2)
		angle = 2048 - angle;
	if (flags & 1)
		angle = 0 - angle;
	return (S32)(angle & 4095);
}
