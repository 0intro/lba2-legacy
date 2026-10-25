#include <stdint.h>
#include <x87.h>
#include <system/adeline.h>
#include <svga/logphys.h>
#include <svga/copybox.h>

/*
 * CopyBoxF is copyboxf.asm CopyBoxF: box's bytes from src, its lines
 * TabOffLine's, to dst, its lines TabOffDst's, by 64-bit integers
 * through the 387: each line by 16 bytes, after a first 8 where the
 * width has its bit 3 set.
 */
void
CopyBoxF(void *dst, void *src, U32 *TabOffDst, T_BOX *box)
{
	U8 *d, *s;
	U32 x0, y0, x1, dy, dpitch, spitch;
	S32 i, start;

	x0 = (U16)box->x0;
	y0 = (U16)box->y0;
	s = (U8*)src + TabOffLine[y0];
	x1 = (U16)box->x1;
	d = (U8*)dst + TabOffDst[y0];
	dpitch = TabOffDst[1];
	dy = (U16)box->y1 - y0;
	i = x0 - x1;
	s += x1;
	d += x1;
	start = i;
	/*
	 * FIXED: LBA2.DOS and LBA2.EXE copy 8 bytes at a time through fld
	 * and fstp of doubles, where a load quiets a signaling NaN, so that
	 * 8 bytes that read as one come out changed. The assembly and the C
	 * copy them through fild and fistp of 64-bit integers, which keep
	 * every bit.
	 */
	spitch = TabOffLine[1];
	if ((i & 8) == 0) {
		do {
			do {
				fild64((const int64_t*)(s + i));
				fistp64((int64_t*)(d + i));
				fild64((const int64_t*)(s + i + 8));
				fistp64((int64_t*)(d + i + 8));
				i += 16;
			} while (i != 0);
			s += spitch;
			i = start;
			d += dpitch;
		} while (--dy != 0);
		return;
	}
	i += 8;
	if (i == 0) {
		do {
			fild64((const int64_t*)(s - 8));
			s += spitch;
			fistp64((int64_t*)(d - 8));
			d += dpitch;
		} while (--dy != 0);
		return;
	}
	s -= 8;
	d -= 8;
	start += 8;
	do {
		fild64((const int64_t*)(s + i));
		fistp64((int64_t*)(d + i));
		do {
			fild64((const int64_t*)(s + i + 8));
			fistp64((int64_t*)(d + i + 8));
			fild64((const int64_t*)(s + i + 16));
			fistp64((int64_t*)(d + i + 16));
			i += 16;
		} while (i != 0);
		s += spitch;
		i = start;
		d += dpitch;
	} while (--dy != 0);
}
