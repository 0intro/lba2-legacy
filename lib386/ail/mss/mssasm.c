#include <stdint.h>
#include <string.h>
#include <ail/mss.h>
#include <ail/mssdig.h>
#include <ail/mssdos.h>
#include <ail/mssint.h>

enum
{
	Free = 0,	/* a timer's status */
	Stopped = 1,
	Running = 2,
	Bios = 15,	/* the BIOS's timer, which IRQ 0 served at 18.2 hertz before MSS */
	Biosperiod = 54925,	/* its period, in microseconds */
	Second = 1000000,	/* in microseconds */
};

/*
 * mssasm.asm's _DATA at Ld0f40: the timers, a handle 4 times one's
 * number. The DOS vectors and the handler's stack after them stay with
 * the port.
 */
AILTIMERCB	timercallback[16];
S32	timerstatus[16];
U32	timerelapsed[16];
U32	timerperiod[16];
U32	timerpending[16];
U32	timeruser[16];
U32	timerticks;
U32	timerlastms;
U32	timerbasems;
U32	timerlast;
U32	pitdivisor;
U32	pitperiod;
U32	timerdepth;
S32	timerlocks;

/* pantable is mssasm.asm Ld1b0c */
const U8	pantable[128] = {
	0, 2, 4, 6, 8, 10, 12, 14, 16, 18, 20, 22, 24, 26, 28, 30,
	32, 34, 36, 38, 40, 42, 44, 46, 48, 50, 52, 54, 56, 58, 60, 62,
	64, 66, 68, 70, 72, 74, 76, 78, 80, 82, 84, 86, 88, 90, 92, 94,
	96, 98, 100, 102, 104, 106, 108, 110, 112, 114, 116, 118, 120, 122, 124, 128,
	128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128,
	128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128,
	128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128,
	128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128, 128,
};

/* AIL_lock is mssasm.asm L8c250, mssapi.asm L79770's: the timers' callbacks held */
void
AIL_lock(void)
{
	timerlocks++;
}

/* AIL_unlock is mssasm.asm L8c250+7, mssapi.asm L79760's: the timers' callbacks let go */
void
AIL_unlock(void)
{
	timerlocks--;
}

/*
 * timerms is mssasm.asm L8c25e: MSS's clock in milliseconds, from the
 * interrupts at the PIT's period and its count in the period begun, the
 * last it gave at least. Under Windows it asked Windows' timer (VTD).
 */
U32
timerms(void)
{
	U32 ticks, count, d, ms;
	uint64_t q;

	do {
		ticks = timerticks;
		count = msspitcount() & 0xffff;
	} while (ticks != timerticks);
	ms = 0;
	if (count != 0) {
		d = pitdivisor;
		if (d == 0)
			d = 0x10000;
		d = d >= count ? d - count : 0;
		ms = 1000 * d / 1193181;
	}
	/*
	 * FIXED: LBA2.DOS divides by 1000 in one div, which faults where the
	 * quotient passes 32 bits, past 4294967 seconds of the timers, 49.7
	 * days of the game's 200 Hz timer. The assembly, in two steps at
	 * L8ce7e, and the C keep its low 32 bits.
	 */
	q = (uint64_t)pitperiod * ticks / 1000;
	ms += (U32)q + timerbasems;
	if (ms < timerlastms)
		ms = timerlastms;
	timerlastms = ms;
	return ms;
}

/* timerreset is mssasm.asm L8c2f4: the clock's base at its time, once it runs */
static void
timerreset(void)
{
	U32 ms;

	if (timerlastms == 0)
		return;
	ms = timerms();
	timerticks = 0;
	timerbasems = ms;
}

/*
 * msstick is mssasm.asm L8c312, IRQ 0's handler: the time since the last
 * interrupt added to each timer running, and the callbacks due called,
 * except while AIL_lock holds them or an interrupt's run. On DOS the
 * BIOS's timer, the last, chained to the handler MSS took IRQ 0 from.
 */
void
msstick(void)
{
	U32 now, us, t;
	int i;

	timerticks++;
	if (timerdepth != 0)
		return;
	timerdepth++;
	now = timerticks;
	if (timerlast == 0) {
		us = pitperiod;
		timerlast = now;
	} else {
		us = (now - timerlast) * pitperiod;
		timerlast = now;
		if (us >= Second)
			us = Second;
	}
	for (i = 0; i < 16; i++) {
		if (timerstatus[i] != Running)
			continue;
		/* FIXED: a period of 0 holds the assembly in its loop for ever: the C skips the timer. */
		if (timerperiod[i] == 0)
			continue;
		t = timerelapsed[i] + us;
		while (t >= timerperiod[i]) {
			t -= timerperiod[i];
			timerpending[i]++;
		}
		timerelapsed[i] = t;
	}
	if (timerlocks <= 0)
		for (i = 0; i < Bios; i++)
			while (timerpending[i] != 0) {
				timerpending[i]--;
				/* FIXED: a callback of NULL calls the assembly's address 0: the C skips it. */
				if (timercallback[i] != NULL)
					timercallback[i](timeruser[i]);
			}
	if (timerpending[Bios] != 0)
		timerpending[Bios]--;
	timerdepth--;
}

