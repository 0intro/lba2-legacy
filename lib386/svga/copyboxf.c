#include <stdint.h>
#include <x87.h>
#include <system/adeline.h>
#include <svga/logphys.h>
#include <svga/copybox.h>

/*
 * CopyBoxF is copyboxf.asm CopyBoxF: box's bytes from src, its lines
 * TabOffLine's, to dst, its lines TabOffDst's, by doubles through the
 * 387, which quiets a signaling NaN's pattern: each line by 16 bytes,
 * after a first 8 where the width has its bit 3 set.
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
	spitch = TabOffLine[1];
	if ((i & 8) == 0) {
		do {
			do {
				fld64((const double*)(s + i));
				fstp64((double*)(d + i));
				fld64((const double*)(s + i + 8));
				fstp64((double*)(d + i + 8));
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
			fld64((const double*)(s - 8));
			s += spitch;
			fstp64((double*)(d - 8));
			d += dpitch;
		} while (--dy != 0);
		return;
	}
	s -= 8;
	d -= 8;
	start += 8;
	do {
		fld64((const double*)(s + i));
		fstp64((double*)(d + i));
		do {
			fld64((const double*)(s + i + 8));
			fstp64((double*)(d + i + 8));
			fld64((const double*)(s + i + 16));
			fstp64((double*)(d + i + 16));
			i += 16;
		} while (i != 0);
		s += spitch;
		i = start;
		d += dpitch;
	} while (--dy != 0);
}
