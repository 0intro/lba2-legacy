#include <stdint.h>
#include <system/adeline.h>
#include <3d/datamat.h>
#include <3d/camera.h>
#include <3d/lproj.h>
#include <svga/screenxy.h>

static const U32	Over = 0x80008000;	/* a point off the words, both of them -32768 */

/* whether v leaves -32767 to 32767 */
static int
over(S32 v)
{
	return v > 32767 || v < -32767;
}

/*
 * LongProjectListIso is lprliiso.asm LongProjectListIso: Dst the NbPt
 * points of longs at Src, TYPE_VT32's, about (OrgX, OrgY, OrgZ)
 * projected in isometry, words packed in a long, Over off the words,
 * the box ScreenXMin to ScreenYMax grown to take them in. The result is
 * the last long written, and where NbPt is 0 or less EAX as the
 * assembly found it, which the C gives as 0.
 */
S32
LongProjectListIso(TYPE_PT *Dst, TYPE_VT16 *Src, S32 NbPt, S32 OrgX, S32 OrgY, S32 OrgZ)
{
	TYPE_VT32 *p;
	S32 k, x, y, z, xe, ye;
	U32 v;

	p = (TYPE_VT32*)Src;
	v = 0;
	/*
	 * FIXED: LBA2.DOS and LBA2.EXE test the count after each point, so
	 * that from 0 or less they run through memory. The assembly and the
	 * C return at once for it.
	 */
	for (k = 0; k < NbPt; k++, p++) {
		z = (S32)((U32)p->Z - (U32)OrgZ);
		x = (S32)((U32)p->X - (U32)OrgX);
		y = (S32)((U32)p->Y - (U32)OrgY);
		xe = (S32)((U32)((S32)(((U32)x - (U32)z)*3) >> 6) + (U32)XCentre);
		ye = (S32)((((U32)z + (U32)x)*6 - (U32)y*15));
		ye = (S32)((U32)(ye >> 8) + (U32)YCentre + 1);
		/*
		 * FIXED: LBA2.DOS and LBA2.EXE write a point off the words but
		 * the last as its X, a whole long, and the last point as its Y
		 * alone where it lies within them. The assembly and the C write
		 * Over for the first and both words for the second.
		 */
		if (over(xe) || over(ye))
			v = Over;
		else {
			if (xe < ScreenXMin)
				ScreenXMin = xe;
			if (xe > ScreenXMax)
				ScreenXMax = xe;
			if (ye < ScreenYMin)
				ScreenYMin = ye;
			if (ye > ScreenYMax)
				ScreenYMax = ye;
			v = (U32)ye << 16 | ((U32)xe & 0xffff);
		}
		Dst[k].X = (S16)v;
		Dst[k].Y = (S16)(v >> 16);
	}
	return (S32)v;
}
