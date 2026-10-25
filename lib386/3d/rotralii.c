#include <stdint.h>
#include <system/adeline.h>
#include <3d/datamat.h>
#include <3d/rotralis.h>

/* rotlisti.c's patched code and its loop */
extern S32	patch_Delta0, patch_Delta1, patch_Delta2;
extern S32	patch_M11, patch_M12, patch_M13, patch_M21, patch_M23, patch_M22_M32;
extern S32	patch_M31, patch_M32, patch_M33, patch_MTX, patch_MTY, patch_MTZ;
extern uintptr_t	patch_End;
void	NextPointRotListI(TYPE_VT16*);

/*
 * RotTransListI is rotralii.asm RotTransListI: Dst the NbPoints points
 * of Src turned and moved by Mat, rounded by 2^13 added: rotlisti.asm's
 * patches set, the translation in them, then NextPointRotListI run.
 */
void
RotTransListI(TYPE_MAT *Mat, TYPE_VT16 *Dst, TYPE_VT16 *Src, S32 NbPoints)
{
	patch_Delta0 = (S32)((uintptr_t)Src - (uintptr_t)Dst);
	patch_Delta1 = patch_Delta0 + 2;
	patch_End = (uintptr_t)Dst + (uintptr_t)((intptr_t)NbPoints * 8);
	patch_Delta2 = patch_Delta0 + 4;
	patch_M11 = Mat->I.M11;
	patch_M12 = Mat->I.M12;
	patch_M13 = Mat->I.M13;
	patch_MTX = (S32)(((U32)Mat->I.TX << 14) - (U32)Mat->I.M11*(U32)Mat->I.M12 + (1<<13));
	patch_M21 = Mat->I.M21;
	patch_M22_M32 = (S32)((U32)Mat->I.M22 - (U32)Mat->I.M32);
	patch_M23 = Mat->I.M23;
	patch_M32 = Mat->I.M32;
	patch_MTY = (S32)(((U32)Mat->I.TY << 14) - (U32)Mat->I.M21*(U32)Mat->I.M22 + (1<<13));
	patch_M31 = Mat->I.M31;
	patch_M33 = Mat->I.M33;
	patch_MTZ = (S32)(((U32)Mat->I.TZ << 14) - (U32)Mat->I.M31*(U32)Mat->I.M32 + (1<<13));
	NextPointRotListI(Dst);
}
