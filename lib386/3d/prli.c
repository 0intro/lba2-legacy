#include <system/adeline.h>
#include <3d/datamat.h>
#include <3d/lproj.h>

/* prli.asm's ProjectList, at first ProjectList3D's, as SetProjection and SetIsoProjection set it */
Func_ProjectList	*ProjectList = ProjectListInit;

/*
 * ProjectListInit is prli.asm ProjectListInit: ProjectList3D called,
 * then ProjectList set to it. The assembly keeps its caller's return
 * address in temp across the call, the arguments on the stack left
 * where they are.
 */
S32
ProjectListInit(TYPE_PT *Dst, TYPE_VT16 *Src, S32 NbPt, S32 OrgX, S32 OrgY, S32 OrgZ)
{
	S32 r;

	r = ProjectList3D(Dst, Src, NbPt, OrgX, OrgY, OrgZ);
	ProjectList = ProjectList3D;
	return r;
}
