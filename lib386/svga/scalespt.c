#include <stdint.h>
#include <system/adeline.h>
#include <svga/logphys.h>
#include <svga/initmode.h>
#include <svga/clip.h>
#include <svga/screenxy.h>
#include <svga/scalespi.h>

/*
 * A bank of sprites, as ScaleSprite draws them: a long for each sprite,
 * its offset from the bank, then each sprite's width and height, a byte
 * each, its hot spot's two, signed, and its pixels, a line after
 * another, those of 0 left alone.
 */
enum
{
	Unit = 1<<16,	/* a factor of 1, 16.16, the copy whole */
	Big = 0x7fffffff,	/* the factor that stands for one below 0 */
	Outside = 32000,	/* ScreenXMin and its kin of a sprite drawn nothing of, less for the maxima */
};

/*
 * scalespt.asm's data, in its order, Start written alone as the
 * assembly writes it: volatile keeps the store
 */
static U8	*volatile Start;	/* the sprite drawn */
static S32	Start_X;	/* where the drawing starts in it, 16.16 */
static S32	Start_Y;
static U32	Skip_Next_Line;	/* its pixels a line */

/*
 * The immediates ScaleSpriteTransp patches into its loops, at its
 * labels: the table of transparency, a pixel's step across the sprite,
 * its fraction 16 bits up and its whole pixels, and a line's step down.
 * The steps hold the assembly's 12345678h until the first patch, and
 * the tables NULL.
 */
U8	*patch_ScaleSpriteTransp_Ptr_Transp;
U8	*patch_ScaleSpriteTransp_Ptr_Transp1;
U32	patch_ScaleSpriteTransp_X_Dec = 0x12345678;
U32	patch_ScaleSpriteTransp_X_Int = 0x12345678;
U32	patch_ScaleSpriteTransp_Y_Dec = 0x12345678;
U32	patch_ScaleSpriteTransp_Y_Int = 0x12345678;

/* bits 16 to 47 of a * b, as the assembly takes them of imul's 64 bits */
static U32
mid32(S32 a, S32 b)
{
	return (U32)((uint64_t)((int64_t)a * b) >> 16);
}

/*
 * ScaleSpriteTransp is scalespt.asm ScaleSpriteTransp: ScaleSprite's
 * drawing, each pixel drawn the entry of ptr_transp, a table of 256 by
 * 256 bytes, at its colour and the colour under it.
 */
