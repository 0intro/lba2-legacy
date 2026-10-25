#include <system/adeline.h>
#include <svga/logphys.h>
#include <svga/initmode.h>
#include <svga/scalebox.h>

/* scalebox.asm's data, in its order: the steps through the source, 16.16, and what is left to draw */
static U32	PoidFort;	/* a pixel's step across, whole pixels, and its fraction, 0.16 shifted 16 up */
static U32	AccuVirguleH;	/* the fraction of the line reached */
static U32	VirguleH;	/* a line's step down, its fraction, and its whole lines */
static U32	PoidFortH;
static U32	OffsetLine;	/* from a line's end to the next line's start in the destination */
static U32	Largeur;	/* the destination's pixels a line, and its lines left */
static U32	Hauteur;

/*
 * ScaleBox is scalebox.asm ScaleBox: the box xs0, ys0 to xs1, ys1 of
 * ptrs drawn stretched onto the box xd0, yd0 to xd1, yd1 of ptrd, both
 * of TabOffLine's lines, the destination's next line ModeDesiredX on.
 * Each line of the destination takes the line of the source it reached.
 */
void
ScaleBox(S32 xs0, S32 ys0, S32 xs1, S32 ys1, void *ptrs, S32 xd0, S32 yd0, S32 xd1, S32 yd1, void *ptrd)
{
	U8 *s, *d, *line;
	U32 step, frac, w, h, n, k;

	/*
	 * FIXED: LBA2.DOS and LBA2.EXE divide by the destination's width
	 * and height, which faults where one is 0, and draw far past the
	 * box where one is less. The assembly and the C draw nothing where
	 * one is 0 or less. Taken from the Classic 3.2.4.
	 */
	if (yd1 < yd0 || xd1 < xd0)
		return;
	d = ptrd;
	w = (U32)xd1 - (U32)xd0 + 1;
	s = (U8*)ptrs + xs0;
	d += xd0;
	step = (((U32)xs1 - (U32)xs0 + 1) << 16) / w;
	Largeur = w;
	OffsetLine = ModeDesiredX - w;
	frac = step << 16;
	PoidFort = step >> 16;
	h = (U32)yd1 - (U32)yd0 + 1;
	d += TabOffLine[yd0];
	s += TabOffLine[ys0];
	step = (((U32)ys1 - (U32)ys0 + 1) << 16) / h;
	Hauteur = h;
	line = s;
	VirguleH = step << 16;
	PoidFortH = step >> 16;
	AccuVirguleH = 0;
	do {
		n = Largeur;
		k = 0;
		do {
			*d++ = *s;
			k += frac;
			s += PoidFort + (k < frac);
		} while (--n != 0);
		k = AccuVirguleH + VirguleH;
		n = PoidFortH + (k < VirguleH);
		AccuVirguleH = k;
		d += (S32)OffsetLine;
		/*
		 * FIXED: LBA2.DOS and LBA2.EXE take the next line from the
		 * source's line before they step it, so that the first two
		 * lines both come from the first. The assembly and the C step
		 * it first. Taken from the Classic 3.2.4.
		 */
		line += TabOffLine[n];
		s = line;
	} while (--Hauteur != 0);
}
