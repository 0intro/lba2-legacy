#include <stdint.h>
#include <mmx.h>
#include <system/adeline.h>
#include <3d/sintab.h>
#include <3d/mulmat.h>
#include <3d/imat3ds.h>

/*
 * InitMatrix3DSM is imat3dsm.asm InitMatrix3DSM: in the MMX layout, the
 * rotation by gamma in MatDst and by alpha in MatrixLib1, their product
 * by MulMatrixM in MatDst, then the rotation by beta in MatrixLib1, and
 * MatDst multiplied by it.
 */
void
InitMatrix3DSM(TYPE_MAT *MatDst, S32 alpha, S32 beta, S32 gamma)
{
	TYPE_MAT *a;
	S16 c, s;

	alpha &= 4095;
	gamma &= 4095;
	c = CosTab[gamma];
	MatDst->M.M11 = c;
	MatDst->M.M13 = 0;
	MatDst->M.M14 = 0;
	MatDst->M.M22 = c;
	MatDst->M.M23 = 0;
	MatDst->M.M24 = 0;
	s = SinTab[gamma];
	MatDst->M.M21 = s;
	MatDst->M.M31 = 0;
	MatDst->M.M32 = 0;
	MatDst->M.M33 = 16384;
	MatDst->M.M34 = 0;
	MatDst->M.M12 = (S16)-s;
	a = &MatrixLib1;
	c = CosTab[alpha];
	a->M.M11 = 16384;
	a->M.M12 = 0;
	a->M.M22 = c;
	a->M.M21 = 0;
	a->M.M33 = c;
	a->M.M34 = 0;
	s = SinTab[alpha];
	a->M.M13 = 0;
	a->M.M14 = 0;
	a->M.M31 = 0;
	beta &= 4095;
	a->M.M32 = s;
	a->M.M23 = (S16)-s;
	a->M.M24 = 0;
	MulMatrixM((S32*)MatDst, (S32*)a, (S32*)MatDst);
	c = CosTab[beta];
	a->M.M11 = c;
	a->M.M12 = 0;
	a->M.M33 = c;
	a->M.M34 = 0;
	/*
	 * FIXED: LBA2.DOS and LBA2.EXE read beta's sine at SinTab plus
	 * 1<<30, its index register just set to 16384<<16, and fault, then
	 * multiply MatDst by itself where MatrixLib1 was meant. The
	 * assembly and the C read SinTab[beta], and multiply by MatrixLib1.
	 */
	s = SinTab[beta];
	a->M.M21 = 0;
	a->M.M22 = 16384;
	a->M.M13 = s;
	a->M.M14 = 0;
	a->M.M23 = 0;
	a->M.M24 = 0;
	a->M.M31 = (S16)-s;
	a->M.M32 = 0;
	pxor(0, 0);
	movqst((U8*)MatDst + 24, 0);
	movqst((U8*)MatDst + 32, 0);
	movqst((U8*)MatDst + 40, 0);
	MulMatrixM((S32*)MatDst, (S32*)a, (S32*)MatDst);
}
