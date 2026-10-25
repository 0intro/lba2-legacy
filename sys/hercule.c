#include <system/adeline.h>
#include "hercule.h"

/*
 * sources/hercul_a.asm's routines, which wrote the text of a Hercules
 * card, the second screen the 1997 game was debugged on. The port has
 * none: TestHercule finds none, as the BIOS said where there was none,
 * and the routines write nowhere.
 */

/* TestHercule is hercul_a.asm TestHercule: no monochrome display. */
S32
TestHercule(void)
{
	ModeHercule = 0;
	return 0;
}

void
HCls(void)
{
}

void
HPrintCar(S32 x, S32 y, char car)
{
	(void)x;
	(void)y;
	(void)car;
}

void
HPrintCarC(S32 x, S32 y, U8 attr, char car)
{
	(void)x;
	(void)y;
	(void)attr;
	(void)car;
}

void
HString(S32 x, S32 y, char *string)
{
	(void)x;
	(void)y;
	(void)string;
}

void
HStringC(S32 x, S32 y, U8 attr, char *string)
{
	(void)x;
	(void)y;
	(void)attr;
	(void)string;
}

void
HScrollUp(void)
{
}

void
HScrollDown(void)
{
}

void
HLineH(S32 y, S32 x0, S32 x1, char car)
{
	(void)y;
	(void)x0;
	(void)x1;
	(void)car;
}

void
HLineV(S32 x, S32 y0, S32 y1, char car)
{
	(void)x;
	(void)y0;
	(void)y1;
	(void)car;
}

void
HColor(S32 y, S32 x0, S32 x1, U8 attr)
{
	(void)y;
	(void)x0;
	(void)x1;
	(void)attr;
}

void
HColorBox(S32 x0, S32 y0, S32 x1, S32 y1, U8 attr)
{
	(void)x0;
	(void)y0;
	(void)x1;
	(void)y1;
	(void)attr;
}

void
HClsBox(S32 x0, S32 y0, S32 x1, S32 y1, U8 attr)
{
	(void)x0;
	(void)y0;
	(void)x1;
	(void)y1;
	(void)attr;
}
