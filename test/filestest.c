#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <time.h>
#ifdef _WIN32
#include <direct.h>
#include <io.h>
#include <sys/utime.h>
#else
#include <unistd.h>
#include <utime.h>
#endif
#include "../sys/dat.h"
#include "../sys/dos.h"
#include "../sys/fns.h"

#ifndef O_BINARY
#define O_BINARY	0
#endif

#ifdef _WIN32
#define dup	_dup
#define dup2	_dup2
#define close	_close
#define fileno	_fileno
#define rmdir	_rmdir
#endif

/*
 * filestest: the game's files as sys/files.c gives them, held to what
 * each call must do, those the game writes in the preferences held in
 * memory while open and put on the disk by a writer.
 *
 *	filestest [-s seed] dir [common]
 *
 * Each case runs in a directory of its own under dir, with preferences,
 * two game directories, read in turn, and a CD, three ways. First each
 * file is written at once by its caller, as cfgtest and a run whose
 * writer thread failed write them. Then a writer's jobs run one at a
 * time when the test chooses, the disk changing only when one runs, but
 * for what a stream writes and the game's copies a stream makes. Then,
 * in four rounds, the jobs run at random, from seed (the time's by
 * default), which is printed. A check of the disk runs the jobs waiting
 * first, and every run of a case leaves the same files.
 *
 * A file is read from the preferences, else from the first game
 * directory that holds it, whatever the case of its name. A file
 * written goes to the preferences, the directories leading to it made,
 * and one opened to append or to read and write is the game's copied
 * there. The game reads what it wrote at once, a queued job dropped for
 * a later one on its file. Removing a file removes the preferences'. A
 * write the disk refuses is printed and keeps its bytes for the run,
 * and a run's private files are removed as their directory is first
 * read. A stream opened to write, as the log's, takes the bytes on
 * their way first and gives the listing its file's size at its close. A
 * directory watcommkdir makes takes files at once. A file in memory
 * fills a hole with zeros, refuses the reads and writes its open leaves
 * out and writes past 64 MB, and the port's handles stop at 16.
 * _dos_findfirst lists the preferences' and the game's files as one,
 * sorted whatever the case, however many: in C:\LBA2\SAVE each name a
 * DOS path names, in its own case and of 245 characters at most, but
 * the private names, and elsewhere 8.3 names in upper case, each dated
 * as its file within DOS's dates. A Save bound read only at SAVE, as
 * the Classic's, lists under the preferences' copy a write over one of
 * its files makes, and comes back when a removal takes that copy, and
 * FileReadOnly holds for its files alone. A file whose host's path runs
 * past the port's 1024 bytes is read from the next game directory that
 * holds it, never under its name cut to fit, and a write of it is
 * refused. A name kept with ISO 9660's last dot, README., is read as
 * README where the name itself is missing. The CD, D:, is read alone.
 * Given the Classic's Common, a game directory, each jingle
 * MUSIC\NAME.WAV, LOGADPCM, JADPCM01 and TADPCM1, which it holds as
 * Music\NAME.ogg and Music\track1.ogg, is a WAV file of 16-bit samples,
 * its header that of its OGG's rate, channels and frames, its samples
 * those the decoder gives from the start, read through in parts and
 * sought back and forth, and a jingle it lacks opens none, nor one of
 * its Music as the CD's root. Each failure is a line, and filestest
 * exits 1 after any.
 */

int	portopen(const char*, int, ...);
int	portclose(int);
int	portread(int, void*, unsigned);
int	portwrite(int, const void*, unsigned);
long	portlseek(int, long, int);
FILE*	portfopen(const char*, const char*);
int	portfclose(FILE*);
int	portremove(const char*);
int	portutime(const char*, struct utimbuf*);
int	watcommkdir(const char*);

enum
{
	Npath = 1024,
	Nmany = 1100,	/* past the found list's first 512 entries and their double */
	Rounds = 4,
	Maxfile = 64<<20,	/* sys/files.c's */
	Nport = 16,	/* sys/files.c's: the port's own handles open at once */
};

enum
{
	Mnone,		/* each file written at once by its caller */
	Mstep,		/* the jobs run one at a time when the test says */
	Mrandom,	/* the jobs run at random */
};

typedef struct Dfile Dfile;
typedef struct Disk Disk;

/* A file of the disk, named by its path below the directory read. */
struct Dfile
{
	char	name[Npath];
	uint8_t	*b;
	uint32_t	len;
};

/* The files of a directory and of its directories. */
struct Disk
{
	Dfile	*f;
	int	n;
	int	max;
};

/* a file's time, and the year since 1980 its DOS date must hold */
static struct
{
	char		*name;
	long long	t;	/* seconds since 1970, UTC */
	int		held;	/* by every host's time_t, utime and stat */
	int		year;
} datecases[] = {
	{"Y1969.HQR", -17236800, 0, 0},	/* 1969-06-15 12:00 */
	{"Y1975.HQR", 172065600, 1, 0},	/* 1975-06-15 12:00 */
	{"Y2026.HQR", 1781524800, 1, 46},	/* 2026-06-15 12:00 */
	{"Y2110.HQR", 4432276800, 0, 127},	/* 2110-06-15 12:00 */
};

static char	cdhome[] = "cd/LBA2";	/* the CD's directory of the game */
static char	top[Npath];	/* the run's directory */
static char	root[Npath];	/* the case's directory */
static char	*runname;
static int	casenum;
static int	failed;
static int	mode;
static uint32_t	state;	/* rnd's */
static Disk	last;	/* the preferences as the last job left them */
static int	waits;	/* the writer's waits, which the test's hook stands in for */
static int	saved;	/* stderr, while a case's is captured */
static FILE	*capf;

void
fatal(char *fmt, ...)
{
	va_list arg;

	va_start(arg, fmt);
	fprintf(stderr, "filestest: ");
	vfprintf(stderr, fmt, arg);
	fprintf(stderr, "\n");
	va_end(arg);
	exit(2);
}

static void
fail(const char *fmt, ...)
{
	va_list arg;

	va_start(arg, fmt);
	fprintf(stderr, "filestest: %s, case %d: ", runname, casenum);
	vfprintf(stderr, fmt, arg);
	fprintf(stderr, "\n");
	va_end(arg);
	failed = 1;
}

/* xorshift32 over state, kept nonzero */
static uint32_t
rnd(void)
{
	state ^= state << 13;
	state ^= state >> 17;
	state ^= state << 5;
	return state;
}

/* The host's path of name under the case's directory. */
static char*
host(const char *name)
{
	static char buf[4][Npath];
	static int i;

	i = (i + 1) % 4;
	if (snprintf(buf[i], sizeof buf[i], "%s/%s", root, name) >= (int)sizeof buf[i])
		fatal("%s/%s: too long", root, name);
	return buf[i];
}

#ifdef _WIN32
static void
mkdirs(const char *path)
{
	char p[Npath], *s;

	snprintf(p, sizeof p, "%s", path);
	for (s = p + 1; *s != '\0'; s++)
		if (*s == '/') {
			*s = '\0';
			_mkdir(p);
			*s = '/';
		}
	_mkdir(p);
}
#else
static void
mkdirs(const char *path)
{
	char p[Npath], *s;

	snprintf(p, sizeof p, "%s", path);
	for (s = p + 1; *s != '\0'; s++)
		if (*s == '/') {
			*s = '\0';
			mkdir(p, 0777);
			*s = '/';
		}
	mkdir(p, 0777);
}
#endif

/* Whether the host's path names a directory. */
static int
hostdir(const char *path)
{
	struct stat st;

	return stat(path, &st) == 0 && S_ISDIR(st.st_mode);
}

static void
cleardisk(Disk *d)
{
	int i;

	for (i = 0; i < d->n; i++)
		free(d->f[i].b);
	d->n = 0;
}

/* The file name of d, NULL where it lacks it. */
static Dfile*
diskfile(Disk *d, const char *name)
{
	int i;

	for (i = 0; i < d->n; i++)
		if (strcmp(d->f[i].name, name) == 0)
			return &d->f[i];
	return NULL;
}

