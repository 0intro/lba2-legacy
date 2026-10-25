#include <stdint.h>
#include <system/adeline.h>
#include <svga/logphys.h>
#include <svga/clip.h>
#include <svga/fil_line.h>
#include <polygon/poly.h>
#include <polygon/filler.h>

/*
 * polyline.asm's lines. Line_A and the two of the Z buffer take x0, y0,
 * x1, y1 and coul in EAX, EBX, ECX, EDX and EBP in the assembly, and z0
 * and z1 in EDI and ESI.
 */
void	LineZBufNZW(S32 x0, S32 y0, S32 z0, S32 x1, S32 y1, S32 z1, S32 coul);
void	LineZBuf(S32 x0, S32 y0, S32 z0, S32 x1, S32 y1, S32 z1, S32 coul);
void	Line_A(S32 x0, S32 y0, S32 z0, S32 x1, S32 y1, S32 z1, S32 coul);
void	Line_ZBuffer(S32 x0, S32 y0, S32 z0, S32 x1, S32 y1, S32 z1, S32 coul);
void	Line_ZBuffer_NZW(S32 x0, S32 y0, S32 z0, S32 x1, S32 y1, S32 z1, S32 coul);
static void	Line_Entry(S32 x0, S32 y0, S32 x1, S32 y1, S32 coul);

/* polyline.asm's data, in its order */
U32	Z1;	/* the ends' Z for the Z buffer, 16.16 */
U32	Z2;
U32	DZ;	/* Z2 less Z1 */
static U8	Color;	/* the line's color, through the fog's palette */
U32	s_eax, s_ebx, s_ecx, s_edx, s_esi, s_edi, s_ebp;	/* the registers, which Line_ZBuffer's commented lines copy */

/* the color Line_Entry patches into Line_A's two loops */
U8	patch_Line_A_ColorX = 0x12;
U8	patch_Line_A_ColorY = 0x12;

/*
 * The immediates and displacements Line_ZBuffer and Line_ZBuffer_NZW
 * patch into their loops, each named after its label, from their
 * assembler's 12345678h: along X the error's steps, a line's step,
 * Z's fraction and integer, the screen and the Z buffer, to read it and
 * to write it, and along Y the same, Row the step across.
 */
U32	patch_Line_ZBuffer_DY = 0x12345678;
U32	patch_Line_ZBuffer_DX = 0x12345678;
U32	patch_Line_ZBuffer_DX1 = 0x12345678;
U32	patch_Line_ZBuffer_Line = 0x12345678;
U32	patch_Line_ZBuffer_DZ = 0x12345678;
U32	patch_Line_ZBuffer_IZ = 0x12345678;
U8	*patch_Line_ZBuffer_PtrLog = (U8*)0x12345678;
U16	*patch_Line_ZBuffer_PtrZBuf = (U16*)0x12345678;
U16	*patch_Line_ZBuffer_PtrZBuf1 = (U16*)0x12345678;
U32	patch_Line_ZBuffer_YDX = 0x12345678;
U32	patch_Line_ZBuffer_YDY = 0x12345678;
U32	patch_Line_ZBuffer_YDY1 = 0x12345678;
U32	patch_Line_ZBuffer_Row = 0x12345678;
U32	patch_Line_ZBuffer_YDZ = 0x12345678;
U32	patch_Line_ZBuffer_YIZ = 0x12345678;
U8	*patch_Line_ZBuffer_YPtrLog = (U8*)0x12345678;
U16	*patch_Line_ZBuffer_YPtrZBuf = (U16*)0x12345678;
U16	*patch_Line_ZBuffer_YPtrZBuf1 = (U16*)0x12345678;

