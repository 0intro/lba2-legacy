#include <stdint.h>
#include <x87.h>
#include <system/adeline.h>
#include <3d/sintabf.h>
#include <3d/imat3ds.h>

/*
 * InitMatrix3DSF is imat3dsf.asm InitMatrix3DSF: MatDst the rotation of
 * 3D Studio's camera, by gamma about z, then alpha about x, then beta
 * about y, in floats on the 387, its translation 0. The assembly first
 * loads six floats it leaves on the 387's stack.
 */
void
InitMatrix3DSF(TYPE_MAT *MatDst, S32 alpha, S32 beta, S32 gamma)
{
	float *sa, *ca, *sb, *cb, *sg, *cg;

	fld32(&MatDst->F.M11);
	fld32(&MatDst->F.M12);
	fld32(&MatDst->F.M13);
	/*
	 * FIXED: the assembly loads the next three, M11, M21 and M31, from
	 * the matrix at ESI, which its convention leaves unset, and faults
	 * where ESI points nowhere. The C loads them from MatDst.
	 */
	fld32(&MatDst->F.M11);
	fld32(&MatDst->F.M21);
	fld32(&MatDst->F.M31);
	sa = &SinTabF[alpha & 4095];
	ca = &CosTabF[alpha & 4095];
	sb = &SinTabF[beta & 4095];
	cb = &CosTabF[beta & 4095];
	sg = &SinTabF[gamma & 4095];
	cg = &CosTabF[gamma & 4095];
	fld32(cg);
	fmul32(cb);
	fld32(sa);
	fmul32(sg);
	fmul32(sb);
	fsubp(1);
	fstp32(&MatDst->F.M11);
	fld32(ca);
	fmul32(sg);
	fchs();
	fstp32(&MatDst->F.M12);
	fld32(sa);
	fmul32(sg);
	fmul32(cb);
	fld32(cg);
	fmul32(sb);
	faddp(1);
	fstp32(&MatDst->F.M13);
	fld32(sg);
	fmul32(cb);
	fld32(sa);
	fmul32(cg);
	fmul32(sb);
	faddp(1);
	fstp32(&MatDst->F.M21);
	fld32(ca);
	fmul32(cg);
	fstp32(&MatDst->F.M22);
	fld32(sg);
	fmul32(sb);
	fld32(sa);
	fmul32(cg);
	fmul32(cb);
	fsubp(1);
	fstp32(&MatDst->F.M23);
	fld32(ca);
	fmul32(sb);
	fchs();
	fstp32(&MatDst->F.M31);
	fld32(sa);
	fstp32(&MatDst->F.M32);
	fld32(ca);
	fmul32(cb);
	fstp32(&MatDst->F.M33);
	MatDst->I.TX = 0;
	MatDst->I.TY = 0;
	MatDst->I.TZ = 0;
}
