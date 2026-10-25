#include <ctype.h>
#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <time.h>
#ifdef _WIN32
#include <direct.h>
#include <io.h>
#include <sys/utime.h>
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#else
#include <unistd.h>
#include <utime.h>
#endif
#include "dat.h"
#include "dos.h"
#include "fns.h"

/*
 * The game's files, as DOS gave them to the 1997 code, on the host's.
 * The game sees itself in C:\LBA2, its current directory once main has
 * gone there, and the CD in D:. C:\LBA2 is the preferences, where
 * everything written goes (the saves, the voice cache, lba2.cfg's
 * changes, the log), over what is bound at its paths (bindpath): the
 * game's directories at its top (the CD's LBA2 directory, a copy of it
 * or another version's install, one or more), each read where the ones
 * before it lack a file, and what an install binds besides (install.c):
 * a CD's image's directory (bindimage), a file alone, decoded where it
 * stands for a WAV file (bindfile), a text of the port's (bindtext). D:
 * is the CDs' roots bound in turn (bindcds), each a directory or a CD's
 * image (cdimage.c), whose files are read through handles of the port's
 * own, Hport and on, and whose audio tracks are TRACK02.WAV and on at
 * its root, WAV files of 16-bit stereo at 44100 Hz, as
 * tools/cdtracks.py writes them. Each part of a path is found whatever
 * its case. In the game's directories, a jingle the 1997 code names
 * MUSIC\NAME.WAV where they hold none is the Classic's Music\NAME.ogg,
 * TADPCMn's its Music\trackn.ogg, as its ListJingle names them, decoded
 * (decode.c) and read through a handle of the port's own as a WAV file
 * of 16-bit samples at the file's rate, which MSS's streams play as
 * they play the CD's IMA ADPCM files. A file opened to write is the
 * preferences', the directories leading to it made, held in memory
 * while open, a handle of the port's own, its bytes the file's, the
 * game's copied, or empty with O_TRUNC, and goes to the disk whole at
 * its close, as LBA1's port puts its own: a job writes a file's bytes
 * to a private name beside it, syncs them and renames that over the
 * file, or removes a file. With a writer (setwriter, its thread
 * sdl.c's), the writes and removals wait for it in the order asked, the
 * game's data files it reads once at the start (warmgame) taken after
 * them where none waits, and each directory of the preferences is read
 * once, at its first use, into a view that every lookup of it answers
 * from, so that the game sees its writes at once and waits neither on
 * the disk nor on a directory, which a rename holds while ext4 flushes
 * the file's data. Without a writer each job is done at once and the
 * disk answers. A stream fopen opens to write goes to the disk at once,
 * the bytes on their way first, and the view takes its file's size and
 * date at its close. C:\ holds LBA2 alone, and the other drives
 * nothing. The old code calls the C library's functions that take a
 * path, or a handle these give, through sys/compat.h's names for these.
 */

#ifndef O_BINARY
#define O_BINARY	0
#endif

enum
{
	Npath = 1024,	/* a host's path */
	Ndos = 260,	/* a DOS path: _MAX_PATH */
	Gamedrive = 'C',
	Cddrive = 'D',
	Nfound = 512,	/* the found list's first entries, doubled as it grows */
	Nname = 256,	/* a name a search gives: find_t's */
	Nomore = 18,	/* DOS's error: no more files */
	Nodir = 3,	/* DOS's error: path not found */
	Maxfile = 64<<20,	/* a file of the preferences held in memory grows to this at most */
	Tries = 20,	/* Windows: an open, rename or remove tried this often */
	Pause = 50,	/* ms between two tries */
	Nstream = 8,	/* the streams open to write in the preferences at once */
	Nbind = Ngame + Ncd + Nrow + 3,	/* -g's and -c's, or an install's own, its saves' and -c's, then lba.cfg's file and text */
	Nport = 16,	/* the files of the port's own handles open at once */
	Hport = 0x6000,	/* the first of those handles, past the host's */
	Raw = 2352,	/* an audio frame's bytes */
	Wavhead = 44,	/* a WAV file's bytes before its samples */
	Ncoded = 4096,	/* the frames of a decoded file held at once */
};

/* where a DOS path lies */
enum
{
	Wnone,	/* on a drive the port lacks, or on C: outside LBA2 */
	Wcroot,	/* C:\ */
	Wgame,	/* C:\LBA2 and below */
	Wcd,	/* the CD */
};

typedef struct Bind Bind;
typedef struct Place Place;
typedef struct Pfile Pfile;
typedef struct Dirs Dirs;
typedef struct Found Found;
typedef struct Entry Entry;
typedef struct Job Job;
typedef struct Stream Stream;

/*
 * What is bound at a game path: a host's directory or a CD's image, the
 * files below the path read from it, or a file alone, the path's own.
 */
struct Bind
{
	int	cd;	/* the path is on the CD, else in C:\LBA2 */
	char	path[Ndos];	/* below there, its parts separated by /, "" for the top */
	char	dir[Npath];	/* the host's directory, image or file */
	Image	*img;	/* dir's image, else NULL */
	char	in[Ndos];	/* the image's directory bound, "" for its root */
	int	file;	/* dir a file bound alone */
	int	coded;	/* that file read as a WAV file, decoded */
	const char	*text;	/* the port's text bound alone, else NULL */
};

/*
 * Where a game path's file lies: on the host, or in a CD's image as a
 * file or an audio track, or on the host as a file to decode.
 */
struct Place
{
	char	path[Npath];	/* the host's, img NULL */
	Image	*img;
	uint32_t	start;	/* the image's file's first sector */
	uint32_t	size;	/* its bytes */
	int32_t	track;	/* the image's audio track TRACKnn.WAV names, else 0 */
	int	coded;	/* path an MP3 or Ogg Vorbis file, read as a WAV file */
	const char	*text;	/* the port's text, else NULL */
	int	dir;	/* a directory */
};

/*
 * A file of a CD's image open, or one of its audio tracks or a file
 * decoded, as a WAV file, or a file of the preferences in memory.
 */
struct Pfile
{
	int	open;
	Image	*img;
	uint32_t	start;	/* the file's first sector */
	int32_t	track;	/* the track's number, else 0 */
	const char	*text;	/* the port's text, else NULL */
	Decoder	*dec;	/* a file decoded, else NULL */
	uint32_t	channels;	/* its samples' */
	uint64_t	next;	/* the frame dec gives next */
	int16_t	*buf;	/* its frames decoded from first on, nbuf of them */
	uint64_t	first;
	uint32_t	nbuf;
	uint8_t	head[Wavhead];	/* the WAV header */
	int	mem;	/* a file of the preferences in memory (memhandle) */
	uint8_t	*b;	/* its bytes */
	uint32_t	room;	/* the bytes b holds room for */
	int	rd;	/* opened for reading */
	int	wr;	/* opened for writing */
	int	append;	/* each write at its end */
	int	changed;	/* to be written at its close */
	char	name[Ndos];	/* its path in C:\LBA2, with slashes */
	uint32_t	size;	/* the bytes */
	uint32_t	pos;	/* the next */
};

struct Dirs
{
	char	pref[Npath];
	Bind	bind[Nbind];	/* read in this order, after pref */
	int	nbind;
	char	prog[Npath];	/* the program's directory, which bindconfig reads */
};

/* an entry _dos_findfirst found */
struct Found
{
	char		name[Nname];
	uint8_t		attrib;
	uint32_t	size;
	uint16_t	date;
	uint16_t	time;
};

/* What the view holds of a name of a directory of the preferences. */
enum
{
	Edisk,		/* a file on the disk */
	Edir,		/* a directory */
	Ebytes,		/* a file whose bytes the disk is still to get */
	Egone,		/* removed */
};

struct Entry
{
	char	name[Nname];	/* as spelled */
	int	state;
	uint8_t	*b;	/* Ebytes' */
	uint32_t	len;	/* a file's size */
	time_t	mtime;
	uint64_t	job;	/* the last job naming it */
	Entry	*sub;	/* Edir's entries */
	int	listed;	/* Edir's read from the disk into sub */
	Entry	*next;
};

/* A job of the writer's, and where it stands. */
enum
{
	Jwrite,		/* the bytes, whole, as the file */
	Jremove,	/* the file removed */
	Jwarm,		/* the game's file read to its end, for the page cache to hold */
};

enum
{
	Jqueued,
	Jbusy,
	Jdone,
	Jfailed,
};

struct Job
{
	int	op;
	int	state;	/* under the writer's lock */
	int	err;	/* a failure's errno */
	uint64_t	num;
	char	name[Npath];	/* the preferences' path, with slashes */
	char	path[Npath];	/* the file's on the host */
	char	tmp[Npath];	/* the private name beside it a write goes to first */
	uint8_t	*b;	/* Jwrite's, its own copy */
	uint32_t	len;
	uint64_t	after;	/* Jremove's: the write that holds the bytes, whose failure keeps the file */
	Job	*next;
};

/* A stream portfopen opened to write in the preferences, and its file. */
struct Stream
{
	FILE	*f;	/* NULL where free */
	char	rel[Ndos];	/* its path in C:\LBA2, with slashes */
	char	path[Npath];	/* the host's */
};

static Dirs	dirs;
static Pfile	pfiles[Nport];
static Stream	streams[Nstream];
static Entry	top = {.state = Edir};	/* the preferences' own directory, while a writer runs */
static int	writable;	/* the preferences take new files */
static Job	*jobs;	/* the writer's, in the order asked, under its lock */
static uint64_t	njob;	/* the jobs numbered so far */
static int	ending;	/* the writer's loop to end, under its lock */
static void	(*hook)(int);	/* the writer's lock, NULL to do every job at once */
static char	*warmed[] = {".hqr", ".ile", ".obl"};	/* the endings of the game's data files the writer reads once */
static char	privstart[] = ".lbaw-";	/* a private name's start, and its end */
static char	privend[] = ".new";
static int	drive = Gamedrive;	/* DOS's current drive */
static char	cdir[Ndos] = "LBA2";	/* C:'s current directory, its parts separated by / */
static char	ddir[Ndos];	/* D:'s */
static Found	*found;	/* the search's entries, maxfound of them allocated */
static size_t	nfound, maxfound, ifound;

static void	freeview(Entry*);

static int
isdir(const char *path)
{
	struct stat st;

	return stat(path, &st) == 0 && S_ISDIR(st.st_mode);
}

static int
exists(const char *path)
{
	struct stat st;

	return stat(path, &st) == 0;
}

static int
isfile(const char *path)
{
	struct stat st;

	return stat(path, &st) == 0 && S_ISREG(st.st_mode);
}

static void
put16(uint8_t *p, uint32_t v)
{
	p[0] = v;
	p[1] = v>>8;
}

static void
put32(uint8_t *p, uint32_t v)
{
	p[0] = v;
	p[1] = v>>8;
	p[2] = v>>16;
	p[3] = v>>24;
}

static int
makedir(const char *path)
{
#ifdef _WIN32
	return _mkdir(path);
#else
	return mkdir(path, 0777);
#endif
}

