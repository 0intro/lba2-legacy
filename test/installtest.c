#include <ctype.h>
#include <fcntl.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#ifdef _WIN32
#include <direct.h>
#include <io.h>
#else
#include <unistd.h>
#endif
#include "../sys/dat.h"
#include "../sys/dos.h"
#include "../sys/fns.h"

#ifndef O_BINARY
#define O_BINARY	0
#endif

/*
 * installtest: the install the port finds where it starts
 * (sys/install.c), and where the game's files are read from through
 * the binds it makes (sys/files.c).
 *
 *	installtest dir trees
 *
 * Each case builds in dir a tree from trees/<list>, the names find
 * printed in a real install, each file holding its own path as its
 * bytes, or from names of its own: the CD in lower case, an empty
 * folder, Common alone. A list's LBA2.DAT is written as a cue sheet
 * naming LBA2.GOG, a raw image of a small CD of the test's, LBA2/RESS.HQR
 * and LBA2/VIDEO/VIDEO.HQR in its data track, and LBA2.OGG, its audio
 * track 2, as MP3 frames of silence, which the decoder tells by their
 * bytes as it tells GOG's Ogg Vorbis file, and so are the Classic's
 * Music files. The search starts in a folder of the tree, given as the
 * program's, the current directory an empty one, the drives left out,
 * the user's Saved Games the tree's "Saved Games", and the case checks
 * the install found and the file each game path gives: its bytes, or
 * none, or one of the image, or one decoded, or the port's text of
 * lba2.cfg, which speaks English, the EU CD's or, bound last as the
 * program binds it, sys/lba2.cfg's, and the names a search finds, the
 * Classic's saves' whatever their names. Cases of -c name CDs under
 * the tree, a directory and an image in either order, and cases of -c
 * alone an image and a CD's directory, each played whole. Two cases
 * start in the install's own folder, the current directory, where the
 * search looks first: alone, and beside another install given as the
 * program's. The parser of /proc/self/mounts reads a file of its own,
 * each path in it escaped as the kernel escapes it.
 */

enum
{
	Npath = 1100,
	Nline = 1024,
	Sector = 2048,
	Raw = 2352,
	Nimage = 32,	/* the image's data sectors */
	Nframe = 10,	/* its audio track's frames */
	Nmp3 = 10,	/* the MP3 frames of silence, 1152 samples each */
	Nwant = 8,
	Hport = 0x6000,	/* the first handle of a file of the port's own */
};

typedef struct Want Want;
typedef struct Case Case;

/*
 * A game path and where it must be read from: a file of the tree, ""
 * for none, "@" in the CD's image, "~" decoded, "=" the port's text.
 */
struct Want
{
	char	*path;
	char	*file;
};

struct Case
{
	char	*name;
	char	*list;	/* trees/list, or NULL for names */
	char	**names;
	int	lower;	/* the list's names in lower case */
	char	*start;	/* the folder searched, under the tree's root */
	char	*install;	/* the install found, NULL for none */
	Want	want[Nwant];
	char	*pattern;	/* a search, NULL for none, and the names it must find, a line each */
	char	*found;
};

int	portopen(const char*, int, ...);
int	portclose(int);
int	portread(int, void*, unsigned);
long	portlseek(int, long, int);

static char *noname[] = {NULL};
static char *common[] = {"Common/", "Common/RESS.HQR", "Common/VIDEO/", "Common/VIDEO/VIDEO.HQR", NULL};
static char *nobin[] = {"RESS.HQR", "LBA2.CFG", "LBA2.DAT", NULL};
static char *otheriso[] = {"RESS.HQR", "LBA2.CFG", "OTHER.ISO", NULL};
static char *image[] = {"Little Big Adventure 2.cue", "cdrom/", "cdrom/disc.bin", NULL};
static char *classicsaves[] = {"Common/", "Common/RESS.HQR", "CommonClassic/", "Save/", "Save/S1.LBA",
	"Save/En prison.LBA", "Saved Games/", "Saved Games/2point21/", "Saved Games/2point21/tlba2-classic/",
	"Saved Games/2point21/tlba2-classic/Save/", "Saved Games/2point21/tlba2-classic/Save/S9271.LBA",
	"Saved Games/2point21/tlba2-classic/Save/Zoe 2026 01.LBA", NULL};

