#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef _WIN32
#include <windows.h>
#else
#include <sys/mman.h>
#endif
#include "dat.h"
#include "fns.h"

/*
 * The game's memory, from one arena, as DOS/4GW and Watcom's library gave
 * it: the C library's malloc, free and _expand for lib386/system's
 * n_malloc.c and MSS (the Makefile renames them), DOS's memory for
 * dosmallo.asm's routines, and DPMI's and DOS's answers on it. The old
 * code keeps pointers in 32 bits, sign-extended on a 64-bit host, where
 * the arena lies below 2 GB, and writes some into its saves: the arena
 * lies at the same address on every host where it can, the first stretch
 * free from 512 MB up, and its blocks at the same places, so that a run's
 * saves are the same bytes on each. For that, the blocks that hold the
 * host's pointers, larger on a 64-bit host, come from a pool of their own
 * after the game's (hostmalloc, HostMalloc). DOS had no protection, and
 * the assembly reads a little past the ends of some buffers: each block
 * is zeroed and has some slack after it. A block is first fit among its
 * pool's holes, kept in order of address and joined when freed.
 */

enum
{
	Arenasize = 256 << 20,
	Hostsize = 8 << 20,
	Slack = 4096,
	Head = 16,	/* a block's size, before it */
	Grain = 16,
	Dosmem = 400 << 10,	/* the DOS memory DOS/4GW would leave free */
	Dosalign = 32,	/* NormDosMalloc's */
	Lowfirst = 512,	/* MB, the first place tried for the arena */
	Lowstep = 64,	/* MB, between the places tried */
};

typedef struct Hole Hole;

/* a stretch of the arena free, its size including this header */
struct Hole
{
	uint32_t	size;
	Hole	*next;
};

typedef struct Pool Pool;

/* a part of the arena and its holes */
struct Pool
{
	uint8_t	*base;
	uint32_t	size;
	Hole	*holes;
};

/* DPMI's answer to function 0500h, as lib386/system/availmem.c reads it */
typedef struct
{
	uint32_t	LargestBlockAvail;
	uint32_t	MaxUnlockedPage;
	uint32_t	LargestLockablePage;
	uint32_t	LinAddrSpace;
	uint32_t	NumFreePagesAvail;
	uint32_t	NumPhysicalPagesFree;
	uint32_t	TotalPhysicalPages;
	uint32_t	FreeLinAddrSpace;
	uint32_t	SizeOfPageFile;
	uint32_t	Reserved[3];
} MEMINFO;

static Pool	game;	/* the game's blocks */
static Pool	host;	/* the blocks that hold the host's pointers */
static int	tohost;	/* set while HostMalloc runs NormMalloc */

#ifdef _WIN32
/* n bytes at a, or NULL where VirtualAlloc grants them elsewhere or not at all */
static void*
mapat(uintptr_t a, size_t n)
{
	return VirtualAlloc((void*)a, n, MEM_RESERVE|MEM_COMMIT, PAGE_READWRITE);
}
#else
/* n bytes at a, or NULL where mmap gives them elsewhere or not at all */
static void*
mapat(uintptr_t a, size_t n)
{
	void *p;

	p = mmap((void*)a, n, PROT_READ|PROT_WRITE, MAP_PRIVATE|MAP_ANONYMOUS, -1, 0);
	if (p == MAP_FAILED)
		return NULL;
	if (p != (void*)a) {
		munmap(p, n);
		return NULL;
	}
	return p;
}
#endif

/* memory below 2 GB: the first stretch the host grants from Lowfirst up */
static void*
lowmap(size_t n)
{
	uintptr_t a;
	void *p;

	for (a = (uintptr_t)Lowfirst << 20; a + n <= (uintptr_t)2 << 30; a += (uintptr_t)Lowstep << 20)
		if ((p = mapat(a, n)) != NULL)
			return p;
	return NULL;
}

/* pool p over the size bytes at base, its first grain kept so that no block is at its start */
static void
poolinit(Pool *p, uint8_t *base, uint32_t size)
{
	p->base = base;
	p->size = size;
	p->holes = (Hole*)(base + Grain);
	p->holes->size = size - Grain;
	p->holes->next = NULL;
}

