#include <stddef.h>
#include <system/adeline.h>
#include <system/chooser.h>
#include <3d/datamat.h>
#include <3d/lproj.h>

static Func_LongProjectList	LongProjectList3DInit;

/* lprli3d.asm's LongProjectList3D, set at its first call to the form Chooser picks */
Func_LongProjectList	*LongProjectList3D = LongProjectList3DInit;

/*
 * LongProjectList3DInit is lprli3d.asm LongProjectList3DInit:
 * LongProjectList3D set to its form for the CPU, the 387's after emms
 * for MMX on Intel's, then called.
 */
static S32
LongProjectList3DInit(TYPE_PT *Dst, TYPE_VT16 *Src, S32 NbPt, S32 OrgX, S32 OrgY, S32 OrgZ)
{
	Chooser_RtnI = (VOID_FUNC*)LongProjectList3DI;
	Chooser_RtnF = (VOID_FUNC*)LongProjectList3DF;
	Chooser_RtnMF = (VOID_FUNC*)LongProjectList3DMF;
	LongProjectList3D = (Func_LongProjectList*)Chooser();
	return LongProjectList3D(Dst, Src, NbPt, OrgX, OrgY, OrgZ);
}
