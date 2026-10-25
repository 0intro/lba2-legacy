#include <stdint.h>
#include <mmx.h>
#include <system/adeline.h>
#include <svga/logphys.h>
#include <svga/copybox.h>

/*
 * CopyBoxM is copyboxm.asm CopyBoxM: CopyBoxF's copy by MMX's quadwords,
 * the registers left full: the assembly's emms are commented out.
 */
void
CopyBoxM(void *dst, void *src, U32 *TabOffDst, T_BOX *box)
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
				movqld(1, s + i);
				movqst(d + i, 1);
				movqld(0, s + i + 8);
				movqst(d + i + 8, 0);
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
			movqld(0, s - 8);
			s += spitch;
			movqst(d - 8, 0);
			d += dpitch;
		} while (--dy != 0);
		return;
	}
	s -= 8;
	d -= 8;
	start += 8;
	do {
		movqld(0, s + i);
		movqst(d + i, 0);
		do {
			movqld(1, s + i + 8);
			movqst(d + i + 8, 1);
			movqld(0, s + i + 16);
			movqst(d + i + 16, 0);
			i += 16;
		} while (i != 0);
		s += spitch;
		i = start;
		d += dpitch;
	} while (--dy != 0);
}
