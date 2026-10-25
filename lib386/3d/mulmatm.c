#include <stdint.h>
#include <x87.h>
#include <mmx.h>
#include <system/adeline.h>
#include <3d/datamat.h>
#include <3d/mulmat.h>

extern S32	MMX_DEMI[2];

/*
 * MulMatrixM is mulmatm.asm MulMatrixM: MatDst = MatSrc2 * MatSrc1 in the
 * matrices' words, on MMX, its translation and the longs after it 0. sp
 * is the 24 bytes the assembly takes on its stack.
 */
void
MulMatrixM(S32 *MatDst, S32 *MatSrc1, S32 *MatSrc2)
{
	U8 *d, *b, *s;
	U8 sp[24];

	d = (U8*)MatDst;
	b = (U8*)MatSrc1;
	s = (U8*)MatSrc2;
	movqld(5, b);
	pxor(0, 0);
	movqld(6, b+8);
	movq(7, 5);
	movqld(4, b+16);
	movq(3, 6);
	punpcklwd(5, 6);
	movq(2, 4);
	punpcklwd(4, 0);
	movq(6, 5);
	movqld(0, s);
	punpckhwd(7, 3);
	movq(1, 0);
	psrlq(2, 32);
	punpckldq(7, 2);
	movq(2, 0);
	punpckldq(5, 4);
	pmaddwd(2, 7);
	punpckhdq(6, 4);
	pmaddwd(0, 5);
	movqst(sp, 5);
	pmaddwd(1, 6);
	movqst(sp+8, 6);
	movq(4, 2);
	movqst(sp+16, 7);
	movq(3, 0);
	movqld(5, s+8);
	punpckldq(0, 1);
	movq(7, 5);
	punpckhdq(3, 1);
	paddd(3, 0);
	psllq(4, 32);
	padddm(3, MMX_DEMI);
	paddd(4, 2);
	padddm(4, MMX_DEMI);
	psrad(3, 14);
	pmaddwdm(5, sp);
	psrlq(4, 32);
	movq(6, 7);
	psrad(4, 14);
	pmaddwdm(7, sp+16);
	packssdw(3, 4);
	pmaddwdm(6, sp+8);
	movq(0, 5);
	movqst(d, 3);
	punpckldq(5, 6);
	movqld(2, s+16);
	movq(1, 7);
	movq(4, 2);
	punpckhdq(0, 6);
	pmaddwdm(2, sp);
	movq(3, 4);
	pmaddwdm(4, sp+16);
	paddd(0, 5);
	psllq(1, 32);
	movq(6, 2);
	padddm(0, MMX_DEMI);
	paddd(1, 7);
	padddm(1, MMX_DEMI);
	psrad(0, 14);
	pmaddwdm(3, sp+8);
	psrlq(1, 32);
	psrad(1, 14);
	movq(7, 4);
	packssdw(0, 1);
	pxor(1, 1);
	movqst(d+8, 0);
	punpckldq(2, 3);
	movqst(d+24, 1);
	punpckhdq(6, 3);
	psllq(7, 32);
	paddd(6, 2);
	padddm(6, MMX_DEMI);
	paddd(7, 4);
	padddm(7, MMX_DEMI);
	psrad(6, 14);
	psrlq(7, 32);
	movqst(d+32, 1);
	psrad(7, 14);
	movqst(d+40, 1);
	packssdw(6, 7);
	movqst(d+16, 6);
}
