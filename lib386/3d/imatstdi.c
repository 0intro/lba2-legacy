#include <stdint.h>
#include <system/adeline.h>
#include <3d/sintab.h>
#include <3d/imatstd.h>
#include <3d/fix14.h>

/*
 * InitMatrixStdI is imatstdi.asm InitMatrixStdI: MatDst the rotation by
 * alpha about x, then gamma about z, then beta about y, in 2.14, each
 * product rounded as the assembly rounds it, its translation 0.
 */
void
InitMatrixStdI(TYPE_MAT *MatDst, S32 alpha, S32 beta, S32 gamma)
{
	S32 sa, ca, sb, cb, sg, cg, sgca, sgsa;

	gamma &= 4095;
	alpha &= 4095;
	beta &= 4095;
	sg = SinTab[gamma];
	sa = SinTab[alpha];
	cg = CosTab[gamma];
	ca = CosTab[alpha];
	sgca = sar14c((U32)sg * (U32)ca);
	sgsa = sar14h((U32)sg * (U32)sa);
	cb = CosTab[beta];
	sb = SinTab[beta];
	MatDst->I.M12 = -sg;
	MatDst->I.M22 = sar14c((U32)cg * (U32)ca);
	MatDst->I.M32 = sar14c((U32)cg * (U32)sa);
	MatDst->I.M11 = sar14c((U32)cb * (U32)cg);
	MatDst->I.M13 = sar14h((U32)cg * (U32)sb);
	MatDst->I.M21 = sar14h((U32)sgca*(U32)cb + (U32)sb*(U32)sa);
	MatDst->I.TX = 0;
	MatDst->I.M23 = sar14c((U32)sb*(U32)sgca - (U32)sa*(U32)cb);
	MatDst->I.TY = 0;
	MatDst->I.TZ = 0;
	MatDst->I.M33 = sar14c((U32)sb*(U32)sgsa + (U32)ca*(U32)cb);
	MatDst->I.M31 = sar14c((U32)sgsa*(U32)cb - (U32)ca*(U32)sb);
}
