#include <stdint.h>
#include <x87.h>
#include <system/adeline.h>
#include <3d/copymat.h>

/*
 * CopyMatrixF is copymatf.asm CopyMatrixF: MatSrc's 48 bytes into
 * MatDst as six 64-bit integers through the 387.
 */
void
CopyMatrixF(TYPE_MAT *MatDst, TYPE_MAT *MatSrc)
{
	U8 *d, *s;

	d = (U8*)MatDst;
	s = (U8*)MatSrc;
	/*
	 * FIXED: LBA2.DOS and LBA2.EXE copy 8 bytes at a time through fld
	 * and fstp of doubles, where a load quiets a signaling NaN, so that
	 * 8 bytes that read as one come out changed. The assembly and the C
	 * copy them through fild and fistp of 64-bit integers, which keep
	 * every bit.
	 */
	fild64((const int64_t*)s);
	fild64((const int64_t*)(s+8));
	fild64((const int64_t*)(s+16));
	fild64((const int64_t*)(s+24));
	fild64((const int64_t*)(s+32));
	fild64((const int64_t*)(s+40));
	fxch(5);
	fistp64((int64_t*)d);
	fistp64((int64_t*)(d+32));
	fistp64((int64_t*)(d+24));
	fistp64((int64_t*)(d+16));
	fistp64((int64_t*)(d+8));
	fistp64((int64_t*)(d+40));
}
