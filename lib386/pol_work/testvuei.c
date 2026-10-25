#include <system/adeline.h>
#include <polygon/poly.h>
#include <polygon/testvue.h>

/*
 * TestVuePolyI is testvuei.asm TestVuePolyI: whether the triangle of
 * the first three points of ptr faces the screen, its cross product
 * (Y1-Y0)*(X2-X0)-(Y2-Y0)*(X1-X0) in 32 bits, which wrap, 0 or more.
 */
S32
TestVuePolyI(Struc_Point *ptr)
{
	U32 a, b;

	a = (U32)(ptr[1].Pt_YE - ptr[0].Pt_YE) * (U32)(ptr[2].Pt_XE - ptr[0].Pt_XE);
	b = (U32)(ptr[2].Pt_YE - ptr[0].Pt_YE) * (U32)(ptr[1].Pt_XE - ptr[0].Pt_XE);
	return (S32)(a - b) >= 0;
}
