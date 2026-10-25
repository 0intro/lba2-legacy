#include <stdint.h>
#include <mmx.h>
#include <system/adeline.h>
#include <3d/datamat.h>
#include <3d/camera.h>
#include <3d/lproj.h>

extern S32	MMX_DEMI2[2];

/* (Xp, Yp) the point (x, y, z) about the camera projected in isometry, as LongProjectPointIso projects it */
static void
iso(U32 x, U32 y, U32 z)
{
	Xp = (S32)((U32)((S32)((x - z)*3) >> 6) + (U32)XCentre);
	Yp = (S32)((U32)((S32)((z + x)*6 - y*15) >> 8) + (U32)YCentre + 1);
}

/*
 * LongRotateProjectPointIsoM is lrproism.asm LongRotateProjectPointIsoM:
 * the point (x, y, z) turned by Mat as LongRotatePointM turns it, then
 * projected in isometry into (Xp, Yp).
 */
void
LongRotateProjectPointIsoM(TYPE_MAT *Mat, S32 x, S32 y, S32 z)
{
	U8 *m;
	S32 xr, yr, zr;

	m = (U8*)Mat;
	movdt(5, (U32)z);
	movdt(6, (U32)x);
	movq(4, 5);
	movdt(7, (U32)y);
	psllq(5, 16);
	movqld(0, m);
	punpcklwd(6, 7);
	movq(7, 6);
	punpckldq(6, 4);
	movq(1, 0);
	punpckhdq(7, 5);
	movqld(2, m+8);
	psrlw(6, 1);
	movq(3, 2);
	pmaddwd(0, 6);
	pmaddwd(1, 7);
	pmaddwd(2, 6);
	padddm(0, MMX_DEMI2);
	pmaddwd(3, 7);
	pmaddwdm(7, m+16);
	psrad(0, 13);
	padddm(2, MMX_DEMI2);
	pslld(1, 2);
	psrad(2, 13);
	paddd(0, 1);
	pmaddwdm(6, m+16);
	pslld(3, 2);
	paddd(2, 3);
	movq(3, 0);
	punpckldq(0, 2);
	punpckhdq(3, 2);
	padddm(6, MMX_DEMI2);
	paddd(0, 3);
	pslld(7, 2);
	xr = (S32)movdf(0);
	psrad(6, 13);
	psrlq(0, 32);
	paddd(6, 7);
	movq(7, 6);
	psrlq(6, 32);
	yr = (S32)movdf(0);
	paddd(7, 6);
	zr = (S32)movdf(7);
	/*
	 * FIXED: LBA2.DOS and LBA2.EXE subtract the turned point's z from
	 * its x, where the other forms subtract CameraX. The assembly and
	 * the C subtract CameraX.
	 */
	iso((U32)xr - (U32)CameraX, (U32)yr - (U32)CameraY, (U32)zr - (U32)CameraZ);
}
