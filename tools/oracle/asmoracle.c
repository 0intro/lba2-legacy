#include <errno.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef _WIN32
#include <process.h>
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#else
#include <signal.h>
#include <sys/wait.h>
#include <unistd.h>
#endif
#ifndef REPLAY
#include <sys/mman.h>
#endif
#include "abi.h"
#include "asmoracle.h"
#include "arena.h"

/*
 * asmoracle: the assembly a DOS build of the tree links, against its
 * translations into C.
 *
 *	asmoracle [-x] [-s seed] [-g gamedir] [-f lba0.fix] [-w vectors] lba0.elf lba0.sym [test...]
 *	asmreplay [-d] [-g gamedir] vectors [test...]
 *
 * lba0.elf is the DOS build's LBA0.EXE as tools/le2elf.py makes it,
 * mapped where it was linked, its functions and data named by lba0.sym,
 * tools/wmap2sym.py's reading of its map. Ours are the translations,
 * compiled in. Each test calls a module's procedures in both on the same
 * inputs and state, and compares what they return, write and leave, the
 * calling convention checked (abi.c). -x makes a test exhaustive where
 * it can be, and -s seeds the random inputs of each test, 1 by default.
 * -g names the game's directory, which the tests on its data read: they
 * run only where it is named. -f names tools/le2elf.py's list of the
 * image's fixups, lba0.fix beside lba0.elf by default: each selector
 * DOS/4GW would have given, which the image holds as 0, becomes this
 * process's data selector, so that the routines that load DS
 * (NewProc08) run. The tests are fpu.c's, x87 and mmx, which
 * hold the models of sys/x87.c and sys/mmx.c to the processor, and
 * those of the a*.c files, all of them without arguments. A test fails
 * when ours and the assembly differ, and asmoracle exits 1 when one did.
 *
 * Each test digests what ours computed, as same and fpusame compare it,
 * and -w adds a line for each test run to the file vectors: its name,
 * the seed, the digest, and d for a test on the game's data. asmreplay,
 * the tests built without the image (REPLAY), runs ours alone on each
 * line's seed, on its host, and fails where the digest differs. -d runs
 * the tests on the game's data alone, in the directory -g names.
 *
 * Each test runs in a process of its own, forked from the program as it
 * stood before any test, so that its digest depends on its own code and
 * seed alone, whatever ran before it, and is killed where it runs past
 * Deadline seconds, but under -x. asmreplay reads the vectors whole
 * before its first test, as a process that leaves by exit moves the
 * file's offset, which it shares, back to its stream's place. On
 * Windows asmreplay runs itself again for each line, as asmreplay [-g
 * gamedir] -1 test seed digest.
 */

enum
{
	Deadline = 300,	/* the seconds a test's process runs before it is killed */
};

typedef struct Sym Sym;

/* a name of lba0.sym, or of a replay's stand-in for the image */
struct Sym
{
	uintptr_t	va;
	char	*name;
};

enum
{
	Nblock = 1<<20,	/* the bytes of a replay's stand-in for a symbol, from the symbol on */
	Nbelow = 1<<12,	/* the bytes of the stand-in below its symbol */
};

static const uint64_t	fnvbasis = UINT64_C(0xcbf29ce484222325);	/* FNV-1a's */
static const uint64_t	fnvprime = UINT64_C(0x100000001b3);

/* the tests of each file */
static struct
{
	Test	*t;
	int	*n;
} files[] = {
	{ fputests, &nfputests },
	{ a3dtests, &na3dtests },
	{ apragmatests, &napragmatests },
	{ awatcomtests, &nawatcomtests },
	{ atimertests, &natimertests },
	{ apolytests, &napolytests },
	{ asvgatests, &nasvgatests },
	{ asystests, &nasystests },
	{ aanimtests, &naanimtests },
	{ asrctests, &nasrctests },
	{ aobjtests, &naobjtests },
	{ amsstests, &namsstests },
	{ asmktests, &nasmktests },
};

