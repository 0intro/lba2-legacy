#include <signal.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#ifndef _WIN32
#include <unistd.h>
#endif
#include "dat.h"
#include "fns.h"

/*
 * The PC's clocks on a clock of the port's own. DOS's timer interrupt
 * ran MSS's timer service at the rate MSS set the PIT to, which called
 * the game's NewProc08 200 times a second (lib386/ail/timer.c), and
 * VESA's retrace came 59.94 times a second at 640x480. Here both follow
 * a clock that moves where the game waits (idle, vsync, framesync) and
 * a little at each pump, for the work between two, so that a run
 * depends on its input alone, and a replay repeats it (replay.c).
 * Unless replaying, it is held to the real clock, never ahead of it,
 * and behind it by more than Late, as after a load, it gives the lag
 * up, which the sound's streams take as silence (sdllate). A loop of
 * the game that waits pumps (the screen's and the palette's calls,
 * GetAscii, ManageTime, the waits the port adds). The retrace comes at
 * VGA's frame, or with DisplaySync at the display's frames n at a time
 * where n of them last VGA's frame within one part in Parts
 * (framepace), the display's presents waiting for its refreshes, and
 * the game's counts in milliseconds where NewProc08 moves them 5 ms at
 * a time (millis).
 */

enum
{
	Pitclock = 1193182,	/* Hz, the PIT's input */
	Work = 10000,		/* ns, a pump */
	Idle = 1000000,		/* ns, an idle */
	Late = 100000000,	/* ns behind the real clock, given up */
	Frame = 16683217,	/* ns, VGA's frame at 640x480: 800 dots by 525 lines at 25.175 MHz, 59.94 Hz */
	Spin = 1000,		/* ns, a read of the PIT's count */
	Parts = 100,		/* frames within one part in Parts of each other match */
	Million = 1000000,	/* a display slower by a millionth or less than the pace still keeps to it */
	Maxsync = 4,		/* the most refreshes a present waits for, DXGI's */
};

static uint64_t	now;	/* ns, the port's clock */
static int64_t	skew;	/* the real clock when ours was 0 */
static int	fast;	/* a replay, which waits for nothing */
static uint32_t	divisor = 65536;	/* the PIT's, as MSS last set it */
static uint64_t	irqat;	/* ns, the timer's last interrupt */
static uint64_t	frame = Frame;	/* ns, the retrace's period: VGA's, or DisplaySync's pace */
static uint64_t	retrace;	/* ns, the last retrace the screen was shown at */
static uint64_t	msat;	/* the clock's millisecond the game's counts were last moved to */
static uint32_t	nshown;	/* the retraces the screen was shown at */
static uint64_t	npump;
static volatile sig_atomic_t	quitting;

#ifdef _WIN32
static void
deadline(unsigned secs)
{
	USED(secs);
}
#else
/* SIGALRM in secs seconds, none for 0 */
static void
deadline(unsigned secs)
{
	alarm(secs);
}
#endif

/* LockVMMTimer is initimer.c's: DOS/4GW's pages of the timer's code and data locked. The port's stay. */
void
LockVMMTimer(void)
{
}

/* A request to end, taken at the next pump. Off Windows, a loop that never pumps dies a second later. */
static void
onterm(int sig)
{
	signal(sig, onterm);
	quitting = 1;
	deadline(1);
}

void
clockinit(void)
{
	now = 0;
	skew = (int64_t)sdlnanos();
	fast = playing();
	signal(SIGINT, onterm);
	signal(SIGTERM, onterm);
}

/* The PIT's divisor, as MSS's timer service programmed it: 0 for 65536. */
void
setpit(uint32_t d)
{
	divisor = d == 0 ? 65536 : d;
}

static void	interrupts(void);

/*
 * FEATURE: millis: with DisplaySync (TimerMs), the game's counts moved by
 * the milliseconds the clock passed from msat to t, TimerRefHR while
 * TimerLock is 0, as LBA2.EXE's ManageTime adds timeGetTime's, where
 * NewProc08 moves them 5 ms at a time. interrupts moves them to each
 * interrupt's time before it is taken, as MSS's sample handler stamps a
 * sample with TimerSystemHR. Taken from LBA2.EXE.
 */
static void
millis(uint64_t t)
{
	uint64_t ms;
	uint32_t d;

	if (TimerMs == 0)
		return;
	ms = t / 1000000;
	if (ms <= msat)
		return;
	d = (uint32_t)(ms - msat);
	msat = ms;
	TimerSystemHR += d;
	if (TimerLock == 0)
		TimerRefHR += d;
}

/*
 * The PIT's count, from the divisor down to 1, read as a loop that waits
 * on it reads it (MSS's AIL_delay): the clock moved on a little first,
 * the interrupts due taken.
 */
uint32_t
pitcount(void)
{
	uint64_t ticks;

	now += Spin;
	interrupts();
	ticks = (now - irqat) * Pitclock / 1000000000;
	if (ticks >= divisor)
		return 1;
	return divisor - (uint32_t)ticks;
}

/* The port's clock in ns. */
uint64_t
clocknow(void)
{
	return now;
}

