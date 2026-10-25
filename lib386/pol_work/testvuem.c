#include <stdint.h>
#include <mmx.h>
#include <system/adeline.h>
#include <polygon/poly.h>
#include <polygon/testvue.h>

/* a point's Pt_XE and Pt_YE as the long the assembly loads */
static U32
xy(const Struc_Point *p)
{
	return (U16)p->Pt_XE | (U32)(U16)p->Pt_YE << 16;
}

/*
 * TestVuePolyM is testvuem.asm TestVuePolyM: TestVuePolyI's test by
 * MMX, its cross product above -1, as pcmpgtd finds it, leaving the MMX
 * registers as they are.
 */
S32
TestVuePolyM(Struc_Point *ptr)
{
	movdt(0, xy(&ptr[0]));
	movdt(1, xy(&ptr[1]));
	movq(3, 0);
	movdt(2, xy(&ptr[2]));
	punpcklwd(0, 1);
	punpcklwd(3, 2);
	movq(2, 0);
	punpckhwd(0, 0);
	movq(1, 3);
	punpckhwd(3, 3);
	movq(4, 2);
	psrlq(2, 32);
	movq(5, 1);
	psrlq(1, 32);
	psllq(2, 16);
	psllq(1, 16);
	psubw(0, 2);
	punpckldq(4, 4);
	psubw(3, 1);
	punpckldq(5, 5);
	psubw(0, 2);
	psubw(3, 1);
	pmaddwd(0, 5);
	pmaddwd(3, 4);
	/*
	 * FIXED: LBA2.DOS and LBA2.EXE compare the cross product with 0, so
	 * that a flat triangle counts as hidden, where TestVuePolyI and
	 * TestVuePolyF count it as facing. The assembly and the C compare it
	 * with -1.
	 */
	pcmpeqd(2, 2);
	psubd(0, 3);
	movq(1, 0);
	psrlq(0, 32);
	paddd(0, 1);
	pcmpgtd(0, 2);
	psrld(0, 31);
	return (S32)movdf(0);
}
