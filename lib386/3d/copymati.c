#include <system/adeline.h>
#include <3d/copymat.h>

/*
 * CopyMatrixI is copymati.asm CopyMatrixI: MatSrc's nine longs of
 * rotation into MatDst, a row read then written at a time.
 */
void
CopyMatrixI(TYPE_MAT *MatDst, TYPE_MAT *MatSrc)
{
	S32 a, b, c;

	a = MatSrc->I.M11;
	b = MatSrc->I.M12;
	c = MatSrc->I.M13;
	MatDst->I.M11 = a;
	MatDst->I.M12 = b;
	MatDst->I.M13 = c;
	a = MatSrc->I.M21;
	b = MatSrc->I.M22;
	c = MatSrc->I.M23;
	MatDst->I.M21 = a;
	MatDst->I.M22 = b;
	MatDst->I.M23 = c;
	a = MatSrc->I.M31;
	b = MatSrc->I.M32;
	c = MatSrc->I.M33;
	MatDst->I.M31 = a;
	MatDst->I.M32 = b;
	MatDst->I.M33 = c;
}
