#include <fcntl.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#ifdef _WIN32
#include <io.h>
#else
#include <unistd.h>
#endif
#include <ail/mss.h>
#include <ail/mssdos.h>
#include "dat.h"
#include "fns.h"

/*
 * What MSS 3.6B asked of DOS and of the PC (lib386/h/ail/mssdos.h): the
 * files by DOS's handles on the port's (sys/files.c through
 * sys/compat.h's names), the environment, the time, and IRQ 0 with the
 * interrupt flag on the port's clock (sys/timer.c). MSS reads its
 * driver from DIG.INI and the .DIG it names: every .DIG is the port's
 * driver (sys/dig.c), and where C:\LBA2 holds no DIG.INI, or one that
 * names no driver or device, which MSS refuses (the US CD's, as no
 * SETSOUND.EXE wrote it), the port's names it, as SETSOUND.EXE wrote one
 * at the install.
 */

enum
{
	Nvirtual = 4,
	Virtual = 0x4000,	/* the first handle of a file the port holds */
};

typedef struct Vfile Vfile;

/* a file the port holds in memory */
struct Vfile
{
	const uint8_t	*data;
	uint32_t	size;
	uint32_t	pos;
	int	open;
};

static const char	digini[] =
	";\r\n"
	";Miles Sound System V3.6B of 8-Mar-97\r\n"
	";\r\n"
	"\r\n"
	"DEVICE      SDL3\r\n"
	"DRIVER      SDL3.DIG\r\n";

static Vfile	vfiles[Nvirtual];
static int	irq0;	/* IRQ 0 MSS's */
static int	held;	/* the interrupts held */
static int	ticking;	/* msstick in progress */
static uint32_t	pending;	/* the ticks held back */

/* Whether name's last part is DIG.INI or ends in .DIG, whatever its case. */
static int
isnamed(const char *name, const char *want)
{
	const char *p;
	size_t n, w;

	p = strrchr(name, '\\');
	if (p == NULL)
		p = strrchr(name, ':');
	p = p != NULL ? p+1 : name;
	n = strlen(p);
	w = strlen(want);
	if (want[0] == '.')
		return n > w && watcomstricmp(p + n - w, want) == 0;
	return watcomstricmp(p, want) == 0;
}

/*
 * Whether the DIG.INI open as fd names a driver and a device, each a line
 * of its key and a value after blanks, as MSS's readini reads them, fd
 * left back at its start.
 */
static int
namesdriver(int fd)
{
	char buf[4096], *line, *next, *key, *end, *p;
	int n, driver, device;

	n = read(fd, buf, sizeof buf - 1);
	lseek(fd, 0, SEEK_SET);
	if (n <= 0)
		return 0;
	buf[n] = '\0';
	driver = device = 0;
	for (line = buf; *line != '\0'; line = next) {
		for (next = line; *next != '\0' && *next != '\r' && *next != '\n'; next++)
			;
		if (*next != '\0')
			*next++ = '\0';
		for (key = line; *key == ' '; key++)
			;
		for (end = key; *end != '\0' && *end != ' '; end++)
			;
		for (p = end; *p == ' '; p++)
			;
		if (*p == '\0' || *key == ';')
			continue;
		*end = '\0';
		if (watcomstricmp(key, "DRIVER") == 0)
			driver = 1;
		else if (watcomstricmp(key, "DEVICE") == 0)
			device = 1;
	}
	return driver && device;
}

/* A handle of the port's to n bytes at data, -1 when all are open. */
static S32
vopen(const void *data, uint32_t n)
{
	int i;

	for (i = 0; i < Nvirtual; i++)
		if (!vfiles[i].open) {
			vfiles[i].data = data;
			vfiles[i].size = n;
			vfiles[i].pos = 0;
			vfiles[i].open = 1;
			return Virtual + i;
		}
	return -1;
}

/* The file of the port's handle h, or NULL. */
static Vfile*
vfile(S32 h)
{
	if (h < Virtual || h >= Virtual + Nvirtual || !vfiles[h - Virtual].open)
		return NULL;
	return &vfiles[h - Virtual];
}

S32
mssopen(char *name, S32 mode)
{
	const void *image;
	uint32_t n;
	int fd;

	if (mode == 0 && isnamed(name, ".DIG")) {
		image = digimage(&n);
		return vopen(image, n);
	}
	fd = open(name, mode == 0 ? O_RDONLY : O_WRONLY);
	if (mode == 0 && isnamed(name, "DIG.INI") && (fd < 0 || !namesdriver(fd))) {
		if (fd >= 0)
			close(fd);
		return vopen(digini, sizeof digini - 1);
	}
	return fd;
}

S32
msscreate(char *name)
{
	return open(name, O_WRONLY|O_CREAT|O_TRUNC, 0666);
}

S32
mssappend(char *name)
{
	return open(name, O_WRONLY|O_CREAT|O_APPEND, 0666);
}

U32
mssread(S32 h, void *buf, U32 n)
{
	Vfile *v;
	int r;

	if ((v = vfile(h)) != NULL) {
		if (n > v->size - v->pos)
			n = v->size - v->pos;
		memcpy(buf, v->data + v->pos, n);
		v->pos += n;
		return n;
	}
	r = read(h, buf, n);
	return r < 0 ? 0 : (U32)r;
}

U32
msswrite(S32 h, void *buf, U32 n)
{
	int r;

	if (vfile(h) != NULL)
		return 0;
	r = write(h, buf, n);
	return r < 0 ? 0 : (U32)r;
}

S32
mssseek(S32 h, S32 offset, S32 whence)
{
	Vfile *v;
	int64_t at;

	if ((v = vfile(h)) != NULL) {
		switch (whence) {
		case 0:
			at = offset;
			break;
		case 1:
			at = (int64_t)v->pos + offset;
			break;
		default:
			at = (int64_t)v->size + offset;
			break;
		}
		if (at < 0)
			return -1;
		v->pos = at > v->size ? v->size : (uint32_t)at;
		return (S32)v->pos;
	}
	return (S32)lseek(h, offset, whence == 0 ? SEEK_SET : whence == 1 ? SEEK_CUR : SEEK_END);
}

void
mssclose(S32 h)
{
	Vfile *v;

	if ((v = vfile(h)) != NULL) {
		v->open = 0;
		return;
	}
	close(h);
}

char*
mssenv(char *name)
{
	return getenv(name);
}

char*
msstime(void)
{
	time_t t;

	t = time(NULL);
	return asctime(localtime(&t));
}

void
msspit(U32 divisor)
{
	setpit(divisor);
}

U32
msspitcount(void)
{
	return pitcount();
}

void
mssirq0(S32 h)
{
	irq0 = h != 0;
}

U32
mssdisable(void)
{
	U32 was;

	was = held ? 0 : 1;
	held = 1;
	return was;
}

/* MSS's ticks held back, each in turn. */
static void
tickpending(void)
{
	while (pending > 0 && !held && !ticking) {
		pending--;
		ticking = 1;
		msstick();
		ticking = 0;
	}
}

void
mssrestore(U32 flags)
{
	held = flags == 0;
	tickpending();
}

/* An interrupt of the PIT: MSS's service unless IRQ 0 is the BIOS's, held back while the interrupts are held. */
void
pitirq(void)
{
	if (!irq0)
		return;
	pending++;
	tickpending();
}