static Case cases[] = {
	{"eucd", "eucd", NULL, 0, "", "the CD",
		{{"RESS.HQR", "LBA2/RESS.HQR"}, {"LBA2.CFG", "="}, {"D:\\README.TXT", "README.TXT"},
		{"D:\\LBA2\\VIDEO\\VIDEO.HQR", "LBA2/VIDEO/VIDEO.HQR"}, {"MUSIC\\JADPCM01.WAV", "LBA2/MUSIC/JADPCM01.WAV"}}, NULL, NULL},
	{"eucdlba2", "eucd", NULL, 0, "LBA2", "a DOS install",
		{{"RESS.HQR", "LBA2/RESS.HQR"}, {"D:\\README.TXT", "README.TXT"}, {"D:\\LBA2\\VOX\\EN_000.VOX", "LBA2/VOX/EN_000.VOX"}},
		NULL, NULL},
	{"eucdlower", "eucd", NULL, 1, "", "the CD",
		{{"RESS.HQR", "lba2/ress.hqr"}, {"D:\\README.TXT", "readme.txt"}, {"TEXT.HQR", "lba2/text.hqr"},
		{"LBA2.CFG", "="}}, NULL, NULL},
	{"uscd", "uscd", NULL, 0, "", "the CD",
		{{"RESS.HQR", "TWINSEN/RESS.HQR"}, {"LBA2.CFG", "TWINSEN/LBA2.CFG"},
		{"D:\\TWINSEN\\VIDEO\\VIDEO.HQR", "TWINSEN/VIDEO/VIDEO.HQR"}, {"D:\\LBA2\\VIDEO\\VIDEO.HQR", ""}}, NULL, NULL},
	{"gog", "gog", NULL, 0, "", "the Classic",
		{{"RESS.HQR", "Common/RESS.HQR"}, {"VOX\\EN_000.VOX", "Common/VOX/EN_000.VOX"}, {"LBA2.CFG", "="},
		{"D:\\LBA2\\VIDEO\\VIDEO.HQR", "Common/VIDEO/VIDEO.HQR"}, {"D:\\TRACK02.WAV", "~"},
		{"MUSIC\\JADPCM01.WAV", "~"}, {"MUSIC\\TADPCM1.WAV", "~"}, {"D:\\TRACK03.WAV", ""}}, NULL, NULL},
	{"gogcopy", "gog", NULL, 0, "Speedrun/Windows", "a DOS install",
		{{"RESS.HQR", "Speedrun/Windows/RESS.HQR"}, {"LBA2.CFG", "Speedrun/Windows/LBA2.CFG"},
		{"D:\\LBA2\\RESS.HQR", "@"}, {"D:\\LBA2\\VIDEO\\VIDEO.HQR", "@"}, {"D:\\TRACK02.WAV", "@"},
		{"D:\\TRACK03.WAV", ""}, {"MUSIC\\JADPCM01.WAV", ""}}, NULL, NULL},
	{"gogcommon", "gog", NULL, 0, "Common", NULL,
		{{"RESS.HQR", ""}, {"LBA2.CFG", "="}}, NULL, NULL},
	{"steam", "steam", NULL, 0, "", "the Classic",
		{{"RESS.HQR", "Common/RESS.HQR"}, {"LBA2.CFG", "="}, {"D:\\LBA2\\VOX\\FR_000.VOX", "Common/VOX/FR_000.VOX"},
		{"D:\\TRACK02.WAV", "~"}}, NULL, NULL},
	{"image", NULL, image, 0, "", "the CD's image",
		{{"RESS.HQR", "@"}, {"LBA2.CFG", "="}, {"D:\\LBA2\\VIDEO\\VIDEO.HQR", "@"}, {"D:\\TRACK02.WAV", "@"}}, NULL, NULL},
	{"empty", NULL, noname, 0, "", NULL,
		{{"RESS.HQR", ""}, {"D:\\LBA2\\VIDEO\\VIDEO.HQR", ""}}, NULL, NULL},
	{"common", NULL, common, 0, "", NULL,
		{{"RESS.HQR", ""}, {"VIDEO\\VIDEO.HQR", ""}}, NULL, NULL},
	{"nobin", NULL, nobin, 0, "", "a DOS install",
		{{"RESS.HQR", "RESS.HQR"}, {"D:\\LBA2\\VIDEO\\VIDEO.HQR", ""}}, NULL, NULL},
	{"otheriso", NULL, otheriso, 0, "", "a DOS install",
		{{"RESS.HQR", "RESS.HQR"}, {"D:\\LBA2\\VIDEO\\VIDEO.HQR", ""}, {"D:\\LBA2\\RESS.HQR", ""}}, NULL, NULL},
	{"classicsaves", NULL, classicsaves, 0, "", "the Classic",
		{{"SAVE\\S1.LBA", "Save/S1.LBA"}, {"SAVE\\S9271.LBA", "Saved Games/2point21/tlba2-classic/Save/S9271.LBA"},
		{"SAVE\\En prison.LBA", "Save/En prison.LBA"},
		{"SAVE\\Zoe 2026 01.LBA", "Saved Games/2point21/tlba2-classic/Save/Zoe 2026 01.LBA"}},
		"SAVE\\*.LBA", "En prison.LBA\nS1.LBA\nS9271.LBA\nZoe 2026 01.LBA\n"},
	{NULL, NULL, NULL, 0, NULL, NULL, {{NULL, NULL}}, NULL, NULL},
};

