#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <system/adeline.h>
#include <system/exit.h>
#include <system/deffile.h>
#include <system/timerdos.h>
#include <svga/logphys.h>
#include <svga/initmode.h>
#include <svga/clip.h>
#include <svga/dirtybox.h>
#include <polygon/poly.h>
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
	Widemode = 0x1FF,	/* the port's mode of Wide_X by 480 */
	Nareas = 8,	/* the areas pushed, at most */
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

/*
 * the modes in the order DetectVESAMode tries them: 13h, then the
 * card's list, the last of which, of the port's own, is Wide_X by 480
 * where Wide_X passes 640 (wideinit) and none otherwise, 0 wide
 */
static Mode modes[] = {
	{ 0x13, 320, 200, 8, VESA_LINEAR },
	{ 0x101, 640, 480, 8, VESA_LINEAR|VESA_WINDOWED },
	{ Widemode, 0, 480, 8, VESA_LINEAR },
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
		if (modes[i].x != 0)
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
		if (modes[i].x == 0 || modes[i].depth != Depth || modes[i].x < ResX || modes[i].y < ResY)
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
		if (modes[i].x != 0 && modes[i].number == (Mode & ~(U32)Linearbit))
			break;
	if (i == nelem(modes))
		return -1;
	VESAMode = Mode;
	BytesScanLine = modes[i].x;
	ModeResX = modes[i].x;
	ModeResY = modes[i].y;
	if (modes[i].y == Vgah)
		Screen_X = (int32_t)modes[i].x;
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

/*
 * FEATURE: SetSmoothScaling, lba2.cfg's SmoothScaling, 1 where the key
 * is missing (sys.c's readplatform): the screen scaled bilinearly
 * where flag is set and in pixel art otherwise (sdlfilter), the flag
 * given back. Taken from the Classic 3.2.4.
 */
int32_t
SetSmoothScaling(int32_t flag)
{
	sdlfilter(flag != 0);
	return flag;
}

/*
 * FEATURE: the wide screen, lba2.cfg's WideScreen: the screen 480
 * lines high and Screen_X wide, 640 or Wide_X, the display's shape, the
 * scene across it and the interface in a window of 640x480 in its
 * middle. The library starts a line at its buffer plus TabOffLine[y]
 * and goes from one to the next by TabOffLine[1], so the window is a
 * place in the buffers: the game draws in one of two areas, the screen
 * (pushscreen), where Log, Screen, BufSpeak and Phys are their
 * buffers, or the window (pushwindow, the default), where they lie X
 * bytes into them, X the window's place, FENETRE_X, so that 1997's
 * coordinates draw there. Lines go Screen_X apart in both. ScreenAux,
 * copied whole or held as scratch, and the z-buffer, which the fillers
 * address by a pixel's place in Log, stay where they are. The clip
 * window keeps its area's width, as 1997 keeps its own, and a clip
 * across the area's width spans the other's, another moving by X, held
 * to the area. The port's own.
 */
int32_t	Wide_X = Vgaw;
int32_t	Screen_X = Vgaw;

/*
 * the wide screen where lba2.cfg's WideScreen is 1, the default, and
 * 640x480 with 0 (sys.c's readplatform)
 */
int32_t	WideScreen;
int32_t	FlagIntegerScaling;	/* lba2.cfg's IntegerScaling: the screen scaled by whole multiples */

/*
 * DesiredDisplayNum is TLBA2C.exe 0x8ba4b8: the display the window
 * opens on, the nth of SDL's from 0, 0 when the key is missing, as the
 * Classic's ReadVideoSettings takes it.
 */
int32_t	DesiredDisplayNum;
static int32_t	areax;	/* the area's place on the screen: 0, or the window's */
static int32_t	areas[Nareas];	/* the places pushed */
static int	nareas;
static U8	*bufspeak;	/* BufSpeak's buffer, as Log's is MemoLog, Screen's MemoScreen and Phys's PhysHard */

extern U8	*BufSpeak;
extern U8	*ScreenAux;
extern void	ShadeBoxBlk(S32, S32, S32, S32, S32);

/*
 * wideinit: the widest screen of the run, of a display dw by dh, and the
 * card's memory and mode for it, made before the game asks for its own.
 */
void
wideinit(int dw, int dh)
{
	Wide_X = screenwidth(dw, dh);
	vga.vram = calloc((size_t)Wide_X*Vgah, 1);
	if (vga.vram == NULL)
		fatal("no memory for a screen of %dx%d", (int)Wide_X, Vgah);
	if (Wide_X > Vgaw)
		modes[nelem(modes) - 1].x = (U32)Wide_X;
}

/* a span lo to hi of an area ow wide, moved by d into an area w wide */
static void
movespan(S32 *lo, S32 *hi, int32_t d, int32_t ow, int32_t w)
{
	if (*lo <= 0 && *hi >= ow - 1) {
		*lo = 0;
		*hi = w - 1;
		return;
	}
	*lo -= d;
	*hi -= d;
	if (*lo < 0)
		*lo = 0;
	if (*hi > w - 1)
		*hi = w - 1;
}

/* setarea: the area at x on the screen made the current: its buffers, its width, its clips */
static void
setarea(int32_t x)
{
	int32_t d, ow, w;

	if (x == areax)
		return;
	d = x - areax;
	ow = (int32_t)ModeResX;
	w = x == 0 ? Screen_X : LARGEUR_FENETRE;
	Log = (U8*)MemoLog + x;
	Screen = (U8*)MemoScreen + x;
	BufSpeak = bufspeak + x;
	Phys = (U8*)PhysHard + x;
	areax = x;
	ModeResX = (U32)w;
	ClipWindowXMin = 0;
	ClipWindowXMax = w - 1;
	MemoClipWindowXMin = 0;
	MemoClipWindowXMax = w - 1;
	movespan(&ClipXMin, &ClipXMax, d, ow, w);
	movespan(&MemoClipXMin, &MemoClipXMax, d, ow, w);
}

static void
pusharea(int32_t x)
{
	if (nareas == Nareas)
		fatal("areas pushed past %d", Nareas);
	areas[nareas++] = areax;
	setarea(x);
}

/* pushscreen: the screen's area, till poparea */
void
pushscreen(void)
{
	pusharea(0);
}

/* pushwindow: the window's area, till poparea */
void
pushwindow(void)
{
	pusharea(FENETRE_X);
}

/* poparea: the area before the last push */
void
poparea(void)
{
	if (nareas == 0)
		fatal("an area popped with none pushed");
	setarea(areas[--nareas]);
}

/*
 * screenbase: the buffer p is, where p is Log, Screen, BufSpeak or Phys
 * in the window, p itself otherwise: CopyScreen copies the whole screen
 * from the buffers.
 */
void*
screenbase(void *p)
{
	if (areax != 0 && (p == Log || p == Screen || p == (void*)BufSpeak || p == Phys))
		return (U8*)p - areax;
	return p;
}

/*
 * boxscreen: a box's x0 to x1 in the current area made the screen's
 * (dirtybox.c's CheckClip): in the window, one from 0 or less to
 * ModeDesiredX-1 or more is 1997's whole screen and spans the screen,
 * another moves by the window's place.
 */
void
boxscreen(int32_t *x0, int32_t *x1)
{
	if (areax == 0)
		return;
	if (*x0 <= 0 && *x1 >= (int32_t)ModeDesiredX - 1) {
		*x0 = 0;
		*x1 = Screen_X - 1;
		return;
	}
	*x0 += areax;
	*x1 += areax;
}

/*
 * setwidth: the screen w wide: its lines, the library's tables and the
 * fillers' pitch, the box clip, the clips, the window in its middle.
 */
static void
setwidth(int32_t w)
{
	int32_t ow;
	S32 i;

	if (bufspeak == NULL)
		bufspeak = BufSpeak;
	setarea(0);
	ow = Screen_X;
	Screen_X = w;
	ModeDesiredX = (U32)w;
	BytesScanLine = (U32)w;
	ModeDesiredSize = (U32)w*Vgah;
	ModeResX = (U32)w;
	for (i = 0; i < MAX_SCREEN_Y_RES; i++) {
		TabOffLine[i] = (U32)(i*w);
		TabOffPhysLine[i] = (U32)(i*w);
	}
	SetScreenPitch(TabOffLine);
	ClipWindowXMin = 0;
	ClipWindowXMax = w - 1;
	MemoClipWindowXMin = 0;
	MemoClipWindowXMax = w - 1;
	movespan(&ClipXMin, &ClipXMax, 0, ow, w);
	movespan(&MemoClipXMin, &MemoClipXMax, 0, ow, w);
	BoxChangeClip(0, 0, w - 1, Vgah - 1, FALSE);
	setarea(FENETRE_X);
}

/*
 * SetWideScreen: the screen Wide_X wide where flag is set, 640 wide
 * otherwise, and the window at its first size for it, the flag given
 * back as it came, as SetFullScreen gives its own.
 */
int32_t
SetWideScreen(int32_t flag)
{
	setwidth(flag ? Wide_X : Vgaw);
	sdlsize();
	return flag;
}

/*
 * windowpicture: a picture of 640x480 loaded whole at p, a buffer of the
 * screen, put in the window's place there, black around it, its lines
 * moved from the last, which go the furthest.
 */
void
windowpicture(void *p)
{
	U8 *raw, *b;
	int32_t x, i;

	if (Screen_X == LARGEUR_FENETRE)
		return;
	raw = p;
	b = screenbase(p);
	x = FENETRE_X;
	for (i = Vgah - 1; i >= 0; i--) {
		memmove(b + i*Screen_X + x, raw + i*LARGEUR_FENETRE, LARGEUR_FENETRE);
		memset(b + i*Screen_X, 0, (size_t)x);
		memset(b + i*Screen_X + x + LARGEUR_FENETRE, 0, (size_t)(Screen_X - x - LARGEUR_FENETRE));
	}
}

/*
 * the window's 640x480 of b, a buffer of the screen ow wide, laid out
 * 640 bytes a line from b, the first line first, which moves the least
 */
static void
compact(U8 *b, int32_t ow)
{
	int32_t x, i;

	x = (ow - LARGEUR_FENETRE)/2;
	for (i = 0; i < Vgah; i++)
		memmove(b + i*LARGEUR_FENETRE, b + i*ow + x, LARGEUR_FENETRE);
}

/*
 * ToggleWideScreen: Widescreen display's choice, the screen's width
 * moved at once, the window's 640x480 of Log, Screen and ScreenAux laid
 * out again at the new width, black around, which the menu draws on and
 * RestoreScreen takes back, the boxes dropped, the timer held, and
 * WideScreen written to lba2.cfg at once, as ToggleFullScreen writes
 * its key.
 */
void
ToggleWideScreen(void)
{
	int32_t ow;

	SaveTimer();
	ow = Screen_X;
	compact(MemoLog, ow);
	compact(MemoScreen, ow);
	compact(ScreenAux, ow);
	BoxReset();
	WideScreen = SetWideScreen(!WideScreen);
	windowpicture(MemoLog);
	windowpicture(MemoScreen);
	windowpicture(ScreenAux);
	if (DefFileBufferInit(PathConfigFile, NULL, 0))
		DefFileBufferWriteValue("WideScreen", WideScreen);
	RestoreTimer();
}

/* shadescreen: the whole screen shaded by lvl, where 1997 shades its 640x480 under a menu */
void
shadescreen(int32_t lvl)
{
	pushscreen();
	ShadeBoxBlk(0, 0, Screen_X - 1, Vgah - 1, lvl);
	poparea();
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
