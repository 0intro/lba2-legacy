#include <stddef.h>
#include <system/adeline.h>
#include <system/chooser.h>
#include <svga/clrbox.h>

/* clrbox.asm's ClearColor: the colour ClearBox fills with, in its 8 bytes */
U32	ClearColor[2];

static Func_ClearBox	ClearBoxInit;

/* clrbox.asm's ClearBox, set at its first call to the form Chooser picks */
Func_ClearBox	*ClearBox = ClearBoxInit;

/* ClearBoxInit is clrbox.asm ClearBoxInit: ClearBox set to its form for the CPU, then called */
static void
ClearBoxInit(void *dst, U32 *TabOffDst, T_BOX *box)
{
	Chooser_RtnI = (VOID_FUNC*)ClearBoxI;
	Chooser_RtnF = (VOID_FUNC*)ClearBoxF;
	Chooser_RtnM = (VOID_FUNC*)ClearBoxM;
	ClearBox = (Func_ClearBox*)Chooser();
	ClearBox(dst, TabOffDst, box);
}

/* SetClearColor is clrbox.asm SetClearColor: ClearColor color's low byte, 8 times */
void
SetClearColor(U32 color)
{
	U32 c;

	c = color & 0xff;
	c |= c << 8;
	c |= c << 16;
	ClearColor[0] = c;
	ClearColor[1] = c;
}
