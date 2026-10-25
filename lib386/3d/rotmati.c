#include <stdint.h>
#include <system/adeline.h>
#include <3d/sintab.h>
#include <3d/datamat.h>
#include <3d/rotmat.h>
#include <3d/fix14.h>

/* MatSrc's rotation into MatDst, its nine longs in order, as rep movsd copies them */
static void
copy9(TYPE_MAT *d, TYPE_MAT *s)
{
	d->I.M11 = s->I.M11;
	d->I.M12 = s->I.M12;
	d->I.M13 = s->I.M13;
	d->I.M21 = s->I.M21;
	d->I.M22 = s->I.M22;
	d->I.M23 = s->I.M23;
	d->I.M31 = s->I.M31;
	d->I.M32 = s->I.M32;
	d->I.M33 = s->I.M33;
}

/* *dp = sp c + sq s, then *dq = sq c - sp s, read anew, in 2.14 rounded by the bit shifted out */
static void
turn(S32 *dp, S32 *dq, S32 *sp, S32 *sq, S32 c, S32 s)
{
	*dp = sar14c((U32)*sp*(U32)c + (U32)*sq*(U32)s);
	*dq = sar14c((U32)*sq*(U32)c - (U32)*sp*(U32)s);
}

/* *dp = sp c - sq s, then *dq = sq c + sp s, read anew, in 2.14 rounded by the bit shifted out */
static void
turnback(S32 *dp, S32 *dq, S32 *sp, S32 *sq, S32 c, S32 s)
{
	*dp = sar14c((U32)*sp*(U32)c - (U32)*sq*(U32)s);
	*dq = sar14c((U32)*sq*(U32)c + (U32)*sp*(U32)s);
}

/*
 * RotateMatrixI is rotmati.asm RotateMatrixI: MatDst = MatSrc turned by
 * alpha about x, then gamma about z, then beta about y, each turn left
 * out at 0, through MatrixLib1 where a turn's source would be its
 * destination, MatDst's translation 0.
 */
void
RotateMatrixI(TYPE_MAT *MatDst, TYPE_MAT *MatSrc, S32 alpha, S32 beta, S32 gamma)
{
	TYPE_MAT *s, *d;
	S32 c, sn;
	int turned;

	MatDst->I.TX = 0;
	MatDst->I.TY = 0;
	MatDst->I.TZ = 0;
	if (((alpha | beta | gamma) & 4095) == 0) {
		copy9(MatDst, MatSrc);
		return;
	}
	s = MatSrc;
	d = MatDst;
	turned = 0;
	alpha &= 4095;
	if (alpha != 0) {
		c = CosTab[alpha];
		sn = SinTab[alpha];
		d->I.M11 = s->I.M11;
		d->I.M21 = s->I.M21;
		d->I.M31 = s->I.M31;
		turn(&d->I.M12, &d->I.M13, &s->I.M12, &s->I.M13, c, sn);
		turn(&d->I.M22, &d->I.M23, &s->I.M22, &s->I.M23, c, sn);
		turn(&d->I.M32, &d->I.M33, &s->I.M32, &s->I.M33, c, sn);
		s = d;
		d = &MatrixLib1;
	}
	gamma &= 4095;
	if (gamma != 0) {
		sn = SinTab[gamma];
		c = CosTab[gamma];
		d->I.M13 = s->I.M13;
		d->I.M23 = s->I.M23;
		d->I.M33 = s->I.M33;
		turn(&d->I.M11, &d->I.M12, &s->I.M11, &s->I.M12, c, sn);
		turn(&d->I.M21, &d->I.M22, &s->I.M21, &s->I.M22, c, sn);
		d->I.M31 = sar14c((U32)s->I.M31*(U32)c + (U32)s->I.M32*(U32)sn);
		/*
		 * FIXED: LBA2.DOS and LBA2.EXE add the bit the shift drops to
		 * another register, so that this M32, and beta's M33 below,
		 * is rounded down where the others are rounded. The assembly
		 * and the C round them too.
		 */
		d->I.M32 = sar14c((U32)s->I.M32*(U32)c - (U32)s->I.M31*(U32)sn);
		turned = 1;
	}
	beta &= 4095;
	if (beta == 0) {
		if (turned && d == &MatrixLib1)
			copy9(s, &MatrixLib1);
		return;
	}
	if (d == &MatrixLib1) {
		if (!turned)
			copy9(d, s);
		d = s;
		s = &MatrixLib1;
	} else if (turned) {
		copy9(&MatrixLib1, d);
		s = &MatrixLib1;
	}
	sn = SinTab[beta];
	c = CosTab[beta];
	d->I.M12 = s->I.M12;
	d->I.M22 = s->I.M22;
	d->I.M32 = s->I.M32;
	turnback(&d->I.M11, &d->I.M13, &s->I.M11, &s->I.M13, c, sn);
	turnback(&d->I.M21, &d->I.M23, &s->I.M21, &s->I.M23, c, sn);
	d->I.M31 = sar14c((U32)s->I.M31*(U32)c - (U32)s->I.M33*(U32)sn);
	d->I.M33 = sar14c((U32)s->I.M33*(U32)c + (U32)s->I.M31*(U32)sn);
}
