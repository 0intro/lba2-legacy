#include <dirent.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#endif
#include "dat.h"
#include "fns.h"

/*
 * The install the port starts in, as a player starts it from the
 * install's folder: the current directory, else the program's. An
 * install is known by the files the port reads from it, and gives the
 * game's directories and its CD as binds (files.c): the CD itself or a
 * copy of its files, the CD's image alone, GOG's and Steam's Classic, or
 * a DOS install, GOG's copy for DOSBox among them. The CD is the EU's,
 * its game in LBA2, or the US's, in TWINSEN. A DOS install's CD is its
 * parent holding the CD's VIDEO, as the CD's game directory has it, else
 * a cue sheet or an ISO beside it whose data holds it, as GOG's copy has
 * LBA2.DAT, else a CD-ROM drive's, as LBA2's OpenCD asked MSCDEX for the
 * drive of its volume. The EU CD's game directory played as the game's
 * reads the lba2.cfg its installer wrote, English for the languages the
 * CD's leaves empty. The Classic's Common stands for its CD: the
 * game's directory and the CD's game directory, its Music\track6.ogg
 * the CD's audio track, decoded, its lba2.cfg the one beside the
 * program or the program's text of it, as every install's where its
 * files hold none (bindconfig). Its saves are bound read
 * only at SAVE after its files: its own Save, where it keeps them in its
 * folder, then its Save in the user's Saved Games. A record and its
 * replay leave the drives (setdrives) and the user's folders out, so
 * that a record plays to its input alone on every system.
 */

enum
{
	Npath = 1024,
	Nline = 1024,
	Nmark = 2,
};

/* How an install's CD is found */
enum
{
	Cdrows,		/* its rows' */
	Cdsearch,	/* its parent's, an image beside it, a drive's */
};

/* A row's kind of bind */
enum
{
	Rdir,	/* a directory */
	Rcoded,	/* a file read as a WAV file, decoded */
	Rtext,	/* the port's text */
};

typedef struct Row Row;
typedef struct Install Install;

/* A bind an install makes: what is bound at the game path path, on the CD's drive with cd set. */
struct Row
{
	int	cd;
	char	*path;
	int	kind;
	char	*dir;	/* under the install's root, "." for the root, or the text */
};

/* An install the port knows by the files marker names under its root. */
struct Install
{
	char	*name;
	char	*marker[Nmark];
	Row	row[Nrow];
	int	cdfrom;
	char	*saved;	/* its saves' folder under the user's Saved Games, or NULL */
};

/*
 * The lba2.cfg the EU CD's installer wrote from the CD's, whose Language
 * and LanguageCD are empty, so that the game shows its texts in French
 * and speaks none: the CD's keys, English for its languages, as the US
 * CD's own has them.
 */
static char eucfg[] =
	"; L.B.A.2 Configuration file (Electronic Arts)\r\n"
	"\r\n"
	"Language: English\r\n"
	"LanguageCD: English\r\n"
	"FlagKeepVoice: OFF\r\n"
	"FlagDisplayText: ON\r\n"
	"WaveVolume:\r\n"
	"VoiceVolume:\r\n"
	"MusicVolume:\r\n"
	"CDVolume:\r\n"
	"MasterVolume:\r\n"
	"CompressSave: 1\r\n"
	"WinMode: 0\r\n"
	"LastSave:\r\n"
	"Shadow: 3\r\n"
	"AllCameras: 1\r\n"
	"ReverseStereo: 0\r\n"
	"DetailLevel: 3\r\n"
	"Version: 3\r\n"
	"LanguageInstall:\r\n"
	"Demo:\r\n";

static int drives = 1;	/* the CD-ROM drives sought, 0 for the tests */

static Install installs[] = {
	{"the Classic", {"Common/RESS.HQR", "CommonClassic"},
		{{0, "", Rdir, "Common"}, {0, "SAVE", Rdir, "Save"},
		{1, "LBA2", Rdir, "Common"}, {1, "TRACK02.WAV", Rcoded, "Common/Music/track6.ogg"}}, Cdrows,
		"2point21/tlba2-classic/Save"},
	{"the CD", {"LBA2/RESS.HQR", "LBA2/VIDEO/VIDEO.HQR"},
		{{0, "LBA2.CFG", Rtext, eucfg}, {0, "", Rdir, "LBA2"}, {1, "", Rdir, "."}}, Cdrows, NULL},
	{"the CD", {"TWINSEN/RESS.HQR", "TWINSEN/VIDEO/VIDEO.HQR"},
		{{0, "", Rdir, "TWINSEN"}, {1, "", Rdir, "."}}, Cdrows, NULL},
	{"a DOS install", {"RESS.HQR", "LBA2.CFG"},
		{{0, "", Rdir, "."}}, Cdsearch, NULL},
};

