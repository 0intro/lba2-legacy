#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <ail/mss.h>
#include <ail/mssdig.h>
#include <ail/mssdos.h>
#include <ail/mssint.h>

enum
{
	Ndrivers = 16,
	Indent = 14,	/* the room before a result past the trace's depth */
};

/* mssapi.asm's _DATA at Lcf9a4, its int386 hook DPMI's alone */
AILGETENVCB	mssgetenv;
AILSPRINTFCB	msssprintf;
S32	mssstarted;
static S32	apilocked;	/* the trace's data locked */
static const char	resultindent[31] =	/* the room before a result, as long as the depth and 14 */
	"               \xfa\xfa\xfa\xfa\xfa\xfa\xfa\xfa\xfa\xfa\xfa\xfa\xfa";
char	AIL_driverdir[256];
static S32	servebusy;	/* a driver's DRV_SERVE in progress */
static S32	apidatalocked;	/* the drivers' and preferences' data locked */

/* mssapi.asm's _BSS at L11f920 */
S32	traceindent;
S32	tracing;
S32	tracesys;
U32	tracestart;
S32	tracefile;
Aildriver	*AIL_drivers[Ndrivers];
char	AIL_error[256];
S32	AIL_preference[20];
IO_PARMS	digio;
static U32	serveflags;	/* the interrupts' flags DRV_SERVE held */
IO_PARMS	envio;

/* mssapi.asm Lc1c08: the trace's depth in dots after the time */
static const char	tracedots[20] = "\xfa\xfa\xfa\xfa\xfa\xfa\xfa\xfa\xfa\xfa\xfa\xfa\xfa\xfa\xfa\xfa";

/* traceputs is mssapi.asm L79e30: s into the trace */
void
traceputs(char *s)
{
	msswrite(tracefile, s, strlen(s));
}

/*
 * traceprefix is mssapi.asm L79a60: a line of the trace begun with the
 * time since its start, or its room in spaces under a call, then a dot
 * for each call the call is under. FIXED: under more than 20 calls, the
 * assembly writes on past its dots into the string after them: the C
 * writes its 20 bytes.
 */
S32
traceprefix(void)
{
	char buf[Tracebuf];
	uintptr_t a[4];
	U32 ms, n;

	ms = timerms() - tracestart;
	if (traceindent == 1) {
		a[0] = (U16)(ms / 3600000);
		a[1] = (U16)(ms / 60000 % 60);
		a[2] = (U16)(ms / 1000 % 60);
		a[3] = (U16)(ms % 1000);
		msssprintf(buf, "[%.02u:%.02u:%.02u.%.03u] ", 4, a);
		traceputs(buf);
	} else
		msswrite(tracefile, "               ", 15);
	if ((U32)traceindent > 1) {
		n = traceindent - 1;
		if (n > sizeof tracedots)
			n = sizeof tracedots;
		msswrite(tracefile, (void*)tracedots, n);
	}
	return 1;
}

/* whether the call at the depth traceindent is traced */
static int
traced(void)
{
	return tracing && (traceindent == 1 || tracesys) && !AIL_background();
}

/*
 * tracein is the AIL_ functions' trace of their call: the time and the
 * depth, then fmt by its n values, as each does it in mssapi.asm.
 */
static void
tracein(char *fmt, int n, ...)
{
	char buf[Tracebuf];
	uintptr_t a[5];
	va_list arg;
	int k;

	if (!traced() || !traceprefix())
		return;
	if (n == 0) {
		traceputs(fmt);
		return;
	}
	va_start(arg, n);
	for (k = 0; k < n; k++)
		a[k] = va_arg(arg, uintptr_t);
	va_end(arg);
	msssprintf(buf, fmt, n, a);
	traceputs(buf);
}

/*
 * The room before a result of the trace. FIXED: under more than 17
 * calls, the assembly writes on past it into the data after it: the C
 * writes its 31 bytes.
 */
static void
traceroom(void)
{
	U32 n;

	n = traceindent + Indent;
	if (n > sizeof resultindent)
		n = sizeof resultindent;
	msswrite(tracefile, (void*)resultindent, n);
}

/* traceresult is mssapi.asm L79de0: a call's result in decimal */
static void
traceresult(S32 v)
{
	char buf[Tracebuf];
	uintptr_t a[1];

	traceroom();
	a[0] = (U32)v;
	msssprintf(buf, "Result = %d\r\n", 1, a);
	traceputs(buf);
}

/* traceresulthex is mssapi.asm L79d90: a call's result in hexadecimal */
static void
traceresulthex(U32 v)
{
	char buf[Tracebuf];
	uintptr_t a[1];

	traceroom();
	a[0] = v;
	msssprintf(buf, "Result = 0x%X\r\n", 1, a);
	traceputs(buf);
}

/* traceptr is a pointer of a trace, in the 32 bits of the assembly's */
static uintptr_t
traceptr(void *p)
{
	return (U32)(uintptr_t)p;
}

/* apilock is mssapi.asm L79e60: the trace's data locked, on DOS its code too */
void
apilock(void)
{
	if (apilocked)
		return;
	AIL_vmm_lock(&traceindent, 4);
	AIL_vmm_lock(&tracing, 4);
	AIL_vmm_lock(&tracesys, 4);
	AIL_vmm_lock(&tracefile, 4);
	AIL_vmm_lock(&mssstarted, 4);
	AIL_vmm_lock(&tracestart, 4);
	apilocked = 1;
}

/* apiunlock is mssapi.asm L70450, dead code in MSS: the trace's code unlocked, on DOS */
void
apiunlock(void)
{
	if (apilocked)
		apilocked = 0;
}

/* apidatalock is mssapi.asm L7abe0: the drivers' and preferences' data locked, on DOS their code too */
static void
apidatalock(void)
{
	if (apidatalocked)
		return;
	AIL_vmm_lock(AIL_drivers, sizeof AIL_drivers);
	AIL_vmm_lock(AIL_preference, sizeof AIL_preference);
	AIL_vmm_lock(AIL_error, sizeof AIL_error);
	AIL_vmm_lock(&digio, sizeof digio);
	AIL_vmm_lock(&servebusy, 4);
	AIL_vmm_lock(&serveflags, 4);
	apidatalocked = 1;
}

/* apidataunlock is mssapi.asm L79ef0, dead code in MSS: that data unlocked */
void
apidataunlock(void)
{
	if (!apidatalocked)
		return;
	AIL_vmm_unlock(AIL_drivers, sizeof AIL_drivers);
	AIL_vmm_unlock(AIL_preference, sizeof AIL_preference);
	AIL_vmm_unlock(AIL_error, sizeof AIL_error);
	AIL_vmm_unlock(&digio, sizeof digio);
	AIL_vmm_unlock(&servebusy, 4);
	AIL_vmm_unlock(&serveflags, 4);
	apidatalocked = 0;
}

/*
 * The trace's lines of 1 to 5 values, mssapi.asm L79d30, L79cd0, L79c70,
 * L79c00 and L79b80, dead code in MSS: fmt by the values into the
 * trace.
 */
void
traceline(char *fmt, S32 n, uintptr_t *a)
{
	char buf[Tracebuf];

	msssprintf(buf, fmt, n, a);
	traceputs(buf);
}

/* aildone is mssapi.asm L7a010: the drivers uninstalled, the timers released, IRQ 0 the BIOS's */
static void
aildone(void)
{
	int i;

	for (i = Ndrivers - 1; i >= 0; i--)
		if (AIL_drivers[i] != NULL)
			AIL_uninstall_driver(AIL_drivers[i]);
	AIL_release_all_timers();
	timerdone();
}

/* the preferences as AIL_init sets them */
static const S32	defaults[20] = {
	200, 1, 0x8000, 100, 16, 100, 655, 0, 0, 1,
	0, 120, 8, 127, 1, 0, 2, 1, 1, 0,
};

/*
 * AIL_init is mssapi.asm L7a040: MSS's data locked, the preferences at
 * their defaults, the drivers and the error cleared, the timers set up.
 */
void
AIL_init(void)
{
	int i;

	apidatalock();
	for (i = 0; i < 20; i++)
		AIL_set_preference(i, defaults[i]);
	memset(AIL_drivers, 0, sizeof AIL_drivers);
	AIL_error[0] = '\0';
	timerinit();
}

/* AIL_last_error is mssapi.asm L7a590: the last error's text */
char*
AIL_last_error(void)
{
	return AIL_error;
}

/*
 * AIL_API_set_preference is mssapi.asm's: the preference number set to
 * value, the old one given. FIXED: a number past 19 has the assembly
 * write past the preferences: the C gives 0 and leaves them.
 */
S32
AIL_API_set_preference(U32 number, S32 value)
{
	S32 old;

	if (number >= 20)
		return 0;
	old = AIL_preference[number];
	AIL_preference[number] = value;
	return old;
}

/*
 * AIL_API_delay is mssapi.asm's: a wait of intervals sixtieths of a
 * second, 16 milliseconds each, on MSS's clock.
 */
void
AIL_API_delay(S32 intervals)
{
	U32 end;

	end = timerms() + ((U32)intervals << 4);
	while (timerms() < end)
		;
}

/*
 * AIL_API_set_driver_directory is mssapi.asm's: the directory the
 * drivers and their INI files are looked for in after the current one,
 * a backslash at its end, empty for NULL. FIXED: a name of 255 bytes and
 * more runs the assembly's copy past its buffer: the C cuts it there.
 */
char*
AIL_API_set_driver_directory(char *dir)
{
	size_t n;

	if (dir == NULL) {
		AIL_driverdir[0] = '\0';
		return AIL_driverdir;
	}
	n = strlen(dir);
	if (n > sizeof AIL_driverdir - 2)
		n = sizeof AIL_driverdir - 2;
	memcpy(AIL_driverdir, dir, n);
	AIL_driverdir[n] = '\0';
	if (n != 0 && AIL_driverdir[n-1] != '\\' && AIL_driverdir[n-1] != ':') {
		AIL_driverdir[n] = '\\';
		AIL_driverdir[n+1] = '\0';
	}
	return AIL_driverdir;
}

/* whether a and b match in their first n bytes or to their end, in DOS's upper case */
int
samename(char *a, char *b, int n)
{
	int x, y;

	for (;;) {
		x = *(U8*)a++;
		y = *(U8*)b++;
		if (x >= 'a' && x <= 'z')
			x -= 0x20;
		if (y >= 'a' && y <= 'z')
			y -= 0x20;
		if (x != y)
			return 0;
		if (x == 0 || --n == 0)
			return 1;
	}
}

