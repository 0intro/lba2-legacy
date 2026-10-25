#include <stddef.h>
#include <stdint.h>
#include <anim.h>

enum
{
	Header = 8,	/* a frame's words before its groups */
	Group = 8,	/* a group of a frame */
	Turn = 4096,	/* a whole turn of an angle */
};

extern Func_TransNumPtr	*TransFctAnim;

/* an angle from last toward next, by interp of 65536, the shorter way round */
static U16
turn(U16 last, U16 next, U32 interp)
{
	S32 d;

	d = (next - last) & (Turn - 1);
	if (d == 0)
		return last;
	if (d >= Turn/2)
		d -= Turn;
	d = (S32)((U32)d*interp) >> 16;
	return (U16)((last + d) & (Turn - 1));
}

/* a step from last toward next, by interp of 65536 */
static U16
step(S16 last, S16 next, U32 interp)
{
	S32 d;

	d = next - last;
	if (d == 0)
		return (U16)last;
	d = (S32)((U32)d*interp) >> 16;
	return (U16)(last + d);
}

/*
 * ObjectSetInterFrame is intframe.asm ObjectSetInterFrame: where obj
 * changed and reached no frame, each group but the first between the
 * frame it left and the one it goes to, its Interpolator of 65536 of
 * the way: the angles of a group of type 0 the shorter way round, the
 * steps of the others.
 */
void
ObjectSetInterFrame(T_OBJ_3D *obj)
{
	U8 *a, *last, *next;
	T_GROUP_INFO *g;
	U32 n, interp;

	if (obj->Status & FLAG_FRAME)
		return;
	if ((obj->Status & FLAG_CHANGE) == 0)
		return;
	a = obj->Anim.Ptr;
	obj->Status = 0;
	if (TransFctAnim != NULL)
		a = TransFctAnim(obj->Anim.Num);
	if (obj->LastOfsIsPtr == 1)
		last = (U8*)(uintptr_t)obj->LastOfsFrame;
	else
		last = a + obj->LastOfsFrame;
	next = a + obj->NextOfsFrame;
	n = obj->NbGroups;
	last += Header + Group;
	next += Header + Group;
	if (--n == 0)
		return;
	g = obj->CurrentFrame;
	interp = obj->Interpolator;
	do {
		g->Type = PeekS16(next);
		if (g->Type == 0) {
			g->Alpha = (S16)turn(PeekU16(last + 2), PeekU16(next + 2), interp);
			g->Beta = (S16)turn(PeekU16(last + 4), PeekU16(next + 4), interp);
			g->Gamma = (S16)turn(PeekU16(last + 6), PeekU16(next + 6), interp);
		} else {
			g->Alpha = (S16)step(PeekS16(last + 2), PeekS16(next + 2), interp);
			g->Beta = (S16)step(PeekS16(last + 4), PeekS16(next + 4), interp);
			g->Gamma = (S16)step(PeekS16(last + 6), PeekS16(next + 6), interp);
		}
		last += Group;
		next += Group;
		g++;
	} while (--n != 0);
}
