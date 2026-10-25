#include <stdint.h>
#include <system/adeline.h>
#include <svga/logphys.h>
#include <svga/clip.h>
#include <polygon/poly.h>
#include <polygon/filler.h>

/* a line of a disc: y on the screen, from Sph_XMin to Sph_XMax, the assembly's EBX */
typedef void	Func_SphLine(S32 y);

Func_SphLine	Sph_Line_Flat, Sph_Line_FlatZBuf, Sph_Line_FlatNZW, Sph_Line_Transp;

/* polydisc.asm's data, in its order */
S32	Z_Value;	/* the disc's Z in the Z buffer */
S32	Sph_YMin;	/* the disc's lines on the screen */
S32	Sph_YMax;
S32	Sph_XMin;	/* the ends of a line, the last left out */
S32	Sph_XMax;
U8	Sph_Coul;

/*
 * The disc's Z in the Z buffer, which the assembly takes in EDI, outside
 * poly.h's prototype: Fill_Sphere's callers set it.
 */
S32	Fill_Sphere_Z;

/* the lines' offsets, which SetScreenPitch patches */
U32	*patch_Fill_VLDisc1 = TabOffLine;
U32	*patch_Fill_VLDisc2 = TabOffLine;
U32	*patch_Fill_VLDisc3 = TabOffLine;
U32	*patch_Fill_VLDisc4 = TabOffLine;

/*
 * The line y from x0 to x1, as Fill_Sphere draws each: inside the
 * window, or clipped to it where clip says so, if it lies between
 * Sph_YMin and Sph_YMax. There, where an end lies beyond the window's
 * other side, the line and those past it, below it where lower says so
 * and above it otherwise, leave the disc.
 */
static void
sphline(S32 y, S32 x0, S32 x1, int clip, int lower)
{
	if (!clip) {
		Sph_XMin = x0;
		Sph_XMax = x1;
		((Func_SphLine*)(VOID_FUNC*)Fill_Filler)(y);
		return;
	}
	if (y > Sph_YMax || y < Sph_YMin)
		return;
	if (x0 < ClipXMin)
		x0 = ClipXMin;
	else if (x0 > ClipXMax)
		goto out;
	Sph_XMin = x0;
	if (x1 > ClipXMax)
		x1 = ClipXMax;
	else if (x1 < ClipXMin)
		goto out;
	Sph_XMax = x1;
	((Func_SphLine*)(VOID_FUNC*)Fill_Filler)(y);
	return;
out:
	if (lower)
		Sph_YMax = (S32)((U32)y - 1);
	else
		Sph_YMin = (S32)((U32)y + 1);
}

/*
 * Fill_Sphere is polydisc.asm Fill_Sphere: the disc of radius Rayon
 * about Centre_X, Centre_Y in Color_Sphere, through the fog's palette
 * where Fill_Flag_Fog says so, transparent where Type_Sphere is 2 and
 * flat otherwise, at Fill_Sphere_Z in the Z buffer where
 * Fill_Flag_ZBuffer says so, its lines those of the midpoint circle's
 * octants, clipped where the disc crosses the window. The assembly also
 * returns 1 in EAX where it drew, and 0 where the disc lies off the
 * window or, clipped, keeps one line of it at most: a value poly.h's
 * prototype leaves out.
 */
void
Fill_Sphere(S32 Type_Sphere, S32 Color_Sphere, S32 Centre_X, S32 Centre_Y, S32 Rayon)
{
	Func_SphLine *line;
	S32 px, py, y, x, x0, x1;
	U32 xc, yc, c, sum, s;
	int clip, carry;

	if (Fill_Flag_ZBuffer == TRUE) {
		Z_Value = Fill_Sphere_Z;
		line = Sph_Line_FlatZBuf;
		if (Fill_Flag_NZW == TRUE)
			line = Sph_Line_FlatNZW;
		if (Type_Sphere == 2)
			line = Sph_Line_Transp;
	} else {
		line = Sph_Line_Flat;
		if (Type_Sphere == 2)
			line = Sph_Line_Transp;
	}
	c = (U32)Color_Sphere & 0xff;
	if (Fill_Flag_Fog == TRUE)
		c = Fill_Logical_Palette[c];
	Sph_Coul = (U8)c;
	Fill_Filler = (FUNC_FILLER*)(VOID_FUNC*)line;

	xc = (U32)Centre_X;
	yc = (U32)Centre_Y;
	px = Rayon;
	py = 0;
	sum = 0 - (U32)Rayon;
	clip = 0;
	y = (S32)(yc - (U32)px);
	if (y > ClipYMax)
		return;
	if (y < ClipYMin) {
		clip++;
		y = ClipYMin;
	}
	Sph_YMin = y;
	y = (S32)(yc + (U32)px);
	if (y < ClipYMin)
		return;
	if (y > ClipYMax) {
		clip++;
		y = ClipYMax;
	}
	Sph_YMax = y;
	x = (S32)(xc + (U32)px);
	if (x < ClipXMin)
		return;
	if (x > ClipXMax)
		clip++;
	x = (S32)(xc - (U32)px);
	if (x > ClipXMax)
		return;
	if (x < ClipXMin)
		clip++;

	for (; py <= px; py++) {
		x0 = (S32)(xc - (U32)px);
		x1 = (S32)(xc + (U32)px);
		sphline((S32)(yc + (U32)py), x0, x1, clip, 1);
		sphline((S32)(yc - (U32)py), x0, x1, clip, 0);
		s = sum + (U32)py;
		carry = s < sum;
		sum = s;
		if (carry) {
			x0 = (S32)(xc - (U32)py);
			x1 = (S32)(xc + (U32)py);
			sphline((S32)(yc + (U32)px), x0, x1, clip, 1);
			sphline((S32)(yc - (U32)px), x0, x1, clip, 0);
			px--;
			sum -= (U32)px;
		}
	}
}

