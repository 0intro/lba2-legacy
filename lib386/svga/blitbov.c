#include <stddef.h>
#include <system/adeline.h>
#include <system/chooser.h>
#include <svga/vesa.h>
#include <svga/blitbox.h>
#include <svga/blitbov.h>

/* blitbov.asm's BlitBoxVESA, set at its first call to the form Chooser picks */
Func_BlitBoxVESA	*BlitBoxVESA = BlitBoxVESAInit;

/*
 * BlitBoxVESAInit is blitbov.asm BlitBoxVESAInit: BlitBoxVESA set
 * to its form for the CPU, then called: BlitBox's where the VESA mode is
 * linear, else those that write through the VESA window.
 */
void
BlitBoxVESAInit(void *dst, void *src)
{
	if (VESAMode & VESAMODE_LINEAR) {
		Chooser_RtnI = (VOID_FUNC*)BlitBoxI;
		Chooser_RtnF = (VOID_FUNC*)BlitBoxF;
		Chooser_RtnM = (VOID_FUNC*)BlitBoxM;
	} else {
		Chooser_RtnI = (VOID_FUNC*)BlitBoxVESAI;
		Chooser_RtnF = (VOID_FUNC*)BlitBoxVESAF;
		Chooser_RtnM = (VOID_FUNC*)BlitBoxVESAM;
	}
	BlitBoxVESA = (Func_BlitBoxVESA*)Chooser();
	BlitBoxVESA(dst, src);
}
