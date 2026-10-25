#include <stdint.h>
#include <x87.h>
#include <system/adeline.h>
#include <3d/datamat.h>
#include <3d/mulmat.h>

/*
 * MulMatrixF is mulmatf.asm MulMatrixF: MatDst = MatSrc2 * MatSrc1 in
 * floats on the 387, its translation 0.
 */
void
MulMatrixF(S32 *MatDst, S32 *MatSrc1, S32 *MatSrc2)
{
	TYPE_MAT *d, *b, *a;

	d = (TYPE_MAT*)MatDst;
	b = (TYPE_MAT*)MatSrc1;
	a = (TYPE_MAT*)MatSrc2;
	fld32(&a->F.M11);
	fmul32(&b->F.M11);
	fld32(&a->F.M11);
	fmul32(&b->F.M12);
	fld32(&a->F.M11);
	fmul32(&b->F.M13);
	fld32(&a->F.M12);
	fmul32(&b->F.M21);
	fld32(&a->F.M12);
	fmul32(&b->F.M22);
	fld32(&a->F.M12);
	fmul32(&b->F.M23);
	fxch(2);
	faddp(5);
	faddp(3);
	faddp(1);
	fld32(&a->F.M13);
	fmul32(&b->F.M31);
	fld32(&a->F.M13);
	fmul32(&b->F.M32);
	fld32(&a->F.M13);
	fmul32(&b->F.M33);
	fxch(2);
	faddp(5);
	faddp(3);
	faddp(1);
	fxch(2);
	fstp32(&d->F.M11);
	fstp32(&d->F.M12);
	fstp32(&d->F.M13);

	fld32(&a->F.M21);
	fmul32(&b->F.M11);
	fld32(&a->F.M21);
	fmul32(&b->F.M12);
	fld32(&a->F.M21);
	fmul32(&b->F.M13);
	fld32(&a->F.M22);
	fmul32(&b->F.M21);
	fld32(&a->F.M22);
	fmul32(&b->F.M22);
	fld32(&a->F.M22);
	fmul32(&b->F.M23);
	fxch(2);
	faddp(5);
	faddp(3);
	faddp(1);
	fld32(&a->F.M23);
	fmul32(&b->F.M31);
	fld32(&a->F.M23);
	fmul32(&b->F.M32);
	fld32(&a->F.M23);
	fmul32(&b->F.M33);
	fxch(2);
	faddp(5);
	faddp(3);
	faddp(1);
	fxch(2);
	fstp32(&d->F.M21);
	fstp32(&d->F.M22);
	fstp32(&d->F.M23);

	fld32(&a->F.M31);
	fmul32(&b->F.M11);
	fld32(&a->F.M31);
	fmul32(&b->F.M12);
	fld32(&a->F.M31);
	fmul32(&b->F.M13);
	fld32(&a->F.M32);
	fmul32(&b->F.M21);
	fld32(&a->F.M32);
	fmul32(&b->F.M22);
	fld32(&a->F.M32);
	fmul32(&b->F.M23);
	fxch(2);
	faddp(5);
	faddp(3);
	faddp(1);
	fld32(&a->F.M33);
	fmul32(&b->F.M31);
	fld32(&a->F.M33);
	fmul32(&b->F.M32);
	fld32(&a->F.M33);
	fmul32(&b->F.M33);
	fxch(2);
	faddp(5);
	faddp(3);
	faddp(1);
	fxch(2);
	fstp32(&d->F.M31);
	fstp32(&d->F.M32);
	fstp32(&d->F.M33);
	d->I.TX = 0;
	d->I.TY = 0;
	d->I.TZ = 0;
}