static void
lock(void)
{
	if (hook != NULL)
		hook(Wlock);
}

static void
unlock(void)
{
	if (hook != NULL)
		hook(Wunlock);
}

/* Whether name is a writer's private file. */
static int
isprivate(const char *name)
{
	size_t n, p, e;

	n = strlen(name);
	p = strlen(privstart);
	e = strlen(privend);
	return n > p+e && strncmp(name, privstart, p) == 0 && strcmp(name+n-e, privend) == 0;
}

/* A name into an entry's, which every one fits (ispref). */
static void
copyname(char *to, const char *name)
{
	size_t n;

	n = strlen(name);
	if (n >= Nname)
		n = Nname-1;
	memcpy(to, name, n);
	to[n] = '\0';
}

/* dir/name in out: 0, or -1 if out is too short. */
static int
pathof(char *out, int n, const char *dir, const char *name)
{
	int k;

	k = snprintf(out, n, "%s/%s", dir, name);
	return k >= 0 && k < n ? 0 : -1;
}

/* The private name a write of the host's file path goes to first, beside it: 0, or -1 if out is too short. */
static int
privatename(char *out, int n, const char *path)
{
	const char *p;
	int k;

	p = strrchr(path, '/');
	if (p == NULL)
		return -1;
	k = snprintf(out, n, "%.*s/%s%s%s", (int)(p - path), path, privstart, p+1, privend);
	return k >= 0 && k < n ? 0 : -1;
}

/* The last part of a path with slashes. */
static const char*
lastpart(const char *rel)
{
	const char *p;

	p = strrchr(rel, '/');
	return p != NULL ? p+1 : rel;
}

/* A new entry at the end of the directory d's. */
static Entry*
addentry(Entry *d, const char *name, int state, uint32_t len, time_t mtime)
{
	Entry *e, **l;

	e = malloc(sizeof *e);
	if (e == NULL)
		fatal("no memory for the preferences' files");
	memset(e, 0, sizeof *e);
	copyname(e->name, name);
	e->state = state;
	e->len = len;
	e->mtime = mtime;
	for (l = &d->sub; *l != NULL; l = &(*l)->next)
		;
	*l = e;
	return e;
}

/* Whether the preferences take a new file: a private one made and removed. */
static int
takesfiles(void)
{
	char probe[Npath], path[Npath];
	FILE *f;

	if (pathof(probe, sizeof probe, dirs.pref, "probe") < 0 || privatename(path, sizeof path, probe) < 0)
		return 0;
	f = fopen(path, "wb");
	if (f == NULL)
		return 0;
	fclose(f);
	remove(path);
	return 1;
}

/*
 * The directory d, the host's at path, read into the view, once, before
 * the writer has a job in it: its files and directories as spelled, and
 * the private files of a run ended in a job removed.
 */
static void
listdir(Entry *d, const char *path)
{
	char file[Npath];
	struct stat st;
	struct dirent *e;
	DIR *dir;

	d->listed = 1;
	dir = opendir(path);
	if (dir == NULL)
		return;
	while ((e = readdir(dir)) != NULL) {
		if (strcmp(e->d_name, ".") == 0 || strcmp(e->d_name, "..") == 0 || strlen(e->d_name) >= Nname)
			continue;
		if (pathof(file, sizeof file, path, e->d_name) < 0)
			continue;
		if (isprivate(e->d_name)) {
			remove(file);
			continue;
		}
		if (stat(file, &st) < 0)
			continue;
		addentry(d, e->d_name, S_ISDIR(st.st_mode) ? Edir : Edisk, st.st_size, st.st_mtime);
	}
	closedir(dir);
}

/*
 * Whether the view answers for the preferences: with a writer, their
 * own directory read at its first use, and whether they take a new
 * file, which holds for the run.
 */
static int
keeping(void)
{
	if (hook == NULL)
		return 0;
	if (!top.listed) {
		listdir(&top, dirs.pref);
		writable = takesfiles();
	}
	return 1;
}

/* The directory d's entry for name, its exact spelling first, then whatever its case, the removed ones too with gone set. */
static Entry*
look(Entry *d, const char *name, int gone)
{
	Entry *e;

	for (e = d->sub; e != NULL; e = e->next)
		if ((gone || e->state != Egone) && strcmp(e->name, name) == 0)
			return e;
	for (e = d->sub; e != NULL; e = e->next)
		if ((gone || e->state != Egone) && watcomstricmp(e->name, name) == 0)
			return e;
	return NULL;
}

/*
 * The entry of the directory d a write of name changes: one that exists
 * keeps its spelling, as a file found whatever its case does, else
 * name's is taken.
 */
static Entry*
spell(Entry *d, const char *name)
{
	Entry *e;

	e = look(d, name, 0);
	if (e != NULL)
		return e;
	e = look(d, name, 1);
	if (e == NULL)
		return addentry(d, name, Egone, 0, 0);
	copyname(e->name, name);
	return e;
}

/* The entry below d whose last job is num, or NULL. */
static Entry*
jobentry(Entry *d, uint64_t num)
{
	Entry *e, *f;

	for (e = d->sub; e != NULL; e = e->next) {
		if (e->job == num)
			return e;
		if (e->state == Edir && (f = jobentry(e, num)) != NULL)
			return f;
	}
	return NULL;
}

/* The entries below d freed, d to be read again. */
static void
freeview(Entry *d)
{
	Entry *e;

	while ((e = d->sub) != NULL) {
		d->sub = e->next;
		freeview(e);
		free(e->b);
		free(e);
	}
	d->listed = 0;
}

/* setpref: the preferences, where everything written goes, read again at their next use, the binds cleared, each one's image closed. */
void
setpref(char *pref)
{
	Bind *b;

	if (strlen(pref) >= sizeof dirs.pref)
		fatal("%s: too long a path", pref);
	snprintf(dirs.pref, sizeof dirs.pref, "%s", pref);
	for (b = dirs.bind; b < dirs.bind + dirs.nbind; b++)
		if (b->img != NULL)
			imageclose(b->img);
	dirs.nbind = 0;
	freeview(&top);
}

/*
 * setdirs: the preferences, the game's directories, ngame of them,
 * bound at C:\LBA2's top in turn, and the CDs' roots, ncd of them, each
 * a directory or a CD's image, bound at D:'s in turn.
 */
void
setdirs(char *pref, char **game, int ngame, char **cd, int ncd)
{
	char err[256];
	int i;

	setpref(pref);
	for (i = 0; i < ngame; i++)
		if (bindpath(0, "", game[i], err, sizeof err) < 0)
			fatal("%s: %s", game[i], err);
	bindcds(cd, ncd);
}

/* bindcds: the ncd CDs of cd, each a directory or a CD's image, bound in turn at D:'s root. */
void
bindcds(char **cd, int ncd)
{
	char err[256];
	int i;

	for (i = 0; i < ncd; i++)
		if (bindpath(1, "", cd[i], err, sizeof err) < 0)
			fatal("%s: %s", cd[i], err);
}

/* The next bind, at path on the CD's drive with cd set, of dir: it, or NULL with the reason in err. */
static Bind*
newbind(int cd, char *path, char *dir, char *err, int nerr)
{
	Bind *b;
	char *p;
	int n, m;

	if (dirs.nbind == Nbind) {
		snprintf(err, nerr, "more than %d binds", Nbind);
		return NULL;
	}
	b = &dirs.bind[dirs.nbind];
	memset(b, 0, sizeof *b);
	n = snprintf(b->path, sizeof b->path, "%s", path);
	m = snprintf(b->dir, sizeof b->dir, "%s", dir);
	if (n < 0 || n >= (int)sizeof b->path || m < 0 || m >= (int)sizeof b->dir) {
		snprintf(err, nerr, "too long a path");
		return NULL;
	}
	for (p = b->path; *p != '\0'; p++)
		if (*p == '\\')
			*p = '/';
	b->cd = cd;
	return b;
}

/*
 * bindpath binds dir at path, a game path on the CD's drive with cd set
 * and in C:\LBA2 otherwise, "" for the top: the files below path are
 * read from dir after the binds made before. On the CD's drive a file is
 * a CD's image, read as the CD. 0, or -1 with the reason in err.
 */
int
bindpath(int cd, char *path, char *dir, char *err, int nerr)
{
	Bind *b;

	if ((b = newbind(cd, path, dir, err, nerr)) == NULL)
		return -1;
	if (cd && isfile(dir)) {
		b->img = imageopen(dir, err, nerr);
		if (b->img == NULL)
			return -1;
	}
	dirs.nbind++;
	return 0;
}

/* bindimage binds the directory in of the CD's image at image at path, as bindpath binds a directory: 0, or -1 with the reason in err. */
int
bindimage(int cd, char *path, char *image, char *in, char *err, int nerr)
{
	Bind *b;

	if ((b = newbind(cd, path, image, err, nerr)) == NULL)
		return -1;
	if (snprintf(b->in, sizeof b->in, "%s", in) >= (int)sizeof b->in) {
		snprintf(err, nerr, "too long a path");
		return -1;
	}
	b->img = imageopen(image, err, nerr);
	if (b->img == NULL)
		return -1;
	if (!imagedir(b->img, b->in)) {
		imageclose(b->img);
		snprintf(err, nerr, "%s: no such directory", in);
		return -1;
	}
	dirs.nbind++;
	return 0;
}

/*
 * bindfile binds the host's file at path, which names it, read as a WAV
 * file decoded with coded: 0, or -1 with the reason in err.
 */
int
bindfile(int cd, char *path, char *file, int coded, char *err, int nerr)
{
	Bind *b;

	if ((b = newbind(cd, path, file, err, nerr)) == NULL)
		return -1;
	b->file = 1;
	b->coded = coded;
	dirs.nbind++;
	return 0;
}

/* bindtext binds text, which the caller keeps, at path, which names it: 0, or -1 with the reason in err. */
int
bindtext(int cd, char *path, const char *text, char *err, int nerr)
{
	Bind *b;

	if ((b = newbind(cd, path, "", err, nerr)) == NULL)
		return -1;
	b->file = 1;
	b->text = text;
	dirs.nbind++;
	return 0;
}

/*
 * The program's directory, sdl.c's, whose configuration file
 * bindconfig binds after the game's: 0, or -1 for one too long for the
 * port's paths, the directory before kept.
 */
int
setprogdir(const char *dir)
{
	if (strlen(dir) >= sizeof dirs.prog)
		return -1;
	snprintf(dirs.prog, sizeof dirs.prog, "%s", dir);
	return 0;
}

/* A drive's current directory, NULL for a drive the port lacks. */
static char*
curdir(int d)
{
	if (d == Gamedrive)
		return cdir;
	if (d == Cddrive)
		return ddir;
	return NULL;
}

/*
 * A DOS path made absolute against the current drive and its
 * directory, . and .. taken, its parts in out separated by /: its
 * drive's letter, or 0 for a drive the port lacks or a path too long.
 */