int	exhaustive;
char	*gamedir;
#ifdef REPLAY
int	replaying = 1;
#else
int	replaying;
#endif

#ifdef REPLAY
static char	argv0[] = "asmreplay";
#else
static char	argv0[] = "asmoracle";
#endif
static Sym	*syms;
static int	nsyms;
static int	failures;
static uint32_t	seed = 1;
static uint64_t	hash;	/* the digest of the running test */

static void
fatal(char *fmt, ...)
{
	va_list arg;

	fprintf(stderr, "%s: ", argv0);
	va_start(arg, fmt);
	vfprintf(stderr, fmt, arg);
	va_end(arg);
	fprintf(stderr, "\n");
	exit(2);
}

/* A failure reported, the run going on. */
void
fail(char *fmt, ...)
{
	va_list arg;

	fprintf(stderr, "%s: ", argv0);
	va_start(arg, fmt);
	vfprintf(stderr, fmt, arg);
	va_end(arg);
	fprintf(stderr, "\n");
	failures++;
}

#ifndef REPLAY
static unsigned char*
readfile(char *path, long *n)
{
	FILE *f;
	unsigned char *b;

	f = fopen(path, "rb");
	if (f == NULL)
		fatal("cannot open %s", path);
	if (fseek(f, 0, SEEK_END) != 0 || (*n = ftell(f)) < 0 || fseek(f, 0, SEEK_SET) != 0)
		fatal("cannot size %s", path);
	b = malloc(*n + 1);
	if (b == NULL)
		fatal("out of memory reading %s", path);
	if (fread(b, 1, *n, f) != (size_t)*n)
		fatal("cannot read %s", path);
	fclose(f);
	b[*n] = 0;
	return b;
}

static uint32_t
get16(unsigned char *p)
{
	return p[0] | p[1]<<8;
}

static uint32_t
get32(unsigned char *p)
{
	return p[0] | p[1]<<8 | p[2]<<16 | (uint32_t)p[3]<<24;
}

/*
 * Map the ELF file's segments where they were linked, readable, writable
 * and executable, as DOS/4GW gave them: the assembly patches its code.
 */
static void
load(char *path)
{
	unsigned char *b, *ph;
	uint32_t off, va, filesz, memsz, lo, hi;
	long n;
	int i, phnum;
	void *m;

	b = readfile(path, &n);
	if (n < 52 || memcmp(b, "\177ELF\001\001", 6) != 0 || get16(b+18) != 3)
		fatal("%s: not an ELF32 i386 file", path);
	phnum = get16(b+44);
	for (i = 0; i < phnum; i++) {
		ph = b + get32(b+28) + 32*i;
		if (ph + 32 > b + n)
			fatal("%s: bad program header", path);
		if (get32(ph) != 1)
			continue;
		off = get32(ph+4);
		va = get32(ph+8);
		filesz = get32(ph+16);
		memsz = get32(ph+20);
		if (filesz > memsz || off + filesz > (uint32_t)n)
			fatal("%s: bad segment", path);
		lo = va & ~0xfffu;
		hi = (va + memsz + 0xfff) & ~0xfffu;
		m = mmap((void*)(uintptr_t)lo, hi - lo, PROT_READ|PROT_WRITE|PROT_EXEC,
			MAP_PRIVATE|MAP_ANONYMOUS|MAP_FIXED_NOREPLACE, -1, 0);
		if (m == MAP_FAILED || m != (void*)(uintptr_t)lo)
			fatal("cannot map %s's segments where they belong", path);
		memcpy((void*)(uintptr_t)va, b + off, filesz);
	}
	free(b);
}

/*
 * The selector fixups of le2elf's list at path made this process's data
 * selector, or those of the list beside the image (the elf file's name
 * ending .fix) where path is NULL.
 */
