#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <system/adeline.h>
#include "dat.h"
#include "fns.h"

/*
 * lib386/system/keybdos.asm's keyboard, its data and its handler's
 * logic, for each byte the keyboard sends (xtcode, from sdl.c): the map
 * of the keys down, the last key, and Ctrl+Alt+Del's end. The handler
 * chained to the BIOS's while AsciiMode was set, which kept the words
 * GetAscii reads: here sdl.c gives them (biosword). initkeyb.c's
 * InitKeyboard and ClearKeyboard install nothing. PatchExtended is the
 * assembly's patch site, the bytes of "and cl, imm8", its third the
 * immediate that AllowExtendedKeyb sets to 80h, so that an extended key
 * has its own place in the map: keybdos.h declares it a byte for
 * Watcom's builds and the four bytes for the port's.
 */

enum
{
	Nbios = 15,	/* the keys the BIOS's buffer holds */
	Extended = 0xE0,	/* the code before an extended key's */
	Shift = 0x2A,
	Delete = 0x53,
};

U32	KeybDataStart;
volatile S32	TabKeys[8];	/* a bit for each key down, by its code */
U32	Stack;
volatile S32	Key;	/* the last key pressed, 0 once one is released */
S32	KeyOff;	/* the map left as it is while set */
S32	AsciiMode;	/* the keys to the BIOS's buffer while set */
U32	Old_PM09_Off;
U32	Old_PM09_Sel;
U8	FlagExtendScan;	/* 80h after E0 */
U32	KeybDataEnd;
U32	KeybCodeStart;
U32	KeybCodeEnd;
U8	PatchExtended[4];	/* "and cl, imm8": its immediate at 2 */

static uint16_t	bios[Nbios];
static int	nbios;

/* keybdos.asm KeybHandler's logic, for a byte from port 60h */
void
xtcode(int b)
{
	U32 bits;
	S32 code, i;
	U8 ext;

	if (KeyOff != 0)
		return;
	if (b == Extended) {
		FlagExtendScan = 0x80;
		return;
	}
	code = b & 0x7F;
	ext = FlagExtendScan;
	FlagExtendScan = 0;
	if (code != Shift || ext == 0) {
		code |= ext & PatchExtended[2];
		i = code >> 5;
		bits = (U32)1 << (code & 31);
		if (b & 0x80) {
			Key = 0;
			TabKeys[i] = (S32)((U32)TabKeys[i] & ~bits);
		} else {
			Key = code;
			TabKeys[i] = (S32)((U32)TabKeys[i] | bits);
		}
	}
	if ((TabKeys[Delete >> 5] & 1<<(Delete & 31)) != 0
	&& (TabKeys[0] & 0x20000000) != 0 && (TabKeys[1] & 0x01000000) != 0)
		exit(0);
}

/* A word for the BIOS's buffer, scan code and character, while AsciiMode asks for them, its 15 at most. */
void
biosword(int w)
{
	if (AsciiMode == 0 || nbios == Nbios)
		return;
	bios[nbios++] = (uint16_t)w;
}

/* GetAscii is keybdos.asm GetAscii: the BIOS's next word, 0 for none. */
S32
GetAscii(void)
{
	S32 w;

	pump();
	if (nbios == 0)
		return 0;
	w = bios[0];
	memmove(bios, bios + 1, (nbios - 1) * sizeof bios[0]);
	nbios--;
	return w;
}

/* ClearAsciiBuffer is keybdos.asm ClearAsciiBuffer: the BIOS's buffer emptied. */
S32
ClearAsciiBuffer(void)
{
	pump();
	nbios = 0;
	return 0;
}

/* InitKeyboard is initkeyb.c's: nothing to install. */
void
InitKeyboard(void)
{
}

void
ClearKeyboard(void)
{
}