U32	patch_Line_ZBuffer_NZW_DY = 0x12345678;
U32	patch_Line_ZBuffer_NZW_DX = 0x12345678;
U32	patch_Line_ZBuffer_NZW_DX1 = 0x12345678;
U32	patch_Line_ZBuffer_NZW_Line = 0x12345678;
U32	patch_Line_ZBuffer_NZW_DZ = 0x12345678;
U32	patch_Line_ZBuffer_NZW_IZ = 0x12345678;
U8	*patch_Line_ZBuffer_NZW_PtrLog = (U8*)0x12345678;
U16	*patch_Line_ZBuffer_NZW_PtrZBuf = (U16*)0x12345678;
U32	patch_Line_ZBuffer_NZW_YDX = 0x12345678;
U32	patch_Line_ZBuffer_NZW_YDY = 0x12345678;
U32	patch_Line_ZBuffer_NZW_YDY1 = 0x12345678;
U32	patch_Line_ZBuffer_NZW_Row = 0x12345678;
U32	patch_Line_ZBuffer_NZW_YDZ = 0x12345678;
U32	patch_Line_ZBuffer_NZW_YIZ = 0x12345678;
U8	*patch_Line_ZBuffer_NZW_YPtrLog = (U8*)0x12345678;
U16	*patch_Line_ZBuffer_NZW_YPtrZBuf = (U16*)0x12345678;

/* what the clipping of a line of the Z buffer leaves */
enum
{
	Done,	/* the line off the window */
	Draw,	/* the line between its ends, on the window */
	Plot,	/* its one point, if it lies in the window's lines */
};

/* a line's ends, as its clipping moves them */
typedef struct Ends Ends;
struct Ends
{
	S32	x0;
	S32	y0;
	S32	x1;
	S32	y1;
};

/*
 * a times b over c, as imul and LongIDiv compute it. FIXED: LBA2.DOS and
 * LBA2.EXE divide by idiv, which faults where the quotient takes more
 * than 32 bits, as ends whose differences wrap, or a DZ of -2^31
 * clipped from its whole length, can make it. The assembly, through
 * LongIDiv, and the C keep its low 32 bits.
 */
static U32
muldiv(U32 a, U32 b, U32 c)
{
	return (U32)(uint64_t)((int64_t)(S32)a * (S32)b / (S32)c);
}

/* the screen's byte at x, y */
static U8*
pixel(S32 x, S32 y)
{
	return (U8*)Log + (PTR_TabOffLine[y] + (U32)x);
}

/* Line is polyline.asm Line: Line_Entry's line, its arguments on the stack */
void
Line(S32 x0, S32 y0, S32 x1, S32 y1, S32 col)
{
	Line_Entry(x0, y0, x1, y1, col);
}

/* LineZBufNZW is polyline.asm LineZBufNZW: Line_ZBuffer_NZW's line, its arguments on the stack */
void
LineZBufNZW(S32 x0, S32 y0, S32 z0, S32 x1, S32 y1, S32 z1, S32 coul)
{
	Line_ZBuffer_NZW(x0, y0, z0, x1, y1, z1, coul);
}

/* LineZBuf is polyline.asm LineZBuf: Line_ZBuffer's line, its arguments on the stack */
void
LineZBuf(S32 x0, S32 y0, S32 z0, S32 x1, S32 y1, S32 z1, S32 coul)
{
	Line_ZBuffer(x0, y0, z0, x1, y1, z1, coul);
}

/*
 * Line_A is polyline.asm Line_A: the line from x0, y0 to x1, y1 in
 * coul, with z0 and z1 in the Z buffer where Fill_Flag_NZW or
 * Fill_Flag_ZBuffer says so.
 */
void
Line_A(S32 x0, S32 y0, S32 z0, S32 x1, S32 y1, S32 z1, S32 coul)
{
	if (Fill_Flag_NZW == TRUE) {
		Line_ZBuffer_NZW(x0, y0, z0, x1, y1, z1, coul);
		return;
	}
	if (Fill_Flag_ZBuffer == TRUE) {
		Line_ZBuffer(x0, y0, z0, x1, y1, z1, coul);
		return;
	}
	Line_Entry(x0, y0, x1, y1, coul);
}

/*
 * Line_Entry is polyline.asm Line_A's Line_Entry: the line in coul's
 * low byte, through the fog's palette where Fill_Flag_Fog says so,
 * clipped to the window, by Bresenham's steps from x0, y0 on, both
 * ends drawn.
 */
