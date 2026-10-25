#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../sys/dat.h"
#include "../sys/fns.h"

/*
 * cfgtest: lba2.cfg as lib386/system/deffile.c reads and writes it,
 * through the port's files, the preferences read first.
 *
 *	cfgtest prefdir gamedir
 *
 * First, the port's keys as readplatform and readdisplaynum read them,
 * and the game's own, GamePad and the Classic's other features, as
 * gamekey reads them for sources/perso.c, from sys/lba2.cfg, shipped
 * beside the program and held as its text, each named there, and from
 * the CD's LBA2.CFG in gamedir, which leaves them out: the same values,
 * the code's defaults being the shipped file's. Then files of its own,
 * written in prefdir: a key's value read whatever its case and the
 * blanks around it, = for :, the first of two lines of a key, a missing
 * or empty key's default, numbers as Watcom's atoi reads them and in
 * hexadecimal when ended by H, and a value written over a key's first
 * line, the lines around it kept but the file's last line end, or added
 * after its last line.
 */

/* deffile.c's, which the old code reaches through lib386/h/system/deffile.h */
int32_t	DefFileBufferInit(char*, void*, int32_t);
char*	DefFileBufferReadString(char*);
int32_t	DefFileBufferReadValueDefault(char*, int32_t);
int32_t	DefFileBufferWriteString(char*, char*);

/* sys/sys.c's, which sys/compat.h declares for the old files */
void	readplatform(void);

int32_t	DisableAltF4, DisableWindowsKeys;	/* sys/syskeys.c's */
int32_t	FlagIntegerScaling, WideScreen;	/* sys/video.c's */
int32_t	FullScreen;	/* initmode.c's */
static int32_t	smooth, sync, wide, full;	/* as readplatform gave them */
static char	*pref;
static int	fails;

/* The calls readplatform makes beside its reads, here the values kept. */
int32_t
SetSmoothScaling(int32_t flag)
{
	smooth = flag;
	return flag;
}

int32_t
SetDisplaySync(int32_t flag)
{
	sync = flag;
	return flag;
}

int32_t
SetWideScreen(int32_t flag)
{
	wide = flag;
	return flag;
}

int32_t
SetFullScreen(int32_t flag)
{
	full = flag;
	return flag;
}

void
idle(void)
{
}

/* fatal is sys/fns.h's, as sys/sdl.c has it. */
void
fatal(char *fmt, ...)
{
	va_list arg;

	va_start(arg, fmt);
	fprintf(stderr, "cfgtest: ");
	vfprintf(stderr, fmt, arg);
	fprintf(stderr, "\n");
	va_end(arg);
	exit(2);
}

/* name in the preferences written with text. */
static void
put(char *name, char *text)
{
	char path[1024];
	FILE *f;

	if (snprintf(path, sizeof path, "%s/%s", pref, name) >= (int)sizeof path)
		fatal("%s/%s: too long", pref, name);
	f = fopen(path, "wb");
	if (f == NULL || fputs(text, f) == EOF || fclose(f) != 0)
		fatal("cannot write %s", path);
}

/* name in the preferences, whole: NULL where missing. */
static char*
get(char *name)
{
	static char buf[4096];
	char path[1024];
	FILE *f;
	size_t n;

	snprintf(path, sizeof path, "%s/%s", pref, name);
	f = fopen(path, "rb");
	if (f == NULL)
		return NULL;
	n = fread(buf, 1, sizeof buf - 1, f);
	fclose(f);
	buf[n] = '\0';
	return buf;
}

/* The game's file name opened as deffile.c's buffer. */
static void
use(char *name)
{
	if (!DefFileBufferInit(name, NULL, 0))
		fatal("%s: deffile.c opens none", name);
}

/* key's string in the buffer: want, NULL for none. */
static void
str(char *key, char *want)
{
	char *s;

	s = DefFileBufferReadString(key);
	if ((s == NULL) != (want == NULL) || (s != NULL && strcmp(s, want) != 0)) {
		fprintf(stderr, "cfgtest: %s: \"%s\" where \"%s\" was due\n", key, s != NULL ? s : "(none)",
			want != NULL ? want : "(none)");
		fails++;
	}
}

/* key's value in the buffer, dflt where missing: want. */
static void
val(char *key, int32_t dflt, int32_t want)
{
	int32_t v;

	v = DefFileBufferReadValueDefault(key, dflt);
	if (v != want) {
		fprintf(stderr, "cfgtest: %s: %ld where %ld was due\n", key, (long)v, (long)want);
		fails++;
	}
}

/* name in the preferences: want. */
static void
text(char *name, char *want)
{
	char *s;

	s = get(name);
	if (s == NULL || strcmp(s, want) != 0) {
		fprintf(stderr, "cfgtest: %s holds \"%s\" where \"%s\" was due\n", name, s != NULL ? s : "(none)", want);
		fails++;
	}
}

/* The port's keys, in readplatform's order, then readdisplaynum's */
static char *names[] = {
	"DisableAltF4", "DisableWindowsKeys", "SmoothScaling", "IntegerScaling",
	"DisplaySync", "WideScreen", "FullScreen", "DesiredDisplayNum",
};