/* d's file name set to the n bytes of b, added where d lacks it. */
static void
setfile(Disk *d, const char *name, const void *b, uint32_t n)
{
	Dfile *f;

	f = diskfile(d, name);
	if (f == NULL) {
		if (d->n == d->max) {
			d->max = d->max > 0 ? 2*d->max : 64;
			d->f = realloc(d->f, (size_t)d->max * sizeof d->f[0]);
			if (d->f == NULL)
				fatal("no memory");
		}
		f = &d->f[d->n++];
		snprintf(f->name, sizeof f->name, "%s", name);
	} else
		free(f->b);
	f->b = malloc(n > 0 ? n : 1);
	if (f->b == NULL)
		fatal("no memory");
	if (n > 0)
		memcpy(f->b, b, n);
	f->len = n;
}

/* The files of dir and of its directories into d, each named by its path below the first with slashes. */
static void
readtree(const char *dir, const char *below, Disk *d)
{
	char path[Npath], name[Npath];
	struct stat st;
	struct dirent *e;
	uint8_t *b;
	DIR *dp;
	FILE *f;

	dp = opendir(dir);
	if (dp == NULL)
		return;
	while ((e = readdir(dp)) != NULL) {
		if (strcmp(e->d_name, ".") == 0 || strcmp(e->d_name, "..") == 0)
			continue;
		if (snprintf(path, sizeof path, "%s/%s", dir, e->d_name) >= (int)sizeof path
		|| snprintf(name, sizeof name, "%s%s", below, e->d_name) >= (int)sizeof name - 1)
			fatal("%s/%s: too long", dir, e->d_name);
		if (stat(path, &st) < 0)
			continue;
		if (S_ISDIR(st.st_mode)) {
			strcat(name, "/");
			readtree(path, name, d);
			continue;
		}
		b = malloc(st.st_size > 0 ? (size_t)st.st_size : 1);
		f = fopen(path, "rb");
		if (b == NULL || f == NULL || (st.st_size > 0 && fread(b, 1, (size_t)st.st_size, f) != (size_t)st.st_size))
			fatal("cannot read %s", path);
		fclose(f);
		setfile(d, name, b, (uint32_t)st.st_size);
		free(b);
	}
	closedir(dp);
}

/* Whether a holds b's files, with the same bytes, why saying where they part. */
static int
samedisk(Disk *a, Disk *b, char *why, size_t n)
{
	Dfile *f;
	int i;

	for (i = 0; i < a->n; i++) {
		f = diskfile(b, a->f[i].name);
		if (f == NULL) {
			snprintf(why, n, "%s in the one alone", a->f[i].name);
			return 0;
		}
		if (f->len != a->f[i].len || memcmp(f->b, a->f[i].b, f->len) != 0) {
			snprintf(why, n, "%s of %lu and %lu bytes apart", f->name,
				(unsigned long)a->f[i].len, (unsigned long)f->len);
			return 0;
		}
	}
	if (a->n != b->n) {
		snprintf(why, n, "%d files and %d", a->n, b->n);
		return 0;
	}
	return 1;
}

/* The preferences as the disk holds them, taken as the last job left them. */
static void
snap(void)
{
	cleardisk(&last);
	readtree(host("pref"), "", &last);
}

/* With the jobs run when the test says, the preferences as the last job left them. */
static void
same(void)
{
	char why[2*Npath];
	Disk d;

	memset(&d, 0, sizeof d);
	readtree(host("pref"), "", &d);
	if (!samedisk(&d, &last, why, sizeof why))
		fail("the disk changed with no job run: %s", why);
	cleardisk(&d);
	free(d.f);
}

/* After a call that writes: with the jobs run when the test says, the disk as the last job left it, and with the jobs at random, some run. */
static void
after(void)
{
	int n;

	switch (mode) {
	case Mnone:
		break;
	case Mstep:
		same();
		break;
	case Mrandom:
		for (n = rnd()%3; n > 0 && stepwrite(); n--)
			;
		break;
	}
}

/* The jobs waiting run, and the disk then taken as the last job left it: how many ran. */
static int
settle(void)
{
	int n;

	n = 0;
	if (mode != Mnone)
		while (stepwrite())
			n++;
	snap();
	return n;
}

/*
 * The writer's lock, for files.c, the test standing in for its thread:
 * a wait runs the next job, and with the jobs run at random, so may the
 * taking of the lock, as the thread would finish one between two calls.
 */
static void
hook(int op)
{
	if (op == Wwait)
		waits++;
	if (op == Wwait && !stepwrite())
		fatal("a wait with no job to run");
	if (op == Wlock && mode == Mrandom && rnd()%4 == 0)
		stepwrite();
}

/* The case's stderr kept, to see what files.c prints. */
static void
capture(void)
{
	fflush(stderr);
	capf = fopen(host("stderr"), "w+");
	if (capf == NULL)
		fatal("cannot write %s", host("stderr"));
	saved = dup(2);
	if (saved < 0 || dup2(fileno(capf), 2) < 0)
		fatal("cannot capture stderr");
}

/* stderr given back, the lines kept printed but those starting with want: how many did. */
static int
captured(char *want)
{
	char line[512];
	int n;

	fflush(stderr);
	dup2(saved, 2);
	close(saved);
	rewind(capf);
	n = 0;
	while (fgets(line, sizeof line, capf) != NULL)
		if (strncmp(line, want, strlen(want)) == 0)
			n++;
		else
			fputs(line, stderr);
	fclose(capf);
	return n;
}

/* The host's file name under the case's directory written with s, a file of the preferences taken as on the disk. */
static void
put(const char *name, const char *s)
{
	FILE *f;
	char *p, *slash;

	p = host(name);
	slash = strrchr(p, '/');
	*slash = '\0';
	mkdirs(p);
	*slash = '/';
	if ((f = fopen(p, "wb")) == NULL || fputs(s, f) == EOF || fclose(f) != 0)
		fatal("cannot write %s", p);
	if (strncmp(name, "pref/", 5) == 0)
		setfile(&last, name + 5, s, (uint32_t)strlen(s));
}

/* The host's file name under the case's directory, read into buf: its bytes, -1 where it is missing. */
static int
get(const char *name, char *buf, size_t n)
{
	FILE *f;
	size_t k;

	if ((f = fopen(host(name), "rb")) == NULL)
		return -1;
	k = fread(buf, 1, n - 1, f);
	buf[k] = '\0';
	fclose(f);
	return (int)k;
}

/* Whether the host's file under the case's directory holds s, the jobs waiting run first. */
static void
holds(const char *name, const char *s)
{
	char buf[256];

	settle();
	if (get(name, buf, sizeof buf) < 0)
		fail("%s: missing, want \"%s\"", name, s);
	else if (strcmp(buf, s) != 0)
		fail("%s: \"%s\", want \"%s\"", name, buf, s);
}

/* Whether the host's file under the case's directory is missing, the jobs waiting run first. */
static void
missing(const char *name)
{
	char buf[256];

	settle();
	if (get(name, buf, sizeof buf) >= 0)
		fail("%s: holds \"%s\", want none", name, buf);
}

/* The game's file name read whole through the port, into buf: -1 where it opens none. */
static int
readall(const char *name, char *buf, size_t n)
{
	int fd, k;

	if ((fd = portopen(name, O_RDONLY|O_BINARY)) < 0)
		return -1;
	k = portread(fd, buf, (unsigned)(n - 1));
	if (k < 0)
		k = 0;
	buf[k] = '\0';
	portclose(fd);
	return k;
}

/* Whether the game reads s from name. */
static void
reads(const char *name, const char *s)
{
	char buf[256];

	if (readall(name, buf, sizeof buf) < 0)
		fail("game's %s: opens none, want \"%s\"", name, s);
	else if (strcmp(buf, s) != 0)
		fail("game's %s: \"%s\", want \"%s\"", name, buf, s);
}

/* The game's file name written whole with s, opened with flags. */
static void
writeall(const char *name, int flags, const char *s)
{
	int fd;
	size_t n;

	if ((fd = portopen(name, flags|O_BINARY, 0666)) < 0) {
		fail("game's %s: cannot open to write", name);
		return;
	}
	n = strlen(s);
	if (portwrite(fd, s, (unsigned)n) != (int)n)
		fail("game's %s: short write", name);
	if (portclose(fd) != 0)
		fail("game's %s: close fails", name);
	after();
}

