#include <stddef.h>
#include <system/adeline.h>
#include <system/chooser.h>
#include <system/fastcpy.h>

static Func_FastCopy	FastCopyInit;

/* fastcpy.asm's FastCopy, set at its first call to the form Chooser picks */
Func_FastCopy	*FastCopy = FastCopyInit;

/* FastCopyInit is fastcpy.asm FastCopyInit: FastCopy set to its form for the CPU, then called */
static void
FastCopyInit(void *dst, void *src, U32 len)
{
	Chooser_RtnI = (VOID_FUNC*)FastCopyI;
	Chooser_RtnF = (VOID_FUNC*)FastCopyF;
	Chooser_RtnM = (VOID_FUNC*)FastCopyM;
	FastCopy = (Func_FastCopy*)Chooser();
	FastCopy(dst, src, len);
}
