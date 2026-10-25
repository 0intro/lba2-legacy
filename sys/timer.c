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
 * GetAscii, ManageTime, the waits the port adds).
 */

enum
{
	Pitclock = 1193182,	/* Hz, the PIT's input */
	Work = 10000,		/* ns, a pump */
	Idle = 1000000,		/* ns, an idle */
	Late = 100000000,	/* ns behind the real clock, given up */
	Frame = 16683217,	/* ns, VGA's frame at 640x480: 800 dots by 525 lines at 25.175 MHz, 59.94 Hz */
	Spin = 1000,		/* ns, a read of the PIT's count */
};

static uint64_t	now;	/* ns, the port's clock */
static int64_t	skew;	/* the real clock when ours was 0 */
static int	fast;	/* a replay, which waits for nothing */
static uint32_t	divisor = 65536;	/* the PIT's, as MSS last set it */
static uint64_t	irqat;	/* ns, the timer's last interrupt */
static uint64_t	retrace;	/* ns, the last retrace the screen was shown at */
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
			irqat = pit;
			pitirq();
		} else if (dig < pit && dig <= now)
			digturn();
		else
			break;
	}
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
	t = now - now%Frame;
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
	advance(now - now%Frame + Frame);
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