/* The game's file name removed, as want says it must be: 0 or -1. */
static void
removes(const char *name, int want)
{
	int r;

	r = portremove(name);
	if (r != want)
		fail("game's %s: remove gives %d, want %d", name, r, want);
	after();
}

/* A line appended to the game's file name as LogPrintf appends one, through a stream. */
static void
logline(const char *name, const char *s)
{
	FILE *f;

	if ((f = portfopen(name, "ab+")) == NULL) {
		fail("game's %s: no stream to append", name);
		return;
	}
	if (fputs(s, f) == EOF)
		fail("game's %s: the stream's write fails", name);
	if (portfclose(f) != 0)
		fail("game's %s: the stream's close fails", name);
	snap();
}

/*
 * The names _dos_findfirst lists for pattern and attr, each with its
 * size and dir for a directory, a line each, in buf.
 */
static void
list(const char *pattern, unsigned attr, char *buf, size_t n)
{
	struct find_t ft;
	unsigned r;
	size_t k;

	buf[0] = '\0';
	k = 0;
	for (r = _dos_findfirst(pattern, attr, &ft); r == 0 && k < n; r = _dos_findnext(&ft))
		k += (size_t)snprintf(buf + k, n - k, "%s %lu%s\n", ft.name, (unsigned long)ft.size,
			(ft.attrib & _A_SUBDIR) ? " dir" : "");
}

/* Whether _dos_findfirst lists want for pattern and attr. */
static void
listsattr(const char *pattern, unsigned attr, const char *want)
{
	char buf[2048];

	list(pattern, attr, buf, sizeof buf);
	if (strcmp(buf, want) != 0)
		fail("%s lists \"%s\", want \"%s\"", pattern, buf, want);
}

/* Whether _dos_findfirst lists want for pattern's files. */
static void
lists(const char *pattern, const char *want)
{
	listsattr(pattern, _A_NORMAL, want);
}

/* DOS's date and time of t, as _dos_findfirst gives a file's, its year within 1980 to 2107. */
static void
dosdate(time_t t, int year, unsigned *wdate, unsigned *wtime)
{
	struct tm *tm;

	tm = localtime(&t);
	if (tm == NULL) {
		*wdate = 1<<5 | 1;
		*wtime = 0;
		return;
	}
	if (year < 0)
		year = tm->tm_year < 80 ? 0 : tm->tm_year - 80 > 127 ? 127 : tm->tm_year - 80;
	*wdate = (unsigned)(year<<9 | (tm->tm_mon + 1)<<5 | tm->tm_mday);
	*wtime = (unsigned)(tm->tm_hour<<11 | tm->tm_min<<5 | tm->tm_sec/2);
}

/*
 * The order of the layers, the case of names, and a path below a
 * missing directory or below a file, which names none though the top
 * holds a file of its last part's name, on the disk or in memory.
 */
static void
layers(void)
{
	char buf[8];

	put("pref/X.LBA", "pref's x");
	put("game0/ONE.TXT", "game0's one");
	put("game1/one.txt", "game1's one");
	put("game1/Two.Txt", "game1's two");
	put("pref/two.txt", "pref's two");
	put("game1/THREE.TXT", "game1's three");
	reads("C:\\LBA2\\ONE.TXT", "game0's one");
	reads("one.txt", "game0's one");
	reads("C:\\LBA2\\TWO.TXT", "pref's two");
	reads("three.TXT", "game1's three");
	if (readall("FOUR.TXT", buf, sizeof buf) >= 0)
		fail("FOUR.TXT opens, want none");
	reads("X.LBA", "pref's x");
	writeall("Y.LBA", O_WRONLY|O_CREAT|O_TRUNC, "game's y");
	if (readall("NODIR\\X.LBA", buf, sizeof buf) >= 0 || readall("NODIR\\Y.LBA", buf, sizeof buf) >= 0)
		fail("NODIR\\X.LBA or NODIR\\Y.LBA opens, want none");
	if (readall("X.LBA\\X.LBA", buf, sizeof buf) >= 0 || readall("Y.LBA\\Y.LBA", buf, sizeof buf) >= 0)
		fail("X.LBA\\X.LBA or Y.LBA\\Y.LBA opens, want none");
}

/*
 * A new file, and a file written whole over another: the game reads the
 * last bytes at once, the disk gets them when their job runs, and a job
 * queued for a file is dropped for a later one.
 */
static void
rewrites(void)
{
	int n;

	writeall("C:\\LBA2\\SAVE\\NEW.LBA", O_WRONLY|O_CREAT|O_TRUNC, "first");
	reads("C:\\LBA2\\SAVE\\NEW.LBA", "first");
	holds("pref/SAVE/NEW.LBA", "first");
	writeall("C:\\LBA2\\SAVE\\NEW.LBA", O_WRONLY|O_CREAT|O_TRUNC, "second, longer");
	reads("C:\\LBA2\\SAVE\\NEW.LBA", "second, longer");
	lists("C:\\LBA2\\SAVE\\*.*", "NEW.LBA 14\n");
	writeall("save\\new.lba", O_WRONLY|O_CREAT|O_TRUNC, "third");
	reads("C:\\LBA2\\SAVE\\NEW.LBA", "third");
	lists("C:\\LBA2\\SAVE\\*.*", "NEW.LBA 5\n");
	n = settle();
	if (mode == Mstep && n != 1)
		fail("the rewrites' jobs: %d where 1 was due", n);
	holds("pref/SAVE/NEW.LBA", "third");
	reads("C:\\LBA2\\SAVE\\NEW.LBA", "third");
}

/* A game's file opened to append, and one opened to read and write. */
static void
copies(void)
{
	int fd;

	put("game1/LOG.TXT", "start");
	if ((fd = portopen("LOG.TXT", O_WRONLY|O_APPEND|O_BINARY)) < 0)
		fail("LOG.TXT: cannot open to append");
	else {
		if (portlseek(fd, 0, SEEK_SET) != 0 || portwrite(fd, ", more", 6) != 6)
			fail("LOG.TXT: short write");
		portclose(fd);
		after();
	}
	reads("LOG.TXT", "start, more");
	holds("pref/LOG.TXT", "start, more");
	holds("game1/LOG.TXT", "start");
	put("game0/DATA.BIN", "abcdef");
	if ((fd = portopen("DATA.BIN", O_RDWR|O_BINARY)) < 0)
		fail("DATA.BIN: cannot open to read and write");
	else {
		if (portlseek(fd, 2, SEEK_SET) != 2 || portwrite(fd, "XY", 2) != 2)
			fail("DATA.BIN: cannot write at 2");
		portclose(fd);
		after();
	}
	reads("DATA.BIN", "abXYef");
	holds("pref/DATA.BIN", "abXYef");
	holds("game0/DATA.BIN", "abcdef");
	put("game0/SAME.BIN", "as it was");
	if ((fd = portopen("SAME.BIN", O_RDWR|O_BINARY)) < 0)
		fail("SAME.BIN: cannot open to read and write");
	else {
		portclose(fd);
		after();
	}
	holds("pref/SAME.BIN", "as it was");
	if ((fd = portopen("NONE.BIN", O_RDWR|O_BINARY)) >= 0) {
		fail("NONE.BIN, missing: opens to read and write without O_CREAT");
		portclose(fd);
	}
}

/* Removals, of the preferences' files, with new bytes on their way, and of the game's. */
static void
removals(void)
{
	char buf[16];

	put("pref/OLD.LBA", "old");
	writeall("OLD.LBA", O_WRONLY|O_CREAT|O_TRUNC, "new");
	removes("C:\\LBA2\\OLD.LBA", 0);
	if (readall("OLD.LBA", buf, sizeof buf) >= 0)
		fail("OLD.LBA opens once removed");
	lists("C:\\LBA2\\OLD.*", "");
	missing("pref/OLD.LBA");
	put("game0/KEEP.TXT", "kept");
	removes("KEEP.TXT", -1);
	holds("game0/KEEP.TXT", "kept");
	writeall("OLD.LBA", O_WRONLY|O_CREAT|O_TRUNC, "back");
	reads("OLD.LBA", "back");
	holds("pref/OLD.LBA", "back");
}

/*
 * The game's data files warmed: with a writer, a job for each HQR file
 * and each of LBA2's islands among a game directory's own files, which
 * runs after the writes asked before and after it, and endwrites drops
 * those left. The game's other files, its subdirectories, a directory
 * bound below the top, the CD and the preferences stay out.
 */
