#include <string.h>
#include <system/adeline.h>
#include <system/cpu.h>
#include <system/chooser.h>

VOID_FUNC	*Chooser_RtnMF;
VOID_FUNC	*Chooser_RtnM;
VOID_FUNC	*Chooser_RtnF;
VOID_FUNC	*Chooser_RtnI;

enum
{
	Fpupentium = 0x45,	/* an FPU and a family from 5, as the signature's bits 8 to 14 give them */
	Intel = 1,		/* the manufacturer, bits 16 to 19 */
	Mmx = 1<<23,		/* the feature flags' bit */
};

/*
 * Chooser is chooser.asm Chooser: of the forms offered, the one for the
 * CPU, the offers cleared. Its caller sets it in its pointer and calls
 * it, where the assembly set it through Chooser_Result and jumped.
 */
VOID_FUNC*
Chooser(void)
{
	U32 sig, flags, ebx;
	VOID_FUNC *edx;

	memcpy(&sig, &ProcessorSignature, sizeof sig);
	memcpy(&flags, &ProcessorFeatureFlags, sizeof flags);
	ebx = sig>>8 & 0xf4f;
	if ((ebx & 0xff) < Fpupentium)
		goto noFPU;
	if ((flags & Mmx) == 0)
		goto noMMX;
	if (ebx>>8 != Intel)
		goto noMMXFPU;
	edx = Chooser_RtnMF;
	if (edx != NULL)
		goto ok;
noMMXFPU:
	edx = Chooser_RtnM;
	if (edx != NULL)
		goto ok;
noMMX:
	if (ebx>>8 != Intel)
		goto noFPU;
	edx = Chooser_RtnF;
	if (edx != NULL)
		goto ok;
noFPU:
	edx = Chooser_RtnI;
ok:
	Chooser_RtnMF = NULL;
	Chooser_RtnM = NULL;
	Chooser_RtnF = NULL;
	Chooser_RtnI = NULL;
	return edx;
}
