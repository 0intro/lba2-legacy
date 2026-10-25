#include <stdint.h>
#include <string.h>
#include <x87.h>
#include <mmx.h>
#include <system/adeline.h>
#include <system/cpu.h>
#include <3d/datamat.h>
#include <3d/camera.h>
#include <3d/proj.h>
#include <3d/lproj.h>

enum
{
	Fpu = 0x4000,	/* the signature's bit 14, a 387 present */
	Mmx = 1<<23,	/* the feature flags' bit */
};

/*
 * SetProjection is proj.asm SetProjection: the projection in 3D about
 * the centre (xcentre, ycentre), its near plane at clip, its factors
 * factorx and factory, the projections' pointers at their start, and,
 * where a 387 is present, the 387 left in its FPU state, FRatioX and
 * FRatioY the factors as floats, FRatioY being -factory/factorx.
 */
void
SetProjection(S32 xcentre, S32 ycentre, S32 clip, S32 factorx, S32 factory)
{
	U32 sig, flags, fpu;

	LFactorX = factorx;
	LFactorY = factory;
	memcpy(&sig, &ProcessorSignature, sizeof sig);
	/*
	 * FIXED: LBA2.DOS and LBA2.EXE test the signature's bit 10, bit 2
	 * of the processor's family, for the 387, so that they load it on a
	 * 486SX, which has none, and leave a 386's 387 alone. The assembly
	 * and the C test the FPU's bit 14.
	 */
	fpu = sig & Fpu;
	if (fpu != 0) {
		memcpy(&flags, &ProcessorFeatureFlags, sizeof flags);
		if (flags & Mmx)
			emms();
		fild32(&LFactorX);
		fild32(&LFactorY);
		fxch(1);
		fst32(&FRatioX);
		fchs();
		fdivp(1);
	}
	XCentre = xcentre;
	YCentre = ycentre;
	NearClip = clip;
	TypeProj = TYPE_3D;
	LongProjectPoint = LongProjectPointInit;
	LongRotateProjectPoint = LongRotateProjectPointInit;
	LongWorldRotateProjectPoint = LongWorldRotateProjectPointInit;
	ProjectList = ProjectListInit;
	LongProjectList = LongProjectListInit;
	if (fpu != 0)
		fstp32(&FRatioY);
}

/* SetIsoProjection is proj.asm SetIsoProjection: the projection in isometry about the centre (xcentre, ycentre) */
void
SetIsoProjection(S32 xcentre, S32 ycentre)
{
	XCentre = xcentre;
	YCentre = ycentre;
	TypeProj = TYPE_ISO;
	LongProjectPoint = LongProjectPointIso;
	LongRotateProjectPoint = LongRotateProjectPointInit;
	LongWorldRotateProjectPoint = LongWorldRotateProjectPointIso;
	ProjectList = ProjectListIso;
	LongProjectList = LongProjectListIso;
}
