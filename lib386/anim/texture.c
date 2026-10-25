#include <stdint.h>
#include <anim.h>

/* ObjectInitTexture is texture.asm ObjectInitTexture: texture obj's next, and its texture where it has none */
void
ObjectInitTexture(T_OBJ_3D *obj, void *texture)
{
	obj->NextTexture = texture;
	if (obj->Texture == (void*)(intptr_t)-1)
		obj->Texture = texture;
}