static void
Line_Entry(S32 x0, S32 y0, S32 x1, S32 y1, S32 coul)
{
	U32 dx, dy, e, xstep, ystep;
	S32 n;
	U8 *p;
	U8 c;

	c = (U8)coul;
	if (Fill_Flag_Fog == TRUE)
		c = Fill_Logical_Palette[(U32)coul & 0xff];
	patch_Line_A_ColorX = c;
	patch_Line_A_ColorY = c;
	Color = c;
	for (;;) {
		dx = (U32)x1 - (U32)x0;
		if (dx == 0)
			goto dxnul;
		dy = (U32)y1 - (U32)y0;
		if (dy == 0)
			goto dynul;
		if (x0 < ClipXMin) {
			if (x1 < ClipXMin)
				return;
			y0 = (S32)((U32)y0 - muldiv((U32)x0 - (U32)ClipXMin, dy, dx));
			x0 = ClipXMin;
		} else if (x0 > ClipXMax) {
			if (x1 > ClipXMax)
				return;
			y0 = (S32)((U32)y0 - muldiv((U32)x0 - (U32)ClipXMax, dy, dx));
			x0 = ClipXMax;
		} else if (x1 < ClipXMin) {
			y1 = (S32)((U32)y1 - muldiv((U32)x1 - (U32)ClipXMin, dy, dx));
			x1 = ClipXMin;
		} else if (x1 > ClipXMax) {
			y1 = (S32)((U32)y1 - muldiv((U32)x1 - (U32)ClipXMax, dy, dx));
			x1 = ClipXMax;
		} else if (y0 < ClipYMin) {
			if (y1 < ClipYMin)
				return;
			x0 = (S32)((U32)x0 + muldiv((U32)ClipYMin - (U32)y0, dx, dy));
			y0 = ClipYMin;
		} else if (y0 > ClipYMax) {
			if (y1 > ClipYMax)
				return;
			x0 = (S32)((U32)x0 + muldiv((U32)ClipYMax - (U32)y0, dx, dy));
			y0 = ClipYMax;
		} else if (y1 < ClipYMin) {
			x1 = (S32)((U32)x1 + muldiv((U32)ClipYMin - (U32)y1, dx, dy));
			y1 = ClipYMin;
		} else if (y1 > ClipYMax) {
			x1 = (S32)((U32)x1 + muldiv((U32)ClipYMax - (U32)y1, dx, dy));
			y1 = ClipYMax;
		} else
			break;
	}

	dx = (U32)x1 - (U32)x0;
	xstep = 1;
	if ((S32)dx < 0) {
		dx = 0 - dx;
		xstep = 0 - xstep;
	}
	dy = (U32)y1 - (U32)y0;
	ystep = ScreenPitch;
	if ((S32)dy < 0) {
		dy = 0 - dy;
		ystep = 0 - ystep;
	}
	p = pixel(x0, y0);
	if ((S32)dx > (S32)dy) {
		e = dx >> 1;
		n = (S32)dx;
		do {
			*p = patch_Line_A_ColorX;
			e += dy;
			if (e >= dx) {
				e -= dx;
				p += (S32)ystep;
			}
			p += (S32)xstep;
		} while (--n >= 0);
	} else {
		e = dy >> 1;
		n = (S32)dy;
		do {
			*p = patch_Line_A_ColorY;
			e += dx;
			if (e >= dy) {
				e -= dy;
				p += (S32)xstep;
			}
			p += (S32)ystep;
		} while (--n >= 0);
	}
	return;

dxnul:
	if (x0 < ClipXMin || x0 > ClipXMax)
		return;
	if (y1 == y0)
		goto plot;
	if (y0 < ClipYMin) {
		if (y1 < ClipYMin)
			return;
		y0 = ClipYMin;
	}
	if (y0 > ClipYMax) {
		if (y1 > ClipYMax)
			return;
		y0 = ClipYMax;
	}
	if (y1 < ClipYMin)
		y1 = ClipYMin;
	if (y1 > ClipYMax)
		y1 = ClipYMax;
	dy = (U32)y1 - (U32)y0;
	if ((S32)dy < 0) {
		dy = 0 - dy;
		y0 = y1;
	}
	p = pixel(x1, y0);
	dy++;
	do {
		*p = Color;
		p += ScreenPitch;
	} while (--dy != 0);
	return;

dynul:
	if (y0 < ClipYMin || y0 > ClipYMax)
		return;
	if (x0 < ClipXMin) {
		if (x1 < ClipXMin)
			return;
		x0 = ClipXMin;
	}
	if (x0 > ClipXMax) {
		if (x1 > ClipXMax)
			return;
		x0 = ClipXMax;
	}
	if (x1 < ClipXMin)
		x1 = ClipXMin;
	if (x1 > ClipXMax)
		x1 = ClipXMax;
	dx = (U32)x1 - (U32)x0;
	if ((S32)dx < 0) {
		dx = 0 - dx;
		x0 = x1;
	}
	p = pixel(x0, y0);
	dx++;
	do
		*p++ = Color;
	while (--dx != 0);
	return;

plot:
	if (y0 < ClipYMin || y0 > ClipYMax)
		return;
	*pixel(x0, y0) = Color;
}

