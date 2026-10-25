#include <inttypes.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include "../sys/dat.h"
#include "../sys/fns.h"

/*
 * clocktest: sys/timer.c's clock driven as the game drives it, the
 * screen and the rest of the port stubs of the test's own, counting the
 * retraces each loop of the game's calls waits for.
 *
 *	clocktest
 *
 * A turn is a string of calls: f framesync, the game's ManageTime, p
 * pump, DoTextureAnimation's read of the clock inside a frame, i idle,
 * ManageEvents' wait, v vsync, a palette's wait for the retrace. Each
 * case runs one turn to settle, then Turns turns, and counts the
 * retraces they passed. Then the game's frame and the display's
 * refreshes a present waits for (framepace, vsyncframes) on displays of
 * each rate, on a display the window moved to, and as SetDisplaySync
 * sets them, the pace from the run's display frame (sdlrefresh) and
 * vsync from its window's (sdlwindowframe). Then the
 * steps of the game's clock (TimerRefHR) from frame to frame with
 * DisplaySync off and on, its first step after DisplaySync's switch,
 * its hold under TimerLock, and the millisecond each of MSS's
 * interrupts finds it at (timerdos.c's NewProc08 at 200 Hz, as MSS sets
 * the PIT). The clock runs as outside a replay, its sleeps stubs that
 * return at once. Each failure is a line, and clocktest exits 1 after
 * any.
 */

enum
{
	Turns = 100,	/* the turns a case counts */
	Vgaframe = 16683217,	/* ns, VGA's frame at 640x480, timer.c's Frame */
	Mssdivisor = 5966,	/* the PIT's divisor for MSS's 200 Hz */
	Steps = 30,	/* the frames whose steps a case checks */
};

static const struct {
	char	*turn;	/* the calls of a turn */
	uint32_t	want;	/* the retraces of Turns turns */
} cases[] = {
	{ "f", Turns },	/* a loop of waits, or a frame of the main loop */
	{ "fp", Turns },	/* a frame reading the clock inside it, as DoTextureAnimation */
	{ "fpp", Turns },	/* reading it twice, as AffScene's two calls */
	{ "ifpi", Turns },	/* MainLoop's frame: MyGetInput's ManageEvents, ManageTime, AffScene, BoxBlit's ManageEvents */
	{ "fv", Turns },	/* a palette's fade */
};

/* displays of each rate: the game's frame and the refreshes a present waits for */
static const struct {
	uint64_t	d;	/* ns, the display's frame */
	uint64_t	pace;	/* ns, the game's */
	int	vsync;
} displays[] = {
	{ 0, Vgaframe, 0 },	/* unknown */
	{ 33333333, Vgaframe, 0 },	/* 30 Hz */
	{ 20000000, Vgaframe, 0 },	/* 50 Hz */
	{ 16683333, 16683333, 1 },	/* 59.94 Hz */
	{ 16666667, 16666667, 1 },	/* 60 Hz */
	{ 13333333, Vgaframe, 1 },	/* 75 Hz, a frame for 1 or 2 refreshes */
	{ 10000000, Vgaframe, 1 },	/* 100 Hz */
	{ 8341675, 16683350, 2 },	/* 119.88 Hz */
	{ 8333333, 16666666, 2 },	/* 120 Hz */
	{ 6944444, Vgaframe, 1 },	/* 144 Hz, 2 or 3 */
	{ 6060606, Vgaframe, 1 },	/* 165 Hz */
	{ 5555556, 16666668, 3 },	/* 180 Hz */
	{ 4166667, 16666668, 4 },	/* 240 Hz */
	{ 3333333, 16666665, 4 },	/* 300 Hz, a frame for 5 refreshes, its present for DXGI's 4 at most */
	{ 2777778, 16666668, 4 },	/* 360 Hz, 6 and 4 */
};

/* the window moved to another display at a run's pace: the refreshes a present waits for */
static const struct {
	uint64_t	pace;	/* ns */
	uint64_t	d;	/* ns, the display's frame */
	int	vsync;
} moves[] = {
	{ 16666667, 16683333, 0 },	/* 60 Hz's pace on 59.94 Hz, slower */
	{ 16666666, 16666667, 1 },	/* 120 Hz's on 60 Hz, a nanosecond slower */
	{ Vgaframe, 16666667, 1 },	/* VGA's on 60 Hz */
	{ 16666667, 8333333, 2 },	/* 60 Hz's on 120 Hz */
	{ 16666667, 0, 0 },	/* on a display of an unknown rate */
};

