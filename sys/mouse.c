#include <stdint.h>
#include <system/adeline.h>
#include <system/exit.h>
#include <svga/logphys.h>
#include <svga/initmode.h>
#include <svga/dirtybox.h>
#include <svga/inimouse.h>
#include <svga/mouse.h>
#include "dat.h"
#include "fns.h"

/*
 * lib386/svga/inimouse.c's and mousedos.c's mouse, whose driver (INT
 * 33h) the port answers from SDL's (mousemoved, mousebutton) once
 * InitMouse installed its handler, which the 1997 game never asks for:
 * the cursor's place in the box SetMouseBox sets, as the driver's
 * handler gave it to MouseX and MouseY, the buttons in Click, and the
 * motion in mickeys, which GetMouseDep reads, at the driver's mickeys for
 * 8 pixels (SetMouseSpeed).
 */

volatile S32	Click;
volatile S32	MouseX;
volatile S32	MouseY;
S32	MouseXDep;
S32	MouseYDep;
S32	FlagMouse;

extern U8	BinGphMouse;

static S32	installed;
static S32	lastflag;
static S32	x0 = 0, y0 = 0, x1 = Vgaw - 1, y1 = Vgah - 1;	/* the box, in pixels */
static S32	ratiox = 8, ratioy = 16;	/* the driver's mickeys for 8 pixels */
static int32_t	mickx, micky;	/* the motion since GetMouseDep, in eighths of a mickey */

static S32
clamp(S32 v, S32 lo, S32 hi)
{
	if (v < lo)
		return lo;
	if (v > hi)
		return hi;
	return v;
}

/* The cursor at x and y of the screen, moved by dx and dy pixels. */
void
mousemoved(int x, int y, int dx, int dy)
{
	if (!installed)
		return;
	MouseX = clamp(x, x0, x1);
	MouseY = clamp(y, y0, y1);
	mickx += dx * ratiox;
	micky += dy * ratioy;
}

/* A button, 1 the left and 2 the right, down or up. */
void
mousebutton(int b, int down)
{
	if (b == 0 || !installed)
		return;
	if (down)
		Click |= b;
	else
		Click &= ~b;
}

/* InitMouse is inimouse.c's InitMouse for DOS: the driver's state and the game's cursor. */
void
InitMouse(void)
{
	SetMouseBox(0, 0, ModeDesiredX, ModeDesiredY);
	SetMouseSpeed(4, 4);
	GphSprite = &BinGphMouse;
	DefSprite = 0;
	Click = 0;
	UpdateMouseRes();
	RegisterInitClear(InitMouse, ClearMouse);
	FlagMouse = lastflag;
	installed = 1;
}

void
ClearMouse(void)
{
	if (!installed)
		return;
	lastflag = FlagMouse;
	installed = 0;
}

void
ShowMouse(S32 flag)
{
	FlagMouse = flag;
}

void
SetMouse(S16 num)
{
	DefSprite = num;
}

/* SetMouseBox is mousedos.c's: the box the cursor keeps to, the cursor brought into it. */
void
SetMouseBox(S32 bx0, S32 by0, S32 bx1, S32 by1)
{
	x0 = bx0;
	y0 = by0;
	x1 = bx1;
	y1 = by1;
	MouseX = clamp(MouseX, x0, x1);
	MouseY = clamp(MouseY, y0, y1);
}

/* SetMouseSpeed is mousedos.c's: the mickeys for 8 pixels, across and down. */
void
SetMouseSpeed(S32 dx, S32 dy)
{
	ratiox = dx;
	ratioy = dy;
}

void
SetMousePos(S32 x, S32 y)
{
	MouseX = clamp(x, x0, x1);
	MouseY = clamp(y, y0, y1);
}

/* GetMouseDep is mousedos.c's: the mickeys moved since the last call, in MouseXDep and MouseYDep. */
void
GetMouseDep(void)
{
	pump();
	MouseXDep = (S16)(mickx / 8);
	MouseYDep = (S16)(micky / 8);
	mickx %= 8;
	micky %= 8;
}

void
UpdateMouseRes(void)
{
	SetMouseBox(0, 0, ModeResX - 1, ModeResY - 1);
}
