#include <anim.h>

/* ObjectInitBody is body.asm ObjectInitBody: body obj's next, and its body where it has none */
void
ObjectInitBody(T_OBJ_3D *obj, void *body)
{
	U32 status;

	status = obj->Status;
	obj->NextBody.Ptr = body;
	status |= FLAG_BODY;
	obj->Status = status;
	if (obj->Body.Num == -1)
		obj->Body.Ptr = body;
}