/* where the host keeps DOS's memory below 1 MB, 0 at its own addresses */
uintptr_t	dosbase;

/* a real-mode address as the host's pointer to it, NULL for 0, which MSS takes for none */
void*
linearof(U32 realfar)
{
	U32 a;

	a = (realfar >> 16 << 4) + (realfar & 0xffff);
	if (a == 0)
		return NULL;
	return (void*)(dosbase + a);
}

/*
 * AIL_API_get_IO_environment is mssapi.asm's: the I/O parameters the
 * driver reads in its environment's string, or NULL.
 */
IO_PARMS*
AIL_API_get_IO_environment(Aildriver *drvr)
{
	VDI_HDR *h;
	char *name, *s;
	size_t n;

	h = drvr->VHDR;
	name = linearof(h->environment_string);
	if (name == NULL)
		return NULL;
	s = mssgetenv(name);
	if (s == NULL)
		return NULL;
	n = strlen(s);
	if (n > 127)
		n = 127;
	memcpy(h->scratch, s, n);
	h->scratch[n] = 0;
	if (AIL_call_driver(drvr, DRV_PARSE_ENV, NULL, NULL) == -1)
		return NULL;
	envio = h->IO;
	return &envio;
}

/*
 * AIL_API_uninstall_driver is mssapi.asm's: the driver's own high level
 * undone, its service stopped, its device let go, the image freed. On
 * DOS int 66h's vector went back to its handler before.
 */
void
AIL_API_uninstall_driver(Aildriver *drvr)
{
	int i;

	if (drvr->destructor != NULL)
		drvr->destructor(drvr->descriptor);
	if (drvr->server != -1)
		AIL_release_timer_handle(drvr->server);
	if (drvr->initialized) {
		if (drvr->PM_ISR != -1)
			AIL_restore_USE16_ISR(drvr->PM_ISR);
		AIL_call_driver(drvr, DRV_SHUTDOWN_DEV, NULL, NULL);
	}
	AIL_set_real_vect(0x66, drvr->VHDR->prev_ISR);
	mssdosfree(drvr->buf, drvr->seg, drvr->sel);
	AIL_mem_free_lock(drvr);
	for (i = 0; i < Ndrivers; i++)
		if (AIL_drivers[i] == drvr)
			AIL_drivers[i] = NULL;
}

/*
 * driverserve is mssapi.asm L7ab80: a driver's DRV_SERVE at its service
 * rate, the interrupts held, once at a time.
 */
void AILCALLBACK
driverserve(U32 user)
{
	if (servebusy)
		return;
	servebusy = 1;
	serveflags = mssdisable();
	AIL_call_driver((Aildriver*)(uintptr_t)user, DRV_SERVE, NULL, NULL);
	mssrestore(serveflags);
	servebusy = 0;
}

/*
 * AIL_API_install_driver is mssapi.asm's: the driver's image of n_bytes
 * copied to memory of DOS's, its type read in its header, a handle of
 * MSS's given it, DRV_INIT asked and its service begun, or NULL and the
 * error set. On DOS int 66h's vector went to its handler.
 */
Aildriver*
AIL_API_install_driver(U8 *driver_image, U32 n_bytes)
{
	Aildriver *drvr;
	void *buf;
	U32 seg, sel;
	int i;

	drvr = AIL_mem_alloc_lock(sizeof *drvr);
	if (drvr == NULL) {
		strcpy(AIL_error, "Insufficient memory for driver descriptor\n");
		return NULL;
	}
	drvr->size = n_bytes;
	if (!mssdosalloc((n_bytes + 15) >> 4, &buf, &seg, &sel)) {
		strcpy(AIL_error, "Insufficient low memory\n");
		AIL_mem_free_lock(drvr);
		return NULL;
	}
	drvr->buf = buf;
	drvr->seg = seg;
	drvr->sel = sel;
	memcpy(drvr->buf, driver_image, n_bytes);
	drvr->VHDR = drvr->buf;
	if (samename((char*)drvr->VHDR->ID, "AIL3DIG", 7))
		drvr->type = 0;
	else if (samename((char*)drvr->VHDR->ID, "AIL3MDI", 7))
		drvr->type = 1;
	else {
		strcpy(AIL_error, "Invalid driver type\n");
		mssdosfree(drvr->buf, drvr->seg, drvr->sel);
		AIL_mem_free_lock(drvr);
		return NULL;
	}
	for (i = 0; i < Ndrivers; i++)
		if (AIL_drivers[i] == NULL) {
			AIL_drivers[i] = drvr;
			drvr->VHDR->driver_num = i;
			break;
		}
	if (i == Ndrivers) {
		strcpy(AIL_error, "Out of driver handles\n");
		mssdosfree(drvr->buf, drvr->seg, drvr->sel);
		AIL_mem_free_lock(drvr);
		return NULL;
	}
	drvr->VHDR->busy = 0;
	drvr->initialized = 0;
	drvr->PM_ISR = -1;
	drvr->VHDR->prev_ISR = AIL_get_real_vect(0x66);
	AIL_set_real_vect(0x66, drvr->seg + drvr->VHDR->this_ISR);
	drvr->destructor = NULL;
	drvr->descriptor = NULL;
	AIL_call_driver(drvr, DRV_INIT, NULL, NULL);
	if (drvr->VHDR->service_rate <= 0) {
		drvr->server = -1;
		return drvr;
	}
	drvr->server = AIL_register_timer(driverserve);
	if (drvr->server == -1) {
		strcpy(AIL_error, "Out of timer handles\n");
		AIL_set_real_vect(0x66, drvr->VHDR->prev_ISR);
		/*
		 * FIXED: the assembly frees the driver and leaves it among
		 * those installed, which AIL_shutdown then uninstalls: the C
		 * takes it out.
		 */
		AIL_drivers[drvr->VHDR->driver_num] = NULL;
		mssdosfree(drvr->buf, drvr->seg, drvr->sel);
		AIL_mem_free_lock(drvr);
		return NULL;
	}
	AIL_set_timer_user(drvr->server, (U32)(uintptr_t)drvr);
	AIL_set_timer_frequency(drvr->server, drvr->VHDR->service_rate);
	AIL_start_timer(drvr->server);
	return drvr;
}

/* a file read a line at a time */
typedef struct Inifile Inifile;

struct Inifile
{
	U32	size;	/* the bytes of the structure */
	U32	left;	/* those of buf left to read */
	U8	*p;	/* the next of them */
	U8	buf[256];
};

/*
 * readline is mssapi.asm L7aa60: the next line of the file h into line,
 * up to max characters or its newline, its carriage returns left out,
 * a 0 after it. It gives the characters read, the newline among them.
 */
static U32
readline(S32 h, Inifile *f, char *line, U32 max)
{
	U32 n;
	U8 c;

	n = 0;
	while (n < max) {
		if (f->left == 0) {
			f->p = f->buf;
			f->left = mssread(h, f->p, f->size - 12);
			if (f->left == 0)
				break;
		}
		f->left--;
		c = *f->p;
		if (c != '\r') {
			n++;
			if (c == '\n') {
				f->p++;
				break;
			}
			*line++ = c;
		}
		f->p++;
	}
	*line = '\0';
	return n;
}

/*
 * readnumber is mssapi.asm L7aae0: the number s writes in base, its
 * digits in upper or lower case, minus signs and blanks among them, up
 * to its first other character, which *end gives where end is given.
 */
static S32
readnumber(char *s, S32 base, char **end)
{
	static const char digits[] = "0123456789ABCDEF";
	S32 sign, d, v;
	U32 i;
	char c;

	sign = 1;
	v = 0;
	for (i = 0; i < strlen(s); i++) {
		c = s[i];
		if (c >= 'a' && c <= 'z')
			c -= 0x20;
		if (c == '-') {
			sign = -sign;
			continue;
		}
		if (c == ' ')
			continue;
		for (d = 0; d < base; d++)
			if (c == digits[d]) {
				v = (S32)((U32)v * (U32)base + (U32)d);
				break;
			}
		if (d == base)
			break;
	}
	if (end != NULL)
		*end = s + i;
	return (S32)((U32)v * (U32)sign);
}

/*
 * readini is mssapi.asm L7a5c0: a driver's INI file, in the current
 * directory or the driver directory, into ini: its lines of DRIVER,
 * DEVICE, IO_ADDR in hexadecimal, IRQ, DMA_8_bit and DMA_16_bit and a
 * value after blanks, the others and those begun with a semicolon left
 * alone. It gives 1, or 0 for a file missing and for one whose DRIVER
 * or DEVICE is missing, the error set for the second. FIXED: a line of
 * 80 characters has the assembly end it in the low byte of the file's
 * handle, and a path past 255 characters runs its copy past its
 * buffer: the C's line holds the 0, and the C cuts the path.
 */
static S32
readini(AIL_INI *ini, char *filename)
{
	AIL_INI t;
	Inifile f;
	char path[256], line[81], *key, *keyend, *value;
	S32 h;
	U32 i;

	memset(&t, 0, sizeof t);
	memset(&t.IO, 0xff, sizeof t.IO);
	h = mssopen(filename, 0);
	if (h == -1) {
		if (AIL_driverdir[0] == '\0')
			return 0;
		snprintf(path, sizeof path, "%s%s", AIL_driverdir, filename);
		h = mssopen(path, 0);
		if (h == -1)
			return 0;
	}
	f.size = 12 + sizeof f.buf;
	f.left = 0;
	while (readline(h, &f, line, 80) != 0) {
		for (i = strlen(line); i > 0 && line[i-1] == ' '; i--)
			line[i-1] = '\0';
		for (i = 0; i < strlen(line) && line[i] == ' '; i++)
			;
		key = line + i;
		for (; i < strlen(line) && line[i] != ' '; i++)
			;
		keyend = line + i;
		for (; i < strlen(line) && line[i] == ' '; i++)
			;
		value = line + i;
		if (i >= strlen(line))
			continue;
		*keyend = '\0';
		if (*key == ';')
			continue;
		if (samename(key, "DRIVER", 7))
			strcpy(t.driver_name, value);
		else if (samename(key, "DEVICE", 7))
			strcpy(t.device_name, value);
		else if (samename(key, "IO_ADDR", 8))
			t.IO.IO = readnumber(value, 16, NULL);
		else if (samename(key, "IRQ", 4))
			t.IO.IRQ = readnumber(value, 10, NULL);
		else if (samename(key, "DMA_8_bit", 10))
			t.IO.DMA_8_bit = readnumber(value, 10, NULL);
		else if (samename(key, "DMA_16_bit", 11))
			t.IO.DMA_16_bit = readnumber(value, 10, NULL);
	}
	mssclose(h);
	if (strlen(t.driver_name) == 0 || strlen(t.device_name) == 0) {
		strcpy(AIL_error, "Corrupted .INI file\n");
		return 0;
	}
	*ini = t;
	return 1;
}

