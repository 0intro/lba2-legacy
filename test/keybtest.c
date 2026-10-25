#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <system/adeline.h>
#include <system/keybdos.h>
#include "../sys/dat.h"
#include "../sys/fns.h"

#undef main	/* compat.h's, which names the game's lbamain */

/*
 * keybtest: sys/keyb.c's gamepad, each button's key through the table
 * that holds, held to what each press and release must give.
 *
 *	keybtest
 *
 * A button pressed and let go in the game's table, two buttons on one
 * key, a button pressed in the game's table and let go in the menus'
 * and in the typing's, a button pressed again in the other table, the
 * typing's words and their repeats in AsciiMode, a button pressed in
 * the typing's table and let go in the game's, and a button let go
 * after ClearInput: each key down in TabKeys, Key, and the BIOS's words
 * as each must be, the keyboard's keys left as they are, the key a
 * button's table gives at its release among them, and the button last
 * pressed, LastPadButton. A key held on the keyboard and by a button
 * stays down until both let it go, whichever goes first, one a button
 * took while typing goes up with the button that holds it, ClearInput
 * lets the buttons' keys go and leaves the keyboard's, and a key from
 * 256 on leaves TabKeys as it was. Then GetBindInput, a Controls page's binding:
 * a button down on the gamepad's page, Escape and each key's press once
 * on the keys' page, the Windows keys left out. Each failure is a line,
 * and keybtest exits 1 after any.
 */

enum
{
	A = 0,	/* the gamepad's codes */
	B = 1,
	X = 2,
	Start = 6,
	Kesc = 0x01,	/* the DOS game's keys */
	Kbackspace = 0x0E,
	Kreturn = 0x1C,
	Kctrl = 0x1D,
	Ka = 0x1E,
	Kspace = 0x39,
	Kf10 = 0x44,
	Kwinleft = 0xDB,	/* the left Windows key, E0 5B */
};

volatile U32	TimerRefHR;	/* timerdos.c's, which keybtest leaves out */

static int	cleared;	/* sdlpadclear's calls */
static int	failed;

/* What keyb.c calls of the port, which the test leaves as it is. */
void
pump(void)
{
}

/* sys/compat.h names exit portexit: here exit is the C library's. */
#undef exit
void
portexit(int status)
{
	exit(status);
}

void
sdlgamepad(void)
{
}

int
playing(void)
{
	return 0;
}

void
sdlpadclear(void)
{
	cleared++;
}

static int
down(int key)
{
	return (TabKeys[key >> 5] >> (key & 31) & 1) != 0;
}

/* The key down or up in TabKeys, as want says. */
static void
keyis(char *what, int key, int want)
{
	if (down(key) == want)
		return;
	failed = 1;
	printf("keybtest: %s: key %#x %s, want %s\n", what, key,
		down(key) ? "down" : "up", want ? "down" : "up");
}

static void
lastpad(char *what, int want)
{
	if (LastPadButton == want)
		return;
	failed = 1;
	printf("keybtest: %s: LastPadButton %#x, want %#x\n", what, (unsigned)LastPadButton, (unsigned)want);
}

static void
bind(char *what, int pad, int want)
{
	int got;

	got = GetBindInput(pad);
	if (got == want)
		return;
	failed = 1;
	printf("keybtest: %s: GetBindInput %#x, want %#x\n", what, (unsigned)got, (unsigned)want);
}

static void
lastkey(char *what, int want)
{
	if (Key == want)
		return;
	failed = 1;
	printf("keybtest: %s: Key %#x, want %#x\n", what, (unsigned)Key, (unsigned)want);
}

/* The BIOS's words, each of want, -1 its end, and no other. */
static void
words(char *what, const int *want)
{
	int i, w;

	for (i = 0; want[i] >= 0; i++) {
		w = GetAscii();
		if (w != want[i]) {
			failed = 1;
			printf("keybtest: %s: word %d %#x, want %#x\n", what, i, (unsigned)w, (unsigned)want[i]);
			return;
		}
	}
	w = GetAscii();
	if (w != 0) {
		failed = 1;
		printf("keybtest: %s: word %d %#x, want none\n", what, i, (unsigned)w);
	}
}

/* The keyboard's key down or up, as keyb.c's handler takes its byte. */
static void
keyboard(int key, int isdown)
{
	xtcode(isdown ? key : key | 0x80);
}

/* The game's ClearInput: the gamepad's buttons let go, each with its key. */
static void
clearinput(void)
{
	ClearPadButtons();
}

/* Whether TabKeys holds the keys of want, each word as it says. */
static void
tabis(char *what, const U32 *want)
{
	int i;

	for (i = 0; i < 8; i++)
		if ((U32)TabKeys[i] != want[i]) {
			failed = 1;
			printf("keybtest: %s: TabKeys[%d] %#x, want %#x\n", what, i, (unsigned)TabKeys[i], (unsigned)want[i]);
		}
}

