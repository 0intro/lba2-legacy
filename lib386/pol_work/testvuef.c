#include <stdint.h>
#include <string.h>
#include <x87.h>
#include <system/adeline.h>
#include <polygon/poly.h>
#include <polygon/testvue.h>

/*
 * TestVuePolyF is testvuef.asm TestVuePolyF: TestVuePolyI's test on the
 * 387, (X1-X0)*(Y0-Y2)-(Y1-Y0)*(X0-X2) rounded to a float, whose sign
 * bit clear says the triangle faces the screen.
 */
S32
TestVuePolyF(Struc_Point *ptr)
{
	float f;
	U32 bits;

	fild16(&ptr[0].Pt_XE);
	fild16(&ptr[0].Pt_YE);
	fild16(&ptr[1].Pt_XE);
	fild16(&ptr[2].Pt_YE);
	fild16(&ptr[1].Pt_YE);
	fild16(&ptr[2].Pt_XE);
	fldst(5);
	fsubp(4);
	fldst(4);
	fsubrp(3);
	fsubp(5);
	fsubrp(3);
	fmulp(1);
	fxch(1);
	fmulp(2);
	fsubrp(1);
	fstp32(&f);
	memcpy(&bits, &f, sizeof bits);
	return (S32)bits >= 0;
}
