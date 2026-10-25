#include <system/adeline.h>
#include <3d/datamat.h>
#include <3d/camera.h>
#include <3d/proj.h>
#include <3d/imat.h>
#include <3d/lrot3d.h>
#include <3d/lirot3d.h>
#include <3d/getang3d.h>
#include <3d/light.h>

/* camera.asm's data, in its order */
S32	Xp, Yp;			/* a point projected on the screen */
S32	XCentre, YCentre;	/* the screen's centre */
S32	X0, Y0, Z0;		/* what the routines turn and project */
S32	NearClip = 1;
S32	LFactorX, LFactorY;	/* the projection's factors */
float	FRatioX, FRatioY;
S32	CameraXr, CameraYr, CameraZr;	/* the camera in the world's matrix */
S32	TypeProj;
S32	CameraX, CameraY, CameraZ;	/* the camera in the world */
S32	CameraZrClip;
S32	CameraAlpha, CameraBeta, CameraGamma;
S32	MMX_DEMI[2] = { 1<<13, 1<<13 };	/* half of 2.14's unit, twice for MMX */
S32	MMX_DEMI2[2] = { 1<<12, 1<<12 };

/*
 * SetCamera is camera.asm SetCamera: the camera at (x, y, z) in the
 * world, turned by the world's matrix into its frame for a projection
 * in 3D, kept as it is in isometry, where NearClip goes to 0.
 */
static void
SetCamera(S32 x, S32 y, S32 z)
{
	if (TypeProj != TYPE_3D) {
		CameraXr = x;
		CameraYr = y;
		CameraZr = z;
		CameraZrClip = z;
		NearClip = 0;
		return;
	}
	LongRotatePoint(&MatriceWorld, x, y, z);
	CameraXr = X0;
	CameraYr = Y0;
	CameraZr = Z0;
	CameraZrClip = (S32)((U32)Z0 - (U32)NearClip);
}

/*
 * SetAngleCamera is camera.asm SetAngleCamera: the world's matrix from
 * the camera's angles, 0 in isometry, the light turned into it, and the
 * camera set anew.
 */
void
SetAngleCamera(S32 alpha, S32 beta, S32 gamma)
{
	if (TypeProj == TYPE_3D) {
		alpha &= 4095;
		beta &= 4095;
		gamma &= 4095;
	} else {
		alpha = 0;
		beta = 0;
		gamma = 0;
	}
	CameraAlpha = alpha;
	CameraBeta = beta;
	CameraGamma = gamma;
	InitMatrix(&MatriceWorld, alpha, beta, gamma);
	RecomputeLight();
	SetCamera(CameraX, CameraY, CameraZ);
}

/* SetTargetCamera is camera.asm SetTargetCamera: the camera's angles toward (x, y, z) */
void
SetTargetCamera(S32 x, S32 y, S32 z, S32 gamma)
{
	/*
	 * FIXED: LBA2.DOS and LBA2.EXE subtract CameraZ from y and CameraY
	 * from z, which they take for the third coordinate and the second,
	 * so that the camera aims at the target's x, z and y. The assembly
	 * and the C subtract each from its own, in its place.
	 */
	GetAngleVector3D((S32)((U32)x - (U32)CameraX), (S32)((U32)y - (U32)CameraY),
		(S32)((U32)z - (U32)CameraZ));
	SetAngleCamera(X0, Y0, gamma);
}

/* InitCamera is camera.asm InitCamera: the camera at (camx, camy, camz), toward (tgtx, tgty, tgtz) */
void
InitCamera(S32 camx, S32 camy, S32 camz, S32 tgtx, S32 tgty, S32 tgtz, S32 gamma)
{
	CameraX = camx;
	CameraY = camy;
	CameraZ = camz;
	SetTargetCamera(tgtx, tgty, tgtz, gamma);
}

/* SetPosCamera is camera.asm SetPosCamera: the camera at (x, y, z) */
void
SetPosCamera(S32 x, S32 y, S32 z)
{
	CameraX = x;
	CameraY = y;
	CameraZ = z;
	SetCamera(x, y, z);
}

/*
 * SetFollowCamera is camera.asm SetFollowCamera: the camera turned by
 * the angles about (targetx, targety, targetz), then in 3D moved back
 * by camzoom along its view.
 */
void
SetFollowCamera(S32 targetx, S32 targety, S32 targetz, S32 alpha, S32 beta, S32 gamma, S32 camzoom)
{
	CameraX = targetx;
	CameraY = targety;
	CameraZ = targetz;
	SetAngleCamera(alpha, beta, gamma);
	if (TypeProj != TYPE_3D)
		return;
	CameraZr = (S32)((U32)CameraZr + (U32)camzoom);
	CameraZrClip = (S32)((U32)CameraZrClip + (U32)camzoom);
	LongInverseRotatePoint(&MatriceWorld, CameraXr, CameraYr, CameraZr);
	CameraX = X0;
	CameraY = Y0;
	CameraZ = Z0;
}