static int
absolute(const char *path, char *out, size_t n)
{
	char buf[2*Ndos], *p, *q, *dir, *s;
	size_t len, k;
	int d;

	d = drive;
	if (path[0] != '\0' && path[1] == ':') {
		d = toupper((unsigned char)path[0]);
		path += 2;
	}
	dir = curdir(d);
	if (dir == NULL || strlen(path) >= Ndos)
		return 0;
	if (path[0] == '\\' || path[0] == '/')
		snprintf(buf, sizeof buf, "%s", path);
	else
		snprintf(buf, sizeof buf, "%s/%s", dir, path);
	out[0] = '\0';
	len = 0;
	for (p = buf; p != NULL; p = q) {
		q = strpbrk(p, "\\/");
		if (q != NULL)
			*q++ = '\0';
		if (*p == '\0' || strcmp(p, ".") == 0)
			continue;
		if (strcmp(p, "..") == 0) {
			s = strrchr(out, '/');
			len = s != NULL ? (size_t)(s - out) : 0;
			out[len] = '\0';
			continue;
		}
		k = strlen(p);
		if (len + k + 2 > n)
			return 0;
		if (len > 0)
			out[len++] = '/';
		memcpy(out + len, p, k + 1);
		len += k;
	}
	return d;
}

/* Where a DOS path lies, rel getting the rest of it below there. */
static int
where(const char *path, char *rel, size_t n)
{
	char abs[Ndos];
	int d;

	rel[0] = '\0';
	d = absolute(path, abs, sizeof abs);
	if (d == Cddrive) {
		snprintf(rel, n, "%s", abs);
		return Wcd;
	}
	if (d != Gamedrive)
		return Wnone;
	if (abs[0] == '\0')
		return Wcroot;
	if (watcomstrnicmp(abs, "LBA2", 4) != 0 || (abs[4] != '\0' && abs[4] != '/'))
		return Wnone;
	snprintf(rel, n, "%s", abs[4] == '/' ? abs + 5 : abs + 4);
	return Wgame;
}

/* Append to path, a directory of len bytes, /name: 0, or -2 where path's n bytes cannot hold it, path then the directory. */
static int
append(char *path, size_t len, size_t n, const char *name)
{
	int k;

	k = snprintf(path + len, n - len, "/%s", name);
	if (k < 0 || (size_t)k >= n - len) {
		path[len] = '\0';
		return -2;
	}
	return 0;
}

/*
 * Whether the host's entry e is name and a last dot, whatever its case,
 * as ISO 9660 writes a name without an extension (NAME.;1) and some
 * copies of a CD keep it on the host, where DOS and Windows read the
 * name without the dot.
 */
static int
dotted(const char *e, const char *name)
{
	size_t n;

	n = strlen(name);
	return strlen(e) == n + 1 && e[n] == '.' && watcomstrnicmp(e, name, n) == 0;
}

/*
 * The last part of path (name, from byte len on) spelled as the entry
 * found: Windows finds a name whatever its case, and MoveFileExA gives
 * a file it replaces the spelling it is asked for.
 */
static void
respell(char *path, size_t len, size_t n, const char *name)
{
#ifdef _WIN32
	WIN32_FIND_DATAA fd;
	HANDLE h;

	h = FindFirstFileA(path, &fd);
	if (h == INVALID_HANDLE_VALUE)
		return;
	FindClose(h);
	if (watcomstricmp(fd.cFileName, name) == 0)
		append(path, len, n, fd.cFileName);
#endif
	USED(path);
	USED(len);
	USED(n);
	USED(name);
}

/*
 * Append to path, a host's directory, the entry name names whatever its
 * case: the entry itself if it exists, one equal but for case if there
 * is one, else one with a last dot more (dotted), else name as it is. 0
 * if found, -1 if not, -2 where path's n bytes cannot hold it.
 */
static int
addpart(char *path, size_t n, const char *name)
{
	char dot[Nname];
	DIR *d;
	struct dirent *e;
	size_t len;
	int r;

	len = strlen(path);
	if (append(path, len, n, name) < 0)
		return -2;
	if (exists(path)) {
		respell(path, len, n, name);
		return 0;
	}
	path[len] = '\0';
	r = -1;
	dot[0] = '\0';
	d = opendir(path);
	if (d != NULL) {
		while ((e = readdir(d)) != NULL) {
			if (watcomstricmp(e->d_name, name) == 0) {
				r = append(path, len, n, e->d_name);
				break;
			}
			if (dot[0] == '\0' && dotted(e->d_name, name))
				snprintf(dot, sizeof dot, "%s", e->d_name);
		}
		closedir(d);
	}
	if (r == -1 && dot[0] != '\0')
		r = append(path, len, n, dot);
	if (r == -1)
		append(path, len, n, name);
	return r;
}

/*
 * The host's path in out of rel in the preferences, from the view: each
 * part as its entry spells it, else as it is, each directory read at its
 * first use, and with make each directory leading to rel made and kept.
 * *d gets the view's directory that holds rel's last part and *e that
 * part's entry, each NULL where the view lacks it, the preferences' own
 * directory being rel "". 0 if the file exists, else -1, out holding the
 * path it would have, or nothing for a path its n bytes cannot hold.
 */
static int
walk(const char *rel, char *out, int n, int make, Entry **d, Entry **e)
{
	char buf[Npath], *p, *q;
	Entry *dir, *f;

	*d = NULL;
	*e = NULL;
	out[0] = '\0';
	if (strlen(dirs.pref) >= (size_t)n || strlen(rel) >= sizeof buf)
		return -1;
	snprintf(out, n, "%s", dirs.pref);
	snprintf(buf, sizeof buf, "%s", rel);
	dir = &top;
	f = &top;
	for (p = buf; p != NULL && *p != '\0'; p = q) {
		q = strchr(p, '/');
		if (q != NULL)
			*q++ = '\0';
		if (*p == '\0')
			continue;
		*d = dir;
		f = dir != NULL ? look(dir, p, 0) : NULL;
		if (append(out, strlen(out), n, f != NULL ? f->name : p) < 0) {
			out[0] = '\0';
			*d = NULL;
			return -1;
		}
		if (f == NULL && dir != NULL && make && q != NULL && makedir(out) == 0) {
			f = addentry(dir, p, Edir, 0, time(NULL));
			f->listed = 1;
		}
		if (f != NULL && f->state == Edir && !f->listed)
			listdir(f, out);
		dir = f != NULL && f->state == Edir ? f : NULL;
	}
	*e = f;
	return f != NULL ? 0 : -1;
}

/*
 * The host's path in out of rel under base, each part found whatever
 * its case, from the view where base is the preferences while it is
 * kept (walk), and with make the directories leading to it made: 0 if
 * it exists, else -1, out holding the path it would have, or nothing
 * for a path its n bytes cannot hold, so that it names no other file.
 */
static int
under(const char *base, const char *rel, char *out, size_t n, int make)
{
	char buf[Npath], *p, *q;
	Entry *d, *e;
	int r;

	if (base == dirs.pref && keeping())
		return walk(rel, out, (int)n, make, &d, &e);
	out[0] = '\0';
	if (strlen(base) >= n || strlen(rel) >= sizeof buf)
		return -1;
	snprintf(out, n, "%s", base);
	snprintf(buf, sizeof buf, "%s", rel);
	r = 0;
	for (p = buf; p != NULL && *p != '\0'; p = q) {
		q = strchr(p, '/');
		if (q != NULL)
			*q++ = '\0';
		if (*p == '\0')
			continue;
		r = addpart(out, n, p);
		if (r == -2) {
			out[0] = '\0';
			return -1;
		}
		if (q != NULL && make && !isdir(out))
			makedir(out);
	}
	return r;
}

/* findhost: the host's path of rel under dir, each part found whatever its case: 0 if the file exists. */
int
findhost(const char *dir, const char *rel, char *out, int n)
{
	return under(dir, rel, out, (size_t)n, 0);
}

/*
 * bindconfig binds the configuration file name after the binds made
 * before it: the file of that name in the program's directory
 * (setprogdir), found whatever its case, then text, the program's own
 * of it, where text is set.
 */
void
bindconfig(char *name, const char *text)
{
	char path[Npath], err[256];

	if (dirs.prog[0] != 0 && findhost(dirs.prog, name, path, sizeof path) == 0 && !isdir(path)
	&& bindfile(0, name, path, 0, err, sizeof err) < 0)
		fatal("%s: %s", path, err);
	if (text != NULL && bindtext(0, name, text, err, sizeof err) < 0)
		fatal("%s: %s", name, err);
}

/* The rest of rel below path, a bind's, compared whatever its case: NULL if rel lies outside it. */
static const char*
below(const char *path, const char *rel)
{
	size_t n;

	n = strlen(path);
	if (n == 0)
		return rel;
	if (watcomstrnicmp(rel, path, n) != 0)
		return NULL;
	if (rel[n] == '/')
		return rel + n + 1;
	if (rel[n] == '\0')
		return rel + n;
	return NULL;
}

/*
 * The Classic's music file of rel, a jingle MUSIC\NAME.WAV, under the
 * host's directory dir: Music\NAME.ogg, or for TADPCM1 to TADPCM5, the
 * CD's tunes in ADPCM, Music\track1.ogg to track5.ogg, as the Classic's
 * ListJingle names them. Its path in out: 0 if found.
 */
static int
classic(const char *dir, const char *rel, char *out, size_t n)
{
	char name[Ndos];
	size_t k;

	k = strlen(rel);
	if (k < 11 || watcomstrnicmp(rel, "MUSIC/", 6) != 0 || strchr(rel+6, '/') != NULL
	|| watcomstricmp(rel+k-4, ".WAV") != 0)
		return -1;
	if (k == 17 && watcomstrnicmp(rel+6, "TADPCM", 6) == 0 && rel[12] >= '1' && rel[12] <= '5')
		snprintf(name, sizeof name, "Music/track%c.ogg", rel[12]);
	else
		snprintf(name, sizeof name, "Music/%.*s.ogg", (int)(k-10), rel+6);
	return under(dir, name, out, n, 0);
}

/* The image's path of r, below b, a bind of an image's directory, into out: 0, or -1 where its n bytes cannot hold it. */
static int
imagepath(Bind *b, const char *r, char *out, int n)
{
	int k;

	if (b->in[0] == 0 || r[0] == 0)
		k = snprintf(out, n, "%s%s", b->in, r);
	else
		k = snprintf(out, n, "%s/%s", b->in, r);
	return k >= 0 && k < n ? 0 : -1;
}

