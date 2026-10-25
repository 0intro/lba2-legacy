#include <system/adeline.h>
#include "animtex.h"
#include "plasma.h"

enum
{
	Texline = 256,	/* the bytes of a line of a texture */
};

/* plasma.asm's Nb_Pts_Inter: the points from a control point to the next */
static U32	Nb_Pts_Inter;

/* plasma.asm's Nb_Pts_Control: the control points a line, in its low byte */
static U32	Nb_Pts_Control;

/*
 * the step from height a to height b over 1<<il points, as plasma.asm
 * rounds it: b - a shifted down, then one more where that is negative
 */
static S32
step(U32 a, U32 b, int il)
{
	S32 e;

	e = (S32)(b - a) >> il;
	return e + (e < 0);
}

/*
 * Do_Plasma is plasma.asm Do_Plasma: the plasma of PtrEffectStruct, a
 * Plasma, on its texture. The heights between control points, along
 * each line of TabVirgule, the last control point of a line going to
 * its first, then on the texture, a line of TabVirgule to a column of
 * pixels, the heights between each point and the one under it, the last
 * line going to the first, each pixel the color of its height.
 *
 * FIXED: LBA2.DOS and LBA2.EXE count the lines and the control points
 * with a byte, and the points between two control points with a long,
 * each from its number or its number less one, and run 256 lines, 256
 * control points or 2^32 points where there is none to run: a plasma
 * of no control point, of one, or of an Interleave of 0 writes far past
 * TabVirgule and the texture. The assembly leaves each such loop at
 * once, and the C counts each up to its number, which ends it at once.
 */
void
Do_Plasma(U8 *PtrEffectStruct)
{
	Plasma *p;
	U16 *v, *first;
	U8 *tex, *d, *colors;
	U32 a, inter, len, next, k, nb, line, col;
	S32 s;
	int il;
	U8 n, rows, px;

	p = (Plasma*)PtrEffectStruct;
	tex = p->TexOffset;
	il = p->Interleave & 31;
	nb = p->NbActivePoints;
	inter = (U32)1 << il;
	Nb_Pts_Inter = inter;
	Nb_Pts_Control = (Nb_Pts_Control & ~(U32)0xff) | nb;

	v = (U16*)p->TabVirgule;
	for (line = 0; line < nb; line++) {
		first = v;
		for (col = 1; col <= nb; col++) {
			a = *v;
			if (col < nb)
				s = step(a, v[inter], il);
			else
				s = step(a, *first, il);
			v++;
			for (k = 1; k < inter; k++) {
				a += s;
				*v++ = a;
			}
		}
	}

	colors = p->TabColors;
	v = (U16*)p->TabVirgule;
	len = nb*Nb_Pts_Inter;
	for (n = nb; n > 0; n--) {
		next = len;
		if (n == 1)
			next = -(len*Nb_Pts_Control - len);
		d = tex;
		rows = len;
		do {
			a = *v;
			s = step(a, v[(S32)next], il);
			px = Nb_Pts_Inter;
			k = 0;
			do {
				d[k++] = colors[a>>8 & 0xff];
				a += s;
			} while (--px != 0);
			d += Texline;
			v++;
		} while (--rows != 0);
		tex += Nb_Pts_Inter;
	}
}
