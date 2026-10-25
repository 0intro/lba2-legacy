#include <stdint.h>
#include <system/adeline.h>
#include <3d/sintab.h>
#include <3d/imat3ds.h>
#include <3d/fix14.h>

/*
 * InitMatrix3DSI is imat3dsi.asm InitMatrix3DSI: MatDst the rotation of
 * 3D Studio's camera, by gamma about z, then alpha about x, then beta
 * about y, in 2.14, each product rounded as the assembly rounds it, its
 * translation 0. The assembly negates a product p, for its rounding, as
 * ~(p-8193).
 */
void
InitMatrix3DSI(TYPE_MAT *MatDst, S32 alpha, S32 beta, S32 gamma)
{
	S32 sa, ca, sb, cb, sg, cg, sasg, x;

	alpha &= 4095;
	gamma &= 4095;
	beta &= 4095;
	sg = SinTab[gamma];
	sa = SinTab[alpha];
	cg = CosTab[gamma];
	ca = CosTab[alpha];
	sasg = sar14c((U32)sa * (U32)sg);
	MatDst->I.M12 = sar14h(0 - (U32)ca*(U32)sg);
	MatDst->I.M32 = sa;
	sb = SinTab[beta];
	MatDst->I.M22 = sar14c((U32)ca * (U32)cg);
	x = sar14h(0 - (U32)sa*(U32)cg);
	cb = CosTab[beta];
	MatDst->I.M33 = sar14c((U32)ca * (U32)cb);
	MatDst->I.M31 = sar14h(0 - (U32)ca*(U32)sb);
	MatDst->I.M13 = sar14c((U32)sasg*(U32)cb + (U32)cg*(U32)sb);
	MatDst->I.M11 = sar14h((U32)cg*(U32)cb - (U32)sasg*(U32)sb);
	MatDst->I.M23 = sar14c((U32)x*(U32)cb + (U32)sg*(U32)sb);
	MatDst->I.TX = 0;
	MatDst->I.M21 = sar14c((U32)sg*(U32)cb - (U32)x*(U32)sb);
	MatDst->I.TY = 0;
	MatDst->I.TZ = 0;
}