/* meminit: the arena, mapped before SDL and its drivers take the low addresses. */
void
meminit(void)
{
	uint8_t *a;

	a = lowmap(Arenasize + Hostsize);
	if (a == NULL || (sizeof(void*) > 4 && (uintptr_t)a + Arenasize + Hostsize > (uintptr_t)INT32_MAX)) {
		fprintf(stderr, "lba2: cannot map %d MB for the game below 2 GB\n", (Arenasize + Hostsize) >> 20);
		exit(1);
	}
	poolinit(&game, a, Arenasize);
	poolinit(&host, a + Arenasize, Hostsize);
}

/* the pool of the block at v */
static Pool*
poolof(void *v)
{
	if ((uint8_t*)v >= host.base && (uint8_t*)v < host.base + host.size)
		return &host;
	return &game;
}

/* n zeroed bytes of pool o */
static void*
poolmalloc(Pool *o, size_t n)
{
	Hole **h, *p, *r;
	uint32_t need;

	if (n > o->size)
		return NULL;
	need = ((uint32_t)n + Slack + Head + Grain-1) & ~(uint32_t)(Grain-1);
	for (h = &o->holes; (p = *h) != NULL; h = &p->next)
		if (p->size >= need)
			break;
	if (p == NULL)
		return NULL;
	if (p->size - need >= Head + Grain) {
		r = (Hole*)((uint8_t*)p + need);
		r->size = p->size - need;
		r->next = p->next;
		*h = r;
	} else {
		need = p->size;
		*h = p->next;
	}
	memset(p, 0, need);
	memcpy(p, &need, sizeof need);
	return (uint8_t*)p + Head;
}

/* arenamalloc is the C library's malloc for the 1997 code: n zeroed bytes of the game's pool. */
void*
arenamalloc(size_t n)
{
	return poolmalloc(tohost ? &host : &game, n);
}

/* hostmalloc is arenamalloc for the blocks that hold the host's pointers: n zeroed bytes of their pool. */
void*
hostmalloc(size_t n)
{
	return poolmalloc(&host, n);
}

/* HostMalloc is n_malloc.c's NormMalloc from the pool of the blocks that hold the host's pointers. */
void*
HostMalloc(uint32_t size)
{
	void *p;

	tohost = 1;
	p = NormMalloc(size);
	tohost = 0;
	return p;
}

/* a stretch of pool o given back to its holes, joined with its neighbours */
static void
release(Pool *o, uint8_t *at, uint32_t size)
{
	Hole **h, *p, *prev;

	p = (Hole*)at;
	prev = NULL;
	for (h = &o->holes; *h != NULL && *h < p; h = &(*h)->next)
		prev = *h;
	p->size = size;
	p->next = *h;
	*h = p;
	if (p->next != NULL && (uint8_t*)p + p->size == (uint8_t*)p->next) {
		p->size += p->next->size;
		p->next = p->next->next;
	}
	if (prev != NULL && (uint8_t*)prev + prev->size == (uint8_t*)p) {
		prev->size += p->size;
		prev->next = p->next;
	}
}

void
arenafree(void *v)
{
	uint8_t *p;
	uint32_t size;

	if (v == NULL)
		return;
	p = (uint8_t*)v - Head;
	memcpy(&size, p, sizeof size);
	release(poolof(p), p, size);
}

/*
 * watcomexpand is Watcom's _expand for the 1997 code: the block v made n
 * bytes in place, NULL where it cannot grow there. It shrinks always.
 */
void*
watcomexpand(void *v, size_t n)
{
	uint8_t *p;
	uint32_t size, need;

	p = (uint8_t*)v - Head;
	memcpy(&size, p, sizeof size);
	if (n > Arenasize)
		return NULL;
	need = ((uint32_t)n + Slack + Head + Grain-1) & ~(uint32_t)(Grain-1);
	if (need > size)
		return NULL;
	if (size - need >= Head + Grain) {
		memcpy(p, &need, sizeof need);
		release(poolof(p), p + need, size - need);
	}
	return v;
}

/*
 * NormDosMalloc is dosmallo.asm's NormDosMalloc: size bytes of DOS's
 * memory, here the arena's, at 32 bytes' alignment, the word before
 * them its handle and 0x10000, so that n_malloc.c's NormFree, which
 * reads that 1 two bytes below, sends it to NormDosFree. The handle is
 * the block's distance from its start in the arena. NULL for 0 bytes or
 * past 640 KB.
 */
