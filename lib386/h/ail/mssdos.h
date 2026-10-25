/*
 * mssdos.h: what MSS 3.6B asked of DOS, of its C library and of the
 * PC, which the port gives it. Read after mss.h.
 *
 * The files, by DOS's handles, small numbers as int 21h gave them, -1
 * on failure. A read gives the bytes it read, fewer than asked at the
 * file's end.
 */

S32	mssopen(char *name, S32 mode);	/* 3Dh: mode 0 to read, 1 to write */
S32	msscreate(char *name);	/* 3Ch: empty, to write */
S32	mssappend(char *name);	/* 3D01h, at its end, or 3Ch for a new one */
U32	mssread(S32 h, void *buf, U32 n);	/* 3Fh: the bytes read */
U32	msswrite(S32 h, void *buf, U32 n);	/* 40h: the bytes written */
S32	mssseek(S32 h, S32 offset, S32 whence);	/* 42h: whence 0 the start, 1 here, 2 the end: the place reached */
void	mssclose(S32 h);	/* 3Eh */

/* The environment and the clock, as Watcom's library read them. */

char	*mssenv(char *name);	/* getenv's: the string of name, or NULL */
char	*msstime(void);	/* asctime of localtime's time: "Sun Jan 01 00:00:00 1997\n" */

/*
 * The PC's timer: channel 0 of the PIT counts down at 1193182 Hz from
 * the divisor MSS sets, and at 0 interrupts on IRQ 0. Once MSS takes
 * IRQ 0 (mssirq0(1)), the port calls msstick at each period, one at a
 * time, from the thread that runs MSS, except while mssdisable holds
 * the interrupts: msstick runs MSS's timers that fall due, the digital
 * driver's service among them. For periods that went by meanwhile the
 * port calls msstick once each.
 */

void	msspit(U32 divisor);	/* channel 0's divisor, 0 for 65536 */
U32	msspitcount(void);	/* its count now, from the divisor down to 1 */
void	mssirq0(S32 held);	/* IRQ 0 MSS's (1), or the BIOS's again (0) */
U32	mssdisable(void);	/* the interrupts held: the flags before */
void	mssrestore(U32 flags);	/* the interrupts as flags had them */

void	msstick(void);