/* Whether root holds each of i's markers. */
static int
holds(char *root, Install *i)
{
	char path[Npath];
	int k;

	for (k = 0; k < Nmark && i->marker[k] != NULL; k++)
		if (findhost(root, i->marker[k], path, sizeof path) < 0)
			return 0;
	return 1;
}

/* Whether a file's name ends in ext, whatever its case. */
static int
endsin(char *name, char *ext)
{
	size_t n, e;

	n = strlen(name);
	e = strlen(ext);
	return n > e && watcomstricmp(name+n-e, ext) == 0;
}

/* The CD's game directory in the CD's image at path, LBA2 or TWINSEN holding rel, into dir: 0, or -1 for none or no image. */
static int
imagegame(char *path, char *rel, char *dir, int n)
{
	static char *games[] = {"LBA2", "TWINSEN"};
	char err[256], file[Npath];
	uint32_t s, size;
	Image *m;
	int i, r;

	m = imageopen(path, err, sizeof err);
	if (m == NULL)
		return -1;
	r = -1;
	for (i = 0; i < (int)nelem(games) && r < 0; i++) {
		snprintf(file, sizeof file, "%s/%s", games[i], rel);
		if (imagefile(m, file, &s, &size) == 0) {
			snprintf(dir, n, "%s", games[i]);
			r = 0;
		}
	}
	imageclose(m);
	return r;
}

/* The cue sheet or ISO of dir whose CD's game directory holds rel, the first by name, into best and its game directory into game: 0, or -1. */
static int
findimage(char *dir, char *rel, char *best, int n, char *game, int ngame)
{
	char path[Npath], g[16];
	struct dirent *e;
	DIR *d;

	d = opendir(dir);
	if (d == NULL)
		return -1;
	best[0] = '\0';
	while ((e = readdir(d)) != NULL) {
		if (!endsin(e->d_name, ".cue") && !endsin(e->d_name, ".dat") && !endsin(e->d_name, ".iso"))
			continue;
		if (snprintf(path, sizeof path, "%s/%s", dir, e->d_name) >= (int)sizeof path)
			continue;
		if ((best[0] == '\0' || strcmp(path, best) < 0) && imagegame(path, rel, g, sizeof g) == 0) {
			snprintf(best, n, "%s", path);
			snprintf(game, ngame, "%s", g);
		}
	}
	closedir(d);
	return best[0] == '\0' ? -1 : 0;
}

/* Whether the host's directory root holds the CD's game directory with rel in it. */
static int
cdholds(char *root, char *rel)
{
	char path[Npath], file[Npath];

	snprintf(file, sizeof file, "LBA2/%s", rel);
	if (findhost(root, file, path, sizeof path) == 0)
		return 1;
	snprintf(file, sizeof file, "TWINSEN/%s", rel);
	return findhost(root, file, path, sizeof path) == 0;
}

#ifdef _WIN32
/* The root of the first CD-ROM drive holding the CD's VIDEO into out: 0, or -1. */
static int
cddrive(char *out, int n)
{
	char root[4];
	DWORD mask;
	UINT mode;
	int c, r;

	if (!drives)
		return -1;
	r = -1;
	mode = SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOOPENFILEERRORBOX);
	mask = GetLogicalDrives();
	for (c = 'C'; c <= 'Z' && r < 0; c++) {
		if ((mask & ((DWORD)1 << (c-'A'))) == 0)
			continue;
		snprintf(root, sizeof root, "%c:\\", c);
		if (GetDriveTypeA(root) == DRIVE_CDROM && cdholds(root, "VIDEO/VIDEO.HQR")) {
			snprintf(out, n, "%s", root);
			r = 0;
		}
	}
	SetErrorMode(mode);
	return r;
}
#else
/* s, a mount point as /proc/self/mounts writes it, its octal escapes (\040) undone. */
static void
unescape(char *s)
{
	char *d;

	for (d = s; *s != '\0'; d++) {
		if (s[0] == '\\' && s[1] >= '0' && s[1] <= '3' && s[2] >= '0' && s[2] <= '7' && s[3] >= '0' && s[3] <= '7') {
			*d = (char)((s[1]-'0')<<6 | (s[2]-'0')<<3 | (s[3]-'0'));
			s += 4;
		} else
			*d = *s++;
	}
	*d = '\0';
}

