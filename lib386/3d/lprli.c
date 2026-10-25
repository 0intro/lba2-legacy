#include <system/adeline.h>
#include <3d/datamat.h>
#include <3d/lproj.h>

/* lprli.asm's LongProjectList, at first LongProjectList3D's, as SetProjection and SetIsoProjection set it */
Func_LongProjectList	*LongProjectList = LongProjectListInit;

/*
 * LongProjectListInit is lprli.asm LongProjectListInit:
 * LongProjectList3D called, then LongProjectList set to it. The
 * assembly keeps its caller's return address in temp across the call,
 * the arguments on the stack left where they are.
 */
S32
LongProjectListInit(TYPE_PT *Dst, TYPE_VT16 *Src, S32 NbPt, S32 OrgX, S32 OrgY, S32 OrgZ)
{
	S32 r;

	r = LongProjectList3D(Dst, Src, NbPt, OrgX, OrgY, OrgZ);
	LongProjectList = LongProjectList3D;
	return r;
}