/*
 * MSS's API: each AIL_ function of mssapi.asm traces its call, the
 * depth of the calls in progress counted, calls its AIL_API_ function,
 * and traces its result.
 */

void AILCALL
AIL_shutdown(void)
{
	if (!mssstarted)
		return;
	traceindent++;
	tracein("AIL_shutdown()\r\n", 0);
	aildone();
	if (traced())
		mssclose(tracefile);
	mssstarted = 0;
	traceindent--;
}

char* AILCALL
AIL_set_driver_directory(char *dir)
{
	char *r;

	traceindent++;
	tracein("AIL_set_driver_directory(%s)\r\n", 1, (uintptr_t)dir);
	r = AIL_API_set_driver_directory(dir);
	if (traced())
		traceresulthex(traceptr(r));
	traceindent--;
	return r;
}

S32 AILCALL
AIL_set_preference(U32 number, S32 value)
{
	S32 r;

	traceindent++;
	tracein("AIL_set_preference(%d,%d)\r\n", 2, (uintptr_t)number, (uintptr_t)value);
	r = AIL_API_set_preference(number, value);
	if (traced())
		traceresult(r);
	traceindent--;
	return r;
}

U32 AILCALL
AIL_get_real_vect(U32 vectnum)
{
	U32 r;

	traceindent++;
	tracein("AIL_get_real_vect(0x%X)\r\n", 1, (uintptr_t)vectnum);
	r = AIL_API_get_real_vect(vectnum);
	if (traced())
		traceresulthex(r);
	traceindent--;
	return r;
}

void AILCALL
AIL_set_real_vect(U32 vectnum, U32 real_ptr)
{
	traceindent++;
	tracein("AIL_set_real_vect(0x%X,0x%X)\r\n", 2, (uintptr_t)vectnum, (uintptr_t)real_ptr);
	AIL_API_set_real_vect(vectnum, real_ptr);
	traceindent--;
}

void AILCALL
AIL_set_USE16_ISR(S32 IRQ, U32 real_base, U32 ISR_offset)
{
	traceindent++;
	tracein("AIL_set_USE16_ISR(%d,0x%X,%u)\r\n", 3, (uintptr_t)IRQ, (uintptr_t)real_base, (uintptr_t)ISR_offset);
	AIL_API_set_USE16_ISR(IRQ, real_base, ISR_offset);
	traceindent--;
}

void AILCALL
AIL_restore_USE16_ISR(S32 IRQ)
{
	traceindent++;
	tracein("AIL_restore_USE16_ISR(%d)\r\n", 1, (uintptr_t)IRQ);
	AIL_API_restore_USE16_ISR(IRQ);
	traceindent--;
}

S32 AILCALL
AIL_call_driver(Aildriver *drvr, S32 fn, VDI_CALL *in, VDI_CALL *out)
{
	S32 r;

	traceindent++;
	tracein("AIL_call_driver(0x%X,0x%X,0x%X,0x%X)\r\n", 4, traceptr(drvr), (uintptr_t)fn, traceptr(in), traceptr(out));
	r = AIL_API_call_driver(drvr, fn, in, out);
	if (traced())
		traceresult(r);
	traceindent--;
	return r;
}

void AILCALL
AIL_delay(S32 intervals)
{
	traceindent++;
	tracein("AIL_delay(%d)\r\n", 1, (uintptr_t)intervals);
	AIL_API_delay(intervals);
	traceindent--;
}

/*
 * AIL_API_read_INI is mssapi.asm's: the trace of L7a5c0's, readini's,
 * reading of an INI file, its fields traced where it read them.
 */
S32 AILCALL
AIL_API_read_INI(AIL_INI *ini, char *filename)
{
	S32 r;

	traceindent++;
	tracein("AIL_API_read_INI(0x%X,%s)\r\n", 2, traceptr(ini), (uintptr_t)filename);
	r = readini(ini, filename);
	if (!traced()) {
		traceindent--;
		return r;
	}
	if (r == 0) {
		traceresult(r);
		traceindent--;
		return r;
	}
	traceroom();
	traceline("Driver = %s\r\n", 1, (uintptr_t[1]){ (uintptr_t)ini->driver_name });
	traceroom();
	traceline("Device = %s\r\n", 1, (uintptr_t[1]){ (uintptr_t)ini->device_name });
	traceroom();
	traceline("IO     = %X\r\n", 1, (uintptr_t[1]){ (uintptr_t)ini->IO.IO });
	traceroom();
	traceline("IRQ    = %d\r\n", 1, (uintptr_t[1]){ (uintptr_t)ini->IO.IRQ });
	traceroom();
	traceline("DMA_8  = %d\r\n", 1, (uintptr_t[1]){ (uintptr_t)ini->IO.DMA_8_bit });
	traceroom();
	traceline("DMA_16 = %d\r\n", 1, (uintptr_t[1]){ (uintptr_t)ini->IO.DMA_16_bit });
	traceindent--;
	return r;
}

HTIMER AILCALL
AIL_register_timer(AILTIMERCB callback)
{
	HTIMER r;

	traceindent++;
	tracein("AIL_register_timer(0x%X)\r\n", 1, (uintptr_t)(U32)(uintptr_t)callback);
	r = AIL_API_register_timer(callback);
	if (traced())
		traceresult(r);
	traceindent--;
	return r;
}

U32 AILCALL
AIL_set_timer_user(HTIMER timer, U32 user)
{
	U32 r;

	traceindent++;
	tracein("AIL_set_timer_user(%u,%u)\r\n", 2, (uintptr_t)timer, (uintptr_t)user);
	r = AIL_API_set_timer_user(timer, user);
	if (traced())
		traceresult(r);
	traceindent--;
	return r;
}

void AILCALL
AIL_set_timer_period(HTIMER timer, U32 microseconds)
{
	traceindent++;
	tracein("AIL_set_timer_period(%u,%u)\r\n", 2, (uintptr_t)timer, (uintptr_t)microseconds);
	AIL_API_set_timer_period(timer, microseconds);
	traceindent--;
}

void AILCALL
AIL_set_timer_frequency(HTIMER timer, U32 hertz)
{
	traceindent++;
	tracein("AIL_set_timer_frequency(%u,%u)\r\n", 2, (uintptr_t)timer, (uintptr_t)hertz);
	AIL_API_set_timer_frequency(timer, hertz);
	traceindent--;
}

void AILCALL
AIL_set_timer_divisor(HTIMER timer, U32 PIT_divisor)
{
	traceindent++;
	tracein("AIL_set_timer_divisor(%u,%u)\r\n", 2, (uintptr_t)timer, (uintptr_t)PIT_divisor);
	AIL_API_set_timer_divisor(timer, PIT_divisor);
	traceindent--;
}

S32 AILCALL
AIL_interrupt_divisor(void)
{
	S32 r;

	traceindent++;
	tracein("AIL_interrupt_divisor()\r\n", 0);
	r = AIL_API_interrupt_divisor();
	if (traced())
		traceresult(r);
	traceindent--;
	return r;
}

void AILCALL
AIL_start_timer(HTIMER timer)
{
	traceindent++;
	tracein("AIL_start_timer(%u)\r\n", 1, (uintptr_t)timer);
	AIL_API_start_timer(timer);
	traceindent--;
}

void AILCALL
AIL_start_all_timers(void)
{
	traceindent++;
	tracein("AIL_start_all_timers()\r\n", 0);
	AIL_API_start_all_timers();
	traceindent--;
}

void AILCALL
AIL_stop_timer(HTIMER timer)
{
	traceindent++;
	tracein("AIL_stop_timer(%u)\r\n", 1, (uintptr_t)timer);
	AIL_API_stop_timer(timer);
	traceindent--;
}

void AILCALL
AIL_stop_all_timers(void)
{
	traceindent++;
	tracein("AIL_stop_all_timers()\r\n", 0);
	AIL_API_stop_all_timers();
	traceindent--;
}

void AILCALL
AIL_release_timer_handle(HTIMER timer)
{
	traceindent++;
	tracein("AIL_release_timer_handle(%u)\r\n", 1, (uintptr_t)timer);
	AIL_API_release_timer_handle(timer);
	traceindent--;
}

void AILCALL
AIL_release_all_timers(void)
{
	traceindent++;
	tracein("AIL_release_all_timers()\r\n", 0);
	AIL_API_release_all_timers();
	traceindent--;
}

IO_PARMS* AILCALL
AIL_get_IO_environment(Aildriver *drvr)
{
	IO_PARMS *r;

	traceindent++;
	tracein("AIL_get_IO_environment(0x%X)\r\n", 1, traceptr(drvr));
	r = AIL_API_get_IO_environment(drvr);
	if (traced())
		traceresulthex(traceptr(r));
	traceindent--;
	return r;
}

Aildriver* AILCALL
AIL_install_driver(U8 *driver_image, U32 n_bytes)
{
	Aildriver *r;

	traceindent++;
	tracein("AIL_install_driver(0x%X,%u)\r\n", 2, traceptr(driver_image), (uintptr_t)n_bytes);
	r = AIL_API_install_driver(driver_image, n_bytes);
	if (traced())
		traceresulthex(traceptr(r));
	traceindent--;
	return r;
}

void AILCALL
AIL_uninstall_driver(Aildriver *drvr)
{
	traceindent++;
	tracein("AIL_uninstall_driver(0x%X)\r\n", 1, traceptr(drvr));
	AIL_API_uninstall_driver(drvr);
	traceindent--;
}

HREDBOOK AILCALL
AIL_redbook_open(U32 which)
{
	HREDBOOK r;

	traceindent++;
	tracein("AIL_redbook_open(%ld)\r\n", 1, (uintptr_t)which);
	r = AIL_API_redbook_open(which);
	if (traced())
		traceresulthex(r);
	traceindent--;
	return r;
}

HREDBOOK AILCALL
AIL_redbook_open_drive(U32 drive)
{
	HREDBOOK r;

	traceindent++;
	tracein("AIL_redbook_open_drive(%c:)\r\n", 1, (uintptr_t)drive);
	r = AIL_API_redbook_open_drive(drive);
	if (traced())
		traceresulthex(r);
	traceindent--;
	return r;
}