void*
NormDosMalloc(int32_t size)
{
	uint8_t *p, *a;
	uint32_t h;

	if (size == 0 || (uint32_t)size > 640*1024)
		return NULL;
	p = arenamalloc((size_t)size + Dosalign + 4);
	if (p == NULL)
		return NULL;
	a = (uint8_t*)(((uintptr_t)p + 4 + Dosalign-1) & ~(uintptr_t)(Dosalign-1));
	h = (uint32_t)(a - p) | 0x10000;
	memcpy(a - 4, &h, sizeof h);
	return a;
}

/* the start in the arena of a block of NormDosMalloc */
static uint8_t*
dosblock(void *v)
{
	uint8_t *a;
	uint32_t h;

	a = v;
	memcpy(&h, a - 4, sizeof h);
	return a - (h & 0xffff);
}

/* NormDosFree is dosmallo.asm's NormDosFree. */
void
NormDosFree(void *p)
{
	arenafree(dosblock(p));
}

/* NormDosMshrink is dosmallo.asm's NormDosMshrink: the block made size bytes in place, NULL where it cannot. */
void*
NormDosMshrink(void *p, uint32_t size)
{
	uint8_t *b;

	b = dosblock(p);
	if (watcomexpand(b, (size_t)((uint8_t*)p - b) + size) == NULL)
		return NULL;
	return p;
}

/* The largest free stretch of the game's pool. */
static uint32_t
largest(void)
{
	Hole *p;
	uint32_t n;

	n = 0;
	for (p = game.holes; p != NULL; p = p->next)
		if (p->size > n)
			n = p->size;
	return n > Head + Slack ? n - Head - Slack : 0;
}

/*
 * GetMemInfo is availmem.c's DPMI call 0500h: the largest block the
 * arena holds free, the other fields as large or unknown (-1).
 */
uint32_t
GetMemInfo(MEMINFO *m)
{
	memset(m, 0xff, sizeof *m);
	m->LargestBlockAvail = largest();
	return 0;
}

/* DosAvailableMem is dosmallo.asm's DosAvailableMem. */
uint32_t
DosAvailableMem(void)
{
	return Dosmem;
}

/*
 * dosput writes at p the bytes of structure s up to end in the DOS
 * build's layout, the n pointers at ptr each as its low 32 bits, little
 * endian, and returns p past them. dosget reads them back into s, each
 * pointer sign-extended, as the old code keeps -1 in them for none. The
 * arena's addresses fit in 31 bits.
 */
uint8_t*
dosput(uint8_t *p, const void *s, size_t ptr, int n, size_t end)
{
	const uint8_t *b;
	void *v;
	uint32_t u;
	int i;

	b = s;
	memcpy(p, b, ptr);
	p += ptr;
	b += ptr;
	for (i = 0; i < n; i++) {
		memcpy(&v, b, sizeof v);
		u = (uint32_t)(uintptr_t)v;
		p[0] = u;
		p[1] = u >> 8;
		p[2] = u >> 16;
		p[3] = u >> 24;
		b += sizeof v;
		p += 4;
	}
	memcpy(p, b, end - ptr - n*sizeof v);
	return p + (end - ptr - n*sizeof v);
}

uint8_t*
dosget(uint8_t *p, void *s, size_t ptr, int n, size_t end)
{
	uint8_t *b;
	void *v;
	uint32_t u;
	int i;

	b = s;
	memcpy(b, p, ptr);
	p += ptr;
	b += ptr;
	for (i = 0; i < n; i++) {
		u = p[0] | p[1]<<8 | p[2]<<16 | (uint32_t)p[3]<<24;
		v = (void*)(intptr_t)(int32_t)u;
		memcpy(b, &v, sizeof v);
		b += sizeof v;
		p += 4;
	}
	memcpy(b, p, end - ptr - n*sizeof v);
	return p + (end - ptr - n*sizeof v);
}

/* DOSVer is dispos.c's call to DOS's function 30h: DOS 7.10, as Windows 95 gave it. */
int32_t
DOSVer(void)
{
	return 7 | 10<<8;
}