int
main(void)
{
	static const int none[] = {-1};

	AllowExtendedKeyb();	/* an extended key in its own place, as the game asks at its start */
	PadKeyMap[A] = Ka;
	PadKeyMap[B] = Kctrl;
	PadKeyMap[X] = Ka;
	PadKeyMap[Start] = Kf10;
	PadMenuMode = FALSE;
	AsciiMode = 0;

	PadButton(A, 1);
	keyis("A down in the game's table", Ka, 1);
	lastkey("A down in the game's table", Ka);
	lastpad("A down", 0x200 | A);
	PadButton(A, 0);
	keyis("A up in the game's table", Ka, 0);
	lastkey("A up in the game's table", 0);
	lastpad("A up", 0);

	PadButton(A, 1);
	PadButton(X, 1);
	PadButton(A, 0);
	keyis("A up, X down on its key", Ka, 1);
	lastkey("A up, X down on its key", Ka);
	PadButton(X, 0);
	keyis("X up, the key's last", Ka, 0);
	lastkey("X up, the key's last", 0);

	keyboard(Kesc, 1);
	PadButton(Start, 1);
	PadMenuMode = TRUE;
	PadButton(Start, 0);
	keyis("Start down in the game's table, up in the menus'", Kf10, 0);
	keyis("the keyboard's Escape, the menus' key of Start", Kesc, 1);
	keyboard(Kesc, 0);

	PadButton(Start, 1);
	keyis("Start down in the menus' table", Kesc, 1);
	PadMenuMode = FALSE;
	PadButton(Start, 1);
	keyis("Start down again in the game's table, its key before", Kesc, 0);
	keyis("Start down again in the game's table", Kf10, 1);
	PadButton(Start, 0);
	keyis("Start up after its press again", Kf10, 0);

	PadButton(B, 1);
	AsciiMode = 1;
	PadButton(B, 0);
	keyis("B down in the game's table, up while typing", Kctrl, 0);
	words("B up while typing", none);

	TimerRefHR = 1000;
	PadButton(A, 1);
	keyis("A down while typing", Kreturn, 0);
	lastkey("A down while typing", Kreturn);
	TimerRefHR += 249;
	padrepeat();
	words("A down while typing, 249 ms", (const int[]){0x1C0D, -1});
	TimerRefHR += 1;
	padrepeat();
	TimerRefHR += 99;
	padrepeat();
	TimerRefHR += 1;
	padrepeat();
	words("A held 350 ms while typing", (const int[]){0x1C0D, 0x1C0D, -1});
	PadButton(A, 0);
	TimerRefHR += 1000;
	padrepeat();
	words("A up while typing", none);
	lastkey("A up while typing", 0);

	PadButton(X, 1);
	words("X down while typing", (const int[]){0x0E08, -1});
	keyis("X down while typing", Kbackspace, 0);
	AsciiMode = 0;
	keyboard(Ka, 1);
	keyboard(Kbackspace, 1);
	PadButton(X, 0);
	keyis("X down while typing, up in the game's table, the keyboard's key of X", Ka, 1);
	keyis("X down while typing, up in the game's table, the keyboard's Backspace", Kbackspace, 1);
	keyboard(Ka, 0);
	keyboard(Kbackspace, 0);

	cleared = 0;
	PadButton(A, 1);
	clearinput();
	if (cleared != 1) {
		failed = 1;
		printf("keybtest: ClearPadButtons: sdlpadclear called %d times, want 1\n", cleared);
	}
	keyis("A down, ClearInput", Ka, 0);
	keyboard(Ka, 1);
	PadButton(A, 0);
	keyis("A down, ClearInput, the keyboard's key, A up", Ka, 1);
	keyboard(Ka, 0);

	keyboard(Kspace, 1);
	PadButton(A, 1);
	clearinput();
	keyis("the keyboard's Space and A down, ClearInput: Space", Kspace, 1);
	keyis("the keyboard's Space and A down, ClearInput: A's key", Ka, 0);
	keyboard(Kspace, 0);

	keyboard(Ka, 1);
	PadButton(A, 1);
	keyboard(Ka, 0);
	keyis("the keyboard's key and A down, the keyboard up", Ka, 1);
	PadButton(A, 0);
	keyis("the keyboard's key and A down, the keyboard up, A up", Ka, 0);
	PadButton(A, 1);
	keyboard(Ka, 1);
	PadButton(A, 0);
	keyis("A and the keyboard's key down, A up", Ka, 1);
	lastkey("A and the keyboard's key down, A up", Ka);
	keyboard(Ka, 0);
	keyis("A and the keyboard's key down, A up, the keyboard up", Ka, 0);

	PadKeyMap[B] = Kreturn;
	PadButton(B, 1);
	AsciiMode = 1;
	PadButton(A, 1);
	words("B down, A down while typing", (const int[]){0x1C0D, -1});
	AsciiMode = 0;
	PadButton(B, 0);
	keyis("B down, A down while typing on its key, B up", Kreturn, 0);
	PadButton(A, 0);
	keyis("B down, A down while typing on its key, both up", Kreturn, 0);
	PadKeyMap[B] = Kctrl;

	PadKeyMap[Start] = 0x2FF;
	PadButton(Start, 1);
	tabis("a key from 256 on, its button down", (const U32[8]){0});
	PadButton(Start, 0);
	tabis("a key from 256 on, its button up", (const U32[8]){0});
	PadKeyMap[Start] = Kf10;

	PadButton(X, 1);
	bind("X down on the gamepad's page", 1, 0x200 | X);
	PadButton(X, 0);
	bind("the gamepad's page, nothing down", 1, 0);
	keyboard(Kesc, 1);
	bind("Escape on the keys' page", 0, Kesc);
	keyboard(Kesc, 0);
	keyboard(Ka, 1);
	bind("A's key pressed", 0, Ka);
	bind("A's key held", 0, 0);
	keyboard(Ka, 0);
	keyboard(Kwinleft & 0x7F, 1);
	bind("the left Windows key's base, its code alone", 0, Kwinleft & 0x7F);
	keyboard(Kwinleft & 0x7F, 0);
	keyboard(0xE0, 1);
	keyboard(Kwinleft & 0x7F, 1);
	bind("the left Windows key", 0, 0);
	keyboard(0xE0, 1);
	keyboard(Kwinleft & 0x7F, 0);

	if (!failed)
		printf("keybtest: ok\n");
	return failed;
}
