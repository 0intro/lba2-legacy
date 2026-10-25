#ifndef REPLAY
#define _GNU_SOURCE
#endif
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifndef REPLAY
#include <fcntl.h>
#include <signal.h>
#include <sys/mman.h>
#include <sys/resource.h>
#include <sys/wait.h>
#include <unistd.h>
#endif
#include "abi.h"
#include "asmoracle.h"
#include "arena.h"

/*
 * An arena: memory the assembly and ours each have their own of, at the
 * same address, so that the pointers the routines leave in it and in
 * their variables agree byte for byte. arenaside(s) shows at arena the
 * image's (0) or ours (1), arenas[s] shows each at its own address all
 * the time, for the tests to compare. arenaprobe(fn, t) runs fn in a
 * child process, the arena a copy of side 0's, and says whether it
 * returned within t seconds. arenareserve keeps the arena's addresses
 * from the oracle's start, before the tests' allocations can take them.
 * A replay has ours alone, in memory of its own, where a probe returns
 * 0.
 */

enum
{
	Arenaaddr = 0x60000000,	/* where the side running finds its arena */
	Arenamax = 64<<20,	/* the bytes it holds at most */
	Page = 4096,
};

uint8_t	*arena;
uint8_t	*arenas[2];
size_t	narena;

#ifndef REPLAY
static int	fds[2];
static int	probing;	/* in a probe's child, whose arena stays its copy */
static int	reserved;	/* whether the arena's addresses are kept */

static void
die(char *what)
{
	fail("arena: %s", what);
	exit(2);
}

/* The arena's addresses kept, between guard pages that fault at a touch. */
void
arenareserve(void)
{
	void *m;

	if (reserved)
		return;
	m = mmap((void*)(uintptr_t)(Arenaaddr - Page), Arenamax + 2*Page, PROT_NONE,
		MAP_PRIVATE|MAP_ANONYMOUS|MAP_FIXED_NOREPLACE, -1, 0);
	if (m != (void*)(uintptr_t)(Arenaaddr - Page))
		die("cannot reserve its address");
	reserved = 1;
}

/* The arena of n bytes, a multiple of the page, Arenamax at most, at the addresses kept. */
void
arenainit(size_t n)
{
	int s;

	if (arena != NULL)
		return;
	if (n > Arenamax)
		die("larger than its addresses");
	arenareserve();
	for (s = 0; s < 2; s++) {
		fds[s] = memfd_create(s == 0 ? "image" : "ours", 0);
		if (fds[s] < 0 || ftruncate(fds[s], n) != 0)
			die("cannot make its memory");
		arenas[s] = mmap(NULL, n, PROT_READ|PROT_WRITE, MAP_SHARED, fds[s], 0);
		if (arenas[s] == MAP_FAILED)
			die("cannot map a side's memory");
	}
	arena = (uint8_t*)(uintptr_t)Arenaaddr;
	narena = n;
	arenaside(1);
}

/* The arena as side s has it. */
void
arenaside(int s)
{
	void *m;

	if (probing)
		return;
	m = mmap(arena, narena, PROT_READ|PROT_WRITE|PROT_EXEC, MAP_SHARED|MAP_FIXED, fds[s], 0);
	if (m != arena)
		die("cannot show a side's memory");
}

/*
 * Whether fn returns within t seconds, run in a child process whose
 * arena is a copy of side 0's, its writes its own, its errors going to
 * /dev/null and its core limited to 0 bytes: 0 when it faults or runs
 * on.
 */
int
arenaprobe(void (*fn)(void), unsigned t)
{
	struct rlimit rl;
	pid_t pid;
	int status, fd;
	void *m;

	fflush(NULL);
	pid = fork();
	if (pid < 0)
		die("cannot fork");
	if (pid == 0) {
		m = mmap(arena, narena, PROT_READ|PROT_WRITE|PROT_EXEC, MAP_PRIVATE|MAP_FIXED, fds[0], 0);
		if (m != arena)
			_exit(2);
		probing = 1;
		rl.rlim_cur = 0;
		rl.rlim_max = 0;
		setrlimit(RLIMIT_CORE, &rl);
		fd = open("/dev/null", O_WRONLY);
		if (fd >= 0)
			dup2(fd, 2);
		alarm(t);
		fn();
		_exit(0);
	}
	if (waitpid(pid, &status, 0) != pid)
		die("cannot wait for a probe");
	return WIFEXITED(status) && WEXITSTATUS(status) == 0;
}
#else
void
arenainit(size_t n)
{
	if (arena != NULL)
		return;
	arena = calloc(1, n);
	if (arena == NULL) {
		fail("arena: out of memory");
		exit(2);
	}
	arenas[0] = arena;
	arenas[1] = arena;
	narena = n;
}

void
arenaside(int s)
{
	(void)s;
}

int
arenaprobe(void (*fn)(void), unsigned t)
{
	(void)fn;
	(void)t;
	return 0;
}
#endif