static void
warms(void)
{
	char buf[256], err[256];
	int n;

	mkdirs(host("other"));
	if (bindpath(0, "VIDEO", host("other"), err, sizeof err) < 0)
		fail("VIDEO bound to other: %s", err);
	put("other/I.HQR", "i");
	put("game0/A.HQR", "a");
	put("game0/b.ile", "b");
	put("game1/C.Obl", "c");
	put("game1/D.TXT", "d");
	put("game0/FLA/E.HQR", "e");
	mkdirs(host("game1/H.HQR"));
	put("cd/F.HQR", "f");
	put("pref/G.HQR", "g");
	warmgame();
	writeall("C:\\LBA2\\SAVE\\S0021.LBA", O_WRONLY|O_CREAT|O_TRUNC, "first");
	if (mode == Mstep) {
		if (!stepwrite())
			fail("the jobs: none run after a write and the files to warm");
		else if (get("pref/SAVE/S0021.LBA", buf, sizeof buf) < 0)
			fail("the files warmed before the write asked after them");
		snap();
	}
	n = settle();
	if (mode == Mstep && n != 3)
		fail("the files warmed: %d where 3 were due", n);
	holds("pref/SAVE/S0021.LBA", "first");
	warmgame();
	n = waits;
	endwrites();
	if (waits != n)
		fail("endwrites waited on the files to warm");
	if (stepwrite())
		fail("a file warmed after endwrites");
}

/* The listing: the layers as one, 8.3 names in upper case, sorted, once each. */
static void
listings(void)
{
	put("game1/b.hqr", "bb");
	put("game0/A.HQR", "a");
	put("pref/c.Hqr", "ccc");
	put("game1/A.HQR", "other");
	put("game0/long name.hqr", "x");
	put("game0/TOOLONGNAME.HQR", "x");
	lists("C:\\LBA2\\*.HQR", "A.HQR 1\nB.HQR 2\nC.HQR 3\n");
	lists("*.hqr", "A.HQR 1\nB.HQR 2\nC.HQR 3\n");
	put("game0/A.TXT", "a");
	put("game0/AB.TXT", "ab");
	writeall("ABC.TXT", O_WRONLY|O_CREAT|O_TRUNC, "abc");
	lists("A?.TXT", "A.TXT 1\nAB.TXT 2\n");
	lists("A*C.TXT", "A.TXT 1\nAB.TXT 2\nABC.TXT 3\n");
	lists("?.TXT", "A.TXT 1\n");
}

/*
 * A listing of more entries than the found list starts with, through
 * the layers: each listed once, the first layer's, sorted.
 */
static void
many(void)
{
	char name[Npath], want[32];
	struct find_t ft;
	unsigned r;
	int n;

	for (n = 0; n < Nmany; n++) {
		snprintf(name, sizeof name, "%s/F%04d.HQR", n%2 == 0 ? "pref" : "game0", n);
		put(name, "x");
		if (n%10 == 0) {
			snprintf(name, sizeof name, "game1/f%04d.hqr", n);
			put(name, "yy");
		}
	}
	n = 0;
	r = _dos_findfirst("*.HQR", _A_NORMAL, &ft);
	while (r == 0 && n < Nmany) {
		snprintf(want, sizeof want, "F%04d.HQR", n);
		if (strcmp(ft.name, want) != 0 || ft.size != 1) {
			fail("*.HQR lists %s %lu as its entry %d, want %s 1", ft.name,
				(unsigned long)ft.size, n, want);
			return;
		}
		n++;
		r = _dos_findnext(&ft);
	}
	if (r == 0 || n != Nmany)
		fail("*.HQR lists %s%d entries, want %d", r == 0 ? "more than " : "", n, Nmany);
}

/*
 * A file's date and time as DOS's words, its year within DOS's 1980 to
 * 2107, and a time localtime cannot give DOS's first day. A time the
 * host's time_t, utime or stat gives back otherwise, as Wine's stat
 * gives back 1969's and 2110's, is passed by, and fails where
 * datecases marks it held. Every file is dated before the preferences
 * are first read.
 */
static void
dates(void)
{
	char name[Npath];
	struct find_t ft;
	struct utimbuf ut;
	struct stat st;
	time_t t;
	unsigned wdate, wtime;
	int i, dated[nelem(datecases)];

	for (i = 0; i < (int)nelem(datecases); i++) {
		t = (time_t)datecases[i].t;
		snprintf(name, sizeof name, "pref/%s", datecases[i].name);
		put(name, "x");
		ut.actime = t;
		ut.modtime = t;
		dated[i] = (long long)t == datecases[i].t && utime(host(name), &ut) == 0
			&& stat(host(name), &st) == 0 && st.st_mtime == t;
		if (!dated[i] && datecases[i].held)
			fail("%s: cannot date it %lld", name, datecases[i].t);
	}
	for (i = 0; i < (int)nelem(datecases); i++) {
		if (!dated[i])
			continue;
		if (_dos_findfirst(datecases[i].name, _A_NORMAL, &ft) != 0) {
			fail("%s lists nothing", datecases[i].name);
			continue;
		}
		dosdate((time_t)datecases[i].t, datecases[i].year, &wdate, &wtime);
		if (ft.wr_date != wdate || ft.wr_time != wtime)
			fail("%s: date %#x, time %#x, want %#x, %#x", datecases[i].name, ft.wr_date, ft.wr_time, wdate, wtime);
	}
}

/*
 * The saves' folder, C:\LBA2\SAVE: its names in their own case, long or
 * spaced ones too, its directories' names as well, and 8.3 names in
 * upper case below it and elsewhere.
 */
static void
saves(void)
{
	char want[256];

	put("pref/SAVE/En prison.LBA", "spaced");
	put("game0/SAVE/Zoe 31 .LBA", "a space before the dot");
	put("game1/SAVE/Parachutes.LBA", "ten");
	put("pref/SAVE/Cochons.LBA", "short");
	put("pref/SAVE/.x.LBA", "dot");
	put("pref/SAVE/shoot/lba00001.pcx", "shot");
	put("pref/SAVE/shoot/long shot.pcx", "long");
	put("pref/VOX/en_000.vox", "voice");
	put("pref/VOX/long voice.vox", "long");
	snprintf(want, sizeof want, "%s", ".x.LBA 3\nCochons.LBA 5\nEn prison.LBA 6\nParachutes.LBA 3\nZoe 31 .LBA 22\n");
	lists("C:\\LBA2\\SAVE\\*.LBA", want);
	lists("save\\*.lba", want);
	listsattr("C:\\LBA2\\SAVE\\*.*", _A_SUBDIR,
		".x.LBA 3\nCochons.LBA 5\nEn prison.LBA 6\nParachutes.LBA 3\nshoot 0 dir\nZoe 31 .LBA 22\n");
	reads("C:\\LBA2\\SAVE\\En prison.LBA", "spaced");
	reads("SAVE\\ZOE 31 .LBA", "a space before the dot");
	reads("SAVE\\Parachutes.LBA", "ten");
	lists("C:\\LBA2\\SAVE\\shoot\\*.PCX", "LBA00001.PCX 4\n");
	lists("C:\\LBA2\\VOX\\*.VOX", "EN_000.VOX 5\n");
}

#ifndef _WIN32
/*
 * The saves' folder's names a Windows host refuses or whose path runs
 * past its 260 characters: a \ and a : left out, 245 characters in, 246
 * out.
 */
static void
longsaves(void)
{
	char name[Npath], path[Npath], want[512];
	size_t n;

	put("pref/SAVE/En prison.LBA", "spaced");
	put("pref/SAVE/a\\b.LBA", "x");
	put("pref/SAVE/a:b.LBA", "x");
	n = 245 - strlen(".LBA");
	memset(name, 'z', n);
	strcpy(name + n, ".LBA");
	snprintf(path, sizeof path, "pref/SAVE/%s", name);
	put(path, "245");
	snprintf(path, sizeof path, "pref/SAVE/y%s", name);
	put(path, "246");
	snprintf(want, sizeof want, "En prison.LBA 6\n%s 3\n", name);
	lists("C:\\LBA2\\SAVE\\*.LBA", want);
	snprintf(path, sizeof path, "SAVE\\%s", name);
	reads(path, "245");
	writeall(path, O_WRONLY|O_CREAT|O_TRUNC, "written back");
	snprintf(path, sizeof path, "pref/SAVE/%s", name);
	holds(path, "written back");
}
#endif

