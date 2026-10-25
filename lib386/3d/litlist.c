#include <stddef.h>
#include <system/adeline.h>
#include <system/chooser.h>
#include <3d/datamat.h>

/* litlist.asm's LightList and its forms, declared here as aff_obj.asm calls them */
typedef void	Func_LightList(TYPE_MAT *Mat, S16 *Dst, TYPE_VT16 *Src, S32 NbPt);

Func_LightList	LightListI;
Func_LightList	LightListF;
Func_LightList	LightListM;

static Func_LightList	LightListInit;

/* litlist.asm's LightList, set at its first call to the form Chooser picks */
Func_LightList	*LightList = LightListInit;

/* LightListInit is litlist.asm LightListInit: LightList set to its form for the CPU, then called */
static void
LightListInit(TYPE_MAT *Mat, S16 *Dst, TYPE_VT16 *Src, S32 NbPt)
{
	Chooser_RtnI = (VOID_FUNC*)LightListI;
	Chooser_RtnF = (VOID_FUNC*)LightListF;
	Chooser_RtnM = (VOID_FUNC*)LightListM;
	LightList = (Func_LightList*)Chooser();
	LightList(Mat, Dst, Src, NbPt);
}
