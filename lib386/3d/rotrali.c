#include <stddef.h>
#include <system/adeline.h>
#include <system/chooser.h>
#include <3d/rotralis.h>

static Func_RotTransList	RotTransListInit;

/* rotrali.asm's RotTransList, set at its first call to the form Chooser picks */
Func_RotTransList	*RotTransList = RotTransListInit;

/* RotTransListInit is rotrali.asm RotTransListInit: RotTransList set to its form for the CPU, then called */
static void
RotTransListInit(TYPE_MAT *Mat, TYPE_VT16 *Dst, TYPE_VT16 *Src, S32 NbPoints)
{
	Chooser_RtnI = (VOID_FUNC*)RotTransListI;
	Chooser_RtnF = (VOID_FUNC*)RotTransListF;
	Chooser_RtnM = (VOID_FUNC*)RotTransListM;
	RotTransList = (Func_RotTransList*)Chooser();
	RotTransList(Mat, Dst, Src, NbPoints);
}
