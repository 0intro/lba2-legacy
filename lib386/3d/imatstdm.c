#include <stdint.h>
#include <mmx.h>
#include <system/adeline.h>
#include <3d/sintab.h>
#include <3d/mulmat.h>
#include <3d/imatstd.h>

/*
 * InitMatrixStdM is imatstdm.asm InitMatrixStdM: MatDst the rotation by
 * alpha about x, then gamma about z, then beta about y, in the MMX
 * layout: the rotation by alpha in MatDst, by gamma in MatrixLib1, their
 * product by MulMatrixM in MatDst, then by beta the same way. Before the
 * second product the assembly clears bytes 24 to 39 of MatrixLib1 and 40
 * to 47 of MatDst.
 */
void
InitMatrixStdM(TYPE_MAT *MatDst, S32 alpha, S32 beta, S32 gamma)
{
	TYPE_MAT *g;
	S16 c, s;

	alpha &= 4095;
	gamma &= 4095;
	beta &= 4095;
	c = CosTab[alpha];
	MatDst->M.M22 = c;
	MatDst->M.M21 = 0;
	MatDst->M.M11 = 16384;
	MatDst->M.M12 = 0;
	MatDst->M.M31 = 0;
	MatDst->M.M13 = 0;
	MatDst->M.M14 = 0;
	MatDst->M.M33 = c;
	MatDst->M.M34 = 0;
	s = SinTab[alpha];
	MatDst->M.M32 = s;
	MatDst->M.M23 = (S16)-s;
	MatDst->M.M24 = 0;
	g = &MatrixLib1;
	c = CosTab[gamma];
	g->M.M13 = 0;
	g->M.M14 = 0;
	g->M.M11 = c;
	g->M.M23 = 0;
	g->M.M24 = 0;
	g->M.M22 = c;
	g->M.M31 = 0;
	g->M.M32 = 0;
	s = SinTab[gamma];
	g->M.M21 = s;
	g->M.M33 = 16384;
	g->M.M34 = 0;
	g->M.M12 = (S16)-s;
	MulMatrixM((S32*)MatDst, (S32*)g, (S32*)MatDst);
	c = CosTab[beta];
	g->M.M11 = c;
	g->M.M12 = 0;
	g->M.M33 = c;
	g->M.M34 = 0;
	s = SinTab[beta];
	g->M.M21 = 0;
	g->M.M22 = 16384;
	g->M.M13 = s;
	g->M.M14 = 0;
	g->M.M23 = 0;
	g->M.M24 = 0;
	g->M.M31 = (S16)-s;
	g->M.M32 = 0;
	pxor(0, 0);
	movqst((U8*)g + 24, 0);
	movqst((U8*)g + 32, 0);
	movqst((U8*)MatDst + 40, 0);
	MulMatrixM((S32*)MatDst, (S32*)g, (S32*)MatDst);
}
