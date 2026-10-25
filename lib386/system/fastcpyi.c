#include <system/adeline.h>
#include <system/fastcpy.h>

/*
 * FastCopyI is fastcpyi.asm FastCopyI: len bytes from src to dst, by 8
 * bytes where len's bit 3 is set, then by 16, two longs read then
 * written at a time, then by bytes, all forward.
 */
void
FastCopyI(void *dst, void *src, U32 len)
{
	U8 *d, *s;
	U32 n, a, b;

	d = dst;
	s = src;
	if (len >= 8) {
		n = len >> 4;
		if (len & 8) {
			a = PeekU32(s);
			b = PeekU32(s + 4);
			s += 8;
			PokeU32(d, a);
			PokeU32(d + 4, b);
			d += 8;
		}
		len &= 7;
		for (; n != 0; n--) {
			a = PeekU32(s);
			b = PeekU32(s + 4);
			PokeU32(d, a);
			PokeU32(d + 4, b);
			a = PeekU32(s + 8);
			b = PeekU32(s + 12);
			s += 16;
			PokeU32(d + 8, a);
			PokeU32(d + 12, b);
			d += 16;
		}
	}
	for (; len != 0; len--)
		*d++ = *s++;
}
