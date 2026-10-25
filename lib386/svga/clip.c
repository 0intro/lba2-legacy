#include <system/adeline.h>
#include <svga/logphys.h>
#include <svga/clip.h>

/* clip.asm's data, in its order: the clip, the window that bounds it, and copies of both */
S32	ClipXMin;
S32	ClipYMin;
S32	ClipXMax;
S32	ClipYMax;
S32	ClipWindowXMin;
S32	ClipWindowYMin;
S32	ClipWindowXMax;
S32	ClipWindowYMax;
S32	MemoClipXMin;
S32	MemoClipYMin;
S32	MemoClipXMax;
S32	MemoClipYMax;
S32	MemoClipWindowXMin;
S32	MemoClipWindowYMin;
S32	MemoClipWindowXMax;
S32	MemoClipWindowYMax;

/*
 * SetClipWindow is clip.asm SetClipWindow: the window set, its left and
 * top at 0 or more, its right and bottom kept within the mode, and the
 * clip set again within it.
 */
void
SetClipWindow(S32 x0, S32 y0, S32 x1, S32 y1)
{
	/*
	 * FIXED: LBA2.DOS and LBA2.EXE test the left and the top with jae
	 * after a test, which always jumps, so that a left or a top below 0
	 * is kept. The assembly and the C hold them at 0. Taken from the
	 * Classic 3.2.4.
	 */
	if (x0 < 0)
		x0 = 0;
	ClipWindowXMin = x0;
	if (y0 < 0)
		y0 = 0;
	ClipWindowYMin = y0;
	if ((U32)x1 >= ModeResX)
		x1 = ModeResX - 1;
	ClipWindowXMax = x1;
	if ((U32)y1 >= ModeResY)
		y1 = ModeResY - 1;
	ClipWindowYMax = y1;
	SetClip(ClipXMin, ClipYMin, ClipXMax, ClipYMax);
}

/* UnsetClipWindow is clip.asm UnsetClipWindow: the window and the clip the whole mode */
void
UnsetClipWindow(void)
{
	ClipWindowXMax = ModeResX - 1;
	ClipXMax = ModeResX - 1;
	ClipWindowYMax = ModeResY - 1;
	ClipYMax = ModeResY - 1;
	ClipWindowXMin = 0;
	ClipXMin = 0;
	ClipWindowYMin = 0;
	ClipYMin = 0;
}

/* MemoClipWindow is clip.asm MemoClipWindow: the window kept */
void
MemoClipWindow(void)
{
	MemoClipWindowXMin = ClipWindowXMin;
	MemoClipWindowYMin = ClipWindowYMin;
	MemoClipWindowXMax = ClipWindowXMax;
	MemoClipWindowYMax = ClipWindowYMax;
}

/* RestoreClipWindow is clip.asm RestoreClipWindow: the window kept set again */
void
RestoreClipWindow(void)
{
	SetClipWindow(MemoClipWindowXMin, MemoClipWindowYMin, MemoClipWindowXMax, MemoClipWindowYMax);
}

/* SetClip is clip.asm SetClip: the clip set within the window */
void
SetClip(S32 x0, S32 y0, S32 x1, S32 y1)
{
	if (x0 < ClipWindowXMin)
		x0 = ClipWindowXMin;
	ClipXMin = x0;
	if (y0 < ClipWindowYMin)
		y0 = ClipWindowYMin;
	ClipYMin = y0;
	if (x1 > ClipWindowXMax)
		x1 = ClipWindowXMax;
	ClipXMax = x1;
	if (y1 > ClipWindowYMax)
		y1 = ClipWindowYMax;
	ClipYMax = y1;
}

/* UnsetClip is clip.asm UnsetClip: the clip the whole window */
void
UnsetClip(void)
{
	ClipXMin = ClipWindowXMin;
	ClipYMin = ClipWindowYMin;
	ClipXMax = ClipWindowXMax;
	ClipYMax = ClipWindowYMax;
}

/* MemoClip is clip.asm MemoClip: the clip kept */
void
MemoClip(void)
{
	MemoClipXMin = ClipXMin;
	MemoClipYMin = ClipYMin;
	MemoClipXMax = ClipXMax;
	MemoClipYMax = ClipYMax;
}

/* RestoreClip is clip.asm RestoreClip: the clip kept set again within the window */
void
RestoreClip(void)
{
	SetClip(MemoClipXMin, MemoClipYMin, MemoClipXMax, MemoClipYMax);
}