/*
 * The ends of a line of the Z buffer moved onto the window, Z1 and Z2
 * with them, as Line_ZBuffer and Line_ZBuffer_NZW clip it, and what is
 * left to draw.
 */
static int
clipz(Ends *l)
{
	U32 dx, dy, t;

	for (;;) {
		DZ = Z2 - Z1;
		dx = (U32)l->x1 - (U32)l->x0;
		dy = (U32)l->y1 - (U32)l->y0;
		if (dx == 0) {
			if (l->x0 < ClipXMin || l->x0 > ClipXMax)
				return Done;
			if (dy == 0)
				return Plot;
			if (l->y0 < ClipYMin) {
				if (l->y1 < ClipYMin)
					return Done;
				Z1 += muldiv((U32)ClipYMin - (U32)l->y0, DZ, dy);
				l->y0 = ClipYMin;
			} else if (l->y0 > ClipYMax) {
				if (l->y1 > ClipYMax)
					return Done;
				Z1 += muldiv((U32)ClipYMax - (U32)l->y0, DZ, dy);
				l->y0 = ClipYMax;
			} else if (l->y1 < ClipYMin) {
				Z2 += muldiv((U32)ClipYMin - (U32)l->y1, DZ, dy);
				l->y1 = ClipYMin;
			} else if (l->y1 > ClipYMax) {
				Z2 += muldiv((U32)ClipYMax - (U32)l->y1, DZ, dy);
				l->y1 = ClipYMax;
			} else
				return Draw;
			continue;
		}
		if (dy == 0) {
			if (l->y0 < ClipYMin || l->y0 > ClipYMax)
				return Done;
			if (l->x0 < ClipXMin) {
				if (l->x1 < ClipXMin)
					return Done;
				Z1 -= muldiv((U32)l->x0 - (U32)ClipXMin, DZ, dx);
				l->x0 = ClipXMin;
			} else if (l->x0 > ClipXMax) {
				/*
				 * FIXED: LBA2.DOS and LBA2.EXE test x1 against
				 * ClipXMin here, so that a horizontal line coming in
				 * from the window's right vanishes. The assembly and
				 * the C test it against ClipXMax.
				 */
				if (l->x1 > ClipXMax)
					return Done;
				Z1 -= muldiv((U32)l->x0 - (U32)ClipXMax, DZ, dx);
				l->x0 = ClipXMax;
			} else if (l->x1 < ClipXMin) {
				Z2 -= muldiv((U32)l->x1 - (U32)ClipXMin, DZ, dx);
				l->x1 = ClipXMin;
			} else if (l->x1 > ClipXMax) {
				Z2 -= muldiv((U32)l->x1 - (U32)ClipXMax, DZ, dx);
				l->x1 = ClipXMax;
			} else
				return Draw;
			continue;
		}
		if (l->x0 < ClipXMin) {
			if (l->x1 < ClipXMin)
				return Done;
			t = (U32)l->x0 - (U32)ClipXMin;
			Z1 -= muldiv(t, DZ, dx);
			l->y0 = (S32)((U32)l->y0 - muldiv(t, dy, dx));
			l->x0 = ClipXMin;
		} else if (l->x0 > ClipXMax) {
			if (l->x1 > ClipXMax)
				return Done;
			t = (U32)l->x0 - (U32)ClipXMax;
			Z1 -= muldiv(t, DZ, dx);
			l->y0 = (S32)((U32)l->y0 - muldiv(t, dy, dx));
			l->x0 = ClipXMax;
		} else if (l->x1 < ClipXMin) {
			t = (U32)l->x1 - (U32)ClipXMin;
			Z2 -= muldiv(t, DZ, dx);
			l->y1 = (S32)((U32)l->y1 - muldiv(t, dy, dx));
			l->x1 = ClipXMin;
		} else if (l->x1 > ClipXMax) {
			t = (U32)l->x1 - (U32)ClipXMax;
			Z2 -= muldiv(t, DZ, dx);
			l->y1 = (S32)((U32)l->y1 - muldiv(t, dy, dx));
			l->x1 = ClipXMax;
		} else if (l->y0 < ClipYMin) {
			if (l->y1 < ClipYMin)
				return Done;
			t = (U32)ClipYMin - (U32)l->y0;
			Z1 += muldiv(t, DZ, dy);
			l->x0 = (S32)((U32)l->x0 + muldiv(t, dx, dy));
			l->y0 = ClipYMin;
		} else if (l->y0 > ClipYMax) {
			if (l->y1 > ClipYMax)
				return Done;
			t = (U32)ClipYMax - (U32)l->y0;
			Z1 += muldiv(t, DZ, dy);
			l->x0 = (S32)((U32)l->x0 + muldiv(t, dx, dy));
			l->y0 = ClipYMax;
		} else if (l->y1 < ClipYMin) {
			t = (U32)ClipYMin - (U32)l->y1;
			Z2 += muldiv(t, DZ, dy);
			l->x1 = (S32)((U32)l->x1 + muldiv(t, dx, dy));
			l->y1 = ClipYMin;
		} else if (l->y1 > ClipYMax) {
			t = (U32)ClipYMax - (U32)l->y1;
			Z2 += muldiv(t, DZ, dy);
			l->x1 = (S32)((U32)l->x1 + muldiv(t, dx, dy));
			l->y1 = ClipYMax;
		} else
			return Draw;
	}
}

