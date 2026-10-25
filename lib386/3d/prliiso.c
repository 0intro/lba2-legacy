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
 * ProjectListIso is prliiso.asm ProjectListIso: Dst the NbPt points of
 * Src about (OrgX, OrgY, OrgZ) projected in isometry, words packed in a
 * long, Over off the words, the box ScreenXMin to ScreenYMax grown to
 * take them in. Each point's Z and Grp take, as a long, half the sum of
 * its X and Z, by which the points are sorted. The result is the last
 * long written, and where NbPt is 0 or less EAX as the assembly found
 * it, which the C gives as 0.
 */
S32
ProjectListIso(TYPE_PT *Dst, TYPE_VT16 *Src, S32 NbPt, S32 OrgX, S32 OrgY, S32 OrgZ)
{
	S32 k, x, y, z, xe, ye, half;
	U32 v;

	v = 0;
	/*
	 * FIXED: LBA2.DOS and LBA2.EXE test the count after each point, so
	 * that from 0 or less they run through memory. The assembly and the
	 * C return at once for it.
	 */
	for (k = 0; k < NbPt; k++) {
		x = Src[k].X;
		y = Src[k].Y;
		z = Src[k].Z;
		half = (x + z) >> 1;
		Src[k].Z = (S16)half;
		Src[k].Grp = (S16)((U32)half >> 16);
		x = (S32)((U32)x - (U32)OrgX);
		y = (S32)((U32)y - (U32)OrgY);
		z = (S32)((U32)z - (U32)OrgZ);
		xe = (S32)((U32)((S32)(((U32)x - (U32)z)*3) >> 6) + (U32)XCentre);
		ye = (S32)((((U32)z + (U32)x)*6 - (U32)y*15));
		ye = (S32)((U32)(ye >> 8) + (U32)YCentre + 1);
		if (over(xe) || over(ye)) {
			v = Over;
		} else {
			if (xe < ScreenXMin)
				ScreenXMin = xe;
			if (xe > ScreenXMax)
				ScreenXMax = xe;
			if (ye < ScreenYMin)
				ScreenYMin = ye;
			if (ye > ScreenYMax)
				ScreenYMax = ye;
			v = (U32)ye<<16 | ((U32)xe & 0xffff);
		}
		Dst[k].X = (S16)v;
		Dst[k].Y = (S16)(v >> 16);
	}
	return (S32)v;
}
