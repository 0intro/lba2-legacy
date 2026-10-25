#ifndef REPLAY
#define _GNU_SOURCE
#endif
#include <stddef.h>
#include <stdint.h>
#ifndef REPLAY
#include <signal.h>
#include <string.h>
#include <ucontext.h>
#endif
#include "abi.h"
#include "asmoracle.h"

/*
 * The image's port I/O, its CLI and STI and its software interrupts,
 * which fault in a process, done for a test: from faulton to faultoff,
 * a SIGSEGV handler decodes the instruction that faulted (IN or OUT of
 * a byte at an immediate port or at DX, CLI, STI or INT), does it
 * through the test's functions, and goes on past it, as lba1's oracle
 * did for the drivers. An INT hands the test the registers and the
 * flags, which it may change. Any other fault goes to the handler
 * before. The handler runs on a stack of its own: an interrupt handler
 * of the image runs on a small stack of the image's data.
 */

#ifndef REPLAY
enum
{
	Stack = 1<<16,	/* the bytes of the handler's stack */
};

static void	(*faultout)(uint32_t, uint32_t);
static uint32_t	(*faultin)(uint32_t);
static void	(*faultint)(int, Regs*, uint32_t*);
static struct sigaction	oldsegv;
static uint8_t	faultstack[Stack];

static void
onfault(int sig, siginfo_t *si, void *ctx)
{
	ucontext_t *uc;
	greg_t *g;
	uint8_t *ip;
	uint32_t flags;
	Regs r;

	(void)si;
	uc = ctx;
	g = uc->uc_mcontext.gregs;
	ip = (uint8_t*)(uintptr_t)g[REG_EIP];
	switch (ip[0]) {
	case 0xfa:	/* cli */
	case 0xfb:	/* sti */
		g[REG_EIP] += 1;
		return;
	case 0xe4:	/* in al, imm8 */
		g[REG_EAX] = (g[REG_EAX] & ~0xff) | (faultin(ip[1]) & 0xff);
		g[REG_EIP] += 2;
		return;
	case 0xe6:	/* out imm8, al */
		faultout(ip[1], g[REG_EAX] & 0xff);
		g[REG_EIP] += 2;
		return;
	case 0xec:	/* in al, dx */
		g[REG_EAX] = (g[REG_EAX] & ~0xff) | (faultin(g[REG_EDX] & 0xffff) & 0xff);
		g[REG_EIP] += 1;
		return;
	case 0xee:	/* out dx, al */
		faultout(g[REG_EDX] & 0xffff, g[REG_EAX] & 0xff);
		g[REG_EIP] += 1;
		return;
	case 0xcd:	/* int imm8 */
		if (faultint == NULL)
			break;
		r.eax = g[REG_EAX];
		r.ebx = g[REG_EBX];
		r.ecx = g[REG_ECX];
		r.edx = g[REG_EDX];
		r.esi = g[REG_ESI];
		r.edi = g[REG_EDI];
		r.ebp = g[REG_EBP];
		flags = g[REG_EFL];
		faultint(ip[1], &r, &flags);
		g[REG_EAX] = r.eax;
		g[REG_EBX] = r.ebx;
		g[REG_ECX] = r.ecx;
		g[REG_EDX] = r.edx;
		g[REG_ESI] = r.esi;
		g[REG_EDI] = r.edi;
		g[REG_EBP] = r.ebp;
		g[REG_EFL] = flags;
		g[REG_EIP] += 2;
		return;
	}
	sigaction(sig, &oldsegv, NULL);
}

/*
 * The image's port I/O through out and in, its CLI and STI done, and
 * its INTs through intr where given, until faultoff.
 */
void
faulton(void (*out)(uint32_t port, uint32_t v), uint32_t (*in)(uint32_t port), void (*intr)(int n, Regs *r, uint32_t *flags))
{
	struct sigaction sa;
	stack_t ss;

	faultout = out;
	faultin = in;
	faultint = intr;
	ss.ss_sp = faultstack;
	ss.ss_size = sizeof faultstack;
	ss.ss_flags = 0;
	sigaltstack(&ss, NULL);
	memset(&sa, 0, sizeof sa);
	sa.sa_sigaction = onfault;
	sa.sa_flags = SA_SIGINFO|SA_ONSTACK;
	sigemptyset(&sa.sa_mask);
	sigaction(SIGSEGV, &sa, &oldsegv);
}

/* The faults as they were before faulton. */
void
faultoff(void)
{
	sigaction(SIGSEGV, &oldsegv, NULL);
}
#else
void
faulton(void (*out)(uint32_t port, uint32_t v), uint32_t (*in)(uint32_t port), void (*intr)(int n, Regs *r, uint32_t *flags))
{
	(void)out;
	(void)in;
	(void)intr;
}

void
faultoff(void)
{
}
#endif