void
ScaleSpriteTransp(S32 numbrick, S32 xbrick, S32 ybrick, S32 factorx, S32 factory, void *ptrbank, void *ptr_transp)
{
	U8 *p, *s, *d, *row, *line, c;
	U32 n, k, cols, rows, frac, fy, skip;
	S32 x0, x1, y0, y1, w, hot, inv, start, max;

	patch_ScaleSpriteTransp_Ptr_Transp = ptr_transp;
	patch_ScaleSpriteTransp_Ptr_Transp1 = ptr_transp;
	p = ptrbank;
	if (factorx <= 0) {
		if (factorx == 0)
			goto exit;
		factorx = Big;
	}
	if (factorx == Unit && factory == Unit)
		goto fast;
	if (factory <= 0) {
		if (factory == 0)
			goto exit;
		factory = Big;
	}
	/*
	 * FIXED: LBA2.DOS and LBA2.EXE divide 2^32 by each factor, signed,
	 * which faults for 1 and 2: their quotients pass 2^31. The assembly
	 * and the C draw nothing for those, as for a factor of 0.
	 */
	if (factorx < 3 || factory < 3)
		goto exit;
	p += PeekU32(p + 4*numbrick);
	Start = p;
	w = (S32)mid32(p[0], factorx);
	hot = (S32)mid32((S8)p[2], factorx);
	inv = (S32)(((int64_t)1 << 32) / factorx);
	factorx = inv;
	start = (S32)((U32)(p[0] >> 1) << 16);
	if (p[0] & 1)
		start += 0x8000;
	Start_X = (S32)((U32)start - (U32)inv*((U32)w >> 1));
	x0 = (S32)((U32)xbrick + (U32)hot);
	max = (S32)((U32)ClipXMax + 1);
	ScreenXMin = x0;
	if (x0 > max)
		goto exit;
	if (x0 < ClipXMin) {
		ScreenXMin = ClipXMin;
		/*
		 * FIXED: LBA2.DOS and LBA2.EXE step the start a pixel less
		 * than the sprite's part left of the clip, and add the start
		 * to that, so that a sprite cut at the clip's left or top is
		 * drawn from the wrong part of it. The assembly and the C set
		 * the start, its steps the pixels cut, here and at the top.
		 */
		Start_X = (S32)((U32)Start_X + ((U32)ClipXMin - (U32)x0)*(U32)factorx);
	}
	x1 = (S32)((U32)x0 + (U32)w);
	if (x1 < ClipXMin)
		goto exit;
	ScreenXMax = x1;
	if (x1 >= max)
		ScreenXMax = max;
	w = (S32)mid32(p[1], factory);
	hot = (S32)mid32((S8)p[3], factory);
	inv = (S32)(((int64_t)1 << 32) / factory);
	factory = inv;
	start = (S32)((U32)(p[1] >> 1) << 16);
	if (p[1] & 1)
		start += 0x8000;
	Start_Y = (S32)((U32)start - (U32)inv*((U32)w >> 1));
	y0 = (S32)((U32)ybrick + (U32)hot);
	max = (S32)((U32)ClipYMax + 1);
	ScreenYMin = y0;
	if (y0 > max)
		goto exit;
	if (y0 < ClipYMin) {
		ScreenYMin = ClipYMin;
		Start_Y = (S32)((U32)Start_Y + ((U32)ClipYMin - (U32)y0)*(U32)factory);
	}
	y1 = (S32)((U32)y0 + (U32)w);
	ScreenYMax = y1;
	if (y1 <= ClipYMin)
		goto exit;
	if (y1 > max)
		ScreenYMax = max;
	d = (U8*)Log + ScreenXMin + TabOffLine[ScreenYMin];
	Skip_Next_Line = p[0];
	s = p + ((U32)Start_Y >> 16)*Skip_Next_Line + 4;
	patch_ScaleSpriteTransp_X_Dec = (U32)factorx << 16;
	patch_ScaleSpriteTransp_X_Int = (U32)factorx >> 16;
	patch_ScaleSpriteTransp_Y_Dec = (U32)factory << 16;
	patch_ScaleSpriteTransp_Y_Int = (U32)factory >> 16;
	if (ScreenYMax <= ScreenYMin)
		goto exit;
	rows = (U32)ScreenYMax - (U32)ScreenYMin;
	if (ScreenXMax <= ScreenXMin)
		goto exit;
	cols = (U32)ScreenXMax - (U32)ScreenXMin;
	s += (U32)Start_X >> 16;
	Start_X = (S32)((U32)Start_X << 16);
	fy = (U32)Start_Y << 16;
	skip = 0;
	do {
		row = s;
		line = d;
		frac = (U32)Start_X;
		n = cols;
		do {
			c = *row;
			k = frac + patch_ScaleSpriteTransp_X_Dec;
			row += patch_ScaleSpriteTransp_X_Int + (k < frac);
			frac = k;
			if (c != 0)
				*line = patch_ScaleSpriteTransp_Ptr_Transp[c<<8 | *line];
			line++;
		} while (--n != 0);
		k = fy + patch_ScaleSpriteTransp_Y_Dec;
		skip += patch_ScaleSpriteTransp_Y_Int + (k < fy);
		fy = k;
		for (; skip != 0; skip--)
			s += Skip_Next_Line;
		d += ModeDesiredX;
	} while (--rows != 0);
	return;

exit:
	ScreenXMin = Outside;
	ScreenXMax = -Outside;
	ScreenYMin = Outside;
	ScreenYMax = -Outside;
	return;

fast:
	p += PeekU32(p + 4*numbrick);
	x0 = (S32)((U32)xbrick + (U32)(S8)p[2]);
	max = (S32)((U32)ClipXMax + 1);
	if (x0 > max)
		goto exit;
	ScreenXMin = x0;
	Start_X = 0;
	if (x0 < ClipXMin) {
		ScreenXMin = ClipXMin;
		Start_X = (S32)((U32)ClipXMin - (U32)x0);
	}
	x1 = (S32)((U32)x0 + p[0]);
	ScreenXMax = x1;
	if (x1 < ClipXMin)
		goto exit;
	if (x1 >= max)
		ScreenXMax = max;
	y0 = (S32)((U32)ybrick + (U32)(S8)p[3]);
	max = (S32)((U32)ClipYMax + 1);
	ScreenYMin = y0;
	if (y0 > max)
		goto exit;
	Start_Y = 0;
	if (y0 <= ClipYMin) {
		ScreenYMin = ClipYMin;
		Start_Y = (S32)((U32)ClipYMin - (U32)y0);
	}
	y1 = (S32)((U32)y0 + p[1]);
	if (y1 < ClipYMin)
		goto exit;
	ScreenYMax = y1;
	if (y1 >= max)
		ScreenYMax = max;
	if (ScreenXMax <= ScreenXMin)
		goto exit;
	cols = (U32)ScreenXMax - (U32)ScreenXMin;
	if (ScreenYMax <= ScreenYMin)
		goto exit;
	rows = (U32)ScreenYMax - (U32)ScreenYMin;
	d = (U8*)Log + TabOffLine[ScreenYMin] + ScreenXMin;
	s = p + 4;
	if (Start_Y != 0)
		s += (U32)Start_Y*p[0];
	s += Start_X;
	skip = p[0] - cols;
	k = ModeDesiredX - cols;
	do {
		n = cols;
		do {
			c = *s++;
			if (c != 0)
				*d = patch_ScaleSpriteTransp_Ptr_Transp1[c<<8 | *d];
			d++;
		} while (--n != 0);
		s += (S32)skip;
		d += (S32)k;
	} while (--rows != 0);
}
