#include <system/adeline.h>
#include <svga/logphys.h>

/* logphys.asm's data, in its order: the screens and their lines' offsets */
void	*Phys;
void	*Log;
void	*Screen;
U32	ModeResX;
U32	ModeResY;
U32	ModeMemory;
U32	BytesScanLine;
U32	TabOffLine[MAX_SCREEN_Y_RES];
U32	TabOffPhysLine[MAX_SCREEN_Y_RES];