/* pitset is mssasm.asm L8c4b5: the PIT's channel 0 set to divisor, the interrupts held */
static void
pitset(U32 divisor)
{
	U32 flags;

	flags = mssdisable();
	pitdivisor = divisor;
	msspit(divisor & 0xffff);
	mssrestore(flags);
}

/* pitrate is mssasm.asm L8c4df: the PIT at a period of us microseconds, the BIOS's from its own */
static void
pitrate(U32 us)
{
	U32 d;

	d = 0;
	if (us < Biosperiod)
		d = us * 10000 / 8380;
	pitset(d);
}

/*
 * timerpace is mssasm.asm L8c50e: the PIT at the period of the fastest
 * timer taken, the timers' time and the clock's base begun again where
 * it changed.
 */
static void
timerpace(void)
{
	U32 fastest;
	int i;

	AIL_lock();
	fastest = 0xffffffff;
	for (i = 0; i < 16; i++)
		if (timerstatus[i] != Free && timerperiod[i] < fastest)
			fastest = timerperiod[i];
	if (fastest != pitperiod) {
		pitperiod = fastest;
		pitrate(fastest);
		memset(timerelapsed, 0, sizeof timerelapsed);
		timerreset();
	}
	AIL_unlock();
}

/*
 * timerlock is mssasm.asm L8ce59: the timers' data locked for the
 * interrupt, and on DOS its code too.
 */
static void
timerlock(void)
{
	AIL_vmm_lock_range(timercallback, (void*)pantable);
}

/*
 * timerinit is mssasm.asm's after L8c50e: the timers cleared and IRQ 0
 * taken, the BIOS's timer the last one, running at 18.2 hertz. On DOS
 * it found Windows' timer and kept the BIOS's handler.
 */
void
timerinit(void)
{
	U32 flags;

	flags = mssdisable();
	timerlock();
	timerdepth = 0;
	timerlocks = 0;
	pitperiod = 0xffffffff;
	memset(timerstatus, 0, sizeof timerstatus);
	memset(timerelapsed, 0, sizeof timerelapsed);
	memset(timerperiod, 0, sizeof timerperiod);
	memset(timerpending, 0, sizeof timerpending);
	mssirq0(1);
	timerstatus[Bios] = Running;
	AIL_set_timer_period(4*Bios, Biosperiod);
	mssrestore(flags);
}

/* timerdone is mssasm.asm L8c68a: the PIT and IRQ 0 the BIOS's again */
void
timerdone(void)
{
	U32 flags;

	flags = mssdisable();
	pitset(0);
	mssirq0(0);
	mssrestore(flags);
}

/*
 * AIL_API_get_real_vect is mssasm.asm's, which read an interrupt's
 * real-mode vector on DOS: the host's 0.
 */
U32
AIL_API_get_real_vect(U32 vectnum)
{
	(void)vectnum;
	return 0;
}

/* AIL_API_set_real_vect is mssasm.asm's, which set a real-mode vector on DOS: the host returns */
void
AIL_API_set_real_vect(U32 vectnum, U32 real_ptr)
{
	(void)vectnum;
	(void)real_ptr;
}

/*
 * AIL_API_set_USE16_ISR is mssasm.asm's, which gave an IRQ a handler in
 * real mode that called a 16-bit one on DOS: the host returns.
 */
void
AIL_API_set_USE16_ISR(S32 IRQ, U32 real_base, U32 ISR_offset)
{
	(void)IRQ;
	(void)real_base;
	(void)ISR_offset;
}

/* AIL_API_restore_USE16_ISR is mssasm.asm's, which gave the IRQ its handler back on DOS: the host returns */
void
AIL_API_restore_USE16_ISR(S32 IRQ)
{
	(void)IRQ;
}

/*
 * AIL_API_call_driver is mssasm.asm's, which called the driver in real
 * mode through int 66h: the port's driver of drvr's image called with
 * the request fn, the driver's number in BX and in's other registers,
 * the others 0, its answer copied to out. It gives AX.
 */
S32
AIL_API_call_driver(Aildriver *drvr, S32 fn, VDI_CALL *in, VDI_CALL *out)
{
	Digdriver *d;
	VDI_CALL r;

	AIL_lock();
	d = drvr->buf;
	r.AX = fn;
	r.BX = d->hdr.driver_num;
	r.CX = 0;
	r.DX = 0;
	r.SI = 0;
	r.DI = 0;
	if (in != NULL) {
		r.CX = in->CX;
		r.DX = in->DX;
		r.SI = in->SI;
		r.DI = in->DI;
	}
	d->call(d, &r);
	if (out != NULL)
		*out = r;
	AIL_unlock();
	return r.AX;
}

