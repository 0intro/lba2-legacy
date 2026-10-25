/*
 * What Watcom's dos.h gave the 1997 code: the search for files, the
 * drive, and the critical error handler's installation, as the DOS
 * build declared them, but a file's name, as long as the Windows
 * build's run-time gave it, for the saves' long names
 * (sys/files.c's _dos_findfirst). Included by compat.h and by the port
 * files that implement these.
 */
#define _A_NORMAL	0x00
#define _A_RDONLY	0x01
#define _A_HIDDEN	0x02
#define _A_SYSTEM	0x04
#define _A_VOLID	0x08
#define _A_SUBDIR	0x10
#define _A_ARCH		0x20

#define _HARDERR_IGNORE	0
#define _HARDERR_RETRY	1
#define _HARDERR_ABORT	2
#define _HARDERR_FAIL	3

struct find_t
{
	char		reserved[21];
	char		attrib;
	unsigned short	wr_time;
	unsigned short	wr_date;
	uint32_t	size;
	char		name[256];	/* 8.3, or in SAVE a long name (sys/files.c) */
};

unsigned	_dos_findfirst(const char*, unsigned, struct find_t*);
unsigned	_dos_findnext(struct find_t*);
void		_dos_getdrive(unsigned*);
void		_dos_setdrive(unsigned, unsigned*);
void		_harderr(int (*)(unsigned, unsigned, unsigned*));