/* Where rel lies in the first bind, on the CD's drive with cd set, that holds it: 0 if found. */
static int
locate(int cd, const char *rel, Place *p)
{
	char r[Ndos];
	const char *q;
	uint32_t n;
	Bind *b;

	for (b = dirs.bind; b < dirs.bind + dirs.nbind; b++) {
		if (b->cd != cd || (q = below(b->path, rel)) == NULL)
			continue;
		p->img = b->img;
		p->track = 0;
		p->coded = 0;
		p->text = NULL;
		if (b->file) {
			if (q[0] != '\0')
				continue;
			p->dir = 0;
			p->text = b->text;
			if (b->text != NULL) {
				p->size = (uint32_t)strlen(b->text);
				return 0;
			}
			if (snprintf(p->path, sizeof p->path, "%s", b->dir) >= (int)sizeof p->path || !isfile(p->path))
				continue;
			p->coded = b->coded;
			return 0;
		}
		if (b->img == NULL) {
			if (under(b->dir, q, p->path, sizeof p->path, 0) == 0) {
				p->dir = isdir(p->path);
				return 0;
			}
			if (!cd && classic(b->dir, q, p->path, sizeof p->path) == 0 && !isdir(p->path)) {
				p->coded = 1;
				p->dir = 0;
				return 0;
			}
			continue;
		}
		if (imagepath(b, q, r, sizeof r) < 0)
			continue;
		p->dir = 0;
		if (b->in[0] == '\0' && (p->track = tracknum(r)) != 0 && (n = imageaudio(b->img, p->track)) != 0
		&& n <= (UINT32_MAX - Wavhead) / Raw) {
			p->size = Wavhead + n*Raw;
			return 0;
		}
		p->track = 0;
		if (imagefile(b->img, r, &p->start, &p->size) == 0)
			return 0;
		if (imagedir(b->img, r)) {
			p->dir = 1;
			return 0;
		}
	}
	return -1;
}

/* Where rel lies in the preferences or the first bind in C:\LBA2 that holds it: 0 if found. */
static int
ingame(const char *rel, Place *p)
{
	if (under(dirs.pref, rel, p->path, sizeof p->path, 0) == 0) {
		p->img = NULL;
		p->track = 0;
		p->coded = 0;
		p->text = NULL;
		p->dir = isdir(p->path);
		return 0;
	}
	return locate(0, rel, p);
}

/* Where a DOS path's file lies to read it: 0 if it exists. */
static int
readplace(const char *path, Place *p)
{
	char rel[Ndos];

	switch (where(path, rel, sizeof rel)) {
	case Wgame:
		return ingame(rel, p);
	case Wcd:
		return locate(1, rel, p);
	default:
		return -1;
	}
}

/*
 * Whether a DOS path names a file of the preferences, which the view
 * holds: rel gets its path in C:\LBA2, each part of which a host's file
 * name holds.
 */
static int
ispref(const char *path, char *rel, size_t n)
{
	char *p, *q;

	if (where(path, rel, n) != Wgame || rel[0] == '\0')
		return 0;
	for (p = rel; p != NULL; p = q) {
		q = strchr(p, '/');
		if (q == p || (q != NULL ? (size_t)(q - p) : strlen(p)) >= Nname)
			return 0;
		if (q != NULL)
			q++;
	}
	return 1;
}

/* A WAV file's header into h, of n bytes of 16-bit samples of channels at rate. */
static void
wavhead(uint8_t *h, uint32_t channels, uint32_t rate, uint32_t n)
{
	memcpy(h, "RIFF", 4);
	put32(h+4, 36 + n);
	memcpy(h+8, "WAVEfmt ", 8);
	put32(h+16, 16);
	put16(h+20, 1);	/* PCM */
	put16(h+22, channels);
	put32(h+24, rate);
	put32(h+28, rate*channels*2);
	put16(h+32, channels*2);
	put16(h+34, 16);
	memcpy(h+36, "data", 4);
	put32(h+40, n);
}

/* The port's file where p lies, opened in f: 0, or -1 for a file its decoder refuses. */
static int
pfopen(Pfile *f, Place *p)
{
	uint32_t rate;
	uint64_t frames, n;

	memset(f, 0, sizeof *f);
	f->img = p->img;
	f->start = p->start;
	f->track = p->track;
	f->text = p->text;
	f->size = p->size;
	if (p->coded) {
		f->dec = decopen(p->path);
		if (f->dec == NULL)
			return -1;
		decinfo(f->dec, &rate, &f->channels, &frames);
		n = frames * f->channels * 2;
		f->buf = malloc(Ncoded * 2 * sizeof f->buf[0]);
		if (n > UINT32_MAX - Wavhead || f->buf == NULL) {
			decclose(f->dec);
			free(f->buf);
			return -1;
		}
		f->size = Wavhead + (uint32_t)n;
		wavhead(f->head, f->channels, rate, (uint32_t)n);
	} else if (f->track != 0)
		wavhead(f->head, 2, 44100, f->size - Wavhead);
	f->open = 1;
	return 0;
}

/* The port's file f closed. */
static void
pfclose(Pfile *f)
{
	if (f->dec != NULL) {
		decclose(f->dec);
		free(f->buf);
	}
	free(f->b);
	f->b = NULL;
	f->open = 0;
}

/*
 * n bytes of the decoded file f's samples from their byte at into buf,
 * little-endian, its frames decoded Ncoded at a time: the count given,
 * short where the decoder fails.
 */
static uint32_t
codedread(Pfile *f, uint32_t at, uint8_t *buf, uint32_t n)
{
	uint64_t fr;
	uint32_t done, k, o, fb, i, b;

	fb = 2*f->channels;
	for (done = 0; done < n; done += k) {
		fr = (at + done) / fb;
		o = (at + done) % fb;
		if (fr < f->first || fr >= f->first + f->nbuf) {
			if (fr != f->next && decseek(f->dec, fr) < 0)
				break;
			f->first = fr;
			f->nbuf = (uint32_t)decread(f->dec, f->buf, Ncoded);
			f->next = fr + f->nbuf;
			if (f->nbuf == 0)
				break;
		}
		k = (uint32_t)(f->first + f->nbuf - fr)*fb - o;
		if (k > n - done)
			k = n - done;
		for (i = 0; i < k; i++) {
			b = (uint32_t)(fr - f->first)*fb + o + i;
			buf[done+i] = (uint8_t)((uint16_t)f->buf[b/2] >> 8*(b%2));
		}
	}
	return done;
}

/* n bytes of the port's file f from its place on into buf: the count read, short only at its end or where the image or the decoder fails. */
static uint32_t
pfread(Pfile *f, uint8_t *buf, uint32_t n)
{
	uint32_t k;

	if (f->pos >= f->size)
		return 0;
	if (n > f->size - f->pos)
		n = f->size - f->pos;
	if (f->mem) {
		memcpy(buf, f->b + f->pos, n);
		k = n;
	} else if (f->text != NULL) {
		memcpy(buf, f->text + f->pos, n);
		k = n;
	} else if (f->track == 0 && f->dec == NULL)
		k = imageread(f->img, f->start, f->pos, buf, n);
	else {
		k = 0;
		if (f->pos < Wavhead) {
			k = Wavhead - f->pos;
			if (k > n)
				k = n;
			memcpy(buf, f->head + f->pos, k);
		}
		if (k < n && f->dec != NULL)
			k += codedread(f, f->pos + k - Wavhead, buf + k, n - k);
		else if (k < n)
			k += imagetrackread(f->img, f->track, f->pos + k - Wavhead, buf + k, n - k);
	}
	f->pos += k;
	return k;
}

/* The file where p lies copied to the host's file to: 0, or -1. */
static int
copyplace(Place *p, const char *to)
{
	FILE *f, *g;
	Pfile pf;
	uint8_t buf[8192];
	size_t k;
	int r;

	f = NULL;
	if (p->img == NULL && !p->coded && p->text == NULL && (f = fopen(p->path, "rb")) == NULL)
		return -1;
	if (f == NULL && pfopen(&pf, p) < 0)
		return -1;
	g = fopen(to, "wb");
	if (g == NULL) {
		if (f != NULL)
			fclose(f);
		else
			pfclose(&pf);
		return -1;
	}
	r = 0;
	for (;;) {
		if (f != NULL)
			k = fread(buf, 1, sizeof buf, f);
		else
			k = pfread(&pf, buf, sizeof buf);
		if (k == 0)
			break;
		if (fwrite(buf, 1, k, g) != k) {
			r = -1;
			break;
		}
	}
	if (f != NULL) {
		if (ferror(f))
			r = -1;
		fclose(f);
	} else {
		if (pf.pos != pf.size)
			r = -1;
		pfclose(&pf);
	}
	if (fclose(g) != 0)
		r = -1;
	return r;
}

/* A file's bytes synced to the disk: 0, or -1. */
static int
syncfile(FILE *f)
{
#ifdef _WIN32
	return _commit(_fileno(f));
#else
	return fsync(fileno(f));
#endif
}

/*
 * from renamed over to at once: 0, or -1 with errno set, and on Windows
 * _doserrno to its error, as the C library sets them.
 */
static int
moveover(char *from, char *to)
{
#ifdef _WIN32
	unsigned long e;

	if (MoveFileExA(from, to, MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH))
		return 0;
	e = GetLastError();
	_doserrno = e;
	switch (e) {
	case ERROR_FILE_NOT_FOUND:
	case ERROR_PATH_NOT_FOUND:
		errno = ENOENT;
		break;
	case ERROR_ACCESS_DENIED:
	case ERROR_SHARING_VIOLATION:
	case ERROR_LOCK_VIOLATION:
		errno = EACCES;
		break;
	case ERROR_DISK_FULL:
	case ERROR_HANDLE_DISK_FULL:
		errno = ENOSPC;
		break;
	case ERROR_WRITE_PROTECT:
		errno = EROFS;
		break;
	case ERROR_NOT_SAME_DEVICE:
		errno = EXDEV;
		break;
	default:
		errno = EIO;
		break;
	}
	return -1;
#else
	return rename(from, to);
#endif
}

/*
 * Whether a failed open, rename or remove is tried again: on Windows,
 * where another program (an antivirus, the indexer) may hold the file,
 * for a second while it fails as such a file does, its access denied or
 * its sharing or lock refused.
 */
static int
again(int i)
{
#ifdef _WIN32
	unsigned long e;

	e = _doserrno;
	_doserrno = 0;
	if (i+1 < Tries && (e == ERROR_ACCESS_DENIED || e == ERROR_SHARING_VIOLATION || e == ERROR_LOCK_VIOLATION)) {
		Sleep(Pause);
		return 1;
	}
#endif
	USED(i);
	return 0;
}

/* from renamed over to, tried again where again says: 0, or an errno. */
static int
replace(char *from, char *to)
{
	int i, e;

	for (i = 0;; i++) {
		if (moveover(from, to) == 0)
			return 0;
		e = errno;
		if (!again(i))
			return e;
	}
}

/* path removed, one already gone counting as removed: 0, or an errno. */
static int
removefile(char *path)
{
	int i, e;

	for (i = 0;; i++) {
		if (remove(path) == 0 || errno == ENOENT)
			return 0;
		e = errno;
		if (!again(i))
			return e;
	}
}

/*
 * A job's bytes written to its private name, synced, and renamed over
 * its file, so that the file is the old one or the new one whatever ends
 * the program: 0, or an errno.
 */
