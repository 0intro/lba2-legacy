#include <stdint.h>
#include <x87.h>
#include <system/adeline.h>
#include <system/fastcpy.h>

/*
 * FastCopyF is fastcpyf.asm FastCopyF: FastCopyI's copy, its 8 bytes by
 * 64-bit integers through the 387.
 */
void
FastCopyF(void *dst, void *src, U32 len)
{
	U8 *d, *s;
	U32 n;

	d = dst;
	s = src;
	/*
	 * FIXED: LBA2.DOS and LBA2.EXE copy 8 bytes at a time through fld
	 * and fstp of doubles, where a load quiets a signaling NaN, so that
	 * 8 bytes that read as one come out changed. The assembly and the C
	 * copy them through fild and fistp of 64-bit integers, which keep
	 * every bit.
	 */
	if (len >= 8) {
		n = len >> 4;
		if (len & 8) {
			fild64((const int64_t*)s);
			s += 8;
			fistp64((int64_t*)d);
			d += 8;
		}
		len &= 7;
		for (; n != 0; n--) {
			fild64((const int64_t*)s);
			fistp64((int64_t*)d);
			fild64((const int64_t*)(s + 8));
			fistp64((int64_t*)(d + 8));
			s += 16;
			d += 16;
		}
	}
	for (; len != 0; len--)
		*d++ = *s++;
}
