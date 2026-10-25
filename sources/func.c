#include "c_extern.h"

/*
 * SearchBoundColRGB is func.asm SearchBoundColRGB: of the colors coulmin
 * to coulmax of Palette, the first nearest Rouge, Vert, Bleu by the sum
 * of the squared differences, coulmin alone when coulmin passes coulmax.
 */
U8
SearchBoundColRGB(U8 Rouge, U8 Vert, U8 Bleu, U8 *Palette, U8 coulmin, U8 coulmax)
{
	U32 c, best, norm, bestnorm;
	S32 r, v, b;
	U8 *p;

	bestnorm = 0xffffffff;
	best = coulmin;
	p = Palette + 3*coulmin;
	c = coulmin;
	do {
		r = p[0] - Rouge;
		v = p[1] - Vert;
		b = p[2] - Bleu;
		p += 3;
		norm = r*r + v*v + b*b;
		if (norm < bestnorm) {
			bestnorm = norm;
			best = c;
		}
		c++;
	} while (c <= coulmax);
	return best;
}
