#include <stddef.h>
#include <system/adeline.h>
#include <system/chooser.h>
#include <svga/vesa.h>
#include <svga/copybox.h>
#include <svga/copybov.h>

/* copybov.asm's CopyBoxVESA, set at its first call to the form Chooser picks */
Func_CopyBoxVESA	*CopyBoxVESA = CopyBoxVESAInit;

/*
 * CopyBoxVESAInit is copybov.asm CopyBoxVESAInit: CopyBoxVESA set
 * to its form for the CPU, then called: CopyBox's where the VESA mode is
 * linear, else those that write through the VESA window.
 */
void
CopyBoxVESAInit(void *dst, void *src, U32 *TabOffDst, T_BOX *box)
{
	if (VESAMode & VESAMODE_LINEAR) {
		Chooser_RtnI = (VOID_FUNC*)CopyBoxI;
		Chooser_RtnF = (VOID_FUNC*)CopyBoxF;
		Chooser_RtnM = (VOID_FUNC*)CopyBoxM;
	} else {
		Chooser_RtnI = (VOID_FUNC*)CopyBoxVESAI;
		Chooser_RtnF = (VOID_FUNC*)CopyBoxVESAF;
		Chooser_RtnM = (VOID_FUNC*)CopyBoxVESAM;
	}
	CopyBoxVESA = (Func_CopyBoxVESA*)Chooser();
	CopyBoxVESA(dst, src, TabOffDst, box);
}
