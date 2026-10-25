#include <stdint.h>
#include <string.h>
#include <anim.h>

/* ObjectClear is clear.asm ObjectClear: obj zeroed, its bodies, textures and animation -1 */
void
ObjectClear(T_OBJ_3D *obj)
{
	memset(obj, 0, sizeof *obj);
	obj->Body.Num = -1;
	obj->NextBody.Num = -1;
	obj->Texture = (void*)(intptr_t)-1;
	obj->NextTexture = (void*)(intptr_t)-1;
	obj->Anim.Num = -1;
}
