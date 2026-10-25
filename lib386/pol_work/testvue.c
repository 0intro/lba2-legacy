#include <stddef.h>
#include <system/adeline.h>
#include <system/chooser.h>
#include <polygon/poly.h>
#include <polygon/testvue.h>

Func_TestVuePoly	TestVuePolyF, TestVuePolyM;
static Func_TestVuePoly	Init_TestVuePoly;

/* testvue.asm's TestVuePoly, set at its first call to the form Chooser picks */
Func_TestVuePoly	*TestVuePoly = Init_TestVuePoly;

/* Init_TestVuePoly is testvue.asm Init_TestVuePoly: TestVuePoly set to its form for the CPU, then called */
static S32
Init_TestVuePoly(Struc_Point *ptr)
{
	Chooser_RtnI = (VOID_FUNC*)TestVuePolyI;
	Chooser_RtnF = (VOID_FUNC*)TestVuePolyF;
	Chooser_RtnM = (VOID_FUNC*)TestVuePolyM;
	TestVuePoly = (Func_TestVuePoly*)Chooser();
	return TestVuePoly(ptr);
}
