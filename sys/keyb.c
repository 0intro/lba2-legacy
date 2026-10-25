#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <system/adeline.h>
#include <system/initimer.h>
#include <system/keybdos.h>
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
static U32	kbdown[8];	/* a bit for each key the keyboard holds down, by its code */

static int	padholds(U32, int);

/*
 * keybdos.asm KeybHandler's logic, for a byte from port 60h.
 *
 * FIXED: TLBA2C.exe lets go at the keyboard's release a key one of the
 * gamepad's buttons holds, which the button never presses again while
 * it stays down. A key a button holds stays down.
 */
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
			kbdown[i] &= ~bits;
			if (!padholds((U32)code, -1))
				TabKeys[i] = (S32)((U32)TabKeys[i] & ~bits);
		} else {
			Key = code;
			kbdown[i] |= bits;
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

/*
 * FEATURE: the gamepad, with GamePad, as 2.21's SDL driver takes it
 * (sdldriver.cpp): its buttons 0 to 20, the sticks' directions 21 to 28
 * and the triggers 29 and 30 (from sdl.c through replay.c's padin),
 * each a key through one of three tables, the typing's in AsciiMode and
 * DoGameMenu's menus, the menus' while SetPadMenuMode holds them, else
 * the game's, which
 * InitPadKeys builds from the player's map. A key is pressed and let go
 * in TabKeys and Key, or in AsciiMode put in the BIOS's buffer, again
 * every 100 ms after 250 while its button is held. The tables hold the
 * DOS game's keys where the Classic's hold Windows' virtual keys. Taken
 * from the Classic 3.2.4.
 */

enum
{
	Firstrepeat = 250,	/* ms, a held button's first repeat in AsciiMode */
	Repeat = 100,	/* ms, its next */
	Padcode = 0x200,	/* a button's code in the bindings, the game's PAD_KEY */
};

/* the game's table, TLBA2C.exe 0x857778, which InitPadKeys fills */
U32	PadKeyMap[MAX_PAD_BUTTONS];

/* the menus' table, TLBA2C.exe 0x8577f8: A space, B Escape, X Delete, the pad, the sticks and the triggers the arrows */
U32	PadKeyMapMenu[MAX_PAD_BUTTONS] = {
	0x39, 0x01, 0xD3, 0x2A, 0x23, 0x23, 0x01, 0x1C, 0x1C, 0x1D, 0x9D,
	0xC8, 0xD0, 0xCB, 0xCD, 0, 0, 0, 0, 0, 0,
	0xCB, 0xCD, 0xC8, 0xD0, 0xCB, 0xCD, 0xC8, 0xD0, 0xD0, 0xC8,
};

/* the typing's table, TLBA2C.exe 0x857978: A Return, B and Back and Start Escape, X Backspace, the sticks' clicks Return */
U32	PadKeyMapAscii[MAX_PAD_BUTTONS] = {
	0x1C, 0x01, 0x0E, 0, 0x01, 0, 0x01, 0x1C, 0x1C, 0, 0,
	0xC8, 0xD0, 0xCB, 0xCD, 0, 0, 0, 0, 0, 0,
	0xCB, 0xCD, 0xC8, 0xD0, 0xCB, 0xCD, 0xC8, 0xD0, 0xD0, 0xC8,
};

/* whether the menus' table holds, TLBA2C.exe 0x8563c0, as the game starts in its menus */
S32	PadMenuMode = TRUE;

/*
 * FEATURE: the typing's table while DoGameMenu sets PadMenuAscii, as
 * the Classic's DoGameMenu takes it through AsciiMode: A Return, B,
 * Back and Start Escape, X Backspace. Its keys are pressed as the menus'
 * table presses its own, and SDL's text input, which AsciiMode starts
 * and which shows a screen keyboard on some systems, stays off. Taken
 * from the Classic 3.2.4.
 */
S32	PadMenuAscii;

U32	PadButtons;	/* a bit for each button down, TLBA2C.exe 0x8b644c */
S32	LastPadButton;	/* the button last pressed, Padcode and its number, 0 from a release on, TLBA2C.exe 0x8b6448 */
static U32	padkeys[MAX_PAD_BUTTONS];	/* the key each button down took, which its release lets go */
static U32	padheld;	/* a bit for each button down whose key is down in TabKeys */
static U32	repeatkey;	/* the key a held button types again in AsciiMode, 0 for none */
static U32	repeatat;	/* TimerRefHR's at its next */

/*
 * PadMenuKey: 1 for a key the menus' or the typing's table presses,
 * while the one or the other holds with EnableGamepad, so that
 * GetInput64 reads it with the menus' keys too. The port's own.
 */
S32
PadMenuKey(U32 key)
{
	int i;

	if (!EnableGamepad || (!PadMenuMode && PadMenuAscii == 0) || key == 0)
		return 0;
	for (i = 0; i < MAX_PAD_BUTTONS; i++)
		if (PadKeyMapMenu[i] == key || PadKeyMapAscii[i] == key)
			return 1;
	return 0;
}

/* GetPadKey is TLBA2C.exe 0x49e1b0: button n's key, through the table that holds. */
static U32
GetPadKey(int n)
{
	if (n < 0 || n >= MAX_PAD_BUTTONS)
		return 0;
	if (AsciiMode != 0 || PadMenuAscii != 0)
		return PadKeyMapAscii[n];
	if (!PadMenuMode)
		return PadKeyMap[n];
	return PadKeyMapMenu[n];
}

/*
 * ClearPadButtons is the part of TLBA2C.exe 0x489350, ClearInput, that
 * lets every button go, each one's key with it, sdl.c's too, so that a
 * stick held presses its direction again as it moves, as the Classic's
 * does.
 */
void
ClearPadButtons(void)
{
	int n;

	for (n = 0; n < MAX_PAD_BUTTONS; n++)
		if ((PadButtons & (U32)1 << n) != 0)
			PadButton(n, 0);
	repeatkey = 0;
	sdlpadclear();
}

/* the BIOS's word of a key the typing's table holds, as sdl.c's keys give it */
static int
padword(U32 key)
{
	switch (key & 0x7F) {
	case 0x1C:
		return 0x1C0D;
	case 0x01:
		return 0x011B;
	case 0x0E:
		return 0x0E08;
	default:
		return (int)(key & 0x7F) << 8;
	}
}

/* a key of the DOS game's, pressed or let go in TabKeys, one from 256 on left alone, as TLBA2C.exe's PadButton leaves it */
static void
padkey(U32 key, int down)
{
	U32 bit;

	if (KeyOff != 0 || key >= 256)
		return;
	bit = (U32)1 << (key & 31);
	if (down)
		TabKeys[key >> 5] = (S32)((U32)TabKeys[key >> 5] | bit);
	else
		TabKeys[key >> 5] = (S32)((U32)TabKeys[key >> 5] & ~bit);
}

/* Whether a button down other than n holds key down in TabKeys */
static int
padholds(U32 key, int n)
{
	int i;

	for (i = 0; i < MAX_PAD_BUTTONS; i++)
		if (i != n && (padheld & (U32)1 << i) != 0 && padkeys[i] == key)
			return 1;
	return 0;
}

/* Whether the keyboard holds key down */
static int
kbholds(U32 key)
{
	return key < 256 && (kbdown[key >> 5] & (U32)1 << (key & 31)) != 0;
}

/*
 * The key button n took let go: Key 0, the key let go in TabKeys where
 * the press pressed it there, or Key that key where another button down
 * took it.
 *
 * FIXED: TLBA2C.exe lets go a key the keyboard holds too, so that a key
 * held on the keyboard and on the gamepad is seen pressed again at the
 * keyboard's next repeat once the button lets it go. It keeps the key
 * down where another button took it while typing, which leaves it in
 * TabKeys, so that the key stays down once both are up. A key the
 * keyboard or another button holds in TabKeys stays down, and the key
 * goes up as its last holder lets it go.
 */
static void
padrelease(int n)
{
	U32 key, bit;
	int i;

	key = padkeys[n];
	bit = (U32)1 << n;
	padkeys[n] = 0;
	Key = 0;
	for (i = 0; i < MAX_PAD_BUTTONS; i++)
		if (i != n && padkeys[i] == key && (PadButtons & (U32)1 << i) != 0) {
			Key = (S32)key;
			break;
		}
	if (kbholds(key))
		Key = (S32)key;
	else if ((padheld & bit) != 0 && !padholds(key, n))
		padkey(key, 0);
	padheld &= ~bit;
}

/*
 * PadButton is TLBA2C.exe 0x49f940: button n of the gamepad down or up,
 * its key pressed and Key set, or in AsciiMode put in the BIOS's buffer
 * and typed again while held. A button let go lets its key go but where
 * another button down holds the same key.
 *
 * FIXED: TLBA2C.exe lets go at a button's release the key its table
 * gives then, so that a button pressed in one table and let go in
 * another, as a menu opens or the typing starts, leaves its key down
 * and lets another go. The release lets go the key the press took, and
 * a press of a button down that takes another key lets the one before
 * go first.
 */
void
PadButton(int n, int down)
{
	U32 key;

	if (n < 0 || n >= MAX_PAD_BUTTONS)
		return;
	key = GetPadKey(n);
	if (!down) {
		PadButtons &= ~((U32)1 << n);
		repeatkey = 0;
		LastPadButton = 0;
		padrelease(n);
		return;
	}
	if ((PadButtons & (U32)1 << n) != 0 && padkeys[n] != key)
		padrelease(n);
	PadButtons |= (U32)1 << n;
	LastPadButton = n | Padcode;
	padkeys[n] = key;
	Key = (S32)key;
	if (key == 0)
		return;
	if (AsciiMode != 0) {
		repeatat = TimerRefHR + Firstrepeat;
		repeatkey = key;
		biosword(padword(key));
		return;
	}
	padheld |= (U32)1 << n;
	padkey(key, 1);
}

/*
 * GetBindInput is TLBA2C.exe 0x483c70: the code a Controls page binds,
 * after a pump: with pad the first of the gamepad's buttons down,
 * Padcode and its number, and otherwise Escape where Key holds it, then
 * the highest key pressed since the call before, the Windows keys left
 * out, or 0. It reads the DOS game's keys, TabKeys, against its own copy
 * of them, where the Classic reads Windows' virtual keys and keeps that
 * call's presses alone in their array.
 */
S32
GetBindInput(S32 pad)
{
	static U32 before[8];	/* TabKeys at the call before */
	U32 fresh;
	S32 code, r;
	int i;

	pump();
	if (!pad) {
		if (Key == K_ESC)
			return K_ESC;
	} else {
		for (i = 0; i < MAX_PAD_BUTTONS; i++)
			if ((PadButtons & (U32)1 << i) != 0)
				return i | Padcode;
	}
	r = 0;
	for (code = 255; code > 0; code--) {
		fresh = (U32)TabKeys[code >> 5] & ~before[code >> 5] & (U32)1 << (code & 31);
		if (r == 0 && fresh != 0 && code != K_WINDOWS_LEFT && code != K_WINDOWS_RIGHT)
			r = code;
	}
	for (i = 0; i < 8; i++)
		before[i] = (U32)TabKeys[i];
	return r;
}

/* padrepeat is the end of TLBA2C.exe 0x49e4c0, ManageEvents: in AsciiMode the held button's key typed again when due. */
void
padrepeat(void)
{
	if (AsciiMode == 0 || repeatkey == 0 || TimerRefHR < repeatat)
		return;
	biosword(padword(repeatkey));
	repeatat = TimerRefHR + Repeat;
}

/* InitGamepad: SDL's gamepads opened as they come, as TLBA2C.exe 0x49e380, InitVESA, opens them, but in a replay, whose record gives the pad's inputs. */
void
InitGamepad(void)
{
	if (!playing())
		sdlgamepad();
}
