#include <stdint.h>
#include <mmx.h>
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
 * BlitBoxM is blitboxm.asm BlitBoxM: the Width by Height bytes at src
 * onto dst at Left, Top, its lines TabOffPhysLine's, by MMX's
 * quadwords, 16 bytes read then written, the registers left full.
 */
void
BlitBoxM(void *dst, void *src)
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
			movqld(0, s);
			movqld(1, s + 8);
			s += 16;
			movqst(d + i, 0);
			movqst(d + i + 8, 1);
			i += 16;
		} while (i != 0);
		i = -Width;
		d += pitch;
	} while (--lines != 0);
}
