#include <system/adeline.h>
#include "animtex.h"

enum
{
	Side = 32,		/* the fire's lines and columns */
	Lines = Side + 2,	/* the lines of a work buffer the fire moves through */
	Texline = 256,		/* the bytes of a line of a texture */
	Seedstep = 5137827,	/* the generator's step */
};

/* fire.asm's FireSeed: the generator of the sparks, which the tests set */
U32	FireSeed = 1876351;

/* x rotated left by n bits, as rol does */
static U32
rol(U32 x, U32 n)
{
	n &= 31;
	if (n == 0)
		return x;
	return x<<n | x>>(32 - n);
}

/*
 * Do_Fire is fire.asm Do_Fire: a step of the 32 by 32 fire of TileMap.
 * Two lines of sparks under buff1's first 34, lines 1 to 34 of buff1
 * smoothed into buff2, each pixel the mean of its eight neighbors (the
 * columns wrapping) less one where their sum's two low bits are clear,
 * buff2's lines 1 to 34 back in buff1 a line higher, and on TileMap, a
 * texture of 256 bytes a line, the color of colortable for half each
 * pixel's heat, 31 at most.
 */
void
Do_Fire(U8 *buff1, U8 *buff2, U8 *colortable, U8 *TileMap)
{
	U8 *s, *d;
	U32 seed, sum, heat, n;
	int x, y, l, r;

	d = buff1 + Side*Lines;
	for (n = 2*Side; n > 0; n--) {
		seed = rol(FireSeed, FireSeed>>8);
		FireSeed += Seedstep;
		*d++ = ((seed & 0xffff)*n) & 0x80;
	}

	s = buff1 + Side;
	d = buff2 + Side;
	for (y = 0; y < Lines; y++) {
		for (x = 0; x < Side; x++) {
			l = (x - 1) & (Side - 1);
			r = (x + 1) & (Side - 1);
			sum = s[x-Side] + s[x+Side];
			sum += s[l] + s[l-Side] + s[l+Side];
			sum += s[r] + s[r-Side] + s[r+Side];
			heat = sum >> 3;
			if ((sum & 3) == 0 && heat != 0)
				heat--;
			*d++ = heat;
		}
		s += Side;
	}

	s = buff2 + Side;
	d = buff1;
	for (n = 0; n < Side*Lines; n += 4)
		PokeU32(d+n, PeekU32(s+n));

	s = buff1;
	d = TileMap;
	for (y = 0; y < Side; y++) {
		for (x = 0; x < Side; x++) {
			heat = *s++ >> 1;
			if (heat > 31)
				heat = 31;
			*d++ = colortable[heat];
		}
		d += Texline - Side;
	}
}
