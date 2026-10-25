#include <stddef.h>
#include <system/adeline.h>
#include <system/chooser.h>
#include <3d/datamat.h>
#include <3d/lproj.h>

static Func_ProjectList	ProjectList3DInit;

/* prli3d.asm's ProjectList3D, set at its first call to the form Chooser picks */
Func_ProjectList	*ProjectList3D = ProjectList3DInit;

/*
 * ProjectList3DInit is prli3d.asm ProjectList3DInit: ProjectList3D set
 * to its form for the CPU, the 387's after emms for MMX on Intel's, then
 * called.
 */
static S32
ProjectList3DInit(TYPE_PT *Dst, TYPE_VT16 *Src, S32 NbPt, S32 OrgX, S32 OrgY, S32 OrgZ)
{
	Chooser_RtnI = (VOID_FUNC*)ProjectList3DI;
	Chooser_RtnF = (VOID_FUNC*)ProjectList3DF;
	Chooser_RtnMF = (VOID_FUNC*)ProjectList3DMF;
	ProjectList3D = (Func_ProjectList*)Chooser();
	return ProjectList3D(Dst, Src, NbPt, OrgX, OrgY, OrgZ);
}