/*
 * A Save bound read only at SAVE, as the Classic's: a write over one of
 * its files goes to the preferences, whose copy lists in its place, in
 * its own spelling, and a removal takes the preferences' copy alone.
 */
static void
bound(void)
{
	char at[] = "SAVE", dir[Npath], err[256];

	put("classic/Save/En prison.LBA", "classic's");
	put("classic/Save/Zoe 31 .LBA", "classic's zoe");
	put("classic/Save/Parachutes.LBA", "classic's ten");
	put("pref/SAVE/ZOE 31 .LBA", "port's zoe");
	snprintf(dir, sizeof dir, "%s", host("classic/Save"));
	if (bindpath(0, at, dir, err, sizeof err) < 0) {
		fail("bindpath %s: %s", dir, err);
		return;
	}
	lists("C:\\LBA2\\SAVE\\*.LBA", "En prison.LBA 9\nParachutes.LBA 13\nZOE 31 .LBA 10\n");
	reads("C:\\LBA2\\SAVE\\En prison.LBA", "classic's");
	if (!FileReadOnly("C:\\LBA2\\SAVE\\Parachutes.LBA"))
		fail("SAVE\\Parachutes.LBA, the bound Save's: FileReadOnly false");
	writeall("C:\\LBA2\\SAVE\\En prison.LBA", O_WRONLY|O_CREAT|O_TRUNC, "port's own");
	reads("C:\\LBA2\\SAVE\\En prison.LBA", "port's own");
	lists("C:\\LBA2\\SAVE\\*.LBA", "En prison.LBA 10\nParachutes.LBA 13\nZOE 31 .LBA 10\n");
	holds("pref/SAVE/En prison.LBA", "port's own");
	holds("classic/Save/En prison.LBA", "classic's");
	if (!FileReadOnly("SAVE\\En prison.LBA"))
		fail("SAVE\\En prison.LBA, the preferences' copy over the bound Save's: FileReadOnly false");
	removes("C:\\LBA2\\SAVE\\Parachutes.LBA", -1);
	holds("classic/Save/Parachutes.LBA", "classic's ten");
	removes("C:\\LBA2\\SAVE\\En prison.LBA", 0);
	reads("C:\\LBA2\\SAVE\\En prison.LBA", "classic's");
	lists("C:\\LBA2\\SAVE\\*.LBA", "En prison.LBA 9\nParachutes.LBA 13\nZOE 31 .LBA 10\n");
	missing("pref/SAVE/En prison.LBA");
	holds("classic/Save/En prison.LBA", "classic's");
	writeall("C:\\LBA2\\SAVE\\Mine.LBA", O_WRONLY|O_CREAT|O_TRUNC, "mine");
	if (FileReadOnly("SAVE\\Mine.LBA"))
		fail("SAVE\\Mine.LBA, the preferences' alone: FileReadOnly true");
	if (FileReadOnly("SAVE\\None.LBA"))
		fail("SAVE\\None.LBA, missing: FileReadOnly true");
	if (FileReadOnly("SAVE"))
		fail("SAVE, a directory: FileReadOnly true");
}

/* The CD, read alone. */
static void
cd(void)
{
	FILE *f;

	put("cd/LBA2/VOICE.VOX", "voice");
	put("cd/README.TXT", "readme");
	reads("D:\\LBA2\\VOICE.VOX", "voice");
	reads("D:\\README.TXT", "readme");
	if (portopen("D:\\LBA2\\VOICE.VOX", O_WRONLY|O_TRUNC|O_BINARY) >= 0)
		fail("D:\\LBA2\\VOICE.VOX opens to write");
	if ((f = portfopen("D:\\NEW.TXT", "wb")) != NULL) {
		fail("D:\\NEW.TXT opens to write");
		portfclose(f);
	}
	holds("cd/LBA2/VOICE.VOX", "voice");
	missing("cd/NEW.TXT");
}

/*
 * A write the disk refuses, a directory made where the save goes once
 * SAVE was read: with a writer the game reads the save, the failure is
 * printed and the save keeps its bytes for the run. Written at once,
 * the open is refused. Written again once the directory is gone, the
 * save reaches the disk.
 */
static void
refused(void)
{
	int fd, n;

	put("pref/SAVE/A.LBA", "a");
	lists("C:\\LBA2\\SAVE\\*.LBA", "A.LBA 1\n");
	mkdirs(host("pref/SAVE/B.LBA"));
	capture();
	fd = portopen("C:\\LBA2\\SAVE\\B.LBA", O_WRONLY|O_CREAT|O_TRUNC|O_BINARY, 0666);
	if (mode == Mnone) {
		if (fd >= 0) {
			fail("SAVE\\B.LBA over a directory: opens to write");
			portclose(fd);
		}
	} else if (fd < 0)
		fail("SAVE\\B.LBA: cannot open to write");
	else {
		if (portwrite(fd, "bytes", 5) != 5)
			fail("SAVE\\B.LBA: short write");
		portclose(fd);
		after();
		reads("C:\\LBA2\\SAVE\\B.LBA", "bytes");
		settle();
		reads("C:\\LBA2\\SAVE\\B.LBA", "bytes");
		lists("C:\\LBA2\\SAVE\\*.LBA", "A.LBA 1\nB.LBA 5\n");
	}
	if (rmdir(host("pref/SAVE/B.LBA")) < 0)
		fatal("cannot remove %s", host("pref/SAVE/B.LBA"));
	snap();
	writeall("C:\\LBA2\\SAVE\\B.LBA", O_WRONLY|O_CREAT|O_TRUNC, "again");
	n = captured("lba2: writing SAVE/B.LBA: ");
	if (n != (mode == Mnone ? 0 : 1))
		fail("the failure printed %d times", n);
	reads("C:\\LBA2\\SAVE\\B.LBA", "again");
	holds("pref/SAVE/B.LBA", "again");
}

/*
 * A run's start. With a writer, the private files a run ended in a job
 * left are removed as their directory is first read, the preferences'
 * and SAVE's, and the preferences' test of a new file removes its own.
 * Written at once, they stay, and the test removes them.
 */
static void
start(void)
{
	put("pref/lba2.cfg", "cfg");
	put("pref/.lbaw-lba2.cfg.new", "half");
	put("pref/SAVE/S1.LBA", "one");
	put("pref/SAVE/.lbaw-S1.LBA.new", "half");
	reads("lba2.cfg", "cfg");
	lists("C:\\LBA2\\SAVE\\*.*", "S1.LBA 3\n");
	if (mode == Mnone) {
		holds("pref/.lbaw-lba2.cfg.new", "half");
		holds("pref/SAVE/.lbaw-S1.LBA.new", "half");
		remove(host("pref/.lbaw-lba2.cfg.new"));
		remove(host("pref/SAVE/.lbaw-S1.LBA.new"));
	} else {
		missing("pref/.lbaw-lba2.cfg.new");
		missing("pref/SAVE/.lbaw-S1.LBA.new");
	}
	missing("pref/.lbaw-probe.new");
	writeall("lba2.cfg", O_WRONLY|O_CREAT|O_TRUNC, "cfg again");
	holds("pref/lba2.cfg", "cfg again");
}

/*
 * The log's streams (lib386/system/logprint.c): made empty, then
 * appended to and closed a line at a time, the listing giving the file's
 * size at each close, and a stream opened to append over bytes on their
 * way taking them first.
 */
