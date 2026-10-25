#include <system/adeline.h>
#include <svga/calcmask.h>

/*
 * CalcGraphMsk is calcmask.asm CalcGraphMsk: the mask of brick numbrick
 * of bankbrick, a bank as AffGraph draws, written at ptmask: the
 * brick's 4 bytes of size and hot spot, then for each line a count of
 * counts, the pixels skipped, those drawn, those skipped, and so on, the
 * first maybe 0, each made of the brick's blocks, a byte, added mod 256.
 * It returns the mask's size.
 */
S32
CalcGraphMsk(S32 numbrick, void *bankbrick, void *ptmask)
{
	U8 *p, *d, *nb, lines, blocks, op, n, drawing;

	p = bankbrick;
	p += PeekU32(p + 4*numbrick);
	d = ptmask;
	lines = p[1];
	PokeU32(d, PeekU32(p));
	p += 4;
	d += 4;
	do {
		PokeU16(d, 0);
		nb = d;
		blocks = *p++;
		d++;
		drawing = 0;
		do {
			op = *p++;
			n = (U8)((op & 0x3f) + 1);
			if (op & 0x80) {
				if (!drawing) {
					d[1] = 0;
					d++;
					(*nb)++;
					drawing = 1;
				}
				*d += n;
				p++;
			} else if (op & 0x40) {
				if (!drawing) {
					d[1] = 0;
					d++;
					(*nb)++;
					drawing = 1;
				}
				*d += n;
				p += n;
			} else {
				if (drawing) {
					d++;
					drawing = 0;
					(*nb)++;
					*d = 0;
				}
				*d += n;
			}
		} while (--blocks != 0);
		d++;
		(*nb)++;
	} while (--lines != 0);
	return (S32)(d - (U8*)ptmask);
}