static int
writefile(Job *j)
{
	FILE *f;
	int i, e;

	for (i = 0; (f = fopen(j->tmp, "wb")) == NULL; i++) {
		e = errno;
		if (!again(i))
			return e;
	}
	e = 0;
	if ((j->len > 0 && fwrite(j->b, 1, j->len, f) != j->len) || fflush(f) != 0 || syncfile(f) != 0)
		e = errno != 0 ? errno : EIO;
	if (fclose(f) != 0 && e == 0)
		e = errno != 0 ? errno : EIO;
	if (e == 0)
		e = replace(j->tmp, j->path);
	if (e != 0)
		remove(j->tmp);
	return e;
}

/* The file at path read to its end, its bytes dropped. */
static void
readall(const char *path)
{
	static uint8_t b[65536];
	FILE *f;

	f = fopen(path, "rb");
	if (f == NULL)
		return;
	while (fread(b, 1, sizeof b, f) == sizeof b)
		;
	fclose(f);
}

static int
dojob(Job *j)
{
	static uint64_t failed;
	int e;

	if (j->op == Jwarm) {
		readall(j->path);
		return 0;
	}
	if (j->op == Jremove) {
		if (j->after != 0 && j->after == failed)
			return 0;
		return removefile(j->path);
	}
	e = writefile(j);
	if (e != 0)
		failed = j->num;
	return e;
}

/*
 * The writer's finished jobs taken from its queue, their files settled
 * in the view where each is the last job to name them: a file written
 * goes back to the disk's, a failure is printed and keeps its bytes for
 * the run.
 */
static void
reap(void)
{
	Job *j, *done, **l;
	Entry *e;

	if (hook == NULL)
		return;
	done = NULL;
	lock();
	for (l = &jobs; (j = *l) != NULL;) {
		if (j->state == Jdone || j->state == Jfailed) {
			*l = j->next;
			j->next = done;
			done = j;
		} else
			l = &j->next;
	}
	unlock();
	while ((j = done) != NULL) {
		done = j->next;
		if (j->state == Jfailed)
			fprintf(stderr, "lba2: %s %s: %s\n", j->op == Jwrite ? "writing" : "removing",
				j->name, strerror(j->err));
		else {
			e = jobentry(&top, j->num);
			if (e != NULL && e->state == Ebytes) {
				free(e->b);
				e->b = NULL;
				e->state = Edisk;
			}
		}
		free(j->b);
		free(j);
	}
}

/*
 * A job for the writer on the preferences' file rel, the host's at path,
 * its number, the bytes copied: a queued one on the same file dropped,
 * which this one makes needless. The view is the caller's, who reaps
 * before changing it.
 */
static uint64_t
queue(int op, const char *rel, const char *path, uint8_t *b, uint32_t len, uint64_t after)
{
	Job *j, *k, **l;

	j = malloc(sizeof *j);
	if (j == NULL)
		fatal("no memory for the preferences' files");
	memset(j, 0, sizeof *j);
	j->op = op;
	j->state = Jqueued;
	j->num = ++njob;
	j->after = after;
	snprintf(j->name, sizeof j->name, "%s", rel);
	snprintf(j->path, sizeof j->path, "%s", path);
	if (op != Jwarm && (path[0] == '\0' || privatename(j->tmp, sizeof j->tmp, path) < 0)) {
		/* a path longer than the host's: failed at once */
		j->state = Jfailed;
		j->err = ENAMETOOLONG;
	}
	if (op == Jwrite) {
		j->b = malloc(len > 0 ? len : 1);
		if (j->b == NULL)
			fatal("no memory for the preferences' files");
		if (len > 0)
			memcpy(j->b, b, len);
		j->len = len;
	}
	lock();
	for (l = &jobs; (k = *l) != NULL;) {
		if (k->state == Jqueued && strcmp(k->path, j->path) == 0) {
			*l = k->next;
			free(k->b);
			free(k);
		} else
			l = &k->next;
	}
	*l = j;
	hook(Wwake);
	unlock();
	return j->num;
}

/* The writer waited for until job num is done. */
static void
waitjob(uint64_t num)
{
	Job *j;

	lock();
	for (;;) {
		for (j = jobs; j != NULL && j->num != num; j = j->next)
			;
		if (j == NULL || j->state == Jdone || j->state == Jfailed)
			break;
		hook(Wwait);
	}
	unlock();
	reap();
}

/* A preferences' file's bytes to the disk at once, on the caller's thread: a failure printed. */
static void
writenow(const char *rel, uint8_t *b, uint32_t len)
{
	Job j;
	int e;

	memset(&j, 0, sizeof j);
	snprintf(j.name, sizeof j.name, "%s", rel);
	under(dirs.pref, rel, j.path, sizeof j.path, 1);
	j.b = b;
	j.len = len;
	e = ENAMETOOLONG;
	if (j.path[0] != '\0' && privatename(j.tmp, sizeof j.tmp, j.path) == 0)
		e = writefile(&j);
	if (e != 0)
		fprintf(stderr, "lba2: writing %s: %s\n", j.name, strerror(e));
}

/*
 * The preferences' file rel's bytes, b, which it takes: into the view
 * and to the writer, the directories leading to it made, or to the disk
 * at once.
 */
static void
commit(const char *rel, uint8_t *b, uint32_t len)
{
	char path[Npath];
	Entry *d, *e;

	if (!keeping()) {
		writenow(rel, b, len);
		free(b);
		return;
	}
	reap();
	walk(rel, path, sizeof path, 1, &d, &e);
	if (d == NULL) {
		fprintf(stderr, "lba2: writing %s: %s\n", rel, strerror(path[0] != '\0' ? ENOENT : ENAMETOOLONG));
		free(b);
		return;
	}
	e = spell(d, lastpart(rel));
	free(e->b);
	e->state = Ebytes;
	e->b = b;
	e->len = len;
	e->mtime = time(NULL);
	e->job = queue(Jwrite, rel, path, b, len, 0);
}

/* A host file's bytes, whole, in memory, and their count: NULL on an error. */
static uint8_t*
slurp(char *path, uint32_t *len)
{
	FILE *f;
	uint8_t *b;
	long n;

	f = fopen(path, "rb");
	if (f == NULL)
		return NULL;
	b = NULL;
	if (fseek(f, 0, SEEK_END) == 0 && (n = ftell(f)) >= 0 && n <= Maxfile && fseek(f, 0, SEEK_SET) == 0) {
		b = malloc(n > 0 ? n : 1);
		if (b != NULL && fread(b, 1, n, f) != (size_t)n) {
			free(b);
			b = NULL;
		}
		*len = n;
	}
	fclose(f);
	return b;
}

/* A copy of n bytes, NULL if memory is short. */
static uint8_t*
copybytes(uint8_t *b, uint32_t n)
{
	uint8_t *c;

	c = malloc(n > 0 ? n : 1);
	if (c != NULL && n > 0)
		memcpy(c, b, n);
	return c;
}

/*
 * Whether a preferences' path can take a file: a file's or a free name,
 * the directories leading to it made, in preferences that take new
 * files.
 */
static int
canwrite(const char *rel)
{
	char path[Npath];
	Entry *d, *e;

	if (keeping()) {
		walk(rel, path, sizeof path, 1, &d, &e);
		return writable && d != NULL && (e == NULL || e->state != Edir);
	}
	if (under(dirs.pref, rel, path, sizeof path, 1) == 0 && isdir(path))
		return 0;
	return path[0] != '\0' && takesfiles();
}

/* The last job on the preferences' file rel waited for, so that the disk holds what the view does. */
static void
settle(const char *rel)
{
	char path[Npath];
	Entry *d, *e;

	walk(rel, path, sizeof path, 0, &d, &e);
	if (d != NULL && (e = look(d, lastpart(rel), 1)) != NULL && e->job != 0)
		waitjob(e->job);
}

/* The preferences' file rel, the host's at path, a stream wrote: in the view as the disk holds it then. */
static void
ondisk(const char *rel, const char *path)
{
	char host[Npath];
	struct stat st;
	Entry *d, *e;

	if (!keeping() || stat(path, &st) < 0 || S_ISDIR(st.st_mode))
		return;
	reap();
	walk(rel, host, sizeof host, 0, &d, &e);
	if (d == NULL)
		return;
	e = spell(d, lastpart(rel));
	free(e->b);
	e->b = NULL;
	e->state = Edisk;
	e->len = (uint32_t)st.st_size;
	e->mtime = st.st_mtime;
}

/*
 * The host's path of the preferences' copy of a DOS path's file, for a
 * stream: its last job done, made from the game's where they alone hold
 * it, the directories leading to it made: 0, or -1.
 */
static int
own(const char *name, char *out, size_t n)
{
	char rel[Ndos];
	Entry *d, *e;
	Place p;

	if (!ispref(name, rel, sizeof rel))
		return -1;
	if (keeping()) {
		settle(rel);
		if (walk(rel, out, (int)n, 1, &d, &e) == 0)
			return 0;
		if (d == NULL)
			return -1;
	} else if (under(dirs.pref, rel, out, n, 1) == 0)
		return 0;
	if (out[0] == '\0')
		return -1;
	if (readplace(name, &p) < 0 || p.dir)
		return 0;
	if (copyplace(&p, out) < 0)
		return -1;
	ondisk(rel, out);
	return 0;
}

/* The bytes of the file where p lies, whole, in memory, and their count: NULL on an error. */
static uint8_t*
placebytes(Place *p, uint32_t *len)
{
	uint8_t *b;
	Pfile f;

	if (p->img == NULL && !p->coded && p->text == NULL)
		return slurp(p->path, len);
	if (pfopen(&f, p) < 0)
		return NULL;
	b = NULL;
	if (f.size <= Maxfile && (b = malloc(f.size > 0 ? f.size : 1)) != NULL && pfread(&f, b, f.size) != f.size) {
		free(b);
		b = NULL;
	}
	*len = f.size;
	pfclose(&f);
	return b;
}

/*
 * The bytes of the DOS path name's file, the preferences' rel, opened
 * to write in memory, into *b: the bytes on their way, the
 * preferences', or the game's, with *changed set so that the
 * preferences get those even if left as they are. 0, or -1 for no file,
 * *b NULL where memory is short.
 */
static int
prefbytes(const char *name, const char *rel, uint8_t **b, uint32_t *len, int *changed)
{
	char path[Npath];
	Entry *d, *e;
	Place p;

	*changed = 0;
	*len = 0;
	e = NULL;
	if (keeping())
		walk(rel, path, sizeof path, 0, &d, &e);
	if (e != NULL && e->state == Ebytes) {
		*b = copybytes(e->b, e->len);
		*len = e->len;
	} else if (under(dirs.pref, rel, path, sizeof path, 0) == 0 && !isdir(path))
		*b = slurp(path, len);
	else if (readplace(name, &p) == 0 && !p.dir) {
		*b = placebytes(&p, len);
		*changed = 1;
	} else
		return -1;
	return 0;
}

