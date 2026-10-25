#include <stdint.h>
#include <x87.h>
#include <mmx.h>
#include <system/adeline.h>
#include <3d/datamat.h>
#include <3d/camera.h>
#include <3d/lproj.h>
#include <svga/screenxy.h>

static const U32	Over = 0x80008000;	/* a point clipped or off the words, both of them -32768 */

/* whether v leaves -32767 to 32767 */
static int
over(S32 v)
{
	return v > 32767 || v < -32767;
}

/* the long v into the point at d, X its lower word */
static void
put(TYPE_PT *d, U32 v)
{
	d->X = (S16)v;
	d->Y = (S16)(v >> 16);
}

/*
 * The point (Xp, Yp) the 387 projected, centred, packed in a long, Over
 * off the words, the box ScreenXMin to ScreenYMax grown to take it in.
 * *r is what the assembly leaves in EAX: Ye, shifted up when packed.
 */
static U32
pack(S32 *r)
{
	S32 xe, ye;

	xe = (S32)((U32)Xp + (U32)XCentre);
	ye = (S32)((U32)Yp + (U32)YCentre);
	*r = ye;
	if (over(xe) || over(ye))
		return Over;
	if (xe < ScreenXMin)
		ScreenXMin = xe;
	if (xe > ScreenXMax)
		ScreenXMax = xe;
	if (ye < ScreenYMin)
		ScreenYMin = ye;
	if (ye > ScreenYMax)
		ScreenYMax = ye;
	*r = (S32)((U32)ye << 16);
	return (U32)ye<<16 | ((U32)xe & 0xffff);
}

/*
 * prli3df.asm's projection of a list on the 387, a point's division
 * started as the last one's ends: ProjectList3DI's on the 387 by
 * FRatioX and FRatioY, the point turned through X0, Y0 and Z0 and
 * projected into Xp and Yp. Its result is what the assembly leaves in
 * EAX: the last Ye, or the last depth where every point is clipped.
 */
static S32
list(TYPE_PT *Dst, TYPE_VT16 *Src, S32 NbPt, S32 OrgX, S32 OrgY, S32 OrgZ)
{
	TYPE_VT16 *s, *e;
	TYPE_PT *d, *b;
	S32 clip, z, r;
	U32 v;

	s = Src;
	e = Src + NbPt;
	d = Dst;
	clip = NearClip;
	z = (S32)(0 - ((U32)s->Z - (U32)OrgZ));
	s++;
	r = z;
	if (z < clip)
		goto clip0;
first:
	Z0 = z;
	Y0 = (S32)((U32)s[-1].Y - (U32)OrgY);
	X0 = (S32)((U32)s[-1].X - (U32)OrgX);
	b = d;
	fld32(&FRatioX);
	fld32(&FRatioY);
	fild32(&Z0);
	fild32(&X0);
	fild32(&Y0);
	fxch(2);
	fdivrst(4);
	if (s == e)
		goto last;
next:
	d++;
	z = (S32)(0 - ((U32)s->Z - (U32)OrgZ));
	s++;
	r = z;
	if (z < NearClip)
		goto clip;
point:
	Z0 = z;
	fmulsti(2);
	Y0 = (S32)((U32)s[-1].Y - (U32)OrgY);
	X0 = (S32)((U32)s[-1].X - (U32)OrgX);
	fmulp(1);
	fild32(&Z0);
	fxch(2);
	fmulst(3);
	fxch(1);
	fistp32(&Xp);
	fistp32(&Yp);
	fild32(&X0);
	fild32(&Y0);
	fxch(2);
	fdivrst(4);
	v = pack(&r);
	put(b, v);
	b = d;
	if (s != e)
		goto next;
last:
	fmulsti(2);
	fmulp(1);
	fxch(1);
	fmulst(2);
	fxch(1);
	fistp32(&Xp);
	fistp32(&Yp);
	v = pack(&r);
	put(b, v);
	fsubp(0);
	fsubp(0);
	return r;
clip0:
	put(d, Over);
	d++;
	if (s == e)
		return r;
	z = (S32)(0 - ((U32)s->Z - (U32)OrgZ));
	s++;
	r = z;
	if (z < clip)
		goto clip0;
	goto first;
clip:
	clip = NearClip;
	for (;;) {
		put(d, Over);
		d++;
		if (s == e)
			goto last;
		z = (S32)(0 - ((U32)s->Z - (U32)OrgZ));
		s++;
		r = z;
		if (z >= clip)
			goto point;
	}
}

/*
 * ProjectList3DF is prli3df.asm ProjectList3DF: Dst the NbPt points of
 * Src about (OrgX, OrgY, OrgZ) projected in perspective on the 387, as
 * list projects them. Where NbPt is 0 or less the assembly returns EAX
 * as it found it, and the C 0.
 */
S32
ProjectList3DF(TYPE_PT *Dst, TYPE_VT16 *Src, S32 NbPt, S32 OrgX, S32 OrgY, S32 OrgZ)
{
	/*
	 * FIXED: LBA2.DOS and LBA2.EXE return for a count of 0 alone, and
	 * from one below 0 run through memory. The assembly and the C return
	 * for it too.
	 */
	if (NbPt <= 0)
		return 0;
	return list(Dst, Src, NbPt, OrgX, OrgY, OrgZ);
}

/* ProjectList3DMF is prli3df.asm ProjectList3DMF: ProjectList3DF after emms, for a 387 in MMX's state */
S32
ProjectList3DMF(TYPE_PT *Dst, TYPE_VT16 *Src, S32 NbPt, S32 OrgX, S32 OrgY, S32 OrgZ)
{
	if (NbPt <= 0)
		return 0;
	emms();
	return list(Dst, Src, NbPt, OrgX, OrgY, OrgZ);
}
