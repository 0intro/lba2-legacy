#include <ctype.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

/*
 * The functions of Watcom's library that the 1997 code calls and the C
 * libraries lack or give other meanings, under the names sys/compat.h
 * gives them, as Watcom 10.6's documentation describes them. rand, srand
 * and qsort are sys/watcom.c's, getcwd, chdir and mkdir sys/files.c's.
 */

/*
 * watcomatoi is Watcom's atoi: after blanks and a sign, the digits'
 * value modulo 2^32, as its int sums them.
 */
int
watcomatoi(const char *s)
{
	unsigned u;
	int neg;

	while (isspace((unsigned char)*s))
		s++;
	neg = *s == '-';
	if (*s == '+' || *s == '-')
		s++;
	u = 0;
	while (isdigit((unsigned char)*s))
		u = u*10 + (unsigned)(*s++ - '0');
	if (neg)
		u = -u;
	return (int)u;
}

int
watcomstrnicmp(const char *a, const char *b, size_t n)
{
	int ca, cb;

	for (; n > 0; n--, a++, b++) {
		ca = tolower(*(const unsigned char*)a);
		cb = tolower(*(const unsigned char*)b);
		if (ca != cb || ca == 0)
			return ca - cb;
	}
	return 0;
}

int
watcomstricmp(const char *a, const char *b)
{
	return watcomstrnicmp(a, b, (size_t)-1);
}

/* watcommemicmp is Watcom's memicmp: n bytes compared, letters of either case alike. */
int
watcommemicmp(const void *a, const void *b, size_t n)
{
	const unsigned char *p, *q;
	int ca, cb;

	for (p = a, q = b; n > 0; n--, p++, q++) {
		ca = tolower(*p);
		cb = tolower(*q);
		if (ca != cb)
			return ca - cb;
	}
	return 0;
}

char*
watcomstrupr(char *s)
{
	char *p;

	for (p = s; *p != '\0'; p++)
		*p = (char)toupper(*(unsigned char*)p);
	return s;
}

/* watcomitoa is Watcom's itoa: a minus sign in base 10 only. */
char*
watcomitoa(int v, char *s, int radix)
{
	char buf[34], *p, *q;
	unsigned u;

	q = s;
	u = (unsigned)v;
	if (radix == 10 && v < 0) {
		*q++ = '-';
		u = 0 - u;
	}
	p = buf;
	do {
		*p++ = "0123456789abcdefghijklmnopqrstuvwxyz"[u % radix];
		u /= radix;
	} while (u != 0);
	while (p > buf)
		*q++ = *--p;
	*q = '\0';
	return s;
}

/* the bytes from a to b into dst, a string of at most max bytes, if dst is there */
static void
part(char *dst, size_t max, const char *a, const char *b)
{
	size_t n;

	if (dst == NULL)
		return;
	n = b - a;
	if (n > max - 1)
		n = max - 1;
	memmove(dst, a, n);
	dst[n] = '\0';
}

/*
 * watcomsplitpath is Watcom's _splitpath: the drive with its colon, the
 * directory to its last separator, \ or /, the name, the extension with
 * its dot. Parts longer than their buffers are cut.
 */
void
watcomsplitpath(const char *path, char *drive, char *dir, char *name, char *ext)
{
	const char *d, *n, *e, *p;

	d = path;
	if (path[0] != '\0' && path[1] == ':')
		d = path + 2;
	part(drive, 3, path, d);
	n = d;
	for (p = d; *p != '\0'; p++)
		if (*p == '/' || *p == '\\')
			n = p + 1;
	part(dir, 256, d, n);
	e = strrchr(n, '.');
	if (e == NULL)
		e = n + strlen(n);
	part(name, 256, n, e);
	part(ext, 256, e, e + strlen(e));
}

/*
 * watcommakepath is Watcom's _makepath: the drive's letter and a colon,
 * the directory and a \ if it ends without one, the name, and the
 * extension after a dot, each part left out where it is NULL or empty.
 */
void
watcommakepath(char *path, const char *drive, const char *dir, const char *name, const char *ext)
{
	char *p;
	size_t n;

	p = path;
	if (drive != NULL && drive[0] != '\0') {
		*p++ = drive[0];
		*p++ = ':';
	}
	if (dir != NULL && dir[0] != '\0') {
		n = strlen(dir);
		memmove(p, dir, n);
		p += n;
		if (dir[n-1] != '\\' && dir[n-1] != '/')
			*p++ = '\\';
	}
	if (name != NULL) {
		n = strlen(name);
		memmove(p, name, n);
		p += n;
	}
	if (ext != NULL && ext[0] != '\0') {
		if (ext[0] != '.')
			*p++ = '.';
		n = strlen(ext);
		memmove(p, ext, n);
		p += n;
	}
	*p = '\0';
}

/* watcomvbprintf is Watcom's _vbprintf: at most n-1 characters and a NUL, their count returned. */
int
watcomvbprintf(char *buf, size_t n, const char *fmt, va_list arg)
{
	int r;

	if (n == 0)
		return 0;
	r = vsnprintf(buf, n, fmt, arg);
	if (r < 0)
		r = 0;
	if ((size_t)r >= n)
		r = (int)(n - 1);
	return r;
}