/* Room in f's bytes for end of them: 0, or -1 if memory is short. */
static int
grow(Pfile *f, uint32_t end)
{
	uint8_t *b;
	uint32_t room;

	if (end <= f->room && f->b != NULL)
		return 0;
	room = f->room > 0 ? f->room : 4096;
	while (room < end)
		room = room > Maxfile/2 ? Maxfile : 2*room;
	b = realloc(f->b, room);
	if (b == NULL)
		return -1;
	f->b = b;
	f->room = room;
	return 0;
}

/*
 * A handle of the port's own on the bytes in memory, b, which it takes,
 * of the preferences' file rel: -1 with every one taken.
 */
static int
memhandle(const char *rel, uint8_t *b, uint32_t len, int rd, int wr, int changed)
{
	Pfile *f;
	int i;

	for (i = 0; i < Nport; i++)
		if (!pfiles[i].open)
			break;
	if (i == Nport) {
		free(b);
		errno = EMFILE;
		return -1;
	}
	f = &pfiles[i];
	memset(f, 0, sizeof *f);
	f->open = 1;
	f->mem = 1;
	f->b = b;
	f->size = len;
	f->room = len;
	f->rd = rd;
	f->wr = wr;
	f->changed = changed;
	snprintf(f->name, sizeof f->name, "%s", rel);
	return Hport + i;
}

/* A handle of the port's own on the file where p lies, the game's name for it, or -1 with every one taken or a decoder refusing it. */
static int
porthandle(Place *p, const char *name)
{
	int i;

	for (i = 0; i < Nport; i++)
		if (!pfiles[i].open) {
			if (pfopen(&pfiles[i], p) < 0) {
				errno = ENOENT;
				return -1;
			}
			pfiles[i].rd = 1;
			snprintf(pfiles[i].name, sizeof pfiles[i].name, "%s", name);
			return Hport + i;
		}
	errno = EMFILE;
	return -1;
}

/* Whether f, open, gives sound a decoder makes */
static int
decoded(Pfile *f)
{
	return f->open && (f->dec != NULL || (f->track != 0 && imagecoded(f->img, f->track)));
}

/* The port's file of handle fd, or NULL. */
static Pfile*
pfile(int fd)
{
	if (fd < Hport || fd >= Hport + Nport || !pfiles[fd - Hport].open)
		return NULL;
	return &pfiles[fd - Hport];
}

/*
 * portopen is the C library's open for the 1997 code: a file to read
 * found as a path finds it, and a file to write one of the preferences
 * in memory, its bytes the file's but where O_TRUNC empties it, written
 * whole at its close. The files are DOS's, binary.
 */
int
portopen(const char *name, int flags, ...)
{
	char path[Npath], rel[Ndos];
	uint8_t *b;
	uint32_t len;
	Entry *d, *e;
	Place p;
	int h, changed;

	if ((flags & (O_WRONLY|O_RDWR)) == 0) {
		if (ispref(name, rel, sizeof rel) && keeping()) {
			walk(rel, path, sizeof path, 0, &d, &e);
			if (e != NULL && e->state == Ebytes) {
				b = copybytes(e->b, e->len);
				if (b == NULL) {
					errno = ENOMEM;
					return -1;
				}
				return memhandle(rel, b, e->len, 1, 0, 0);
			}
		}
		if (readplace(name, &p) < 0 || p.dir) {
			errno = ENOENT;
			return -1;
		}
		if (p.img != NULL || p.coded || p.text != NULL)
			return porthandle(&p, name);
		return open(p.path, flags|O_BINARY);
	}
	if (!ispref(name, rel, sizeof rel) || !canwrite(rel)) {
		errno = EACCES;
		return -1;
	}
	b = NULL;
	len = 0;
	changed = 1;
	if (flags & O_TRUNC) {
		if ((flags & O_CREAT) == 0 && readplace(name, &p) < 0) {
			errno = ENOENT;
			return -1;
		}
	} else if (prefbytes(name, rel, &b, &len, &changed) < 0) {
		if ((flags & O_CREAT) == 0) {
			errno = ENOENT;
			return -1;
		}
		changed = 1;
	} else if (b == NULL) {
		errno = ENOMEM;
		return -1;
	}
	h = memhandle(rel, b, len, (flags & O_RDWR) != 0, 1, changed);
	if (h >= 0 && (flags & O_APPEND))
		pfiles[h - Hport].append = 1;
	return h;
}

/* portcoded: whether handle fd gives sound a decoder makes, whose samples differ by build. */
int
portcoded(int fd)
{
	Pfile *f;

	return (f = pfile(fd)) != NULL && decoded(f);
}

/*
 * codedplaces: the files open whose sound a decoder makes, each one's
 * name and the byte its next read takes, into buf, which holds n bytes:
 * their count, 0 for none.
 */
int
codedplaces(char *buf, int n)
{
	Pfile *f;
	int k, r;

	k = 0;
	for (f = pfiles; f < pfiles + Nport; f++) {
		if (!decoded(f))
			continue;
		r = snprintf(buf + k, (size_t)(n - k), "%s %lu\n", f->name, (unsigned long)f->pos);
		if (r < 0 || r >= n - k)
			break;
		k += r;
	}
	return k;
}

/* portread is the C library's read for the 1997 code: a file of the port's own handles read through its handle too. */
int
portread(int fd, void *buf, unsigned n)
{
	Pfile *f;

	if ((f = pfile(fd)) == NULL)
		return (int)read(fd, buf, n);
	if (!f->rd) {
		errno = EBADF;
		return -1;
	}
	return (int)pfread(f, buf, n);
}

/* portwrite is the C library's write for the 1997 code: a file of the preferences in memory written there. */
int
portwrite(int fd, const void *buf, unsigned n)
{
	Pfile *f;
	uint64_t end;

	if ((f = pfile(fd)) == NULL)
		return (int)write(fd, buf, n);
	if (!f->wr) {
		errno = EBADF;
		return -1;
	}
	if (n == 0)
		return 0;
	if (f->append)
		f->pos = f->size;
	end = (uint64_t)f->pos + n;
	if (end > Maxfile || grow(f, (uint32_t)end) < 0) {
		errno = ENOSPC;
		return -1;
	}
	if (f->pos > f->size)
		memset(f->b + f->size, 0, f->pos - f->size);
	memcpy(f->b + f->pos, buf, n);
	f->pos = (uint32_t)end;
	if (f->size < f->pos)
		f->size = f->pos;
	f->changed = 1;
	return (int)n;
}

/* portlseek is the C library's lseek for the 1997 code: a file of the port's own handles placed through its handle too. */
long
portlseek(int fd, long off, int whence)
{
	Pfile *f;
	int64_t at;

	if ((f = pfile(fd)) == NULL)
		return (long)lseek(fd, off, whence);
	switch (whence) {
	case SEEK_SET:
		at = off;
		break;
	case SEEK_CUR:
		at = (int64_t)f->pos + off;
		break;
	case SEEK_END:
		at = (int64_t)f->size + off;
		break;
	default:
		at = -1;
		break;
	}
	if (at < 0 || at > UINT32_MAX) {
		errno = EINVAL;
		return -1;
	}
	f->pos = (uint32_t)at;
	return (long)at;
}

/*
 * portclose is the C library's close for the 1997 code: a file of the
 * preferences in memory, changed, given to the view and the writer.
 */
int
portclose(int fd)
{
	Pfile *f;

	if ((f = pfile(fd)) == NULL)
		return close(fd);
	if (f->mem && f->wr && f->changed) {
		commit(f->name, f->b, f->size);
		f->b = NULL;
	}
	pfclose(f);
	return 0;
}

/*
 * portfopen is the C library's fopen for the 1997 code, a stream on the
 * disk's file: one to read found as portopen finds it, its bytes on
 * their way written first, a file of a CD's image, one decoded or a text
 * of the port's opening through portopen alone, and one to write the
 * preferences', the game's copied first to append to or to update,
 * whose size and date the view takes at its open and its close.
 */
FILE*
portfopen(const char *name, const char *mode)
{
	char path[Npath], rel[Ndos];
	Stream *s;
	Entry *d, *e;
	Place p;
	FILE *f;
	int r;

	if (strpbrk(mode, "wa+") == NULL) {
		if (ispref(name, rel, sizeof rel) && keeping())
			settle(rel);
		if (readplace(name, &p) < 0 || p.dir || p.img != NULL || p.coded || p.text != NULL) {
			errno = ENOENT;
			return NULL;
		}
		return fopen(p.path, mode);
	}
	for (s = streams; s < streams + Nstream && s->f != NULL; s++)
		;
	if (s == streams + Nstream || !ispref(name, rel, sizeof rel) || !canwrite(rel)) {
		errno = EACCES;
		return NULL;
	}
	if (strchr(mode, 'w') == NULL)
		r = own(name, path, sizeof path);
	else if (keeping()) {
		settle(rel);
		walk(rel, path, sizeof path, 1, &d, &e);
		r = d != NULL ? 0 : -1;
	} else {
		under(dirs.pref, rel, path, sizeof path, 1);
		r = path[0] != '\0' ? 0 : -1;
	}
	if (r < 0 || isdir(path)) {
		errno = EACCES;
		return NULL;
	}
	f = fopen(path, mode);
	if (f == NULL)
		return NULL;
	s->f = f;
	snprintf(s->rel, sizeof s->rel, "%s", rel);
	snprintf(s->path, sizeof s->path, "%s", path);
	ondisk(rel, path);
	return f;
}

/*
 * portfclose is the C library's fclose for the 1997 code: a stream
 * portfopen opened to write gives the view its file's size and date.
 */
int
portfclose(FILE *f)
{
	Stream *s;
	int r;

	for (s = streams; s < streams + Nstream; s++)
		if (s->f == f)
			break;
	r = fclose(f);
	if (s < streams + Nstream) {
		s->f = NULL;
		ondisk(s->rel, s->path);
	}
	return r;
}

/* portremove is the C library's remove and unlink for the 1997 code: the preferences' file alone removed, 0 if it was. */
int
portremove(const char *name)
{
	char path[Npath], rel[Ndos];
	Entry *d, *e;

	if (!ispref(name, rel, sizeof rel)) {
		errno = ENOENT;
		return -1;
	}
	if (keeping()) {
		reap();
		walk(rel, path, sizeof path, 0, &d, &e);
		if (e == NULL || e->state == Edir) {
			errno = ENOENT;
			return -1;
		}
		free(e->b);
		e->b = NULL;
		e->state = Egone;
		e->job = queue(Jremove, rel, path, NULL, 0, 0);
		return 0;
	}
	if (under(dirs.pref, rel, path, sizeof path, 0) < 0 || isdir(path)) {
		errno = ENOENT;
		return -1;
	}
	return remove(path);
}

/*
 * FileReadOnly is the game's LongSaveNames' question: whether a bind,
 * which the port reads alone, holds the file of the DOS path name in
 * C:\LBA2, under the preferences' copy or alone, as the Classic's saves
 * lie, whose files the port neither removes nor renames.
 */
int32_t
FileReadOnly(char *name)
{
	char rel[Ndos];
	Place p;

	return where(name, rel, sizeof rel) == Wgame && rel[0] != '\0' && locate(0, rel, &p) == 0 && !p.dir;
}

