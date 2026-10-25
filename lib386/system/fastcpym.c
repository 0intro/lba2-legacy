#include <stdint.h>
#include <mmx.h>
#include <system/adeline.h>
#include <system/fastcpy.h>

/*
 * FastCopyM is fastcpym.asm FastCopyM: FastCopyI's copy, its 8 bytes by
 * MMX's quadwords, 16 bytes read then written, then emms, where len is
 * 8 or more.
 */
void
FastCopyM(void *dst, void *src, U32 len)
{
	U8 *d, *s;
	U32 n;

	d = dst;
	s = src;
	if (len >= 8) {
		n = len >> 4;
		if (len & 8) {
			movqld(0, s);
			s += 8;
			movqst(d, 0);
			d += 8;
		}
		len &= 7;
		for (; n != 0; n--) {
			movqld(0, s);
			movqld(1, s + 8);
			movqst(d, 0);
			movqst(d + 8, 1);
			s += 16;
			d += 16;
		}
		emms();
	}
	for (; len != 0; len--)
		*d++ = *s++;
}