static void
selectors(char *path, char *elf)
{
	FILE *f;
	char line[256], kind[16], *beside;
	unsigned long va;
	uint16_t ds;
	size_t n;

	__asm__ volatile("movw %%ds, %0" : "=r" (ds));
	if (path != NULL)
		f = fopen(path, "r");
	else {
		n = strlen(elf);
		if (n < 4 || strcmp(elf + n - 4, ".elf") != 0)
			return;
		beside = malloc(n + 1);
		if (beside == NULL)
			fatal("out of memory");
		memcpy(beside, elf, n - 4);
		strcpy(beside + n - 4, ".fix");
		f = fopen(beside, "r");
		free(beside);
		if (f == NULL)
			return;
	}
	if (f == NULL)
		fatal("cannot open %s", path);
	while (fgets(line, sizeof line, f) != NULL)
		if (sscanf(line, "%lx %15s", &va, kind) == 2 && strcmp(kind, "sel16") == 0)
			memcpy((void*)(uintptr_t)va, &ds, sizeof ds);
	fclose(f);
}

/* Read a symbol map: lines of address, type, name and size. */
static void
readsyms(char *path)
{
	unsigned char *b;
	char *p, *e, *next, *name;
	long n;
	int cap;
	uint32_t va;

	b = readfile(path, &n);
	cap = 0;
	for (p = (char*)b; *p != '\0'; p = next) {
		e = strchr(p, '\n');
		if (e == NULL) {
			e = p + strlen(p);
			next = e;
		} else
			next = e + 1;
		*e = '\0';
		va = strtoul(p, &p, 16);
		while (*p == ' ')
			p++;
		if (*p == '\0')
			continue;
		p++;
		while (*p == ' ')
			p++;
		name = p;
		while (*p != ' ' && *p != '\0')
			p++;
		*p = '\0';
		if (nsyms == cap) {
			cap = cap ? 2*cap : 1024;
			syms = realloc(syms, cap * sizeof syms[0]);
			if (syms == NULL)
				fatal("out of memory reading %s", path);
		}
		syms[nsyms].va = va;
		syms[nsyms].name = name;
		nsyms++;
	}
}

/* The address of a symbol of the map. */
uintptr_t
sym(char *name)
{
	int i;

	for (i = 0; i < nsyms; i++)
		if (strcmp(syms[i].name, name) == 0)
			return syms[i].va;
	fatal("no symbol %s in the map", name);
	return 0;
}
#else
/*
 * A block of zeros for each name, the image's memory a replay's tests
 * write and read, the name Nbelow bytes into it: the tests reach a
 * datum the map leaves unnamed from the symbol after it (Clip_Funct at
 * ___NFiles-0x44).
 */
uintptr_t
sym(char *name)
{
	static int cap;
	uint8_t *p;
	int i;

	for (i = 0; i < nsyms; i++)
		if (strcmp(syms[i].name, name) == 0)
			return syms[i].va;
	if (nsyms == cap) {
		cap = cap ? 2*cap : 64;
		syms = realloc(syms, cap * sizeof syms[0]);
		if (syms == NULL)
			fatal("out of memory");
	}
	syms[nsyms].name = malloc(strlen(name) + 1);
	p = calloc(1, Nbelow + Nblock);
	if (syms[nsyms].name == NULL || p == NULL)
		fatal("out of memory");
	strcpy(syms[nsyms].name, name);
	syms[nsyms].va = (uintptr_t)(p + Nbelow);
	return syms[nsyms++].va;
}
#endif
/* xorshift32, from the seed */
uint32_t
rnd(void)
{
	seed ^= seed << 13;
	seed ^= seed >> 17;
	seed ^= seed << 5;
	return seed;
}

/* A random number from lo to hi. */
int32_t
rndin(int32_t lo, int32_t hi)
{
	return lo + (int32_t)(rnd() % ((uint32_t)hi - (uint32_t)lo + 1));
}