/*
 * portutime is the C library's utime for the 1997 code: the
 * preferences' file dated, in the view and on the disk, a file's bytes
 * on their way dated now by their write, a game's file left as it is.
 */
int
portutime(const char *name, struct utimbuf *t)
{
	char path[Npath], rel[Ndos];
	Entry *d, *e;
	Place p;
	int mine;

	if (!ispref(name, rel, sizeof rel)) {
		errno = ENOENT;
		return -1;
	}
	if (keeping()) {
		reap();
		walk(rel, path, sizeof path, 0, &d, &e);
		if (e != NULL && e->state == Ebytes && t == NULL) {
			e->mtime = time(NULL);
			return 0;
		}
		if (e != NULL && e->state == Ebytes) {
			settle(rel);
			walk(rel, path, sizeof path, 0, &d, &e);
		}
		mine = e != NULL && (e->state == Edisk || e->state == Ebytes);
	} else
		mine = under(dirs.pref, rel, path, sizeof path, 0) == 0 && !isdir(path);
	if (!mine) {
		if (readplace(name, &p) < 0) {
			errno = ENOENT;
			return -1;
		}
		return 0;
	}
	if (utime(path, t) < 0)
		return -1;
	ondisk(rel, path);
	return 0;
}

/* Delete is files.h's inline code: the preferences' file removed, 1 if it was. */
uint32_t
Delete(char *name)
{
	return portremove(name) == 0;
}

/*
 * GetHDFreeSize is func.asm's, DOS's free space on the current drive:
 * as much as the voices the game copies from the CD could want, the
 * same for every run, so that a replay takes the same path, and not so
 * much that the game's sums overflow.
 */
int32_t
GetHDFreeSize(void)
{
	return 512 << 20;
}

/* Whether a DOS path names a directory. */
static int
dosdir(const char *path)
{
	char rel[Ndos];
	Place p;

	switch (where(path, rel, sizeof rel)) {
	case Wcroot:
		return 1;
	case Wgame:
		return rel[0] == '\0' || (ingame(rel, &p) == 0 && p.dir);
	case Wcd:
		return locate(1, rel, &p) == 0 && p.dir;
	default:
		return 0;
	}
}

/*
 * watcommkdir is Watcom's mkdir: the directory made in C:\LBA2, in the
 * preferences and in the view, -1 where its name is taken or its parent
 * is missing.
 */
int
watcommkdir(const char *dir)
{
	char abs[Ndos], parent[Ndos+3], rel[Ndos], path[Npath], *p;
	Entry *d, *e;
	Place pl;
	int k;

	k = absolute(dir, abs, sizeof abs);
	p = strrchr(abs, '/');
	snprintf(parent, sizeof parent, "%c:\\%.*s", k, p != NULL ? (int)(p - abs) : 0, abs);
	if (k == 0 || !ispref(dir, rel, sizeof rel) || ingame(rel, &pl) == 0 || !dosdir(parent)) {
		errno = EACCES;
		return -1;
	}
	if (!keeping()) {
		under(dirs.pref, rel, path, sizeof path, 1);
		return makedir(path);
	}
	settle(rel);
	walk(rel, path, sizeof path, 1, &d, &e);
	if (d == NULL || makedir(path) < 0)
		return -1;
	e = spell(d, lastpart(rel));
	freeview(e);
	e->state = Edir;
	e->len = 0;
	e->mtime = time(NULL);
	e->listed = 1;
	return 0;
}

/* watcomchdir is Watcom's chdir: the current directory of the path's drive, which DOS keeps in upper case. */
int
watcomchdir(const char *dir)
{
	char abs[Ndos], *p;
	int d;

	d = absolute(dir, abs, sizeof abs);
	if (d == 0 || !dosdir(dir)) {
		errno = ENOENT;
		return -1;
	}
	for (p = abs; *p != '\0'; p++)
		*p = (char)toupper((unsigned char)*p);
	snprintf(curdir(d), Ndos, "%s", abs);
	return 0;
}

/* watcomgetcwd is Watcom's getcwd: the current drive and its directory, NULL where buf is too short. */
char*
watcomgetcwd(char *buf, int size)
{
	char *p;
	int k;

	k = snprintf(buf, (size_t)size, "%c:\\%s", drive, curdir(drive));
	if (k < 0 || k >= size)
		return NULL;
	for (p = buf; *p != '\0'; p++)
		if (*p == '/')
			*p = '\\';
	return buf;
}

/* _dos_getdrive is DOS's: the current drive, 1 for A:. */
void
_dos_getdrive(unsigned *d)
{
	*d = (unsigned)(drive - 'A' + 1);
}

/* _dos_setdrive is DOS's: the current drive, where the port has it, and the drives' count. */
void
_dos_setdrive(unsigned d, unsigned *ndrives)
{
	if (d >= 1 && d <= 26 && curdir((int)d + 'A' - 1) != NULL)
		drive = (int)d + 'A' - 1;
	*ndrives = 26;
}

/* _harderr is DOS's: the critical error handler, which no error calls. */
void
_harderr(int (*fn)(unsigned, unsigned, unsigned*))
{
	USED(fn);
}

/*
 * setwriter: the writer's lock (Wlock and its kin), whose thread runs
 * writer, or NULL, every job then done at once. It is set before the
 * game's first file, and taken off after endwrites. The view is read
 * again at its next use.
 */
void
setwriter(void (*fn)(int))
{
	reap();
	hook = fn;
	ending = 0;
	freeview(&top);
}

/* The next job to do: the first write or removal queued, else the first file to warm, else NULL. */
static Job*
nextjob(void)
{
	Job *j, *w;

	w = NULL;
	for (j = jobs; j != NULL; j = j->next) {
		if (j->state != Jqueued)
			continue;
		if (j->op != Jwarm)
			return j;
		if (w == NULL)
			w = j;
	}
	return w;
}

/*
 * The game's data files of each host directory bound at the game's
 * top, outside the CD, queued for the writer to read once while it has
 * nothing to write, so that the page cache holds them before the game
 * asks: a scene read from a cold cache holds the game's thread longer
 * than the clock's 100 ms, which runs every stream short. Without a
 * writer it returns at once.
 */
void
warmgame(void)
{
	char path[Npath];
	struct dirent *e;
	struct stat st;
	size_t i, n, m;
	Bind *b;
	DIR *d;
	int k;

	if (hook == NULL)
		return;
	for (k = 0; k < dirs.nbind; k++) {
		b = &dirs.bind[k];
		if (b->cd || b->path[0] != '\0' || b->img != NULL || b->file || b->text != NULL)
			continue;
		d = opendir(b->dir);
		if (d == NULL)
			continue;
		while ((e = readdir(d)) != NULL) {
			n = strlen(e->d_name);
			for (i = 0; i < nelem(warmed); i++) {
				m = strlen(warmed[i]);
				if (n > m && watcomstrnicmp(e->d_name + n - m, warmed[i], m) == 0)
					break;
			}
			if (i == nelem(warmed) || pathof(path, sizeof path, b->dir, e->d_name) < 0)
				continue;
			if (stat(path, &st) == 0 && S_ISREG(st.st_mode))
				queue(Jwarm, e->d_name, path, NULL, 0, 0);
		}
		closedir(d);
	}
}

/* writer: the writer's thread, its jobs done until endwrites ends it, the writes and removals in their order before the files to warm. */
void
writer(void)
{
	Job *j;
	int e;

	hook(Wlock);
	for (;;) {
		j = nextjob();
		if (j == NULL) {
			if (ending)
				break;
			hook(Wwait);
			continue;
		}
		j->state = Jbusy;
		hook(Wunlock);
		e = dojob(j);
		hook(Wlock);
		j->state = e == 0 ? Jdone : Jfailed;
		j->err = e;
		hook(Wwake);
	}
	hook(Wunlock);
}

/* stepwrite: the first job waiting done at once, for a test standing in for the writer's thread: 1 if one ran, else 0. */
int
stepwrite(void)
{
	Job *j;
	int e;

	j = nextjob();
	if (j == NULL)
		return 0;
	e = dojob(j);
	j->state = e == 0 ? Jdone : Jfailed;
	j->err = e;
	return 1;
}

/* endwrites: every write and removal done, the game's files not yet read dropped, the writer's loop ended, the view settled. */
void
endwrites(void)
{
	Job *j;

	if (hook == NULL)
		return;
	hook(Wlock);
	for (j = jobs; j != NULL; j = j->next)
		if (j->op == Jwarm && j->state == Jqueued)
			j->state = Jdone;
	for (;;) {
		for (j = jobs; j != NULL && (j->state == Jdone || j->state == Jfailed); j = j->next)
			;
		if (j == NULL)
			break;
		hook(Wwait);
	}
	ending = 1;
	hook(Wwake);
	hook(Wunlock);
	reap();
}

/*
 * Whether the np bytes of a pattern's part match the ns of a name's, as
 * DOS matches them whatever the case: a ? any character, the blanks DOS
 * fills a name with past its end among them, a * the rest of the part
 * whatever follows it in the pattern.
 */
static int
match(const char *pat, size_t np, const char *s, size_t ns)
{
	size_t i;

	for (i = 0; i < np; i++) {
		if (pat[i] == '*')
			return 1;
		if (i >= ns) {
			if (pat[i] != '?')
				return 0;
		} else if (pat[i] != '?' && toupper((unsigned char)pat[i]) != toupper((unsigned char)s[i]))
			return 0;
	}
	return np >= ns;
}

/* Whether a file's name matches a DOS pattern: its name and its extension each. */
static int
dosmatch(const char *pat, const char *name)
{
	const char *pd, *nd;
	size_t pn, nn;

	pd = strrchr(pat, '.');
	nd = strrchr(name, '.');
	pn = pd != NULL ? (size_t)(pd - pat) : strlen(pat);
	nn = nd != NULL ? (size_t)(nd - name) : strlen(name);
	if (!match(pat, pn, name, nn))
		return 0;
	if (pd == NULL)
		return nd == NULL;
	return match(pd + 1, strlen(pd + 1), nd != NULL ? nd + 1 : "", nd != NULL ? strlen(nd + 1) : 0);
}

enum
{
	N83 = 12,	/* an 8.3 name's longest */
	Nsave = Nname-1 - (int)(sizeof privstart - 1) - (int)(sizeof privend - 1),	/* SAVE's longest, whose private name a host's 255 bytes hold */
};

/*
 * Whether a search gives a host's name: of max characters at most, one
 * a DOS path names (without a \, / or :, which the game's paths read as
 * a directory or a drive, nor . or ..), no private file's, and where
 * max is N83 one DOS could hold, 8.3 without a space.
 */
