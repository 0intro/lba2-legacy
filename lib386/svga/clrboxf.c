#include <stdint.h>
#include <x87.h>
#include <system/adeline.h>
#include <svga/clrbox.h>

extern U32	ClearColor[2];

/*
 * ClearBoxF is clrboxf.asm ClearBoxF: box filled on dst, its lines
 * TabOffDst's, with ClearColor as a double through the 387, which
 * quiets a signaling NaN's pattern: each line by 16 bytes, after a
 * first 8 where the width has its bit 3 set. fsubp st(0), st(0) pops
 * the double at the end.
 */
void
ClearBoxF(void *dst, U32 *TabOffDst, T_BOX *box)
{
	U8 *d;
	U32 x0, y0, x1, dy, pitch;
	S32 i, start;

	x0 = (U16)box->x0;
	y0 = (U16)box->y0;
	x1 = (U16)box->x1;
	d = (U8*)dst + TabOffDst[y0];
	pitch = TabOffDst[1];
	i = x0 - x1;
	d += x1;
	dy = (U16)box->y1 - y0;
	start = i;
	fld64((const double*)ClearColor);
	if ((i & 8) == 0) {
		do {
			do {
				fst64((double*)(d + i));
				fst64((double*)(d + i + 8));
				i += 16;
			} while (i != 0);
			i = start;
			d += pitch;
		} while (--dy != 0);
		fsubp(0);
		return;
	}
	i += 8;
	if (i == 0) {
		do {
			fst64((double*)(d - 8));
			d += pitch;
		} while (--dy != 0);
		fsubp(0);
		return;
	}
	d -= 8;
	start += 8;
	do {
		fst64((double*)(d + i));
		do {
			fst64((double*)(d + i + 8));
			fst64((double*)(d + i + 16));
			i += 16;
		} while (i != 0);
		i = start;
		d += pitch;
	} while (--dy != 0);
	fsubp(0);
}