/*
 * The 387 around a call into the assembly: fpuenter gives it the control
 * word fpucw, its stack empty, or where fpummx says its registers the 80
 * bits of fpuregs, each the lowest byte first, and the state an MMX
 * instruction leaves, every register full, and fpuleave saves it in
 * fpusaved (FNSAVE's 108 bytes) and puts back Linux's, so that the
 * oracle's own code finds it as it expects whatever the assembly left.
 */
uint16_t	fpucw = 0x037f;
int	fpummx;
uint8_t	fpuregs[8][10];
uint8_t	fpusaved[108];

#ifndef REPLAY
void
fpuenter(void)
{
	if (fpummx)
		__asm__ volatile("fninit\n\tfldt 70(%0)\n\tfldt 60(%0)\n\tfldt 50(%0)\n\tfldt 40(%0)\n"
			"\tfldt 30(%0)\n\tfldt 20(%0)\n\tfldt 10(%0)\n\tfldt (%0)" : : "r" (fpuregs) : "memory");
	__asm__ volatile("fninit\n\tfldcw %0" : : "m" (fpucw));
	if (fpummx)
		__asm__ volatile("movd %%mm0, %%eax" : : : "eax");
}

void
fpuleave(void)
{
	static const uint16_t linux = 0x037f;

	__asm__ volatile("fnsave %0\n\tfninit\n\tfldcw %1" : "=m" (fpusaved) : "m" (linux));
}
#else
void
fpuenter(void)
{
}

void
fpuleave(void)
{
}
#endif

/*
 * n bytes more in the running test's digest: each 8 bytes a word, low
 * byte first, which FNV-1a's step takes whole and a shift folds, then
 * the bytes left one at a time, FNV-1a's.
 */
void
digest(const void *p, size_t n)
{
	const uint8_t *b;
	uint64_t w;

	for (b = p; n >= 8; n -= 8, b += 8) {
		w = (uint64_t)b[0] | (uint64_t)b[1]<<8 | (uint64_t)b[2]<<16
			| (uint64_t)b[3]<<24 | (uint64_t)b[4]<<32 | (uint64_t)b[5]<<40
			| (uint64_t)b[6]<<48 | (uint64_t)b[7]<<56;
		hash = (hash ^ w) * fnvprime;
		hash ^= hash >> 32;
	}
	for (; n > 0; n--, b++)
		hash = (hash ^ *b) * fnvprime;
}

/*
 * Whether the n bytes the assembly wrote at a and ours at c agree, ours
 * digested. A replay has ours alone: they agree.
 */
int
same(const void *a, const void *c, size_t n)
{
	digest(c, n);
	return replaying || memcmp(a, c, n) == 0;
}

/* Registers of values apart, for a call to set its arguments in. */
void
regsinit(Regs *r)
{
	r->eax = 0x11111111;
	r->ebx = 0x22222222;
	r->ecx = 0x33333333;
	r->edx = 0x44444444;
	r->esi = 0x55555555;
	r->edi = 0x66666666;
	r->ebp = 0x77777777;
}

/*
 * Whether the registers of mask are the same in a and b, a failure
 * reported for each one apart.
 */
int
regsame(char *what, Regs *a, Regs *b, uint32_t mask)
{
	static char *names[] = { "EAX", "EBX", "ECX", "EDX", "ESI", "EDI", "EBP" };
	uint32_t *x, *y;
	int i, same;

	if (replaying)
		return 1;
	x = &a->eax;
	y = &b->eax;
	same = 1;
	for (i = 0; i < 7; i++) {
		if ((mask & 1u<<i) && x[i] != y[i]) {
			fail("%s: %s %#x, want %#x", what, names[i], x[i], y[i]);
			same = 0;
		}
	}
	return same;
}