static char *cds[] = {"RESS.HQR", "LBA2.CFG", "LBA2.DAT", "LBA2.GOG", "LBA2.OGG", "cd/", "cd/README.TXT",
	"cd/TRACK03.WAV", NULL};
static char *alone[] = {"start/", "img/", "img/LBA2.DAT", "img/LBA2.GOG", "img/LBA2.OGG", NULL};
static char *cddir[] = {"start/", "cd/", "cd/README.TXT", "cd/LBA2/", "cd/LBA2/RESS.HQR", NULL};

typedef struct Cdcase Cdcase;

/* A case whose CDs -c names, under the tree's root, in turn. */
struct Cdcase
{
	Case	c;
	char	*cd[Ncd];
};

static Cdcase cdcases[] = {
	{{"cds", NULL, cds, 0, "", "a DOS install",
		{{"RESS.HQR", "RESS.HQR"}, {"D:\\LBA2\\VIDEO\\VIDEO.HQR", "@"}, {"D:\\TRACK02.WAV", "@"},
		{"D:\\TRACK03.WAV", "cd/TRACK03.WAV"}, {"D:\\README.TXT", "cd/README.TXT"}}, NULL, NULL},
		{"LBA2.DAT", "cd"}},
	{{"cdsswapped", NULL, cds, 0, "", "a DOS install",
		{{"D:\\README.TXT", "cd/README.TXT"}, {"D:\\LBA2\\VIDEO\\VIDEO.HQR", "@"},
		{"D:\\TRACK03.WAV", "cd/TRACK03.WAV"}}, NULL, NULL},
		{"cd", "LBA2.DAT"}},
	{{"whole", NULL, alone, 0, "start", "the CD",
		{{"RESS.HQR", "@"}, {"LBA2.CFG", "="}, {"D:\\LBA2\\VIDEO\\VIDEO.HQR", "@"}, {"D:\\TRACK02.WAV", "@"}}, NULL, NULL},
		{"img/LBA2.DAT"}},
	{{"wholedir", NULL, cddir, 0, "start", "the CD",
		{{"RESS.HQR", "cd/LBA2/RESS.HQR"}, {"D:\\README.TXT", "cd/README.TXT"}, {"LBA2.CFG", "="}}, NULL, NULL},
		{"cd"}},
	{{NULL, NULL, NULL, 0, NULL, NULL, {{NULL, NULL}}, NULL, NULL}, {NULL}},
};

static char cfg[] = "LBA2.CFG";	/* the game's settings, bound last */
static char top[Npath], trees[Npath];
static char empty[Npath];	/* the current directory of the cases */
static int fails;
static uint8_t iso[Nimage*Sector];

void
fatal(char *fmt, ...)
{
	va_list arg;

	va_start(arg, fmt);
	fprintf(stderr, "installtest: ");
	vfprintf(stderr, fmt, arg);
	fprintf(stderr, "\n");
	va_end(arg);
	exit(1);
}

static void
fail(char *fmt, ...)
{
	va_list arg;

	va_start(arg, fmt);
	fprintf(stderr, "installtest: ");
	vfprintf(stderr, fmt, arg);
	fprintf(stderr, "\n");
	va_end(arg);
	if (++fails >= 20)
		fatal("too many failures");
}

