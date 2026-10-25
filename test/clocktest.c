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
 * retraces they passed. Then the steps of the game's clock (TimerRefHR)
 * from frame to frame (timerdos.c's NewProc08 at 200 Hz, as MSS sets
 * the PIT). The clock runs as outside a replay, its sleeps stubs that
 * return at once. Each failure is a line, and clocktest exits 1 after
 * any.
 */

enum
{
	Turns = 100,	/* the turns a case counts */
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
	USED(t);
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
 * TimerRefHR steps from lo to hi ms from frame to frame, a multiple of
 * mult, a line where a step does otherwise.
 */
static void
steps(uint32_t lo, uint32_t hi, uint32_t mult)
{
	uint32_t before, step;
	int k;

	turn("f");
	turn("f");
	for (k = 0; k < Steps; k++) {
		before = TimerRefHR;
		turn("f");
		step = TimerRefHR - before;
		if (step < lo || step > hi || step % mult != 0) {
			fprintf(stderr, "clocktest: TimerRefHR steps %u ms, want %u to %u by %u\n",
				(unsigned)step, (unsigned)lo, (unsigned)hi, (unsigned)mult);
			failed = 1;
			return;
		}
	}
}

int
main(void)
{
	size_t i;
	uint32_t before, got;
	int k;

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
	steps(15, 20, 5);
	return failed;
}
