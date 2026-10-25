#include <stdint.h>
#include <mmx.h>
#include <system/adeline.h>
#include <svga/clrbox.h>

extern U32	ClearColor[2];

/*
 * ClearBoxM is clrboxm.asm ClearBoxM: ClearBoxF's fill by MMX's
 * quadwords, the registers left full: the assembly's emms are commented
 * out.
 */
void
ClearBoxM(void *dst, U32 *TabOffDst, T_BOX *box)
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
	movqld(0, ClearColor);
	if ((i & 8) == 0) {
		do {
			do {
				movqst(d + i, 0);
				movqst(d + i + 8, 0);
				i += 16;
			} while (i != 0);
			i = start;
			d += pitch;
		} while (--dy != 0);
		return;
	}
	i += 8;
	if (i == 0) {
		do {
			movqst(d - 8, 0);
			d += pitch;
		} while (--dy != 0);
		return;
	}
	d -= 8;
	start += 8;
	do {
		movqst(d + i, 0);
		do {
			movqst(d + i + 8, 0);
			movqst(d + i + 16, 0);
			i += 16;
		} while (i != 0);
		i = start;
		d += pitch;
	} while (--dy != 0);
}