/* A path made as snprintf makes it into out, fatal if it is cut short. */
static void
pathf(char *out, int n, char *fmt, ...)
{
	va_list arg;
	int k;

	va_start(arg, fmt);
	k = vsnprintf(out, n, fmt, arg);
	va_end(arg);
	if (k < 0 || k >= n)
		fatal("too long a path: %s", out);
}

static void
makedir(char *path)
{
#ifdef _WIN32
	_mkdir(path);
#else
	mkdir(path, 0777);
#endif
}

/* The host's current directory made path: 0, or -1. */
static int
gohost(char *path)
{
#ifdef _WIN32
	return _chdir(path);
#else
	return chdir(path);
#endif
}

static void
put(char *path, const void *b, size_t n)
{
	FILE *f;

	f = fopen(path, "wb");
	if (f == NULL || fwrite(b, 1, n, f) != n || fclose(f) != 0)
		fatal("writing %s", path);
}

static void
le32(uint8_t *p, uint32_t v)
{
	p[0] = v;
	p[1] = v>>8;
	p[2] = v>>16;
	p[3] = v>>24;
}

/* A directory record at p: its length. */
static int
record(uint8_t *p, uint32_t s, uint32_t size, int dir, char *name, int namelen)
{
	int len;

	len = 33 + namelen;
	len += len & 1;
	memset(p, 0, len);
	p[0] = len;
	le32(p+2, s);
	le32(p+10, size);
	p[25] = dir ? 2 : 0;
	p[32] = namelen;
	memcpy(p+33, name, namelen);
	return len;
}

/*
 * The image's data track: the volume LBA2 at 16, the root at 18 with
 * LBA2, LBA2 at 19 with RESS.HQR and VIDEO, VIDEO at 20 with VIDEO.HQR,
 * the files at 21 and 22, each holding its path.
 */
static void
makeiso(void)
{
	uint8_t *p;

	p = iso + 16*Sector;
	p[0] = 1;
	memcpy(p+1, "CD001", 5);
	p[6] = 1;
	memset(p+40, ' ', 32);
	memcpy(p+40, "LBA2", 4);
	record(p+156, 18, Sector, 1, "\0", 1);
	p = iso + 18*Sector;
	p += record(p, 18, Sector, 1, "\0", 1);
	p += record(p, 18, Sector, 1, "\1", 1);
	record(p, 19, Sector, 1, "LBA2", 4);
	p = iso + 19*Sector;
	p += record(p, 19, Sector, 1, "\0", 1);
	p += record(p, 18, Sector, 1, "\1", 1);
	p += record(p, 21, 13, 0, "RESS.HQR;1", 10);
	record(p, 20, Sector, 1, "VIDEO", 5);
	p = iso + 20*Sector;
	p += record(p, 20, Sector, 1, "\0", 1);
	p += record(p, 19, Sector, 1, "\1", 1);
	record(p, 22, 20, 0, "VIDEO.HQR;1", 11);
	memcpy(iso + 21*Sector, "LBA2/RESS.HQR", 13);
	memcpy(iso + 22*Sector, "LBA2/VIDEO/VIDEO.HQR", 20);
}

/* The image as raw sectors at path, then its audio track with audio. */
static void
makebin(char *path, int audio)
{
	uint8_t raw[Raw];
	FILE *f;
	int s;

	f = fopen(path, "wb");
	if (f == NULL)
		fatal("writing %s", path);
	for (s = 0; s < Nimage; s++) {
		memset(raw, 0, sizeof raw);
		memcpy(raw+16, iso + s*Sector, Sector);
		if (fwrite(raw, 1, Raw, f) != Raw)
			fatal("writing %s", path);
	}
	memset(raw, 0x55, sizeof raw);
	for (s = 0; audio && s < Nframe; s++)
		if (fwrite(raw, 1, Raw, f) != Raw)
			fatal("writing %s", path);
	if (fclose(f) != 0)
		fatal("writing %s", path);
}

/* An MP3 file of silence at path: frames of MPEG-1 Layer III at 128 kb/s, stereo at 44100 Hz, whose side information gives no data. */
static void
makemp3(char *path)
{
	static uint8_t frame[417] = {0xFF, 0xFB, 0x90, 0x00};
	FILE *f;
	int i;

	f = fopen(path, "wb");
	if (f == NULL)
		fatal("writing %s", path);
	for (i = 0; i < Nmp3; i++)
		if (fwrite(frame, 1, sizeof frame, f) != sizeof frame)
			fatal("writing %s", path);
	if (fclose(f) != 0)
		fatal("writing %s", path);
}

