#include <stdint.h>
#include <system/adeline.h>
#include <3d/datamat.h>
#include <3d/camera.h>
#include <3d/lproj.h>
#include <svga/screenxy.h>

enum
{
	Sat = 32767*2,	/* the largest of either word plus 32767 that the test of both passes */
};

static const U32	Over = 0x80008000;	/* a point clipped or off the words, both of them -32768 */

/*
 * Whether idiv divides the 64 bits n by d, its quotient in *q: it
 * faults where d is 0 or the quotient leaves the longs.
 */
static int
idiv(int64_t n, S32 d, S32 *q)
{
	int64_t r;

	if (d == 0)
		return 0;
	r = n / d;
	if (r < INT32_MIN || r > INT32_MAX)
		return 0;
	*q = (S32)r;
	return 1;
}

/*
 * LongProjectList3DI is lprli3di.asm LongProjectList3DI: Dst the NbPt
 * points of longs at Src, TYPE_VT32's, about (OrgX, OrgY, OrgZ)
 * projected in perspective, words packed in a long, Over nearer than
 * NearClip or off the words, the box ScreenXMin to ScreenYMax grown to
 * take them in. The result is the last long written. The assembly grows
 * the box before it tests the words, and tests them by the OR of each
 * plus 32767, which takes some points within the words as off. After a
 * point nearer than NearClip it reads that point again for each of the
 * next, which all come out Over. The C does the same.
 */
S32
LongProjectList3DI(TYPE_PT *Dst, TYPE_VT16 *Src, S32 NbPt, S32 OrgX, S32 OrgY, S32 OrgZ)
{
	TYPE_VT32 *p;
	S32 k, x, y, z, xe, ye;
	U32 v;

	p = (TYPE_VT32*)Src;
	v = 0;
	/*
	 * FIXED: the assembly tests its count after each point, and from 0
	 * or less runs through memory. The C tests it before each.
	 */
	for (k = 0; k < NbPt; k++) {
		z = (S32)((U32)OrgZ - (U32)p->Z);
		v = Over;
		if (z < NearClip)
			goto store;
		x = (S32)((U32)p->X - (U32)OrgX);
		y = (S32)((U32)OrgY - (U32)p->Y);
		p++;
		/*
		 * FIXED: the assembly's idiv faults where z is 0 or the
		 * quotient leaves the longs, which the game's points keep
		 * away from. The C takes the point as off the words.
		 */
		if (!idiv((int64_t)x * LFactorX, z, &xe) || !idiv((int64_t)y * LFactorY, z, &ye))
			goto store;
		xe = (S32)((U32)xe + (U32)XCentre);
		ye = (S32)((U32)ye + (U32)YCentre);
		if (xe < ScreenXMin)
			ScreenXMin = xe;
		if (xe > ScreenXMax)
			ScreenXMax = xe;
		if (ye < ScreenYMin)
			ScreenYMin = ye;
		if (ye > ScreenYMax)
			ScreenYMax = ye;
		if ((((U32)xe + 32767) | ((U32)ye + 32767)) > Sat)
			goto store;
		v = (U32)ye<<16 | ((U32)xe & 0xffff);
	store:
		Dst[k].X = (S16)v;
		Dst[k].Y = (S16)(v >> 16);
	}
	return (S32)v;
}