static uint64_t	display;	/* ns, the frame of the window's display, sdlwindowframe's */
static uint64_t	refresh;	/* ns, the run's display frame, sdlrefresh's */
static int	vsyncs = -1;	/* the refreshes the last sdlvsync asked */
static uint64_t	shownat[2];	/* ns, the last two retraces summed */
static uint32_t	irqms = UINT32_MAX;	/* TimerSystemHR as the last interrupt found it */
static int	irqsame;	/* interrupts that found it as the one before */
static int	failed;	/* a check failed */

void	NewProc08(uint32_t);

uint64_t
sdlnanos(void)
{
	return 0;
}

void
sdlsleep(uint64_t ns)
{
	USED(ns);
}

void
sdllate(void)
{
}

void
sdlshow(void)
{
}

void
summed(uint32_t n, uint64_t t)
{
	USED(n);
	shownat[0] = shownat[1];
	shownat[1] = t;
}

uint64_t
sdlrefresh(void)
{
	return refresh;
}

uint64_t
sdlwindowframe(void)
{
	return display;
}

void
sdlvsync(int n)
{
	vsyncs = n;
}

void
cdtick(uint64_t t)
{
	USED(t);
}

void
sdlpoll(void)
{
}

void
replay(uint64_t n)
{
	USED(n);
}

void
padrepeat(void)
{
}

uint64_t
dignext(void)
{
	return UINT64_MAX;
}

void
digturn(void)
{
}

void
pitirq(void)
{
	if (TimerSystemHR == irqms)
		irqsame++;
	irqms = TimerSystemHR;
	NewProc08(0);
}

int
playing(void)
{
	return 0;
}

void
portexit(int status)
{
	exit(status);
}

/* One turn's calls. */
static void
turn(const char *s)
{
	for (; *s != '\0'; s++) {
		switch (*s) {
		case 'f':
			framesync();
			break;
		case 'p':
			pump();
			break;
		case 'i':
			idle();
			break;
		case 'v':
			vsync();
			break;
		default:
			fprintf(stderr, "clocktest: bad call %c\n", *s);
			exit(2);
		}
	}
}

/*
 * SetDisplaySync(flag) for a run of display frames r ns, its window on
 * a display of frames d ns: the retraces then come pace ns apart and
 * the presents wait for vsync refreshes, a line where they differ.
 */
static void
synced(int32_t flag, uint64_t r, uint64_t d, uint64_t pace, int vsync)
{
	int k;

	refresh = r;
	display = d;
	SetDisplaySync(flag);
	for (k = 0; k < 3; k++)
		turn("f");
	if (shownat[1] - shownat[0] != pace || vsyncs != vsync) {
		fprintf(stderr, "clocktest: SetDisplaySync(%d) for a run of frames %" PRIu64 " ns on a display of frames %" PRIu64 " ns paces retraces %" PRIu64 " ns apart and vsync %d, want %" PRIu64 " and %d\n",
			(int)flag, r, d, shownat[1] - shownat[0], vsyncs, pace, vsync);
		failed = 1;
	}
}

/*
 * SetDisplaySync(flag) on a display of frames d ns: TimerRefHR steps
 * from lo to hi ms from frame to frame, a multiple of mult, a line
 * where a step does otherwise.
 */
static void
steps(int32_t flag, uint64_t d, uint32_t lo, uint32_t hi, uint32_t mult)
{
	uint32_t before, step;
	int k;

	refresh = display = d;
	SetDisplaySync(flag);
	turn("f");
	turn("f");
	for (k = 0; k < Steps; k++) {
		before = TimerRefHR;
		turn("f");
		step = TimerRefHR - before;
		if (step < lo || step > hi || step % mult != 0) {
			fprintf(stderr, "clocktest: with DisplaySync %d on a display of frames %" PRIu64 " ns, TimerRefHR steps %u ms, want %u to %u by %u\n",
				(int)flag, d, (unsigned)step, (unsigned)lo, (unsigned)hi, (unsigned)mult);
			failed = 1;
			return;
		}
	}
}