static void
logs(void)
{
	FILE *f;

	if ((f = portfopen("C:\\LBA2\\ADELINE.LOG", "wb")) == NULL) {
		fail("ADELINE.LOG: no stream to write");
		return;
	}
	portfclose(f);
	snap();
	lists("C:\\LBA2\\*.LOG", "ADELINE.LOG 0\n");
	logline("C:\\LBA2\\ADELINE.LOG", "one\r\n");
	lists("C:\\LBA2\\*.LOG", "ADELINE.LOG 5\n");
	logline("C:\\LBA2\\ADELINE.LOG", "two\r\n");
	lists("C:\\LBA2\\*.LOG", "ADELINE.LOG 10\n");
	reads("C:\\LBA2\\ADELINE.LOG", "one\r\ntwo\r\n");
	writeall("C:\\LBA2\\NOTE.TXT", O_WRONLY|O_CREAT|O_TRUNC, "on its way");
	logline("C:\\LBA2\\NOTE.TXT", ", appended");
	reads("C:\\LBA2\\NOTE.TXT", "on its way, appended");
	lists("C:\\LBA2\\*.TXT", "NOTE.TXT 20\n");
	holds("pref/NOTE.TXT", "on its way, appended");
	holds("pref/ADELINE.LOG", "one\r\ntwo\r\n");
	writeall("C:\\LBA2\\OVER.TXT", O_WRONLY|O_CREAT|O_TRUNC, "the job's");
	if ((f = portfopen("C:\\LBA2\\OVER.TXT", "wb")) == NULL)
		fail("OVER.TXT: no stream to write");
	else {
		if (fputs("the stream's", f) == EOF)
			fail("OVER.TXT: the stream's write fails");
		portfclose(f);
	}
	snap();
	reads("C:\\LBA2\\OVER.TXT", "the stream's");
	holds("pref/OVER.TXT", "the stream's");
	put("game0/OLD.LOG", "the game's");
	logline("C:\\LBA2\\OLD.LOG", ", ours");
	reads("OLD.LOG", "the game's, ours");
	holds("pref/OLD.LOG", "the game's, ours");
	holds("game0/OLD.LOG", "the game's");
}

/*
 * Directories made as the 1997 code makes VOX and SAVE\SHOOT
 * (AddDirIfNot): on the disk at once and in the view, a file written
 * into one, a name taken refused, and one whose parent is missing
 * refused.
 */
static void
madedirs(void)
{
	if (watcommkdir("C:\\LBA2\\VOX") != 0)
		fail("mkdir VOX fails");
	if (!hostdir(host("pref/VOX")))
		fail("VOX: not on the disk");
	listsattr("C:\\LBA2\\*.*", _A_SUBDIR, "VOX 0 dir\n");
	writeall("C:\\LBA2\\VOX\\EN_000.VOX", O_WRONLY|O_CREAT|O_TRUNC, "voice");
	lists("C:\\LBA2\\VOX\\*.VOX", "EN_000.VOX 5\n");
	if (watcommkdir("vox") == 0)
		fail("mkdir of VOX again succeeds");
	if (watcommkdir("C:\\LBA2\\SAVE\\SHOOT") == 0)
		fail("mkdir SAVE\\SHOOT before SAVE succeeds");
	if (watcommkdir("C:\\LBA2\\SAVE") != 0 || watcommkdir("C:\\LBA2\\SAVE\\SHOOT") != 0)
		fail("mkdir SAVE then SAVE\\SHOOT fails");
	writeall("C:\\LBA2\\SAVE\\SHOOT\\LBA00001.PCX", O_WRONLY|O_CREAT|O_TRUNC, "shot");
	lists("C:\\LBA2\\SAVE\\SHOOT\\*.PCX", "LBA00001.PCX 4\n");
	holds("pref/SAVE/SHOOT/LBA00001.PCX", "shot");
	holds("pref/VOX/EN_000.VOX", "voice");
}

/*
 * A file of the preferences in memory: a write past its end filling
 * with zeros, a read of a file opened to write alone and a write of one
 * opened to read refused, a read past its end giving none, a write past
 * 64 MB refused, and the port's own handles refused past 16 open.
 */
static void
memory(void)
{
	char buf[64], name[32];
	uint8_t *big;
	int fd, i, fds[Nport+1];

	if ((fd = portopen("C:\\LBA2\\HOLE.BIN", O_WRONLY|O_CREAT|O_TRUNC|O_BINARY, 0666)) < 0) {
		fail("HOLE.BIN: cannot open to write");
		return;
	}
	if (portlseek(fd, 4, SEEK_SET) != 4 || portwrite(fd, "end", 3) != 3)
		fail("HOLE.BIN: cannot write past its end");
	if (portread(fd, buf, 1) != -1)
		fail("HOLE.BIN, opened to write: a read succeeds");
	portclose(fd);
	after();
	if ((fd = portopen("C:\\LBA2\\HOLE.BIN", O_RDONLY|O_BINARY)) < 0)
		fail("HOLE.BIN: cannot open to read");
	else {
		if (portread(fd, buf, sizeof buf) != 7 || memcmp(buf, "\0\0\0\0end", 7) != 0)
			fail("HOLE.BIN: its hole not zeros");
		if (portread(fd, buf, 1) != 0)
			fail("HOLE.BIN: a read at its end gives bytes");
		if (portlseek(fd, 100, SEEK_SET) != 100 || portread(fd, buf, 1) != 0)
			fail("HOLE.BIN: a read past its end gives bytes");
		if (portwrite(fd, "x", 1) != -1)
			fail("HOLE.BIN, opened to read: a write succeeds");
		portclose(fd);
	}
	settle();
	if (get("pref/HOLE.BIN", buf, sizeof buf) != 7 || memcmp(buf, "\0\0\0\0end", 7) != 0)
		fail("pref/HOLE.BIN: not its 7 bytes");
	big = calloc(1, (size_t)Maxfile + 1);
	if (big == NULL)
		fatal("no memory");
	if ((fd = portopen("C:\\LBA2\\BIG.BIN", O_WRONLY|O_CREAT|O_TRUNC|O_BINARY, 0666)) < 0)
		fail("BIG.BIN: cannot open to write");
	else {
		if (portwrite(fd, big, (unsigned)Maxfile + 1) != -1)
			fail("BIG.BIN: a write past 64 MB succeeds");
		if (portwrite(fd, big, 10) != 10)
			fail("BIG.BIN: a short write fails");
		portclose(fd);
		after();
	}
	free(big);
	for (i = 0; i <= Nport; i++) {
		snprintf(name, sizeof name, "C:\\LBA2\\H%02d.BIN", i);
		fds[i] = portopen(name, O_WRONLY|O_CREAT|O_TRUNC|O_BINARY, 0666);
	}
	if (fds[Nport] >= 0)
		fail("a 17th handle of the port's own opens");
	for (i = 0; i <= Nport; i++)
		if (fds[i] >= 0)
			portclose(fds[i]);
	after();
	lists("C:\\LBA2\\H??.BIN", "H00.BIN 0\nH01.BIN 0\nH02.BIN 0\nH03.BIN 0\nH04.BIN 0\nH05.BIN 0\n"
		"H06.BIN 0\nH07.BIN 0\nH08.BIN 0\nH09.BIN 0\nH10.BIN 0\nH11.BIN 0\nH12.BIN 0\nH13.BIN 0\n"
		"H14.BIN 0\nH15.BIN 0\n");
	holds("pref/BIG.BIN", "");
}

/*
 * Dates by utime: a file on the disk dated there and in the listing, a
 * file whose bytes are on their way dated now by its write, and a
 * game's file left as it is, in the game's directory alone.
 */