void AILCALL
AIL_redbook_close(HREDBOOK hand)
{
	traceindent++;
	tracein("AIL_redbook_close(0x%lX)\r\n", 1, (uintptr_t)hand);
	AIL_API_redbook_close(hand);
	traceindent--;
}

void AILCALL
AIL_redbook_eject(HREDBOOK hand)
{
	traceindent++;
	tracein("AIL_redbook_eject(0x%lX)\r\n", 1, (uintptr_t)hand);
	AIL_API_redbook_eject(hand);
	traceindent--;
}

void AILCALL
AIL_redbook_retract(HREDBOOK hand)
{
	traceindent++;
	tracein("AIL_redbook_retract(0x%lX)\r\n", 1, (uintptr_t)hand);
	AIL_API_redbook_retract(hand);
	traceindent--;
}

U32 AILCALL
AIL_redbook_status(HREDBOOK hand)
{
	U32 r;

	traceindent++;
	tracein("AIL_redbook_status(0x%lX)\r\n", 1, (uintptr_t)hand);
	r = AIL_API_redbook_status(hand);
	if (traced())
		traceresult(r);
	traceindent--;
	return r;
}

U32 AILCALL
AIL_redbook_tracks(HREDBOOK hand)
{
	U32 r;

	traceindent++;
	tracein("AIL_redbook_tracks(0x%lX)\r\n", 1, (uintptr_t)hand);
	r = AIL_API_redbook_tracks(hand);
	if (traced())
		traceresult(r);
	traceindent--;
	return r;
}

void AILCALL
AIL_redbook_track_info(HREDBOOK hand, U32 tracknum, U32 *startmsec, U32 *endmsec)
{
	traceindent++;
	tracein("AIL_redbook_track_info(0x%lX, %ld, 0x%lX, 0x%lX)\r\n", 4, (uintptr_t)hand, (uintptr_t)tracknum, traceptr(startmsec), traceptr(endmsec));
	AIL_API_redbook_track_info(hand, tracknum, startmsec, endmsec);
	traceindent--;
}

U32 AILCALL
AIL_redbook_id(HREDBOOK hand)
{
	U32 r;

	traceindent++;
	tracein("AIL_redbook_id(0x%lX)\r\n", 1, (uintptr_t)hand);
	r = AIL_API_redbook_id(hand);
	if (traced())
		traceresult(r);
	traceindent--;
	return r;
}

U32 AILCALL
AIL_redbook_position(HREDBOOK hand)
{
	U32 r;

	traceindent++;
	tracein("AIL_redbook_position(0x%lX)\r\n", 1, (uintptr_t)hand);
	r = AIL_API_redbook_position(hand);
	if (traced())
		traceresult(r);
	traceindent--;
	return r;
}

U32 AILCALL
AIL_redbook_track(HREDBOOK hand)
{
	U32 r;

	traceindent++;
	tracein("AIL_redbook_track(0x%lX)\r\n", 1, (uintptr_t)hand);
	r = AIL_API_redbook_track(hand);
	if (traced())
		traceresult(r);
	traceindent--;
	return r;
}

U32 AILCALL
AIL_redbook_play(HREDBOOK hand, U32 startmsec, U32 endmsec)
{
	U32 r;

	traceindent++;
	tracein("AIL_redbook_play(0x%lX, %ld, %ld)\r\n", 3, (uintptr_t)hand, (uintptr_t)startmsec, (uintptr_t)endmsec);
	r = AIL_API_redbook_play(hand, startmsec, endmsec);
	if (traced())
		traceresult(r);
	traceindent--;
	return r;
}

U32 AILCALL
AIL_redbook_stop(HREDBOOK hand)
{
	U32 r;

	traceindent++;
	tracein("AIL_redbook_stop(0x%lX)\r\n", 1, (uintptr_t)hand);
	r = AIL_API_redbook_stop(hand);
	if (traced())
		traceresult(r);
	traceindent--;
	return r;
}

U32 AILCALL
AIL_redbook_pause(HREDBOOK hand)
{
	U32 r;

	traceindent++;
	tracein("AIL_redbook_pause(0x%lX)\r\n", 1, (uintptr_t)hand);
	r = AIL_API_redbook_pause(hand);
	if (traced())
		traceresult(r);
	traceindent--;
	return r;
}

U32 AILCALL
AIL_redbook_resume(HREDBOOK hand)
{
	U32 r;

	traceindent++;
	tracein("AIL_redbook_resume(0x%lX)\r\n", 1, (uintptr_t)hand);
	r = AIL_API_redbook_resume(hand);
	if (traced())
		traceresult(r);
	traceindent--;
	return r;
}

U32 AILCALL
AIL_redbook_volume(HREDBOOK hand)
{
	U32 r;

	traceindent++;
	tracein("AIL_redbook_volume(0x%lX)\r\n", 1, (uintptr_t)hand);
	r = AIL_API_redbook_volume(hand);
	if (traced())
		traceresult(r);
	traceindent--;
	return r;
}

U32 AILCALL
AIL_redbook_set_volume(HREDBOOK hand, U32 volume)
{
	U32 r;

	traceindent++;
	tracein("AIL_redbook_set_volume(0x%lX,%ld)\r\n", 2, (uintptr_t)hand, (uintptr_t)volume);
	r = AIL_API_redbook_set_volume(hand, volume);
	if (traced())
		traceresult(r);
	traceindent--;
	return r;
}

void AILCALL
AIL_quick_shutdown(void)
{
	traceindent++;
	tracein("AIL_quick_shutdown()\r\n", 0);
	AIL_API_quick_shutdown();
	traceindent--;
}

HAUDIO AILCALL
AIL_quick_load(char *filename)
{
	HAUDIO r;

	traceindent++;
	tracein("AIL_quick_load(%s)\r\n", 1, (uintptr_t)filename);
	r = AIL_API_quick_load(filename);
	if (traced())
		traceresulthex(traceptr(r));
	traceindent--;
	return r;
}

/* quickunload is mssapi.asm L71db0, MSS's AIL_quick_unload: the sound unloaded */
void AILCALL
quickunload(HAUDIO audio)
{
	traceindent++;
	tracein("AIL_quick_unload(0x%X)\r\n", 1, traceptr(audio));
	quickfree(audio);
	traceindent--;
}

/* AIL_quick_unload is mssapi.asm's, MSS's AIL_quick_handles, which its trace names otherwise */
void AILCALL
AIL_quick_unload(HDIGDRIVER *pdig, HMDIDRIVER *pmdi)
{
	traceindent++;
	tracein("AIL_quick_unload(0x%X,0x%X)\r\n", 2, traceptr(pdig), traceptr(pmdi));
	AIL_API_quick_unload(pdig, pmdi);
	traceindent--;
}

S32 AILCALL
AIL_quick_play(HAUDIO audio, U32 loop_count)
{
	S32 r;

	traceindent++;
	tracein("AIL_quick_play(0x%X,%d)\r\n", 2, traceptr(audio), (uintptr_t)loop_count);
	r = AIL_API_quick_play(audio, loop_count);
	if (traced())
		traceresult(r);
	traceindent--;
	return r;
}

void AILCALL
AIL_quick_halt(HAUDIO audio)
{
	traceindent++;
	tracein("AIL_quick_halt(0x%X)\r\n", 1, traceptr(audio));
	AIL_API_quick_halt(audio);
	traceindent--;
}

S32 AILCALL
AIL_quick_status(HAUDIO audio)
{
	S32 r;

	traceindent++;
	tracein("AIL_quick_status(0x%X)\r\n", 1, traceptr(audio));
	r = AIL_API_quick_status(audio);
	if (traced())
		traceresult(r);
	traceindent--;
	return r;
}

HAUDIO AILCALL
AIL_quick_load_and_play(char *filename, U32 loop_count, S32 wait_request)
{
	HAUDIO r;

	traceindent++;
	tracein("AIL_quick_load_and_play(%s,%d,%d)\r\n", 3, (uintptr_t)filename, (uintptr_t)loop_count, (uintptr_t)wait_request);
	r = AIL_API_quick_load_and_play(filename, loop_count, wait_request);
	if (traced())
		traceresulthex(traceptr(r));
	traceindent--;
	return r;
}

void AILCALL
AIL_quick_set_speed(HAUDIO audio, S32 speed)
{
	traceindent++;
	tracein("AIL_quick_set_speed(0x%X,%d)\r\n", 2, traceptr(audio), (uintptr_t)speed);
	AIL_API_quick_set_speed(audio, speed);
	traceindent--;
}

void AILCALL
AIL_quick_set_volume(HAUDIO audio, S32 volume, S32 extravol)
{
	traceindent++;
	tracein("AIL_quick_set_volume(0x%X,%d,%d)\r\n", 3, traceptr(audio), (uintptr_t)volume, (uintptr_t)extravol);
	AIL_API_quick_set_volume(audio, volume, extravol);
	traceindent--;
}

HAUDIO AILCALL
AIL_quick_copy(HAUDIO audio)
{
	HAUDIO r;

	traceindent++;
	tracein("AIL_quick_copy(0x%X)\r\n", 1, traceptr(audio));
	r = AIL_API_quick_copy(audio);
	if (traced())
		traceresulthex(traceptr(r));
	traceindent--;
	return r;
}

HSTREAM AILCALL
AIL_open_stream(HDIGDRIVER dig, char *filename, S32 stream_mem)
{
	HSTREAM r;

	traceindent++;
	tracein("AIL_open_stream(0x%X,%s,%d)\r\n", 3, traceptr(dig), (uintptr_t)filename, (uintptr_t)stream_mem);
	r = AIL_API_open_stream(dig, filename, stream_mem);
	if (traced())
		traceresulthex(traceptr(r));
	traceindent--;
	return r;
}

void AILCALL
AIL_close_stream(HSTREAM stream)
{
	traceindent++;
	tracein("AIL_close_stream(0x%X)\r\n", 1, traceptr(stream));
	AIL_API_close_stream(stream);
	traceindent--;
}

S32 AILCALL
AIL_service_stream(HSTREAM stream, S32 fillup)
{
	S32 r;

	traceindent++;
	tracein("AIL_service_stream(0x%X,%d)\r\n", 2, traceptr(stream), (uintptr_t)fillup);
	r = AIL_API_service_stream(stream, fillup);
	if (traced())
		traceresult(r);
	traceindent--;
	return r;
}

