#include <system/adeline.h>
#include <3d/datamat.h>
#include <3d/camera.h>
#include <3d/imatstd.h>
#include <3d/rot3d.h>
#include <3d/irot3d.h>
#include <3d/getang3d.h>
#include <3d/light.h>

enum
{
	Normalunit = 15360,	/* 3d.inc's LIB_NORMAL_UNIT, 15*256*4: with a larger one a light can round up to 4096 and overflow */
};

/* light.asm's data, in its order */
S32	AlphaLight, BetaLight;	/* the light's angles */
S32	CameraXLight = Normalunit, CameraYLight, CameraZLight;	/* its vector turned into the camera's frame */
S32	NormalXLight = Normalunit, NormalYLight, NormalZLight;	/* its vector in the world */
float	FactorLight = 0x1p-16f;	/* 1/65536, which LightListF scales the vector by */
S32	PosXLight, PosYLight, PosZLight;	/* where it shines from */
S32	TargetXLight, TargetYLight, TargetZLight;	/* where to */
S32	LightNormalUnit = Normalunit;	/* its intensity */

/* ComputeCameraLight is light.asm ComputeCameraLight: the light's vector (x, y, z) into the camera's frame */
static void
ComputeCameraLight(S32 x, S32 y, S32 z)
{
	RotatePoint(&MatriceWorld, x, y, z);
	CameraXLight = X0;
	CameraYLight = Y0;
	CameraZLight = Z0;
}

/* SetLightVector is light.asm SetLightVector: the light's vector from alpha and beta, gamma set to 0 */
void
SetLightVector(S32 alpha, S32 beta, S32 gamma)
{
	alpha &= 4095;
	beta &= 4095;
	gamma = 0;
	AlphaLight = alpha;
	BetaLight = beta;
	InitMatrixStd(&MatrixLib2, alpha, beta, gamma);
	InverseRotatePoint(&MatrixLib2, 0, 0, LightNormalUnit);
	NormalXLight = X0;
	NormalYLight = Y0;
	NormalZLight = Z0;
	ComputeCameraLight(X0, Y0, Z0);
}

/* ComputeLightVector is light.asm ComputeLightVector: the light's vector from its position to (x, y, z) */
static void
ComputeLightVector(S32 x, S32 y, S32 z)
{
	GetAngleVector3D((S32)((U32)x - (U32)PosXLight), (S32)((U32)y - (U32)PosYLight),
		(S32)((U32)z - (U32)PosZLight));
	SetLightVector(X0, Y0, 0);
}

/* SetPosLight is light.asm SetPosLight: the light at (x, y, z), shining at its target */
void
SetPosLight(S32 x, S32 y, S32 z)
{
	PosXLight = x;
	PosYLight = y;
	PosZLight = z;
	ComputeLightVector(TargetXLight, TargetYLight, TargetZLight);
}

/* RecomputeLight is light.asm RecomputeLight: the light's vector into the camera's frame anew */
void
RecomputeLight(void)
{
	ComputeCameraLight(NormalXLight, NormalYLight, NormalZLight);
}

/* SetTargetLight is light.asm SetTargetLight: the light shining from its position at (x, y, z) */
void
SetTargetLight(S32 x, S32 y, S32 z)
{
	TargetXLight = x;
	TargetYLight = y;
	TargetZLight = z;
	ComputeLightVector(x, y, z);
}
