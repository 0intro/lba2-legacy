#include <system/adeline.h>
#include <3d/datamat.h>
#include <3d/camera.h>
#include <3d/light.h>
#include <3d/irot3d.h>

/*
 * LightListI is litlisti.asm LightListI: Dst the light in 8.8 on each
 * of the NbPt normals of Src, the dot product of the normal and the
 * light's vector turned back by Mat, 0 where it is below 0, rounded by
 * the bit shifted out.
 */
void
LightListI(TYPE_MAT *Mat, S16 *Dst, TYPE_VT16 *Src, S32 NbPt)
{
	S32 lx, ly, l, k;

	/*
	 * FIXED: LBA2.DOS and LBA2.EXE return for a count of 0 alone, and
	 * from one below 0 run through memory. The assembly and the C return
	 * for it too.
	 */
	if (NbPt <= 0)
		return;
	InverseRotatePointI(Mat, CameraXLight, CameraYLight, CameraZLight);
	lx = X0;
	ly = Y0;
	for (k = 0; k < NbPt; k++) {
		l = (S32)((U32)Src[k].X*(U32)lx + (U32)Src[k].Y*(U32)ly + (U32)Src[k].Z*(U32)Z0);
		if (l < 0)
			Dst[k] = 0;
		else
			Dst[k] = (S16)((l >> 16) + (l>>15 & 1));
	}
}
