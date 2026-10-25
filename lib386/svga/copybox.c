#include <stddef.h>
#include <system/adeline.h>
#include <system/chooser.h>
#include <svga/copybox.h>

static Func_CopyBox	CopyBoxInit;

/* copybox.asm's CopyBox, set at its first call to the form Chooser picks */
Func_CopyBox	*CopyBox = CopyBoxInit;

/* CopyBoxInit is copybox.asm CopyBoxInit: CopyBox set to its form for the CPU, then called */
static void
CopyBoxInit(void *dst, void *src, U32 *TabOffDst, T_BOX *box)
{
	Chooser_RtnI = (VOID_FUNC*)CopyBoxI;
	Chooser_RtnF = (VOID_FUNC*)CopyBoxF;
	Chooser_RtnM = (VOID_FUNC*)CopyBoxM;
	CopyBox = (Func_CopyBox*)Chooser();
	CopyBox(dst, src, TabOffDst, box);
}