/* the color of a line of the Z buffer, as Line_ZBuffer and Line_ZBuffer_NZW set it */
static void
colorz(S32 coul)
{
	U8 c;

	c = (U8)coul;
	if (Fill_Flag_Fog == TRUE)
		c = Fill_Logical_Palette[(U32)coul & 0xff];
	Color = c;
}

/*
 * Z's step along a line of n steps, DZ over n, as idiv divides. FIXED:
 * LBA2.DOS and LBA2.EXE negate it where the line steps left along X or
 * up along Y, so that Z runs away from Z2 there. The assembly and the C
 * step it from Z1 to Z2 whatever the line's way.
 */
static U32
zstep(U32 n)
{
	return (U32)((S32)DZ / (S32)n);
}

/*
 * Line_ZBuffer is polyline.asm Line_ZBuffer: the line from x0, y0 to x1,
 * y1 in coul's low byte, through the fog's palette where Fill_Flag_Fog
 * says so, clipped to the window, where the Z buffer holds its Z or
 * more, which it then takes, Z from z0 to z1 in 16.16.
 */
void
Line_ZBuffer(S32 x0, S32 y0, S32 z0, S32 x1, S32 y1, S32 z1, S32 coul)
{
	Ends l;
	U32 dx, dy, xstep, ystep, e, off, frac, s, q;
	U16 z;
	S32 n;

	Z1 = (U32)z0 << 16;
	Z2 = (U32)z1 << 16;
	colorz(coul);
	l.x0 = x0;
	l.y0 = y0;
	l.x1 = x1;
	l.y1 = y1;
	switch (clipz(&l)) {
	case Done:
		return;
	case Plot:
		if (l.y0 < ClipYMin || l.y0 > ClipYMax)
			return;
		/*
		 * FIXED: LBA2.DOS and LBA2.EXE plot a line of one point
		 * whatever the Z buffer holds. The assembly and the C plot it
		 * where the Z buffer holds its Z or more, which it then takes,
		 * as the other lines' points.
		 */
		off = PTR_TabOffLine[l.y0] + (U32)l.x0;
		z = (U16)((S32)Z1 >> 16);
		if (PtrZBuffer[off] < z)
			return;
		PtrZBuffer[off] = z;
		*pixel(l.x0, l.y0) = Color;
		return;
	}
	dx = (U32)l.x1 - (U32)l.x0;
	xstep = 1;
	if ((S32)dx < 0) {
		dx = 0 - dx;
		xstep = 0 - xstep;
	}
	dy = (U32)l.y1 - (U32)l.y0;
	ystep = ScreenPitch;
	if ((S32)dy < 0) {
		dy = 0 - dy;
		ystep = 0 - ystep;
	}
	off = PTR_TabOffLine[l.y0] + (U32)l.x0;
	if ((S32)dx >= (S32)dy) {
		patch_Line_ZBuffer_DY = dy;
		patch_Line_ZBuffer_DX = dx;
		patch_Line_ZBuffer_DX1 = dx;
		q = zstep(dx);
		patch_Line_ZBuffer_DZ = q << 16;
		patch_Line_ZBuffer_IZ = (U32)((S32)q >> 16);
		patch_Line_ZBuffer_Line = ystep;
		patch_Line_ZBuffer_PtrLog = Log;
		patch_Line_ZBuffer_PtrZBuf = PtrZBuffer;
		patch_Line_ZBuffer_PtrZBuf1 = PtrZBuffer;
		e = dx >> 1;
		n = (S32)dx;
		frac = Z1 << 16;
		z = (U16)((S32)Z1 >> 16);
		do {
			if (patch_Line_ZBuffer_PtrZBuf[off] >= z) {
				patch_Line_ZBuffer_PtrZBuf1[off] = z;
				patch_Line_ZBuffer_PtrLog[off] = Color;
			}
			e += patch_Line_ZBuffer_DY;
			if (e >= patch_Line_ZBuffer_DX) {
				e -= patch_Line_ZBuffer_DX1;
				off += patch_Line_ZBuffer_Line;
			}
			off += xstep;
			s = frac + patch_Line_ZBuffer_DZ;
			z = (U16)(z + patch_Line_ZBuffer_IZ + (s < frac));
			frac = s;
		} while (--n >= 0);
		return;
	}
	patch_Line_ZBuffer_YDX = dx;
	patch_Line_ZBuffer_YDY = dy;
	patch_Line_ZBuffer_YDY1 = dy;
	q = zstep(dy);
	patch_Line_ZBuffer_YDZ = q << 16;
	patch_Line_ZBuffer_YIZ = (U32)((S32)q >> 16);
	patch_Line_ZBuffer_Row = xstep;
	patch_Line_ZBuffer_YPtrLog = Log;
	patch_Line_ZBuffer_YPtrZBuf = PtrZBuffer;
	patch_Line_ZBuffer_YPtrZBuf1 = PtrZBuffer;
	e = dy >> 1;
	n = (S32)dy;
	frac = Z1 << 16;
	z = (U16)((S32)Z1 >> 16);
	do {
		if (patch_Line_ZBuffer_YPtrZBuf[off] >= z) {
			patch_Line_ZBuffer_YPtrZBuf1[off] = z;
			patch_Line_ZBuffer_YPtrLog[off] = Color;
		}
		e += patch_Line_ZBuffer_YDX;
		if (e >= patch_Line_ZBuffer_YDY) {
			e -= patch_Line_ZBuffer_YDY1;
			off += patch_Line_ZBuffer_Row;
		}
		s = frac + patch_Line_ZBuffer_YDZ;
		z = (U16)(z + patch_Line_ZBuffer_YIZ + (s < frac));
		frac = s;
		off += ystep;
	} while (--n >= 0);
}

