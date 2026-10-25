#include <stdint.h>
#include <mmx.h>
#include <system/adeline.h>
#include <3d/copymat.h>

/* CopyMatrixM is copymatm.asm CopyMatrixM: MatSrc's rotation in words, 24 bytes, into MatDst on MMX */
void
CopyMatrixM(TYPE_MAT *MatDst, TYPE_MAT *MatSrc)
{
	U8 *d, *s;

	d = (U8*)MatDst;
	s = (U8*)MatSrc;
	movqld(0, s);
	movqld(1, s+8);
	movqld(2, s+16);
	movqst(d, 0);
	movqst(d+8, 1);
	movqst(d+16, 2);
}