/* cdmount: the mount point of the first CD's file system (iso9660, udf) in mounts holding the CD's VIDEO into out: 0, or -1. */
int
cdmount(char *mounts, char *out, int n)
{
	char line[Nline], dev[Nline], mnt[Nline], type[64];
	FILE *f;
	int r;

	f = fopen(mounts, "r");
	if (f == NULL)
		return -1;
	r = -1;
	while (r < 0 && fgets(line, sizeof line, f) != NULL) {
		if (sscanf(line, "%1023s %1023s %63s", dev, mnt, type) != 3)
			continue;
		if (strcmp(type, "iso9660") != 0 && strcmp(type, "udf") != 0)
			continue;
		unescape(mnt);
		if (cdholds(mnt, "VIDEO/VIDEO.HQR")) {
			snprintf(out, n, "%s", mnt);
			r = 0;
		}
	}
	fclose(f);
	return r;
}

static int
cddrive(char *out, int n)
{
	if (!drives)
		return -1;
	return cdmount("/proc/self/mounts", out, n);
}
#endif

/* A bind's failure said, and the program ended. */
static void
cannot(char *what, char *err)
{
	fatal("%s: %s", what, err);
}

/* The lba2.cfg of the CD's game directory game, played as the game's, bound before it: the EU CD's installer's for LBA2. */
static void
cdconfig(char *game)
{
	char err[256];

	if (strcmp(game, "LBA2") == 0 && bindtext(0, "LBA2.CFG", eucfg, err, sizeof err) < 0)
		cannot("LBA2.CFG", err);
}

/*
 * A DOS install's CD bound: its parent holding the CD's VIDEO, else an
 * image beside it whose game directory holds VIDEO, else a CD-ROM
 * drive's, else its parent, as -c's default.
 */
static void
searchcd(char *root)
{
	char cd[Npath], path[Npath], game[16], err[256];

	snprintf(cd, sizeof cd, "%s/..", root);
	if (!cdholds(cd, "VIDEO/VIDEO.HQR")) {
		if (findimage(root, "VIDEO/VIDEO.HQR", path, sizeof path, game, sizeof game) == 0) {
			if (bindpath(1, "", path, err, sizeof err) < 0)
				cannot(path, err);
			return;
		}
		if (cddrive(path, sizeof path) == 0)
			snprintf(cd, sizeof cd, "%s", path);
	}
	if (bindpath(1, "", cd, err, sizeof err) < 0)
		cannot(cd, err);
}

/* i's binds under root and saved, the user's Saved Games, the ncd CDs of cd in place of its CD's where given. */
static void
bindinstall(Install *i, char *root, char **cd, int ncd, const char *saved)
{
	char path[Npath], err[256];
	Row *r;
	int k;

	for (r = i->row; r < i->row + Nrow && r->path != NULL; r++) {
		if (r->cd && ncd > 0)
			continue;
		if (r->kind == Rtext) {
			k = bindtext(r->cd, r->path, r->dir, err, sizeof err);
			if (k < 0)
				cannot(r->path, err);
			continue;
		}
		if (findhost(root, r->dir, path, sizeof path) < 0)
			continue;
		if (r->kind == Rcoded)
			k = bindfile(r->cd, r->path, path, 1, err, sizeof err);
		else
			k = bindpath(r->cd, r->path, path, err, sizeof err);
		if (k < 0)
			cannot(path, err);
	}
	if (saved != NULL && i->saved != NULL && findhost(saved, i->saved, path, sizeof path) == 0)
		if (bindpath(0, "SAVE", path, err, sizeof err) < 0)
			cannot(path, err);
	if (ncd > 0)
		bindcds(cd, ncd);
	else if (i->cdfrom == Cdsearch)
		searchcd(root);
}

/*
 * The CD's image of root played whole, root holding no install: its
 * game directory bound as the game's, the image as the CD, or with CDs
 * given those in its place. 0, or -1 for none.
 */