static void
usage(void)
{
#ifndef REPLAY
	fprintf(stderr, "usage: asmoracle [-x] [-s seed] [-g gamedir] [-f lba0.fix] [-w vectors] lba0.elf lba0.sym [test...]\n");
#else
	fprintf(stderr, "usage: asmreplay [-d] [-g gamedir] vectors [test...]\n");
#endif
	exit(2);
}

static Test*
findtest(char *name)
{
	int j, k;

	for (j = 0; j < (int)nelem(files); j++)
		for (k = 0; k < *files[j].n; k++)
			if (strcmp(files[j].t[k].name, name) == 0)
				return &files[j].t[k];
	return NULL;
}

/* Whether the command line's tests from i name t, every test when it names none. */
static int
wanted(Test *t, int argc, char **argv, int i)
{
	int a;

	if (i == argc)
		return 1;
	for (a = i; a < argc; a++)
		if (strcmp(argv[a], t->name) == 0)
			return 1;
	return 0;
}

/* t run from seed s, its digest in hash */
static void
run(Test *t, uint32_t s)
{
	seed = s;
	hash = fnvbasis;
	fpuclean();
	t->run();
}

#ifndef REPLAY
typedef struct Result Result;

/* what a test's process sends back */
struct Result
{
	uint64_t	hash;
	int	failures;
};

/*
 * t run from seed s in a process of its own, forked from this one, which
 * runs no test: the digest in hash, the failures in failures, one more
 * where the process died.
 */
static void
alone(Test *t, uint32_t s)
{
	Result r;
	pid_t pid;
	ssize_t n;
	int fd[2], st;

	fflush(NULL);
	if (pipe(fd) < 0)
		fatal("pipe: %s", strerror(errno));
	if ((pid = fork()) < 0)
		fatal("fork: %s", strerror(errno));
	if (pid == 0) {
		close(fd[0]);
		if (!exhaustive)
			alarm(Deadline);
		run(t, s);
		r.hash = hash;
		r.failures = failures;
		fflush(NULL);
		_exit(write(fd[1], &r, sizeof r) == (ssize_t)sizeof r ? 0 : 2);
	}
	close(fd[1]);
	n = read(fd[0], &r, sizeof r);
	close(fd[0]);
	while (waitpid(pid, &st, 0) < 0)
		if (errno != EINTR)
			fatal("waitpid: %s", strerror(errno));
	hash = 0;
	if (WIFSIGNALED(st) && WTERMSIG(st) == SIGALRM) {
		fail("%s: seed %lu: its process ran past %d s", t->name, (unsigned long)s, Deadline);
		return;
	}
	if (n != (ssize_t)sizeof r || !WIFEXITED(st) || WEXITSTATUS(st) != 0) {
		fail("%s: seed %lu: its process died", t->name, (unsigned long)s);
		return;
	}
	hash = r.hash;
	failures = r.failures;
}

static void
eachtest(Test *t, int argc, char **argv, int i, FILE *w, int *ran)
{
	uint32_t s;

	if (!wanted(t, argc, argv, i) || (t->data != NULL && gamedir == NULL))
		return;
	s = seed;
	alone(t, s);
	seed = s;
	if (w != NULL)
		fprintf(w, "%s %lu %016llx%s\n", t->name, (unsigned long)s, (unsigned long long)hash, t->data != NULL ? " d" : "");
	(*ran)++;
}

#ifdef __SANITIZE_ADDRESS__
const char	*__asan_default_options(void);

/*
 * The AddressSanitizer build's options: freed blocks held back 16 MB
 * at most, so that the movies Smacker's tests read, 76 MB the largest,
 * fit in the 32-bit process's addresses.
 */
const char*
__asan_default_options(void)
{
	return "quarantine_size_mb=16";
}
#endif

