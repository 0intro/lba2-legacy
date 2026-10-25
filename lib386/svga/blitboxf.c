#include <stdint.h>
#include <x87.h>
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
 * BlitBoxF is blitboxf.asm BlitBoxF: the Width by Height bytes at src
 * onto dst at Left, Top, its lines TabOffPhysLine's, by doubles through
 * the 387, which quiets a signaling NaN's pattern.
 */
void
BlitBoxF(void *dst, void *src)
{
	U8 *d, *s;
	U32 pitch, lines;
	S32 i;

	lines = Height;
	i = -Width;
	pitch = TabOffPhysLine[1];
	d = (U8*)dst + TabOffPhysLine[Top] + Left + Width;
	s = src;
	do {
		do {
			fld64((const double*)s);
			fstp64((double*)(d + i));
			fld64((const double*)(s + 8));
			s += 16;
			fstp64((double*)(d + i + 8));
			i += 16;
		} while (i != 0);
		i = -Width;
		d += pitch;
	} while (--lines != 0);
}
