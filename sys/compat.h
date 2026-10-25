/*
 * What the 1997 code had from Watcom's headers and keywords, given
 * otherwise for the port. The Makefile includes this first in each old
 * file (-include), so it stands alone and includes the headers it
 * needs: the C library's that declare the names renamed below, first, so
 * that the names rename only the old files' calls (mingw declares
 * _splitpath as imported from its DLL), then dos.h.
 */

/*
 * The port takes the fixes of the old code's faults, which a build of
 * the CD's program takes with FIXES=1. A pass that reads this file as
 * the DOS build sees the code, DOS defined, takes them from its flags.
 */
#ifndef	DOS
#define	FIXES
#endif
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <stdarg.h>
#include <ctype.h>
#include <limits.h>
#include <math.h>
#include <time.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#ifdef _WIN32
#include <io.h>
#include <direct.h>
#include <sys/utime.h>
#else
#include <unistd.h>
#include <utime.h>
#define O_BINARY	0
#endif

/*
 * _WIN32 names the Windows 95 build in the 1997 code. mingw defines it
 * for every program and its headers need it: they are read above, and
 * the old files are read without it, as on every other system.
 */
#undef _WIN32

/* Watcom's keywords, for calls the port makes as C makes them */
#define __far
#define far
#define __interrupt
#define pascal

/* stdlib.h: sizes of path parts, as mingw's own, and a DOS file name's */
#define _MAX_PATH	260
#define _MAX_DRIVE	3
#define _MAX_DIR	256
#define _MAX_FNAME	256
#define _MAX_EXT	256
#define _MAX_NAME	13

#define __max(a,b)	(((a) > (b)) ? (a) : (b))
#define __min(a,b)	(((a) < (b)) ? (a) : (b))

/*
 * Functions of Watcom's library, under names of ours: the C libraries
 * lack them, give their names other meanings (POSIX's mkdir takes a
 * mode), or compute them otherwise (rand's numbers, the order qsort
 * leaves equal elements in: sys/watcom.c).
 */
#define rand		watcomrand
#define srand		watcomsrand
#define qsort		watcomqsort
#define stricmp		watcomstricmp
#define strcmpi		watcomstricmp
#define strnicmp	watcomstrnicmp
#define memicmp		watcommemicmp
#define strupr		watcomstrupr
#define itoa		watcomitoa
#define _splitpath	watcomsplitpath
#define _makepath	watcommakepath
#define _vbprintf	watcomvbprintf
#define _expand		watcomexpand
#define getcwd		watcomgetcwd
#define chdir		watcomchdir
#define mkdir		watcommkdir

int	watcomrand(void);
void	watcomsrand(unsigned);
void	watcomqsort(void*, size_t, size_t, int (*)(const void*, const void*));
int	watcomstricmp(const char*, const char*);
int	watcomstrnicmp(const char*, const char*, size_t);
int	watcommemicmp(const void*, const void*, size_t);
char*	watcomstrupr(char*);
char*	watcomitoa(int, char*, int);
void	watcomsplitpath(const char*, char*, char*, char*, char*);
void	watcommakepath(char*, const char*, const char*, const char*, const char*);
int	watcomvbprintf(char*, size_t, const char*, va_list);
void*	watcomexpand(void*, size_t);
char*	watcomgetcwd(char*, int);
int	watcomchdir(const char*);
int	watcommkdir(const char*);

#include "dos.h"

/*
 * The old files' structures, laid out as Watcom laid out the DOS
 * game's (/zp2): LIB386's, which Watcom packed to 1 or 8, come out the
 * same. The C library's headers, read above, keep the system's.
 */
#pragma pack(2)
