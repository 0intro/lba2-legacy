#include <stdint.h>
#include <x87.h>
#include <system/adeline.h>
#include <system/fastcpy.h>

/*
 * FastCopyF is fastcpyf.asm FastCopyF: FastCopyI's copy, its 8 bytes by
 * doubles through the 387, which quiets a signaling NaN's pattern.
 */
void
FastCopyF(void *dst, void *src, U32 len)
{
	U8 *d, *s;
	U32 n;

	d = dst;
	s = src;
	if (len >= 8) {
		n = len >> 4;
		if (len & 8) {
			fld64((const double*)s);
			s += 8;
			fstp64((double*)d);
			d += 8;
		}
		len &= 7;
		for (; n != 0; n--) {
			fld64((const double*)s);
			fstp64((double*)d);
			fld64((const double*)(s + 8));
			fstp64((double*)(d + 8));
			s += 16;
			d += 16;
		}
	}
	for (; len != 0; len--)
		*d++ = *s++;
}
