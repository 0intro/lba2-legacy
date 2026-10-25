#include "defines.h"

/* poly.asm's: Log's bytes a line, its lines' offsets, and the fog's colors */
extern U32	ScreenPitch;
extern U32	*PTR_TabOffLine;
extern U8	Fill_Flag_Fog;
extern U8	Fill_Logical_Palette[256];

enum
{
	Rainrange = 200,	/* the Z buffer's depth about a drop, where it touches the scene */
};

/* linerain.asm's CurrentZ1 and CurrentZ2: the Z of the line's two ends, 16.16 */
static U32	CurrentZ1;
static U32	CurrentZ2;

/* linerain.asm's DZ: CurrentZ2 less CurrentZ1, as the last clip found them */
static U32	DZ;

/* linerain.asm's Color: the drop's color */
static U8	Color;

/*
 * the immediates and displacements LineRain patches into its two loops,
 * each named after its label: the steps of the error, of the pixel and
 * of the Z, and Log and PtrZBuffer, from their assembler's 12345678h
 */
U32	patch_DELTA_Y = 0x12345678;
U32	patch_DELTA_X = 0x12345678;
U32	patch_DELTA_X1 = 0x12345678;
U32	patch_Line = 0x12345678;
U32	patch_Col = 0x12345678;
U32	patch_DELTA_Z = 0x12345678;
U32	patch_IZ = 0x12345678;
U8	*patch_PtrLog;
U16	*patch_PtrZBuf;
U32	patch_YDELTA_X = 0x12345678;
U32	patch_YDELTA_Y = 0x12345678;
U32	patch_YDELTA_Y1 = 0x12345678;
U32	patch_Col2 = 0x12345678;
U32	patch_Line2 = 0x12345678;
U32	patch_YDELTA_Z = 0x12345678;
U32	patch_YIZ = 0x12345678;
U8	*patch_YPtrLog;
U16	*patch_YPtrZBuf;

/*
 * a times b divided by c, as imul and LongIDiv give them.
 *
 * FIXED: LBA2.DOS and LBA2.EXE divide by idiv, which faults where the
 * quotient passes 31 bits: where a DZ, a DX or a DY of -2^31 meets a
 * clip of its whole length, or where a flat drop's clip, under a crossed
 * clip window, runs many times its length. The assembly, through
 * LongIDiv, and the C keep the quotient's low 32 bits.
 */
static U32
muldiv(U32 a, U32 b, U32 c)
{
	return (U32)((int64_t)(S32)a * (S32)b / (S32)c);
}

/*
 * The drop's n + 1 pixels from the offset off of log on, as the X loop
 * or the Y loop draws them from its patch sites: each step adds major
 * to off, and delta to the error err, which past deltacmp loses
 * deltasub and adds minor to off, and the 16.16 Z steps by iz and dz.
 * A pixel shows where the Z buffer's word is the drop's Z less 100 or
 * more, and touches the scene where less than 200 more.
 */
static S32
rain(S32 off, U32 err, U32 n, U32 delta, U32 deltacmp, U32 deltasub, U32 minor, U32 major,
	U32 dz, U32 iz, U8 *log, U16 *zbuf)
{
	U32 frac, ip, c, carry;
	S32 flags;

	flags = 0;
	frac = CurrentZ1 << 16;
	ip = (CurrentZ1 >> 16) - Rainrange/2;
	do {
		c = zbuf[off] - ip;
		if ((S32)c >= 0) {
			if ((S32)c < Rainrange)
				flags |= 2;
			flags |= 1;
			log[off] = Color;
		}
		err += delta;
		if (err >= deltacmp) {
			err -= deltasub;
			off += minor;
		}
		off += major;
		carry = frac + dz < frac;
		frac += dz;
		ip += iz + carry;
	} while (n-- != 0);
	return flags;
}

/*
 * LineRain is linerain.asm LineRain: a drop of rain, the line from x0,
 * y0 to x1, y1 clipped, its ends of Z z0 and z1, in color coul, through
 * Fill_Logical_Palette under fog, where the Z buffer shows it. 0 where
 * it draws nothing, else 1, and 2 more where it touches the scene. Its
 * box in ScreenXMin to ScreenYMax, 0x7fffffff and 0x80000000 where it
 * draws nothing.
 */