/*
 * Line_ZBuffer_NZW is polyline.asm Line_ZBuffer_NZW: Line_ZBuffer's
 * line, the Z buffer left as it is.
 */
void
Line_ZBuffer_NZW(S32 x0, S32 y0, S32 z0, S32 x1, S32 y1, S32 z1, S32 coul)
{
	Ends l;
	U32 dx, dy, xstep, ystep, e, off, frac, s, q;
	U16 z;
	S32 n;

	Z1 = (U32)z0 << 16;
	Z2 = (U32)z1 << 16;
	colorz(coul);
	l.x0 = x0;
	l.y0 = y0;
	l.x1 = x1;
	l.y1 = y1;
	switch (clipz(&l)) {
	case Done:
		return;
	case Plot:
		if (l.y0 < ClipYMin || l.y0 > ClipYMax)
			return;
		off = PTR_TabOffLine[l.y0] + (U32)l.x0;
		z = (U16)((S32)Z1 >> 16);
		if (PtrZBuffer[off] < z)
			return;
		*pixel(l.x0, l.y0) = Color;
		return;
	}
	dx = (U32)l.x1 - (U32)l.x0;
	xstep = 1;
	if ((S32)dx < 0) {
		dx = 0 - dx;
		xstep = 0 - xstep;
	}
	dy = (U32)l.y1 - (U32)l.y0;
	ystep = ScreenPitch;
	if ((S32)dy < 0) {
		dy = 0 - dy;
		ystep = 0 - ystep;
	}
	off = PTR_TabOffLine[l.y0] + (U32)l.x0;
	if ((S32)dx >= (S32)dy) {
		patch_Line_ZBuffer_NZW_DY = dy;
		patch_Line_ZBuffer_NZW_DX = dx;
		patch_Line_ZBuffer_NZW_DX1 = dx;
		q = zstep(dx);
		patch_Line_ZBuffer_NZW_DZ = q << 16;
		patch_Line_ZBuffer_NZW_IZ = (U32)((S32)q >> 16);
		patch_Line_ZBuffer_NZW_Line = ystep;
		patch_Line_ZBuffer_NZW_PtrLog = Log;
		patch_Line_ZBuffer_NZW_PtrZBuf = PtrZBuffer;
		e = dx >> 1;
		n = (S32)dx;
		frac = Z1 << 16;
		z = (U16)((S32)Z1 >> 16);
		do {
			if (patch_Line_ZBuffer_NZW_PtrZBuf[off] >= z)
				patch_Line_ZBuffer_NZW_PtrLog[off] = Color;
			e += patch_Line_ZBuffer_NZW_DY;
			if (e >= patch_Line_ZBuffer_NZW_DX) {
				e -= patch_Line_ZBuffer_NZW_DX1;
				off += patch_Line_ZBuffer_NZW_Line;
			}
			off += xstep;
			s = frac + patch_Line_ZBuffer_NZW_DZ;
			z = (U16)(z + patch_Line_ZBuffer_NZW_IZ + (s < frac));
			frac = s;
		} while (--n >= 0);
		return;
	}
	patch_Line_ZBuffer_NZW_YDX = dx;
	patch_Line_ZBuffer_NZW_YDY = dy;
	patch_Line_ZBuffer_NZW_YDY1 = dy;
	q = zstep(dy);
	patch_Line_ZBuffer_NZW_YDZ = q << 16;
	patch_Line_ZBuffer_NZW_YIZ = (U32)((S32)q >> 16);
	patch_Line_ZBuffer_NZW_Row = xstep;
	patch_Line_ZBuffer_NZW_YPtrLog = Log;
	patch_Line_ZBuffer_NZW_YPtrZBuf = PtrZBuffer;
	e = dy >> 1;
	n = (S32)dy;
	frac = Z1 << 16;
	z = (U16)((S32)Z1 >> 16);
	do {
		if (patch_Line_ZBuffer_NZW_YPtrZBuf[off] >= z)
			patch_Line_ZBuffer_NZW_YPtrLog[off] = Color;
		e += patch_Line_ZBuffer_NZW_YDX;
		if (e >= patch_Line_ZBuffer_NZW_YDY) {
			e -= patch_Line_ZBuffer_NZW_YDY1;
			off += patch_Line_ZBuffer_NZW_Row;
		}
		s = frac + patch_Line_ZBuffer_NZW_YDZ;
		z = (U16)(z + patch_Line_ZBuffer_NZW_YIZ + (s < frac));
		frac = s;
		off += ystep;
	} while (--n >= 0);
}
