#include <stddef.h>
#include <system/adeline.h>
#include <system/chooser.h>
#include <svga/vesa.h>
#include <svga/clrbox.h>
#include <svga/cleabov.h>

/* cleabov.asm's ClearBoxVESA, set at its first call to the form Chooser picks */
Func_ClearBoxVESA	*ClearBoxVESA = ClearBoxVESAInit;

/*
 * ClearBoxVESAInit is cleabov.asm ClearBoxVESAInit: ClearBoxVESA set
 * to its form for the CPU, then called: ClearBox's where the VESA mode is
 * linear, else those that write through the VESA window.
 */
void
ClearBoxVESAInit(void *dst, U32 *TabOffDst, T_BOX *box)
{
	if (VESAMode & VESAMODE_LINEAR) {
		Chooser_RtnI = (VOID_FUNC*)ClearBoxI;
		Chooser_RtnF = (VOID_FUNC*)ClearBoxF;
		Chooser_RtnM = (VOID_FUNC*)ClearBoxM;
	} else {
		Chooser_RtnI = (VOID_FUNC*)ClearBoxVESAI;
		Chooser_RtnF = (VOID_FUNC*)ClearBoxVESAF;
		Chooser_RtnM = (VOID_FUNC*)ClearBoxVESAM;
	}
	ClearBoxVESA = (Func_ClearBoxVESA*)Chooser();
	ClearBoxVESA(dst, TabOffDst, box);
}
