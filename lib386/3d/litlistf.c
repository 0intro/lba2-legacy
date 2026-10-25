#include <stdint.h>
#include <x87.h>
#include <system/adeline.h>
#include <3d/datamat.h>
#include <3d/camera.h>
#include <3d/light.h>
#include <3d/lirot3d.h>

extern float	FactorLight;

/*
 * LightListF is litlistf.asm LightListF: Dst the light in 8.8 on each of
 * the NbPt normals of Src, on the 387, a normal's sum started as the
 * last one's ends: the light's vector turned back by Mat, scaled by
 * FactorLight into X0, Y0 and Z0 as floats, then each normal's dot
 * product with it, 0 where it is below 0. d and s are the lists' ends
 * the assembly counts from by c, t the long it keeps on its stack.
 */
void
LightListF(TYPE_MAT *Mat, S16 *Dst, TYPE_VT16 *Src, S32 NbPt)
{
	TYPE_VT16 *s;
	S16 *d;
	S32 c, t;

	if (NbPt == 0)
		return;
	/*
	 * FIXED: the assembly counts its points up to 0 after each, and from
	 * a count below 0 runs through memory. The C returns at once.
	 */
	if (NbPt < 0)
		return;
	LongInverseRotatePointF(Mat, CameraXLight, CameraYLight, CameraZLight);
	fild32(&Z0);
	d = Dst + NbPt - 1;
	fild32(&Y0);
	fild32(&X0);
	s = Src + NbPt;
	c = 1 - NbPt;
	fmul32(&FactorLight);
	fxch(1);
	fmul32(&FactorLight);
	fxch(2);
	fmul32(&FactorLight);
	fxch(2);
	fstp32((float*)&Y0);
	fstp32((float*)&X0);
	fstp32((float*)&Z0);
	fild16(&s[c-1].X);
	fild16(&s[c-1].Y);
	fild16(&s[c-1].Z);
	fxch(2);
	fmul32((float*)&X0);
	fxch(1);
	fmul32((float*)&Y0);
	fxch(2);
	fmul32((float*)&Z0);
	fxch(1);
	t = 0;
	if (c == 0)
		goto one;
	fild16(&s[c].Z);
	fild16(&s[c].Y);
	fild16(&s[c].X);
	fxch(1);
	fmul32((float*)&Y0);
	fxch(5);
	faddp(4);
	fmul32((float*)&X0);
	fxch(2);
	faddp(3);
	c++;
	if (c == 0)
		goto last;
	for (;;) {
		fmul32((float*)&Z0);
		fxch(2);
		fild16(&s[c].X);
		fild16(&s[c].Y);
		fild16(&s[c].Z);
		fxch(3);
		fistp32(&t);
		fmul32((float*)&Y0);
		fxch(5);
		faddp(4);
		fmul32((float*)&X0);
		fxch(2);
		faddp(3);
		d[c-1] = t < 0 ? 0 : (S16)t;
		c++;
		if (c == 0)
			break;
	}
last:
	fmul32((float*)&Z0);
	fxch(2);
	fistp32(&t);
	faddp(2);
	d[-1] = t < 0 ? 0 : (S16)t;
	faddp(1);
	fistp32(&t);
	d[0] = t < 0 ? 0 : (S16)t;
	return;
one:
	faddp(2);
	faddp(1);
	fistp32(&t);
	d[0] = t < 0 ? 0 : (S16)t;
}
