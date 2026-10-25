#include <anim.h>

/*
 * ObjectSetInterAnim is intanim.asm ObjectSetInterAnim: obj moved by
 * ObjectSetInterDep, then, where it changed and lies between two
 * frames, its groups set between them by ObjectSetInterFrame. It
 * returns ObjectSetInterDep's status.
 */
S32
ObjectSetInterAnim(T_OBJ_3D *obj)
{
	S32 status;

	status = ObjectSetInterDep(obj);
	if ((status & FLAG_CHANGE) == 0 || (status & FLAG_FRAME) != 0)
		return status;
	ObjectSetInterFrame(obj);
	return status;
}