int
main(int argc, char **argv)
{
	char *vectors, *fixups;
	FILE *w;
	int i, j, k, ran;

	vectors = NULL;
	fixups = NULL;
	for (i = 1; i < argc && argv[i][0] == '-'; i++) {
		if (strcmp(argv[i], "-x") == 0)
			exhaustive = 1;
		else if (strcmp(argv[i], "-s") == 0 && i+1 < argc)
			seed = strtoul(argv[++i], NULL, 0);
		else if (strcmp(argv[i], "-g") == 0 && i+1 < argc)
			gamedir = argv[++i];
		else if (strcmp(argv[i], "-w") == 0 && i+1 < argc)
			vectors = argv[++i];
		else if (strcmp(argv[i], "-f") == 0 && i+1 < argc)
			fixups = argv[++i];
		else
			usage();
	}
	if (argc - i < 2 || seed == 0 || (exhaustive && vectors != NULL))
		usage();
	load(argv[i]);
	arenareserve();
	readsyms(argv[i+1]);
	selectors(fixups, argv[i]);
	i += 2;
	for (k = i; k < argc; k++)
		if (findtest(argv[k]) == NULL)
			fatal("no test %s", argv[k]);
	w = NULL;
	if (vectors != NULL && (w = fopen(vectors, "a")) == NULL)
		fatal("cannot open %s", vectors);
	ran = 0;
	for (j = 0; j < (int)nelem(files); j++)
		for (k = 0; k < *files[j].n; k++)
			eachtest(&files[j].t[k], argc, argv, i, w, &ran);
	if (w != NULL && fclose(w) != 0)
		fatal("cannot write %s", vectors);
	if (ran == 0)
		fatal("no test ran");
	return failures ? 1 : 0;
}
#else
/* t run from seed s and held to the digest want: whether it failed */
static int
one(Test *t, uint32_t s, unsigned long long want)
{
	int n;

	n = failures;
	run(t, s);
	if (hash != want)
		fail("%s: seed %lu: digest %016llx, want %016llx", t->name, (unsigned long)s,
			(unsigned long long)hash, want);
	return failures != n;
}

/* the -1 form's test a[0] from seed a[1], held to the digest a[2]: whether it failed */
static int
oneline(char **a)
{
	Test *t;

	if ((t = findtest(a[0])) == NULL)
		fatal("no test %s", a[0]);
	return one(t, (uint32_t)strtoul(a[1], NULL, 0), strtoull(a[2], NULL, 16));
}

#ifdef _WIN32
/*
 * a for _spawnv, which joins its arguments with blanks: quoted, each
 * quote escaped by a backslash and the backslashes before a quote or
 * the end doubled, as the C runtime splits a command line
 */
static char*
quoted(char *a)
{
	char *q, *p;
	size_t n;

	if ((q = malloc(2*strlen(a) + 3)) == NULL)
		fatal("out of memory");
	p = q;
	*p++ = '"';
	for (;;) {
		for (n = 0; *a == '\\'; a++)
			n++;
		if (*a == '\0' || *a == '"')
			n *= 2;
		while (n-- > 0)
			*p++ = '\\';
		if (*a == '\0')
			break;
		if (*a == '"')
			*p++ = '\\';
		*p++ = *a++;
	}
	*p++ = '"';
	*p = '\0';
	return q;
}

/*
 * t run from seed s and held to want in a process of its own, this
 * program again in its -1 form: whether it failed, or its process died
 */
