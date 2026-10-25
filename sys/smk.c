#include <fcntl.h>
#include <stdint.h>
#include <stdio.h>
#ifdef _WIN32
#include <io.h>
#else
#include <unistd.h>
#endif
#include <smacker/rad.h>
#include <smacker/smk.h>
#include "dat.h"
#include "fns.h"

/*
 * Smacker 3.0h's routines on DOS that stay in assembly
 * (lib386/smacker/sdk/smkasm.asm, smk.h): its files by DOS's handles on
 * the port's (sys/files.c through sys/compat.h's names), and its
 * timer, which on DOS read VMM's milliseconds or the BIOS's ticks and
 * here reads the port's clock. Once SmackSoundUseMSS has run, the timer
 * is MSS's (smkmss.c).
 */

/* the port's clock in milliseconds, as VMM's VxD gave them */
static U32
portms(void)
{
	return (U32)(clocknow() / 1000000);
}

/* L8bee0 is smkasm.asm L8bee0: the timer started where none runs, the sound's end a return */
void
L8bee0(void)
{
	if (Ld08f4 != 0)
		return;
	L11fc30 = L8bf90;
	Ld08f0 = portms;
	Ld08f4 = 1;
}

/* L8c000 is smkasm.asm L8c000: DOS's 3dh, the file opened to read (mode 0) or write, -1 on error */
S32
L8c000(const char *name, U32 mode)
{
	int fd;

	fd = open(name, (mode & 3) == 0 ? O_RDONLY : (mode & 3) == 1 ? O_WRONLY : O_RDWR);
	return fd < 0 ? -1 : fd;
}

/*
 * L8c059 is smkasm.asm L8c059: DOS's 3fh, n bytes read in parts of 61440
 * where n passes 65535, to the first short part or error, the bytes read
 * in *got and returned.
 */
U32
L8c059(S32 h, void *buf, U32 n, U32 *got)
{
	U8 *p;
	U32 part;
	int r;

	p = buf;
	for (;;) {
		part = n > 0xffff ? 0xf000 : n;
		r = read(h, p, part);
		if (r <= 0)
			break;
		p += r;
		if ((U32)r < part)
			break;
		n -= (U32)r;
		if (n == 0)
			break;
	}
	*got = (U32)(p - (U8*)buf);
	return *got;
}

/* L8c0f1 is smkasm.asm L8c0f1: DOS's 4200h, h's place set to pos from the start, the place after */
U32
L8c0f1(S32 h, U32 pos)
{
	return (U32)lseek(h, (long)pos, SEEK_SET);
}

/* L8c115 is smkasm.asm L8c115: DOS's 4201h, h's place moved by off, the place after */
U32
L8c115(S32 h, U32 off)
{
	return (U32)lseek(h, (long)(S32)off, SEEK_CUR);
}

/* L8c121 is smkasm.asm L8c121: DOS's 3eh, h closed */
void
L8c121(S32 h)
{
	close(h);
}