/*
 * name, a tree's entry, made under root: a directory, or a file of its
 * own path's bytes, an image for LBA2.DAT and LBA2.GOG, the CD's image
 * alone for a .cue and cdrom/disc.bin, a sound for LBA2.OGG and the
 * Classic's Music.
 */
static void
make(char *root, char *name)
{
	static char dat[] = "FILE \"LBA2.GOG\" BINARY\r\n  TRACK 01 MODE1/2352\r\n    INDEX 01 00:00:00\r\n"
		"FILE \"LBA2.OGG\" MP3\r\n  TRACK 02 AUDIO\r\n      INDEX 01 00:00:00\r\n";
	static char cue[] = "FILE \"cdrom/disc.bin\" BINARY\n  TRACK 01 MODE1/2352\n    INDEX 01 00:00:00\n"
		"  TRACK 02 AUDIO\n    PREGAP 00:02:00\n    INDEX 01 00:00:32\n";
	char path[Npath], *base;
	size_t n;

	n = strlen(name);
	pathf(path, sizeof path, "%s/%s", root, name);
	if (n > 0 && name[n-1] == '/') {
		path[strlen(path)-1] = '\0';
		makedir(path);
		return;
	}
	base = strrchr(name, '/');
	base = base != NULL ? base+1 : name;
	if (strcmp(base, "LBA2.DAT") == 0)
		put(path, dat, strlen(dat));
	else if (strcmp(base, "LBA2.GOG") == 0)
		makebin(path, 0);
	else if (strcmp(base, "disc.bin") == 0)
		makebin(path, 1);
	else if (n > 4 && strcmp(name+n-4, ".cue") == 0)
		put(path, cue, strlen(cue));
	else if (strcmp(base, "LBA2.OGG") == 0 || (strstr(name, "Common/Music/") != NULL && n > 4 && strcmp(name+n-4, ".ogg") == 0))
		makemp3(path);
	else if (strcmp(base, "OTHER.ISO") == 0) {
		memcpy(iso + 19*Sector + 68 + 33, "RESS.HQX", 8);
		memcpy(iso + 18*Sector + 68 + 33, "LBA3", 4);
		put(path, iso, sizeof iso);
		memcpy(iso + 18*Sector + 68 + 33, "LBA2", 4);
		memcpy(iso + 19*Sector + 68 + 33, "RESS.HQR", 8);
	} else
		put(path, name, n);
}

/* The case's tree built at root. */
static void
build(Case *c, char *root)
{
	char path[Npath], line[Nline], *p;
	char **s;
	FILE *f;
	int n;

	makedir(root);
	if (c->list == NULL) {
		for (s = c->names; *s != NULL; s++)
			make(root, *s);
		return;
	}
	pathf(path, sizeof path, "%s/%s", trees, c->list);
	f = fopen(path, "r");
	if (f == NULL)
		fatal("no %s", path);
	while (fgets(line, sizeof line, f) != NULL) {
		n = strlen(line);
		while (n > 0 && (line[n-1] == '\n' || line[n-1] == '\r'))
			line[--n] = '\0';
		if (n == 0 || line[0] == '#')
			continue;
		if (c->lower)
			for (p = line; *p != '\0'; p++)
				*p = tolower((unsigned char)*p);
		make(root, line);
	}
	fclose(f);
}

/*
 * The game's file at path read through the port into b, n bytes at
 * most, its handle's kind in *own (1 for a handle of the port's own):
 * its bytes, -1 where it opens none.
 */
static long
readall(char *path, char *b, unsigned n, int *own)
{
	long k;
	int fd, r;

	if ((fd = portopen(path, O_RDONLY|O_BINARY)) < 0)
		return -1;
	*own = fd >= Hport;
	for (k = 0; (unsigned long)k < n - 1 && (r = portread(fd, b + k, n - 1 - (unsigned)k)) > 0; k += r)
		;
	b[k] = '\0';
	portclose(fd);
	return k;
}