/*
 * SetDisplaySync(1) on a display of frames d ns after Steps frames with
 * DisplaySync off: TimerRefHR's first step is hi ms at most, the
 * milliseconds the clock passed since the switch, a line where it takes
 * in the frames before.
 */
static void
switched(uint64_t d, uint32_t hi)
{
	uint32_t before, step;
	int k;

	refresh = display = d;
	SetDisplaySync(0);
	for (k = 0; k < Steps; k++)
		turn("f");
	SetDisplaySync(1);
	before = TimerRefHR;
	turn("f");
	step = TimerRefHR - before;
	if (step > hi) {
		fprintf(stderr, "clocktest: the first frame after DisplaySync's switch on a display of frames %" PRIu64 " ns steps TimerRefHR %u ms, want at most %u\n",
			d, (unsigned)step, (unsigned)hi);
		failed = 1;
	}
}

/*
 * With DisplaySync on, TimerRefHR holds under TimerLock while
 * TimerSystemHR runs on, a line where it does otherwise.
 */
static void
held(void)
{
	uint32_t ref, sys;
	int k;

	refresh = display = 16666667;
	SetDisplaySync(1);
	turn("f");
	TimerLock = 1;
	ref = TimerRefHR;
	sys = TimerSystemHR;
	for (k = 0; k < Steps; k++)
		turn("f");
	TimerLock = 0;
	if (TimerRefHR != ref || TimerSystemHR - sys < 16*Steps) {
		fprintf(stderr, "clocktest: under TimerLock TimerRefHR moves %u ms and TimerSystemHR %u ms in %d frames, want 0 and at least %d\n",
			(unsigned)(TimerRefHR - ref), (unsigned)(TimerSystemHR - sys), Steps, 16*Steps);
		failed = 1;
	}
}

int
main(void)
{
	size_t i;
	uint32_t before, got;
	uint64_t pace;
	int k, n;

	clockinit();
	setpit(Mssdivisor);
	for (i = 0; i < nelem(cases); i++) {
		turn(cases[i].turn);
		before = shown();
		for (k = 0; k < Turns; k++)
			turn(cases[i].turn);
		got = shown() - before;
		if (got != cases[i].want) {
			fprintf(stderr, "clocktest: %d turns of %s wait %u retraces, want %u\n",
				Turns, cases[i].turn, (unsigned)got, (unsigned)cases[i].want);
			failed = 1;
		}
	}
	for (i = 0; i < nelem(displays); i++) {
		pace = framepace(Vgaframe, displays[i].d);
		n = vsyncframes(pace, displays[i].d);
		if (pace != displays[i].pace || n != displays[i].vsync) {
			fprintf(stderr, "clocktest: a display of frames %" PRIu64 " ns gives a pace of %" PRIu64 " ns and vsync %d, want %" PRIu64 " and %d\n",
				displays[i].d, pace, n, displays[i].pace, displays[i].vsync);
			failed = 1;
		}
	}
	for (i = 0; i < nelem(moves); i++) {
		n = vsyncframes(moves[i].pace, moves[i].d);
		if (n != moves[i].vsync) {
			fprintf(stderr, "clocktest: the pace %" PRIu64 " ns on a display of frames %" PRIu64 " ns gives vsync %d, want %d\n",
				moves[i].pace, moves[i].d, n, moves[i].vsync);
			failed = 1;
		}
	}
	synced(1, 8333333, 8333333, 16666666, 2);
	synced(0, 8333333, 8333333, Vgaframe, 0);
	synced(1, 8333333, 16666667, 16666666, 1);
	synced(1, 16683333, 16683333, 16683333, 1);
	steps(0, 0, 15, 20, 5);
	steps(1, 16666667, 16, 17, 1);
	switched(16666667, 17);
	held();
	if (irqsame != 0) {
		fprintf(stderr, "clocktest: %d interrupts find TimerSystemHR where the one before left it\n", irqsame);
		failed = 1;
	}
	return failed;
}
