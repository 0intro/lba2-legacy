#include <system/adeline.h>
#include <svga/clrbox.h>

extern U32	ClearColor[2];

/*
 * ClearBoxI is clrboxi.asm ClearBoxI: box filled on dst, its lines
 * TabOffDst's, with ClearColor's first long, by 8 bytes where the
 * width's bit 2 is clear. Where it is set, the assembly fills a long
 * then 8 bytes, but ends each line 4 to 7 bytes short of the next, and
 * a width of 36 to 39, 4 blocks, takes the path meant for a width of 4:
 * a long, and the width short of the next line.
 */
void
ClearBoxI(void *dst, U32 *TabOffDst, T_BOX *box)
{
	U8 *d;
	U32 x, y, dx, dy, skip, n, blocks, c;

	x = (U16)box->x0;
	y = (U16)box->y0;
	d = (U8*)dst + x + TabOffDst[y];
	skip = TabOffDst[1];
	dx = (U16)box->x1 - x;
	dy = (U16)box->y1 - y;
	skip -= dx;
	c = ClearColor[0];
	n = dx >> 3;
	blocks = n;
	if ((dx & 4) == 0) {
		do {
			do {
				PokeU32(d, c);
				PokeU32(d + 4, c);
				d += 8;
			} while (--n != 0);
			d += (S32)skip;
			n = blocks;
		} while (--dy != 0);
		return;
	}
	if (n == 4) {
		do {
			PokeU32(d, c);
			d += (S32)skip;
		} while (--dy != 0);
		return;
	}
	do {
		PokeU32(d, c);
		do {
			PokeU32(d + 4, c);
			PokeU32(d + 8, c);
			d += 8;
		} while (--n != 0);
		d += (S32)skip;
		n = blocks;
	} while (--dy != 0);
}