/* Whether path, a game path, is read as want says. */
static void
check(char *name, Want *w)
{
	static char b[Npath];
	long k;
	int own;

	own = 0;
	k = readall(w->path, b, sizeof b, &own);
	if (w->file[0] == '\0') {
		if (k >= 0)
			fail("%s: %s found, want none", name, w->path);
	} else if (strcmp(w->file, "@") == 0) {
		if (k < 0 || !own)
			fail("%s: %s, want it in the CD's image", name, w->path);
	} else if (strcmp(w->file, "~") == 0) {
		if (k < 44 || !own || memcmp(b, "RIFF", 4) != 0 || memcmp(b+8, "WAVEfmt ", 8) != 0)
			fail("%s: %s, want a WAV file decoded", name, w->path);
	} else if (strcmp(w->file, "=") == 0) {
		if (k <= 0 || !own || strstr(b, "\r\nLanguage: English\r\n") == NULL
		|| strstr(b, "\r\nLanguageCD: English\r\n") == NULL)
			fail("%s: %s, want the port's text, which speaks English", name, w->path);
	} else if (k < 0 || own || strcmp(b, w->file) != 0)
		fail("%s: %s, want %s", name, w->path, w->file);
}

/* The case c run, the CDs of cd under its tree's root named as -c names them, NULL ending the list. */
static void
runcase(Case *c, char **cd)
{
	char root[Npath], start[Npath], pref[Npath], saved[Npath], cdpath[Ncd][Npath], *cds[Ncd], names[Nline];
	struct find_t ft;
	char *got;
	unsigned r;
	Want *w;
	size_t k;
	int ncd;

	pathf(root, sizeof root, "%s/%s", top, c->name);
	build(c, root);
	pathf(start, sizeof start, "%s/%s", root, c->start);
	pathf(pref, sizeof pref, "%s/pref-%s", top, c->name);
	pathf(saved, sizeof saved, "%s/Saved Games", root);
	makedir(pref);
	for (ncd = 0; ncd < Ncd && cd != NULL && cd[ncd] != NULL; ncd++) {
		pathf(cdpath[ncd], sizeof cdpath[ncd], "%s/%s", root, cd[ncd]);
		cds[ncd] = cdpath[ncd];
	}
	got = startin(pref, start, cds, ncd, saved);
	bindconfig(cfg, (char*)lba2cfg);
	if ((got == NULL) != (c->install == NULL) || (got != NULL && strcmp(got, c->install) != 0))
		fail("%s: found %s, want %s", c->name, got != NULL ? got : "none", c->install != NULL ? c->install : "none");
	for (w = c->want; w < c->want + Nwant && w->path != NULL; w++)
		check(c->name, w);
	if (c->pattern != NULL) {
		names[0] = '\0';
		k = 0;
		for (r = _dos_findfirst(c->pattern, _A_NORMAL, &ft); r == 0 && k < sizeof names; r = _dos_findnext(&ft))
			k += (size_t)snprintf(names + k, sizeof names - k, "%s\n", ft.name);
		if (strcmp(names, c->found) != 0)
			fail("%s: %s finds \"%s\", want \"%s\"", c->name, c->pattern, names, c->found);
	}
}

/* The case of cases named name. */
static Case*
casenamed(char *name)
{
	Case *c;

	for (c = cases; c->name != NULL; c++)
		if (strcmp(c->name, name) == 0)
			return c;
	fatal("no case %s", name);
	return NULL;
}

/*
 * Case c started in its install's folder, the current directory, and
 * the install of other, if not NULL, given as the program's: c's
 * install found, its files read from it.
 */
static void
runcwd(Case *c, Case *other)
{
	char root[Npath], start[Npath], pref[Npath], ostart[Npath], name[Npath];
	char *got;
	Want *w;

	pathf(name, sizeof name, "%s, the current directory%s%s", c->name, other != NULL ? " beside " : "",
		other != NULL ? other->name : "");
	pathf(root, sizeof root, "%s/cwd-%s", top, c->name);
	build(c, root);
	pathf(start, sizeof start, "%s/%s", root, c->start);
	pathf(pref, sizeof pref, "%s/pref-cwd-%s", top, c->name);
	makedir(pref);
	if (other != NULL) {
		pathf(root, sizeof root, "%s/prog-%s", top, other->name);
		build(other, root);
		pathf(ostart, sizeof ostart, "%s/%s", root, other->start);
	}
	if (gohost(start) != 0)
		fatal("%s: no such directory", start);
	got = startin(pref, other != NULL ? ostart : NULL, NULL, 0, NULL);
	bindconfig(cfg, (char*)lba2cfg);
	if (got == NULL || strcmp(got, c->install) != 0)
		fail("%s: found %s, want %s", name, got != NULL ? got : "none", c->install);
	for (w = c->want; w < c->want + Nwant && w->path != NULL; w++)
		check(name, w);
	if (gohost(empty) != 0)
		fatal("%s: no such directory", empty);
}

