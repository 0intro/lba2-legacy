#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <anim.h>
#include <system/timerdos.h>
#include <3d/datamat.h>
#include <3d/camera.h>
#include <3d/imatstd.h>
#include <3d/rot3d.h>

enum
{
	Header = 8,	/* a frame's words before its groups */
	Group = 8,	/* a group of a frame */
	Turn = 4096,	/* a whole turn of an angle */
	Unit = 1<<16,	/* the whole way between two frames */
};

extern Func_TransNumPtr	*TransFctAnim;

/* the low 12 bits of a word as a signed angle, as shl 20 then sar 20 make them */
static S32
angle(U16 w)
{
	S32 a;

	a = w & (Turn - 1);
	if (a >= Turn/2)
		a -= Turn;
	return a;
}

/*
 * ObjectSetInterDep is interdep.asm ObjectSetInterDep: obj moved by its
 * animation to the clock's time, where the clock moved on, or stayed and
 * its body changed: its place by its frame's steps, turned by its
 * angles, and where its group 0 is the master's, its angles by its
 * frame's turns, both taken as far as the time between the frames it
 * left and goes to has passed. Where it reaches that frame, the next
 * becomes its goal, after the last the one it loops to. Where the clock
 * went back, its timers go back as far. It returns obj's Status, 0
 * where it moved nothing. The assembly's lines after its master's jump
 * back are dead: the C omits them.
 */
S32
ObjectSetInterDep(T_OBJ_3D *obj)
{
	U8 *a, *next, *from;
	U32 now, d, steps, factor, frame, off, groups, time;
	S32 x, y, z, dx, dy, dz, alpha, beta, gamma, status;

	obj->Texture = obj->NextTexture;
	now = TimerRefHR;
	obj->Body.Ptr = obj->NextBody.Ptr;
	if (now == obj->Time) {
		if ((obj->Status & FLAG_BODY) == 0)
			goto none;
	} else if (now < obj->Time) {
		d = obj->Time - now;
		obj->Time = now;
		obj->NextTimer -= d;
		obj->LastTimer -= d;
		goto none;
	}
	obj->Time = now;
	a = obj->Anim.Ptr;
	if (TransFctAnim != NULL)
		a = TransFctAnim(obj->Anim.Num);
	next = a + obj->NextOfsFrame;
	steps = obj->NextTimer - obj->LastTimer;
	/*
	 * FIXED: LBA2.DOS and LBA2.EXE divide by the frame's time, the next
	 * timer less the last, where the clock lies short of the next, and
	 * fault where that time is 0, the clock behind the last timer. The
	 * assembly and the C take such a frame for reached.
	 */
	if (obj->Time >= obj->NextTimer || steps == 0) {
		factor = Unit;
		obj->Status = FLAG_FRAME | FLAG_CHANGE;
	} else {
		obj->Status = FLAG_CHANGE;
		factor = (((obj->Time - obj->LastTimer) << 16) + ((steps + 1) >> 1)) / steps;
	}
	alpha = obj->Alpha;
	beta = obj->Beta;
	if (obj->Master & 1) {
		x = (S32)((U32)angle(PeekU16(next + 10))*factor) >> 16;
		y = (S32)((U32)angle(PeekU16(next + 12))*factor) >> 16;
		z = (S32)((U32)angle(PeekU16(next + 14))*factor) >> 16;
		alpha = (S32)(((U32)obj->Alpha + (U32)x - (U32)obj->LastAnimStepAlpha) & (Turn - 1));
		obj->LastAnimStepAlpha = x;
		obj->Alpha = alpha;
		beta = (S32)(((U32)obj->Beta + (U32)y - (U32)obj->LastAnimStepBeta) & (Turn - 1));
		obj->LastAnimStepBeta = y;
		gamma = (S32)(((U32)obj->Gamma + (U32)z - (U32)obj->LastAnimStepGamma) & (Turn - 1));
		obj->LastAnimStepGamma = z;
		obj->Beta = beta;
		obj->Gamma = gamma;
	} else
		gamma = obj->Gamma;
	InitMatrixStd(&MatrixLib2, alpha, beta, gamma);
	x = (S32)((U32)PeekS16(next + 2)*factor) >> 16;
	y = (S32)((U32)PeekS16(next + 4)*factor) >> 16;
	z = (S32)((U32)PeekS16(next + 6)*factor) >> 16;
	dx = (S32)((U32)x - (U32)obj->LastAnimStepX);
	obj->LastAnimStepX = x;
	dy = (S32)((U32)y - (U32)obj->LastAnimStepY);
	dz = (S32)((U32)z - (U32)obj->LastAnimStepZ);
	obj->LastAnimStepY = y;
	obj->LastAnimStepZ = z;
	obj->Interpolator = factor;
	RotatePoint(&MatrixLib2, dx, dy, dz);
	obj->X = (S32)((U32)X0 + (U32)obj->X);
	obj->Y = (S32)((U32)Y0 + (U32)obj->Y);
	obj->Z = (S32)((U32)Z0 + (U32)obj->Z);
	if (obj->Status == FLAG_CHANGE)
		return FLAG_CHANGE;
	obj->Interpolator = 0;
	obj->LastAnimStepX = 0;
	obj->LastAnimStepY = 0;
	obj->LastAnimStepZ = 0;
	obj->LastAnimStepAlpha = 0;
	obj->LastAnimStepBeta = 0;
	obj->LastAnimStepGamma = 0;
	frame = (U32)obj->NextFrame;
	off = obj->NextOfsFrame;
	obj->LastFrame = (S32)frame;
	obj->LastOfsFrame = off;
	obj->LastOfsIsPtr = 0;
	frame++;
	groups = obj->NextNbGroups;
	obj->LastNbGroups = groups;
	obj->NbGroups = groups;
	if ((S32)frame >= (S32)obj->NbFrames) {
		frame = (U32)obj->LoopFrame;
		obj->NextOfsFrame = obj->LoopOfsFrame;
		obj->Status = FLAG_FRAME | FLAG_LAST_FRAME | FLAG_CHANGE;
	} else
		obj->NextOfsFrame = off + groups*Group + Header;
	from = a + off + Header + Group;
	next = a + obj->NextOfsFrame;
	obj->Master = PeekU16(next + Header);
	time = PeekU16(next);
	obj->NextFrame = (S32)frame;
	obj->LastTimer = obj->Time;
	obj->NextTimer = time + obj->Time;
	status = (S32)obj->Status;
	memcpy(obj->CurrentFrame, from, (groups - 1)*Group);
	return status;

none:
	obj->Status = 0;
	return 0;
}
