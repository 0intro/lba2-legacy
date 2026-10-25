#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <anim.h>
#include <system/timerdos.h>

enum
{
	Header = 8,	/* an animation's words before its frames, and a frame's before its groups */
	Group = 8,	/* a group of a frame */
};

extern Func_TransNumPtr	*TransFctAnim;

/*
 * ObjectSetFrame is frame.asm ObjectSetFrame: obj on frame of its
 * animation, if it has as many, the next frame the one after, or the
 * first after the last.
 */
void
ObjectSetFrame(T_OBJ_3D *obj, U32 frame)
{
	U8 *a, *p;
	void *body, *texture;
	U32 groups, off, timer, time;

	body = obj->NextBody.Ptr;
	texture = obj->NextTexture;
	if (frame >= obj->NbFrames)
		return;
	obj->Body.Ptr = body;
	obj->Texture = texture;
	a = obj->Anim.Ptr;
	if (TransFctAnim != NULL)
		a = TransFctAnim(obj->Anim.Num);
	obj->Interpolator = 0;
	obj->LastAnimStepX = 0;
	obj->LastAnimStepY = 0;
	obj->LastAnimStepZ = 0;
	groups = PeekU16(a + 2);
	obj->LastAnimStepAlpha = 0;
	obj->LastAnimStepBeta = 0;
	obj->LastAnimStepGamma = 0;
	obj->LastOfsIsPtr = 0;
	obj->LastNbGroups = groups;
	obj->NextNbGroups = groups;
	obj->NbGroups = groups;
	off = (groups*Group + Header)*frame + Header;
	timer = TimerRefHR;
	obj->LastTimer = timer;
	obj->Time = timer;
	obj->Status = FLAG_FRAME;
	obj->LastOfsFrame = off;
	obj->LastFrame = (S32)frame;
	p = a + off + Header + Group;
	frame++;
	memcpy(obj->CurrentFrame, p, (groups - 1)*Group);
	p += (groups - 1)*Group;
	if (frame == obj->NbFrames) {
		time = PeekU16(a + Header);
		frame = 0;
		off = Header;
	} else {
		time = PeekU16(p);
		off = (U32)(p - a);
	}
	time += obj->LastTimer;
	obj->NextFrame = (S32)frame;
	obj->NextOfsFrame = off;
	obj->NextTimer = time;
	obj->Master = PeekU16(a + off + Header);
}
