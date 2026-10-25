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
 * onto dst at Left, Top, its lines TabOffPhysLine's, by 64-bit integers
 * through the 387.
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
	/*
	 * FIXED: LBA2.DOS and LBA2.EXE copy 8 bytes at a time through fld
	 * and fstp of doubles, where a load quiets a signaling NaN, so that
	 * 8 bytes that read as one come out changed. The assembly and the C
	 * copy them through fild and fistp of 64-bit integers, which keep
	 * every bit.
	 */
	do {
		do {
			fild64((const int64_t*)s);
			fistp64((int64_t*)(d + i));
			fild64((const int64_t*)(s + 8));
			s += 16;
			fistp64((int64_t*)(d + i + 8));
			i += 16;
		} while (i != 0);
		i = -Width;
		d += pitch;
	} while (--lines != 0);
}
