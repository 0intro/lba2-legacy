#include <stdint.h>
#include <string.h>
#include <system/adeline.h>
#include <svga/logphys.h>
#include <svga/initmode.h>
#include <svga/vesa.h>
#include <svga/blitbox.h>
#include <svga/blitbov.h>
#include <svga/copybox.h>
#include <svga/copybov.h>
#include <svga/clrbox.h>
#include <svga/cleabov.h>
#include "dat.h"
#include "fns.h"

/*
 * lib386/svga/vesa.asm's routines, answered as a VESA 2.0 card with a
 * linear frame buffer would answer them: its modes 13h and 101h, the
 * game's, mode 101h's memory vga.vram and the DAC vga.dac, which the
 * port shows (sdl.c). A bank is never switched. A palette changes
 * after the next retrace where PaletteVblVESA asked it to, and
 * VblVESA waits for the retrace as vesa.asm did, by setting color 0
 * black so.
 */

enum
{
	Linearbit = 1<<14,	/* a mode's number asking for its linear frame buffer */
	Waitvbl = 0x80,	/* VESA's function 4F09h waiting for the retrace */
};

typedef struct Mode Mode;

/* a mode of the card, as GetCheckVESAModeInfo found it */
struct Mode
{
	U32	number;
	U32	x, y;
	U32	depth;
	U32	memory;	/* its ModeAttributes' bits 6 and 7: VESA_WINDOWED and VESA_LINEAR */
};

/* the modes in the order DetectVESAMode tries them: 13h, then the card's list */
static const Mode modes[] = {
	{ 0x13, 320, 200, 8, VESA_LINEAR },
	{ 0x101, 640, 480, 8, VESA_LINEAR|VESA_WINDOWED },
};

static VBE_INFO_BLOCK	vbeinfo = {
	{ 'V', 'E', 'S', 'A' }, 0x200, "SDL3", 0, 0, 32, 0x100, "lba2", "VESA 2.0", "1", { 0 }, { 0 },
};

Vga	vga;
U32	VESAMode;
U32	BankSize;
PTR_VOID_FUNC	SwitchBankVESA;
VBE_INFO_BLOCK	*PtrVbeInfoBlock;
PROC_SET_PALETTE	*SetPaletteVESA;

static U32	palettemode;
static U32	desiredmemory;	/* vesa.asm's ModeDesiredMemory and VESAModeMemory */
static U32	modememory;

/* SwitchBankVESA1 is vesa.asm SwitchBankVESA1: no bank to switch. */
void
SwitchBankVESA1(void)
{
}

void
SwitchBankVESA2(void)
{
}

void
SwitchBankVESA2Sel(void)
{
}

/* n colors from start, 8-bit values cut to the DAC's 6 bits, after the retrace if asked */
static void
setdac(const U8 *pal, S32 start, S32 n)
{
	S32 i;

	if (n == 0)
		return;
	if (palettemode & Waitvbl)
		vsync();
	for (i = 0; i < n; i++) {
		vga.dac[(start + i) & 255][0] = pal[3*i] >> 2;
		vga.dac[(start + i) & 255][1] = pal[3*i + 1] >> 2;
		vga.dac[(start + i) & 255][2] = pal[3*i + 2] >> 2;
	}
	pump();
}

/* SetPaletteVESA1 is vesa.asm SetPaletteVESA1: n colors from start, of pal's 8-bit triples. */
void
SetPaletteVESA1(void *pal, S32 start, S32 n)
{
	setdac(pal, start, n);
}

void
SetPaletteVESA2(void *pal, S32 start, S32 n)
{
	setdac(pal, start, n);
}

void
SetPaletteDirect(void *pal, S32 start, S32 n)
{
	setdac(pal, start, n);
}

/* SetPaletteOneVESA is vesa.asm SetPaletteOneVESA: one color through SetPaletteVESA. */
void
SetPaletteOneVESA(S32 col, S32 red, S32 green, S32 blue)
{
	U8 c[3];

	c[0] = (U8)red;
	c[1] = (U8)green;
	c[2] = (U8)blue;
	SetPaletteVESA(c, col, 1);
}

/* VblVESA is vesa.asm VblVESA: color 0 set black after the retrace. */
void
VblVESA(void)
{
	static const U8 black[3];
	U32 mode;

	mode = palettemode;
	palettemode = Waitvbl;
	SetPaletteVESA((void*)black, 0, 1);
	palettemode = mode;
}

/* PaletteVblVESA is vesa.asm PaletteVblVESA: whether palettes wait for the retrace. */
void
PaletteVblVESA(S32 b)
{
	palettemode = b ? Waitvbl : 0;
}

/* InitVESA is vesa.asm InitVESA: the card found, VESA 2.0. */
S32
InitVESA(void)
{
	PtrVbeInfoBlock = &vbeinfo;
	return 1;
}

void
EndVESA(void)
{
}

/* ScanVESAModes is vesa.asm ScanVESAModes: each mode of the card to callback. */
void
ScanVESAModes(MODE_CALLBACK *callback)
{
	size_t i;

	for (i = 0; i < nelem(modes); i++)
		callback(modes[i].x, modes[i].y, modes[i].depth, (S32)(modes[i].memory << 6 | 0x11), 1);
}