#ifndef _WIN32
/* s with the kernel's escapes of /proc/self/mounts, \040 for a space, \011, \012 and \134, in out. */
static void
mangle(char *out, int n, char *s)
{
	int k;

	for (k = 0; *s != '\0' && k+4 < n; s++) {
		if (*s == ' ' || *s == '\t' || *s == '\n' || *s == '\\')
			k += snprintf(out+k, n-k, "\\%03o", (unsigned char)*s);
		else
			out[k++] = *s;
	}
	out[k] = '\0';
	if (*s != '\0')
		fatal("%s: too long a path", s);
}

/*
 * The mounts' parser: an iso9660 mount, its name escaped, holding the
 * CD's VIDEO, after one of ext4 holding it too and a udf one without.
 */
static void
mounts(void)
{
	char a[Npath], b[Npath], m[Npath], t[4*Npath], line[16*Npath], out[Npath];

	pathf(a, sizeof a, "%s/mnt/LBA \\CD", top);
	pathf(b, sizeof b, "%s/mnt/other", top);
	pathf(m, sizeof m, "%s/mnt", top);
	makedir(m);
	makedir(a);
	makedir(b);
	pathf(m, sizeof m, "%s/lba2", a);
	makedir(m);
	pathf(m, sizeof m, "%s/lba2/video", a);
	makedir(m);
	pathf(m, sizeof m, "%s/lba2/video/video.hqr", a);
	put(m, "x", 1);
	pathf(m, sizeof m, "%s/mnt/LBA2", top);
	makedir(m);
	pathf(m, sizeof m, "%s/mnt/LBA2/VIDEO", top);
	makedir(m);
	pathf(m, sizeof m, "%s/mnt/LBA2/VIDEO/VIDEO.HQR", top);
	put(m, "x", 1);
	mangle(t, sizeof t, top);
	pathf(line, sizeof line, "/dev/sda1 %s/mnt ext4 rw 0 0\n/dev/sr1 %s/mnt/other udf ro 0 0\n/dev/sr0 %s/mnt/LBA\\040\\134CD iso9660 ro 0 0\n",
		t, t, t);
	pathf(m, sizeof m, "%s/mounts", top);
	put(m, line, strlen(line));
	out[0] = '\0';
	if (cdmount(m, out, sizeof out) != 0 || strcmp(out, a) != 0)
		fail("mounts: %s, want %s", out, a);
}
#endif

int
main(int argc, char **argv)
{
	Case *c;
	Cdcase *d;

	if (argc != 3) {
		fprintf(stderr, "usage: installtest dir trees\n");
		return 2;
	}
	makedir(argv[1]);
	if (getcwd(top, sizeof top) == NULL)
		fatal("no current directory");
	if (argv[1][0] == '/' || (argv[1][0] != '\0' && argv[1][1] == ':'))
		snprintf(top, sizeof top, "%s", argv[1]);
	else
		snprintf(top + strlen(top), sizeof top - strlen(top), "/%s", argv[1]);
	if (argv[2][0] == '/' || (argv[2][0] != '\0' && argv[2][1] == ':'))
		snprintf(trees, sizeof trees, "%s", argv[2]);
	else {
		if (getcwd(trees, sizeof trees) == NULL)
			fatal("no current directory");
		snprintf(trees + strlen(trees), sizeof trees - strlen(trees), "/%s", argv[2]);
	}
	makeiso();
	pathf(empty, sizeof empty, "%s/empty", top);
	makedir(empty);
	if (gohost(empty) != 0)
		fatal("%s: no such directory", empty);
	setdrives(0);
	for (c = cases; c->name != NULL; c++)
		runcase(c, NULL);
	for (d = cdcases; d->c.name != NULL; d++)
		runcase(&d->c, d->cd);
	runcwd(casenamed("eucd"), NULL);
	runcwd(casenamed("gog"), casenamed("nobin"));
#ifndef _WIN32
	mounts();
#endif
	if (fails > 0)
		return 1;
	printf("installtest: ok\n");
	return 0;
}
