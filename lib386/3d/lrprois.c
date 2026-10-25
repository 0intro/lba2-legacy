#include <stddef.h>
#include <system/adeline.h>
#include <system/chooser.h>
#include <3d/datamat.h>
#include <3d/lproj.h>

static Func_LongRotateProjectPoint	LongRotateProjectPointIsoInit;

/* lrprois.asm's LongRotateProjectPointIso, set at its first call to the form Chooser picks */
Func_LongRotateProjectPoint	*LongRotateProjectPointIso = LongRotateProjectPointIsoInit;

/* LongRotateProjectPointIsoInit is lrprois.asm LongRotateProjectPointIsoInit: LongRotateProjectPointIso set to its form for the CPU, then called */
static void
LongRotateProjectPointIsoInit(TYPE_MAT *Mat, S32 x, S32 y, S32 z)
{
	Chooser_RtnI = (VOID_FUNC*)LongRotateProjectPointIsoI;
	Chooser_RtnF = (VOID_FUNC*)LongRotateProjectPointIsoF;
	Chooser_RtnM = (VOID_FUNC*)LongRotateProjectPointIsoM;
	LongRotateProjectPointIso = (Func_LongRotateProjectPoint*)Chooser();
	LongRotateProjectPointIso(Mat, x, y, z);
}
