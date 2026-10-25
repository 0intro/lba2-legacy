#include <system/adeline.h>
#include <svga/logphys.h>
#include <svga/copybox.h>

/*
 * The immediates CopyBoxI patches into its loops, at its labels: a
 * line's blocks of 8 bytes, and what takes the destination to the next
 * line. They hold the assembly's 12345678h until the first patch.
 */
U32	patch_PatchECX1 = 0x12345678;
U32	patch_PatchEDI1 = 0x12345678;
U32	patch_PatchECX2 = 0x12345678;
U32	patch_PatchEDI2 = 0x12345678;

/*
 * CopyBoxI is copyboxi.asm CopyBoxI: box's bytes from src, its lines
 * TabOffLine's, to dst, its lines TabOffDst's, by longs: a box 4 wide
 * one at a time, a width with its bit 2 clear by 8 bytes, another by a
 * long then 8 bytes.
 */
void
CopyBoxI(void *dst, void *src, U32 *TabOffDst, T_BOX *box)
{
	U8 *d, *s;
	U32 x, y, dx, dy, dpitch, spitch, n, a, b;

	x = (U16)box->x0;
	y = (U16)box->y0;
	s = (U8*)src + x + TabOffLine[y];
	d = (U8*)dst + x + TabOffDst[y];
	dpitch = TabOffDst[1];
	dx = (U16)box->x1 - x;
	dy = (U16)box->y1 - y;
	spitch = TabOffLine[1];
	if (dx == 4) {
		do {
			PokeU32(d, PeekU32(s));
			s += spitch;
			d += dpitch;
		} while (--dy != 0);
		return;
	}
	dpitch -= dx;
	spitch -= dx;
	n = dx >> 3;
	if ((dx & 4) == 0) {
		patch_PatchECX1 = n;
		patch_PatchEDI1 = dpitch;
		do {
			do {
				a = PeekU32(s);
				b = PeekU32(s + 4);
				s += 8;
				PokeU32(d, a);
				PokeU32(d + 4, b);
				d += 8;
			} while (--n != 0);
			s += (S32)spitch;
			d += (S32)patch_PatchEDI1;
			n = patch_PatchECX1;
		} while (--dy != 0);
		return;
	}
	dpitch += 4;
	spitch += 4;
	patch_PatchECX2 = n;
	patch_PatchEDI2 = dpitch;
	do {
		PokeU32(d, PeekU32(s));
		do {
			a = PeekU32(s + 4);
			b = PeekU32(s + 8);
			s += 8;
			PokeU32(d + 4, a);
			PokeU32(d + 8, b);
			d += 8;
		} while (--n != 0);
		s += (S32)spitch;
		d += (S32)patch_PatchEDI2;
		n = patch_PatchECX2;
	} while (--dy != 0);
}
