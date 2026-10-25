#include <system/adeline.h>
#include <system/timerdos.h>

/*
 * timerdos.asm's clock: NewProc08, which MSS's timer calls 200 times a
 * second, moves the counts the game reads, and the other routines set
 * them, save them and put them back. Its data, in the assembly's order:
 * TimerDataStart, TimerDataEnd, TimerStart and TimerEnd were the labels
 * of the ranges initimer.c had DPMI lock.
 */

enum
{
	Frequence = 200,	/* NewProc08's calls a second */
};

U32	TimerDataStart;
volatile U32	TimerSystemHR;	/* milliseconds, always running */
volatile U32	TimerRefHR;	/* milliseconds, but while TimerLock is set */
volatile U32	TimerRef;	/* fiftieths of a second, likewise */
volatile S32	TimerLock;
volatile S32	NbFramePerSecond;	/* CmptFrame over the last second */
S32	WaitNbTicks = 1;	/* the calls till the next second */
volatile S32	CmptFrame;	/* the frames the game counted this second */
volatile S32	CmptMemoTimerRef;	/* SaveTimer's depth */
U32	MemoTimerRefHR;
U32	MemoTimerRef;
U8	Cmpt_50Hz;	/* the calls since TimerRef moved, of 4 */
U32	TimerDataEnd;
U32	TimerStart;
U32	TimerEnd;

/*
 * FEATURE: TimerSystemHR and TimerRefHR left to the port's clock, which
 * moves them a millisecond at a time (sys/timer.c), where TimerMs is
 * 1, DisplaySync's, as LBA2.EXE's ManageTime adds timeGetTime's
 * milliseconds. Taken from LBA2.EXE.
 */
S32	TimerMs;

/* SaveTimer is timerdos.asm SaveTimer: the counts kept at the first of nested calls */
void
SaveTimer(void)
{
	if (CmptMemoTimerRef == 0) {
		MemoTimerRefHR = TimerRefHR;
		MemoTimerRef = TimerRef;
	}
	CmptMemoTimerRef++;
}

/* RestoreTimer is timerdos.asm RestoreTimer: the counts put back at the last of nested calls */
void
RestoreTimer(void)
{
	S32 n;

	n = CmptMemoTimerRef - 1;
	if (n < 0)
		return;
	CmptMemoTimerRef = n;
	if (n != 0)
		return;
	TimerRefHR = MemoTimerRefHR;
	TimerRef = MemoTimerRef;
}

/* SetTimerHR is timerdos.asm SetTimerHR: the clock set to timer milliseconds */
void
SetTimerHR(U32 timer)
{
	TimerRefHR = timer;
	TimerRef = timer / 20;
}

/*
 * NewProc08 is timerdos.asm NewProc08: a two hundredth of a second gone.
 * FEATURE: TimerSystemHR and TimerRefHR left to the port's clock where
 * TimerMs is 1.
 */
void
NewProc08(U32 user)
{
	(void)user;
	if (TimerMs == 0)
		TimerSystemHR += 1000/Frequence;
	if (TimerLock == 0) {
		Cmpt_50Hz = (Cmpt_50Hz + 1) & 3;
		if (TimerMs == 0)
			TimerRefHR += 1000/Frequence;
		if (Cmpt_50Hz == 0)
			TimerRef++;
	}
	if (--WaitNbTicks == 0) {
		WaitNbTicks = Frequence;
		NbFramePerSecond = CmptFrame;
		CmptFrame = 0;
	}
}