static int
alone(Test *t, uint32_t s, unsigned long long want)
{
	char exe[MAX_PATH], ss[16], ws[24], *args[8];
	intptr_t st;
	int n;

	if (GetModuleFileNameA(NULL, exe, sizeof exe) == 0)
		fatal("cannot name this program's file");
	snprintf(ss, sizeof ss, "%lu", (unsigned long)s);
	snprintf(ws, sizeof ws, "%016llx", want);
	n = 0;
	args[n++] = quoted(exe);
	if (gamedir != NULL) {
		args[n++] = "-g";
		args[n++] = quoted(gamedir);
	}
	args[n++] = "-1";
	args[n++] = t->name;
	args[n++] = ss;
	args[n++] = ws;
	args[n] = NULL;
	fflush(NULL);
	st = _spawnv(_P_WAIT, exe, (const char *const*)args);
	free(args[0]);
	if (gamedir != NULL)
		free(args[2]);
	/* a process that dies gives its status, a fault's 0xC0000005 negative on 32 bits */
	if (st == -1)
		fatal("cannot run %s: %s", exe, strerror(errno));
	if (st != 0 && st != 1)
		fail("%s: seed %lu: its process died", t->name, (unsigned long)s);
	return st != 0;
}
#else
/*
 * t run from seed s and held to want in a process of its own, forked
 * from this one, which runs no test: whether it failed, or died
 */
static int
alone(Test *t, uint32_t s, unsigned long long want)
{
	pid_t pid;
	int st;

	fflush(NULL);
	if ((pid = fork()) < 0)
		fatal("fork: %s", strerror(errno));
	if (pid == 0) {
		alarm(Deadline);
		st = one(t, s, want);
		fflush(NULL);
		_exit(st);
	}
	while (waitpid(pid, &st, 0) < 0)
		if (errno != EINTR)
			fatal("waitpid: %s", strerror(errno));
	if (WIFEXITED(st) && WEXITSTATUS(st) <= 1)
		return WEXITSTATUS(st);
	if (WIFSIGNALED(st) && WTERMSIG(st) == SIGALRM)
		fail("%s: seed %lu: its process ran past %d s", t->name, (unsigned long)s, Deadline);
	else
		fail("%s: seed %lu: its process died", t->name, (unsigned long)s);
	return 1;
}
#endif

int
main(int argc, char **argv)
{
	char line[256], name[64], data[2], (*lines)[256], (*more)[256];
	unsigned long s;
	unsigned long long want;
	size_t nl, cap, l;
	FILE *f;
	Test *t;
	int i, k, n, ran, bad, dataonly;

	dataonly = 0;
	for (i = 1; i < argc && argv[i][0] == '-'; i++) {
		if (strcmp(argv[i], "-g") == 0 && i+1 < argc)
			gamedir = argv[++i];
		else if (strcmp(argv[i], "-d") == 0)
			dataonly = 1;
		else if (strcmp(argv[i], "-1") == 0 && argc - i == 4)
			return oneline(argv + i + 1);
		else
			usage();
	}
	if (argc - i < 1 || (dataonly && gamedir == NULL))
		usage();
	if ((f = fopen(argv[i], "r")) == NULL)
		fatal("cannot open %s", argv[i]);
	for (k = i+1; k < argc; k++)
		if (findtest(argv[k]) == NULL)
			fatal("no test %s", argv[k]);
	lines = NULL;
	nl = 0;
	cap = 0;
	while (fgets(line, sizeof line, f) != NULL) {
		if (nl == cap) {
			cap = cap != 0 ? 2*cap : 512;
			if ((more = realloc(lines, cap * sizeof lines[0])) == NULL)
				fatal("out of memory");
			lines = more;
		}
		strcpy(lines[nl++], line);
	}
	fclose(f);
	ran = 0;
	bad = 0;
	for (l = 0; l < nl; l++) {
		n = sscanf(lines[l], "%63s %lu %llx %1s", name, &s, &want, data);
		if (n < 3)
			fatal("%s: bad line: %s", argv[i], lines[l]);
		if ((t = findtest(name)) == NULL)
			fatal("%s: no test %s", argv[i], name);
		if (!wanted(t, argc, argv, i+1) || (t->data != NULL && gamedir == NULL)
		|| (dataonly && t->data == NULL))
			continue;
		bad += alone(t, (uint32_t)s, want);
		ran++;
	}
	free(lines);
	if (ran == 0)
		fatal("no test ran");
	return bad != 0 || failures != 0 ? 1 : 0;
}
#endif