void AILCALL
AIL_start_stream(HSTREAM stream)
{
	traceindent++;
	tracein("AIL_start_stream(0x%X)\r\n", 1, traceptr(stream));
	AIL_API_start_stream(stream);
	traceindent--;
}

void AILCALL
AIL_pause_stream(HSTREAM stream, S32 onoff)
{
	traceindent++;
	tracein("AIL_pause_stream(0x%X,%d)\r\n", 2, traceptr(stream), (uintptr_t)onoff);
	AIL_API_pause_stream(stream, onoff);
	traceindent--;
}

void AILCALL
AIL_set_stream_volume(HSTREAM stream, S32 volume)
{
	traceindent++;
	tracein("AIL_set_stream_volume(0x%X,%d)\r\n", 2, traceptr(stream), (uintptr_t)volume);
	AIL_API_set_stream_volume(stream, volume);
	traceindent--;
}

void AILCALL
AIL_set_stream_pan(HSTREAM stream, S32 pan)
{
	traceindent++;
	tracein("AIL_set_stream_pan(0x%X,%d)\r\n", 2, traceptr(stream), (uintptr_t)pan);
	AIL_API_set_stream_pan(stream, pan);
	traceindent--;
}

S32 AILCALL
AIL_stream_volume(HSTREAM stream)
{
	S32 r;

	traceindent++;
	tracein("AIL_stream_volume(0x%X)\r\n", 1, traceptr(stream));
	r = AIL_API_stream_volume(stream);
	if (traced())
		traceresult(r);
	traceindent--;
	return r;
}

S32 AILCALL
AIL_stream_pan(HSTREAM stream)
{
	S32 r;

	traceindent++;
	tracein("AIL_stream_pan(0x%X)\r\n", 1, traceptr(stream));
	r = AIL_API_stream_pan(stream);
	if (traced())
		traceresult(r);
	traceindent--;
	return r;
}

void AILCALL
AIL_set_stream_playback_rate(HSTREAM stream, S32 rate)
{
	traceindent++;
	tracein("AIL_set_stream_playback_rate(0x%X,%d)\r\n", 2, traceptr(stream), (uintptr_t)rate);
	AIL_API_set_stream_playback_rate(stream, rate);
	traceindent--;
}

S32 AILCALL
AIL_stream_playback_rate(HSTREAM stream)
{
	S32 r;

	traceindent++;
	tracein("AIL_stream_playback_rate(0x%X)\r\n", 1, traceptr(stream));
	r = AIL_API_stream_playback_rate(stream);
	if (traced())
		traceresult(r);
	traceindent--;
	return r;
}

S32 AILCALL
AIL_stream_loop_count(HSTREAM stream)
{
	S32 r;

	traceindent++;
	tracein("AIL_stream_loop_count(0x%X)\r\n", 1, traceptr(stream));
	r = AIL_API_stream_loop_count(stream);
	if (traced())
		traceresult(r);
	traceindent--;
	return r;
}

void AILCALL
AIL_set_stream_loop_count(HSTREAM stream, S32 count)
{
	traceindent++;
	tracein("AIL_set_stream_loop_count(0x%X,count)\r\n", 2, traceptr(stream), (uintptr_t)count);
	AIL_API_set_stream_loop_count(stream, count);
	traceindent--;
}

S32 AILCALL
AIL_stream_status(HSTREAM stream)
{
	S32 r;

	traceindent++;
	tracein("AIL_stream_status(0x%X)\r\n", 1, traceptr(stream));
	r = AIL_API_stream_status(stream);
	if (traced())
		traceresult(r);
	traceindent--;
	return r;
}

void AILCALL
AIL_set_stream_position(HSTREAM stream, S32 offset)
{
	traceindent++;
	tracein("AIL_set_stream_position(0x%X,%d)\r\n", 2, traceptr(stream), (uintptr_t)offset);
	AIL_API_set_stream_position(stream, offset);
	traceindent--;
}

S32 AILCALL
AIL_stream_position(HSTREAM stream)
{
	S32 r;

	traceindent++;
	tracein("AIL_stream_position(0x%X)\r\n", 1, traceptr(stream));
	r = AIL_API_stream_position(stream);
	if (traced())
		traceresult(r);
	traceindent--;
	return r;
}

void AILCALL
AIL_stream_info(HSTREAM stream, S32 *datarate, S32 *sndtype, S32 *length, S32 *memory)
{
	traceindent++;
	tracein("AIL_stream_info(0x%X,0x%X,0x%X,0x%X,0x%X)\r\n", 5, traceptr(stream), traceptr(datarate), traceptr(sndtype), traceptr(length), traceptr(memory));
	AIL_API_stream_info(stream, datarate, sndtype, length, memory);
	traceindent--;
}

AILSTREAMCB AILCALL
AIL_register_stream_callback(HSTREAM stream, AILSTREAMCB callback)
{
	AILSTREAMCB r;

	traceindent++;
	tracein("AIL_register_stream_callback(0x%X,0x%X)\r\n", 2, traceptr(stream), (uintptr_t)(U32)(uintptr_t)callback);
	r = AIL_API_register_stream_callback(stream, callback);
	if (traced())
		traceresulthex((U32)(uintptr_t)r);
	traceindent--;
	return r;
}

void AILCALL
AIL_set_stream_user_data(HSTREAM stream, U32 index, S32 value)
{
	traceindent++;
	tracein("AIL_set_stream_user_data(0x%X,%u,%d)\r\n", 3, traceptr(stream), (uintptr_t)index, (uintptr_t)value);
	AIL_API_set_stream_user_data(stream, index, value);
	traceindent--;
}

S32 AILCALL
AIL_stream_user_data(HSTREAM stream, U32 index)
{
	S32 r;

	traceindent++;
	tracein("AIL_stream_user_data(0x%X,%u)\r\n", 2, traceptr(stream), (uintptr_t)index);
	r = AIL_API_stream_user_data(stream, index);
	if (traced())
		traceresult(r);
	traceindent--;
	return r;
}

S32 AILCALL
AIL_sample_pan(HSAMPLE S)
{
	S32 r;

	traceindent++;
	tracein("AIL_sample_pan(0x%X)\r\n", 1, traceptr(S));
	r = AIL_API_sample_pan(S);
	if (traced())
		traceresult(r);
	traceindent--;
	return r;
}

S32 AILCALL
AIL_sample_loop_count(HSAMPLE S)
{
	S32 r;

	traceindent++;
	tracein("AIL_sample_loop_count(0x%X)\r\n", 1, traceptr(S));
	r = AIL_API_sample_loop_count(S);
	if (traced())
		traceresult(r);
	traceindent--;
	return r;
}

void AILCALL
AIL_set_digital_master_volume(HDIGDRIVER dig, S32 master_volume)
{
	traceindent++;
	tracein("AIL_set_digital_master_volume(0x%X,%d)\r\n", 2, traceptr(dig), (uintptr_t)master_volume);
	AIL_API_set_digital_master_volume(dig, master_volume);
	traceindent--;
}

S32 AILCALL
AIL_digital_master_volume(HDIGDRIVER dig)
{
	S32 r;

	traceindent++;
	tracein("AIL_digital_master_volume(0x%X)\r\n", 1, traceptr(dig));
	r = AIL_API_digital_master_volume(dig);
	if (traced())
		traceresult(r);
	traceindent--;
	return r;
}

/*
 * AIL_digital_configuration traces the results after the call, as
 * mssapi.asm's does. FIXED: the assembly reads them at rate, format and
 * string where they are NULL, and prints as the device's name the
 * string at the address of its first letter's value: the C prints 0 for
 * a NULL rate or format, the name, and nothing for a NULL string.
 */
void AILCALL
AIL_digital_configuration(HDIGDRIVER dig, S32 *rate, S32 *format, char *string)
{
	char buf[Tracebuf];
	uintptr_t a[3];

	traceindent++;
	tracein("AIL_digital_configuration(0x%lX,0x%lX,0x%lX,0x%lX)\r\n", 4, traceptr(dig), traceptr(rate), traceptr(format), traceptr(string));
	AIL_API_digital_configuration(dig, rate, format, string);
	if (traced()) {
		traceroom();
		a[0] = rate != NULL ? (U32)*rate : 0;
		a[1] = format != NULL ? (U32)*format : 0;
		a[2] = (uintptr_t)(string != NULL ? string : "");
		msssprintf(buf, "Result = %ld, %lX, %s\r\n", 3, a);
		traceputs(buf);
	}
	traceindent--;
}

HDIGDRIVER AILCALL
AIL_install_DIG_driver_image(void *driver_image, S32 size, IO_PARMS *IO)
{
	HDIGDRIVER r;

	traceindent++;
	tracein("AIL_install_DIG_driver_image(0x%X,%u,0x%X)\r\n", 3, traceptr(driver_image), (uintptr_t)size, traceptr(IO));
	r = AIL_API_install_DIG_driver_image(driver_image, size, IO);
	if (traced())
		traceresulthex(traceptr(r));
	traceindent--;
	return r;
}

S32 AILCALL
AIL_minimum_sample_buffer_size(HDIGDRIVER dig, S32 playback_rate, S32 format)
{
	S32 r;

	traceindent++;
	tracein("AIL_minimum_sample_buffer_size(0x%X,%d,%d)\r\n", 3, traceptr(dig), (uintptr_t)playback_rate, (uintptr_t)format);
	r = AIL_API_minimum_sample_buffer_size(dig, playback_rate, format);
	if (traced())
		traceresult(r);
	traceindent--;
	return r;
}

S32 AILCALL
AIL_sample_buffer_ready(HSAMPLE S)
{
	S32 r;

	traceindent++;
	tracein("AIL_sample_buffer_ready(0x%X)\r\n", 1, traceptr(S));
	r = AIL_API_sample_buffer_ready(S);
	if (traced())
		traceresult(r);
	traceindent--;
	return r;
}

void AILCALL
AIL_load_sample_buffer(HSAMPLE S, U32 buff_num, void *buffer, U32 len)
{
	traceindent++;
	tracein("AIL_load_sample_buffer(0x%X,%u,0x%X,%u)\r\n", 4, traceptr(S), (uintptr_t)buff_num, traceptr(buffer), (uintptr_t)len);
	AIL_API_load_sample_buffer(S, buff_num, buffer, len);
	traceindent--;
}