static int
wholeimage(char *root, char **cd, int ncd)
{
	char path[Npath], game[16], err[256];

	if (findimage(root, "RESS.HQR", path, sizeof path, game, sizeof game) < 0)
		return -1;
	cdconfig(game);
	if (bindimage(0, "", path, game, err, sizeof err) < 0)
		cannot(path, err);
	if (ncd > 0)
		bindcds(cd, ncd);
	else if (bindpath(1, "", path, err, sizeof err) < 0)
		cannot(path, err);
	return 0;
}

/* The install root holds, bound: its name, or NULL. */
static char*
recognize(char *root, char **cd, int ncd, const char *saved)
{
	Install *i;

	for (i = installs; i < installs + nelem(installs); i++)
		if (holds(root, i)) {
			bindinstall(i, root, cd, ncd, saved);
			return i->name;
		}
	if (wholeimage(root, cd, ncd) == 0)
		return "the CD's image";
	return NULL;
}

/* setdrives: whether the CD-ROM drives are sought, as by default, or left out, as the tests and the records do. */
void
setdrives(int on)
{
	drives = on;
}

/* The host's directory of root's CD's game directory, LBA2 or TWINSEN holding RESS.HQR, into dir: its name, or NULL for none. */
static char*
cdgame(char *root, char *dir, int n)
{
	static char *games[] = {"LBA2", "TWINSEN"};
	char file[Npath];
	int i;

	for (i = 0; i < (int)nelem(games); i++) {
		snprintf(file, sizeof file, "%s/RESS.HQR", games[i]);
		if (findhost(root, file, dir, n) == 0)
			return findhost(root, games[i], dir, n) == 0 ? games[i] : NULL;
	}
	return NULL;
}

/*
 * The first of the ncd CDs of cd, a directory or an image, that holds
 * the CD's game directory, played whole: that directory bound as the
 * game's, then the CDs. Its index in cd, or -1 for none.
 */
static int
wholecd(char **cd, int ncd)
{
	char path[Npath], game[16], err[256], *g;
	int i;

	for (i = 0; i < ncd; i++) {
		if ((g = cdgame(cd[i], path, sizeof path)) != NULL) {
			cdconfig(g);
			if (bindpath(0, "", path, err, sizeof err) < 0)
				cannot(path, err);
			break;
		}
		if (imagegame(cd[i], "RESS.HQR", game, sizeof game) == 0) {
			cdconfig(game);
			if (bindimage(0, "", cd[i], game, err, sizeof err) < 0)
				cannot(cd[i], err);
			break;
		}
	}
	if (i == ncd)
		return -1;
	bindcds(cd, ncd);
	return i;
}

/*
 * startin: the binds of the install the port starts in, the current
 * directory's, else prog's, the program's directory (NULL for none), the
 * ncd CDs of cd in place of its CD where given, its saves in saved, the
 * user's Saved Games (NULL for none), among them, and the install's
 * name, said on standard error. With none found, the first of the ncd
 * CDs that holds the CD's game directory plays whole (wholecd), else
 * with ncd 0 a CD-ROM drive's CD, else the current directory is bound
 * as -g . binds it, and as the CD the ncd CDs, or with ncd 0 its parent
 * as -c .. binds it, and the name is NULL.
 */
char*
startin(char *pref, const char *prog, char **cd, int ncd, const char *saved)
{
	char root[Npath], path[Npath], game[Npath], err[256];
	char *name, *g;
	int i;

	setpref(pref);
	snprintf(root, sizeof root, ".");
	name = recognize(root, cd, ncd, saved);
	if (name == NULL && prog != NULL) {
		snprintf(root, sizeof root, "%s", prog);
		name = recognize(root, cd, ncd, saved);
	}
	if (name != NULL) {
		fprintf(stderr, "lba2: %s in %s\n", name, root);
		return name;
	}
	if (ncd > 0 && (i = wholecd(cd, ncd)) >= 0) {
		fprintf(stderr, "lba2: the CD in %s\n", cd[i]);
		return "the CD";
	}
	if (ncd == 0 && cddrive(path, sizeof path) == 0 && (g = cdgame(path, game, sizeof game)) != NULL) {
		cdconfig(g);
		if (bindpath(0, "", game, err, sizeof err) < 0 || bindpath(1, "", path, err, sizeof err) < 0)
			cannot(path, err);
		fprintf(stderr, "lba2: the CD in %s\n", path);
		return "the CD";
	}
	if (bindpath(0, "", ".", err, sizeof err) < 0 || (ncd == 0 && bindpath(1, "", "./..", err, sizeof err) < 0))
		cannot(".", err);
	bindcds(cd, ncd);
	return NULL;
}
