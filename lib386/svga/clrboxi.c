#include <system/adeline.h>
#include <svga/clrbox.h>

extern U32	ClearColor[2];

/*
 * ClearBoxI is clrboxi.asm ClearBoxI: box filled on dst, its lines
 * TabOffDst's, with ClearColor's first long, by longs, then the width's
 * last bytes with its low byte.
 */
void
ClearBoxI(void *dst, U32 *TabOffDst, T_BOX *box)
{
	U8 *d;
	U32 x, y, skip, c, k;
	S32 dx, dy;

	x = (U16)box->x0;
	y = (U16)box->y0;
	d = (U8*)dst + x + TabOffDst[y];
	skip = TabOffDst[1];
	dx = (S32)((U16)box->x1 - x);
	dy = (S32)((U16)box->y1 - y);
	skip -= (U32)dx;
	c = ClearColor[0];
	/*
	 * FIXED: LBA2.DOS and LBA2.EXE fill a line by 8 bytes, after a long
	 * where bit 2 of the width is set, then start the next line 4 to 7
	 * bytes short of it there, take a width of 36 to 39 for one of 4,
	 * fill 2^32 blocks for a width below 8, 2^32 lines for a height of
	 * 0, and leave the last 1 to 3 bytes of a width. The assembly and
	 * the C fill every byte of the width, and nothing of a box 0 wide or
	 * high or less. Taken from the Classic 3.2.4.
	 */
	if (dx <= 0 || dy <= 0)
		return;
	do {
		for (k = (U32)dx >> 2; k != 0; k--) {
			PokeU32(d, c);
			d += 4;
		}
		for (k = (U32)dx & 3; k != 0; k--)
			*d++ = (U8)c;
		d += (S32)skip;
	} while (--dy != 0);
}