S32 AILCALL
AIL_sample_buffer_info(HSAMPLE S, U32 *pos0, U32 *len0, U32 *pos1, U32 *len1)
{
	S32 r;

	traceindent++;
	tracein("AIL_sample_buffer_info(0x%X,0x%X,0x%X,0x%X,0x%X)\r\n", 5, traceptr(S), traceptr(pos0), traceptr(len0), traceptr(pos1), traceptr(len1));
	r = AIL_API_sample_buffer_info(S, pos0, len0, pos1, len1);
	if (traced())
		traceresult(r);
	traceindent--;
	return r;
}

void AILCALL
AIL_set_sample_position(HSAMPLE S, U32 pos)
{
	traceindent++;
	tracein("AIL_set_sample_position(0x%X,%u)\r\n", 2, traceptr(S), (uintptr_t)pos);
	AIL_API_set_sample_position(S, pos);
	traceindent--;
}

U32 AILCALL
AIL_sample_position(HSAMPLE S)
{
	U32 r;

	traceindent++;
	tracein("AIL_sample_position(0x%X)\r\n", 1, traceptr(S));
	r = AIL_API_sample_position(S);
	if (traced())
		traceresult(r);
	traceindent--;
	return r;
}

AILSAMPLECB AILCALL
AIL_register_SOB_callback(HSAMPLE S, AILSAMPLECB SOB)
{
	AILSAMPLECB r;

	traceindent++;
	tracein("AIL_register_SOB_callback(0x%X,0x%X)\r\n", 2, traceptr(S), (uintptr_t)(U32)(uintptr_t)SOB);
	r = AIL_API_register_SOB_callback(S, SOB);
	if (traced())
		traceresulthex((U32)(uintptr_t)r);
	traceindent--;
	return r;
}

AILSAMPLECB AILCALL
AIL_register_EOB_callback(HSAMPLE S, AILSAMPLECB EOB)
{
	AILSAMPLECB r;

	traceindent++;
	tracein("AIL_register_EOB_callback(0x%X,0x%X)\r\n", 2, traceptr(S), (uintptr_t)(U32)(uintptr_t)EOB);
	r = AIL_API_register_EOB_callback(S, EOB);
	if (traced())
		traceresulthex((U32)(uintptr_t)r);
	traceindent--;
	return r;
}

AILSAMPLECB AILCALL
AIL_register_EOS_callback(HSAMPLE S, AILSAMPLECB EOS)
{
	AILSAMPLECB r;

	traceindent++;
	tracein("AIL_register_EOS_callback(0x%X,0x%X)\r\n", 2, traceptr(S), (uintptr_t)(U32)(uintptr_t)EOS);
	r = AIL_API_register_EOS_callback(S, EOS);
	if (traced())
		traceresulthex((U32)(uintptr_t)r);
	traceindent--;
	return r;
}

AILSAMPLECB AILCALL
AIL_register_EOF_callback(HSAMPLE S, AILSAMPLECB callback)
{
	AILSAMPLECB r;

	traceindent++;
	tracein("AIL_register_EOF_callback(0x%X,0x%X)\r\n", 2, traceptr(S), (uintptr_t)(U32)(uintptr_t)callback);
	r = AIL_API_register_EOF_callback(S, callback);
	if (traced())
		traceresulthex((U32)(uintptr_t)r);
	traceindent--;
	return r;
}

void AILCALL
AIL_set_sample_user_data(HSAMPLE S, U32 index, S32 value)
{
	traceindent++;
	tracein("AIL_set_sample_user_data(0x%X,%u,%d)\r\n", 3, traceptr(S), (uintptr_t)index, (uintptr_t)value);
	AIL_API_set_sample_user_data(S, index, value);
	traceindent--;
}

S32 AILCALL
AIL_sample_user_data(HSAMPLE S, U32 index)
{
	S32 r;

	traceindent++;
	tracein("AIL_sample_user_data(0x%X,%u)\r\n", 2, traceptr(S), (uintptr_t)index);
	r = AIL_API_sample_user_data(S, index);
	if (traced())
		traceresult(r);
	traceindent--;
	return r;
}

S32 AILCALL
AIL_active_sample_count(HDIGDRIVER dig)
{
	S32 r;

	traceindent++;
	tracein("AIL_active_sample_count(0x%X)\r\n", 1, traceptr(dig));
	r = AIL_API_active_sample_count(dig);
	if (traced())
		traceresult(r);
	traceindent--;
	return r;
}

S32 AILCALL
AIL_install_MDI_INI(HMDIDRIVER *mdi)
{
	S32 r;

	traceindent++;
	tracein("AIL_install_MDI_INI(0x%X)\r\n", 1, traceptr(mdi));
	r = AIL_API_install_MDI_INI(mdi);
	if (traced())
		traceresult(r);
	traceindent--;
	return r;
}

HMDIDRIVER AILCALL
AIL_install_MDI_driver_file(char *filename, IO_PARMS *IO)
{
	HMDIDRIVER r;

	traceindent++;
	tracein("AIL_install_MDI_driver_file(%s,0x%X)\r\n", 2, (uintptr_t)filename, traceptr(IO));
	r = (HMDIDRIVER)AIL_API_install_MDI_driver_file(filename, IO);
	if (traced())
		traceresulthex(traceptr(r));
	traceindent--;
	return r;
}

void AILCALL
AIL_uninstall_MDI_driver(HMDIDRIVER mdi)
{
	traceindent++;
	tracein("AIL_uninstall_MDI_driver(0x%X)\r\n", 1, traceptr(mdi));
	AIL_API_uninstall_MDI_driver((Xmidi*)mdi);
	traceindent--;
}

HSEQUENCE AILCALL
AIL_allocate_sequence_handle(HMDIDRIVER mdi)
{
	HSEQUENCE r;

	traceindent++;
	tracein("AIL_allocate_sequence_handle(0x%X)\r\n", 1, traceptr(mdi));
	r = AIL_API_allocate_sequence_handle((Xmidi*)mdi);
	if (traced())
		traceresulthex(traceptr(r));
	traceindent--;
	return r;
}

void AILCALL
AIL_release_sequence_handle(HSEQUENCE S)
{
	traceindent++;
	tracein("AIL_release_sequence_handle(0x%X)\r\n", 1, traceptr(S));
	AIL_API_release_sequence_handle(S);
	traceindent--;
}

S32 AILCALL
AIL_init_sequence(HSEQUENCE S, void *start, S32 sequence_num)
{
	S32 r;

	traceindent++;
	tracein("AIL_init_sequence(0x%X,0x%X,%d)\r\n", 3, traceptr(S), traceptr(start), (uintptr_t)sequence_num);
	r = AIL_API_init_sequence(S, start, sequence_num);
	if (traced())
		traceresult(r);
	traceindent--;
	return r;
}

void AILCALL
AIL_start_sequence(HSEQUENCE S)
{
	traceindent++;
	tracein("AIL_start_sequence(0x%X)\r\n", 1, traceptr(S));
	AIL_API_start_sequence(S);
	traceindent--;
}

void AILCALL
AIL_stop_sequence(HSEQUENCE S)
{
	traceindent++;
	tracein("AIL_stop_sequence(0x%X)\r\n", 1, traceptr(S));
	AIL_API_stop_sequence(S);
	traceindent--;
}

void AILCALL
AIL_resume_sequence(HSEQUENCE S)
{
	traceindent++;
	tracein("AIL_resume_sequence(0x%X)\r\n", 1, traceptr(S));
	AIL_API_resume_sequence(S);
	traceindent--;
}

void AILCALL
AIL_end_sequence(HSEQUENCE S)
{
	traceindent++;
	tracein("AIL_end_sequence(0x%X)\r\n", 1, traceptr(S));
	AIL_API_end_sequence(S);
	traceindent--;
}

void AILCALL
AIL_set_sequence_tempo(HSEQUENCE S, S32 tempo, S32 milliseconds)
{
	traceindent++;
	tracein("AIL_set_sequence_tempo(0x%X,%d,%d)\r\n", 3, traceptr(S), (uintptr_t)tempo, (uintptr_t)milliseconds);
	AIL_API_set_sequence_tempo(S, tempo, milliseconds);
	traceindent--;
}

void AILCALL
AIL_set_sequence_volume(HSEQUENCE S, S32 volume, S32 milliseconds)
{
	traceindent++;
	tracein("AIL_set_sequence_volume(0x%X,%d,%d)\r\n", 3, traceptr(S), (uintptr_t)volume, (uintptr_t)milliseconds);
	AIL_API_set_sequence_volume(S, volume, milliseconds);
	traceindent--;
}

void AILCALL
AIL_set_sequence_loop_count(HSEQUENCE S, S32 loop_count)
{
	traceindent++;
	tracein("AIL_set_sequence_loop_count(0x%X,%d)\r\n", 2, traceptr(S), (uintptr_t)loop_count);
	AIL_API_set_sequence_loop_count(S, loop_count);
	traceindent--;
}

U32 AILCALL
AIL_sequence_status(HSEQUENCE S)
{
	U32 r;

	traceindent++;
	tracein("AIL_sequence_status(0x%X)\r\n", 1, traceptr(S));
	r = AIL_API_sequence_status(S);
	if (traced())
		traceresult(r);
	traceindent--;
	return r;
}

S32 AILCALL
AIL_sequence_tempo(HSEQUENCE S)
{
	S32 r;

	traceindent++;
	tracein("AIL_sequence_tempo(0x%X)\r\n", 1, traceptr(S));
	r = AIL_API_sequence_tempo(S);
	if (traced())
		traceresult(r);
	traceindent--;
	return r;
}

S32 AILCALL
AIL_sequence_volume(HSEQUENCE S)
{
	S32 r;

	traceindent++;
	tracein("AIL_sequence_volume(0x%X)\r\n", 1, traceptr(S));
	r = AIL_API_sequence_volume(S);
	if (traced())
		traceresult(r);
	traceindent--;
	return r;
}

S32 AILCALL
AIL_sequence_loop_count(HSEQUENCE S)
{
	S32 r;

	traceindent++;
	tracein("AIL_sequence_loop_count(0x%X)\r\n", 1, traceptr(S));
	r = AIL_API_sequence_loop_count(S);
	if (traced())
		traceresult(r);
	traceindent--;
	return r;
}

void AILCALL
AIL_set_XMIDI_master_volume(Xmidi *mdi, S32 master_volume)
{
	traceindent++;
	tracein("AIL_set_XMIDI_master_volume(0x%X,%d)\r\n", 2, traceptr(mdi), (uintptr_t)master_volume);
	AIL_API_set_XMIDI_master_volume(mdi, master_volume);
	traceindent--;
}