S32
LineRain(S32 x0, S32 y0, S32 z0, S32 x1, S32 y1, S32 z1, S32 coul)
{
	U32 dx, dy, adx, ady, incx, incy, d, q;
	S32 off, zi;
	U32 c;

	CurrentZ2 = (U32)z1 << 16;
	CurrentZ1 = (U32)z0 << 16;
	Color = coul;
	if (Fill_Flag_Fog == TRUE)
		Color = Fill_Logical_Palette[coul & 0xff];
	for (;;) {
		DZ = CurrentZ2 - CurrentZ1;
		dx = (U32)x1 - (U32)x0;
		if (dx == 0)
			goto dxnul;
		dy = (U32)y1 - (U32)y0;
		if (dy == 0)
			goto dynul;
		if (x0 < ClipXMin) {
			if (x1 < ClipXMin)
				goto exit;
			d = (U32)x0 - ClipXMin;
			CurrentZ1 -= muldiv(d, DZ, dx);
			y0 -= muldiv(d, dy, dx);
			x0 = ClipXMin;
		} else if (x0 > ClipXMax) {
			if (x1 > ClipXMax)
				goto exit;
			d = (U32)x0 - ClipXMax;
			CurrentZ1 -= muldiv(d, DZ, dx);
			y0 -= muldiv(d, dy, dx);
			x0 = ClipXMax;
		} else if (x1 < ClipXMin) {
			d = (U32)x1 - ClipXMin;
			CurrentZ2 -= muldiv(d, DZ, dx);
			y1 -= muldiv(d, dy, dx);
			x1 = ClipXMin;
		} else if (x1 > ClipXMax) {
			d = (U32)x1 - ClipXMax;
			CurrentZ2 -= muldiv(d, DZ, dx);
			y1 -= muldiv(d, dy, dx);
			x1 = ClipXMax;
		} else if (y0 < ClipYMin) {
			if (y1 < ClipYMin)
				goto exit;
			d = (U32)y0 - ClipYMin;
			CurrentZ1 -= muldiv(d, DZ, dy);
			x0 -= muldiv(d, dx, dy);
			y0 = ClipYMin;
		} else if (y0 > ClipYMax) {
			if (y1 > ClipYMax)
				goto exit;
			d = (U32)y0 - ClipYMax;
			CurrentZ1 -= muldiv(d, DZ, dy);
			x0 -= muldiv(d, dx, dy);
			y0 = ClipYMax;
		} else if (y1 < ClipYMin) {
			d = (U32)y1 - ClipYMin;
			CurrentZ2 -= muldiv(d, DZ, dy);
			x1 -= muldiv(d, dx, dy);
			y1 = ClipYMin;
		} else if (y1 > ClipYMax) {
			d = (U32)y1 - ClipYMax;
			CurrentZ2 -= muldiv(d, DZ, dy);
			x1 -= muldiv(d, dx, dy);
			y1 = ClipYMax;
		} else
			goto draw;
	}

dxnul:
	if (x0 < ClipXMin || x0 > ClipXMax)
		goto exit;
	dy = (U32)y1 - (U32)y0;
	if (dy == 0)
		goto plot;
	if (y0 < ClipYMin) {
		if (y1 < ClipYMin)
			goto exit;
		CurrentZ1 -= muldiv((U32)y0 - ClipYMin, DZ, dy);
		y0 = ClipYMin;
		dy = (U32)y1 - (U32)y0;
		if (dy == 0)
			goto plot;
	}
	if (y0 > ClipYMax) {
		if (y1 > ClipYMax)
			goto exit;
		CurrentZ1 -= muldiv((U32)y0 - ClipYMax, DZ, dy);
		y0 = ClipYMax;
		dy = (U32)y1 - (U32)y0;
		if (dy == 0)
			goto plot;
	}
	if (y1 < ClipYMin) {
		CurrentZ2 -= muldiv((U32)y1 - ClipYMin, DZ, dy);
		y1 = ClipYMin;
		dy = (U32)y1 - (U32)y0;
		if (dy == 0)
			goto plot;
	}
	if (y1 > ClipYMax) {
		CurrentZ2 -= muldiv((U32)y1 - ClipYMax, DZ, dy);
		y1 = ClipYMax;
		dy = (U32)y1 - (U32)y0;
		if (dy == 0)
			goto plot;
	}
	goto draw;

dynul:
	if (y0 < ClipYMin || y0 > ClipYMax)
		goto exit;
	if (x0 < ClipXMin) {
		if (x1 < ClipXMin)
			goto exit;
		CurrentZ1 -= muldiv((U32)x0 - ClipXMin, DZ, dx);
		x0 = ClipXMin;
		dx = (U32)x1 - (U32)x0;
		if (dx == 0)
			goto plot;
	}
	if (x0 > ClipXMax) {
		/*
		 * FIXED: LBA2.DOS and LBA2.EXE test x1 against ClipXMin here,
		 * so that a flat drop coming in from the window's right
		 * vanishes. The assembly and the C test it against ClipXMax.
		 */
		if (x1 > ClipXMax)
			goto exit;
		CurrentZ1 -= muldiv((U32)x0 - ClipXMax, DZ, dx);
		x0 = ClipXMax;
		dx = (U32)x1 - (U32)x0;
		if (dx == 0)
			goto plot;
	}
	if (x1 < ClipXMin) {
		CurrentZ2 -= muldiv((U32)x1 - ClipXMin, DZ, dx);
		x1 = ClipXMin;
		dx = (U32)x1 - (U32)x0;
		if (dx == 0)
			goto plot;
	}
	if (x1 > ClipXMax) {
		CurrentZ2 -= muldiv((U32)x1 - ClipXMax, DZ, dx);
		x1 = ClipXMax;
		dx = (U32)x1 - (U32)x0;
		if (dx == 0)
			goto plot;
	}

draw:
	ScreenXMin = x0;
	ScreenXMax = x1;
	adx = (U32)x1 - (U32)x0;
	incx = 1;
	if ((S32)adx < 0) {
		adx = -adx;
		incx = -incx;
		/*
		 * FIXED: LBA2.DOS and LBA2.EXE set ScreenXMin to the step of -1
		 * here, where x1 was meant. The assembly and the C set it to x1.
		 * Taken from the Classic 3.2.4.
		 */
		ScreenXMin = x1;
		ScreenXMax = x0;
	}
	ScreenYMin = y0;
	ScreenYMax = y1;
	ady = (U32)y1 - (U32)y0;
	incy = ScreenPitch;
	if ((S32)ady < 0) {
		ady = -ady;
		incy = -incy;
		ScreenYMin = y1;
		ScreenYMax = y0;
	}
	off = PTR_TabOffLine[y0] + x0;
	if (adx < ady)
		goto drawy;
	patch_DELTA_Y = ady;
	patch_DELTA_X = adx;
	patch_DELTA_X1 = adx;
	/*
	 * FIXED: LBA2.DOS and LBA2.EXE negate Z's step where the drop runs
	 * left along X, or up along Y below, so that Z runs away from
	 * CurrentZ2 there. The assembly and the C step it from CurrentZ1 to
	 * CurrentZ2 whatever the drop's way.
	 */
	d = DZ;
	q = (U32)((S32)d / (S32)adx);
	q += q >> 31;
	patch_DELTA_Z = q << 16;
	patch_IZ = (U32)((S32)q >> 16);
	patch_Line = incy;
	patch_Col = incx;
	patch_PtrLog = Log;
	patch_PtrZBuf = PtrZBuffer;
	return rain(off, adx >> 1, adx, patch_DELTA_Y, patch_DELTA_X, patch_DELTA_X1, patch_Line,
		patch_Col, patch_DELTA_Z, patch_IZ, patch_PtrLog, patch_PtrZBuf);

drawy:
	patch_YDELTA_X = adx;
	patch_YDELTA_Y = ady;
	patch_YDELTA_Y1 = ady;
	d = DZ;
	q = (U32)((S32)d / (S32)ady);
	q += q >> 31;
	patch_YDELTA_Z = q << 16;
	patch_YIZ = (U32)((S32)q >> 16);
	patch_Col2 = incx;
	patch_Line2 = incy;
	patch_YPtrLog = Log;
	patch_YPtrZBuf = PtrZBuffer;
	return rain(off, ady >> 1, ady, patch_YDELTA_X, patch_YDELTA_Y, patch_YDELTA_Y1, patch_Col2,
		patch_Line2, patch_YDELTA_Z, patch_YIZ, patch_YPtrLog, patch_YPtrZBuf);

plot:
	if (y0 < ClipYMin || y0 > ClipYMax || x0 < ClipXMin || x0 > ClipXMax)
		goto exit;
	ScreenXMin = x0;
	ScreenYMin = y0;
	ScreenXMax = x0;
	ScreenYMax = y0;
	off = PTR_TabOffLine[y0] + x0;
	zi = ((S32)CurrentZ1 >> 16) - Rainrange/2;
	c = PtrZBuffer[off] - (U32)zi;
	if ((S32)c < 0)
		goto exit;
	((U8*)Log)[off] = Color;
	if ((S32)c < Rainrange)
		return 3;
	return 1;

exit:
	ScreenXMin = 0x7fffffff;
	ScreenYMin = 0x7fffffff;
	ScreenXMax = INT32_MIN;
	ScreenYMax = INT32_MIN;
	return 0;
}