/* Our clock to t, and unless replaying the real one waited for. */
static void
advance(uint64_t t)
{
	int64_t ahead;

	now = t;
	if (fast)
		return;
	ahead = skew + (int64_t)now - (int64_t)sdlnanos();
	if (ahead > 0)
		sdlsleep((uint64_t)ahead);
	else if (ahead < -Late) {
		skew -= ahead;
		sdllate();
	}
}

/*
 * The interrupts due by now in the order they came: the timer's, each
 * MSS's service, and the sound card's at each half buffer's start.
 */
static void
interrupts(void)
{
	uint64_t period, pit, dig;

	for (;;) {
		period = (uint64_t)divisor * 1000000000 / Pitclock;
		pit = irqat + period;
		dig = dignext();
		if (pit <= dig && pit <= now) {
			millis(pit);
			irqat = pit;
			pitirq();
		} else if (dig < pit && dig <= now) {
			millis(dig);
			digturn();
		} else {
			break;
		}
	}
	millis(now);
}

/* The system's events or the record's, the clocks, and the screen if a retrace came since it was last shown. */
void
pump(void)
{
	uint64_t t;

	if (quitting) {
		deadline(0);
		portexit(0);
	}
	npump++;
	now += Work;
	interrupts();
	cdtick(now);
	sdlpoll();
	replay(npump);
	/* FEATURE: a gamepad's held button typing again in AsciiMode, with GamePad. Taken from the Classic 3.2.4. */
	padrepeat();
	t = now - now%frame;
	if (t > retrace) {
		retrace = t;
		nshown++;
		sdlshow();
		summed(nshown, t);
	}
}

/* What a loop that waits calls: pump, and give the time back. */
void
idle(void)
{
	pump();
	advance(now + Idle);
	interrupts();
}

/* How many pumps so far: the record's measure of when. */
uint64_t
pumps(void)
{
	return npump;
}

/* How many times the screen was shown. */
uint32_t
shown(void)
{
	return nshown;
}

/* The next retrace waited for, the screen shown then. */
void
vsync(void)
{
	advance(now - now%frame + frame);
	pump();
}

/*
 * framesync is the port's ManageTime, which the game calls at the top of
 * each frame of its main loop, which drew as fast as the machine let it,
 * and in its loops that wait: pump, and wait for the retrace if the
 * screen was not shown since the last call, whose drawing would be lost.
 * DoTextureAnimation, which reads the clock inside a frame, pumps alone,
 * so that each frame waits once.
 */
void
framesync(void)
{
	static uint32_t last;

	pump();
	if (nshown == last)
		vsync();
	last = nshown;
}

/* Whether a and b differ by one part in Parts of b at most. */
static int
within(uint64_t a, uint64_t b)
{
	return (a > b ? a - b : b - a) <= b/Parts;
}

/*
 * framepace: the game's frame of VGA's frame v on a display of frames d
 * ns long, 0 for unknown: n of the display's frames where n of them
 * last v within one part in Parts, so that each of the game's frames
 * shows for n of the display's, and v otherwise.
 */
uint64_t
framepace(uint64_t v, uint64_t d)
{
	uint64_t n;

	if (d == 0)
		return v;
	n = (v + d/2) / d;
	if (within(n*d, v))
		return n*d;
	return v;
}

/*
 * vsyncframes: the display's refreshes a present waits for at the pace
 * p on a display of frames d ns long: n where n of them last the pace
 * within one part in Parts, Maxsync at most, else 1 where the display
 * is faster than the pace, and 0 where it is slower, by more than a
 * millionth, or unknown, so that a present keeps to the pace. DXGI's
 * Present takes a SyncInterval of 4 at most, and SDL's direct3d11 and
 * direct3d12 renderers take a larger one and fail every present.
 */
int
vsyncframes(uint64_t p, uint64_t d)
{
	uint64_t n;

	if (d == 0 || d > p + p/Million)
		return 0;
	n = (p + p/Million) / d;
	if (within(n*d, p))
		return n > Maxsync ? Maxsync : (int)n;
	return 1;
}

/*
 * FEATURE: SetDisplaySync, lba2.cfg's DisplaySync, 1 where the key is
 * missing (sys.c's readplatform): where flag is set, the game's
 * frames paced by the display's refresh (framepace of sdlrefresh's
 * frame), the presents synchronized with it (displayvsync) and the
 * game's counts in milliseconds (millis, TimerMs), and VGA's frame with
 * presents as they come otherwise, the flag given back. vsync as the
 * Classic 3.2.4 presents, the clock as LBA2.EXE moves it, the pace the
 * port's own.
 */
int32_t
SetDisplaySync(int32_t flag)
{
	frame = flag ? framepace(Frame, sdlrefresh()) : Frame;
	TimerMs = flag != 0;
	msat = now / 1000000;
	displayvsync();
	return flag;
}

/*
 * displayvsync: the presents synchronized with the window's display at
 * the run's pace, as DisplaySync says, and as they come in a replay,
 * which runs as fast as the machine goes.
 */
void
displayvsync(void)
{
	if (fast)
		return;
	sdlvsync(TimerMs ? vsyncframes(frame, sdlwindowframe()) : 0);
}