S32 AILCALL
AIL_XMIDI_master_volume(Xmidi *mdi)
{
	S32 r;

	traceindent++;
	tracein("AIL_XMIDI_master_volume(0x%X)\r\n", 1, traceptr(mdi));
	r = AIL_API_XMIDI_master_volume(mdi);
	if (traced())
		traceresult(r);
	traceindent--;
	return r;
}

HMDIDRIVER AILCALL
AIL_install_MDI_driver_image(void *driver_image, S32 size, IO_PARMS *IO)
{
	HMDIDRIVER r;

	traceindent++;
	tracein("AIL_install_MDI_driver_image(0x%X,%u,0x%X)\r\n", 3, traceptr(driver_image), (uintptr_t)size, traceptr(IO));
	r = (HMDIDRIVER)AIL_API_install_MDI_driver_image(driver_image, size, IO);
	if (traced())
		traceresulthex(traceptr(r));
	traceindent--;
	return r;
}

S32 AILCALL
AIL_MDI_driver_type(HMDIDRIVER mdi)
{
	S32 r;

	traceindent++;
	tracein("AIL_MDI_driver_type(0x%X)\r\n", 1, traceptr(mdi));
	r = AIL_API_MDI_driver_type((Xmidi*)mdi);
	if (traced())
		traceresult(r);
	traceindent--;
	return r;
}

void AILCALL
AIL_set_GTL_filename_prefix(char *prefix)
{
	traceindent++;
	tracein("AIL_set_GTL_filename_prefix(%s)\r\n", 1, (uintptr_t)prefix);
	AIL_API_set_GTL_filename_prefix(prefix);
	traceindent--;
}

S32 AILCALL
AIL_timbre_status(Xmidi *mdi, S32 bank, S32 patch)
{
	S32 r;

	traceindent++;
	tracein("AIL_timbre_status(0x%X,%d,%d)\r\n", 3, traceptr(mdi), (uintptr_t)bank, (uintptr_t)patch);
	r = AIL_API_timbre_status(mdi, bank, patch);
	if (traced())
		traceresult(r);
	traceindent--;
	return r;
}

S32 AILCALL
AIL_install_timbre(Xmidi *mdi, S32 bank, S32 patch)
{
	S32 r;

	traceindent++;
	tracein("AIL_install_timbre(0x%X,%d,%d)\r\n", 3, traceptr(mdi), (uintptr_t)bank, (uintptr_t)patch);
	r = AIL_API_install_timbre(mdi, bank, patch);
	if (traced())
		traceresult(r);
	traceindent--;
	return r;
}

void AILCALL
AIL_protect_timbre(Xmidi *mdi, S32 bank, S32 patch)
{
	traceindent++;
	tracein("AIL_protect_timbre(0x%X,%d,%d)\r\n", 3, traceptr(mdi), (uintptr_t)bank, (uintptr_t)patch);
	AIL_API_protect_timbre(mdi, bank, patch);
	traceindent--;
}

void AILCALL
AIL_unprotect_timbre(Xmidi *mdi, S32 bank, S32 patch)
{
	traceindent++;
	tracein("AIL_unprotect_timbre(0x%X,%d,%d)\r\n", 3, traceptr(mdi), (uintptr_t)bank, (uintptr_t)patch);
	AIL_API_unprotect_timbre(mdi, bank, patch);
	traceindent--;
}

S32 AILCALL
AIL_active_sequence_count(Xmidi *mdi)
{
	S32 r;

	traceindent++;
	tracein("AIL_active_sequence_count(0x%X)\r\n", 1, traceptr(mdi));
	r = AIL_API_active_sequence_count(mdi);
	if (traced())
		traceresult(r);
	traceindent--;
	return r;
}

S32 AILCALL
AIL_controller_value(HSEQUENCE S, S32 channel, S32 controller_num)
{
	S32 r;

	traceindent++;
	tracein("AIL_controller_value(0x%X,%d,%d)\r\n", 3, traceptr(S), (uintptr_t)channel, (uintptr_t)controller_num);
	r = AIL_API_controller_value(S, channel, controller_num);
	if (traced())
		traceresult(r);
	traceindent--;
	return r;
}

S32 AILCALL
AIL_channel_notes(HSEQUENCE S, S32 channel)
{
	S32 r;

	traceindent++;
	tracein("AIL_channel_notes(0x%X,%d)\r\n", 2, traceptr(S), (uintptr_t)channel);
	r = AIL_API_channel_notes(S, channel);
	if (traced())
		traceresult(r);
	traceindent--;
	return r;
}

/*
 * AIL_sequence_position traces the measure and the beat after the call,
 * from 1, as mssapi.asm's does. FIXED: the assembly reads them at
 * measure and beat where they are NULL: the C prints 0 for a NULL one.
 */
void AILCALL
AIL_sequence_position(HSEQUENCE S, S32 *beat, S32 *measure)
{
	char buf[Tracebuf];
	uintptr_t a[2];

	traceindent++;
	tracein("AIL_sequence_position(0x%X,0x%X,0x%X)\r\n", 3, traceptr(S), traceptr(beat), traceptr(measure));
	AIL_API_sequence_position(S, beat, measure);
	if (traced()) {
		traceroom();
		a[0] = measure != NULL ? (U32)*measure + 1 : 0;
		a[1] = beat != NULL ? (U32)*beat + 1 : 0;
		msssprintf(buf, "Result = %d:%d\r\n", 2, a);
		traceputs(buf);
	}
	traceindent--;
}

void AILCALL
AIL_branch_index(HSEQUENCE S, U32 marker)
{
	traceindent++;
	tracein("AIL_branch_index(0x%X,%u)\r\n", 2, traceptr(S), (uintptr_t)marker);
	AIL_API_branch_index(S, marker);
	traceindent--;
}

AILPREFIXCB AILCALL
AIL_register_prefix_callback(HSEQUENCE S, AILPREFIXCB callback)
{
	AILPREFIXCB r;

	traceindent++;
	tracein("AIL_register_prefix_callback(0x%X,0x%X)\r\n", 2, traceptr(S), (uintptr_t)(U32)(uintptr_t)callback);
	r = AIL_API_register_prefix_callback(S, callback);
	if (traced())
		traceresulthex((U32)(uintptr_t)r);
	traceindent--;
	return r;
}

AILTRIGGERCB AILCALL
AIL_register_trigger_callback(HSEQUENCE S, AILTRIGGERCB callback)
{
	AILTRIGGERCB r;

	traceindent++;
	tracein("AIL_register_trigger_callback(0x%X,0x%X)\r\n", 2, traceptr(S), (uintptr_t)(U32)(uintptr_t)callback);
	r = AIL_API_register_trigger_callback(S, callback);
	if (traced())
		traceresulthex((U32)(uintptr_t)r);
	traceindent--;
	return r;
}

AILSEQUENCECB AILCALL
AIL_register_sequence_callback(HSEQUENCE S, AILSEQUENCECB callback)
{
	AILSEQUENCECB r;

	traceindent++;
	tracein("AIL_register_sequence_callback(0x%X,0x%X)\r\n", 2, traceptr(S), (uintptr_t)(U32)(uintptr_t)callback);
	r = AIL_API_register_sequence_callback(S, callback);
	if (traced())
		traceresulthex((U32)(uintptr_t)r);
	traceindent--;
	return r;
}

AILBEATCB AILCALL
AIL_register_beat_callback(HSEQUENCE S, AILBEATCB callback)
{
	AILBEATCB r;

	traceindent++;
	tracein("AIL_register_beat_callback(0x%X,0x%X)\r\n", 2, traceptr(S), (uintptr_t)(U32)(uintptr_t)callback);
	r = AIL_API_register_beat_callback(S, callback);
	if (traced())
		traceresulthex((U32)(uintptr_t)r);
	traceindent--;
	return r;
}

AILEVENTCB AILCALL
AIL_register_event_callback(Xmidi *mdi, AILEVENTCB callback)
{
	AILEVENTCB r;

	traceindent++;
	tracein("AIL_register_event_callback(0x%X,0x%X)\r\n", 2, traceptr(mdi), (uintptr_t)(U32)(uintptr_t)callback);
	r = AIL_API_register_event_callback(mdi, callback);
	if (traced())
		traceresulthex((U32)(uintptr_t)r);
	traceindent--;
	return r;
}

AILTIMBRECB AILCALL
AIL_register_timbre_callback(Xmidi *mdi, AILTIMBRECB callback)
{
	AILTIMBRECB r;

	traceindent++;
	tracein("AIL_register_timbre_callback(0x%X,0x%X)\r\n", 2, traceptr(mdi), (uintptr_t)(U32)(uintptr_t)callback);
	r = AIL_API_register_timbre_callback(mdi, callback);
	if (traced())
		traceresulthex((U32)(uintptr_t)r);
	traceindent--;
	return r;
}

void AILCALL
AIL_set_sequence_user_data(HSEQUENCE S, U32 index, S32 value)
{
	traceindent++;
	tracein("AIL_set_sequence_user_data(0x%X,%u,%d)\r\n", 3, traceptr(S), (uintptr_t)index, (uintptr_t)value);
	AIL_API_set_sequence_user_data(S, index, value);
	traceindent--;
}

S32 AILCALL
AIL_sequence_user_data(HSEQUENCE S, U32 index)
{
	S32 r;

	traceindent++;
	tracein("AIL_sequence_user_data(0x%X,%u)\r\n", 2, traceptr(S), (uintptr_t)index);
	r = AIL_API_sequence_user_data(S, index);
	if (traced())
		traceresult(r);
	traceindent--;
	return r;
}

void AILCALL
AIL_register_ICA_array(HSEQUENCE S, U8 *array)
{
	traceindent++;
	tracein("AIL_register_ICA_array(0x%X,0x%X)\r\n", 2, traceptr(S), traceptr(array));
	AIL_API_register_ICA_array(S, array);
	traceindent--;
}

S32 AILCALL
AIL_lock_channel(Xmidi *mdi)
{
	S32 r;

	traceindent++;
	tracein("AIL_lock_channel(0x%X)\r\n", 1, traceptr(mdi));
	r = AIL_API_lock_channel(mdi);
	if (traced())
		traceresult(r);
	traceindent--;
	return r;
}

void AILCALL
AIL_release_channel(Xmidi *mdi, S32 channel)
{
	traceindent++;
	tracein("AIL_release_channel(0x%X,%d)\r\n", 2, traceptr(mdi), (uintptr_t)channel);
	AIL_API_release_channel(mdi, channel);
	traceindent--;
}