/* readplatform's values for the game's file name into v, in names' order */
static void
platform(char *name, int32_t *v)
{
	use(name);
	readplatform();
	v[0] = DisableAltF4;
	v[1] = DisableWindowsKeys;
	v[2] = smooth;
	v[3] = FlagIntegerScaling;
	v[4] = sync;
	v[5] = wide;
	v[6] = full;
}

/* key named in sys/lba2.cfg, the buffer's, and its value a where the CD's LBA2.CFG leaves it out the same as b, sys/lba2.cfg's */
static void
shipped(char *key, int32_t a, int32_t b)
{
	if (DefFileBufferReadString(key) == NULL) {
		fprintf(stderr, "cfgtest: sys/lba2.cfg leaves %s out\n", key);
		fails++;
	}
	if (a != b) {
		fprintf(stderr, "cfgtest: %s left out: %ld where sys/lba2.cfg gives %ld\n", key, (long)a, (long)b);
		fails++;
	}
}

/*
 * The port's keys of sys/lba2.cfg, the program's text of it (lba2cfg),
 * and of the CD's LBA2.CFG, which leaves them out, DesiredDisplayNum as
 * readdisplaynum reads LBA2.CFG, then the game's own keys (gamekeys) as
 * the game reads them: each named in sys/lba2.cfg, and the same in
 * both.
 */
static void
defaults(void)
{
	char err[256];
	int32_t a[nelem(names)], b[nelem(names)], v;
	char *key;
	int i;

	platform("LBA2.CFG", a);
	a[7] = readdisplaynum();
	if (bindtext(0, "SHIPPED.CFG", (char*)lba2cfg, err, sizeof err) < 0)
		fatal("SHIPPED.CFG: %s", err);
	platform("SHIPPED.CFG", b);
	b[7] = DefFileBufferReadValueDefault("DesiredDisplayNum", -1);
	for (i = 0; i < (int)nelem(names); i++)
		shipped(names[i], a[i], b[i]);
	for (i = 0; (key = gamekeyname(i)) != NULL; i++) {
		use("LBA2.CFG");
		v = gamekey(key);
		use("SHIPPED.CFG");
		shipped(key, v, gamekey(key));
	}
}

int
main(int argc, char **argv)
{
	if (argc != 3) {
		fprintf(stderr, "usage: cfgtest prefdir gamedir\n");
		return 2;
	}
	pref = argv[1];
	meminit();
	setdirs(argv[1], &argv[2], 1, &argv[2], 1);
	defaults();

	put("T.CFG",
		"; a comment\r\n"
		"Alpha: one\r\n"
		"  beta:two words  \r\n"
		"Gamma = three\r\n"
		"Empty:\r\n"
		"Dec: 22000\r\n"
		"Neg: -5\r\n"
		"Big: 4294967295\r\n"
		"Huge: 18446744073709551617\r\n"
		"Hex: 7fh\r\n"
		"Twice: 1\r\n"
		"twice: 2\r\n");
	use("T.CFG");
	str("Alpha", "one");
	str("ALPHA", "one");
	str("beta", "two words");
	str("Gamma", "three");
	str("Empty", "");
	str("Missing", NULL);
	str("Twice", "1");	/* the first line of the key */
	val("Dec", 0, 22000);
	val("Neg", 0, -5);
	val("Big", 0, -1);	/* past 32 bits, modulo 2^32 as Watcom's atoi */
	val("Huge", 0, 1);	/* past 64 bits too */
	val("Hex", 0, 127);	/* ended by H, hexadecimal */
	val("Twice", 0, 1);
	val("Missing", 7, 7);
	val("Empty", 7, 7);	/* empty: the default */
	/* the file's last line end lost, as the buffer ends at its last word */
	DefFileBufferWriteString("Dec", "11025");
	text("T.CFG",
		"; a comment\r\n"
		"Alpha: one\r\n"
		"  beta:two words  \r\n"
		"Gamma = three\r\n"
		"Empty:\r\n"
		"Dec: 11025\r\n"
		"Neg: -5\r\n"
		"Big: 4294967295\r\n"
		"Huge: 18446744073709551617\r\n"
		"Hex: 7fh\r\n"
		"Twice: 1\r\n"
		"twice: 2");
	use("T.CFG");
	val("Dec", 0, 11025);
	DefFileBufferWriteString("New", "7");
	text("T.CFG",
		"; a comment\r\n"
		"Alpha: one\r\n"
		"  beta:two words  \r\n"
		"Gamma = three\r\n"
		"Empty:\r\n"
		"Dec: 11025\r\n"
		"Neg: -5\r\n"
		"Big: 4294967295\r\n"
		"Huge: 18446744073709551617\r\n"
		"Hex: 7fh\r\n"
		"Twice: 1\r\n"
		"twice: 2\r\n"
		"New: 7\r\n");
	use("T.CFG");
	val("New", 0, 7);
	DefFileBufferWriteString("twice", "3");	/* the key's first line */
	use("T.CFG");
	val("Twice", 0, 3);
	str("twice", "3");

	if (fails != 0)
		return 1;
	printf("cfgtest: ok\n");
	return 0;
}
