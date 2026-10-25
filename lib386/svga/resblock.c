#include <system/adeline.h>
#include <svga/logphys.h>
#include <svga/resblock.h>

/*
 * RestoreBlock is resblock.asm RestoreBlock: SaveBlock's block put back
 * from buffer onto screen at x0, y0 to x1, y1, as SaveBlock took it.
 */
void
RestoreBlock(void *screen, void *buffer, S32 x0, S32 y0, S32 x1, S32 y1)
{
	U8 *s, *b;
	U32 dx, skip, n, k;

	dx = (U32)x1 - (U32)x0 + 1;
	n = (U32)y1 - (U32)y0 + 2;
	s = (U8*)screen + x0 + TabOffLine[y0];
	b = buffer;
	skip = TabOffLine[1] - dx;
	k = n & 1;
	n >>= 1;
	if (k == 0)
		goto second;
	do {
		for (k = dx >> 2; k != 0; k--) {
			PokeU32(s, PeekU32(b));
			b += 4;
			s += 4;
		}
		for (k = dx & 3; k != 0; k--)
			*s++ = *b++;
		s += (S32)skip;
	second:
		for (k = dx >> 2; k != 0; k--) {
			PokeU32(s, PeekU32(b));
			b += 4;
			s += 4;
		}
		for (k = dx & 3; k != 0; k--)
			*s++ = *b++;
		s += (S32)skip;
	} while (--n != 0);
}