/*
 * DetectVESAMode is vesa.asm DetectVESAMode: the smallest mode at the
 * depth that holds ResX by ResY and offers Memory (0 for either), a
 * linear one among equals, the exact size ending the search where it is
 * linear or windowed alone is asked. -1 for none.
 */
S32
DetectVESAMode(U32 ResX, U32 ResY, U32 Depth, U32 Memory)
{
	U32 want, area, last, mem;
	size_t i;

	desiredmemory = Memory & 3;
	if (desiredmemory == 0)
		desiredmemory = 3;
	ModeDesiredX = ResX;
	ModeDesiredY = ResY;
	ModeDesiredDepth = Depth;
	want = ResX * ResY;
	VESAMode = (U32)-1;
	ModeResX = 0x7fff;
	ModeResY = 0x7fff;
	modememory = 0;
	for (i = 0; i < nelem(modes); i++) {
		if (modes[i].depth != Depth || modes[i].x < ResX || modes[i].y < ResY)
			continue;
		mem = modes[i].memory & desiredmemory;
		if (mem == 0)
			continue;
		area = modes[i].x * modes[i].y;
		last = ModeResX * ModeResY;
		if ((S32)area > (S32)last)
			continue;
		if (area == last && (mem & VESA_LINEAR) == 0)
			continue;
		ModeResX = modes[i].x;
		ModeResY = modes[i].y;
		VESAMode = modes[i].number;
		modememory = mem;
		if (area != want || modes[i].number == 0x13)
			continue;
		if ((mem & VESA_LINEAR) != 0 || desiredmemory == VESA_WINDOWED)
			break;
	}
	VESAMode |= (modememory & VESA_LINEAR) << 13;
	return (S32)VESAMode;
}

/*
 * InitVESAMode is vesa.asm InitVESAMode: the mode set, its frame buffer
 * linear, its lines and its memory in the globals. -1 for a mode the card
 * lacks.
 */
S32
InitVESAMode(U32 Mode)
{
	size_t i;

	if (Mode == (U32)-1)
		return -1;
	if (PtrVbeInfoBlock == NULL)
		InitVESA();
	for (i = 0; i < nelem(modes); i++)
		if (modes[i].number == (Mode & ~(U32)Linearbit))
			break;
	if (i == nelem(modes))
		return -1;
	VESAMode = Mode;
	BytesScanLine = modes[i].x;
	ModeResX = modes[i].x;
	ModeResY = modes[i].y;
	ModePages = 1;
	PhysHard = vga.vram;
	Phys = vga.vram;
	SetPaletteVESA = SetPaletteVESA2;
	ModeMemory = 2;
	return (S32)VESAMode;
}

/* DetectInitVESAMode is vesa.asm DetectInitVESAMode. */
S32
DetectInitVESAMode(U32 ResX, U32 ResY, U32 Depth, U32 Memory)
{
	return InitVESAMode((U32)DetectVESAMode(ResX, ResY, Depth, Memory));
}

/*
 * FEATURE: SetFullScreen is TLBA2C.exe 0x49fab0: the window on the whole
 * display or in a window (sdlfullscreen), as FullScreen says, the
 * screen shown again whole, the flag given back as it came. Taken from
 * the Classic 3.2.4.
 */
int32_t
SetFullScreen(int32_t flag)
{
	sdlfullscreen(flag != 0);
	return flag;
}

/* GetLastVESAMode and ResetLastVESAMode kept and put back DOS's text mode: the window stays. */
void
GetLastVESAMode(void)
{
}

void
ResetLastVESAMode(void)
{
}

/*
 * The forms of blitbov.asm, copybov.asm and cleabov.asm that write
 * through VESA's window and switch its bank, which the port's card,
 * linear, never gives their dispatchers: here the window holds the
 * whole buffer, and each does what its linear form does.
 */
void
BlitBoxVESAI(void *dst, void *src)
{
	BlitBoxI(dst, src);
}

void
BlitBoxVESAF(void *dst, void *src)
{
	BlitBoxF(dst, src);
}

void
BlitBoxVESAM(void *dst, void *src)
{
	BlitBoxM(dst, src);
}

void
CopyBoxVESAI(void *dst, void *src, U32 *TabOffDst, T_BOX *box)
{
	CopyBoxI(dst, src, TabOffDst, box);
}

void
CopyBoxVESAF(void *dst, void *src, U32 *TabOffDst, T_BOX *box)
{
	CopyBoxF(dst, src, TabOffDst, box);
}

void
CopyBoxVESAM(void *dst, void *src, U32 *TabOffDst, T_BOX *box)
{
	CopyBoxM(dst, src, TabOffDst, box);
}

void
ClearBoxVESAI(void *dst, U32 *TabOffDst, T_BOX *box)
{
	ClearBoxI(dst, TabOffDst, box);
}

void
ClearBoxVESAF(void *dst, U32 *TabOffDst, T_BOX *box)
{
	ClearBoxF(dst, TabOffDst, box);
}

void
ClearBoxVESAM(void *dst, U32 *TabOffDst, T_BOX *box)
{
	ClearBoxM(dst, TabOffDst, box);
}
