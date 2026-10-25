#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <anim.h>
#include <system/timerdos.h>

/*
 * An animation, as the anim library reads it: its frames, groups and
 * frame looped to, a word each, a word more, then its frames, each a
 * word of time, the steps of X, Y and Z, a word more, and the groups,
 * each its type and three words: rotations for a type of 0, else
 * translations. A frame's group 0, the whole object's, gives its type,
 * the Master of an object.
 */
enum
{
	Header = 8,	/* an animation's words before its frames, and a frame's before its groups */
	Group = 8,	/* a group of a frame */
};

extern U8	*Lib3DBufferAnim;
extern U8	*EndLib3DBufferAnim;
extern U8	*PtrLib3DBufferAnim;
extern Func_TransNumPtr	*TransFctAnim;

/*
 * ObjectInitAnim is anim.asm ObjectInitAnim: anim obj's animation, from
 * its first frame where obj had none, else from the frame obj shows,
 * its groups copied into the buffer of frames, those the new animation
 * has more taken of its first frame. The buffer starts over past its
 * end, the addresses compared as the assembly compares them, signed,
 * the same below 2^31.
 */
void
ObjectInitAnim(T_OBJ_3D *obj, void *anim)
{
	U8 *a, *buf;
	U32 groups, old, more, timer;

	obj->Body.Ptr = obj->NextBody.Ptr;
	obj->Texture = obj->NextTexture;
	if (anim == obj->Anim.Ptr)
		return;
	obj->Anim.Ptr = anim;
	a = anim;
	if (TransFctAnim != NULL)
		a = TransFctAnim((S32)(uintptr_t)anim);
	more = 0;
	obj->Interpolator = 0;
	obj->Master = PeekU16(a + 16);
	obj->NbFrames = PeekU16(a);
	groups = PeekU16(a + 2);
	obj->LoopFrame = PeekU16(a + 4);
	obj->NextNbGroups = groups;
	obj->LastAnimStepX = 0;
	obj->LastAnimStepY = 0;
	obj->LastAnimStepZ = 0;
	obj->LoopOfsFrame = (U32)obj->LoopFrame*(groups*Group + Header) + Header;
	obj->LastAnimStepAlpha = 0;
	obj->LastAnimStepBeta = 0;
	obj->LastAnimStepGamma = 0;
	timer = TimerRefHR;
	obj->LastTimer = timer;
	obj->Time = timer;
	if (obj->LastOfsFrame == 0) {
		obj->Status = FLAG_FRAME;
		obj->LastOfsFrame = Header;
		obj->LastOfsIsPtr = 0;
		obj->LastFrame = 0;
		obj->LastNbGroups = groups;
		obj->NbGroups = groups;
		memcpy(obj->CurrentFrame, a + Header + Header + Group, (groups - 1)*Group);
		if (obj->NbFrames == 1) {
			obj->NextOfsFrame = Header;
			obj->NextFrame = 0;
			obj->NextTimer = timer + PeekU16(a + Header);
			return;
		}
		obj->NextOfsFrame = Header + Header + groups*Group;
		obj->NextFrame = 1;
		obj->NextTimer = timer + PeekU16(a + obj->NextOfsFrame);
		return;
	}
	obj->Status = 0;
	obj->NextOfsFrame = Header;
	old = obj->NbGroups;
	obj->NextFrame = 0;
	obj->LastNbGroups = groups;
	if (groups > old) {
		more = old;
		obj->NbGroups = groups;
		groups = old;
	} else if (groups < old)
		obj->NbGroups = groups;
	obj->NextTimer = timer + PeekU16(a + Header);
	buf = PtrLib3DBufferAnim;
	obj->LastOfsFrame = (U32)(uintptr_t)buf;
	obj->LastOfsIsPtr = 1;
	memset(buf, 0, Header + Header);
	obj->LastFrame = -1;
	memcpy(buf + Header + Header, obj->CurrentFrame, (groups - 1)*Group);
	buf += Header + Header + (groups - 1)*Group;
	if (more != 0) {
		a = obj->Anim.Ptr;
		if (TransFctAnim != NULL)
			a = TransFctAnim(obj->Anim.Num);
		memcpy(buf, a + obj->NextOfsFrame + Header + more*Group, (obj->NbGroups - more)*Group);
		buf += (obj->NbGroups - more)*Group;
	}
	if ((S32)(uintptr_t)buf > (S32)(uintptr_t)EndLib3DBufferAnim)
		buf = Lib3DBufferAnim;
	PtrLib3DBufferAnim = buf;
}