/*
 * Sph_Line_Flat is polydisc.asm Sph_Line_Flat: the line in Sph_Coul,
 * by words from an even address.
 */
void
Sph_Line_Flat(S32 y)
{
	U8 *p;
	S32 n;
	U32 k;

	p = (U8*)Log + patch_Fill_VLDisc1[y] + Sph_XMin;
	n = (S32)((U32)Sph_XMax - (U32)Sph_XMin);
	if (n <= 0)
		return;
	if ((uintptr_t)p & 1) {
		*p++ = Sph_Coul;
		n--;
	}
	for (k = (U32)n >> 1; k != 0; k--) {
		p[0] = Sph_Coul;
		p[1] = Sph_Coul;
		p += 2;
	}
	if (n & 1)
		*p = Sph_Coul;
}

/*
 * Sph_Line_FlatZBuf is polydisc.asm Sph_Line_FlatZBuf: the line in
 * Sph_Coul where the Z buffer holds Z_Value's low word or more, which
 * it then takes.
 */
void
Sph_Line_FlatZBuf(S32 y)
{
	U8 *p;
	U16 *z;
	U32 off;
	S32 n;
	U16 zv;

	off = patch_Fill_VLDisc3[y];
	p = (U8*)Log + off + Sph_XMin;
	z = PtrZBuffer + off + Sph_XMin;
	n = (S32)((U32)Sph_XMax - (U32)Sph_XMin);
	if (n <= 0)
		return;
	zv = (U16)Z_Value;
	do {
		if (*z >= zv) {
			*z = zv;
			*p = Sph_Coul;
		}
		z++;
		p++;
	} while (--n != 0);
}

/*
 * Sph_Line_FlatNZW is polydisc.asm Sph_Line_FlatNZW: Sph_Line_FlatZBuf's
 * line, the Z buffer left as it is.
 */
void
Sph_Line_FlatNZW(S32 y)
{
	U8 *p;
	U16 *z;
	U32 off;
	S32 n;
	U16 zv;

	off = patch_Fill_VLDisc4[y];
	p = (U8*)Log + off + Sph_XMin;
	z = PtrZBuffer + off + Sph_XMin;
	n = (S32)((U32)Sph_XMax - (U32)Sph_XMin);
	if (n <= 0)
		return;
	zv = (U16)Z_Value;
	do {
		if (*z >= zv)
			*p = Sph_Coul;
		z++;
		p++;
	} while (--n != 0);
}

/*
 * Sph_Line_Transp is polydisc.asm Sph_Line_Transp: each byte of the
 * line's low nibble under Sph_Coul's high one, by words from an even
 * address.
 */
void
Sph_Line_Transp(S32 y)
{
	U8 *p;
	S32 n;
	U32 k;
	U8 c;

	p = (U8*)Log + patch_Fill_VLDisc2[y] + Sph_XMin;
	n = (S32)((U32)Sph_XMax - (U32)Sph_XMin);
	if (n <= 0)
		return;
	c = Sph_Coul & 0xf0;
	if ((uintptr_t)p & 1) {
		*p = (U8)((*p & 0x0f) + c);
		p++;
		n--;
	}
	for (k = (U32)n >> 1; k != 0; k--) {
		p[0] = (U8)((p[0] & 0x0f) + c);
		p[1] = (U8)((p[1] & 0x0f) + c);
		p += 2;
	}
	if (n & 1)
		*p = (U8)((*p & 0x0f) + c);
}
