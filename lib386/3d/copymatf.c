#include <stdint.h>
#include <x87.h>
#include <system/adeline.h>
#include <3d/copymat.h>

/*
 * CopyMatrixF is copymatf.asm CopyMatrixF: MatSrc's 48 bytes into
 * MatDst as six doubles through the 387, which quiets a signaling NaN.
 */
void
CopyMatrixF(TYPE_MAT *MatDst, TYPE_MAT *MatSrc)
{
	U8 *d, *s;

	d = (U8*)MatDst;
	s = (U8*)MatSrc;
	fld64((double*)s);
	fld64((double*)(s+8));
	fld64((double*)(s+16));
	fld64((double*)(s+24));
	fld64((double*)(s+32));
	fld64((double*)(s+40));
	fxch(5);
	fstp64((double*)d);
	fstp64((double*)(d+32));
	fstp64((double*)(d+24));
	fstp64((double*)(d+16));
	fstp64((double*)(d+8));
	fstp64((double*)(d+40));
}
