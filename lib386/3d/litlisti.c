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

	if (NbPt == 0)
		return;
	InverseRotatePointI(Mat, CameraXLight, CameraYLight, CameraZLight);
	lx = X0;
	ly = Y0;
	/*
	 * FIXED: the assembly counts its points down to 0 after each, and
	 * from a count below 0 runs through memory. The C tests it before each.
	 */
	for (k = 0; k < NbPt; k++) {
		l = (S32)((U32)Src[k].X*(U32)lx + (U32)Src[k].Y*(U32)ly + (U32)Src[k].Z*(U32)Z0);
		if (l < 0)
			Dst[k] = 0;
		else
			Dst[k] = (S16)((l >> 16) + (l>>15 & 1));
	}
}
