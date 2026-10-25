#include <stdint.h>
#include <x87.h>
#include <system/adeline.h>
#include <3d/datamat.h>
#include <3d/rotralis.h>

/* point k's sums on the 387 into Dst[k] as words */
static void
store(TYPE_VT16 *Dst, S32 k)
{
	faddp(3);
	fistp16(&Dst[k].X);
	faddp(2);
	fistp16(&Dst[k].Y);
	fistp16(&Dst[k].Z);
}

/*
 * RotTransListF is rotralif.asm RotTransListF: Dst the NbPoints points
 * of Src turned and moved by Mat in floats on the 387, a point's sums
 * stored as the next one's start, each point's Grp left as it is.
 */
void
RotTransListF(TYPE_MAT *Mat, TYPE_VT16 *Dst, TYPE_VT16 *Src, S32 NbPoints)
{
	S32 k;

	/*
	 * FIXED: LBA2.DOS and LBA2.EXE test the count after each point, so
	 * that from 0 or less they run through memory. The assembly and the
	 * C return at once for it.
	 */
	for (k = 0; k < NbPoints; k++) {
		if (k > 0)
			store(Dst, k-1);
		fild16(&Src[k].X);
		fild16(&Src[k].Y);
		fild16(&Src[k].Z);
		fldst(2);
		fmul32(&Mat->F.M11);
		fldst(2);
		fmul32(&Mat->F.M12);
		fxch(1);
		fadd32(&Mat->F.TX);
		fxch(1);
		fldst(2);
		fmul32(&Mat->F.M13);
		fldst(5);
		fmul32(&Mat->F.M21);
		fldst(5);
		fmul32(&Mat->F.M22);
		fxch(1);
		fadd32(&Mat->F.TY);
		fxch(3);
		faddp(4);
		fxch(6);
		fmul32(&Mat->F.M31);
		fxch(6);
		fldst(4);
		fmul32(&Mat->F.M23);
		fxch(1);
		faddp(3);
		fxch(5);
		fmul32(&Mat->F.M32);
		fxch(6);
		fadd32(&Mat->F.TZ);
		fxch(1);
		faddp(3);
		fxch(3);
		fmul32(&Mat->F.M33);
		fxch(3);
		faddp(5);
	}
	if (NbPoints > 0)
		store(Dst, NbPoints-1);
}
