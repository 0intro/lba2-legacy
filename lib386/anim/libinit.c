#include <stddef.h>
#include <stdlib.h>
#include <anim.h>

enum
{
	Room = 31*sizeof(T_GROUP_INFO) - 1,	/* the bytes a frame may take past the buffer's end, less 1 */
};

/* libinit.asm's data, in its order: the buffer of frames, and the translation of an animation's number */
static void	*MallocBuffer;	/* the buffer InitObjects took, which ClearObjects frees */
U8	*Lib3DBufferAnim;	/* the frames objects leave, copied in turn */
U8	*EndLib3DBufferAnim;	/* where the next starts over, Room short of the end */
U8	*PtrLib3DBufferAnim;	/* where the next goes */
Func_TransNumPtr	*TransFctAnim;	/* an animation's number to its address, if any */

extern Func_TransNumPtr	*TransFctBody;

/* ClearObjects is libinit.asm ClearObjects: the buffer InitObjects took freed, if any */
static void
ClearObjects(void)
{
	if (MallocBuffer == NULL)
		return;
	free(MallocBuffer);
	MallocBuffer = NULL;
	Lib3DBufferAnim = NULL;
}

/*
 * InitObjects is libinit.asm InitObjects: the translations of a body's
 * and an animation's numbers set, and the buffer of frames buffer of
 * size bytes, else one taken of size bytes, freed at the exit, where
 * there is none.
 */
void
InitObjects(void *buffer, U32 size, Func_TransNumPtr *fctbody, Func_TransNumPtr *fctanim)
{
	TransFctBody = fctbody;
	TransFctAnim = fctanim;
	if (buffer == NULL) {
		if (Lib3DBufferAnim != NULL)
			return;
		buffer = malloc(size);
		if (buffer == NULL)
			return;
		atexit(ClearObjects);
		MallocBuffer = buffer;
	}
	Lib3DBufferAnim = buffer;
	PtrLib3DBufferAnim = buffer;
	EndLib3DBufferAnim = (U8*)buffer + size - Room;
}
