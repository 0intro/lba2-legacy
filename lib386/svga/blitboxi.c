#include <system/adeline.h>
#include <svga/logphys.h>
#include <svga/blitbox.h>

enum
{
	Width = 320,	/* the block's bytes a line, and its lines */
	Height = 200,
	Top = 140,	/* its place on the screen, the middle of 640 by 480 */
	Left = 160,
};

/*
 * BlitBoxI is blitboxi.asm BlitBoxI: the Width by Height bytes at src
 * onto dst at Left, Top, its lines TabOffPhysLine's, by 8 bytes.
 */
void
BlitBoxI(void *dst, void *src)
{
	U8 *d, *s;
	U32 skip, lines, n, a, b;

	d = (U8*)dst + TabOffPhysLine[Top] + Left;
	s = src;
	lines = Height;
	skip = TabOffPhysLine[1] - Width;
	do {
		n = Width / 8;
		do {
			a = PeekU32(s);
			b = PeekU32(s + 4);
			s += 8;
			PokeU32(d, a);
			PokeU32(d + 4, b);
			d += 8;
		} while (--n != 0);
		d += (S32)skip;
	} while (--lines != 0);
}
