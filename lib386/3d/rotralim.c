#include <stdint.h>
#include <mmx.h>
#include <system/adeline.h>
#include <3d/datamat.h>
#include <3d/rotralis.h>

extern S32	MMX_DEMI[2];

/*
 * RotTransListM is rotralim.asm RotTransListM: Dst the NbPoints points
 * of Src turned by Mat's rotation in words on MMX, MMX_DEMI rounding,
 * and moved by its translation in words, a point odd in count first,
 * then two at a time. Each point's Grp takes a word of the products'
 * pack plus the word after the translation's. s and d are the lists'
 * places the assembly counts from by c, in bytes.
 */
void
RotTransListM(TYPE_MAT *Mat, TYPE_VT16 *Dst, TYPE_VT16 *Src, S32 NbPoints)
{
	U8 *m, *s, *d;
	S32 c;

	/*
	 * FIXED: LBA2.DOS and LBA2.EXE return for a count of 0 alone, and
	 * from one below 0 run through memory. The assembly and the C return
	 * for it too.
	 */
	if (NbPoints <= 0)
		return;
	m = (U8*)Mat;
	c = (S32)((U32)NbPoints * 8);
	d = (U8*)Dst + c - 8;
	s = (U8*)Src + c;
	c = -c;
	if (c & 8) {
		movqld(5, s+c);
		movq(6, 5);
		c += 8;
		pmaddwdm(5, m);
		movq(7, 6);
		pmaddwdm(6, m+8);
		pmaddwdm(7, m+16);
		movq(0, 5);
		punpckldq(5, 6);
		movq(1, 7);
		punpckhdq(0, 6);
		paddd(5, 0);
		psrlq(1, 32);
		padddm(5, MMX_DEMI);
		paddd(1, 7);
		padddm(1, MMX_DEMI);
		psrad(5, 14);
		psrad(1, 14);
		packssdw(5, 1);
		paddwm(5, m+24);
		movqst(d+c, 5);
		if (c == 0)
			return;
	}
	movqld(0, s+c);
	movqld(5, s+c+8);
	movq(2, 0);
	movq(1, 2);
	pmaddwdm(0, m);
	movq(6, 5);
	pmaddwdm(1, m+8);
	movq(7, 5);
	goto enter;
next:
	movqld(0, s+c);
	packssdw(3, 4);
	movqld(6, s+c+8);
	psrlq(1, 32);
	paddwm(3, m+24);
	paddd(1, 7);
	padddm(5, MMX_DEMI);
	movq(2, 0);
	padddm(1, MMX_DEMI);
	psrad(5, 14);
	movqst(d+c-8, 3);
	psrad(1, 14);
	pmaddwdm(0, m);
	packssdw(5, 1);
	paddwm(5, m+24);
	movq(1, 2);
	pmaddwdm(1, m+8);
	movq(7, 6);
	movqst(d+c, 5);
	movq(5, 6);
enter:
	pmaddwdm(2, m+16);
	movq(3, 0);
	pmaddwdm(5, m);
	punpckldq(0, 1);
	pmaddwdm(6, m+8);
	punpckhdq(3, 1);
	pmaddwdm(7, m+16);
	paddd(3, 0);
	movq(0, 5);
	c += 16;
	movq(4, 2);
	punpckldq(5, 6);
	psrlq(4, 32);
	movq(1, 7);
	paddd(4, 2);
	punpckhdq(0, 6);
	padddm(3, MMX_DEMI);
	paddd(5, 0);
	padddm(4, MMX_DEMI);
	psrad(3, 14);
	psrad(4, 14);
	if (c != 0)
		goto next;
	psrlq(1, 32);
	padddm(5, MMX_DEMI);
	paddd(1, 7);
	padddm(1, MMX_DEMI);
	packssdw(3, 4);
	paddwm(3, m+24);
	psrad(1, 14);
	movqst(d+c-8, 3);
	psrad(5, 14);
	packssdw(5, 1);
	paddwm(5, m+24);
	movqst(d+c, 5);
}