void AILCALL
AIL_map_sequence_channel(HSEQUENCE S, S32 seq_channel, S32 phys_channel)
{
	traceindent++;
	tracein("AIL_map_sequence_channel(0x%X,%d,%d)\r\n", 3, traceptr(S), (uintptr_t)seq_channel, (uintptr_t)phys_channel);
	AIL_API_map_sequence_channel(S, seq_channel, phys_channel);
	traceindent--;
}

S32 AILCALL
AIL_true_sequence_channel(HSEQUENCE S, S32 channel)
{
	S32 r;

	traceindent++;
	tracein("AIL_true_sequence_channel(0x%X,%d)\r\n", 2, traceptr(S), (uintptr_t)channel);
	r = AIL_API_true_sequence_channel(S, channel);
	if (traced())
		traceresult(r);
	traceindent--;
	return r;
}

void AILCALL
AIL_send_channel_voice_message(Xmidi *mdi, HSEQUENCE S, S32 status, S32 data_1, S32 data_2)
{
	traceindent++;
	tracein("AIL_send_channel_voice_message(0x%X,0x%X,0x%X,0x%X,0x%X)\r\n", 5, traceptr(mdi), traceptr(S), (uintptr_t)status, (uintptr_t)data_1, (uintptr_t)data_2);
	AIL_API_send_channel_voice_message(mdi, S, status, data_1, data_2);
	traceindent--;
}

void AILCALL
AIL_send_sysex_message(Xmidi *mdi, void *buffer)
{
	traceindent++;
	tracein("AIL_send_sysex_message(0x%X,0x%X)\r\n", 2, traceptr(mdi), traceptr(buffer));
	AIL_API_send_sysex_message(mdi, buffer);
	traceindent--;
}

HWAVESYNTH AILCALL
AIL_create_wave_synthesizer(HDIGDRIVER dig, HMDIDRIVER mdi, void *wave_lib, S32 polyphony)
{
	HWAVESYNTH r;

	traceindent++;
	tracein("AIL_create_wave_synthesizer(0x%X,0x%X,0x%X,%d)\r\n", 4, traceptr(dig), traceptr(mdi), traceptr(wave_lib), (uintptr_t)polyphony);
	r = AIL_API_create_wave_synthesizer(dig, (Xmidi*)mdi, wave_lib, polyphony);
	if (traced())
		traceresulthex(traceptr(r));
	traceindent--;
	return r;
}

void AILCALL
AIL_destroy_wave_synthesizer(HWAVESYNTH W)
{
	traceindent++;
	tracein("AIL_destroy_wave_synthesizer(0x%X)\r\n", 1, traceptr(W));
	AIL_API_destroy_wave_synthesizer(W);
	traceindent--;
}

S32 AILCALL
AIL_install_DIG_INI(HDIGDRIVER *dig)
{
	S32 r;

	traceindent++;
	tracein("AIL_install_DIG_INI(0x%X)\r\n", 1, traceptr(dig));
	r = AIL_API_install_DIG_INI(dig);
	if (traced())
		traceresult(r);
	traceindent--;
	return r;
}

HDIGDRIVER AILCALL
AIL_install_DIG_driver_file(char *filename, IO_PARMS *IO)
{
	HDIGDRIVER r;

	traceindent++;
	tracein("AIL_install_DIG_driver_file(%s,0x%X)\r\n", 2, (uintptr_t)filename, traceptr(IO));
	r = AIL_API_install_DIG_driver_file(filename, IO);
	if (traced())
		traceresulthex(traceptr(r));
	traceindent--;
	return r;
}

void AILCALL
AIL_uninstall_DIG_driver(HDIGDRIVER dig)
{
	traceindent++;
	tracein("AIL_uninstall_DIG_driver(0x%X)\r\n", 1, traceptr(dig));
	AIL_API_uninstall_DIG_driver(dig);
	traceindent--;
}

HSAMPLE AILCALL
AIL_allocate_sample_handle(HDIGDRIVER dig)
{
	HSAMPLE r;

	traceindent++;
	tracein("AIL_allocate_sample_handle(0x%X)\r\n", 1, traceptr(dig));
	r = AIL_API_allocate_sample_handle(dig);
	if (traced())
		traceresulthex(traceptr(r));
	traceindent--;
	return r;
}

HSAMPLE AILCALL
AIL_allocate_file_sample(HDIGDRIVER dig, void *file_image, S32 block)
{
	HSAMPLE r;

	traceindent++;
	tracein("AIL_allocate_file_sample(0x%X,0x%X,%d)\r\n", 3, traceptr(dig), traceptr(file_image), (uintptr_t)block);
	r = AIL_API_allocate_file_sample(dig, file_image, block);
	if (traced())
		traceresulthex(traceptr(r));
	traceindent--;
	return r;
}

void AILCALL
AIL_release_sample_handle(HSAMPLE S)
{
	traceindent++;
	tracein("AIL_release_sample_handle(0x%X)\r\n", 1, traceptr(S));
	AIL_API_release_sample_handle(S);
	traceindent--;
}

void AILCALL
AIL_init_sample(HSAMPLE S)
{
	traceindent++;
	tracein("AIL_init_sample(0x%X)\r\n", 1, traceptr(S));
	AIL_API_init_sample(S);
	traceindent--;
}

S32 AILCALL
AIL_set_sample_file(HSAMPLE S, void *file_image, S32 block)
{
	S32 r;

	traceindent++;
	tracein("AIL_set_sample_file(0x%X,0x%X,%d)\r\n", 3, traceptr(S), traceptr(file_image), (uintptr_t)block);
	r = AIL_API_set_sample_file(S, file_image, block);
	if (traced())
		traceresult(r);
	traceindent--;
	return r;
}

void AILCALL
AIL_set_sample_adpcm_block_size(HSAMPLE S, U32 blocksize)
{
	traceindent++;
	tracein("AIL_set_sample_adpcm_block_size(0x%X,%u)\n", 2, traceptr(S), (uintptr_t)blocksize);
	AIL_API_set_sample_adpcm_block_size(S, blocksize);
	traceindent--;
}

void AILCALL
AIL_set_sample_address(HSAMPLE S, void *start, U32 len)
{
	traceindent++;
	tracein("AIL_set_sample_address(0x%X,0x%X,%u)\r\n", 3, traceptr(S), traceptr(start), (uintptr_t)len);
	AIL_API_set_sample_address(S, start, len);
	traceindent--;
}

void AILCALL
AIL_set_sample_type(HSAMPLE S, S32 format, U32 flags)
{
	traceindent++;
	tracein("AIL_set_sample_type(0x%X,%d,%u)\r\n", 3, traceptr(S), (uintptr_t)format, (uintptr_t)flags);
	AIL_API_set_sample_type(S, format, flags);
	traceindent--;
}

void AILCALL
AIL_start_sample(HSAMPLE S)
{
	traceindent++;
	tracein("AIL_start_sample(0x%X)\r\n", 1, traceptr(S));
	AIL_API_start_sample(S);
	traceindent--;
}

void AILCALL
AIL_stop_sample(HSAMPLE S)
{
	traceindent++;
	tracein("AIL_stop_sample(0x%X)\r\n", 1, traceptr(S));
	AIL_API_stop_sample(S);
	traceindent--;
}

void AILCALL
AIL_resume_sample(HSAMPLE S)
{
	traceindent++;
	tracein("AIL_resume_sample(0x%X)\r\n", 1, traceptr(S));
	AIL_API_resume_sample(S);
	traceindent--;
}

void AILCALL
AIL_end_sample(HSAMPLE S)
{
	traceindent++;
	tracein("AIL_end_sample(0x%X)\r\n", 1, traceptr(S));
	AIL_API_end_sample(S);
	traceindent--;
}

void AILCALL
AIL_set_sample_playback_rate(HSAMPLE S, S32 playback_rate)
{
	traceindent++;
	tracein("AIL_set_sample_playback_rate(0x%X,%d)\r\n", 2, traceptr(S), (uintptr_t)playback_rate);
	AIL_API_set_sample_playback_rate(S, playback_rate);
	traceindent--;
}

void AILCALL
AIL_set_sample_volume(HSAMPLE S, S32 volume)
{
	traceindent++;
	tracein("AIL_set_sample_volume(0x%X,%d)\r\n", 2, traceptr(S), (uintptr_t)volume);
	AIL_API_set_sample_volume(S, volume);
	traceindent--;
}

void AILCALL
AIL_set_sample_pan(HSAMPLE S, S32 pan)
{
	traceindent++;
	tracein("AIL_set_sample_pan(0x%X,%d)\r\n", 2, traceptr(S), (uintptr_t)pan);
	AIL_API_set_sample_pan(S, pan);
	traceindent--;
}

void AILCALL
AIL_set_sample_loop_count(HSAMPLE S, S32 loop_count)
{
	traceindent++;
	tracein("AIL_set_sample_loop_count(0x%X,%d)\r\n", 2, traceptr(S), (uintptr_t)loop_count);
	AIL_API_set_sample_loop_count(S, loop_count);
	traceindent--;
}

void AILCALL
AIL_set_sample_loop_block(HSAMPLE S, S32 loop_start_offset, S32 loop_end_offset)
{
	traceindent++;
	tracein("AIL_set_sample_loop_block(0x%lX,%ld,%ld)\r\n", 3, traceptr(S), (uintptr_t)loop_start_offset, (uintptr_t)loop_end_offset);
	AIL_API_set_sample_loop_block(S, loop_start_offset, loop_end_offset);
	traceindent--;
}

U32 AILCALL
AIL_sample_status(HSAMPLE S)
{
	U32 r;

	traceindent++;
	tracein("AIL_sample_status(0x%X)\r\n", 1, traceptr(S));
	r = AIL_API_sample_status(S);
	if (traced())
		traceresult(r);
	traceindent--;
	return r;
}

S32 AILCALL
AIL_sample_playback_rate(HSAMPLE S)
{
	S32 r;

	traceindent++;
	tracein("AIL_sample_playback_rate(0x%X)\r\n", 1, traceptr(S));
	r = AIL_API_sample_playback_rate(S);
	if (traced())
		traceresult(r);
	traceindent--;
	return r;
}

S32 AILCALL
AIL_sample_volume(HSAMPLE S)
{
	S32 r;

	traceindent++;
	tracein("AIL_sample_volume(0x%X)\r\n", 1, traceptr(S));
	r = AIL_API_sample_volume(S);
	if (traced())
		traceresult(r);
	traceindent--;
	return r;
}