static void
utimes(void)
{
	struct find_t ft;
	struct utimbuf ut;
	struct stat st;
	unsigned wdate, wtime;

	put("pref/VOX/EN_000.VOX", "voice");
	put("game0/VOX/EN_001.VOX", "the game's");
	ut.actime = ut.modtime = 1000000000;	/* 2001-09-09 */
	if (portutime("C:\\LBA2\\VOX\\EN_000.VOX", &ut) != 0)
		fail("utime VOX\\EN_000.VOX fails");
	if (stat(host("pref/VOX/EN_000.VOX"), &st) != 0 || st.st_mtime != ut.modtime)
		fail("VOX\\EN_000.VOX: the disk's date not utime's");
	dosdate(ut.modtime, -1, &wdate, &wtime);
	if (_dos_findfirst("C:\\LBA2\\VOX\\EN_000.VOX", _A_NORMAL, &ft) != 0 || ft.wr_date != wdate
	|| ft.wr_time != wtime)
		fail("VOX\\EN_000.VOX: the listing's date not utime's");
	writeall("C:\\LBA2\\VOX\\EN_002.VOX", O_WRONLY|O_CREAT|O_TRUNC, "new");
	if (portutime("C:\\LBA2\\VOX\\EN_002.VOX", NULL) != 0)
		fail("utime VOX\\EN_002.VOX fails");
	if (portutime("C:\\LBA2\\VOX\\EN_001.VOX", &ut) != 0)
		fail("utime VOX\\EN_001.VOX, the game's, fails");
	if (stat(host("game0/VOX/EN_001.VOX"), &st) != 0 || st.st_mtime == ut.modtime)
		fail("VOX\\EN_001.VOX: the game's file dated");
	snap();
	missing("pref/VOX/EN_001.VOX");
	holds("game0/VOX/EN_001.VOX", "the game's");
	holds("pref/VOX/EN_002.VOX", "new");
	if (portutime("C:\\LBA2\\VOX\\EN_009.VOX", NULL) == 0)
		fail("utime VOX\\EN_009.VOX, missing, succeeds");
	if (hostdir(host("pref/NOVOX")) || portutime("C:\\LBA2\\NOVOX\\EN_009.VOX", NULL) == 0
	|| hostdir(host("pref/NOVOX")))
		fail("utime NOVOX\\EN_009.VOX, missing: succeeds or makes NOVOX");
	writeall("C:\\LBA2\\VOX\\EN_003.VOX", O_WRONLY|O_CREAT|O_TRUNC, "written");
	settle();
	ut.actime = ut.modtime = 1000;
	if (utime(host("pref/VOX/EN_003.VOX"), &ut) != 0)
		fatal("cannot date %s", host("pref/VOX/EN_003.VOX"));
	if (portutime("C:\\LBA2\\VOX\\EN_003.VOX", NULL) != 0)
		fail("utime VOX\\EN_003.VOX fails");
	if (stat(host("pref/VOX/EN_003.VOX"), &st) != 0 || st.st_mtime == 1000)
		fail("VOX\\EN_003.VOX, written: utime leaves the disk's date");
}

#ifndef _WIN32
/* A directory below dir whose path has len bytes, made, its path in out, which holds Npath bytes. */
static void
deepdir(char *out, const char *dir, size_t len)
{
	size_t k, part;

	k = strlen(dir);
	if (k + 2 > len || len >= Npath)
		fatal("%s: no room for a directory of %lu bytes", dir, (unsigned long)len);
	memcpy(out, dir, k + 1);
	while (k < len) {
		if (len - k <= 201)
			part = len - k - 1;
		else
			part = len - k - 3 < 200 ? len - k - 3 : 200;
		out[k++] = '/';
		memset(out + k, 'd', part);
		k += part;
		out[k] = '\0';
		mkdirs(out);
	}
}

/* The host's file name in the host's directory dir written with s, its path past Npath bytes if need be. */
static void
putat(const char *dir, const char *name, const char *s)
{
	char path[2*Npath];
	FILE *f;

	snprintf(path, sizeof path, "%s/%s", dir, name);
	if ((f = fopen(path, "wb")) == NULL || fputs(s, f) == EOF || fclose(f) != 0)
		fatal("cannot write %s", path);
}

/*
 * A game directory at the edge of the port's paths, before game1: its
 * LONG.CFG read while the file's path fits in 1024 bytes, and past that
 * game1's, where the name cut to fit, LONG.CF, or the directory itself
 * would be read. Then preferences of 1018 bytes, where LONGDIR is too
 * long a part and X after it fits: LONGDIR\X read from game0, its X
 * left unread, and a write of it refused. Then preferences of 1000
 * bytes whose SAVE holds A.LBA and a save of 27 characters, whose path
 * runs past the port's 1024 bytes: SAVE\*.LBA lists A.LBA alone, never
 * the long save with the size of the file its name cut to fit names.
 */
static void
longpath(void)
{
	static size_t lens[] = {1014, 1015, 1022, 1023};
	char deep[Npath], save[Npath], g0[Npath], g1[Npath], cd[Npath], pref[Npath], *game[2], *cds[1];
	int i, fd;

	put("game0/LONGDIR/X", "game0's");
	put("game1/LONG.CFG", "game1's");
	strcpy(pref, host("pref"));
	strcpy(g0, host("game0"));
	strcpy(g1, host("game1"));
	strcpy(cd, host("cd"));
	cds[0] = cd;
	for (i = 0; i < (int)nelem(lens); i++) {
		deepdir(deep, host("deep"), lens[i]);
		putat(deep, "LONG.CFG", "deep");
		putat(deep, "LONG.CF", "cut");
		game[0] = deep;
		game[1] = g1;
		setdirs(pref, game, 2, cds, 1);
		reads("LONG.CFG", lens[i] + strlen("/LONG.CFG") < Npath ? "deep" : "game1's");
	}
	deepdir(deep, host("deeppref"), 1018);
	putat(deep, "X", "pref's");
	game[0] = g0;
	game[1] = g1;
	setdirs(deep, game, 2, cds, 1);
	reads("LONGDIR\\X", "game0's");
	if ((fd = portopen("LONGDIR\\X", O_WRONLY|O_CREAT|O_TRUNC|O_BINARY, 0666)) >= 0) {
		fail("LONGDIR\\X opens to write past the preferences' 1024 bytes");
		portclose(fd);
	}
	reads("LONGDIR\\X", "game0's");
	deepdir(deep, host("deepsave"), 1000);
	if (snprintf(save, sizeof save, "%s/SAVE", deep) >= (int)sizeof save)
		fatal("%s/SAVE: too long", deep);
	mkdirs(save);
	putat(save, "A.LBA", "a");
	putat(save, "ABCDEFGHIJKLMNOPQRSTUVW.LBA", "long");
	putat(save, "ABCDEFGHIJKLMNOPQ", "decoy");
	setdirs(deep, game, 2, cds, 1);
	lists("C:\\LBA2\\SAVE\\*.LBA", "A.LBA 1\n");
	reads("SAVE\\A.LBA", "a");
	setdirs(pref, game, 2, cds, 1);
}

/*
 * A copy of the CD whose root keeps ISO 9660's last dot, README., read
 * as README, and a directory holding the name in another case and,
 * made after it, the name with a last dot in eight cases, where the
 * name itself is read whatever order the host lists them in.
 */
static void
lastdot(void)
{
	static char *dots[] = {"README.", "readme.", "Readme.", "ReadMe.", "rEADME.", "READme.", "readME.", "ReAdMe."};
	char name[64];
	int i;

	put("cd/README.", "dot");
	reads("D:\\README", "dot");
	put("cd/BOTH/readme", "none");
	for (i = 0; i < (int)nelem(dots); i++) {
		snprintf(name, sizeof name, "cd/BOTH/%s", dots[i]);
		put(name, "dot");
	}
	reads("D:\\BOTH\\README", "none");
}
#endif

/*
 * The jingle name of the Classic's Music file ogg under common, read
 * through the port against the samples the decoder gives from the
 * start.
 */
static void
jingle(const char *common, const char *name, const char *ogg)
{
	static int16_t s[8192];
	static uint8_t got[5000];
	uint8_t h[44], *want;
	char path[Npath];
	Decoder *dec;
	uint32_t rate, channels, size, at, k, i, n;
	uint64_t frames, m;
	int fd;

	if (findhost(common, ogg, path, sizeof path) != 0 || (dec = decopen(path)) == NULL) {
		fail("%s: no %s to decode", name, ogg);
		return;
	}
	decinfo(dec, &rate, &channels, &frames);
	size = 44 + (uint32_t)frames*2*channels;
	want = malloc(size - 44);
	if (want == NULL)
		fatal("no memory");
	for (at = 0; (m = decread(dec, s, sizeof s / sizeof s[0] / channels)) > 0; at += n)
		for (n = 0; n < (uint32_t)m*2*channels; n++)
			want[at+n] = (uint8_t)((uint16_t)s[n/2] >> 8*(n%2));
	decclose(dec);
	if ((fd = portopen(name, O_RDONLY|O_BINARY)) < 0) {
		fail("%s: opens none, want %s decoded", name, ogg);
		free(want);
		return;
	}
	if (portlseek(fd, 0, SEEK_END) != (long)size || portlseek(fd, 0, SEEK_SET) != 0
	|| portread(fd, h, sizeof h) != (int)sizeof h)
		fail("%s: %ld bytes, want %lu", name, portlseek(fd, 0, SEEK_END), (unsigned long)size);
	else if (memcmp(h, "RIFF", 4) != 0 || memcmp(h+8, "WAVEfmt ", 8) != 0 || memcmp(h+36, "data", 4) != 0
	|| h[20] != 1 || h[22] != channels || (uint32_t)(h[24] | h[25]<<8 | h[26]<<16) != rate || h[34] != 16
	|| (uint32_t)(h[40] | h[41]<<8 | h[42]<<16 | (uint32_t)h[43]<<24) != size - 44)
		fail("%s: a header other than 16-bit PCM of %lu channels at %lu Hz", name, (unsigned long)channels, (unsigned long)rate);
	for (at = 0; at < size - 44; at += k) {
		k = size - 44 - at < sizeof got ? size - 44 - at : sizeof got;
		if (portread(fd, got, k) != (int)k || memcmp(got, want + at, k) != 0) {
			fail("%s: the samples' bytes from %lu", name, (unsigned long)at);
			break;
		}
	}
	/* sought back and forth, into a frame's middle */
	for (i = 0; i < 4; i++) {
		at = (uint32_t)((uint64_t)(size - 44) * (7 - 2*i) / 9) | 1;
		k = 3001;
		if (portlseek(fd, (long)(44 + at), SEEK_SET) != (long)(44 + at) || portread(fd, got, k) != (int)k
		|| memcmp(got, want + at, k) != 0)
			fail("%s: the samples' bytes from %lu, sought", name, (unsigned long)at);
	}
	portclose(fd);
	free(want);
}

