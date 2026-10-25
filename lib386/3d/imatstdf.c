#include <stdint.h>
#include <x87.h>
#include <system/adeline.h>
#include <3d/sintabf.h>
#include <3d/imatstd.h>

/*
 * InitMatrixStdF is imatstdf.asm InitMatrixStdF: MatDst the rotation by
 * alpha about x, then gamma about z, then beta about y, in floats on
 * the 387, its translation 0.
 */
void
InitMatrixStdF(TYPE_MAT *MatDst, S32 alpha, S32 beta, S32 gamma)
{
	float *sa, *ca, *sb, *cb, *sg, *cg;

	sg = &SinTabF[gamma & 4095];
	cg = &CosTabF[gamma & 4095];
	sb = &SinTabF[beta & 4095];
	cb = &CosTabF[beta & 4095];
	sa = &SinTabF[alpha & 4095];
	ca = &CosTabF[alpha & 4095];
	fld32(cg);
	fmul32(cb);
	fld32(sg);
	fchs();
	fld32(cg);
	fmul32(sb);
	fxch(2);
	fstp32(&MatDst->F.M11);
	fstp32(&MatDst->F.M12);
	fld32(sb);
	fmul32(sa);
	fld32(sg);
	fmul32(ca);
	fld32(cg);
	fmul32(ca);
	fxch(3);
	fstp32(&MatDst->F.M13);
	fmul32(cb);
	fld32(sb);
	fmul32(sg);
	fxch(3);
	fstp32(&MatDst->F.M22);
	faddp(1);
	fxch(1);
	fmul32(ca);
	fld32(cb);
	fmul32(sa);
	fxch(2);
	fstp32(&MatDst->F.M21);
	fsubrp(1);
	fld32(sa);
	fmul32(sg);
	fld32(ca);
	fmul32(sb);
	fld32(ca);
	fmul32(cb);
	fxch(2);
	fldst(0);
	fmul32(cb);
	fxch(4);
	fstp32(&MatDst->F.M23);
	fmul32(sb);
	fld32(sa);
	fmul32(cg);
	fxch(4);
	fsubrp(2);
	faddp(2);
	fxch(2);
	fstp32(&MatDst->F.M32);
	fstp32(&MatDst->F.M33);
	fstp32(&MatDst->F.M31);
	MatDst->I.TX = 0;
	MatDst->I.TY = 0;
	MatDst->I.TZ = 0;
}