static int
findable(const char *name, size_t max)
{
	const char *d;
	size_t n;

	n = strlen(name);
	if (n > max || strpbrk(name, "\\/:") != NULL || strcmp(name, ".") == 0 || strcmp(name, "..") == 0
	|| isprivate(name))
		return 0;
	if (max != N83)
		return 1;
	if (strchr(name, ' ') != NULL || name[0] == '.')
		return 0;
	d = strchr(name, '.');
	if (d == NULL)
		return n <= 8;
	return d - name <= 8 && strchr(d + 1, '.') == NULL && strlen(d + 1) <= 3;
}

/*
 * An entry found, its date and time DOS's words, kept where it is the
 * first of its name whatever its case, in upper case as DOS gave it
 * where the search's names are 8.3 (max N83).
 */
static void
keepfound(const char *name, size_t max, uint8_t attrib, uint32_t size, uint16_t date, uint16_t time)
{
	Found *f;
	size_t i, n;

	for (i = 0; i < nfound; i++)
		if (watcomstricmp(found[i].name, name) == 0)
			return;
	if (nfound == maxfound) {
		n = maxfound > 0 ? 2 * maxfound : Nfound;
		if (n > SIZE_MAX / sizeof found[0])
			return;
		f = realloc(found, n * sizeof found[0]);
		if (f == NULL)
			return;
		found = f;
		maxfound = n;
	}
	f = &found[nfound++];
	snprintf(f->name, sizeof f->name, "%s", name);
	if (max == N83)
		watcomstrupr(f->name);
	f->attrib = attrib;
	f->size = size;
	f->date = date;
	f->time = time;
}

/*
 * An entry of the host's found, kept as keepfound keeps one, its year
 * within DOS's 1980 to 2107, as cdimage.c's listed keeps an image's, and
 * a time localtime cannot give, as mingw's before 1970, DOS's first day.
 */
static void
addfound(const char *name, size_t max, uint8_t attrib, uint32_t size, time_t mtime)
{
	struct tm *tm;
	int y;

	tm = localtime(&mtime);
	if (tm == NULL) {
		keepfound(name, max, attrib, size, 1<<5 | 1, 0);
		return;
	}
	y = tm->tm_year < 80 ? 0 : tm->tm_year - 80;
	if (y > 127)
		y = 127;
	keepfound(name, max, attrib, size, (uint16_t)(y<<9 | (tm->tm_mon + 1)<<5 | tm->tm_mday),
		(uint16_t)(tm->tm_hour<<11 | tm->tm_min<<5 | tm->tm_sec/2));
}

/*
 * The entries of the host's directory dir whose names match pat, of max
 * characters at most (findable), the directories too where subdirs is
 * set, but for a name whose path the port's paths cannot hold, which no
 * lookup reaches.
 */
static void
scan(const char *dir, const char *pat, int subdirs, size_t max)
{
	char file[Npath];
	struct stat st;
	struct dirent *e;
	DIR *d;

	d = opendir(dir);
	if (d == NULL)
		return;
	while ((e = readdir(d)) != NULL) {
		if (!findable(e->d_name, max) || !dosmatch(pat, e->d_name))
			continue;
		if (snprintf(file, sizeof file, "%s/%s", dir, e->d_name) >= (int)sizeof file)
			continue;
		if (stat(file, &st) < 0)
			continue;
		if (S_ISDIR(st.st_mode)) {
			if (subdirs)
				addfound(e->d_name, max, _A_SUBDIR, 0, st.st_mtime);
		} else
			addfound(e->d_name, max, _A_ARCH, (uint32_t)st.st_size, st.st_mtime);
	}
	closedir(d);
}

typedef struct Search Search;

/* A search's pattern, whether it takes directories, and its longest name, given to the entries of a CD's image. */
struct Search
{
	const char	*pat;
	int	subdirs;
	size_t	max;
};

/* An entry of a CD's image, kept where the search takes it. */
static void
imagefound(void *arg, char *name, int dir, uint32_t size, uint16_t date, uint16_t time)
{
	Search *s;

	s = arg;
	if (!findable(name, s->max) || !dosmatch(s->pat, name) || (dir && !s->subdirs))
		return;
	keepfound(name, s->max, dir ? _A_SUBDIR : _A_ARCH, size, date, time);
}

/* The entries of the view's directory d whose names match pat, as scan finds them on the disk. */
static void
scanview(Entry *d, const char *pat, int subdirs, size_t max)
{
	Entry *e;

	for (e = d->sub; e != NULL; e = e->next) {
		if (!findable(e->name, max) || !dosmatch(pat, e->name))
			continue;
		if (e->state == Edisk || e->state == Ebytes)
			addfound(e->name, max, _A_ARCH, e->len, e->mtime);
		else if (e->state == Edir && subdirs)
			addfound(e->name, max, _A_SUBDIR, 0, e->mtime);
	}
}

/* The part of path, a bind's, that names an entry of the directory rel, else NULL. */
static const char*
entryof(const char *path, const char *rel)
{
	size_t n;

	n = strlen(rel);
	if (n > 0 && (watcomstrnicmp(path, rel, n) != 0 || path[n] != '/'))
		return NULL;
	if (n > 0)
		path += n + 1;
	if (*path == '\0' || strchr(path, '/') != NULL)
		return NULL;
	return path;
}

/*
 * The entries of rel whose names match pat in each bind, on the CD with
 * cd set, that holds the directory, and those the binds' own paths name
 * there, a file bound alone or the directory of another bind.
 */
static void
scanbinds(int cd, const char *rel, const char *pat, int subdirs, size_t max)
{
	char r[Ndos], host[Npath];
	const char *q, *e;
	struct stat st;
	Search s;
	Bind *b;

	s.pat = pat;
	s.subdirs = subdirs;
	s.max = max;
	for (b = dirs.bind; b < dirs.bind + dirs.nbind; b++) {
		if (b->cd != cd)
			continue;
		if ((e = entryof(b->path, rel)) != NULL && findable(e, max) && dosmatch(pat, e)) {
			if (b->text != NULL)
				keepfound(e, max, _A_ARCH, (uint32_t)strlen(b->text), 0, 0);
			else if (b->file && !b->coded && stat(b->dir, &st) == 0)
				addfound(e, max, _A_ARCH, (uint32_t)st.st_size, st.st_mtime);
			else if (!b->file && subdirs)
				keepfound(e, max, _A_SUBDIR, 0, 0, 0);
		}
		if (b->file || (q = below(b->path, rel)) == NULL)
			continue;
		if (b->img != NULL) {
			if (imagepath(b, q, r, sizeof r) == 0)
				imagelist(b->img, r, imagefound, &s);
		} else if (under(b->dir, q, host, sizeof host, 0) == 0)
			scan(host, pat, subdirs, max);
	}
}

/*
 * The CD's volume as DOS names it, 8 characters and an extension of 3:
 * the first CD bound at D:'s root, its image's, or for a directory LBA2
 * unless it holds a TWINSEN directory and no LBA2, as the EU's and the
 * US's CDs name theirs.
 */
static void
cdlabel(char *s, size_t n)
{
	char path[Npath];
	const char *l;
	Bind *b;

	snprintf(s, n, "LBA2");
	for (b = dirs.bind; b < dirs.bind + dirs.nbind; b++)
		if (b->cd && b->path[0] == '\0' && !b->file)
			break;
	if (b == dirs.bind + dirs.nbind)
		return;
	if (b->img != NULL) {
		l = imagelabel(b->img);
		if (strlen(l) > 8)
			snprintf(s, n, "%.8s.%.3s", l, l + 8);
		else
			snprintf(s, n, "%s", l);
		return;
	}
	if (under(b->dir, "TWINSEN", path, sizeof path, 0) == 0 && isdir(path)
	&& (under(b->dir, "LBA2", path, sizeof path, 0) < 0 || !isdir(path)))
		snprintf(s, n, "TWINSEN");
}

static int
foundcmp(const void *a, const void *b)
{
	return watcomstricmp(((const Found*)a)->name, ((const Found*)b)->name);
}

static unsigned
nextfound(struct find_t *ft)
{
	Found *f;

	if (ifound >= nfound)
		return Nomore;
	f = &found[ifound++];
	memset(ft, 0, sizeof *ft);
	ft->attrib = (char)f->attrib;
	ft->wr_time = f->time;
	ft->wr_date = f->date;
	ft->size = f->size;
	snprintf(ft->name, sizeof ft->name, "%s", f->name);
	return 0;
}

/*
 * _dos_findfirst is DOS's search: the files of the pattern's directory
 * whose names match it, and its subdirectories where attr asks for
 * them, or the CD's volume alone for _A_VOLID. In C:\LBA2 the
 * preferences and the binds make one, and on the CD the binds. In
 * C:\LBA2\SAVE, where the saves lie, a name runs to Nsave characters in
 * its own case, as the Windows build's run-time gave the 1997 game's and
 * the Classic's give it, which names a save's file after the name it is
 * saved under. Elsewhere a name fits 8.3 and comes in upper case, as DOS
 * gave it, as the voice cache's names are sized for (InitVoiceFile). DOS
 * gave the entries in the directory's order: here they come sorted by
 * name whatever its case, every one of them, the same on every system,
 * so that a replay sees the same lists. A pattern too long for a path is
 * DOS's path not found.
 */
unsigned
_dos_findfirst(const char *pattern, unsigned attr, struct find_t *ft)
{
	char abs[Ndos], dir[Ndos+3], rel[Ndos], host[Npath], label[13], *pat, *p;
	Entry *vd, *ve;
	size_t max;
	int d;

	nfound = 0;
	ifound = 0;
	d = absolute(pattern, abs, sizeof abs);
	if (d == 0)
		return Nodir;
	if (attr & _A_VOLID) {
		if (d == Cddrive) {
			cdlabel(label, sizeof label);
			keepfound(label, N83, _A_VOLID, 0, 0, 0);
		}
		return nextfound(ft);
	}
	p = strrchr(abs, '/');
	pat = p != NULL ? p + 1 : abs;
	snprintf(dir, sizeof dir, "%c:\\%.*s", d, p != NULL ? (int)(p - abs) : 0, abs);
	switch (where(dir, rel, sizeof rel)) {
	case Wcroot:
		if ((attr & _A_SUBDIR) && dosmatch(pat, "LBA2"))
			addfound("LBA2", N83, _A_SUBDIR, 0, 0);
		break;
	case Wcd:
		scanbinds(1, rel, pat, attr & _A_SUBDIR, N83);
		break;
	case Wgame:
		max = watcomstricmp(rel, "SAVE") == 0 ? Nsave : N83;
		if (keeping()) {
			walk(rel, host, sizeof host, 0, &vd, &ve);
			if (ve != NULL && ve->state == Edir)
				scanview(ve, pat, attr & _A_SUBDIR, max);
		} else if (under(dirs.pref, rel, host, sizeof host, 0) == 0)
			scan(host, pat, attr & _A_SUBDIR, max);
		scanbinds(0, rel, pat, attr & _A_SUBDIR, max);
		break;
	default:
		return Nodir;
	}
	if (nfound > 1)
		qsort(found, nfound, sizeof found[0], foundcmp);
	return nextfound(ft);
}

unsigned
_dos_findnext(struct find_t *ft)
{
	return nextfound(ft);
}
