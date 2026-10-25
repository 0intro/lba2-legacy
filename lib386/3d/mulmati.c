#include <stdint.h>
#include <system/adeline.h>
#include <3d/datamat.h>
#include <3d/mulmat.h>
#include <3d/fix14.h>

/* a row times a column, in 32 bits, rounded as MulMatrixI rounds */
static S32
dot(S32 a1, S32 a2, S32 a3, S32 b1, S32 b2, S32 b3)
{
	return sar14c((U32)a1*(U32)b1 + (U32)a2*(U32)b2 + (U32)a3*(U32)b3);
}

/*
 * MulMatrixI is mulmati.asm MulMatrixI: MatDst = MatSrc2 * MatSrc1, its
 * translation 0, each row written once read, as the assembly does.
 */
void
MulMatrixI(S32 *MatDst, S32 *MatSrc1, S32 *MatSrc2)
{
	TYPE_MAT *d, *b, *a;
	S32 x, y, z;

	d = (TYPE_MAT*)MatDst;
	b = (TYPE_MAT*)MatSrc1;
	a = (TYPE_MAT*)MatSrc2;
	x = dot(a->I.M11, a->I.M12, a->I.M13, b->I.M11, b->I.M21, b->I.M31);
	y = dot(a->I.M11, a->I.M12, a->I.M13, b->I.M12, b->I.M22, b->I.M32);
	z = dot(a->I.M11, a->I.M12, a->I.M13, b->I.M13, b->I.M23, b->I.M33);
	d->I.M11 = x;
	d->I.M12 = y;
	d->I.M13 = z;
	x = dot(a->I.M21, a->I.M22, a->I.M23, b->I.M11, b->I.M21, b->I.M31);
	y = dot(a->I.M21, a->I.M22, a->I.M23, b->I.M12, b->I.M22, b->I.M32);
	z = dot(a->I.M21, a->I.M22, a->I.M23, b->I.M13, b->I.M23, b->I.M33);
	d->I.M21 = x;
	d->I.M22 = y;
	d->I.M23 = z;
	x = dot(a->I.M31, a->I.M32, a->I.M33, b->I.M11, b->I.M21, b->I.M31);
	y = dot(a->I.M31, a->I.M32, a->I.M33, b->I.M12, b->I.M22, b->I.M32);
	z = dot(a->I.M31, a->I.M32, a->I.M33, b->I.M13, b->I.M23, b->I.M33);
	d->I.M31 = x;
	d->I.M32 = y;
	d->I.M33 = z;
	d->I.TX = 0;
	d->I.TY = 0;
	d->I.TZ = 0;
}