/* AIL_background is mssasm.asm L8cb01: the timers' interrupts in progress */
S32
AIL_background(void)
{
	return timerdepth;
}

/* AIL_API_register_timer is mssasm.asm's: a free timer, stopped, its callback set, or -1 */
HTIMER
AIL_API_register_timer(AILTIMERCB callback)
{
	int i;

	AIL_lock();
	for (i = 0; i < Bios; i++)
		if (timerstatus[i] == Free)
			break;
	if (i == Bios) {
		AIL_unlock();
		return -1;
	}
	timerstatus[i] = Stopped;
	timercallback[i] = callback;
	AIL_unlock();
	return 4*i;
}

/*
 * The timer of the handle t, or -1. FIXED: a handle other than those
 * register gives, past 60 or off a multiple of 4, has the assembly
 * write past its tables or across their longs: the C ignores it.
 */
static int
timerof(HTIMER t)
{
	if (t < 0 || t > 4*Bios || t % 4 != 0)
		return -1;
	return t / 4;
}

/*
 * AIL_API_set_timer_user is mssasm.asm's: the value t's callback takes,
 * the old one given. For a timer of -1 the assembly gives what EAX held,
 * the C 0.
 */
U32
AIL_API_set_timer_user(HTIMER t, U32 user)
{
	U32 old;
	int i;

	AIL_lock();
	old = 0;
	i = timerof(t);
	if (i != -1) {
		old = timeruser[i];
		timeruser[i] = user;
	}
	AIL_unlock();
	return old;
}

/* AIL_API_release_timer_handle is mssasm.asm's: t free again */
void
AIL_API_release_timer_handle(HTIMER t)
{
	int i;

	AIL_lock();
	i = timerof(t);
	if (i != -1)
		timerstatus[i] = Free;
	AIL_unlock();
}

/* AIL_API_release_all_timers is mssasm.asm's: every timer free again but the BIOS's */
void
AIL_API_release_all_timers(void)
{
	HTIMER t;

	AIL_lock();
	for (t = 4*(Bios-1); t >= 0; t -= 4)
		AIL_release_timer_handle(t);
	AIL_unlock();
}

/* AIL_API_start_timer is mssasm.asm's: t running, where it was stopped */
void
AIL_API_start_timer(HTIMER t)
{
	int i;

	AIL_lock();
	i = timerof(t);
	if (i != -1 && timerstatus[i] == Stopped)
		timerstatus[i] = Running;
	AIL_unlock();
}

/* AIL_API_start_all_timers is mssasm.asm's: every timer running but the BIOS's */
void
AIL_API_start_all_timers(void)
{
	HTIMER t;

	AIL_lock();
	for (t = 4*(Bios-1); t >= 0; t -= 4)
		AIL_start_timer(t);
	AIL_unlock();
}

/* AIL_API_stop_timer is mssasm.asm's: t stopped, where it was running */
void
AIL_API_stop_timer(HTIMER t)
{
	int i;

	AIL_lock();
	i = timerof(t);
	if (i != -1 && timerstatus[i] == Running)
		timerstatus[i] = Stopped;
	AIL_unlock();
}

/* AIL_API_stop_all_timers is mssasm.asm's: every timer stopped but the BIOS's */
void
AIL_API_stop_all_timers(void)
{
	HTIMER t;

	AIL_lock();
	for (t = 4*(Bios-1); t >= 0; t -= 4)
		AIL_stop_timer(t);
	AIL_unlock();
}

/*
 * AIL_API_set_timer_period is mssasm.asm's: t's period, its time begun
 * again, and the PIT at the fastest timer's.
 */
void
AIL_API_set_timer_period(HTIMER t, U32 microseconds)
{
	int i;

	AIL_lock();
	i = timerof(t);
	if (i != -1) {
		timerperiod[i] = microseconds;
		timerelapsed[i] = 0;
	}
	timerpace();
	AIL_unlock();
}

/*
 * AIL_API_set_timer_frequency is mssasm.asm's: t's period at hertz
 * times a second. FIXED: the assembly's division faults for 0 hertz:
 * the C sets a period of 0.
 */
void
AIL_API_set_timer_frequency(HTIMER t, U32 hertz)
{
	AIL_lock();
	AIL_set_timer_period(t, hertz == 0 ? 0 : Second / hertz);
	AIL_unlock();
}

/*
 * AIL_API_set_timer_divisor is mssasm.asm's: t's period as the PIT's
 * at the divisor, the BIOS's for 0.
 */
void
AIL_API_set_timer_divisor(HTIMER t, U32 PIT_divisor)
{
	U32 us;

	AIL_lock();
	if (PIT_divisor == 0)
		us = Biosperiod;
	else
		us = (U32)((uint64_t)PIT_divisor * 10000 / 11932);
	AIL_set_timer_period(t, us);
	AIL_unlock();
}

/* AIL_API_interrupt_divisor is mssasm.asm's: the PIT's divisor */
S32
AIL_API_interrupt_divisor(void)
{
	return pitdivisor;
}