/*
 * The Classic's Common as the game's directory, its jingles read as the
 * 1997 code names them, and as the CD's root, where they stay its own.
 */
static void
music(const char *dir, const char *common)
{
	char pref[Npath], *game[1], *cds[1];
	int fd;

	if (snprintf(root, sizeof root, "%s/music", dir) >= (int)sizeof root)
		fatal("%s: too long", dir);
	runname = "music";
	mkdirs(host("pref"));
	strcpy(pref, host("pref"));
	game[0] = (char*)common;
	cds[0] = (char*)common;
	setdirs(pref, game, 1, cds, 1);
	jingle(common, "C:\\LBA2\\MUSIC\\LOGADPCM.WAV", "Music/LOGADPCM.ogg");
	jingle(common, "music\\jadpcm01.wav", "Music/jadpcm01.ogg");
	jingle(common, "MUSIC\\TADPCM1.WAV", "Music/track1.ogg");
	if ((fd = portopen("MUSIC\\TADPCM6.WAV", O_RDONLY|O_BINARY)) >= 0) {
		fail("MUSIC\\TADPCM6.WAV opens, where the Classic has no tune of it");
		portclose(fd);
	}
	if ((fd = portopen("MUSIC\\NONE.WAV", O_RDONLY|O_BINARY)) >= 0) {
		fail("MUSIC\\NONE.WAV opens");
		portclose(fd);
	}
	if ((fd = portopen("D:\\MUSIC\\JADPCM01.WAV", O_RDONLY|O_BINARY)) >= 0) {
		fail("D:\\MUSIC\\JADPCM01.WAV opens, the CD's Music read as the game's");
		portclose(fd);
	}
}

/*
 * Every bind a start can make: -g and -c each given the most times the
 * port takes, then the configuration file beside the program and its
 * text, the last game directory's and the last CD's files read.
 */
static void
binds(void)
{
	char dir[Ngame+Ncd][Npath], name[64], pref[Npath], *game[Ngame], *cds[Ncd];
	int i;

	for (i = 0; i < Ngame+Ncd; i++) {
		snprintf(name, sizeof name, i < Ngame ? "g%d/G%d.TXT" : "c%d/C%d.TXT", i, i);
		put(name, name);
		snprintf(name, sizeof name, i < Ngame ? "g%d" : "c%d", i);
		strcpy(dir[i], host(name));
		if (i < Ngame)
			game[i] = dir[i];
		else
			cds[i-Ngame] = dir[i];
	}
	put("prog/LBA2.CFG", "the program's");
	strcpy(pref, host("pref"));
	if (setprogdir(host("prog")) != 0)
		fail("%s refused", host("prog"));
	setdirs(pref, game, Ngame, cds, Ncd);
	bindconfig("LBA2.CFG", "the text");
	reads("G7.TXT", "g7/G7.TXT");
	reads("D:\\C15.TXT", "c15/C15.TXT");
	reads("LBA2.CFG", "the program's");
	setprogdir("");
}

static void (*cases[])(void) = {
	layers,
	rewrites,
	copies,
	removals,
	listings,
	many,
	dates,
	saves,
#ifndef _WIN32
	longsaves,
#endif
	bound,
	cd,
	binds,
	refused,
	start,
	logs,
	madedirs,
	memory,
	utimes,
	warms,
#ifndef _WIN32
	longpath,
	lastdot,
#endif
};

/* Case n run in a directory of its own under the run's, its writer as the mode has it. */
static void
runcase(int n)
{
	char *game[2], *cds[1];
	char pref[Npath], g0[Npath], g1[Npath], cd[Npath];

	casenum = n;
	if (snprintf(root, sizeof root, "%s/case%d", top, n) >= (int)sizeof root)
		fatal("%s: too long", top);
	mkdirs(host("pref"));
	mkdirs(host("game0"));
	mkdirs(host("game1"));
	mkdirs(host(cdhome));
	strcpy(pref, host("pref"));
	strcpy(g0, host("game0"));
	strcpy(g1, host("game1"));
	strcpy(cd, host("cd"));
	game[0] = g0;
	game[1] = g1;
	cds[0] = cd;
	setdirs(pref, game, 2, cds, 1);
	setprogdir("");
	setwriter(mode == Mnone ? NULL : hook);
	snap();
	cases[n]();
	endwrites();
	setwriter(NULL);
	snap();
}

/* Every case run in dir/name, in a mode, the random jobs drawn from s. */
static void
runall(const char *dir, char *name, int m, uint32_t s)
{
	int n;

	runname = name;
	mode = m;
	state = s != 0 ? s : 1;
	if (snprintf(top, sizeof top, "%s/%s", dir, name) >= (int)sizeof top)
		fatal("%s/%s: too long", dir, name);
	for (n = 0; n < (int)nelem(cases); n++)
		runcase(n);
}

/* The preferences each case left in run a and in run b, under dir: the same. */
static void
compare(const char *dir, char *a, char *b)
{
	char why[2*Npath], pa[Npath], pb[Npath];
	Disk da, db;
	int n;

	runname = b;
	memset(&da, 0, sizeof da);
	memset(&db, 0, sizeof db);
	for (n = 0; n < (int)nelem(cases); n++) {
		casenum = n;
		snprintf(pa, sizeof pa, "%s/%s/case%d/pref", dir, a, n);
		snprintf(pb, sizeof pb, "%s/%s/case%d/pref", dir, b, n);
		readtree(pa, "", &da);
		readtree(pb, "", &db);
		if (!samedisk(&da, &db, why, sizeof why))
			fail("the files left apart from %s's: %s", a, why);
		cleardisk(&da);
		cleardisk(&db);
	}
	free(da.f);
	free(db.f);
}

int
main(int argc, char **argv)
{
	char run[32];
	uint32_t seed;
	int i, r;

	seed = (uint32_t)time(NULL);
	i = 1;
	if (argc > 2 && strcmp(argv[1], "-s") == 0) {
		seed = (uint32_t)strtoul(argv[2], NULL, 10);
		i = 3;
	}
	if (argc - i != 1 && argc - i != 2) {
		fprintf(stderr, "usage: filestest [-s seed] dir [common]\n");
		return 2;
	}
	printf("filestest: seed %lu\n", (unsigned long)seed);
	fflush(stdout);
	runall(argv[i], "none", Mnone, 0);
	runall(argv[i], "step", Mstep, 0);
	for (r = 1; r <= Rounds; r++) {
		snprintf(run, sizeof run, "random%d", r);
		runall(argv[i], run, Mrandom, seed + (uint32_t)r);
	}
	compare(argv[i], "none", "step");
	for (r = 1; r <= Rounds; r++) {
		snprintf(run, sizeof run, "random%d", r);
		compare(argv[i], "none", run);
	}
	if (argc - i == 2)
		music(argv[i], argv[i+1]);
	if (failed)
		return 1;
	printf("filestest: ok\n");
	return 0;
}
