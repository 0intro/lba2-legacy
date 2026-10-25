#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ail/mss.h>
#include <ail/mssdig.h>
#include <ail/mssmdi.h>
#include <ail/mssdos.h>
#include <ail/mssint.h>
#ifndef REPLAY
#include <sys/mman.h>
#endif
#include "abi.h"
#include "asmoracle.h"

/*
 * The tests of MSS 3.6B's translations, lib386/ail/mss's C, against its
 * assembly in LBA2.DOS. The image's routines that call DOS (int 21h,
 * DPMI) and its C library jump to stubs into the files, the environment
 * and the clock below, which both sides share. Its port I/O, CLI, STI
 * and INTs fault into the test's PC (fault.c): the PIT, IRQ 0's vector,
 * DPMI's real-mode calls of the test's driver. Each side keeps its own
 * PIT, files' handles, sum of its calls of the files, driver's log and
 * half of the memory of MSS's allocator, below 4 GB. DOS's memory below
 * 1 MB, which both sides share, lies at its own addresses, and in a
 * replay where its host gives memory, from dosbase.
 *
 *	mixmerge	each routine of the mixer's merges, on random data of
 *			each format, random volumes, steps and build buffers,
 *			IMA ADPCM in valid blocks of random sizes, the decoder's
 *			state taken up anywhere
 *	mixdecode	the decoding of IMA ADPCM at the edges of its clipping
 *			and its index, the indexes past its table, and its
 *			tables
 *	mixout		each routine of the copies into the half buffers, on
 *			random build buffers, in and past 16 bits
 *	mixsample	the merge of a sample, its format, flags, volume, pan
 *			and rate random, against the hardware's, at the edge of
 *			the resampling's tolerance, and ours alone past the
 *			assembly's division
 *	mixcopy		the copy of the build buffer into a half buffer, in
 *			each format and mode of the hardware
 *	mixclear	the build buffer cleared
 *	mixmusic	the music's IMA ADPCM, every byte of every file decoded
 *			in random runs, plain, scaled and resampled
 *	mssfile		the files read, written, appended and sized, files
 *			missing and writes short of their bytes, the files left
 *			open, MSS's memory taken and given back
 *	msstimers	the timers taken, set, started, stopped and released
 *	mssclock	MSS's clock from the interrupts and the PIT's count
 *	mssticks	IRQ 0's handler: the timers' time and callbacks
 *	mssstartup	AIL_startup and AIL_shutdown, the trace begun
 *	msssprintf	MSS's sprintf on random formats, and ours alone past
 *			Tracebuf's bytes
 *	msstrace	the AIL_ functions of the timers and the API traced,
 *			and ours alone deeper than the assembly's strings
 *	mssdrivers	the drivers installed, called, served and uninstalled,
 *			traced at times
 *	mssini		a driver's INI file read, and ours alone past 80
 *			characters a line
 *	mssdigital	the digital driver installed and its samples set up,
 *			played, looped, ended and served through the half
 *			buffers, traced at times, and ours alone where the C
 *			departs from the assembly
 *	mssgamesamples	the game's samples and English voices played whole
 *	mssstreams	streams of WAV files opened, played, looped, paused,
 *			moved and closed, traced at times, and ours alone
 *			where the C departs from the assembly
 *	mssgamestreams	the music's IMA ADPCM streamed and served as the game
 *			serves it
 */

enum
{
	Nbuf = 1<<16,	/* the bytes of a test's buffers */
	Slack = 64,	/* the bytes past a buffer the routines may read */
	Guard = 32,	/* the bytes past what a routine writes, compared */
	Firsthandle = 5,	/* DOS's first handle for a program's files */
	Nhandles = 16,
	Nmemfiles = 8,
	Junk = 0xa5,	/* the bytes of the structures' fields a test leaves alone, the same on every host */
};

/*
 * The port's files, as the tests give them to both sides: in memory
 * under the names the tests make, the game's from stdio.
 */
typedef struct Memfile Memfile;
typedef struct Handle Handle;

struct Memfile
{
	char	name[64];
	U8	*data;
	U32	size;
	U32	cap;
	int	readonly;	/* DOS's attribute: opened to read alone */
};

struct Handle
{
	Memfile	*m;
	FILE	*f;
	U32	pos;
	int	mode;	/* DOS's: 0 to read, 1 to write, 2 both */
};

static Memfile	memfiles[Nmemfiles];
static Handle	handles[2][Nhandles];	/* the image's, then ours */
static int	fileside = 1;	/* the side whose handles the files give: 0 the image, 1 ours */
static U32	writelimit;	/* the bytes a file takes at most, 0 for any */
static U32	readlimit;	/* the bytes a read gives at most, 0 for any */
static int	openfault;	/* the opens' handle: 0 theirs, 1 -1, 2 0 */
static int	seekfault;	/* the seeks give -1 */
static int	allocfault[2];	/* the allocation of MSS's allocator that gives NULL, each side's: the next 1, 0 for none */
static int	live[2];	/* the blocks MSS's allocator gave out and has back, each side's */
static U32	sizes[2];	/* a sum of the sizes it was asked, each side's */
static U32	fileops[2];	/* a sum of the calls of the files and their arguments, each side's */

/* the image's stubs' calls, by the names they take */
S32	seekset(S32, S32);
S32	seekcur(S32, S32);
S32	seekend(S32, S32);
void	*testmalloc(U32);
void	testfree(void*);

static Memfile*
findmem(char *name)
{
	int i;

	for (i = 0; i < Nmemfiles; i++)
		if (memfiles[i].data != NULL && strcmp(memfiles[i].name, name) == 0)
			return &memfiles[i];
	return NULL;
}

/* A file in memory named name, made empty. */
static Memfile*
makemem(char *name)
{
	Memfile *m;
	int i;

	m = findmem(name);
	if (m == NULL) {
		for (i = 0; i < Nmemfiles; i++)
			if (memfiles[i].data == NULL)
				break;
		if (i == Nmemfiles) {
			fail("mss: out of files in memory");
			return NULL;
		}
		m = &memfiles[i];
		m->cap = 1024;
		m->data = malloc(m->cap);
		if (m->data == NULL) {
			fail("mss: out of memory");
			return NULL;
		}
		snprintf(m->name, sizeof m->name, "%s", name);
		m->readonly = 0;
	}
	m->size = 0;
	return m;
}

/* The string s at the end of the file in memory m. */
static void
mappend(Memfile *m, char *s)
{
	size_t n;
	U8 *d;

	n = strlen(s);
	if (m->size + n > m->cap) {
		d = realloc(m->data, m->size + n);
		if (d == NULL) {
			fail("mss: out of memory");
			return;
		}
		m->data = d;
		m->cap = m->size + n;
	}
	memcpy(m->data + m->size, s, n);
	m->size += n;
}

static void
dropmem(char *name)
{
	Memfile *m;

	m = findmem(name);
	if (m == NULL)
		return;
	free(m->data);
	m->data = NULL;
}

/* the side's sum of its calls of the files taken on by v */
static void
fileop(U32 v)
{
	fileops[fileside] = fileops[fileside]*31 + v;
}

/* the call op of the file name in the side's sum */
static void
fileopname(U32 op, char *name)
{
	fileop(op);
	while (*name != '\0')
		fileop(*(U8*)name++);
}

static S32
newhandle(Memfile *m, FILE *f, int mode)
{
	int i;

	for (i = 0; i < Nhandles; i++)
		if (handles[fileside][i].m == NULL && handles[fileside][i].f == NULL)
			break;
	if (i == Nhandles) {
		if (f != NULL)
			fclose(f);
		return -1;
	}
	handles[fileside][i].m = m;
	handles[fileside][i].f = f;
	handles[fileside][i].pos = 0;
	handles[fileside][i].mode = mode;
	return Firsthandle + i;
}

static Handle*
handle(S32 h)
{
	Handle *p;

	if (h < Firsthandle || h >= Firsthandle + Nhandles)
		return NULL;
	p = &handles[fileside][h - Firsthandle];
	if (p->m == NULL && p->f == NULL)
		return NULL;
	return p;
}

/* the handles a side holds open */
static int
openhandles(int k)
{
	int i, n;

	n = 0;
	for (i = 0; i < Nhandles; i++)
		if (handles[k][i].m != NULL || handles[k][i].f != NULL)
			n++;
	return n;
}

/* Every handle of both sides closed. */
static void
closeall(void)
{
	int k, i;

	for (k = 0; k < 2; k++)
		for (i = 0; i < Nhandles; i++) {
			if (handles[k][i].f != NULL)
				fclose(handles[k][i].f);
			handles[k][i].f = NULL;
			handles[k][i].m = NULL;
		}
}

/* the handle of a failed open, -1, or 0 where openfault sets it so */
static S32
badopen(void)
{
	return openfault == 2 ? 0 : -1;
}

S32
mssopen(char *name, S32 mode)
{
	Memfile *m;
	FILE *f;

	fileopname(1, name);
	fileop(mode);
	if (openfault || mode < 0 || mode > 2)
		return badopen();
	m = findmem(name);
	if (m != NULL && m->readonly && mode != 0)
		return -1;
	if (m != NULL)
		return newhandle(m, NULL, mode);
	if (mode != 0)
		return -1;
	f = fopen(name, "rb");
	if (f == NULL)
		return -1;
	return newhandle(NULL, f, mode);
}

S32
msscreate(char *name)
{
	Memfile *m;

	fileopname(2, name);
	if (openfault)
		return badopen();
	m = findmem(name);
	if (m != NULL && m->readonly)
		return -1;
	m = makemem(name);
	if (m == NULL)
		return -1;
	return newhandle(m, NULL, 2);
}

S32
mssappend(char *name)
{
	Memfile *m;
	S32 h;

	fileopname(3, name);
	if (openfault)
		return badopen();
	m = findmem(name);
	if (m == NULL)
		return msscreate(name);
	if (m->readonly)
		return -1;
	h = newhandle(m, NULL, 1);
	if (h != -1)
		handle(h)->pos = m->size;
	return h;
}

U32
mssread(S32 h, void *buf, U32 n)
{
	Handle *p;
	U32 k;

	fileop(4);
	fileop(h);
	fileop(n);
	p = handle(h);
	if (p == NULL || p->mode == 1)
		return 0;
	if (readlimit != 0 && n > readlimit)
		n = readlimit;
	if (p->f != NULL)
		return fread(buf, 1, n, p->f);
	k = p->pos < p->m->size ? p->m->size - p->pos : 0;
	if (k > n)
		k = n;
	memcpy(buf, p->m->data + p->pos, k);
	p->pos += k;
	return k;
}

U32
msswrite(S32 h, void *buf, U32 n)
{
	Handle *p;
	Memfile *m;
	U8 *d;

	fileop(5);
	fileop(h);
	fileop(n);
	p = handle(h);
	if (p == NULL || p->m == NULL || p->mode == 0)
		return 0;
	m = p->m;
	if (writelimit != 0 && p->pos + n > writelimit)
		n = p->pos < writelimit ? writelimit - p->pos : 0;
	if (p->pos + n > m->cap) {
		d = realloc(m->data, p->pos + n);
		if (d == NULL)
			return 0;
		m->data = d;
		m->cap = p->pos + n;
	}
	memcpy(m->data + p->pos, buf, n);
	p->pos += n;
	if (p->pos > m->size)
		m->size = p->pos;
	return n;
}

S32
mssseek(S32 h, S32 offset, S32 whence)
{
	Handle *p;
	long base;

	fileop(6);
	fileop(h);
	fileop(offset);
	fileop(whence);
	p = handle(h);
	if (p == NULL || whence < 0 || whence > 2 || seekfault)
		return -1;
	if (p->f != NULL) {
		if (fseek(p->f, offset, whence == 0 ? SEEK_SET : whence == 1 ? SEEK_CUR : SEEK_END) != 0)
			return -1;
		return ftell(p->f);
	}
	base = whence == 0 ? 0 : whence == 1 ? (long)p->pos : (long)p->m->size;
	p->pos = base + offset;
	return p->pos;
}

void
mssclose(S32 h)
{
	Handle *p;

	fileop(7);
	fileop(h);
	p = handle(h);
	if (p == NULL)
		return;
	if (p->f != NULL)
		fclose(p->f);
	p->f = NULL;
	p->m = NULL;
}

S32
seekset(S32 h, S32 offset)
{
	return mssseek(h, offset, 0);
}

S32
seekcur(S32 h, S32 offset)
{
	return mssseek(h, offset, 1);
}

S32
seekend(S32 h, S32 offset)
{
	return mssseek(h, offset, 2);
}

/*
 * The memory of MSS's allocator below 2 GB, lowalloc's, where MSS keeps
 * addresses in 32 bits (a timer's value, a sample's data), on a host of
 * 64 bits too: blocks of a power of two in a half of an arena for each
 * side, freed blocks kept for their size, a block's class in the long
 * before it, each block filled with junk as it comes and goes. Each side
 * keeps the blocks it took by their number in its order, freed ones too,
 * which names them alike on both sides in a trace.
 */
enum
{
	Arena = 1<<28,
	Nclass = 29,
	Nblocks = 4096,	/* the blocks a side numbers */
};

typedef struct Block Block;

struct Block
{
	uint8_t	*p;
	uint32_t	n;	/* its bytes */
	uint32_t	num;	/* its number in the side's order */
	int	freed;
};

static uint8_t	*arena;
static uint32_t	arenanext[2];
static U32	pagesize[2];	/* a size whose next block starts a page, then 0 */
static void	*freeblocks[2][Nclass];
static Block	blocks[2][Nblocks];
static int	nblocks[2];
static uint32_t	blocknum[2];

static void*
arenaalloc(int side, U32 size)
{
	uint8_t *p;
	uint32_t k, n;
	int page;

	if (arena == NULL)
		arena = lowalloc(Arena);
	page = pagesize[side] != 0 && size == pagesize[side];
	for (k = 5; k < Nclass && (1u<<k) - 16 < size; k++)
		;
	if (k == Nclass)
		return NULL;
	if (freeblocks[side][k] != NULL && !page) {
		p = freeblocks[side][k];
		memcpy(&freeblocks[side][k], p, sizeof freeblocks[side][k]);
	} else {
		n = 1u<<k;
		if (page) {
			arenanext[side] += (U32)(0 - ((uintptr_t)arena + side*(Arena/2) + arenanext[side] + 16)) & 0xfff;
			pagesize[side] = 0;
		}
		if (Arena/2 - arenanext[side] < n)
			return NULL;
		p = arena + side*(Arena/2) + arenanext[side] + 16;
		memcpy(p - 4, &k, 4);
		arenanext[side] += n;
	}
	memset(p, Junk, (1u<<k) - 16);
	return p;
}

static void
arenafree(int side, void *p)
{
	uint32_t k;

	if (p == NULL)
		return;
	memcpy(&k, (uint8_t*)p - 4, 4);
	memset(p, Junk, (1u<<k) - 16);
	memcpy(p, &freeblocks[side][k], sizeof freeblocks[side][k]);
	freeblocks[side][k] = p;
}

/* a block of side k of n bytes at p numbered, or marked freed where n is 0 */
static void
numblock(int k, uint8_t *p, uint32_t n)
{
	Block *b;
	int i;

	if (n != 0) {
		if (nblocks[k] < (int)Nblocks) {
			b = &blocks[k][nblocks[k]++];
			b->p = p;
			b->n = n;
			b->num = blocknum[k]++;
			b->freed = 0;
		}
		return;
	}
	for (i = nblocks[k] - 1; i >= 0; i--)
		if (blocks[k][i].p == p && !blocks[k][i].freed) {
			blocks[k][i].freed = 1;
			return;
		}
}

/*
 * The blocks' numbers begun again on both sides, for a test that traces
 * its addresses: the freed ones forgotten, those out unnamed.
 */
static void
renumber(void)
{
	int k, i, n;

	for (k = 0; k < 2; k++) {
		n = 0;
		for (i = 0; i < nblocks[k]; i++)
			if (!blocks[k][i].freed) {
				blocks[k][n] = blocks[k][i];
				blocks[k][n].num = 0xffffffff;
				n++;
			}
		nblocks[k] = n;
		blocknum[k] = 0;
	}
}

/* whether side k's allocation fails, as allocfault counts them */
static int
allocfails(int k)
{
	return allocfault[k] != 0 && --allocfault[k] == 0;
}

/* the allocation n from now giving NULL on both sides, 0 for none */
static void
setallocfault(int n)
{
	allocfault[0] = n;
	allocfault[1] = n;
}

/* MSS's allocator and its freeing, for both sides, the blocks out counted and numbered */
void*
testmalloc(U32 size)
{
	void *p;

	if (allocfails(fileside))
		return NULL;
	p = arenaalloc(fileside, size);
	if (p != NULL) {
		live[fileside]++;
		sizes[fileside] = sizes[fileside]*31 + size;
		numblock(fileside, p, size > 0 ? size : 1);
	}
	return p;
}

void
testfree(void *p)
{
	if (p != NULL) {
		live[fileside]--;
		numblock(fileside, p, 0);
	}
	arenafree(fileside, p);
}

#ifndef REPLAY
void	stubopen(void);
void	stubcreate(void);
void	stubappend(void);
void	stubread(void);
void	stubwrite(void);
void	stubseekset(void);
void	stubseekcur(void);
void	stubseekend(void);
void	stubclose(void);
void	stubmalloc(void);
void	stubfree(void);

/*
 * The calls of the image into the files above: its routines of int 21h
 * take their arguments on the stack, left there, and keep ECX and EDX,
 * MSS's allocator takes its own off the stack.
 */
__asm__(
	".text\n"
	"stubopen:\n"
	"	pushl %ecx\n"
	"	pushl %edx\n"
	"	pushl 16(%esp)\n"
	"	pushl 16(%esp)\n"
	"	call mssopen\n"
	"	addl $8, %esp\n"
	"	popl %edx\n"
	"	popl %ecx\n"
	"	ret\n"
	"stubcreate:\n"
	"	pushl %ecx\n"
	"	pushl %edx\n"
	"	pushl 12(%esp)\n"
	"	call msscreate\n"
	"	addl $4, %esp\n"
	"	popl %edx\n"
	"	popl %ecx\n"
	"	ret\n"
	"stubappend:\n"
	"	pushl %ecx\n"
	"	pushl %edx\n"
	"	pushl 12(%esp)\n"
	"	call mssappend\n"
	"	addl $4, %esp\n"
	"	popl %edx\n"
	"	popl %ecx\n"
	"	ret\n"
	"stubread:\n"
	"	pushl %ecx\n"
	"	pushl %edx\n"
	"	pushl 20(%esp)\n"
	"	pushl 20(%esp)\n"
	"	pushl 20(%esp)\n"
	"	call mssread\n"
	"	addl $12, %esp\n"
	"	popl %edx\n"
	"	popl %ecx\n"
	"	ret\n"
	"stubwrite:\n"
	"	pushl %ecx\n"
	"	pushl %edx\n"
	"	pushl 20(%esp)\n"
	"	pushl 20(%esp)\n"
	"	pushl 20(%esp)\n"
	"	call msswrite\n"
	"	addl $12, %esp\n"
	"	popl %edx\n"
	"	popl %ecx\n"
	"	ret\n"
	"stubseekset:\n"
	"	pushl %ecx\n"
	"	pushl %edx\n"
	"	pushl 16(%esp)\n"
	"	pushl 16(%esp)\n"
	"	call seekset\n"
	"	addl $8, %esp\n"
	"	popl %edx\n"
	"	popl %ecx\n"
	"	ret\n"
	"stubseekcur:\n"
	"	pushl %ecx\n"
	"	pushl %edx\n"
	"	pushl 16(%esp)\n"
	"	pushl 16(%esp)\n"
	"	call seekcur\n"
	"	addl $8, %esp\n"
	"	popl %edx\n"
	"	popl %ecx\n"
	"	ret\n"
	"stubseekend:\n"
	"	pushl %ecx\n"
	"	pushl %edx\n"
	"	pushl 16(%esp)\n"
	"	pushl 16(%esp)\n"
	"	call seekend\n"
	"	addl $8, %esp\n"
	"	popl %edx\n"
	"	popl %ecx\n"
	"	ret\n"
	"stubclose:\n"
	"	pushl %ecx\n"
	"	pushl %edx\n"
	"	pushl 12(%esp)\n"
	"	call mssclose\n"
	"	addl $4, %esp\n"
	"	popl %edx\n"
	"	popl %ecx\n"
	"	ret\n"
	"stubmalloc:\n"
	"	pushl %ecx\n"
	"	pushl %edx\n"
	"	pushl 12(%esp)\n"
	"	call testmalloc\n"
	"	addl $4, %esp\n"
	"	popl %edx\n"
	"	popl %ecx\n"
	"	ret $4\n"
	"stubfree:\n"
	"	pushl %ecx\n"
	"	pushl %edx\n"
	"	pushl 12(%esp)\n"
	"	call testfree\n"
	"	addl $4, %esp\n"
	"	popl %edx\n"
	"	popl %ecx\n"
	"	ret $4\n"
);

/* The image's routine at name made a jump to to. */
static void
jumpto(char *name, void (*to)(void))
{
	uint8_t *p;
	uint32_t rel;

	p = (uint8_t*)sym(name);
	rel = (uint32_t)(uintptr_t)to - (uint32_t)((uintptr_t)p + 5);
	p[0] = 0xe9;
	memcpy(p + 1, &rel, 4);
}

/* The image's routine at name made to give 1, as its host's version does. */
static void
giveone(char *name)
{
	static const uint8_t one[] = { 0xb8, 0x01, 0x00, 0x00, 0x00, 0xc3 };

	memcpy((void*)sym(name), one, sizeof one);
}

static uint32_t
addr(void (*f)(void))
{
	return (uint32_t)(uintptr_t)f;
}
#else
static void
jumpto(char *name, void (*to)(void))
{
	(void)name;
	(void)to;
}

static void
giveone(char *name)
{
	(void)name;
}

static uint32_t
addr(void (*f)(void))
{
	(void)f;
	return 0;
}

static void
stubnone(void)
{
}
#define stubopen	stubnone
#define stubcreate	stubnone
#define stubappend	stubnone
#define stubread	stubnone
#define stubwrite	stubnone
#define stubseekset	stubnone
#define stubseekcur	stubnone
#define stubseekend	stubnone
#define stubclose	stubnone
#define stubmalloc	stubnone
#define stubfree	stubnone
#endif

/*
 * The image's calls of DOS and DPMI turned to the stubs, MSS's
 * allocator set on both sides, once.
 */
static void
dosinit(void)
{
	static int done;

	if (done)
		return;
	done = 1;
	jumpto("L8ccdb", stubopen);
	jumpto("L8ccf7", stubcreate);
	jumpto("L8cd12", stubappend);
	jumpto("L8cd51", stubread);
	jumpto("L8cd93", stubwrite);
	jumpto("L8cdd5", stubseekset);
	jumpto("L8cdf9", stubseekcur);
	jumpto("L8cdff", stubseekend);
	jumpto("L8ce05", stubclose);
	giveone("_AIL_vmm_lock_range");
	giveone("_AIL_vmm_unlock_range");
}

/* MSS's allocator set on both sides, as AIL_startup sets it, and ours the side that runs */
static void
allocinit(void)
{
	uint32_t a;

	a = addr(stubmalloc);
	memcpy((void*)sym("Lcf99c"), &a, 4);
	a = addr(stubfree);
	memcpy((void*)sym("Lcf9a0"), &a, 4);
	AIL_mem_malloc = testmalloc;
	AIL_mem_free = testfree;
	fileside = 1;
}

/* n random bytes */
static void
rndbytes(void *p, size_t n)
{
	uint8_t *b;

	for (b = p; n-- > 0; b++)
		*b = (uint8_t)rnd();
}

/* a long of the image's at name, and one set */
static uint32_t
getsym(char *name)
{
	uint32_t v;

	memcpy(&v, (void*)sym(name), 4);
	return v;
}

static void
setsym(char *name, uint32_t v)
{
	memcpy((void*)sym(name), &v, 4);
}

static uint32_t
ptr32(const void *p)
{
	return (uint32_t)(uintptr_t)p;
}

/* the image's routine of the table at name for the operation op, 0 for none */
static uint32_t
routine(char *name, uint32_t op)
{
	uint32_t v;

	memcpy(&v, (void*)(sym(name) + 4*op), 4);
	return v;
}

/* a random long of a build buffer: in 16 bits, past them, or at their edges */
static uint32_t
rndlong(void)
{
	static const uint32_t edges[] = {
		0x7fff, 0x8000, 0xffff8000, 0xffff7fff, 0x7ffe, 0xffff8001,
		0x7fffffff, 0x80000000, 0xffff, 0x10000, 0, 0xffffffff,
	};

	if (rnd() % 8 == 0)
		return edges[rnd() % nelem(edges)];
	if (rnd() % 2)
		return (uint32_t)rndin(-0x8000, 0x7fff);
	return rnd();
}

/* a random fraction or step: any, or one of the edges of 32 bits */
static uint32_t
rndedge(void)
{
	static const uint32_t edges[] = { 0, 1, 0x10000, 0x7fffffff, 0x80000000, 0xffff0000, 0xffffffff };

	if (rnd() % 8 == 0)
		return edges[rnd() % nelem(edges)];
	return rnd();
}

/* a random factor of vol_scale: small, as the volumes make them, or any */
static uint32_t
rndfactor(void)
{
	if (rnd() % 4)
		return (uint32_t)rndin(-300, 300);
	return rnd();
}

/*
 * IMA ADPCM data at p, n bytes, in blocks of size bytes after left bytes
 * of the block begun: a header (the first sample, a valid index, a byte)
 * for each channel, then codes.
 */
static void
rndadpcm(uint8_t *p, size_t n, uint32_t size, uint32_t left, int stereo)
{
	size_t i, k, hdr;

	hdr = stereo ? 8 : 4;
	rndbytes(p, n);
	for (i = left; i < n; i += size) {
		for (k = 0; k < hdr; k += 4)
			if (i + k + 2 < n)
				p[i + k + 2] = (uint8_t)rndin(0, 88);
		if (size < hdr)
			break;
	}
}

/* a decoder's state of random values but valid indexes */
static void
rndstate(ADPCMDATA *a, int stereo)
{
	uint32_t group;

	rndbytes(a, sizeof *a);
	group = stereo ? 32 : 16;
	if (rnd() % 3 == 0)
		a->blocksize = rnd() % 4096;
	else
		a->blocksize = (uint32_t)rndin(stereo ? 4 : 2, 64) * (stereo ? 8 : 4);
	if (rnd() % 3 == 0)
		a->blockleft = 0;
	else
		a->blockleft = (uint32_t)rndin(0, (int32_t)a->blocksize / 4) * 4;
	if (stereo && a->blockleft % 8)
		a->blockleft += 4;
	a->offset = rnd() % 4 == 0 ? group : (uint32_t)rndin(0, (int32_t)(2*group));
	a->buf[16] = (uint8_t)rndin(0, 88);
	a->buf[32] = (uint8_t)rndin(0, 88);
	a->buf[34] = (uint8_t)rndin(0, 88);
}

/* the decoders' states, at 4 bytes as in MSS's samples */
static union
{
	ADPCMDATA	a;
	uint32_t	align;
} astate, cstate;

static uint8_t	asrc[Nbuf + Slack], csrc[Nbuf + Slack];
static uint8_t	adest[Nbuf + Guard], cdest[Nbuf + Guard];
static uint8_t	aright[Nbuf + Guard], cright[Nbuf + Guard];
static S32	avol[512], cvol[512];

/* The first long where n bytes at a and c differ, for a failure's report. */
static void
firstdiff(const uint8_t *a, const uint8_t *c, uint32_t n)
{
	uint32_t i, x, y;

	for (i = 0; i + 4 <= n; i += 4) {
		memcpy(&x, a + i, 4);
		memcpy(&y, c + i, 4);
		if (x != y) {
			fprintf(stderr, "\tbyte %u: %#x, want %#x\n", i, y, x);
			return;
		}
	}
}

/* the frame's bytes of the data of op */
static uint32_t
framebytes(uint32_t op)
{
	uint32_t n;

	n = op & M8bits ? 1 : 2;
	if (op & Msrcstereo)
		n *= 2;
	return n;
}

/* One merge of op's routine on random inputs, both sides. */
static int
mergeone(uint32_t op, int round)
{
	ADPCMDATA aa0;
	Mixer m;
	Regs r;
	uint32_t fn, srclen, words, at, frac, mfrac, up, step, f, soff, doff, aoff, coff;
	int stereo, has, ok;

	stereo = (op & Msrcstereo) != 0;
	srclen = rnd() % 8 == 0 ? rnd() % 16 : rnd() % 1024;
	words = (uint32_t)rndin(1, 600);
	at = rnd() % 4;
	f = framebytes(op);
	frac = rndedge();
	mfrac = rndedge();
	if (rnd() % 4 == 0)
		step = rnd() % 64;
	else
		step = f * (rnd() % 4);
	up = rnd() % 4 == 0 ? rnd() % 64 : step + f;
	if (op & Madpcm) {
		rndstate(&aa0, stereo);
		astate.a = aa0;
		cstate.a = aa0;
		rndadpcm(asrc + at, srclen + Slack - 8, aa0.blocksize, aa0.blockleft, stereo);
		if (op & Mresample && rnd() % 2)
			step = (uint32_t)rndin(0, 8) * (stereo ? 4 : 2);
	} else {
		rndbytes(asrc + at, srclen + Slack - 8);
		memset(&aa0, 0, sizeof aa0);
		astate.a = aa0;
		cstate.a = aa0;
	}
	memcpy(csrc, asrc, sizeof csrc);
	rndbytes(adest, words*4 + Guard);
	memcpy(cdest, adest, words*4 + Guard);
	for (soff = 0; soff < 512; soff++)
		avol[soff] = (S32)rndfactor();
	memcpy(cvol, avol, sizeof cvol);

	mixsrcend = csrc + at + srclen;
	mixbuildend = cdest + words*4;
	mixfrac = mfrac;
	mixstepup = up;
	mixstep = step;
	m.src = csrc + at;
	m.dest = cdest;
	m.frac = frac;
	m.vol = cvol;
	m.adpcm = &cstate.a;
	has = mixmerge(&m, op);
	fn = routine("L9a87c", op);
	if (!replaying && (fn != 0) != has) {
		fail("mixmerge: op %#x: ours has %s routine, the image's table %#x", op, has ? "a" : "no", fn);
		return 0;
	}
	if (!has)
		return 1;
	setsym("Ld7160", ptr32(asrc + at + srclen));
	setsym("Ld7168", ptr32(adest + words*4));
	setsym("Ld716c", mfrac);
	setsym("Ld7170", up);
	setsym("Ld7174", step);
	regsinit(&r);
	r.esi = ptr32(asrc + at);
	r.edi = ptr32(adest);
	r.ecx = frac;
	r.edx = ptr32(avol);
	r.ebx = ptr32(&astate.a);
	regcall(fn, &r);

	ok = 1;
	aoff = r.esi - ptr32(asrc);
	coff = (uint32_t)(m.src - csrc);
	if (!same(&aoff, &coff, 4)) {
		fail("mixmerge: op %#x round %d: the data at %u, want %u", op, round, coff, aoff);
		ok = 0;
	}
	aoff = r.edi - ptr32(adest);
	doff = (uint32_t)(m.dest - cdest);
	if (!same(&aoff, &doff, 4)) {
		fail("mixmerge: op %#x round %d: the build buffer at %u, want %u", op, round, doff, aoff);
		ok = 0;
	}
	if (!same(&r.ecx, &m.frac, 4)) {
		fail("mixmerge: op %#x round %d: the fraction %#x, want %#x", op, round, m.frac, r.ecx);
		ok = 0;
	}
	if (!same(adest, cdest, words*4 + Guard)) {
		fail("mixmerge: op %#x round %d: the build buffer differs", op, round);
		firstdiff(adest, cdest, words*4 + Guard);
		ok = 0;
	}
	if (!same(&astate.a, &cstate.a, sizeof cstate.a)) {
		fail("mixmerge: op %#x round %d: the decoder's state differs", op, round);
		ok = 0;
	}
	if (!ok)
		fprintf(stderr, "\tdata at %u, %u bytes, frame %u, %u words, fraction %#x, step %#x, %u and %u, block %u, %u left, offset %u\n",
			at, srclen, f, words, frac, mfrac, step, up, aa0.blocksize, aa0.blockleft, aa0.offset);
	return ok;
}

static void
mixmergetest(void)
{
	Mixer m;
	uint32_t op;
	int k, n, has;

	dosinit();
	for (op = 0; op < 144; op++) {
		n = op & Madpcm ? 1500 : 1000;
		for (k = 0; k < n; k++)
			if (!mergeone(op, k))
				break;
	}
	memset(&m, 0, sizeof m);
	for (op = 144; op < 512; op++) {
		has = mixmerge(&m, op);
		digest(&has, sizeof has);
		if (has)
			fail("mixmerge: op %#x past the table has a routine", op);
	}
}

/* One copy of op's routine on random inputs, both sides. */
static int
outone(uint32_t op, int round)
{
	Regs r;
	uint32_t fn, n, words, i, v;
	int has, ok;

	n = (uint32_t)rndin(1, 2000);
	words = op & Cstereo ? 2*n : n;
	for (i = 0; i < words; i++) {
		v = rndlong();
		memcpy(asrc + 4*i, &v, 4);
	}
	memcpy(csrc, asrc, 4*words);
	rndbytes(adest, 4*n + Guard);
	memcpy(cdest, adest, 4*n + Guard);
	rndbytes(aright, 2*n + Guard);
	memcpy(cright, aright, 2*n + Guard);

	has = mixout(csrc, cdest, cright, n, op);
	fn = routine("L9a67c", op);
	if (!replaying && (fn != 0) != has) {
		fail("mixout: op %#x: ours has %s routine, the image's table %#x", op, has ? "a" : "no", fn);
		return 0;
	}
	if (!has)
		return 1;
	regsinit(&r);
	r.esi = ptr32(asrc);
	r.edi = ptr32(adest);
	r.ebx = ptr32(aright);
	r.ecx = n;
	regcall(fn, &r);
	ok = 1;
	if (!same(adest, cdest, 4*n + Guard)) {
		fail("mixout: op %#x round %d: the half buffer differs, %u frames", op, round, n);
		ok = 0;
	}
	if (!same(aright, cright, 2*n + Guard)) {
		fail("mixout: op %#x round %d: the right half differs, %u frames", op, round, n);
		ok = 0;
	}
	return ok;
}

static void
mixouttest(void)
{
	uint32_t op, fn;
	int k, has;

	for (op = 0; op < 512; op++) {
		has = mixout(NULL, NULL, NULL, 0, op);
		digest(&has, sizeof has);
		fn = op < 128 ? routine("L9a67c", op) : 0;
		if (!replaying && (fn != 0) != has)
			fail("mixout: op %#x of 0 frames: ours has %s routine, the image's table %#x", op, has ? "a" : "no", fn);
	}
	for (op = 0; op < 128; op++)
		for (k = 0; k < 300; k++)
			if (!outone(op, k))
				break;
}

/*
 * A driver and a sample of random fields for both sides, their buffers
 * apart: the image's structures as ours, laid out as the image's on its
 * host.
 */
typedef struct Side Side;

struct Side
{
	DIG_DRIVER	dig;
	SAMPLE	s;
	uint8_t	*src;
	uint8_t	*build;
};

static Side	aside, cside;
static S32	tolerance;	/* the resampling's tolerance rndside makes an edge of, -1 for none */

/* the rates a sample plays at: the hardware's, about it, anywhere */
static S32
rndrate(S32 hw)
{
	S32 m;

	switch (rnd() % 6) {
	case 0:
		return hw;
	case 1:
		return hw + rndin(-20, 20);
	case 2:
		return rndin(-5, 5);
	case 3:
		m = rndin(1, 4);
		return hw * m / rndin(1, 4);
	default:
		return rndin(1000, 100000);
	}
}

/* The fields of a random sample and driver, both sides alike. */
static void
rndside(void)
{
	DIG_DRIVER *d;
	SAMPLE *s;
	uint32_t cur, len, pos;
	int stereo, k;

	d = &aside.dig;
	s = &aside.s;
	memset(d, Junk, sizeof *d);
	memset(s, Junk, sizeof *s);
	d->hw_format = rndin(0, 3);
	d->DMA_rate = rnd() % 4 == 0 ? rndin(2, 65535) : rndin(8000, 48000);
	d->master_volume = rnd() % 2 ? 127 : rndin(-10, 140);
	d->build_size = rndin(1, Nbuf/16) * 8;
	s->format = rndin(0, 7);
	s->flags = rnd() % 4;
	if (s->format & DIG_F_ADPCM_MASK) {
		s->flags |= DIG_PCM_SIGN;
		s->flags &= ~(U32)DIG_PCM_ORDER;
	}
	s->volume = rnd() % 2 ? 127 : rndin(-10, 140);
	s->pan = rnd() % 2 ? 64 : rndin(-10, 140);
	s->playback_rate = rndrate(d->DMA_rate);
	tolerance = -1;
	if (rnd() % 8 == 0) {
		d->DMA_rate = 1 << rndin(13, 15);
		s->playback_rate = d->DMA_rate + rndin(-3, 3);
		tolerance = (s->playback_rate - d->DMA_rate) * (65536 / d->DMA_rate);
		if (tolerance < 0)
			tolerance = -tolerance;
		tolerance += rndin(-1, 1);
	}
	for (k = 0; k < 512; k++)
		s->vol_scale[k/256][k%256] = (S32)rndfactor();
	cur = rnd() % 2;
	s->current_buffer = cur;
	len = rnd() % (Nbuf/2);
	pos = rnd() % 8 == 0 ? len : rnd() % (len + 1);
	s->len[cur] = len;
	s->pos[cur] = pos;
	stereo = (s->format & DIG_F_STEREO_MASK) != 0;
	rndstate(&s->adpcm, stereo);
	if (s->format & DIG_F_ADPCM_MASK)
		rndadpcm(aside.src + pos, len - pos + Slack - 8, s->adpcm.blocksize, s->adpcm.blockleft, stereo);
	else
		rndbytes(aside.src, len + Slack - 8);
	rndbytes(aside.build, d->build_size + Guard);
	cside.dig = aside.dig;
	cside.s = aside.s;
	memcpy(cside.src, aside.src, len + Slack);
	memcpy(cside.build, aside.build, d->build_size + Guard);
	aside.dig.build_buffer = (S32*)aside.build;
	cside.dig.build_buffer = (S32*)cside.build;
	aside.s.driver = &aside.dig;
	cside.s.driver = &cside.dig;
	aside.s.start[cur] = aside.src;
	cside.s.start[cur] = cside.src;
}

static uint8_t	asidesrc[Nbuf + Slack], csidesrc[Nbuf + Slack];
static uint8_t	asidebuild[Nbuf + Guard], csidebuild[Nbuf + Guard];

static int
sampleone(int round)
{
	uint32_t destoff, srclen, rv, cv, a, c, mf, mu, ms, cur;
	int32_t args[3];
	int ok;

	aside.src = asidesrc;
	cside.src = csidesrc;
	aside.build = asidebuild;
	cside.build = csidebuild;
	rndside();
	cur = cside.s.current_buffer;
	destoff = (uint32_t)rndin(0, cside.dig.build_size/4 - 1) * 4;
	srclen = cside.s.len[cur] - cside.s.pos[cur];
	if (rnd() % 4 == 0)
		srclen = rnd() % (srclen + 1);
	mf = rnd();
	mu = rnd();
	ms = rnd();
	if (tolerance >= 0)
		AIL_preference[DIG_RESAMPLING_TOLERANCE] = tolerance;
	else if (rnd() % 2)
		AIL_preference[DIG_RESAMPLING_TOLERANCE] = 655;
	else
		AIL_preference[DIG_RESAMPLING_TOLERANCE] = rndin(0, 70000);
	memcpy((void*)sym("L11fa8c"), &AIL_preference[DIG_RESAMPLING_TOLERANCE], 4);
	mixfrac = mf;
	mixstepup = mu;
	mixstep = ms;
	setsym("Ld716c", mf);
	setsym("Ld7170", mu);
	setsym("Ld7174", ms);

	cv = mixsample(&cside.s, srclen, destoff);
	args[0] = (int32_t)ptr32(&aside.s);
	args[1] = (int32_t)srclen;
	args[2] = (int32_t)destoff;
	rv = (uint32_t)abicall(sym("L9d61a"), 3, args);
	abiok("L9d61a");

	ok = 1;
	if (!same(&rv, &cv, 4)) {
		fail("mixsample round %d: gives %u, want %u", round, cv, rv);
		ok = 0;
	}
	if (!same(&aside.s.pos[cur], &cside.s.pos[cur], 4)) {
		fail("mixsample round %d: the position %u, want %u", round, cside.s.pos[cur], aside.s.pos[cur]);
		ok = 0;
	}
	if (!same(asidebuild, csidebuild, cside.dig.build_size + Guard)) {
		fail("mixsample round %d: the build buffer differs", round);
		ok = 0;
	}
	if (!same(&aside.s.adpcm, &cside.s.adpcm, sizeof cside.s.adpcm)) {
		fail("mixsample round %d: the decoder differs", round);
		ok = 0;
	}
	a = getsym("Ld7158");
	if (!same(&a, &mixop, 4)) {
		fail("mixsample round %d: the operation %#x, want %#x", round, mixop, a);
		ok = 0;
	}
	a = getsym("Ld7160") - ptr32(asidesrc);
	c = (uint32_t)(mixsrcend - csidesrc);
	if (!same(&a, &c, 4)) {
		fail("mixsample round %d: the data's end %u, want %u", round, c, a);
		ok = 0;
	}
	a = getsym("Ld7164") - ptr32(asidebuild);
	c = (uint32_t)(mixbuild - csidebuild);
	if (!same(&a, &c, 4)) {
		fail("mixsample round %d: the build buffer at %u, want %u", round, c, a);
		ok = 0;
	}
	a = getsym("Ld7168") - ptr32(asidebuild);
	c = (uint32_t)(mixbuildend - csidebuild);
	if (!same(&a, &c, 4)) {
		fail("mixsample round %d: the build buffer's end %u, want %u", round, c, a);
		ok = 0;
	}
	a = getsym("Ld716c");
	if (!same(&a, &mixfrac, 4)) {
		fail("mixsample round %d: the step's fraction %#x, want %#x", round, mixfrac, a);
		ok = 0;
	}
	a = getsym("Ld7170");
	if (!same(&a, &mixstepup, 4)) {
		fail("mixsample round %d: the step up %#x, want %#x", round, mixstepup, a);
		ok = 0;
	}
	a = getsym("Ld7174");
	if (!same(&a, &mixstep, 4)) {
		fail("mixsample round %d: the step %#x, want %#x", round, mixstep, a);
		ok = 0;
	}
	if (!ok)
		fprintf(stderr, "\tformat %d flags %#x rate %d hardware %d at %d, volume %d master %d pan %d, %u bytes to %u\n",
			cside.s.format, cside.s.flags, cside.s.playback_rate, cside.dig.hw_format, cside.dig.DMA_rate,
			cside.s.volume, cside.dig.master_volume, cside.s.pan, srclen, destoff);
	return ok;
}

/*
 * The rates past the assembly's division, which faults there, ours
 * alone: a hardware rate of a multiple of 65536, and a quotient past 32
 * bits.
 */
static void
pastdivision(void)
{
	static const S32 hw[] = { 0, 65536, 1, 2 };
	U32 v;
	int k;

	for (k = 0; k < 200; k++) {
		aside.src = asidesrc;
		cside.src = csidesrc;
		aside.build = asidebuild;
		cside.build = csidebuild;
		rndside();
		cside.dig.DMA_rate = hw[k % nelem(hw)];
		cside.s.playback_rate = rndin(1, 0x7fffffff);
		v = mixsample(&cside.s, cside.s.len[cside.s.current_buffer] - cside.s.pos[cside.s.current_buffer], 0);
		digest(&v, 4);
		digest(&mixop, 4);
		digest(&mixfrac, 4);
		digest(&mixstep, 4);
		digest(&mixstepup, 4);
		digest(csidebuild, cside.dig.build_size);
	}
}

static void
mixsampletest(void)
{
	S32 tol;
	int k;

	dosinit();
	tol = AIL_preference[DIG_RESAMPLING_TOLERANCE];
	for (k = 0; k < 20000; k++)
		if (!sampleone(k))
			break;
	pastdivision();
	AIL_preference[DIG_RESAMPLING_TOLERANCE] = tol;
}

/* the change of the predictor by IMA ADPCM's code c at the step's index i, its sign apart */
static S32
imadiff(int i, int c)
{
	S32 st, d;

	st = imasteps[i];
	d = st >> 3;
	if (c & 4)
		d += st;
	if (c & 2)
		d += st >> 1;
	if (c & 1)
		d += st >> 2;
	return d;
}

/* a first predictor whose code c at index i reaches the clipping or e from it */
static S32
edgepred(int i, int c, int e)
{
	S32 p;

	if (c & 8)
		p = -32768 + imadiff(i, c) + e;
	else
		p = 32767 - imadiff(i, c) + e;
	if (p > 32767)
		p = 32767;
	if (p < -32768)
		p = -32768;
	return p;
}

/*
 * The decoder at its edges: every index and code from a predictor that
 * reaches the clipping, one short of it and one past it, through the
 * merges of mono and stereo data, the indexes past the table, and the
 * tables of the steps.
 */
static void
mixdecodetest(void)
{
	ADPCMDATA a0;
	Mixer m;
	Regs r;
	uint32_t op, fn, w, w2, ai[4], ci[4];
	S32 p, p2;
	int st, i, c, e;

	if (!same((void*)sym("Ld7178"), imasteps, sizeof imasteps) || !same((void*)sym("Ld722a"), imaindexes, sizeof imaindexes)) {
		fail("mixdecode: the steps' tables differ from the image's");
		return;
	}
	for (st = 0; st < 2; st++) {
		op = Madpcm | (st ? Msrcstereo|Mdeststereo : 0);
		fn = routine("L9a87c", op);
		for (i = 0; i < 89; i++)
			for (c = 0; c < 16; c++)
				for (e = -1; e <= 1; e++) {
					memset(&a0, 0, sizeof a0);
					rndbytes(a0.buf, sizeof a0.buf);
					a0.blocksize = 1024;
					a0.blockleft = 512;
					a0.offset = st ? 32 : 16;
					p = edgepred(i, c, e);
					p2 = edgepred(i, c ^ 8, -e);
					w = (rnd() & ~0xfu) | (uint32_t)c;
					w2 = (rnd() & ~0xfu) | (uint32_t)(c ^ 8);
					if (st) {
						a0.buf[28] = (uint8_t)p;
						a0.buf[29] = (uint8_t)(p >> 8);
						a0.buf[30] = (uint8_t)p2;
						a0.buf[31] = (uint8_t)(p2 >> 8);
						a0.buf[32] = (uint8_t)i;
						a0.buf[34] = (uint8_t)(88 - i);
					} else {
						a0.buf[14] = (uint8_t)p;
						a0.buf[15] = (uint8_t)(p >> 8);
						a0.buf[16] = (uint8_t)i;
					}
					astate.a = a0;
					cstate.a = a0;
					memcpy(asrc, &w, 4);
					memcpy(asrc + 4, &w2, 4);
					memcpy(csrc, asrc, 8);
					memset(adest, 0, 64 + Guard);
					memset(cdest, 0, 64 + Guard);
					mixsrcend = csrc + (st ? 8 : 4);
					mixbuildend = cdest + (st ? 64 : 32);
					m.src = csrc;
					m.dest = cdest;
					m.frac = 0;
					m.vol = cvol;
					m.adpcm = &cstate.a;
					mixmerge(&m, op);
					setsym("Ld7160", ptr32(asrc + (st ? 8 : 4)));
					setsym("Ld7168", ptr32(adest + (st ? 64 : 32)));
					regsinit(&r);
					r.esi = ptr32(asrc);
					r.edi = ptr32(adest);
					r.ecx = 0;
					r.edx = ptr32(avol);
					r.ebx = ptr32(&astate.a);
					regcall(fn, &r);
					if (!same(adest, cdest, 64 + Guard) || !same(&astate.a, &cstate.a, sizeof cstate.a)) {
						fail("mixdecode: %s, index %d, code %d, predictor %d: the samples differ", st ? "stereo" : "mono", i, c, p);
						firstdiff(adest, cdest, 64 + Guard);
						return;
					}
				}
		/*
		 * Past 88 the samples part by the FIXED reading of the steps,
		 * and the indexes, which turn on the codes alone, stay alike.
		 */
		for (i = 89; i < 256; i++) {
			memset(&a0, 0, sizeof a0);
			rndbytes(a0.buf, sizeof a0.buf);
			a0.blocksize = 1024;
			a0.blockleft = 512;
			a0.offset = st ? 32 : 16;
			if (st) {
				a0.buf[32] = (uint8_t)i;
				a0.buf[34] = (uint8_t)(344 - i);
			} else
				a0.buf[16] = (uint8_t)i;
			astate.a = a0;
			cstate.a = a0;
			rndbytes(asrc, 8);
			memcpy(csrc, asrc, 8);
			memset(adest, 0, 64 + Guard);
			memset(cdest, 0, 64 + Guard);
			mixsrcend = csrc + (st ? 8 : 4);
			mixbuildend = cdest + (st ? 64 : 32);
			m.src = csrc;
			m.dest = cdest;
			m.frac = 0;
			m.vol = cvol;
			m.adpcm = &cstate.a;
			mixmerge(&m, op);
			setsym("Ld7160", ptr32(asrc + (st ? 8 : 4)));
			setsym("Ld7168", ptr32(adest + (st ? 64 : 32)));
			regsinit(&r);
			r.esi = ptr32(asrc);
			r.edi = ptr32(adest);
			r.ecx = 0;
			r.edx = ptr32(avol);
			r.ebx = ptr32(&astate.a);
			regcall(fn, &r);
			ai[0] = astate.a.buf[st ? 32 : 16];
			ai[1] = astate.a.buf[34];
			ai[2] = astate.a.blockleft;
			ai[3] = astate.a.offset;
			ci[0] = cstate.a.buf[st ? 32 : 16];
			ci[1] = cstate.a.buf[34];
			ci[2] = cstate.a.blockleft;
			ci[3] = cstate.a.offset;
			if (!same(ai, ci, sizeof ci)) {
				fail("mixdecode: %s, index %d past the table: the indexes differ", st ? "stereo" : "mono", i);
				return;
			}
		}
	}
}

static int
copyone(int round)
{
	DIG_DRIVER *d;
	uint32_t half, n, chans, bytes, i, v, a, op;
	int32_t args[2];
	int ok;

	d = &aside.dig;
	memset(d, Junk, sizeof *d);
	d->hw_format = rndin(0, 3);
	d->hw_mode_flags = rnd() % 0x40;
	d->n_active_samples = rndin(-1, 3);
	n = (uint32_t)rndin(1, 2000);
	chans = d->hw_format & DIG_F_STEREO_MASK ? 2 : 1;
	bytes = d->hw_format & DIG_F_16BITS_MASK ? 2 : 1;
	d->samples_per_buffer = n;
	d->half_buffer_size = n * chans * bytes;
	half = rnd() % 2;
	for (i = 0; i < n*chans; i++) {
		v = rndlong();
		memcpy(asidebuild + 4*i, &v, 4);
	}
	memcpy(csidebuild, asidebuild, 4*n*chans);
	rndbytes(adest, 2*d->half_buffer_size + Guard);
	memcpy(cdest, adest, 2*d->half_buffer_size + Guard);
	cside.dig = aside.dig;
	aside.dig.build_buffer = (S32*)asidebuild;
	cside.dig.build_buffer = (S32*)csidebuild;
	aside.dig.DMA[0] = adest;
	aside.dig.DMA[1] = adest + d->half_buffer_size;
	cside.dig.DMA[0] = cdest;
	cside.dig.DMA[1] = cdest + d->half_buffer_size;

	op = d->hw_mode_flags & 0xf;
	if (d->hw_format == DIG_F_STEREO_8 || d->hw_format == DIG_F_STEREO_16)
		op |= Cstereo;
	if (d->hw_format & DIG_F_16BITS_MASK)
		op |= C16bits;
	if (d->n_active_samples > 1 || d->n_active_samples < 0)
		op |= Cclip;
	if (d->hw_mode_flags & DIG_DUAL_DMA)
		op |= Csplit;
	mixcopy(&cside.dig, half);
	if (!same(&op, &mixop, 4)) {
		fail("mixcopy round %d: the operation %#x, want %#x", round, mixop, op);
		return 0;
	}
	if (!mixout(NULL, NULL, NULL, 0, op))
		return 1;
	args[0] = (int32_t)ptr32(&aside.dig);
	args[1] = (int32_t)half;
	abicall(sym("L9d778"), 2, args);
	abiok("L9d778");
	ok = 1;
	a = getsym("Ld7158");
	if (!same(&a, &mixop, 4)) {
		fail("mixcopy round %d: the operation %#x, want %#x", round, mixop, a);
		ok = 0;
	}
	if (!same(adest, cdest, 2*cside.dig.half_buffer_size + Guard)) {
		fail("mixcopy round %d: the half buffers differ, operation %#x, half %u, %u frames", round, mixop, half, n);
		ok = 0;
	}
	return ok;
}

static void
mixcopytest(void)
{
	int k;

	for (k = 0; k < 20000; k++)
		if (!copyone(k))
			break;
}

static void
mixcleartest(void)
{
	int32_t args[1];
	int k;

	for (k = 0; k < 2000; k++) {
		memset(&aside.dig, Junk, sizeof aside.dig);
		aside.dig.build_size = rnd() % 8 == 0 ? rndin(0, 7) : rndin(0, Nbuf - Guard);
		rndbytes(asidebuild, aside.dig.build_size + Guard);
		memcpy(csidebuild, asidebuild, aside.dig.build_size + Guard);
		cside.dig = aside.dig;
		aside.dig.build_buffer = (S32*)asidebuild;
		cside.dig.build_buffer = (S32*)csidebuild;
		mixclear(&cside.dig);
		args[0] = (int32_t)ptr32(&aside.dig);
		abicall(sym("L9d80b"), 1, args);
		abiok("L9d80b");
		if (!same(asidebuild, csidebuild, cside.dig.build_size + Guard)) {
			fail("mixclear: %d bytes: the build buffer differs", cside.dig.build_size);
			return;
		}
	}
}

/* the music's files, each in IMA ADPCM */
static const char *const music[] = {
	"JADPCM01.WAV", "JADPCM02.WAV", "JADPCM03.WAV", "JADPCM04.WAV",
	"JADPCM05.WAV", "JADPCM06.WAV", "JADPCM07.WAV", "JADPCM08.WAV",
	"JADPCM09.WAV", "JADPCM10.WAV", "JADPCM11.WAV", "JADPCM12.WAV",
	"JADPCM13.WAV", "JADPCM14.WAV", "JADPCM15.WAV", "JADPCM16.WAV",
	"JADPCM17.WAV", "JADPCM18.WAV", "LOGADPCM.WAV", "TADPCM1.WAV",
	"TADPCM2.WAV", "TADPCM3.WAV", "TADPCM4.WAV", "TADPCM5.WAV",
};

static uint32_t
le32(const uint8_t *p)
{
	return p[0] | p[1]<<8 | p[2]<<16 | (uint32_t)p[3]<<24;
}

/* A file of the game's in a block of its size and Slack, or NULL. */
static uint8_t*
readgame(const char *dir, const char *name, uint32_t *size)
{
	char path[1024];
	FILE *f;
	uint8_t *b;
	long n;

	snprintf(path, sizeof path, "%s/%s", gamedir, dir);
	if (strlen(path) + strlen(name) + 2 > sizeof path)
		return NULL;
	strcat(path, "/");
	strcat(path, name);
	f = fopen(path, "rb");
	if (f == NULL) {
		fail("mss: cannot open %s", path);
		return NULL;
	}
	if (fseek(f, 0, SEEK_END) != 0 || (n = ftell(f)) < 0 || fseek(f, 0, SEEK_SET) != 0) {
		fail("mss: cannot size %s", path);
		fclose(f);
		return NULL;
	}
	b = calloc(1, n + Slack);
	if (b == NULL || fread(b, 1, n, f) != (size_t)n) {
		fail("mss: cannot read %s", path);
		free(b);
		fclose(f);
		return NULL;
	}
	fclose(f);
	*size = n;
	return b;
}

/*
 * A RIFF WAVE's format and data chunks in the n bytes at b: its
 * channels, its block's bytes, the data's offset and bytes, 0 for none.
 */
static int
wavedata(const uint8_t *b, uint32_t n, uint32_t *chans, uint32_t *block, uint32_t *off, uint32_t *len)
{
	uint32_t i, size;

	*chans = 0;
	*len = 0;
	if (n < 12 || memcmp(b + 8, "WAVE", 4) != 0)
		return 0;
	for (i = 12; i + 8 <= n; i += 8 + size + (size & 1)) {
		size = le32(b + i + 4);
		if (memcmp(b + i, "fmt ", 4) == 0 && i + 24 <= n) {
			*chans = b[i + 10] | b[i + 11]<<8;
			*block = b[i + 20] | b[i + 21]<<8;
		} else if (memcmp(b + i, "data", 4) == 0) {
			*off = i + 8;
			*len = size < n - *off ? size : n - *off;
		}
		if (size > n)
			break;
	}
	return *chans != 0 && *len != 0;
}

static void
mixmusictest(void)
{
	static const uint32_t ops[] = { 0, Mvolume|Mdeststereo, Mresample, Mresample|Mvolume };
	static uint8_t *b, *a, *c;
	ADPCMDATA aa, ca;
	Mixer m;
	Regs r;
	uint32_t size, chans, block, off, len, op, at, end, words, run, fn, k, i;

	dosinit();
	for (i = 0; i < nelem(music); i++) {
		b = readgame("MUSIC", music[i], &size);
		if (b == NULL)
			return;
		if (!wavedata(b, size, &chans, &block, &off, &len)) {
			fail("mixmusic: %s: no format or data", music[i]);
			free(b);
			return;
		}
		a = malloc(len + Slack);
		c = malloc(len + Slack);
		if (a == NULL || c == NULL) {
			fail("mixmusic: out of memory");
			return;
		}
		memset(a, 0, len + Slack);
		memcpy(a, b + off, len);
		memcpy(c, a, len + Slack);
		free(b);
		op = Madpcm | (chans == 2 ? Msrcstereo|Mdeststereo : 0) | ops[i % nelem(ops)];
		if (chans == 2 && (op & Mvolume) && i % 2)
			op &= ~(uint32_t)Mdeststereo;
		memset(&aa, 0, sizeof aa);
		aa.blocksize = block;
		aa.offset = chans == 2 ? 32 : 16;
		ca = aa;
		for (k = 0; k < 512; k++)
			cvol[k] = avol[k] = rndin(0, 128);
		mixfrac = rnd();
		mixstep = (chans == 2 ? 4 : 2) * (uint32_t)rndin(1, 2);
		mixstepup = mixstep + (chans == 2 ? 4 : 2);
		setsym("Ld716c", mixfrac);
		setsym("Ld7170", mixstepup);
		setsym("Ld7174", mixstep);
		fn = routine("L9a87c", op);
		at = 0;
		while (at < len) {
			run = (uint32_t)rndin(1, 8192);
			end = at + run < len ? at + run : len;
			words = (uint32_t)rndin(1, 4096);
			memset(adest, 0, words*4 + Guard);
			memset(cdest, 0, words*4 + Guard);
			mixsrcend = c + end;
			mixbuildend = cdest + words*4;
			m.src = c + at;
			m.dest = cdest;
			m.frac = 0x80000000;
			m.vol = cvol;
			m.adpcm = &ca;
			mixmerge(&m, op);
			setsym("Ld7160", ptr32(a + end));
			setsym("Ld7168", ptr32(adest + words*4));
			regsinit(&r);
			r.esi = ptr32(a + at);
			r.edi = ptr32(adest);
			r.ecx = 0x80000000;
			r.edx = ptr32(avol);
			r.ebx = ptr32(&aa);
			regcall(fn, &r);
			if (!same(adest, cdest, words*4 + Guard) || !same(&aa, &ca, sizeof ca)) {
				fail("mixmusic: %s, operation %#x: the samples from byte %u differ", music[i], op, at);
				free(a);
				free(c);
				return;
			}
			k = (uint32_t)(m.src - c);
			run = r.esi - ptr32(a);
			if (!same(&run, &k, 4)) {
				fail("mixmusic: %s: the data at %u, want %u", music[i], k, run);
				free(a);
				free(c);
				return;
			}
			at = k;
		}
		free(a);
		free(c);
	}
}

/* The image's routine at name called with n arguments on its side of the files. */
static uint32_t
imagecall(char *name, int n, int32_t *args)
{
	uint32_t v;

	fileside = 0;
	v = (uint32_t)abicall(sym(name), n, args);
	abiok(name);
	fileside = 1;
	return v;
}

/* MSS's last error of the files set alike on both sides */
static void
seterr(void)
{
	uint32_t e;

	e = rnd();
	setsym("Lcf998", e);
	AIL_file_err = (S32)e;
}

/* whether both sides' last errors of the files agree, a failure reported after what */
static int
sameerr(char *what)
{
	uint32_t a;

	a = getsym("Lcf998");
	if (same(&a, &AIL_file_err, 4))
		return 1;
	fail("mssfile: %s's error %d, want %d", what, AIL_file_err, a);
	return 0;
}

/* whether both sides gave out and took back as many blocks, and hold as many files open */
static int
samekeep(char *what, int la, int lc)
{
	int a[2], c[2];

	a[0] = la;
	a[1] = openhandles(0);
	c[0] = lc;
	c[1] = openhandles(1);
	if (same(a, c, sizeof c))
		return 1;
	fail("mssfile: %s keeps %d blocks and %d files, want %d and %d", what, c[0], c[1], a[0], a[1]);
	return 0;
}

/* whether both sides' files of the names a and c are alike */
static int
samefile(char *what, char *a, char *c)
{
	Memfile *ma, *mc;
	uint32_t sa[2], sc[2];

	ma = findmem(a);
	mc = findmem(c);
	sa[0] = ma != NULL;
	sa[1] = ma != NULL ? ma->size : 0;
	sc[0] = mc != NULL;
	sc[1] = mc != NULL ? mc->size : 0;
	if (!same(sa, sc, sizeof sc) || (mc != NULL && !same(ma != NULL ? ma->data : NULL, mc->data, mc->size))) {
		fail("mssfile: %s leaves the file of %u bytes, want %u", what, sc[1], sa[1]);
		return 0;
	}
	return 1;
}

/* both sides' files made read-only, or writable */
static void
setreadonly(int ro)
{
	Memfile *m;

	m = findmem("ma");
	if (m != NULL)
		m->readonly = ro;
	m = findmem("mc");
	if (m != NULL)
		m->readonly = ro;
}

/* a fault of the opens, now and then */
static int
rndopenfault(int one)
{
	return rnd() % one == 0 ? 1 + (int)(rnd() % 2) : 0;
}

/*
 * The files' and memory's functions of mssfile.asm, both sides: files
 * written, appended, sized and read, read-only at times, their opens
 * failing, giving -1 or 0, their seeks failing, their reads and writes
 * short, MSS's allocator out of memory, and its last error set at random
 * before each call. The host's locks and DOS's memory, ours alone.
 */
static void
mssfiletest(void)
{
	static uint8_t buf[4096], abuf[Nbuf], cbuf[Nbuf];
	static const S32 ones[10] = { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };
	int32_t args[3];
	uint32_t n, a, c, size, realfar, sel, s0;
	uint8_t *ab, *cb;
	void *lin, *spare;
	S32 got[10];
	int k, ai, ci, la, lc, l0, way, into;

	dosinit();
	allocinit();
	memset(abuf, 0, sizeof abuf);
	memset(cbuf, 0, sizeof cbuf);
	for (k = 0; k < 600; k++) {
		setreadonly(rnd() % 8 == 0);
		n = rnd() % 8 == 0 ? 0 : rnd() % sizeof buf;
		rndbytes(buf, n);
		writelimit = rnd() % 8 == 0 ? rnd() % sizeof buf : 0;
		openfault = rndopenfault(8);
		way = k % 2;
		args[0] = (int32_t)ptr32("ma");
		args[1] = (int32_t)ptr32(buf);
		args[2] = (int32_t)n;
		seterr();
		a = imagecall(way ? "L6ff60" : "L6fed0", 3, args);
		c = (uint32_t)(way ? AIL_file_write("mc", buf, n) : AIL_file_append("mc", buf, n));
		writelimit = 0;
		openfault = 0;
		if (!same(&a, &c, 4)) {
			fail("mssfile: AIL_file_%s of %u bytes gives %d, want %d", way ? "write" : "append", n, c, a);
			return;
		}
		if (!samefile(way ? "AIL_file_write" : "AIL_file_append", "ma", "mc") || !sameerr(way ? "AIL_file_write" : "AIL_file_append")
		|| !samekeep(way ? "AIL_file_write" : "AIL_file_append", 0, 0))
			return;
		size = findmem("mc") != NULL ? findmem("mc")->size : 0;

		openfault = rndopenfault(16);
		seekfault = rnd() % 16 == 0;
		seterr();
		args[0] = (int32_t)ptr32("ma");
		a = imagecall("L700f0", 1, args);
		c = (uint32_t)AIL_file_size("mc");
		openfault = 0;
		seekfault = 0;
		if (!same(&a, &c, 4)) {
			fail("mssfile: AIL_file_size %d, want %d", c, a);
			return;
		}
		if (!sameerr("AIL_file_size") || !samekeep("AIL_file_size", 0, 0))
			return;

		into = rnd() % 3;
		openfault = rndopenfault(16);
		setallocfault(into != 0 && rnd() % 8 == 0);
		readlimit = rnd() % 8 == 0 ? 1 + rnd() % (size + 1) : 0;
		seterr();
		args[0] = (int32_t)ptr32("ma");
		args[1] = into == 0 ? (int32_t)ptr32(abuf) : into == 1 ? 0 : -1;
		la = live[0];
		ab = (uint8_t*)(uintptr_t)imagecall("L6fff0", 2, args);
		la = live[0] - la;
		lc = live[1];
		cb = AIL_file_read("mc", into == 0 ? cbuf : into == 1 ? NULL : (void*)-1);
		lc = live[1] - lc;
		openfault = 0;
		setallocfault(0);
		readlimit = 0;
		ai = into == 0 ? ab == abuf : ab != NULL;
		ci = into == 0 ? cb == cbuf : cb != NULL;
		if (!same(&ai, &ci, sizeof ci)) {
			fail("mssfile: AIL_file_read into %s gives %p, want %p", into == 0 ? "a buffer" : into == 1 ? "a block" : "a block with the size", (void*)cb, (void*)ab);
			return;
		}
		if (into == 0 && !same(abuf, cbuf, size)) {
			fail("mssfile: AIL_file_read into a buffer reads otherwise");
			firstdiff(abuf, cbuf, size);
			return;
		}
		if (into != 0 && cb != NULL && (!same(ab != NULL ? ab - 4 : NULL, cb - 4, 4) || !same(ab, cb, into == 1 ? size : size + 4))) {
			fail("mssfile: AIL_file_read into %s reads otherwise", into == 1 ? "a block" : "a block with the size");
			return;
		}
		if (!sameerr("AIL_file_read") || !samekeep("AIL_file_read", la, lc))
			return;
		if (into != 0 && cb != NULL) {
			args[0] = (int32_t)ptr32(ab);
			la = live[0];
			imagecall("L703b0", 1, args);
			la = live[0] - la;
			lc = live[1];
			AIL_mem_free_lock(cb);
			lc = live[1] - lc;
			if (!samekeep("AIL_mem_free_lock", la, lc))
				return;
		}
		setreadonly(0);
		if (rnd() % 4 == 0 || size > Nbuf - sizeof buf) {
			dropmem("ma");
			dropmem("mc");
		}
		if (rnd() % 16 == 0)
			closeall();
	}
	closeall();
	seterr();
	args[0] = (int32_t)ptr32("none");
	a = imagecall("L700f0", 1, args);
	c = (uint32_t)AIL_file_size("none");
	if (!same(&a, &c, 4) || !sameerr("AIL_file_size of a missing file"))
		return;
	seterr();
	args[1] = 0;
	ab = (uint8_t*)(uintptr_t)imagecall("L6fff0", 2, args);
	cb = AIL_file_read("none", NULL);
	ai = ab == NULL;
	ci = cb == NULL;
	if (!same(&ai, &ci, sizeof ci) || !sameerr("AIL_file_read of a missing file"))
		return;
	a = imagecall("L70150", 0, args);
	c = (uint32_t)AIL_file_error();
	if (!same(&a, &c, 4)) {
		fail("mssfile: AIL_file_error %d, want %d", c, a);
		return;
	}
	dropmem("ma");
	dropmem("mc");

	got[0] = AIL_vmm_lock_range(buf, buf + sizeof buf - 1);
	got[1] = AIL_vmm_unlock_range(buf, buf + sizeof buf - 1);
	got[2] = AIL_vmm_lock(buf, sizeof buf);
	got[3] = AIL_vmm_unlock(buf, sizeof buf);
	lin = NULL;
	realfar = sel = 0x5a5a5a5a;
	s0 = sizes[1];
	l0 = live[1];
	got[4] = mssdosalloc(4096, &lin, &realfar, &sel);
	got[5] = realfar == 0;
	got[6] = sel == 0;
	got[7] = lin != NULL && sizes[1] == s0*31 + 4096*16;
	setallocfault(1);
	got[8] = mssdosalloc(16, &spare, &realfar, &sel) == 0;
	setallocfault(0);
	if (lin != NULL) {
		memset(lin, 0x5a, 4096*16);
		mssdosfree(lin, realfar, sel);
	}
	got[9] = live[1] == l0;
	if (!same(ones, got, sizeof got)) {
		for (k = 0; got[k] == 1; k++)
			;
		fail("mssfile: the host's locks and DOS's memory give %d in place %d, want 1", got[k], k);
	}
}

/*
 * DOS's memory below 1 MB, which real-mode addresses reach: the pages
 * the image leaves free, mapped on both sides at their own addresses,
 * where the image's DOS memory comes from and the drivers' real-mode
 * strings lie. A replay keeps the whole megabyte where its host gives
 * memory, from dosbase on: MSS's linearof and the tests' low add it to
 * a linear address, and a test keeps its host addresses out of what it
 * digests.
 */
enum
{
	Lowa = 0xa5000,	/* the strings' */
	Lowasize = 0xb000,
	Lowb = 0xb1000,	/* the image's DOS memory */
	Lowbsize = 0xf000,
	Lowsize = 1<<20,	/* the megabyte a replay keeps */
};

enum
{
	Imageddt = Lowa + 0x400,	/* the digital driver's tables in the image's low memory */
	Imagedst = Lowa + 0x800,
};

static uint32_t	lownext;	/* the image's next paragraph of DOS memory */

/* the host's pointer to the linear address a below 1 MB */
static void*
low(uint32_t a)
{
	return (void*)(dosbase + a);
}

#ifndef REPLAY
/* whether n bytes are mapped at the address at */
static int
fixedmap(uint32_t at, uint32_t n)
{
	void *p;

	p = mmap((void*)(uintptr_t)at, n, PROT_READ|PROT_WRITE, MAP_PRIVATE|MAP_ANONYMOUS|MAP_FIXED_NOREPLACE, -1, 0);
	return p == (void*)(uintptr_t)at;
}

/* whether DOS's memory is there: the pages the image leaves free, at their own addresses */
static int
lowmap(void)
{
	return fixedmap(Lowa, Lowasize) && fixedmap(Lowb, Lowbsize);
}
#else
/* whether DOS's memory is there: the replay's megabyte of zeros, from dosbase */
static int
lowmap(void)
{
	void *p;

	p = calloc(1, Lowsize);
	if (p == NULL)
		return 0;
	dosbase = (uintptr_t)p;
	return 1;
}
#endif

/* the low memory mapped, once, or the run ended, and the image's DOS memory all free */
static void
lowinit(void)
{
	static int done;

	if (!done) {
		if (!lowmap()) {
			fail("mss: cannot map DOS's memory below 1 MB");
			exit(2);
		}
		done = 1;
	}
	memset(low(Lowa), 0, Lowasize);
	memset(low(Lowb), 0, Lowbsize);
	lownext = Lowb;
}

/* the real-mode address of a linear one below 1 MB */
static uint32_t
realaddr(uint32_t a)
{
	return (a >> 4) << 16 | (a & 0xf);
}

S32	imagedosalloc(U32 paragraphs, uint32_t *linear, U32 *realfar, U32 *sel);
void	imagedosfree(uint32_t linear, U32 realfar, U32 sel);

static int	dosreal;	/* the image's DOS memory given its real-mode address, which its digital driver reads */

/*
 * The image's DOS memory, as mssfile.asm L70320 took it from DPMI, its
 * selector 0 and its real-mode address 0 as a host's, which the traces
 * print, or the block's where dosreal asks for it, and its freeing,
 * which takes the last block given back.
 */
S32
imagedosalloc(U32 paragraphs, uint32_t *linear, U32 *realfar, U32 *sel)
{
	if (allocfails(0) || paragraphs > (Lowb + Lowbsize - lownext) / 16)
		return 0;
	*linear = lownext;
	*realfar = dosreal ? (lownext >> 4) << 16 : 0;
	*sel = 0;
	memset(low(lownext), Junk, paragraphs * 16);
	live[0]++;
	sizes[0] = sizes[0]*31 + paragraphs*16;
	numblock(0, (uint8_t*)(uintptr_t)lownext, paragraphs > 0 ? paragraphs*16 : 1);
	lownext += paragraphs * 16;
	return 1;
}

void
imagedosfree(uint32_t linear, U32 realfar, U32 sel)
{
	int i;

	(void)realfar;
	(void)sel;
	live[0]--;
	for (i = nblocks[0] - 1; i >= 0; i--)
		if (blocks[0][i].p == (uint8_t*)(uintptr_t)linear && !blocks[0][i].freed) {
			if (linear + blocks[0][i].n == lownext)
				lownext = linear;
			break;
		}
	numblock(0, (uint8_t*)(uintptr_t)linear, 0);
}

enum
{
	Ncalls = 4096,	/* the requests a test's driver logs */
};

typedef struct Call Call;

/* a request of the driver, logged: its registers, the header's I/O parameters and scratch */
struct Call
{
	S16	r[6];
	S16	io[4];
	char	scratch[16];
	S32	reserved[4];
};

static Call	calls[2][Ncalls];
static int	ncalls[2];
static S32	drivervdm;	/* AIL_ALLOW_VDM_EXECUTION at the last DRV_GET_INFO */

/*
 * The test's driver, both sides': each request logged, DRV_PARSE_ENV
 * failing for a scratch begun with x and otherwise reading the I/O
 * parameters from it, the other requests answering their registers
 * mixed.
 */
static void
testdriver(int side, VDI_HDR *h, VDI_CALL *r)
{
	Call *c;
	S8 *s;
	int k;

	if (ncalls[side] < (int)Ncalls) {
		c = &calls[side][ncalls[side]++];
		c->r[0] = r->AX;
		c->r[1] = r->BX;
		c->r[2] = r->CX;
		c->r[3] = r->DX;
		c->r[4] = r->SI;
		c->r[5] = r->DI;
		c->io[0] = h->IO.IO;
		c->io[1] = h->IO.IRQ;
		c->io[2] = h->IO.DMA_8_bit;
		c->io[3] = h->IO.DMA_16_bit;
		memcpy(c->scratch, h->scratch, sizeof c->scratch);
		memcpy(c->reserved, h->IO.IO_reserved, sizeof c->reserved);
		/* the registers the image's requests hold as its stack left them */
		if ((U16)r->AX == DRV_VERIFY_IO)
			c->r[2] = c->r[4] = c->r[5] = 0;
		if ((U16)r->AX == DIG_START_P_CMD)
			c->r[4] = c->r[5] = 0;
	}
	if ((U16)r->AX == DRV_GET_INFO) {
		drivervdm = AIL_preference[AIL_ALLOW_VDM_EXECUTION];
		r->AX = Imageddt & 0xf;
		r->DX = (S16)(Imageddt >> 4);
		r->BX = Imagedst & 0xf;
		r->CX = (S16)(Imagedst >> 4);
		return;
	}
	if ((U16)r->AX == DRV_VERIFY_IO) {
		r->AX = h->IO.IO == 0x220;
		return;
	}
	if ((U16)r->AX == DRV_PARSE_ENV) {
		s = h->scratch;
		if (s[0] == 'x') {
			r->AX = -1;
			return;
		}
		h->IO.IO = 0;
		for (k = 0; s[k] != '\0' && k < 4; k++)
			h->IO.IO = (S16)((U16)h->IO.IO << 4 ^ (s[k] & 0xf));
		h->IO.IRQ = (S16)strlen((char*)s);
		h->IO.DMA_8_bit = s[0];
		h->IO.IO_reserved[1] = s[1];
		r->AX = 0;
		return;
	}
	r->AX = (S16)((U16)r->AX ^ (U16)r->CX ^ (U16)r->DX << 1);
	r->BX = (S16)(r->BX + 1);
	r->CX = (S16)(r->CX ^ 0x5a5a);
	r->DX = (S16)~r->DX;
	r->SI = (S16)(r->SI + r->DI);
	r->DI = (S16)(r->DI - 1);
}

/* ours, the port's driver's call */
static void
ourcall(Digdriver *d, VDI_CALL *r)
{
	testdriver(1, &d->hdr, r);
}

#ifndef REPLAY
/*
 * The image's int 66h in real mode through DPMI 0300h: the driver of
 * the number in BX, the registers of the structure at s.
 */
static void
imagerealcall(uint32_t s)
{
	uint8_t *p, *drvr;
	VDI_CALL r;
	U32 a;

	p = (uint8_t*)(uintptr_t)s;
	r.AX = (S16)(p[0x1c] | p[0x1d]<<8);
	r.BX = (S16)(p[0x10] | p[0x11]<<8);
	r.CX = (S16)(p[0x18] | p[0x19]<<8);
	r.DX = (S16)(p[0x14] | p[0x15]<<8);
	r.SI = (S16)(p[4] | p[5]<<8);
	r.DI = (S16)(p[0] | p[1]<<8);
	if ((U16)r.BX >= 16) {
		fail("mss: the image calls the driver %d", r.BX);
		return;
	}
	memcpy(&a, (uint8_t*)sym("L11f934") + 4*(U16)r.BX, 4);
	drvr = (uint8_t*)(uintptr_t)a;
	memcpy(&a, drvr + 8, 4);
	testdriver(0, (VDI_HDR*)(uintptr_t)a, &r);
	p[0x1c] = r.AX;
	p[0x1d] = (U16)r.AX >> 8;
	p[0x10] = r.BX;
	p[0x11] = (U16)r.BX >> 8;
	p[0x18] = r.CX;
	p[0x19] = (U16)r.CX >> 8;
	p[0x14] = r.DX;
	p[0x15] = (U16)r.DX >> 8;
	p[4] = r.SI;
	p[5] = (U16)r.SI >> 8;
	p[0] = r.DI;
	p[1] = (U16)r.DI >> 8;
}
#endif

/*
 * The PC as MSS's timers see it, each side's apart: channel 0 of the
 * PIT, its divisor written a byte at a time after a mode and its count
 * latched and read, and IRQ 0's handler. The count falls by a step'th
 * of the period at each latch and wraps at the divisor, counting an
 * interrupt on the side's timers.
 */
typedef struct Pit Pit;

struct Pit
{
	U32	divisor;	/* the last one set, 0 for 65536 */
	U32	sets;	/* the divisors set */
	U32	count;	/* the count now, from the period down to 1 */
	U32	step;	/* its fall at each latch, the period over step, 0 for a clock that stands */
	U32	low;	/* the low byte of a divisor written */
	int	high;	/* the next byte of a divisor is the high one */
	int	readhigh;	/* the next read of the latch gives the high byte */
	U32	latch;	/* the count latched */
	int	irq0;	/* IRQ 0 MSS's */
};

static Pit	pits[2];	/* the image's, then ours */

/* the side's count of interrupts, its timers' */
static U32*
sideticks(int k)
{
	return k == 0 ? (U32*)sym("Ld10c0") : &timerticks;
}

/* the count after a latch's fall */
static U32
pitnow(int k)
{
	Pit *p;
	U32 period, fall;

	p = &pits[k];
	if (p->step != 0) {
		period = p->divisor != 0 ? p->divisor : 0x10000;
		fall = period / p->step;
		if (fall == 0)
			fall = 1;
		if (p->count <= fall) {
			p->count += period;
			(*sideticks(k))++;
		}
		p->count -= fall;
	}
	return p->count;
}

void
msspit(U32 divisor)
{
	pits[1].divisor = divisor;
	pits[1].sets++;
}

U32
msspitcount(void)
{
	return pitnow(1);
}

void
mssirq0(S32 held)
{
	pits[1].irq0 = held;
}

/* our side's flags, the interrupts' IF among them, which mssdisable and mssrestore hold */
static U32	ourflags = 0x202;

U32
mssdisable(void)
{
	U32 f;

	f = ourflags;
	ourflags &= ~0x200u;
	return f;
}

void
mssrestore(U32 flags)
{
	ourflags = (ourflags & ~0x200u) | (flags & 0x200);
}

enum
{
	Nenv = 6,	/* the strings of the test's environment */
};

/* the environment and the clock of the test, both sides' */
static char	*envnames[Nenv], *envvalues[Nenv];
static char	testtime[] = "Thu Jul 03 16:37:50 1997\n";

/* The test's environment emptied. */
static void
envclear(void)
{
	int i;

	for (i = 0; i < Nenv; i++)
		envnames[i] = NULL;
}

char*
mssenv(char *name)
{
	int i;

	for (i = 0; i < Nenv; i++)
		if (envnames[i] != NULL && strcmp(envnames[i], name) == 0)
			return envvalues[i];
	return NULL;
}

char*
msstime(void)
{
	return testtime;
}

#ifndef REPLAY
void	stubtick0(void);
void	stubtick1(void);
void	stubdestroy(void);
void	stubdosalloc(void);
void	stubdosfree(void);
void	stubgetenv(void);
void	stubasctime(void);
void	stubreturn(void);
void	oldirq0(void);
void	callirq0(uint32_t handler);
uint32_t	codesel(void);
uint32_t	datasel(void);
void	imagetick(U32 k, U32 user);
void	imagedestroy(U32 descriptor);

/*
 * The image's timers' callbacks, which log their calls (Pascal's, as
 * MSS calls them, on the handler's small stack), a driver's destructor,
 * which sums the descriptors it is called for, its C library's getenv
 * and asctime as the tests give them, a routine that returns,
 * the BIOS's handler of IRQ 0 that MSS chains to, and an interrupt of
 * IRQ 0 into the handler at handler.
 */
__asm__(
	".text\n"
	"stubtick0:\n"
	"	pushl %ecx\n"
	"	pushl %edx\n"
	"	pushl 12(%esp)\n"
	"	pushl $0\n"
	"	call imagetick\n"
	"	addl $8, %esp\n"
	"	popl %edx\n"
	"	popl %ecx\n"
	"	ret $4\n"
	"stubtick1:\n"
	"	pushl %ecx\n"
	"	pushl %edx\n"
	"	pushl 12(%esp)\n"
	"	pushl $1\n"
	"	call imagetick\n"
	"	addl $8, %esp\n"
	"	popl %edx\n"
	"	popl %ecx\n"
	"	ret $4\n"
	"stubdestroy:\n"
	"	pushl %ecx\n"
	"	pushl %edx\n"
	"	pushl 12(%esp)\n"
	"	call imagedestroy\n"
	"	addl $4, %esp\n"
	"	popl %edx\n"
	"	popl %ecx\n"
	"	ret\n"
	"stubgetenv:\n"
	"	pushl %ecx\n"
	"	pushl %edx\n"
	"	pushl %eax\n"
	"	call mssenv\n"
	"	addl $4, %esp\n"
	"	popl %edx\n"
	"	popl %ecx\n"
	"	ret\n"
	"stubasctime:\n"
	"	pushl %ecx\n"
	"	pushl %edx\n"
	"	call msstime\n"
	"	popl %edx\n"
	"	popl %ecx\n"
	"	ret\n"
	"stubreturn:\n"
	"	ret\n"
	"stubdosalloc:\n"
	"	pushl %ecx\n"
	"	pushl %edx\n"
	"	pushl 24(%esp)\n"
	"	pushl 24(%esp)\n"
	"	pushl 24(%esp)\n"
	"	pushl 24(%esp)\n"
	"	call imagedosalloc\n"
	"	addl $16, %esp\n"
	"	popl %edx\n"
	"	popl %ecx\n"
	"	ret\n"
	"stubdosfree:\n"
	"	pushl %ecx\n"
	"	pushl %edx\n"
	"	pushl 20(%esp)\n"
	"	pushl 20(%esp)\n"
	"	pushl 20(%esp)\n"
	"	call imagedosfree\n"
	"	addl $12, %esp\n"
	"	popl %edx\n"
	"	popl %ecx\n"
	"	ret\n"
	"oldirq0:\n"
	"	iret\n"
	"callirq0:\n"
	"	pushl %ebp\n"
	"	movl %esp, %ebp\n"
	"	pushl %ebx\n"
	"	pushl %esi\n"
	"	pushl %edi\n"
	"	movl 8(%ebp), %eax\n"
	"	pushfl\n"
	"	pushl %cs\n"
	"	call *%eax\n"
	"	popl %edi\n"
	"	popl %esi\n"
	"	popl %ebx\n"
	"	popl %ebp\n"
	"	ret\n"
	"codesel:\n"
	"	xorl %eax, %eax\n"
	"	movw %cs, %ax\n"
	"	ret\n"
	"datasel:\n"
	"	xorl %eax, %eax\n"
	"	movw %ds, %ax\n"
	"	ret\n"
);

/* the image's port I/O, the PIT's and the interrupt controller's */
static void
imageout(uint32_t port, uint32_t v)
{
	Pit *p;

	p = &pits[0];
	switch (port) {
	case 0x43:
		if (v == 0x34)
			p->high = 0;
		else if (v == 0) {
			p->latch = pitnow(0);
			p->readhigh = 0;
		} else
			fail("mss: the image sets the PIT's mode %#x", v);
		return;
	case 0x40:
		if (p->high) {
			p->divisor = p->low | v<<8;
			p->sets++;
		} else
			p->low = v;
		p->high ^= 1;
		return;
	case 0x20:
		return;
	}
	fail("mss: the image writes %#x to port %#x", v, port);
}

static uint32_t
imagein(uint32_t port)
{
	Pit *p;
	uint32_t v;

	p = &pits[0];
	if (port != 0x40) {
		fail("mss: the image reads port %#x", port);
		return 0xff;
	}
	v = p->readhigh ? p->latch >> 8 : p->latch;
	p->readhigh ^= 1;
	return v & 0xff;
}

/* the image's calls of DOS and DPMI for IRQ 0 and Windows' timer */
static void
imageint(int n, Regs *r, uint32_t *flags)
{
	switch (n) {
	case 0x2f:
		if ((r->eax & 0xffff) == 0x1684)
			return;
		break;
	case 0x31:
		if ((r->eax & 0xffff) == 0x200) {
			r->ecx = 0xf000;
			r->edx = 0xfea5;
			*flags &= ~1u;
			return;
		}
		if ((r->eax & 0xffff) == 0x300 && (r->ebx & 0xff) == 0x66) {
			imagerealcall(r->edi);
			*flags &= ~1u;
			return;
		}
		break;
	case 0x21:
		if ((r->eax & 0xff00) == 0x3500) {
			r->ebx = addr(oldirq0);
			return;
		}
		if ((r->eax & 0xff00) == 0x2500) {
			if ((r->eax & 0xff) == 8)
				pits[0].irq0 = r->edx == (uint32_t)sym("L8c312");
			return;
		}
		break;
	}
	fail("mss: the image calls int %#x with EAX %#x", n, r->eax);
}

/* the image's routine made a jump to a routine that returns 0 */
static void
givezero(char *name)
{
	static const uint8_t zero[] = { 0x31, 0xc0, 0xc3 };

	memcpy((void*)sym(name), zero, sizeof zero);
}
#else
void	imagetick(U32 k, U32 user);
void	imagedestroy(U32 descriptor);
#define stubtick0	stubnone
#define stubtick1	stubnone
#define stubdestroy	stubnone
#define stubdosalloc	stubnone
#define stubdosfree	stubnone
#define stubgetenv	stubnone
#define stubasctime	stubnone
#define stubreturn	stubnone
#define oldirq0	stubnone

static void
callirq0(uint32_t handler)
{
	(void)handler;
}

static uint32_t
codesel(void)
{
	return 0;
}

static uint32_t
datasel(void)
{
	return 0;
}

static void
givezero(char *name)
{
	(void)name;
}
#endif

/*
 * The image's hardware, its C library and its calls of DPMI turned to
 * the test's, once.
 */
static void
pcinit(void)
{
	static int done;

	if (done)
		return;
	done = 1;
	dosinit();
	jumpto("getenv_", stubgetenv);
	jumpto("time_", stubreturn);
	jumpto("localtime_", stubreturn);
	jumpto("asctime_", stubasctime);
	jumpto("L70320", stubdosalloc);
	jumpto("L702e0", stubdosfree);
	givezero("_AIL_API_get_real_vect");
	givezero("_AIL_API_set_real_vect");
	givezero("_AIL_API_set_USE16_ISR");
	givezero("_AIL_API_restore_USE16_ISR");
}

/* The image's code that runs, its port I/O and interrupts the test's. */
static void
imageon(void)
{
	fileside = 0;
#ifndef REPLAY
	faulton(imageout, imagein, imageint);
#endif
}

static void
imageoff(void)
{
#ifndef REPLAY
	faultoff();
#endif
	fileside = 1;
}

enum
{
	Ntick = 4096,	/* the calls of the timers' callbacks a test logs */
};

/* each side's calls of the timers' callbacks: the callback's number and the value */
static U32	ticklog[2][Ntick];
static int	nticks[2];

void
imagetick(U32 k, U32 user)
{
	if (nticks[0] < Ntick)
		ticklog[0][nticks[0]++] = k<<24 ^ user;
}

static void AILCALLBACK
ourtick0(U32 user)
{
	if (nticks[1] < Ntick)
		ticklog[1][nticks[1]++] = 0u<<24 ^ user;
}

static void AILCALLBACK
ourtick1(U32 user)
{
	if (nticks[1] < Ntick)
		ticklog[1][nticks[1]++] = 1u<<24 ^ user;
}

/* the number of the driver at the address a, a timer's value, on side k: 1 and up, or 0 */
static U32
driverof(U32 a, int k)
{
	U32 v;
	int i;

	for (i = 0; i < 16; i++) {
		if (k == 0)
			memcpy(&v, (uint8_t*)sym("L11f934") + 4*i, 4);
		else
			v = (U32)(uintptr_t)AIL_drivers[i];
		if (v != 0 && v == a)
			return i + 1;
	}
	return 0;
}

typedef struct Timers Timers;

/*
 * The timers of mssasm.asm, laid out as the image's from Ld0f40 with
 * the PIT's after them, the callbacks by number: 0 for NULL, 1 and 2
 * the test's, 3 the drivers' service, 4 another, whose value, a
 * driver's address, goes by the driver's number, 0 where the timer is
 * free. The interrupts are on after each call, as MSS leaves them: on
 * the image's side, whose CLI and STI the test passes over, 1.
 */
struct Timers
{
	U32	callback[16];
	U32	status[16];
	U32	elapsed[16];
	U32	period[16];
	U32	pending[16];
	U32	user[16];
	U32	ticks;
	U32	lastms;
	U32	basems;
	U32	last;
	U32	divisor;
	U32	pitperiod;
	U32	depth;
	U32	locks;
	U32	pitdivisor;	/* the PIT's */
	U32	pitsets;
	U32	irq0;
	U32	iflag;	/* the interrupts on */
};

static void
gettimers(Timers *a, Timers *c)
{
	int i;
	uint32_t f;

	memcpy(a->callback, (void*)sym("Ld0f40"), 6*64);
	memcpy(&a->ticks, (void*)sym("Ld10c0"), 16);
	memcpy(&a->divisor, (void*)sym("Ld10e2"), 16);
	for (i = 0; i < 16; i++) {
		f = a->callback[i];
		a->callback[i] = f == 0 ? 0 : f == addr(stubtick0) ? 1 : f == addr(stubtick1) ? 2 : f == sym("L7ab80") ? 3 : 4;
		if (a->callback[i] >= 3)
			a->user[i] = a->status[i] != 0 ? driverof(a->user[i], 0) : 0;
	}
	a->pitdivisor = pits[0].divisor;
	a->pitsets = pits[0].sets;
	a->irq0 = pits[0].irq0;
	a->iflag = 1;
	for (i = 0; i < 16; i++) {
		c->callback[i] = timercallback[i] == NULL ? 0 : timercallback[i] == ourtick0 ? 1 : timercallback[i] == ourtick1 ? 2
			: timercallback[i] == driverserve ? 3 : 4;
		c->status[i] = timerstatus[i];
		c->elapsed[i] = timerelapsed[i];
		c->period[i] = timerperiod[i];
		c->pending[i] = timerpending[i];
		c->user[i] = timeruser[i];
		if (c->callback[i] >= 3)
			c->user[i] = timerstatus[i] != 0 ? driverof(timeruser[i], 1) : 0;
	}
	c->ticks = timerticks;
	c->lastms = timerlastms;
	c->basems = timerbasems;
	c->last = timerlast;
	c->divisor = pitdivisor;
	c->pitperiod = pitperiod;
	c->depth = timerdepth;
	c->locks = timerlocks;
	c->pitdivisor = pits[1].divisor;
	c->pitsets = pits[1].sets;
	c->irq0 = pits[1].irq0;
	c->iflag = (ourflags & 0x200) != 0;
}

/* the state t on both sides */
static void
settimers(Timers *t)
{
	Timers a;
	int i;

	a = *t;
	for (i = 0; i < 16; i++)
		a.callback[i] = t->callback[i] == 1 ? addr(stubtick0) : t->callback[i] == 2 ? addr(stubtick1) : 0;
	memcpy((void*)sym("Ld0f40"), a.callback, 6*64);
	memcpy((void*)sym("Ld10c0"), &a.ticks, 16);
	memcpy((void*)sym("Ld10e2"), &a.divisor, 16);
	for (i = 0; i < 16; i++) {
		timercallback[i] = t->callback[i] == 1 ? ourtick0 : t->callback[i] == 2 ? ourtick1 : NULL;
		timerstatus[i] = t->status[i];
		timerelapsed[i] = t->elapsed[i];
		timerperiod[i] = t->period[i];
		timerpending[i] = t->pending[i];
		timeruser[i] = t->user[i];
	}
	timerticks = t->ticks;
	timerlastms = t->lastms;
	timerbasems = t->basems;
	timerlast = t->last;
	pitdivisor = t->divisor;
	pitperiod = t->pitperiod;
	timerdepth = t->depth;
	timerlocks = t->locks;
	for (i = 0; i < 2; i++) {
		pits[i].divisor = t->pitdivisor;
		pits[i].sets = t->pitsets;
		pits[i].irq0 = t->irq0;
	}
	ourflags = 0x202;
}

/* whether both sides' timers agree, a failure reported after what */
static int
sametimers(char *what)
{
	Timers a, c;
	int i;
	U32 *x, *y;

	gettimers(&a, &c);
	if (same(&a, &c, sizeof c))
		return 1;
	x = (U32*)&a;
	y = (U32*)&c;
	for (i = 0; i < (int)(sizeof c / 4); i++)
		if (x[i] != y[i]) {
			fail("%s: the timers' long %d is %#x, want %#x", what, i, y[i], x[i]);
			break;
		}
	return 0;
}

/* a timer's period: a few microseconds, a usual one, or one of the BIOS's and past */
static U32
rndperiod(void)
{
	switch (rnd() % 4) {
	case 0:
		return 1 + rnd() % 200;
	case 1:
		return 54925 + rnd() % 100 - 50;
	default:
		return 1000 + rnd() % 100000;
	}
}

/*
 * Random timers the image runs: their periods past 0, their time within
 * a few periods, their calls due few.
 */
static void
rndtimers(Timers *t)
{
	int i;

	memset(t, 0, sizeof *t);
	for (i = 0; i < 16; i++) {
		t->callback[i] = rnd() % 3;
		t->status[i] = rnd() % 3;
		t->period[i] = rndperiod();
		t->elapsed[i] = rnd() % (2*t->period[i]);
		t->pending[i] = rnd() % 4 == 0 ? rnd() % 4 : 0;
		t->user[i] = rnd();
	}
	t->ticks = rnd() % 100000;
	t->lastms = rnd() % 4 == 0 ? 0 : rnd() % 1000000;
	t->basems = rnd() % 1000000;
	t->last = rnd() % 4 == 0 ? 0 : t->ticks - rnd() % 100;
	t->divisor = rnd() % 0x10000;
	t->pitperiod = rndperiod();
	t->depth = rnd() % 8 == 0;
	t->locks = rnd() % 8 == 0 ? rnd() % 3 - 1 : 0;
	t->pitdivisor = rnd() % 0x10000;
	t->pitsets = rnd() % 16;
	t->irq0 = rnd() % 2;
}

/*
 * Timers of 1 ms at least and a PIT's divisor of as many counts, so
 * that a clock that falls at each latch wraps once at most in a read of
 * timerms, the clock from 0, so that AIL_delay waits from its time.
 */
static void
slowtimers(Timers *t)
{
	int i;

	for (i = 0; i < 16; i++)
		if (t->period[i] < 1000)
			t->period[i] += 1000;
	if (t->pitperiod < 1000)
		t->pitperiod += 1000;
	if (t->pitdivisor != 0 && t->pitdivisor < 1200)
		t->pitdivisor += 1200;
	t->lastms = 0;
	t->basems = 0;
}

/* the PITs at a count, standing or falling at each latch */
static void
setpits(U32 count, U32 step)
{
	pits[0].count = pits[1].count = count;
	pits[0].step = pits[1].step = step;
	pits[0].high = pits[1].high = 0;
	pits[0].readhigh = pits[1].readhigh = 0;
}

/*
 * A handle the image takes: a timer's, or -1 where the routine checks
 * it, or the BIOS's where the routine sets a period, as timerinit does.
 */
static HTIMER
rndhandle(int period)
{
	if (!period && rnd() % 8 == 0)
		return -1;
	return 4*(rnd() % (period ? 16 : 15));
}

/* the image's routine at name called with n arguments, its PC the test's */
static uint32_t
pccall(char *name, int n, int32_t *args)
{
	uint32_t v;

	imageon();
	v = (uint32_t)abicall(sym(name), n, args);
	imageoff();
	abiok(name);
	return v;
}

/*
 * The timers' functions of mssasm.asm on random timers, both sides: a
 * timer taken, its value, period, frequency and divisor set, one or all
 * started, stopped and released, the PIT's divisor read, the handles
 * those of the timers and -1, the interrupts counted few enough for the
 * clock's division. Ours alone takes the handles past them, which leave
 * the timers as they were, a period's second time too, once the first
 * paced the PIT, and a frequency of 0.
 */
static void
msstimerstest(void)
{
	static const HTIMER edges[] = { 61, 62, 63, 64, 68, 72, 76, 80, -4, -8, -2, 0x40000000 };
	Timers t, before, after;
	int32_t args[2];
	uint32_t a, c;
	int k, op, i;
	HTIMER h;

	pcinit();
	tracing = 0;
	setsym("L11f924", 0);
	for (k = 0; k < 4000; k++) {
		if (k % 8 == 0) {
			rndtimers(&t);
			t.depth = 0;
			t.ticks %= 1000;
			settimers(&t);
		}
		setpits(1 + rnd() % 0xffff, 0);
		op = rnd() % 12;
		h = rndhandle(op >= 2 && op <= 4);
		args[0] = h;
		args[1] = (int32_t)rnd();
		a = c = 0;
		switch (op) {
		case 0:
			i = rnd() % 3;
			args[0] = (int32_t)(i == 0 ? 0 : i == 1 ? addr(stubtick0) : addr(stubtick1));
			a = pccall("_AIL_API_register_timer", 1, args);
			c = AIL_API_register_timer(i == 0 ? NULL : i == 1 ? ourtick0 : ourtick1);
			break;
		case 1:
			a = pccall("_AIL_API_set_timer_user", 2, args);
			c = AIL_API_set_timer_user(h, args[1]);
			if (h == -1)
				a = c;
			break;
		case 2:
			args[1] = rndperiod();
			pccall("_AIL_API_set_timer_period", 2, args);
			AIL_API_set_timer_period(h, args[1]);
			break;
		case 3:
			args[1] = 1 + rnd() % 2000;
			pccall("_AIL_API_set_timer_frequency", 2, args);
			AIL_API_set_timer_frequency(h, args[1]);
			break;
		case 4:
			args[1] = rnd() % 4 == 0 ? 0 : (int32_t)rnd();
			pccall("_AIL_API_set_timer_divisor", 2, args);
			AIL_API_set_timer_divisor(h, args[1]);
			break;
		case 5:
			pccall("_AIL_API_start_timer", 1, args);
			AIL_API_start_timer(h);
			break;
		case 6:
			pccall("_AIL_API_stop_timer", 1, args);
			AIL_API_stop_timer(h);
			break;
		case 7:
			pccall("_AIL_API_release_timer_handle", 1, args);
			AIL_API_release_timer_handle(h);
			break;
		case 8:
			pccall("_AIL_API_start_all_timers", 0, args);
			AIL_API_start_all_timers();
			break;
		case 9:
			pccall("_AIL_API_stop_all_timers", 0, args);
			AIL_API_stop_all_timers();
			break;
		case 10:
			pccall("_AIL_API_release_all_timers", 0, args);
			AIL_API_release_all_timers();
			break;
		default:
			a = pccall("_AIL_API_interrupt_divisor", 0, args);
			c = AIL_API_interrupt_divisor();
			break;
		}
		if (!same(&a, &c, 4)) {
			fail("msstimers: operation %d on timer %d gives %#x, want %#x", op, h, c, a);
			return;
		}
		if (!sametimers("msstimers")) {
			fail("msstimers: after operation %d on timer %d with %#x", op, h, args[1]);
			return;
		}
	}
	for (k = 0; k < 400; k++) {
		rndtimers(&t);
		settimers(&t);
		gettimers(&before, &before);
		if (rnd() % 2)
			h = 61 + rnd() % 1000;
		else {
			h = 4*(rnd() % 15) + 1;
			h += rnd() % 3;
		}
		if (rnd() % 4 == 0)
			h = -2 - rnd() % 100;
		if (rnd() % 4 == 0)
			h = edges[rnd() % nelem(edges)];
		switch (rnd() % 6) {
		case 0:
			c = AIL_API_set_timer_user(h, rnd());
			break;
		case 1:
			AIL_API_start_timer(h);
			break;
		case 2:
			AIL_API_stop_timer(h);
			break;
		case 3:
			AIL_API_release_timer_handle(h);
			break;
		case 4:
			AIL_API_set_timer_period(h, 1000 + rnd() % 100000);
			gettimers(&before, &before);
			AIL_API_set_timer_period(h, 1000 + rnd() % 100000);
			c = 0;
			break;
		default:
			c = 0;
			AIL_API_set_timer_user(h, 0);
			break;
		}
		gettimers(&after, &after);
		if (!same(&before, &after, sizeof after)) {
			fail("msstimers: the timer %d off the handles changes the timers", h);
			return;
		}
	}
	rndtimers(&t);
	t.status[3] = 1;
	t.period[3] = 777;
	settimers(&t);
	AIL_API_set_timer_frequency(12, 0);
	c = timerperiod[3];
	a = 0;
	if (!same(&a, &c, 4))
		fail("msstimers: a frequency of 0 gives the period %u, want 0", c);
}

/*
 * MSS's clock in milliseconds on random timers, both sides: the PIT's
 * count read where it stands, at the edges of each millisecond too, the
 * interrupts counted, the last time given. Ours alone takes the time
 * past 4294967 seconds of the timers.
 */
static void
mssclocktest(void)
{
	Timers t;
	Regs r;
	uint32_t a, c, x, d, count;
	uint64_t q;
	int k;

	pcinit();
	for (k = 0; k < 20000; k++) {
		rndtimers(&t);
		if (k % 4 == 0)
			t.ticks = rnd();
		if (k % 3 == 0)
			t.pitperiod = rnd() % 0x10000;
		q = (uint64_t)t.pitperiod * t.ticks / 1000;
		if (q >> 32 != 0)
			t.ticks %= 100000;
		if (k % 5 == 0)
			t.divisor = rnd() % 8 == 0 ? 0 : rnd() % 16;
		if (k % 7 == 0)
			t.lastms = rnd();
		settimers(&t);
		setpits(k % 9 == 0 ? 0 : rnd() % 0x10000, 0);
		regsinit(&r);
		imageon();
		regcall(sym("L8c25e"), &r);
		imageoff();
		a = r.eax;
		c = timerms();
		if (!same(&a, &c, 4)) {
			fail("mssclock: ticks %u, period %u, divisor %u, count %u: %u ms, want %u", t.ticks, t.pitperiod, t.divisor, pits[1].count, c, a);
			return;
		}
		if (!sametimers("mssclock"))
			return;
	}
	for (k = 0; k < 2000; k++) {
		rndtimers(&t);
		t.lastms = 0;
		t.divisor = k % 2 ? 0 : 0x1000 + rnd() % 0xf000;
		settimers(&t);
		x = (k/2 % 56 * 1193181 + 999) / 1000;
		d = t.divisor != 0 ? t.divisor : 0x10000;
		count = d - x + k/112 % 3 - 1;
		if (count < 1 || count > 0xffff)
			continue;
		setpits(count, 0);
		regsinit(&r);
		imageon();
		regcall(sym("L8c25e"), &r);
		imageoff();
		a = r.eax;
		c = timerms();
		if (!same(&a, &c, 4)) {
			fail("mssclock: divisor %u, count %u at the edge of a millisecond: %u ms, want %u", t.divisor, count, c, a);
			return;
		}
	}
	for (k = 0; k < 200; k++) {
		rndtimers(&t);
		t.ticks = 0xffffffff - rnd() % 1000;
		t.pitperiod = 0x10000 + rnd() % 0x100000;
		t.lastms = 0;
		t.basems = rnd();
		settimers(&t);
		setpits(0, 0);
		q = (uint64_t)t.pitperiod * t.ticks / 1000;
		a = (uint32_t)q + t.basems;
		c = timerms();
		if (!same(&a, &c, 4)) {
			fail("mssclock: past 32 bits, %u ms, want %u", c, a);
			return;
		}
	}
}

/*
 * IRQ 0's handler on random timers, both sides: their time counted,
 * their callbacks called, those held by AIL_lock or an interrupt in
 * progress left, the BIOS's timer chained to. Ours alone takes a period
 * of 0 and a callback of NULL, which it skips.
 */
static void
msstickstest(void)
{
	Timers t, before, after;
	int k, i;

	pcinit();
	setsym("Ld10f2", datasel());
	setsym("Ld10d6", addr(oldirq0));
	setsym("Ld10da", codesel());
	for (k = 0; k < 20000; k++) {
		rndtimers(&t);
		for (i = 0; i < 16; i++)
			if (t.callback[i] == 0)
				t.callback[i] = 1 + rnd() % 2;
		if (k % 5 == 0)
			t.last = 0;
		settimers(&t);
		nticks[0] = nticks[1] = 0;
		imageon();
		callirq0(sym("L8c312"));
		imageoff();
		msstick();
		if (!sametimers("mssticks"))
			return;
		if (!same(&nticks[0], &nticks[1], sizeof nticks[1]) || !same(ticklog[0], ticklog[1], nticks[1]*sizeof ticklog[1][0])) {
			fail("mssticks: %d callbacks called, want %d", nticks[1], nticks[0]);
			return;
		}
	}
	for (k = 0; k < 200; k++) {
		rndtimers(&t);
		t.depth = 0;
		t.locks = 0;
		i = rnd() % 15;
		t.status[i] = 2;
		t.period[i] = 0;
		t.pending[i] = 0;
		t.callback[(i + 1) % 15] = 0;
		t.status[(i + 1) % 15] = 2;
		t.pending[(i + 1) % 15] = 1 + rnd() % 3;
		settimers(&t);
		gettimers(&before, &before);
		nticks[1] = 0;
		msstick();
		gettimers(&after, &after);
		if (after.elapsed[i] != before.elapsed[i] || after.pending[i] != 0 || after.pending[(i + 1) % 15] != 0) {
			fail("mssticks: a period of 0 or a callback of NULL runs on");
			return;
		}
		same(&after, &after, sizeof after);
	}
}

/* A file in memory renamed. */
static void
renamemem(char *old, char *new)
{
	Memfile *m;

	dropmem(new);
	m = findmem(old);
	if (m != NULL)
		snprintf(m->name, sizeof m->name, "%s", new);
}

typedef struct Api Api;

/* the state of mssapi.asm and mssstart.asm that both sides keep, its strings to their end */
struct Api
{
	S32	preference[20];
	U32	drivers[16];	/* 1 where a driver is installed */
	char	error[256];
	char	driverdir[256];
	S32	started;
	S32	tracing;
	S32	tracesys;
	S32	traceindent;
	S32	tracefile;
	S32	hooks;	/* MSS's allocator, getenv and sprintf its own */
	U32	files[2];	/* the trace's bytes and sum */
	U32	fileops;	/* the sum of the calls of the files */
	S32	open;	/* the handles open */
};

/* the bytes of a file in memory and their sum */
static void
memsum(char *name, U32 *f)
{
	Memfile *m;
	U32 i;

	f[0] = 0;
	f[1] = 0;
	m = findmem(name);
	if (m == NULL)
		return;
	f[0] = m->size;
	for (i = 0; i < m->size; i++)
		f[1] = f[1]*31 + m->data[i];
}

/* the string s into n bytes at d, 0 after its end */
static void
strto(char *d, char *s, size_t n)
{
	size_t k;

	for (k = 0; k + 1 < n && s[k] != '\0'; k++)
		d[k] = s[k];
	memset(d + k, 0, n - k);
}

static void
getapi(Api *a, Api *c, char *afile, char *cfile)
{
	int i;

	memset(a, 0, sizeof *a);
	memset(c, 0, sizeof *c);
	memcpy(a->preference, (void*)sym("L11fa74"), sizeof a->preference);
	for (i = 0; i < 16; i++)
		a->drivers[i] = ((U32*)sym("L11f934"))[i] != 0;
	strto(a->error, (char*)sym("_AIL_error"), sizeof a->error);
	strto(a->driverdir, (char*)sym("Lcf9d8"), sizeof a->driverdir);
	a->started = getsym("Lcf9b0");
	a->tracing = getsym("L11f924");
	a->tracesys = getsym("L11f928");
	a->traceindent = getsym("L11f920");
	a->tracefile = getsym("L11f930");
	a->hooks = getsym("Lcf99c") == sym("L8b5f0") && getsym("Lcf9a0") == sym("L8b5e0")
		&& getsym("Lcf9a4") == sym("L8b5d0") && getsym("Lcf9ac") == sym("L8b4e8");
	memsum(afile, a->files);
	a->fileops = fileops[0];
	a->open = openhandles(0);
	memcpy(c->preference, AIL_preference, sizeof c->preference);
	for (i = 0; i < 16; i++)
		c->drivers[i] = AIL_drivers[i] != NULL;
	strto(c->error, AIL_error, sizeof c->error);
	strto(c->driverdir, AIL_driverdir, sizeof c->driverdir);
	c->started = mssstarted;
	c->tracing = tracing;
	c->tracesys = tracesys;
	c->traceindent = traceindent;
	c->tracefile = tracefile;
	c->hooks = AIL_mem_malloc == mallochook && AIL_mem_free == freehook
		&& mssgetenv == getenvhook && msssprintf == tracesprintf;
	memsum(cfile, c->files);
	c->fileops = fileops[1];
	c->open = openhandles(1);
}

/* whether both sides' API agree, the files of their traces afile and cfile, a failure reported after what */
static int
sameapi(char *what, char *afile, char *cfile)
{
	Api a, c;
	Memfile *ma, *mc;

	getapi(&a, &c, afile, cfile);
	if (same(&a, &c, sizeof c))
		return 1;
	if (memcmp(a.preference, c.preference, sizeof c.preference) != 0)
		fail("%s: the preferences differ", what);
	else if (memcmp(a.error, c.error, sizeof c.error) != 0)
		fail("%s: the error is %.60s, want %.60s", what, c.error, a.error);
	else if (memcmp(a.files, c.files, sizeof c.files) != 0) {
		ma = findmem(afile);
		mc = findmem(cfile);
		fail("%s: the trace differs", what);
		if (ma != NULL && mc != NULL)
			fprintf(stderr, "image:\n%.*s\nours:\n%.*s\n", (int)ma->size, (char*)ma->data, (int)mc->size, (char*)mc->data);
	} else if (memcmp(a.driverdir, c.driverdir, sizeof c.driverdir) != 0)
		fail("%s: the driver directory %.60s, want %.60s", what, c.driverdir, a.driverdir);
	else if (a.fileops != c.fileops || a.open != c.open)
		fail("%s: the calls of the files differ, %d handles open, want %d", what, c.open, a.open);
	else if (memcmp(a.drivers, c.drivers, sizeof c.drivers) != 0)
		fail("%s: the drivers installed differ", what);
	else
		fail("%s: started %d, tracing %d, sys %d, depth %d, file %d, hooks %d, want %d %d %d %d %d %d", what,
			c.started, c.tracing, c.tracesys, c.traceindent, c.tracefile, c.hooks,
			a.started, a.tracing, a.tracesys, a.traceindent, a.tracefile, a.hooks);
	return 0;
}

/*
 * The API's state before a startup on both sides, as junk as the
 * game's memory, its table of drivers and the I/O parameters of the
 * digital driver last installed too: the trace on and its file
 * the handle 99, free in the test's DOS, the driver directory empty,
 * the sums of the calls of the files begun again, the allocator the
 * test's, the hooks of getenv and sprintf NULL.
 */
static void
apijunk(void)
{
	U8 io[sizeof digio];
	S32 p[20];
	U32 v;
	int i;

	for (i = 0; i < 20; i++)
		p[i] = (S32)rnd();
	memcpy((void*)sym("L11fa74"), p, sizeof p);
	memcpy(AIL_preference, p, sizeof p);
	for (i = 0; i < 16; i++) {
		v = rnd() | 1;
		memcpy((uint8_t*)sym("L11f934") + 4*i, &v, 4);
		AIL_drivers[i] = (Aildriver*)(uintptr_t)v;
	}
	memset((void*)sym("_AIL_error"), 'x', 255);
	memset(AIL_error, 'x', 255);
	rndbytes(io, sizeof io);
	memcpy((void*)sym("L11fac4"), io, sizeof io);
	memcpy(&digio, io, sizeof io);
	memset((void*)sym("Lcf9d8"), 0, 256);
	memset(AIL_driverdir, 0, sizeof AIL_driverdir);
	setsym("Lcf9b0", 0);
	mssstarted = 0;
	setsym("L11f924", 1);
	tracing = 1;
	setsym("L11f928", 1);
	tracesys = 1;
	setsym("L11f920", 0);
	traceindent = 0;
	setsym("L11f930", 99);
	tracefile = 99;
	fileops[0] = 0;
	fileops[1] = 0;
	allocinit();
	setsym("Lcf9a4", 0);
	mssgetenv = NULL;
	setsym("Lcf9ac", 0);
	msssprintf = NULL;
}

/*
 * AIL_startup and AIL_shutdown, both sides, from random preferences and
 * timers, the PIT at times already at the BIOS's period: the trace begun
 * where MSS_DEBUG names a file, its file failing to open, MSS's calls of
 * itself traced where MSS_SYS_DEBUG is set, the clock running, and a
 * second startup.
 */
static void
mssstartuptest(void)
{
	Timers t;
	int32_t args[1];
	int k, i, debug;

	pcinit();
	for (k = 0; k < 200; k++) {
		apijunk();
		rndtimers(&t);
		slowtimers(&t);
		t.ticks %= 1000;
		if (rnd() % 8 == 0)
			t.pitperiod = 54925;
		settimers(&t);
		closeall();
		dropmem("trace");
		dropmem("trace0");
		debug = rnd() % 4;
		envnames[0] = "MSS_DEBUG";
		envvalues[0] = debug ? "trace" : NULL;
		envnames[1] = "MSS_SYS_DEBUG";
		envvalues[1] = rnd() % 2 ? "1" : NULL;
		openfault = debug == 3;
		i = 1 + rnd() % 0xffff;
		setpits(i, rnd() % 2 ? 0 : 4 + rnd() % 64);
		imageon();
		abicall(sym("_AIL_startup"), 0, args);
		if (rnd() % 4 == 0)
			abicall(sym("_AIL_startup"), 0, args);
		imageoff();
		abiok("_AIL_startup");
		renamemem("trace", "trace0");
		AIL_startup();
		if (rnd() % 4 == 0)
			AIL_startup();
		openfault = 0;
		if (!sameapi("mssstartup", "trace0", "trace") || !sametimers("mssstartup"))
			return;
		imageon();
		abicall(sym("_AIL_shutdown"), 0, args);
		imageoff();
		abiok("_AIL_shutdown");
		AIL_shutdown();
		if (!sameapi("mssstartup: AIL_shutdown", "trace0", "trace") || !sametimers("mssstartup: AIL_shutdown"))
			return;
	}
	envclear();
	closeall();
	dropmem("trace");
	dropmem("trace0");
	allocinit();
}

enum
{
	Naliases = 64,
};

#define Alias	0xa1a50000u	/* the first name of the aliases in a trace */
#define Blockname	0xb0000000u	/* the first name of the blocks in a trace */

/*
 * The things that stand for each other on both sides, the image's and
 * ours, which the traces print under one name: a thing's number among
 * its kind past Alias, or the offset into a range of bytes, and at the
 * start of a block MSS's allocator gave, the block's number past
 * Blockname by 20 bits.
 */
typedef struct Aliases Aliases;

struct Aliases
{
	uint32_t	image;	/* the image's first */
	uint32_t	ours;	/* ours, in the 32 bits a trace prints */
	uint32_t	n;	/* the things, or the range's bytes */
	uint32_t	istride;	/* the bytes of the image's things, 0 for a range */
	uint32_t	ostride;	/* of ours */
};

static Aliases	aliases[Naliases];
static int	naliases;

/* n things of the image's at image, stride bytes apart, and ours */
static void
aliasarray(uint32_t image, uint32_t istride, uintptr_t ours, uint32_t ostride, uint32_t n)
{
	Aliases *a;

	if (naliases == (int)Naliases)
		return;
	a = &aliases[naliases++];
	a->image = image;
	a->ours = (U32)ours;
	a->n = n;
	a->istride = istride;
	a->ostride = ostride;
}

/* an address of the image's and of ours */
static void
alias(uint32_t image, uintptr_t ours)
{
	aliasarray(image, 1, ours, 1, 1);
}

/* n bytes from image and from ours, their offsets kept */
static void
aliasrange(uint32_t image, uintptr_t ours, uint32_t n)
{
	aliasarray(image, 0, ours, 0, n);
}

/* the name a trace prints for the value v of side k, of the ranges too where ranges is set */
static uint32_t
aliasof(uint32_t v, int k, int ranges)
{
	Aliases *a;
	uint32_t base, stride, d;
	int j;

	for (j = 0; j < naliases; j++) {
		a = &aliases[j];
		base = k == 0 ? a->image : a->ours;
		stride = k == 0 ? a->istride : a->ostride;
		if (v < base)
			continue;
		d = v - base;
		if (stride == 0) {
			if (ranges && d < a->n)
				return Alias + ((uint32_t)j << 20) + d;
		} else if (d % stride == 0 && d / stride < a->n)
			return Alias + ((uint32_t)j << 20) + d / stride;
	}
	return v;
}

/*
 * The value v of side k as the name of the block of MSS's allocator
 * that it starts, or starts past the long of size of the blocks of
 * AIL_mem_alloc_lock, or v. A random value meets a given block so once
 * in 2^31 draws.
 */
static uint32_t
blockname(int k, uint32_t v)
{
	Block *b;
	int j;

	for (j = nblocks[k] - 1; j >= 0; j--) {
		b = &blocks[k][j];
		if (b->num != 0xffffffff && (v == (U32)(uintptr_t)b->p || v == (U32)(uintptr_t)b->p + 4))
			return Blockname + (b->num << 20) + (v - (U32)(uintptr_t)b->p);
	}
	return v;
}

/*
 * The value v of side k as its trace prints it, in hexadecimal where
 * hex is set: an address in a range only there, which a random number
 * in decimal could meet on one host and miss on another.
 */
static uint32_t
tracename(int k, uint32_t v, int hex)
{
	uint32_t r;

	r = aliasof(v, k, hex);
	if (r != v)
		return r;
	return blockname(k, v);
}

/* the letter of the k'th conversion of fmt, or 0 */
static int
conversionof(char *fmt, int k)
{
	char *p;

	for (p = strchr(fmt, '%'); p != NULL; p = strchr(p + 1, '%')) {
		if (p[1] == '%') {
			p++;
			continue;
		}
		p = strpbrk(p + 1, "cdiopsuxX");
		if (p == NULL)
			return 0;
		if (k-- == 0)
			return *p;
	}
	return 0;
}

/* ours as the image's sprintf hook prints it */
static void AILCALLBACK
oursprintf(char *buf, char *fmt, S32 n, uintptr_t *args)
{
	uintptr_t v[5];
	int i, c;

	for (i = 0; i < n && i < 5; i++) {
		c = conversionof(fmt, i);
		v[i] = c == 's' ? args[i] : tracename(1, (U32)args[i], c == 'X' || c == 'x' || c == 'p');
	}
	tracesprintf(buf, fmt, n, v);
}

#ifndef REPLAY
void	stubsprintf(void);
void	callsprintf(uint32_t fn, char *buf, char *fmt, S32 n, uint32_t *args);
void	imagesprintf(uint32_t *args, S32 n, char *fmt, char *buf);

/*
 * The image's sprintf hook of MSS, Pascal's, the arguments' aliases
 * given to MSS's own, and a call of that.
 */
__asm__(
	".text\n"
	"stubsprintf:\n"
	"	pushl %ecx\n"
	"	pushl %edx\n"
	"	pushl 24(%esp)\n"
	"	pushl 24(%esp)\n"
	"	pushl 24(%esp)\n"
	"	pushl 24(%esp)\n"
	"	call imagesprintf\n"
	"	addl $16, %esp\n"
	"	popl %edx\n"
	"	popl %ecx\n"
	"	ret $16\n"
	"callsprintf:\n"
	"	pushl %ebp\n"
	"	movl %esp, %ebp\n"
	"	pushl %ebx\n"
	"	pushl %esi\n"
	"	pushl %edi\n"
	"	pushl 12(%ebp)\n"
	"	pushl 16(%ebp)\n"
	"	pushl 20(%ebp)\n"
	"	pushl 24(%ebp)\n"
	"	call *8(%ebp)\n"
	"	popl %edi\n"
	"	popl %esi\n"
	"	popl %ebx\n"
	"	popl %ebp\n"
	"	ret\n"
);

void
imagesprintf(uint32_t *args, S32 n, char *fmt, char *buf)
{
	uint32_t v[5];
	int i, c;

	for (i = 0; i < n && i < 5; i++) {
		c = conversionof(fmt, i);
		v[i] = c == 's' ? args[i] : tracename(0, args[i], c == 'X' || c == 'x' || c == 'p');
	}
	callsprintf(sym("L8b4e8"), buf, fmt, n, v);
}
#else
#define stubsprintf	stubnone

static void
callsprintf(uint32_t fn, char *buf, char *fmt, S32 n, uint32_t *args)
{
	(void)fn;
	(void)buf;
	(void)fmt;
	(void)n;
	(void)args;
}
#endif

/* Both sides' traces printed through the aliases. */
static void
aliason(void)
{
	setsym("Lcf9ac", addr(stubsprintf));
	msssprintf = oursprintf;
	naliases = 0;
	alias(addr(stubtick0), (uintptr_t)ourtick0);
	alias(addr(stubtick1), (uintptr_t)ourtick1);
	alias(sym("Lcf9d8"), (uintptr_t)AIL_driverdir);
}

/*
 * MSS's sprintf, mssstart.asm L8b4e8 over Watcom's, against ours, both
 * sides: random formats of MSS's conversions, their flags, widths and
 * precisions, of texts, strings and percent signs, -3 to 6 values. Ours
 * alone then prints texts and strings past Tracebuf's bytes, which it
 * cuts there, and conversions about as long, which from the first
 * longer than its buffer it prints as text.
 */
static void
msssprintftest(void)
{
	static const char *texts[] = { "AIL_x(", ",", ")\r\n", " = ", "abc", "%%", "\n", "Result " };
	static const char *convs[] = {
		"%d", "%u", "%X", "%x", "0x%X", "%ld", "%lX", "%5d", "%-4u", "%08X", "%.02u",
		"%.03u", "%c", "%s", "%i", "%o", "%#x", "%+d", "% d", "%lu", "%.5s", "%10s",
	};
	static char *strs[] = { "", "TEST.INI", "a string of thirty-two characters", NULL };
	static char abuf[256], cbuf[256];
	static char longfmt[6*2700], longwant[6*3200], longout[Tracebuf + 16], longstrs[5][1500];
	char f[256];
	uintptr_t args[6];
	uint32_t iargs[6];
	const char *cv;
	int k, n, i, j, convn, pieces, len, fn, wn, spec, text;

	for (k = 0; k < 20000; k++) {
		n = rnd() % 7;
		if (k % 16 == 0)
			n = -1 - (int)(rnd() % 3);
		f[0] = '\0';
		convn = 0;
		pieces = rnd() % 9;
		for (i = 0; i < pieces; i++) {
			if (rnd() % 2 && convn < n && convn < 5) {
				cv = convs[rnd() % nelem(convs)];
				if (strchr(cv, 's') != NULL) {
					j = rnd() % nelem(strs);
					args[convn] = (uintptr_t)strs[j];
					iargs[convn] = ptr32(strs[j]);
				} else if (strchr(cv, 'c') != NULL) {
					args[convn] = 32 + rnd() % 95;
					iargs[convn] = args[convn];
				} else {
					j = rnd() % 4;
					iargs[convn] = j == 0 ? 0 : j == 1 ? 0xffffffff : j == 2 ? 0x80000000 : rnd();
					args[convn] = iargs[convn];
				}
				convn++;
			} else
				cv = texts[rnd() % nelem(texts)];
			strcat(f, cv);
		}
		for (i = convn; i < 6; i++) {
			iargs[i] = rnd();
			args[i] = iargs[i];
		}
		memset(abuf, 'q', sizeof abuf);
		memset(cbuf, 'q', sizeof cbuf);
		callsprintf(sym("L8b4e8"), abuf, f, n, iargs);
		tracesprintf(cbuf, f, n, args);
		if (!same(abuf, cbuf, sizeof cbuf)) {
			fail("msssprintf: %s of %d values gives %.60s, want %.60s", f, n, cbuf, abuf);
			return;
		}
	}
	for (k = 0; k < 256; k++) {
		fn = 0;
		wn = 0;
		n = 0;
		text = 0;
		pieces = 1 + rnd() % 6;
		for (i = 0; i < pieces; i++) {
			len = rnd() % 4 == 0 ? 1000 + rnd() % 600 : rnd() % 8 == 0 ? 1021 + rnd() % 4 : rnd() % 40;
			for (j = 0; j < len; j++)
				longfmt[fn++] = longwant[wn++] = 'a' + rnd() % 26;
			if (n < 5 && rnd() % 2) {
				spec = fn;
				switch (rnd() % 4) {
				case 0:
					iargs[n] = rnd();
					args[n] = iargs[n];
					fn += sprintf(longfmt + fn, "%%d");
					if (!text)
						wn += sprintf(longwant + wn, "%d", (int)(S32)iargs[n]);
					break;
				case 1:
					iargs[n] = rnd();
					args[n] = iargs[n];
					fn += sprintf(longfmt + fn, "%%X");
					if (!text)
						wn += sprintf(longwant + wn, "%X", (unsigned)iargs[n]);
					break;
				case 2:
					len = rnd() % 1500;
					for (j = 0; j < len; j++)
						longstrs[n][j] = 'A' + rnd() % 26;
					longstrs[n][len] = '\0';
					args[n] = (uintptr_t)longstrs[n];
					fn += sprintf(longfmt + fn, "%%s");
					if (!text) {
						memcpy(longwant + wn, longstrs[n], len);
						wn += len;
					}
					break;
				default:
					len = 1022 + rnd() % 4;
					iargs[n] = rnd();
					args[n] = iargs[n];
					longfmt[fn++] = '%';
					memset(longfmt + fn, '0', len - 2);
					fn += len - 2;
					longfmt[fn++] = 'd';
					if (!text && len < Tracebuf)
						wn += sprintf(longwant + wn, "%d", (int)(S32)iargs[n]);
					else
						text = 1;
					break;
				}
				if (text) {
					memcpy(longwant + wn, longfmt + spec, fn - spec);
					wn += fn - spec;
				}
				n++;
			}
		}
		longfmt[fn] = '\0';
		if (wn > Tracebuf - 1)
			wn = Tracebuf - 1;
		memset(longwant + wn, 'q', Tracebuf + 16 - wn);
		longwant[wn] = '\0';
		memset(longout, 'q', sizeof longout);
		tracesprintf(longout, longfmt, n, args);
		if (!same(longwant, longout, sizeof longout)) {
			fail("msssprintf: a format of %d bytes and %d values, its trace cut at %d bytes, differs", fn, n, wn);
			return;
		}
	}
}

/* a random name of a directory, up to n characters, some with a backslash or a colon at the end */
static void
rnddir(char *s, int n)
{
	static const char chars[] = "abcXYZ019_.\\:";
	int i, len;

	len = rnd() % 4 == 0 ? 0 : (int)(rnd() % n);
	for (i = 0; i < len; i++)
		s[i] = chars[rnd() % (sizeof chars - 1)];
	s[len] = '\0';
}

/*
 * The AIL_ functions of mssapi.asm that the timers' and the API's C
 * have, traced, both sides: each with random arguments after a startup
 * that begins the trace hours before at times, to the end of an hour or
 * past it, at random depths, MSS's
 * calls of itself traced at times, at times within the timers'
 * interrupt, the clock running, a line of the trace in the 128 bytes of
 * the assembly's buffers. The trace and the state after each. AIL_delay
 * waits where the timers' period moves the clock, which a timer taken
 * before its period stops. Ours alone then traces calls under more
 * calls than the assembly's dots and room hold, and sets preferences
 * past the 20.
 */
static void
msstracetest(void)
{
	Timers t;
	int32_t args[4];
	uint32_t a, c, back;
	char dir[300], want[256], *r;
	int k, op, i, depth;
	U32 n, m0;
	Memfile *m;
	HTIMER h;

	pcinit();
	for (k = 0; k < 2000; k++) {
		if (k % 100 == 0) {
			if (k != 0) {
				imageon();
				abicall(sym("_AIL_shutdown"), 0, args);
				imageoff();
				AIL_shutdown();
				if (!sameapi("msstrace: AIL_shutdown", "trace0", "trace"))
					return;
			}
			apijunk();
			rndtimers(&t);
			slowtimers(&t);
			t.depth = 0;
			t.locks = 0;
			t.ticks %= 1000;
			settimers(&t);
			closeall();
			dropmem("trace");
			dropmem("trace0");
			envnames[0] = "MSS_DEBUG";
			envvalues[0] = "trace";
			envnames[1] = "MSS_SYS_DEBUG";
			envvalues[1] = k % 200 == 0 ? "1" : NULL;
			i = 1 + rnd() % 0xffff;
			setpits(i, 4 + rnd() % 16);
			imageon();
			abicall(sym("_AIL_startup"), 0, args);
			imageoff();
			renamemem("trace", "trace0");
			AIL_startup();
			allocinit();
			aliason();
			renumber();
			switch (rnd() % 4) {
			case 0:
				back = rnd() % 360000000;
				break;
			case 1:
				back = 3600000 * (50 + rnd() % 50);
				back -= 1 + rnd() % 8;
				break;
			default:
				back = 0;
				break;
			}
			setsym("L11f92c", getsym("L11f92c") - back);
			tracestart -= back;
		}
		depth = rnd() % 4 != 0 ? 0 : rnd() % 4 != 0 ? (int)(rnd() % 4) : (int)(rnd() % 17);
		setsym("L11f920", depth);
		traceindent = depth;
		i = rnd() % 8 == 0;
		setsym("Ld10ea", i);
		timerdepth = i;
		op = rnd() % 19;
		if (op == 13 && (pitperiod == 0 || pitperiod > 1000000))
			op = 6;
		h = rndhandle(op >= 3 && op <= 5);
		args[0] = h;
		args[1] = (int32_t)rnd();
		args[2] = (int32_t)rnd();
		args[3] = 0;
		a = c = 0;
		imageon();
		switch (op) {
		case 0:
			args[0] = rnd() % 20;
			a = abicall(sym("_AIL_set_preference"), 2, args);
			imageoff();
			c = AIL_set_preference(args[0], args[1]);
			break;
		case 1:
			i = rnd() % 2;
			args[0] = (int32_t)(i ? addr(stubtick0) : 0);
			a = abicall(sym("_AIL_register_timer"), 1, args);
			imageoff();
			c = AIL_register_timer(i ? ourtick0 : NULL);
			break;
		case 2:
			h = args[0] = 4*(rnd() % 15);
			a = abicall(sym("_AIL_set_timer_user"), 2, args);
			imageoff();
			c = AIL_set_timer_user(h, args[1]);
			break;
		case 3:
			args[1] = 1000 + rnd() % 100000;
			abicall(sym("_AIL_set_timer_period"), 2, args);
			imageoff();
			AIL_set_timer_period(h, args[1]);
			break;
		case 4:
			args[1] = 1 + rnd() % 1000;
			abicall(sym("_AIL_set_timer_frequency"), 2, args);
			imageoff();
			AIL_set_timer_frequency(h, args[1]);
			break;
		case 5:
			args[1] = rnd() % 4 == 0 ? 0 : 1200 + rnd() % 0xf000;
			abicall(sym("_AIL_set_timer_divisor"), 2, args);
			imageoff();
			AIL_set_timer_divisor(h, args[1]);
			break;
		case 6:
			a = abicall(sym("_AIL_interrupt_divisor"), 0, args);
			imageoff();
			c = AIL_interrupt_divisor();
			break;
		case 7:
			abicall(sym("_AIL_start_timer"), 1, args);
			imageoff();
			AIL_start_timer(h);
			break;
		case 8:
			abicall(sym("_AIL_stop_timer"), 1, args);
			imageoff();
			AIL_stop_timer(h);
			break;
		case 9:
			abicall(sym("_AIL_release_timer_handle"), 1, args);
			imageoff();
			AIL_release_timer_handle(h);
			break;
		case 10:
			abicall(sym("_AIL_start_all_timers"), 0, args);
			imageoff();
			AIL_start_all_timers();
			break;
		case 11:
			abicall(sym("_AIL_stop_all_timers"), 0, args);
			imageoff();
			AIL_stop_all_timers();
			break;
		case 12:
			abicall(sym("_AIL_release_all_timers"), 0, args);
			imageoff();
			AIL_release_all_timers();
			break;
		case 13:
			args[0] = rnd() % 4;
			abicall(sym("_AIL_delay"), 1, args);
			imageoff();
			AIL_delay(args[0]);
			break;
		case 14:
			rnddir(dir, 90);
			args[0] = rnd() % 8 == 0 ? 0 : (int32_t)ptr32(dir);
			r = (char*)(uintptr_t)abicall(sym("_AIL_set_driver_directory"), 1, args);
			imageoff();
			a = r == (char*)sym("Lcf9d8");
			r = AIL_set_driver_directory(args[0] ? dir : NULL);
			c = r == AIL_driverdir;
			break;
		case 15:
			args[0] &= 0xff;
			a = abicall(sym("_AIL_get_real_vect"), 1, args);
			imageoff();
			c = AIL_get_real_vect(args[0]);
			break;
		case 16:
			abicall(sym("_AIL_set_real_vect"), 2, args);
			imageoff();
			AIL_set_real_vect(args[0], args[1]);
			break;
		case 17:
			abicall(sym("_AIL_set_USE16_ISR"), 3, args);
			imageoff();
			AIL_set_USE16_ISR(args[0], args[1], args[2]);
			break;
		default:
			abicall(sym("_AIL_restore_USE16_ISR"), 1, args);
			imageoff();
			AIL_restore_USE16_ISR(args[0]);
			break;
		}
		if (!abiok("msstrace"))
			return;
		if (!same(&a, &c, 4)) {
			fail("msstrace: operation %d gives %#x, want %#x", op, c, a);
			return;
		}
		if (!sameapi("msstrace", "trace0", "trace") || !sametimers("msstrace")) {
			fail("msstrace: after operation %d", op);
			return;
		}
	}
	imageon();
	abicall(sym("_AIL_shutdown"), 0, args);
	imageoff();
	AIL_shutdown();
	if (!sameapi("msstrace: AIL_shutdown", "trace0", "trace"))
		return;
	dropmem("trace");
	tracefile = msscreate("trace");
	tracing = 1;
	tracesys = 1;
	timerdepth = 0;
	m = findmem("trace");
	for (k = 0; k < 96 && m != NULL; k++) {
		depth = k < 48 ? 17 + k : -(k - 47);
		traceindent = depth - 1;
		m0 = m->size;
		c = AIL_interrupt_divisor();
		n = (U32)depth > 1 ? (U32)depth - 1 : 0;
		if (n > 20)
			n = 20;
		memset(want, ' ', 15);
		memcpy(want + 15, (void*)sym("Lc1c08"), n);
		strcpy(want + 15 + n, "AIL_interrupt_divisor()\r\n");
		i = 15 + n + strlen(want + 15 + n);
		n = (U32)depth + 14;
		if (n > 31)
			n = 31;
		memcpy(want + i, (void*)sym("Lcf9b8"), n);
		i += n;
		i += sprintf(want + i, "Result = %d\r\n", (S32)c);
		a = i;
		c = m->size - m0;
		if (!same(&a, &c, 4) || !same(want, m->data + m0, i) || traceindent != depth - 1) {
			fail("msstrace: a call under %d calls traces %u bytes, want %u", depth - 1, c, a);
			return;
		}
	}
	for (k = 0; k < 64; k++) {
		i = rnd() % 20;
		AIL_preference[i] = (S32)rnd();
		memcpy(want, AIL_preference, sizeof AIL_preference);
		n = k < 32 ? 20 + (U32)k : 20 + rnd() % 0xffffffecu;
		c = AIL_API_set_preference(n, (S32)rnd());
		c |= AIL_API_set_preference(n, (S32)rnd());
		a = 0;
		if (!same(&a, &c, 4) || !same(want, AIL_preference, sizeof AIL_preference)) {
			fail("msstrace: the preference %u set gives %#x and the preferences, want 0 and them as they were", n, c);
			return;
		}
	}
	mssclose(tracefile);
	tracing = 0;
	tracesys = 0;
	traceindent = 0;
	for (k = 0; k < 64; k++) {
		rnddir(dir, 300);
		memset(dir, 'd', 254 + k % 40);
		dir[254 + k % 40] = '\0';
		r = AIL_API_set_driver_directory(dir);
		c = strlen(r);
		a = 255;
		if (!same(&a, &c, 4) || r[254] != '\\') {
			fail("msstrace: a directory of %d characters gives %u, want 255", 254 + k % 40, c);
			return;
		}
	}
	AIL_API_set_driver_directory(NULL);
	envclear();
	closeall();
	dropmem("trace");
	dropmem("trace0");
	allocinit();
}

/*
 * A driver's image as both sides install it: a Digdriver and junk after
 * it, as many bytes on hosts of 32 and 64 bits.
 */
typedef union Testimage Testimage;

union Testimage
{
	Digdriver	d;
	U8	b[0x200];
};

static Testimage	testimages[4];

/* the offsets of the environment's names in their 64 bytes of low memory */
static const int	envoffs[4] = { 0, 5, 13, 7 };

/* the environment's strings of MSS_TEST0, and the longest DRV_PARSE_ENV takes */
static char	*envtexts[] = {
	"A220 I5 D1", "A2", "",
	"0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef",
};

/*
 * The real-mode address of the name of the environment's string i, its
 * offset 15 at most for way 0, past 0xfff0 for way 1.
 */
static uint32_t
envaddr(int i, int way)
{
	uint32_t a;

	a = Lowa + 64*i + envoffs[i];
	if (way == 0)
		return realaddr(a);
	return ((a >> 4) - 0xfff) << 16 | ((a & 0xf) + 0xfff0);
}

/*
 * A driver's image of kind 0 digital, 1 MIDI, 2 another, its ID in
 * either case and past its 7 letters or short of them, its service rate
 * random or at an edge, its environment's name one of the strings in
 * low memory, or 0, its other bytes random.
 */
static void
rnddriver(Testimage *t, int kind)
{
	static const char *ids[3][4] = {
		{ "AIL3DIG", "ail3dig", "AIL3DIGZ", "aIl3DiG" },
		{ "AIL3MDI", "aIl3mDi", "AIL3MDIX", "ail3mdi" },
		{ "AIL3XYZ", "AIL3DIX", "AIL3MDX", "AIL3DI" },
	};
	static const S16 rates[] = { 0, 1, -1, 0x7fff, -0x8000 };
	Digdriver *d;
	int i;

	rndbytes(t->b, sizeof t->b);
	d = &t->d;
	strncpy((char*)d->hdr.ID, ids[kind][rnd() % 4], sizeof d->hdr.ID);
	d->hdr.num_IO_configurations = 0;
	d->hdr.environment_string = 0;
	if (rnd() % 3 != 0) {
		i = rnd() % 4;
		d->hdr.environment_string = envaddr(i, rnd() % 2);
	}
	switch (rnd() % 4) {
	case 0:
		d->hdr.service_rate = rates[rnd() % nelem(rates)];
		break;
	case 1:
		d->hdr.service_rate = -(S16)(rnd() % 100);
		break;
	default:
		d->hdr.service_rate = 1 + rnd() % 400;
		break;
	}
	snprintf((char*)d->hdr.dev_name, sizeof d->hdr.dev_name, "test device %u", rnd() % 100);
	d->call = ourcall;
}

/* each side's sum of the descriptors its drivers' destructors were called for */
static U32	destroys[2];

void
imagedestroy(U32 descriptor)
{
	destroys[0] = destroys[0]*31 + descriptor + 1;
}

/* ours, a driver's destructor */
static void
ourdestroy(void *descriptor)
{
	destroys[1] = destroys[1]*31 + (U32)(uintptr_t)descriptor + 1;
}

/*
 * The counts and sums of the blocks and of the destructors that the
 * tests of the drivers compare, begun again on both sides.
 */
static void
countsreset(void)
{
	live[0] = live[1] = 0;
	sizes[0] = sizes[1] = 0;
	destroys[0] = destroys[1] = 0;
}

typedef struct Drivers Drivers;

/* the drivers installed, as both sides hold them, but their addresses */
struct Drivers
{
	U32	installed[16];
	U32	size[16];
	S32	type[16];
	S32	initialized[16];
	S32	PM_ISR[16];
	S32	server[16];
	U32	destructor[16];	/* 0 none, 1 the test's, 2 MSS's */
	U32	descriptor[16];	/* the test's destructor's, or 1 where set */
	U8	hdr[16][sizeof(VDI_HDR)];
	U32	destroyed;	/* the sum of the descriptors destroyed */
	S32	live;	/* the blocks of MSS's allocator out */
};

static void
getdrivers(Drivers *a, Drivers *c)
{
	uint8_t *d;
	U32 v;
	int i;

	memset(a, 0, sizeof *a);
	memset(c, 0, sizeof *c);
	for (i = 0; i < 16; i++) {
		memcpy(&v, (uint8_t*)sym("L11f934") + 4*i, 4);
		if (v != 0 && !replaying) {
			d = (uint8_t*)(uintptr_t)v;
			a->installed[i] = 1;
			memcpy(&a->size[i], d + 0xc, 4);
			memcpy(&a->type[i], d + 0x14, 4);
			memcpy(&a->initialized[i], d + 0x18, 4);
			memcpy(&a->PM_ISR[i], d + 0x1c, 4);
			memcpy(&a->server[i], d + 0x20, 4);
			memcpy(&v, d + 0x24, 4);
			a->destructor[i] = v == 0 ? 0 : v == addr(stubdestroy) ? 1 : 2;
			memcpy(&v, d + 0x28, 4);
			a->descriptor[i] = a->destructor[i] == 1 ? v : v != 0;
			memcpy(&v, d + 0x10, 4);
			memcpy(a->hdr[i], (void*)(uintptr_t)v, sizeof(VDI_HDR));
		}
		if (AIL_drivers[i] != NULL) {
			c->installed[i] = 1;
			c->size[i] = AIL_drivers[i]->size;
			c->type[i] = AIL_drivers[i]->type;
			c->initialized[i] = AIL_drivers[i]->initialized;
			c->PM_ISR[i] = AIL_drivers[i]->PM_ISR;
			c->server[i] = AIL_drivers[i]->server;
			c->destructor[i] = AIL_drivers[i]->destructor == NULL ? 0 : AIL_drivers[i]->destructor == ourdestroy ? 1 : 2;
			c->descriptor[i] = c->destructor[i] == 1 ? (U32)(uintptr_t)AIL_drivers[i]->descriptor : AIL_drivers[i]->descriptor != NULL;
			memcpy(c->hdr[i], AIL_drivers[i]->VHDR, sizeof(VDI_HDR));
		}
	}
	a->destroyed = destroys[0];
	c->destroyed = destroys[1];
	a->live = live[0];
	c->live = live[1];
}

/*
 * Whether both sides' drivers, their logs and their errors agree, a
 * failure reported after what: the sizes MSS's allocator was asked
 * too, in the oracle, whose host's structures are the image's.
 */
static int
samedrivers(char *what)
{
	Drivers a, c;
	char *e;

	getdrivers(&a, &c);
	if (!same(&a, &c, sizeof c)) {
		fail("%s: the drivers differ, %d blocks out, want %d", what, c.live, a.live);
		return 0;
	}
	if (!same(&ncalls[0], &ncalls[1], sizeof ncalls[1]) || !same(calls[0], calls[1], ncalls[1]*sizeof calls[1][0])) {
		fail("%s: %d requests of the driver, want %d", what, ncalls[1], ncalls[0]);
		return 0;
	}
	e = (char*)sym("_AIL_error");
	if (!same(e, AIL_error, strlen(AIL_error) + 1)) {
		fail("%s: the error %.60s, want %.60s", what, AIL_error, e);
		return 0;
	}
#ifndef REPLAY
	if (sizes[0] != sizes[1]) {
		fail("%s: the sizes MSS's allocator was asked differ", what);
		return 0;
	}
#endif
	return 1;
}

/* the drivers both sides installed: the image's address, ours */
static uint32_t	imagedrivers[16];
static Aildriver	*ourdrivers[16];
static int	ndrivers;

/* the registers of the requests both sides make, the image's, then ours */
static VDI_CALL	ain, aout, cin, cout;

/* the times the file in memory name holds s */
static int
memcount(char *name, char *s)
{
	Memfile *m;
	size_t i, n;
	int k;

	m = findmem(name);
	if (m == NULL)
		return 0;
	n = strlen(s);
	k = 0;
	for (i = 0; i + n <= m->size; i++)
		if (memcmp(m->data + i, s, n) == 0)
			k++;
	return k;
}

/*
 * The drivers of mssapi.asm, both sides: test drivers installed, of
 * each kind, their IDs at the edges of the names, their service rates
 * of each sign and at their edges, out of handles, of memory for their
 * descriptors and of DOS's memory, the drivers called with random
 * requests and registers, their environment's I/O parameters read and
 * parsed, from names at small and large offsets and values that change,
 * their services run by IRQ 0, a high level over them with its
 * destructor, uninstalled, and all of them by AIL_shutdown. Every other
 * startup traces the calls, MSS's of itself at times. Ours alone takes
 * a driver whose service finds every timer taken, which leaves the
 * drivers and the memory as they were.
 */
static void
mssdriverstest(void)
{
	Timers t;
	int32_t args[4];
	uint32_t a, c, img, n, v;
	Aildriver *ours;
	IO_PARMS *io;
	uint8_t *d;
	S32 init, isr;
	int k, op, i, j, f;

	pcinit();
	dosreal = 0;
	allocinit();
	setsym("Ld10f2", datasel());
	setsym("Ld10d6", addr(oldirq0));
	setsym("Ld10da", codesel());
	countsreset();
	for (k = 0; k < 3000; k++) {
		if (k % 150 == 0) {
			if (k != 0) {
				imageon();
				abicall(sym("_AIL_shutdown"), 0, args);
				imageoff();
				AIL_shutdown();
				if (!samedrivers("mssdrivers: AIL_shutdown") || !sametimers("mssdrivers: AIL_shutdown")
				|| !sameapi("mssdrivers: AIL_shutdown", "trace0", "trace"))
					return;
			}
			apijunk();
			rndtimers(&t);
			slowtimers(&t);
			t.depth = 0;
			t.locks = 0;
			t.ticks %= 1000;
			settimers(&t);
			lowinit();
			closeall();
			dropmem("trace");
			dropmem("trace0");
			for (i = 0; i < 4; i++)
				snprintf(low(Lowa + 64*i + envoffs[i]), 32, "MSS_TEST%d", i);
			envnames[0] = "MSS_TEST0";
			envvalues[0] = envtexts[0];
			envnames[1] = "MSS_TEST1";
			envvalues[1] = "x";
			envnames[2] = "MSS_TEST2";
			envvalues[2] = "0123456789abcdefghijklmnopqrstuvwxyz0123456789abcdefghijklmnopqrstuvwxyz0123456789abcdefghijklmnopqrstuvwxyz0123456789abcdefghijklmnopqrstuvwxyz";
			envnames[3] = "MSS_TEST3";
			envvalues[3] = envtexts[3];
			envnames[4] = "MSS_DEBUG";
			envvalues[4] = k / 150 % 2 ? "trace" : NULL;
			envnames[5] = "MSS_SYS_DEBUG";
			envvalues[5] = rnd() % 4 != 0 ? "1" : NULL;
			i = 1 + rnd() % 0xffff;
			setpits(i, 4 + rnd() % 16);
			imageon();
			abicall(sym("_AIL_startup"), 0, args);
			imageoff();
			renamemem("trace", "trace0");
			setsym("Ld10da", codesel());
			AIL_startup();
			allocinit();
			aliason();
			for (i = 0; i < 4; i++)
				alias(ptr32(&testimages[i]), (uintptr_t)&testimages[i]);
			alias(ptr32(&ain), (uintptr_t)&cin);
			alias(ptr32(&aout), (uintptr_t)&cout);
			alias(sym("L11fae0"), (uintptr_t)&envio);
			alias(sym("L7ab80"), (uintptr_t)driverserve);
			renumber();
			ndrivers = 0;
			ncalls[0] = ncalls[1] = 0;
			if (!samedrivers("mssdrivers: AIL_startup") || !sameapi("mssdrivers: AIL_startup", "trace0", "trace"))
				return;
		}
		op = rnd() % 10;
		if (ndrivers == 0 || op <= 1) {
			j = rnd() % 4;
			rnddriver(&testimages[j], rnd() % 8 == 0 ? 2 : rnd() % 2);
			for (i = 0, c = 0; i < ndrivers; i++)
				c += ourdrivers[i]->server != -1;
			if (c >= 14)
				testimages[j].d.hdr.service_rate = 0;
			n = 0x130 + rnd() % (sizeof testimages[j] - 0x130 + 1);
			setallocfault(rnd() % 16 == 0 ? 1 + rnd() % 2 : 0);
			args[0] = (int32_t)ptr32(&testimages[j]);
			args[1] = n;
			imageon();
			img = abicall(sym("_AIL_install_driver"), 2, args);
			imageoff();
			ours = AIL_install_driver(testimages[j].b, n);
			setallocfault(0);
			a = img != 0;
			c = ours != NULL;
			if (!same(&a, &c, 4)) {
				fail("mssdrivers: AIL_install_driver gives %u, want %u", c, a);
				return;
			}
			if (ours != NULL && ndrivers < 16) {
				imagedrivers[ndrivers] = img;
				ourdrivers[ndrivers] = ours;
				ndrivers++;
			}
		} else {
			i = rnd() % ndrivers;
			switch (op) {
			case 2:
			case 3:
				memset(&ain, 0, sizeof ain);
				ain.CX = (S16)rnd();
				ain.DX = (S16)rnd();
				ain.SI = (S16)rnd();
				ain.DI = (S16)rnd();
				cin = ain;
				memset(&aout, 0x5a, sizeof aout);
				memset(&cout, 0x5a, sizeof cout);
				args[0] = imagedrivers[i];
				args[1] = rnd() % 0x10000;
				args[2] = rnd() % 4 == 0 ? 0 : (int32_t)ptr32(&ain);
				args[3] = rnd() % 4 == 0 ? 0 : (int32_t)ptr32(&aout);
				imageon();
				a = abicall(sym("_AIL_call_driver"), 4, args);
				imageoff();
				c = AIL_call_driver(ourdrivers[i], args[1], args[2] ? &cin : NULL, args[3] ? &cout : NULL);
				if (!same(&a, &c, 4) || !same(&aout, &cout, sizeof cout)) {
					fail("mssdrivers: AIL_call_driver of %#x gives %#x, want %#x", args[1], c, a);
					return;
				}
				break;
			case 4:
				args[0] = imagedrivers[i];
				imageon();
				a = abicall(sym("_AIL_get_IO_environment"), 1, args);
				imageoff();
				io = AIL_get_IO_environment(ourdrivers[i]);
				c = io != NULL;
				a = a != 0;
				if (!same(&a, &c, 4) || (io != NULL && !same((void*)sym("L11fae0"), io, sizeof *io))) {
					fail("mssdrivers: AIL_get_IO_environment gives %p", (void*)io);
					return;
				}
				break;
			case 5:
				args[0] = imagedrivers[i];
				imageon();
				abicall(sym("_AIL_uninstall_driver"), 1, args);
				imageoff();
				AIL_uninstall_driver(ourdrivers[i]);
				ndrivers--;
				imagedrivers[i] = imagedrivers[ndrivers];
				ourdrivers[i] = ourdrivers[ndrivers];
				break;
			case 6:
				init = rnd() % 2;
				isr = rnd() % 2 ? -1 : (S32)(rnd() % 16);
				v = rnd();
				f = rnd() % 2;
				d = (uint8_t*)(uintptr_t)imagedrivers[i];
				a = f ? addr(stubdestroy) : 0;
				if (!replaying) {
					memcpy(d + 0x18, &init, 4);
					memcpy(d + 0x1c, &isr, 4);
					memcpy(d + 0x24, &a, 4);
					memcpy(d + 0x28, &v, 4);
				}
				ourdrivers[i]->initialized = init;
				ourdrivers[i]->PM_ISR = isr;
				ourdrivers[i]->destructor = f ? ourdestroy : NULL;
				ourdrivers[i]->descriptor = (void*)(uintptr_t)v;
				break;
			case 7:
				envvalues[0] = envtexts[rnd() % nelem(envtexts)];
				break;
			default:
				nticks[0] = nticks[1] = 0;
				imageon();
				callirq0(sym("L8c312"));
				imageoff();
				msstick();
				break;
			}
		}
		if (!samedrivers("mssdrivers") || !sametimers("mssdrivers") || !sameapi("mssdrivers", "trace0", "trace")) {
			fail("mssdrivers: after operation %d", op);
			return;
		}
	}
	imageon();
	abicall(sym("_AIL_shutdown"), 0, args);
	imageoff();
	AIL_shutdown();
	if (!samedrivers("mssdrivers: AIL_shutdown") || !sameapi("mssdrivers: AIL_shutdown", "trace0", "trace"))
		return;
	envclear();
	closeall();
	dropmem("trace");
	dropmem("trace0");
	envnames[0] = "MSS_DEBUG";
	envvalues[0] = "trace";
	envnames[1] = "MSS_SYS_DEBUG";
	envvalues[1] = "1";
	apijunk();
	AIL_startup();
	allocinit();
	for (i = 0; i < 15; i++)
		AIL_register_timer(ourtick0);
	rnddriver(&testimages[0], 0);
	strncpy((char*)testimages[0].d.hdr.ID, "AIL3DIG", 8);
	testimages[0].d.hdr.service_rate = 100;
	j = live[1];
	ours = AIL_install_driver(testimages[0].b, sizeof testimages[0]);
	for (i = 0, c = 0; i < 16; i++)
		c += AIL_drivers[i] != NULL;
	c += ours != NULL;
	c += live[1] != j;
	c += memcount("trace", "AIL_set_real_vect(0x66,") != 2;
	a = 0;
	if (!same(&a, &c, 4) || strcmp(AIL_error, "Out of timer handles\n") != 0)
		fail("mssdrivers: a driver out of timers stays installed, or its memory, or int 66h's vector its own");
	AIL_shutdown();
	envclear();
	closeall();
	dropmem("trace");
	allocinit();
}

/* s and n spaces at the end of the line of size bytes at l, as many as it holds */
static void
lineadd(char *l, int size, char *s, int n)
{
	int k;

	k = strlen(l);
	while (n-- > 0 && k < size - 1)
		l[k++] = ' ';
	while (*s != '\0' && k < size - 1)
		l[k++] = *s++;
	l[k] = '\0';
}

/* a random line of an INI file, of n characters at most */
static void
rndiniline(char *s, int n)
{
	static const char *keys[] = {
		"DRIVER", "driver", "DEVICE", "Device", "IO_ADDR", "io_addr", "IRQ", "irq",
		"DMA_8_bit", "DMA_8_BIT", "DMA_16_bit", "dma_16_bit", ";DRIVER", "DRIVERS", "IO", "",
	};
	static const char chars[] = "0123456789abcdefABCDEF- xX.";
	char v[32];
	int i, len, sp;

	len = rnd() % 24;
	for (i = 0; i < len; i++)
		v[i] = chars[rnd() % (sizeof chars - 1)];
	v[len] = '\0';
	s[0] = '\0';
	sp = rnd() % 4;
	lineadd(s, n, (char*)keys[rnd() % nelem(keys)], sp);
	sp = rnd() % 3;
	lineadd(s, n, v, sp);
	sp = rnd() % 3;
	lineadd(s, n, "", sp);
	if (rnd() % 3 == 0)
		lineadd(s, n, "\r", 0);
}

/* An INI file in memory of random lines, of n characters at most each. */
static void
rndini(char *name, int n)
{
	Memfile *m;
	char line[128];
	int k, lines;

	m = makemem(name);
	if (m == NULL)
		return;
	lines = rnd() % 12;
	for (k = 0; k < lines; k++) {
		rndiniline(line, n + 1);
		if (rnd() % 8 == 0)
			snprintf(line, n + 1, "DRIVER %s.DIG", rnd() % 2 ? "SB16" : "gus");
		if (rnd() % 8 == 0)
			snprintf(line, n + 1, "DEVICE Sound %u", rnd() % 100);
		mappend(m, line);
		if (k + 1 < lines || rnd() % 2)
			mappend(m, "\n");
	}
}

/*
 * AIL_API_read_INI of mssapi.asm on random INI files, both sides: their
 * keys in either case, values in hexadecimal and decimal with blanks
 * and minus signs, comments, other lines, the lines of 79 characters at
 * most, the file missing, in the driver directory, and traced. Ours
 * alone then reads lines of 80 characters and more, cut there.
 */
static void
mssinitest(void)
{
	static AIL_INI aini, cini, want;
	Memfile *m;
	int32_t args[2];
	uint32_t a, c;
	char line[128];
	int k, dir, len;

	pcinit();
	allocinit();
	for (k = 0; k < 3000; k++) {
		if (k % 1000 == 0) {
			if (k != 0) {
				imageon();
				abicall(sym("_AIL_shutdown"), 0, args);
				imageoff();
				AIL_shutdown();
			}
			apijunk();
			closeall();
			dropmem("trace");
			dropmem("trace0");
			envnames[0] = "MSS_DEBUG";
			envvalues[0] = k == 1000 ? "trace" : NULL;
			envnames[1] = "MSS_SYS_DEBUG";
			envvalues[1] = NULL;
			setpits(1 + rnd() % 0xffff, 0);
			imageon();
			abicall(sym("_AIL_startup"), 0, args);
			imageoff();
			renamemem("trace", "trace0");
			AIL_startup();
			allocinit();
			aliason();
			alias(ptr32(&aini), (uintptr_t)&cini);
		}
		dir = rnd() % 4;
		dropmem("TEST.INI");
		dropmem("DRV\\TEST.INI");
		if (dir == 0)
			rndini("TEST.INI", 79);
		else if (dir == 1)
			rndini("DRV\\TEST.INI", 79);
		args[0] = rnd() % 2 ? (int32_t)ptr32("DRV") : 0;
		imageon();
		abicall(sym("_AIL_API_set_driver_directory"), 1, args);
		imageoff();
		AIL_API_set_driver_directory(args[0] ? "DRV" : NULL);
		memset(&aini, 0x5a, sizeof aini);
		memset(&cini, 0x5a, sizeof cini);
		args[0] = (int32_t)ptr32(&aini);
		args[1] = (int32_t)ptr32("TEST.INI");
		imageon();
		a = abicall(sym("_AIL_API_read_INI"), 2, args);
		imageoff();
		c = AIL_API_read_INI(&cini, "TEST.INI");
		if (!same(&a, &c, 4) || !same(&aini, &cini, sizeof cini)) {
			fail("mssini: AIL_API_read_INI gives %u, want %u", c, a);
			return;
		}
		if (!sameapi("mssini", "trace0", "trace"))
			return;
	}
	imageon();
	abicall(sym("_AIL_shutdown"), 0, args);
	imageoff();
	AIL_shutdown();
	if (!sameapi("mssini: AIL_shutdown", "trace0", "trace"))
		return;
	tracing = 0;
	AIL_API_set_driver_directory(NULL);
	for (k = 0; k < 64; k++) {
		len = 80 + rnd() % 40;
		memset(line, 'd', len);
		memcpy(line, "DEVICE ", 7);
		strcpy(line + len, rnd() % 2 ? "\r\n" : "\n");
		m = makemem("TEST.INI");
		if (m == NULL)
			return;
		mappend(m, line);
		mappend(m, "DRIVER x.DIG\n");
		memset(&want, 0, sizeof want);
		memset(&want.IO, 0xff, sizeof want.IO);
		memset(want.device_name, 'd', 80 - 7);
		strcpy(want.driver_name, "x.DIG");
		memset(&cini, 0x5a, sizeof cini);
		c = AIL_API_read_INI(&cini, "TEST.INI");
		a = 1;
		if (!same(&a, &c, 4) || !same(&want, &cini, sizeof cini)) {
			fail("mssini: a line of %d characters gives %u, want 1 and a device of 73 characters", len, c);
			return;
		}
	}
	envclear();
	dropmem("TEST.INI");
	dropmem("DRV\\TEST.INI");
	dropmem("trace");
	dropmem("trace0");
	closeall();
	allocinit();
}

/*
 * The digital driver's tables: ours, and the image's in low memory,
 * where the driver's DRV_GET_INFO points.
 */
enum
{
	Ndata = 1<<18,	/* the bytes of a side's data for the samples */
	Ntail = 1<<16,	/* the zeros after them, which the routines may read past a sample */
	Imagesample = 0x8d8,	/* the bytes of the image's SAMPLE */
};

static DIG_DDT	testddt;
static DIG_DST	testdst;

/* the half the driver plays, on both sides */
static void
setactive(S16 half)
{
	memcpy(low(Imagedst + 8), &half, 2);
	testdst.active_buffer = half;
}

/* a random description of the formats the driver plays, one of the four at least */
static void
rndddt(DIG_DDT *t)
{
	DIG_MODE *m;
	int i;

	memset(t, 0, sizeof *t);
	for (i = 0; i < 16; i++) {
		t->format_supported[i] = rnd() % 3 != 0;
		m = &t->format_data[i];
		m->min_sample_rate = 4000 + rnd() % 8000;
		m->nom_sample_rate = 11025 + rnd() % 20000;
		m->max_sample_rate = 22050 + rnd() % 30000;
		m->min_DMA_half_buffer_size = 16 << rnd() % 6;
		m->max_DMA_half_buffer_size = 512 << rnd() % 6;
		m->flags = rnd() & 0x3f;
		if (rnd() % 4 != 0)
			m->flags &= ~DIG_DUAL_DMA;
	}
	if (rnd() % 8 == 0)
		memset(t->format_supported + 1, 0, 3);
	if (!t->format_supported[0] && !t->format_supported[1] && !t->format_supported[2] && !t->format_supported[3])
		t->format_supported[0] = 1;
}

/* the digital test driver's image, both sides', its tables ours */
static Testimage	digdrv;

static void
rnddigdriver(void)
{
	rnddriver(&digdrv, 0);
	digdrv.d.hdr.service_rate = rnd() % 2 ? 0 : 1 + rnd() % 100;
	digdrv.d.ddt = &testddt;
	digdrv.d.dst = &testdst;
	rndddt(&testddt);
	memcpy(low(Imageddt), &testddt, sizeof testddt);
	memset(low(Imagedst), 0, 10);
	memset(&testdst, 0, sizeof testdst);
	setactive(-1);
}

/*
 * The calls of the samples' callbacks, each side's: the callback, its
 * kind (0 SOB, 1 EOB, 2 EOS, 3 the streams' end), and the sample's
 * number, or the stream's.
 */
enum
{
	Ncallbacks = 4096,
};

static U32	cblog[2][Ncallbacks];
static int	ncb[2];
static uint32_t	imagesamples;	/* the image's samples, the first's address */

void	imagesamplecb(U32 kind, uint32_t S);

void
imagesamplecb(U32 kind, uint32_t S)
{
	if (ncb[0] < (int)Ncallbacks)
		cblog[0][ncb[0]++] = kind<<16 | (S - imagesamples) / Imagesample;
}

/* ours: the sample's number in its driver */
static void
oursamplecb(U32 kind, HSAMPLE S)
{
	if (ncb[1] < (int)Ncallbacks)
		cblog[1][ncb[1]++] = kind<<16 | (U32)(S - S->driver->samples);
}

static void AILCALLBACK
oursob(HSAMPLE S)
{
	oursamplecb(0, S);
}

static void AILCALLBACK
oureob(HSAMPLE S)
{
	oursamplecb(1, S);
}

static void AILCALLBACK
oureos(HSAMPLE S)
{
	oursamplecb(2, S);
}

#ifndef REPLAY
void	stubsob(void);
void	stubeob(void);
void	stubeos(void);
void	callpascal1(uint32_t fn, uint32_t a);

/* the image's samples' callbacks, Pascal's, and a call of a routine of Pascal's */
__asm__(
	".text\n"
	"stubsob:\n"
	"	pushl %ecx\n"
	"	pushl %edx\n"
	"	pushl 12(%esp)\n"
	"	pushl $0\n"
	"	call imagesamplecb\n"
	"	addl $8, %esp\n"
	"	popl %edx\n"
	"	popl %ecx\n"
	"	ret $4\n"
	"stubeob:\n"
	"	pushl %ecx\n"
	"	pushl %edx\n"
	"	pushl 12(%esp)\n"
	"	pushl $1\n"
	"	call imagesamplecb\n"
	"	addl $8, %esp\n"
	"	popl %edx\n"
	"	popl %ecx\n"
	"	ret $4\n"
	"stubeos:\n"
	"	pushl %ecx\n"
	"	pushl %edx\n"
	"	pushl 12(%esp)\n"
	"	pushl $2\n"
	"	call imagesamplecb\n"
	"	addl $8, %esp\n"
	"	popl %edx\n"
	"	popl %ecx\n"
	"	ret $4\n"
	"callpascal1:\n"
	"	pushl %ebp\n"
	"	movl %esp, %ebp\n"
	"	pushl %ebx\n"
	"	pushl %esi\n"
	"	pushl %edi\n"
	"	pushl 12(%ebp)\n"
	"	call *8(%ebp)\n"
	"	popl %edi\n"
	"	popl %esi\n"
	"	popl %ebx\n"
	"	popl %ebp\n"
	"	ret\n"
);
#else
#define stubsob	stubnone
#define stubeob	stubnone
#define stubeos	stubnone

static void
callpascal1(uint32_t fn, uint32_t a)
{
	(void)fn;
	(void)a;
}
#endif

enum
{
	Nsamples = 32,	/* the samples a test's driver takes at most */
};

typedef struct Digsample Digsample;
typedef struct Digstate Digstate;

/* a sample as both sides hold it, its addresses as offsets into the side's data or as the blocks they start */
struct Digsample
{
	U32	tag;
	U32	status;
	U32	start[2];
	U32	len[2];
	U32	pos[2];
	U32	done[2];
	U32	current_buffer;
	S32	last_buffer;
	S32	starved;
	S32	loop_count;
	S32	loop_start;
	S32	loop_end;
	S32	format;
	U32	flags;
	S32	playback_rate;
	S32	volume;
	S32	pan;
	U32	scale;	/* vol_scale's sum */
	S32	service_type;
	U32	callbacks[3];
	S32	user_data[8];
	S32	system_data[8];
	U32	adpcm[3];
	U8	adpcmbuf[36];
};

/* a digital driver as both sides hold it, its buffers as their sums */
struct Digstate
{
	U8	digio[24];	/* the I/O parameters of the driver last installed */
	U32	present;
	U32	tag;
	S32	half_buffer_size;
	S32	DMA_rate;
	S32	hw_format;
	U32	hw_mode_flags;
	S32	last_buffer;
	S32	channels_per_sample;
	S32	bytes_per_channel;
	S32	channels_per_buffer;
	S32	samples_per_buffer;
	S32	build_size;
	S32	playing;
	S32	quiet;
	S32	n_samples;
	S32	n_active_samples;
	S32	master_volume;
	S32	timer;
	S32	active;
	U32	halves;	/* the sum of both half buffers */
	U32	align;	/* the first half's distance from their memory, less the rest of its page under VDM */
	U32	pastjunk;	/* whether the samples' block keeps the arena's junk past the last */
	U32	build;
	Digsample	s[Nsamples];
};

static uint32_t	imagedig;	/* the image's driver */
static HDIGDRIVER	ourdig;
static uint8_t	*adata, *cdata;	/* each side's data of the samples, Ndata bytes */
static U32	ivals[4], cvals[4];	/* the values the API writes, the image's, then ours */
static char	istr[128], cstr[128];	/* the device's name it writes */

/* the sum of n bytes at p */
static U32
sum(const uint8_t *p, U32 n)
{
	U32 h;

	h = 2166136261u;
	while (n-- > 0)
		h = (h ^ *p++) * 16777619u;
	return h;
}

/*
 * An address of side k as an offset into its data, as the name of the
 * block of MSS's allocator it starts, or its value.
 */
static U32
dataoff(int k, uintptr_t a, uint8_t *base)
{
	if (a >= (uintptr_t)base && a < (uintptr_t)base + Ndata)
		return 0x80000000u | (U32)(a - (uintptr_t)base);
	return blockname(k, (U32)a);
}

/*
 * The distance of the first half buffer at half from the half buffers'
 * memory at buf, less the rest of buf's page where the install ran under
 * VDM: 0 where they lie as digconfig sets them.
 */
static U32
dmaalign(uintptr_t buf, uintptr_t half)
{
	U32 d;

	d = (U32)(half - buf);
	if (drivervdm)
		d -= (U32)(0 - buf) & 0xfff;
	return d;
}

/*
 * Whether the block of the arena under MSS's at p keeps the arena's junk
 * past its first used bytes, MSS's size in the long before p, the
 * arena's class in the one before it.
 */
static U32
pastjunk(uint8_t *p, U32 used)
{
	U32 k, at;

	memcpy(&k, p - 8, 4);
	if (k >= 32)
		return 1;
	for (at = used; at < (1u<<k) - 20; at++)
		if (p[at] != Junk)
			return 0;
	return 1;
}

/* a callback's number: 0 for NULL, 1 to 3 the test's SOB, EOB and EOS, 4 another */
static U32
cbnum(uintptr_t f, int side)
{
	if (f == 0)
		return 0;
	if (side == 0)
		return f == addr(stubsob) ? 1 : f == addr(stubeob) ? 2 : f == addr(stubeos) ? 3 : 4;
	return f == (uintptr_t)oursob ? 1 : f == (uintptr_t)oureob ? 2 : f == (uintptr_t)oureos ? 3 : 4;
}

static void
getimagesample(Digsample *d, uint8_t *s)
{
	U32 v[0x8d8/4];
	int i;

	memcpy(v, s, sizeof v);
	d->tag = v[0];
	d->status = v[2];
	for (i = 0; i < 2; i++) {
		d->start[i] = dataoff(0, v[3+i], adata);
		d->len[i] = v[5+i];
		d->pos[i] = v[7+i];
		d->done[i] = v[9+i];
	}
	d->current_buffer = v[11];
	d->last_buffer = v[12];
	d->starved = v[13];
	d->loop_count = v[14];
	d->loop_start = v[15];
	d->loop_end = v[16];
	d->format = v[17];
	d->flags = v[18];
	d->playback_rate = v[19];
	d->volume = v[20];
	d->pan = v[21];
	d->scale = sum(s + 0x58, 2*256*4);
	d->service_type = v[0x858/4];
	for (i = 0; i < 3; i++)
		d->callbacks[i] = cbnum(v[0x85c/4 + i], 0);
	for (i = 0; i < 8; i++) {
		d->user_data[i] = blockname(0, v[0x868/4 + i]);
		d->system_data[i] = i == 1 || i == 2 ? dataoff(0, v[0x888/4 + i], adata) : v[0x888/4 + i];
	}
	memcpy(d->adpcm, s + 0x8a8, 12);
	memcpy(d->adpcmbuf, s + 0x8b4, 36);
}

static void
getoursample(Digsample *d, SAMPLE *S)
{
	int i;

	memcpy(&d->tag, S->tag, 4);
	d->status = S->status;
	for (i = 0; i < 2; i++) {
		d->start[i] = dataoff(1, (uintptr_t)S->start[i], cdata);
		d->len[i] = S->len[i];
		d->pos[i] = S->pos[i];
		d->done[i] = S->done[i];
	}
	d->current_buffer = S->current_buffer;
	d->last_buffer = S->last_buffer;
	d->starved = S->starved;
	d->loop_count = S->loop_count;
	d->loop_start = S->loop_start;
	d->loop_end = S->loop_end;
	d->format = S->format;
	d->flags = S->flags;
	d->playback_rate = S->playback_rate;
	d->volume = S->volume;
	d->pan = S->pan;
	d->scale = sum((uint8_t*)S->vol_scale, sizeof S->vol_scale);
	d->service_type = S->service_type;
	d->callbacks[0] = cbnum((uintptr_t)S->SOB, 1);
	d->callbacks[1] = cbnum((uintptr_t)S->EOB, 1);
	d->callbacks[2] = cbnum((uintptr_t)S->EOS, 1);
	for (i = 0; i < 8; i++) {
		d->user_data[i] = blockname(1, (U32)S->user_data[i]);
		d->system_data[i] = i == 1 || i == 2 ? dataoff(1, (uintptr_t)(U32)S->system_data[i], cdata) : (U32)S->system_data[i];
	}
	d->adpcm[0] = S->adpcm.blocksize;
	d->adpcm[1] = S->adpcm.blockleft;
	d->adpcm[2] = S->adpcm.offset;
	memcpy(d->adpcmbuf, S->adpcm.buf, 36);
}

static void
getdig(Digstate *a, Digstate *c)
{
	uint8_t *d;
	U32 v[0x90/4], half;
	int i;

	memset(a, 0, sizeof *a);
	memset(c, 0, sizeof *c);
	if (!replaying)
		memcpy(a->digio, (void*)sym("L11fac4"), sizeof a->digio);
	memcpy(c->digio, &digio, sizeof c->digio);
	if (imagedig != 0) {
		d = (uint8_t*)(uintptr_t)imagedig;
		memcpy(v, d, sizeof v);
		a->present = 1;
		a->tag = v[0];
		a->timer = v[4];
		a->half_buffer_size = v[5];
		a->DMA_rate = v[6];
		a->hw_format = v[7];
		a->hw_mode_flags = v[8];
		a->last_buffer = v[15];
		a->channels_per_sample = v[16];
		a->bytes_per_channel = v[17];
		a->channels_per_buffer = v[18];
		a->samples_per_buffer = v[19];
		a->build_size = v[20];
		a->playing = v[22];
		a->quiet = v[23];
		a->n_samples = v[25];
		a->n_active_samples = v[26];
		a->master_volume = v[27];
		a->active = *(S16*)(uintptr_t)v[14];
		half = v[5];
		a->halves = half <= Ndata ? sum((uint8_t*)(uintptr_t)v[12], 2*half) : 0;
		a->align = dmaalign(v[11], v[12]);
		a->build = sum((uint8_t*)(uintptr_t)v[21], v[20]);
		for (i = 0; i < (int)v[25] && i < Nsamples; i++)
			getimagesample(&a->s[i], (uint8_t*)(uintptr_t)v[24] + i*Imagesample);
		a->pastjunk = v[24] == 0 || v[25] > Nsamples || pastjunk((uint8_t*)(uintptr_t)v[24], v[25]*Imagesample);
	}
	if (ourdig != NULL) {
		c->present = 1;
		memcpy(&c->tag, ourdig->tag, 4);
		c->timer = ourdig->timer;
		c->half_buffer_size = ourdig->half_buffer_size;
		c->DMA_rate = ourdig->DMA_rate;
		c->hw_format = ourdig->hw_format;
		c->hw_mode_flags = ourdig->hw_mode_flags;
		c->last_buffer = ourdig->last_buffer;
		c->channels_per_sample = ourdig->channels_per_sample;
		c->bytes_per_channel = ourdig->bytes_per_channel;
		c->channels_per_buffer = ourdig->channels_per_buffer;
		c->samples_per_buffer = ourdig->samples_per_buffer;
		c->build_size = ourdig->build_size;
		c->playing = ourdig->playing;
		c->quiet = ourdig->quiet;
		c->n_samples = ourdig->n_samples;
		c->n_active_samples = ourdig->n_active_samples;
		c->master_volume = ourdig->master_volume;
		c->active = *ourdig->buffer_flag;
		half = ourdig->half_buffer_size;
		c->halves = half <= Ndata ? sum(ourdig->DMA[0], 2*half) : 0;
		c->align = dmaalign((uintptr_t)ourdig->DMA_buf, (uintptr_t)ourdig->DMA[0]);
		c->build = sum((uint8_t*)ourdig->build_buffer, ourdig->build_size);
		for (i = 0; i < ourdig->n_samples && i < Nsamples; i++)
			getoursample(&c->s[i], &ourdig->samples[i]);
		c->pastjunk = ourdig->samples == NULL || (U32)ourdig->n_samples > Nsamples
			|| pastjunk((uint8_t*)ourdig->samples, (U32)ourdig->n_samples*sizeof(SAMPLE));
	}
}

/* whether both sides' digital drivers, samples and callbacks agree, a failure reported after what */
static int
samedig(char *what)
{
	Digstate a, c;
	U32 *x, *y;
	int i;

	getdig(&a, &c);
	if (!same(&a, &c, sizeof c)) {
		x = (U32*)&a;
		y = (U32*)&c;
		for (i = 0; i < (int)(sizeof c / 4); i++)
			if (x[i] != y[i]) {
				fail("%s: the driver's long %d is %#x, want %#x", what, i, y[i], x[i]);
				break;
			}
		return 0;
	}
	if (!same(&ncb[0], &ncb[1], sizeof ncb[1]) || !same(cblog[0], cblog[1], ncb[1]*sizeof cblog[1][0])) {
		fail("%s: %d callbacks, want %d", what, ncb[1], ncb[0]);
		return 0;
	}
	return samedrivers(what);
}

/* n bytes at p made 88 at most, IMA ADPCM's indexes whatever they meet */
static void
clamp(uint8_t *p, U32 n)
{
	while (n-- > 0) {
		*p %= 89;
		p++;
	}
}

/* the little-endian word and long at p */
static void
put16le(uint8_t *p, U32 v)
{
	p[0] = v;
	p[1] = v >> 8;
}

static void
put32le(uint8_t *p, U32 v)
{
	p[0] = v;
	p[1] = v >> 8;
	p[2] = v >> 16;
	p[3] = v >> 24;
}

/* a chunk's name in random case */
static void
rndname(uint8_t *p, char *name)
{
	int i;

	for (i = 0; i < 4; i++) {
		p[i] = name[i];
		if (p[i] >= 'a' && p[i] <= 'z' && rnd() % 4 == 0)
			p[i] -= 0x20;
	}
}

/*
 * A random WAV file at p, n bytes at most: its format chunk and its
 * data after chunks of others, whose names may begin as theirs, mono or
 * stereo, in 8 or 16 bits or IMA ADPCM, its blocks past 32K bytes at
 * times, or a file whose WAVE differs in its last letter. It gives its
 * bytes.
 */
static U32
rndwav(uint8_t *p, U32 n)
{
	U32 at, k, len, chans, bits, rate;

	rndname(p, "RIFF");
	rndname(p + 8, "wave");
	if (rnd() % 16 == 0)
		p[11] = 'x';
	at = 12;
	if (rnd() % 3 == 0) {
		rndname(p + at, rnd() % 4 == 0 ? "fmtx" : rnd() % 3 == 0 ? "datx" : "junk");
		k = rnd() % 33;
		put32le(p + at + 4, k);
		at += 8 + k + (k & 1);
	}
	chans = 1 + rnd() % 2;
	bits = rnd() % 3 == 0 ? 4 : rnd() % 2 ? 8 : 16;
	rate = 4000 + rnd() % 40000;
	rndname(p + at, "fmt ");
	put32le(p + at + 4, 16);
	put16le(p + at + 8, bits == 4 ? 0x11 : 1);
	put16le(p + at + 10, chans);
	put32le(p + at + 12, rate);
	put32le(p + at + 16, rate*chans*bits/8);
	if (bits != 4)
		put16le(p + at + 20, chans*bits/8);
	else if (rnd() % 16 == 0)
		put16le(p + at + 20, 0x8000 | rnd());
	else
		put16le(p + at + 20, (256 << rnd() % 3)*chans);
	put16le(p + at + 22, bits);
	at += 24;
	if (rnd() % 3 == 0) {
		rndname(p + at, "fact");
		put32le(p + at + 4, 4);
		at += 12;
	}
	rndname(p + at, "data");
	len = rnd() % (n - at - 8);
	put32le(p + at + 4, len);
	at += 8 + len;
	put32le(p + 4, at - 8);
	return at;
}

/*
 * A random VOC file at p, n bytes at most: blocks of sound in each of
 * their forms, one of them first at times, their rates at the edge at
 * times, silences, markers, texts, a repeat at a time and its end after
 * it, as MSS's one count of a repeat asks, an empty repeat of 65534
 * times at times, its terminator last, or a file whose name differs. It
 * gives its bytes.
 */
static U32
rndvoc(uint8_t *p, U32 n)
{
	U32 at, len, k, blocks;
	int type, repeats;

	memcpy(p, "Creative Voice File\x1a", 20);
	if (rnd() % 4 == 0)
		p[3] = 'E';
	else if (rnd() % 8 == 0)
		p[7] = 'x';
	put16le(p + 20, 26);
	put16le(p + 22, 0x10a);
	put16le(p + 24, 0x1129);
	at = 26;
	repeats = 0;
	blocks = 1 + rnd() % 8;
	for (k = 0; k < blocks && at + 64 < n; k++) {
		type = rnd() % 10;
		if (k == 0 && rnd() % 2)
			type = rnd() % 3 == 0 ? 1 : rnd() % 2 ? 8 : 9;
		if (type == 0 || (type == 7 && repeats == 0) || (type == 6 && repeats != 0))
			type = 1;
		if (type == 6)
			repeats++;
		if (type == 7)
			repeats--;
		p[at] = type;
		switch (type) {
		case 1:
			len = 2 + rnd() % 512;
			p[at + 4] = rnd() % 256;
			p[at + 5] = 0;
			break;
		case 4:
			len = 2;
			put16le(p + at + 4, rnd() % 4 - 1);
			break;
		case 6:
			len = 2;
			if (rnd() % 8 == 0) {
				put16le(p + at + 4, 0xfffe);
				put32le(p + at, 6 | len<<8);
				at += 4 + len;
				p[at] = 7;
				len = 0;
				repeats--;
				break;
			}
			put16le(p + at + 4, rnd() % 4);
			break;
		case 7:
			len = 0;
			break;
		case 8:
			len = 4;
			put16le(p + at + 4, rnd() % 4 == 0 ? 0xffff : rnd() % 0x10000);
			p[at + 6] = 0;
			p[at + 7] = rnd() % 2;
			put32le(p + at, 8 | len<<8);
			at += 4 + len;
			p[at] = 1;
			len = 2 + rnd() % 256;
			break;
		case 9:
			len = 12 + rnd() % 512;
			put32le(p + at + 4, 4000 + rnd() % 40000);
			p[at + 8] = 8;
			p[at + 9] = 1 + rnd() % 2;
			put16le(p + at + 10, rnd() % 3 == 0 ? 2 : rnd() % 2 ? 4 : 0);
			break;
		default:
			len = rnd() % 64;
			break;
		}
		if (at + 4 + len + 8 > n)
			break;
		put32le(p + at, (U32)p[at] | len<<8);
		at += 4 + len;
	}
	p[at] = 0;
	return at + 1;
}

/*
 * Both sides' traces emptied, their files' handles at their start, the
 * sums of their calls of the files begun again.
 */
static void
tracereset(void)
{
	Memfile *m;
	int k, i;

	for (k = 0; k < 2; k++) {
		fileops[k] = 0;
		m = findmem(k == 0 ? "trace0" : "trace");
		if (m == NULL)
			continue;
		m->size = 0;
		for (i = 0; i < Nhandles; i++)
			if (handles[k][i].m == m)
				handles[k][i].pos = 0;
	}
}

/* the image's routine at name called with up to 5 arguments, its PC the test's */
static uint32_t
icall5(char *name, int n, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4)
{
	int32_t args[5];

	args[0] = (int32_t)a0;
	args[1] = (int32_t)a1;
	args[2] = (int32_t)a2;
	args[3] = (int32_t)a3;
	args[4] = (int32_t)a4;
	return pccall(name, n, args);
}

static uint32_t
icall(char *name, int n, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
	return icall5(name, n, a0, a1, a2, a3, 0);
}

/* the image's sample k, and ours */
static uint32_t
isample(int k)
{
	return imagesamples + k*Imagesample;
}

static HSAMPLE
csample(int k)
{
	return &ourdig->samples[k];
}

/*
 * v written where a sample past the n at p, of size bytes and their
 * status at status, would keep its status, where the block of the arena
 * under MSS's has room: MSS's size lies in the long before p, the
 * arena's class in the one before it.
 */
static void
pastsample(uint8_t *p, U32 n, U32 size, U32 status, U32 v)
{
	U32 k, at;

	memcpy(&k, p - 8, 4);
	at = n*size + status;
	if (k < 32 && at + 4 <= (1u<<k) - 20)
		put32le(p + at, v);
}

/* the status past the last sample said v on both sides */
static void
pastsamples(U32 v)
{
	if (imagesamples != 0)
		pastsample((uint8_t*)(uintptr_t)imagesamples, ourdig->n_samples, Imagesample, 8, v);
	pastsample((uint8_t*)ourdig->samples, ourdig->n_samples, sizeof(SAMPLE), offsetof(SAMPLE, status), v);
}

/*
 * The fields of every sample past its tag, driver and status, which
 * diginit leaves as the allocator's memory held them, zeroed on both
 * sides: the tests call the API on samples still free, whose junk
 * indexes would send the assembly past their buffers.
 */
static void
samplesclear(void)
{
	int k;

	for (k = 0; k < ourdig->n_samples; k++) {
		if (imagesamples != 0)
			memset((uint8_t*)(uintptr_t)isample(k) + 12, 0, Imagesample - 12);
		memset((uint8_t*)csample(k) + offsetof(SAMPLE, start), 0, sizeof(SAMPLE) - offsetof(SAMPLE, start));
	}
}

/*
 * Whether S, played for ever, loops on an empty block, its loop's
 * start at or past the loop's end or the buffer's, which the assembly's
 * service merges for ever.
 */
static int
endless(HSAMPLE S)
{
	U32 cur, end, pos;

	if (S->status != SMP_PLAYING || S->loop_count > 0 || S->current_buffer > 1)
		return 0;
	cur = S->current_buffer;
	end = S->len[cur];
	if (S->loop_end != -1 && (U32)S->loop_end < end)
		end = S->loop_end;
	pos = S->loop_start;
	if ((S->format & DIG_F_ADPCM_MASK) && S->adpcm.blocksize != 0)
		pos = ((U32)((S32)S->adpcm.blocksize / 2) + pos) / S->adpcm.blocksize;
	return (S32)(end - pos) <= 0;
}

/* the step indexes of an IMA ADPCM decoder's buf in format made 88 at most */
static void
indexclamp(uint8_t *buf, S32 format)
{
	if (format & DIG_F_STEREO_MASK) {
		buf[32] %= 89;
		buf[34] %= 89;
	} else
		buf[16] %= 89;
}

/*
 * Before a service, on both sides: the samples that would loop for ever
 * on an empty block played once more, and the step indexes of the IMA
 * ADPCM decoders made 88 at most. A type changed from stereo to mono
 * leaves a sample's byte where mono keeps its index, which sends the
 * assembly past its steps.
 */
static void
servesafe(void)
{
	HSAMPLE S;
	int k;

	for (k = 0; k < ourdig->n_samples; k++) {
		S = csample(k);
		if (endless(S)) {
			icall("_AIL_set_sample_loop_count", 2, isample(k), 1, 0, 0);
			AIL_set_sample_loop_count(S, 1);
		}
		if ((S->format & DIG_F_ADPCM_MASK) == 0)
			continue;
		indexclamp(S->adpcm.buf, S->format);
		if (imagesamples != 0)
			indexclamp((uint8_t*)(uintptr_t)isample(k) + 0x8b4, S->format);
	}
}

/*
 * The formats a driver of the test plays, its flags those the copies
 * into the half buffers have routines for: the order, the split and two
 * buffers in stereo alone, the polarity in 16 bits alone.
 */
static void
fixddt(DIG_DDT *t)
{
	int i;
	U32 f;

	for (i = 0; i < 4; i++) {
		f = t->format_data[i].flags;
		if ((i & DIG_F_STEREO_MASK) == 0)
			f &= ~(DIG_PCM_ORDER|DIG_PCM_SPLIT|DIG_DUAL_DMA);
		if ((i & DIG_F_16BITS_MASK) == 0)
			f &= ~DIG_PCM_POLARITY;
		t->format_data[i].flags = f;
	}
}

/* a sample's format and flags the mixer has routines for: IMA ADPCM signed, in its order */
static void
rndformat(S32 *format, U32 *flags)
{
	*format = rnd() % 8;
	*flags = rnd() % 8;
	if (*format & DIG_F_ADPCM_MASK)
		*flags = DIG_PCM_SIGN;
}

/* the preferences of the digital driver set on both sides */
static void
digprefs(void)
{
	static const S32 rates[] = { 0, 1, 2, 11025, 22050, 44100, 8000 };
	S32 p[20];
	int i;

	for (i = 0; i < 20; i++)
		p[i] = AIL_preference[i];
	p[DIG_SERVICE_RATE] = 50 + rnd() % 300;
	p[DIG_HARDWARE_SAMPLE_RATE] = rates[rnd() % nelem(rates)];
	p[DIG_LATENCY] = 10 + rnd() % 200;
	p[DIG_MIXER_CHANNELS] = 1 + rnd() % Nsamples;
	p[DIG_DEFAULT_VOLUME] = rnd() % 128;
	p[DIG_RESAMPLING_TOLERANCE] = rnd() % 2000;
	p[DIG_USE_STEREO] = rnd() % 2;
	p[DIG_USE_16_BITS] = rnd() % 2;
	p[DIG_ALLOW_16_BIT_DMA] = rnd() % 2;
	p[DIG_SS_LOCK] = rnd() % 2;
	p[AIL_SCAN_FOR_HARDWARE] = rnd() % 2;
	p[AIL_ALLOW_VDM_EXECUTION] = rnd() % 4 == 0;
	for (i = 0; i < 20; i++) {
		icall("_AIL_set_preference", 2, i, p[i], 0, 0);
		AIL_set_preference(i, p[i]);
	}
}

/* the environment's strings a driver's I/O parameters come from: the device's, another's, a refusal, none */
static char	*digenvs[] = { "0220", "0240", "x", "0220 I7", "" };

/*
 * The names of the environment's strings in low memory, those of
 * rnddriver's drivers, each set to one of digenvs.
 */
static void
digenv(void)
{
	static char *names[4] = { "MSS_TEST0", "MSS_TEST1", "MSS_TEST2", "MSS_TEST3" };
	int i;

	for (i = 0; i < 4; i++) {
		snprintf(low(Lowa + 64*i + envoffs[i]), 32, "%s", names[i]);
		envnames[1 + i] = names[i];
		envvalues[1 + i] = digenvs[rnd() % nelem(digenvs)];
	}
}

enum
{
	Lowcfg = Lowa + 0x300,	/* the digital driver's configurations of I/O */
};

/*
 * The test driver's configurations of I/O, none or up to 3 in low
 * memory, each of the device's parameters, another's or -1, which
 * takes the first configuration's.
 */
static void
rndconfigs(Digdriver *d)
{
	static const S16 ios[] = { 0x220, 0x240, -1 };
	static const S16 irqs[] = { 5, 7, -1 };
	IO_PARMS *c;
	int i, k, n;

	n = rnd() % 2 ? 0 : 1 + rnd() % 3;
	d->hdr.num_IO_configurations = n;
	d->hdr.common_IO_configurations = realaddr(Lowcfg);
	c = low(Lowcfg);
	for (i = 0; i < n; i++) {
		c[i].IO = ios[rnd() % nelem(ios)];
		c[i].IRQ = irqs[rnd() % nelem(irqs)];
		c[i].DMA_8_bit = rnd() % 2 ? 1 : -1;
		c[i].DMA_16_bit = rnd() % 2 ? 5 : -1;
		for (k = 0; k < 4; k++)
			c[i].IO_reserved[k] = rnd() % 2 ? (S32)(rnd() % 16) : -1;
	}
}

/*
 * The test driver's configurations of I/O, two: another device's with
 * its values set, then the device's with every other value -1.
 */
static void
cfgdefaults(Digdriver *d)
{
	IO_PARMS *c;
	int k;

	d->hdr.num_IO_configurations = 2;
	d->hdr.common_IO_configurations = realaddr(Lowcfg);
	c = low(Lowcfg);
	c[0].IO = 0x240;
	c[0].IRQ = 7;
	c[0].DMA_8_bit = 3;
	c[0].DMA_16_bit = 6;
	memset(&c[1], 0xff, sizeof c[1]);
	c[1].IO = 0x220;
	for (k = 0; k < 4; k++)
		c[0].IO_reserved[k] = 1 + k;
}

/*
 * The test driver's file in memory, in the driver directory DRV, and in
 * the current directory too where here is set.
 */
static int
digfile(int here)
{
	static char *names[2] = { "DRV\\TEST.DIG", "TEST.DIG" };
	Memfile *m;
	int i;

	dropmem(names[1]);
	for (i = 0; i < 1 + here; i++) {
		dropmem(names[i]);
		m = makemem(names[i]);
		if (m == NULL)
			return 0;
		free(m->data);
		m->data = malloc(sizeof digdrv);
		if (m->data == NULL) {
			fail("mss: out of memory");
			return 0;
		}
		memcpy(m->data, &digdrv, sizeof digdrv);
		m->size = m->cap = sizeof digdrv;
	}
	return 1;
}

/* the digital driver installed on both sides, at the I/O parameters io */
static int
diginstall(IO_PARMS *io)
{
	uint32_t a, c;

	rnddigdriver();
	fixddt(&testddt);
	memcpy(low(Imageddt), &testddt, sizeof testddt);
	imagedig = icall("_AIL_install_DIG_driver_image", 3, ptr32(&digdrv), sizeof digdrv, ptr32(io), 0);
	ourdig = AIL_install_DIG_driver_image(&digdrv, sizeof digdrv, io);
	a = imagedig != 0;
	c = ourdig != NULL;
	if (!same(&a, &c, 4)) {
		fail("mssdigital: AIL_install_DIG_driver_image gives %u, want %u", c, a);
		return 0;
	}
	if (ourdig == NULL) {
		imagedig = 0;
		return 1;
	}
	if (imagedig != 0)
		memcpy(&imagesamples, (uint8_t*)(uintptr_t)imagedig + 0x60, 4);
	samplesclear();
	return 1;
}

/*
 * The digital driver installed on both sides through DIG.INI, which
 * names the test driver's file, of the driver directory and of the
 * current one at times, or a file missing, or DIG.INI missing.
 */
static int
diginstallini(void)
{
	Memfile *m;
	uint32_t a, c, d;
	char *name;

	rnddigdriver();
	fixddt(&testddt);
	memcpy(low(Imageddt), &testddt, sizeof testddt);
	name = rnd() % 4 == 0 ? "MISSING.DIG" : "TEST.DIG";
	dropmem("DIG.INI");
	if (rnd() % 8 != 0) {
		m = makemem("DIG.INI");
		if (m == NULL)
			return 0;
		mappend(m, "; the test's\r\nDRIVER ");
		mappend(m, name);
		mappend(m, "\r\nDEVICE Test device\r\nIO_ADDR 220\r\nIRQ 5\nDMA_8_bit 1\nDMA_16_bit 5\n");
	}
	if (!digfile(rnd() % 2))
		return 0;
	icall("_AIL_set_driver_directory", 1, ptr32("DRV"), 0, 0, 0);
	AIL_set_driver_directory("DRV");
	d = 0;
	ourdig = NULL;
	a = icall("_AIL_install_DIG_INI", 1, ptr32(&d), 0, 0, 0);
	c = AIL_install_DIG_INI(&ourdig);
	imagedig = d;
	if (!same(&a, &c, 4)) {
		fail("mssdigital: AIL_install_DIG_INI gives %u, want %u", c, a);
		return 0;
	}
	if (ourdig == NULL) {
		imagedig = 0;
		return 1;
	}
	if (imagedig != 0)
		memcpy(&imagesamples, (uint8_t*)(uintptr_t)imagedig + 0x60, 4);
	samplesclear();
	return 1;
}

/*
 * The I/O parameters of a test: the device's, its 16-bit DMA and
 * reserved ones 0 at times, another's at 0x240, or all -1.
 */
static void
rndio(IO_PARMS *io)
{
	int k;

	memset(io, 0xff, sizeof *io);
	switch (rnd() % 4) {
	case 0:
		io->IO = 0x240;
		break;
	default:
		io->IO = 0x220;
		io->IRQ = 5 + rnd() % 3;
		io->DMA_8_bit = 1;
		io->DMA_16_bit = rnd() % 4 == 0 ? 0 : 5;
		for (k = 0; k < 4; k++)
			if (rnd() % 4 == 0)
				io->IO_reserved[k] = 0;
		break;
	}
}

/* a sample's volume or pan, or the master volume: 0 to 127, at times their edges, those of 32 bits or any */
static S32
rndlevel(void)
{
	static const S32 edges[] = { -0x7fffffff - 1, -0x10000, -128, -1, 0, 1, 64, 126, 127, 128, 255, 0x10000, 0x7fffffff };

	if (rnd() % 4 != 0)
		return rnd() % 128;
	if (rnd() % 2)
		return edges[rnd() % nelem(edges)];
	return (S32)rnd();
}

/*
 * A digital driver's install that may fail, on both sides: out of
 * memory at one of its allocations, out of timers, of a MIDI driver, in
 * VDM with half buffers of about 2K at least, from its file, of the
 * current directory, of the driver directory or missing, or at the I/O
 * parameters of another device, of -1 or NULL, which the environment or
 * the configurations may find, the first's values taking the place of a
 * later one's -1. A driver installed is uninstalled. The drivers, the
 * timers, the memory and the API, its error and its calls of the files
 * among it, are compared after each. The timers it takes get the value
 * 0, where an earlier driver's address stays.
 */
static int
digfail(void)
{
	static char *files[4][2] = {
		{ "DRV\\TEST.DIG", "" }, { "TEST.DIG", "DRV" }, { "MISSING.DIG", "DRV" }, { "MISSING.DIG", "" },
	};
	static const S32 mins[] = { 0x7ff, 0x800, 0x801, 0x1000 };
	HTIMER t[16];
	IO_PARMS io;
	uint32_t it[16], a, c, iop, ivdm, cvdm;
	IO_PARMS *cop;
	int kind, ni, nt, file, i;

	rnddigdriver();
	rndconfigs(&digdrv.d);
	fixddt(&testddt);
	rndio(&io);
	if (rnd() % 3 == 0)
		io.IO = -1;
	iop = ptr32(&io);
	cop = &io;
	kind = rnd() % 5;
	file = rnd() % 2 ? (int)(rnd() % 4) : -1;
	ni = nt = 0;
	ivdm = cvdm = 0;
	switch (kind) {
	case 0:
		setallocfault(1 + rnd() % 7);
		break;
	case 1:
		digdrv.d.hdr.service_rate = 0;
		while (ni < 16 && (it[ni] = icall("_AIL_register_timer", 1, 0, 0, 0, 0)) != 0xffffffff)
			icall("_AIL_set_timer_user", 2, it[ni++], 0, 0, 0);
		while (nt < 16 && (t[nt] = AIL_register_timer(NULL)) != -1)
			AIL_set_timer_user(t[nt++], 0);
		break;
	case 2:
		strncpy((char*)digdrv.d.hdr.ID, "AIL3MDI", sizeof digdrv.d.hdr.ID);
		break;
	case 3:
		for (i = 0; i < 4; i++) {
			testddt.format_data[i].min_DMA_half_buffer_size = mins[rnd() % nelem(mins)];
			testddt.format_data[i].max_DMA_half_buffer_size = rnd() % 2 ? 0x801 : 0x800 << rnd() % 4;
		}
		ivdm = icall("_AIL_set_preference", 2, AIL_ALLOW_VDM_EXECUTION, 1, 0, 0);
		cvdm = AIL_set_preference(AIL_ALLOW_VDM_EXECUTION, 1);
		break;
	default:
		io.IO = 0x240;
		if (rnd() % 2) {
			iop = 0;
			cop = NULL;
		}
		if (rnd() % 2)
			cfgdefaults(&digdrv.d);
		break;
	}
	memcpy(low(Imageddt), &testddt, sizeof testddt);
	if (file >= 0) {
		if (!digfile(rnd() % 2))
			return 0;
		icall("_AIL_set_driver_directory", 1, ptr32(files[file][1]), 0, 0, 0);
		AIL_set_driver_directory(files[file][1]);
		imagedig = icall("_AIL_install_DIG_driver_file", 2, ptr32(files[file][0]), iop, 0, 0);
		ourdig = AIL_install_DIG_driver_file(files[file][0], cop);
	} else {
		imagedig = icall("_AIL_install_DIG_driver_image", 3, ptr32(&digdrv), sizeof digdrv, iop, 0);
		ourdig = AIL_install_DIG_driver_image(&digdrv, sizeof digdrv, cop);
	}
	setallocfault(0);
	if (kind == 3) {
		icall("_AIL_set_preference", 2, AIL_ALLOW_VDM_EXECUTION, ivdm, 0, 0);
		AIL_set_preference(AIL_ALLOW_VDM_EXECUTION, cvdm);
	}
	while (ni > 0)
		icall("_AIL_release_timer_handle", 1, it[--ni], 0, 0, 0);
	while (nt > 0)
		AIL_release_timer_handle(t[--nt]);
	a = imagedig != 0;
	c = ourdig != NULL;
	if (!same(&a, &c, 4)) {
		fail("mssdigital: a failing install of kind %d gives %u, want %u", kind, c, a);
		return 0;
	}
	if (imagedig != 0)
		memcpy(&imagesamples, (uint8_t*)(uintptr_t)imagedig + 0x60, 4);
	if (!samedig("mssdigital: a failing install") || !sametimers("mssdigital: a failing install")
	|| !sameapi("mssdigital: a failing install", "trace0", "trace"))
		return 0;
	if (ourdig != NULL) {
		icall("_AIL_uninstall_DIG_driver", 1, imagedig, 0, 0, 0);
		AIL_uninstall_DIG_driver(ourdig);
		imagedig = 0;
		ourdig = NULL;
		if (!samedig("mssdigital: AIL_uninstall_DIG_driver") || !sametimers("mssdigital: AIL_uninstall_DIG_driver"))
			return 0;
	}
	return 1;
}

/*
 * Drivers installed and uninstalled n times on both sides at the edges
 * of their configuration: one format played or more, the one the
 * preferences ask first, every format at the same rates, three alike
 * whose half buffers lie halfway between two powers of two, or a
 * nominal rate halfway from the least that DIG_HARDWARE_SAMPLE_RATE
 * asks for, DMA reserves from 1K to 32K, past a power of two by one too,
 * and VDM's bounds. The preferences go back as they were after.
 */
static int
digconfigs(int n)
{
	static const S32 prefs[6] = {
		DIG_HARDWARE_SAMPLE_RATE, DIG_LATENCY, DIG_DMA_RESERVE, DIG_USE_STEREO, DIG_USE_16_BITS, AIL_ALLOW_VDM_EXECUTION,
	};
	static const S32 reserves[] = { 0x400, 0x1001, 0x2001, 0x4001, 0x8000 };
	uint32_t was[2][6], a, c;
	S32 v[6], r[3], f, bc, minb, maxb;
	DIG_MODE *m;
	IO_PARMS io;
	int k, i;

	for (k = 0; k < n; k++) {
		rnddigdriver();
		f = rnd() % 4;
		bc = (f & DIG_F_STEREO_MASK ? 2 : 1) * (f & DIG_F_16BITS_MASK ? 2 : 1);
		switch (rnd() % 3) {
		case 0:
			r[0] = r[1] = r[2] = 3000;
			break;
		case 1:
			r[0] = 8000 + rnd() % 4000;
			r[1] = r[0] + 2*(1 + rnd() % 3000);
			r[2] = r[1] + 4000 + rnd() % 20000;
			break;
		default:
			r[0] = 4000 + rnd() % 8000;
			r[1] = 11025 + rnd() % 20000;
			r[2] = 22050 + rnd() % 30000;
			break;
		}
		minb = 8 << rnd() % 7;
		maxb = rnd() % 4 == 0 ? 0x801 : 512 << rnd() % 6;
		for (i = 0; i < 16; i++) {
			m = &testddt.format_data[i];
			m->min_sample_rate = r[0];
			m->nom_sample_rate = r[1];
			m->max_sample_rate = r[2];
			m->min_DMA_half_buffer_size = minb;
			m->max_DMA_half_buffer_size = maxb;
		}
		if (rnd() % 2)
			memset(testddt.format_supported, 0, sizeof testddt.format_supported);
		testddt.format_supported[f] = 1;
		fixddt(&testddt);
		memcpy(low(Imageddt), &testddt, sizeof testddt);
		if (rnd() % 4 == 0)
			v[0] = rnd() % 3;
		else if (rnd() % 2)
			v[0] = (r[0] + r[1]) / 2;
		else
			v[0] = r[rnd() % 3];
		v[1] = r[0] == r[2] ? (1 << (3 + rnd() % 10)) / bc : 10 + (S32)(rnd() % 200);
		v[2] = reserves[rnd() % nelem(reserves)];
		v[3] = (f & DIG_F_STEREO_MASK) != 0;
		v[4] = (f & DIG_F_16BITS_MASK) != 0;
		v[5] = rnd() % 8 == 0;
		for (i = 0; i < 6; i++) {
			was[0][i] = icall("_AIL_set_preference", 2, prefs[i], v[i], 0, 0);
			was[1][i] = AIL_set_preference(prefs[i], v[i]);
		}
		rndio(&io);
		io.IO = 0x220;
		imagedig = icall("_AIL_install_DIG_driver_image", 3, ptr32(&digdrv), sizeof digdrv, ptr32(&io), 0);
		ourdig = AIL_install_DIG_driver_image(&digdrv, sizeof digdrv, &io);
		for (i = 0; i < 6; i++) {
			icall("_AIL_set_preference", 2, prefs[i], was[0][i], 0, 0);
			AIL_set_preference(prefs[i], was[1][i]);
		}
		a = imagedig != 0;
		c = ourdig != NULL;
		if (!same(&a, &c, 4)) {
			fail("mssdigital: a configuration's install gives %u, want %u", c, a);
			return 0;
		}
		if (imagedig != 0)
			memcpy(&imagesamples, (uint8_t*)(uintptr_t)imagedig + 0x60, 4);
		if (!samedig("mssdigital: a configuration's install"))
			return 0;
		if (ourdig != NULL) {
			icall("_AIL_uninstall_DIG_driver", 1, imagedig, 0, 0, 0);
			AIL_uninstall_DIG_driver(ourdig);
			imagedig = 0;
			ourdig = NULL;
			if (!samedig("mssdigital: a configuration's uninstall"))
				return 0;
		}
	}
	return 1;
}

/*
 * The digital driver of a traced round uninstalled and installed again,
 * from its image, from its file and through DIG.INI, the traces compared
 * after each, the addresses they print named on both sides: the
 * driver's image, its I/O parameters, the handle DIG.INI's install
 * writes and each driver installed.
 */
static int
digtraced(void)
{
	static IO_PARMS io;
	static uint32_t d;
	Memfile *m;
	uint32_t a, c;
	int k;

	alias(ptr32(&digdrv), (uintptr_t)&digdrv);
	alias(ptr32(&io), (uintptr_t)&io);
	alias(ptr32(&d), (uintptr_t)&ourdig);
	for (k = 0; k < 3; k++) {
		icall("_AIL_uninstall_DIG_driver", 1, imagedig, 0, 0, 0);
		AIL_uninstall_DIG_driver(ourdig);
		imagedig = 0;
		ourdig = NULL;
		if (!samedig("mssdigital: AIL_uninstall_DIG_driver") || !sameapi("mssdigital: AIL_uninstall_DIG_driver", "trace0", "trace"))
			return 0;
		rnddigdriver();
		fixddt(&testddt);
		memcpy(low(Imageddt), &testddt, sizeof testddt);
		rndio(&io);
		io.IO = 0x220;
		if (!digfile(0))
			return 0;
		a = c = 1;
		switch (k) {
		case 0:
			imagedig = icall("_AIL_install_DIG_driver_image", 3, ptr32(&digdrv), sizeof digdrv, ptr32(&io), 0);
			ourdig = AIL_install_DIG_driver_image(&digdrv, sizeof digdrv, &io);
			break;
		case 1:
			icall("_AIL_set_driver_directory", 1, ptr32(""), 0, 0, 0);
			AIL_set_driver_directory("");
			imagedig = icall("_AIL_install_DIG_driver_file", 2, ptr32("DRV\\TEST.DIG"), ptr32(&io), 0, 0);
			ourdig = AIL_install_DIG_driver_file("DRV\\TEST.DIG", &io);
			break;
		default:
			dropmem("DIG.INI");
			m = makemem("DIG.INI");
			if (m == NULL)
				return 0;
			mappend(m, "DRIVER TEST.DIG\r\nDEVICE Test device\r\nIO_ADDR 220\r\n");
			icall("_AIL_set_driver_directory", 1, ptr32("DRV"), 0, 0, 0);
			AIL_set_driver_directory("DRV");
			d = 0;
			a = icall("_AIL_install_DIG_INI", 1, ptr32(&d), 0, 0, 0);
			c = AIL_install_DIG_INI(&ourdig);
			imagedig = d;
			break;
		}
		if (!same(&a, &c, 4)) {
			fail("mssdigital: AIL_install_DIG_INI traced gives %u, want %u", c, a);
			return 0;
		}
		a = imagedig != 0;
		c = ourdig != NULL;
		if (!same(&a, &c, 4)) {
			fail("mssdigital: install %d traced gives %u, want %u", k, c, a);
			return 0;
		}
		if (ourdig == NULL) {
			imagedig = 0;
			return samedig("mssdigital: an install traced") && sameapi("mssdigital: an install traced", "trace0", "trace");
		}
		if (imagedig != 0)
			memcpy(&imagesamples, (uint8_t*)(uintptr_t)imagedig + 0x60, 4);
		samplesclear();
		alias(imagedig, (uintptr_t)ourdig);
		aliasarray(imagesamples, Imagesample, (uintptr_t)ourdig->samples, sizeof(SAMPLE), ourdig->n_samples);
		if (!samedig("mssdigital: an install traced") || !sameapi("mssdigital: an install traced", "trace0", "trace"))
			return 0;
	}
	return 1;
}

/*
 * The least buffers of a sample, the image's and ours in *a and *c, of
 * random formats at rates about the hardware's and resampling's
 * tolerances, at the hardware's rate or at -1 or -2 in its place.
 */
static int
leastbuffers(uint32_t *a, uint32_t *c)
{
	static const S32 fmts[] = { 0, 1, 2, 3, 5, 7 };
	uint32_t x, ia, ca, itol, ctol, tol;
	S32 hw, format;
	int k;

	hw = ourdig->DMA_rate;
	if (rnd() % 4 == 0) {
		x = -1 - rnd() % 2;
		if (imagedig != 0)
			memcpy((uint8_t*)(uintptr_t)imagedig + 0x18, &x, 4);
		ourdig->DMA_rate = x;
	}
	itol = ctol = 0;
	*a = *c = 0;
	for (k = 0; k < 16; k++) {
		format = fmts[rnd() % nelem(fmts)];
		x = hw;
		switch (rnd() % 4) {
		case 0:
			break;
		case 1:
			x /= 2;
			break;
		case 2:
			x /= 4;
			break;
		default:
			x = 4000 + rnd() % 44000;
			break;
		}
		tol = rnd() % 4 == 0 ? rnd() % 70000 : rnd() % 2000;
		ia = icall("_AIL_set_preference", 2, DIG_RESAMPLING_TOLERANCE, tol, 0, 0);
		ca = AIL_set_preference(DIG_RESAMPLING_TOLERANCE, tol);
		if (k == 0) {
			itol = ia;
			ctol = ca;
		}
		*a = *a*31 + icall("_AIL_minimum_sample_buffer_size", 3, imagedig, x, format, 0);
		*c = *c*31 + AIL_minimum_sample_buffer_size(ourdig, x, format);
	}
	icall("_AIL_set_preference", 2, DIG_RESAMPLING_TOLERANCE, itol, 0, 0);
	AIL_set_preference(DIG_RESAMPLING_TOLERANCE, ctol);
	if (imagedig != 0)
		memcpy((uint8_t*)(uintptr_t)imagedig + 0x18, &hw, 4);
	ourdig->DMA_rate = hw;
	return 1;
}

/* every call of the samples' API that takes a NULL sample, the image's, then ours: the sum of their results */
static U32
nullimage(U32 index, U32 value)
{
	U32 h;

	h = icall("_AIL_sample_buffer_ready", 1, 0, 0, 0, 0);
	h = h*31 + icall("_AIL_sample_loop_count", 1, 0, 0, 0, 0);
	h = h*31 + icall("_AIL_sample_position", 1, 0, 0, 0, 0);
	h = h*31 + icall("_AIL_sample_pan", 1, 0, 0, 0, 0);
	h = h*31 + icall("_AIL_sample_volume", 1, 0, 0, 0, 0);
	h = h*31 + icall("_AIL_sample_playback_rate", 1, 0, 0, 0, 0);
	h = h*31 + icall("_AIL_sample_status", 1, 0, 0, 0, 0);
	h = h*31 + icall("_AIL_sample_user_data", 2, 0, index, 0, 0);
	h = h*31 + icall("_AIL_register_SOB_callback", 2, 0, addr(stubsob), 0, 0);
	h = h*31 + icall("_AIL_register_EOB_callback", 2, 0, addr(stubeob), 0, 0);
	h = h*31 + icall("_AIL_register_EOS_callback", 2, 0, addr(stubeos), 0, 0);
	icall("_AIL_set_sample_user_data", 3, 0, index, value, 0);
	icall("_AIL_load_sample_buffer", 4, 0, 0, ptr32(adata), 16);
	icall("_AIL_end_sample", 1, 0, 0, 0, 0);
	icall("_AIL_resume_sample", 1, 0, 0, 0, 0);
	icall("_AIL_stop_sample", 1, 0, 0, 0, 0);
	icall("_AIL_start_sample", 1, 0, 0, 0, 0);
	icall("_AIL_set_sample_loop_block", 3, 0, value, value, 0);
	icall("_AIL_set_sample_loop_count", 2, 0, value, 0, 0);
	icall("_AIL_set_sample_position", 2, 0, value, 0, 0);
	icall("_AIL_set_sample_pan", 2, 0, value, 0, 0);
	icall("_AIL_set_sample_volume", 2, 0, value, 0, 0);
	icall("_AIL_set_sample_playback_rate", 2, 0, value, 0, 0);
	icall("_AIL_set_sample_type", 3, 0, value, value, 0);
	icall("_AIL_set_sample_address", 3, 0, ptr32(adata), 16, 0);
	icall("_AIL_set_sample_adpcm_block_size", 2, 0, value, 0, 0);
	icall("_AIL_init_sample", 1, 0, 0, 0, 0);
	icall("_AIL_release_sample_handle", 1, 0, 0, 0, 0);
	return h;
}

static U32
nullours(U32 index, U32 value)
{
	U32 h;

	h = AIL_sample_buffer_ready(NULL);
	h = h*31 + AIL_sample_loop_count(NULL);
	h = h*31 + AIL_sample_position(NULL);
	h = h*31 + AIL_sample_pan(NULL);
	h = h*31 + AIL_sample_volume(NULL);
	h = h*31 + AIL_sample_playback_rate(NULL);
	h = h*31 + AIL_sample_status(NULL);
	h = h*31 + AIL_sample_user_data(NULL, index);
	h = h*31 + (AIL_register_SOB_callback(NULL, oursob) != NULL);
	h = h*31 + (AIL_register_EOB_callback(NULL, oureob) != NULL);
	h = h*31 + (AIL_register_EOS_callback(NULL, oureos) != NULL);
	AIL_set_sample_user_data(NULL, index, value);
	AIL_load_sample_buffer(NULL, 0, cdata, 16);
	AIL_end_sample(NULL);
	AIL_resume_sample(NULL);
	AIL_stop_sample(NULL);
	AIL_start_sample(NULL);
	AIL_set_sample_loop_block(NULL, value, value);
	AIL_set_sample_loop_count(NULL, value);
	AIL_set_sample_position(NULL, value);
	AIL_set_sample_pan(NULL, value);
	AIL_set_sample_volume(NULL, value);
	AIL_set_sample_playback_rate(NULL, value);
	AIL_set_sample_type(NULL, value, value);
	AIL_set_sample_address(NULL, cdata, 16);
	AIL_set_sample_adpcm_block_size(NULL, value);
	AIL_init_sample(NULL);
	AIL_release_sample_handle(NULL);
	return h;
}

/*
 * Sample 0 set on both sides from VOC files at off in the data, one for
 * each form of their first block of sound at its edges: 8 bits in mono
 * and stereo at the time constant 0xffff, and the extended block of each
 * count of channels and each codec, its reserved bytes set, the sample's
 * type IMA ADPCM before each, which the forms MSS knows set. The data
 * take 64 bytes.
 */
static int
vocforms(U32 off)
{
	static const U8 forms[][3] = {
		{ 8, 0, 0 }, { 8, 1, 0 }, { 9, 1, 0 }, { 9, 2, 0 }, { 9, 1, 4 },
		{ 9, 2, 4 }, { 9, 0, 0 }, { 9, 3, 4 }, { 9, 1, 2 }, { 9, 2, 1 },
	};
	uint8_t *p;
	U32 a, c, at;
	int k;

	for (k = 0; k < (int)nelem(forms); k++) {
		p = cdata + off;
		memcpy(p, "Creative Voice File\x1a", 20);
		put16le(p + 20, 26);
		put16le(p + 22, 0x10a);
		put16le(p + 24, 0x1129);
		at = 26;
		if (forms[k][0] == 8) {
			put32le(p + at, 8 | 4<<8);
			put16le(p + at + 4, 0xffff);
			p[at + 6] = 0;
			p[at + 7] = forms[k][1];
			at += 8;
			put32le(p + at, 1 | 10<<8);
			p[at + 4] = 0x80;
			p[at + 5] = 0;
			memset(p + at + 6, 0x40, 8);
			at += 14;
		} else {
			put32le(p + at, 9 | 20<<8);
			put32le(p + at + 4, 22050);
			p[at + 8] = forms[k][2] == 4 ? 16 : 8;
			p[at + 9] = forms[k][1];
			put16le(p + at + 10, forms[k][2]);
			memset(p + at + 12, 0x5a, 4);
			memset(p + at + 16, 0x40, 8);
			at += 24;
		}
		p[at++] = 0;
		memcpy(adata + off, p, at);
		icall("_AIL_set_sample_type", 3, isample(0), DIG_F_ADPCM_MASK|DIG_F_STEREO_16, DIG_PCM_SIGN, 0);
		AIL_set_sample_type(csample(0), DIG_F_ADPCM_MASK|DIG_F_STEREO_16, DIG_PCM_SIGN);
		a = icall("_AIL_set_sample_file", 3, isample(0), ptr32(adata + off), 0xffffffff, 0);
		c = AIL_set_sample_file(csample(0), cdata + off, -1);
		if (!same(&a, &c, 4)) {
			fail("mssdigital: a VOC file of form %d gives %u, want %u", k, c, a);
			return 0;
		}
		if (!samedig("mssdigital: a VOC file of each form"))
			return 0;
	}
	return 1;
}

/*
 * Sample i, where it is taken, played on both sides through its loops:
 * a buffer of 4K to 12K bytes of the data, a loop in it at the edges,
 * its start 0 or within it, its end at the start, at 0 or past the
 * start, a count of 0 to 3, a byte before the buffer's end at times,
 * then up to 16 services as the driver plays its halves in turn.
 */
static int
loopplay(int i)
{
	U32 off, len, x, y, n;
	int k;

	if (csample(i)->status == SMP_FREE)
		return 1;
	len = 4096 + rnd() % 8192;
	off = rnd() % (Ndata/2 - len);
	icall("_AIL_set_sample_address", 3, isample(i), ptr32(adata + off), len, 0);
	AIL_set_sample_address(csample(i), cdata + off, len);
	x = rnd() % 2 ? 0 : rnd() % (len/2);
	switch (rnd() % 4) {
	case 0:
		y = x;
		break;
	case 1:
		y = 0;
		break;
	default:
		y = x + 1 + rnd() % (len/2);
		break;
	}
	icall("_AIL_set_sample_loop_block", 3, isample(i), x, y, 0);
	AIL_set_sample_loop_block(csample(i), x, y);
	n = rnd() % 4;
	icall("_AIL_set_sample_loop_count", 2, isample(i), n, 0, 0);
	AIL_set_sample_loop_count(csample(i), n);
	icall("_AIL_start_sample", 1, isample(i), 0, 0, 0);
	AIL_start_sample(csample(i));
	if (rnd() % 4 == 0) {
		icall("_AIL_set_sample_position", 2, isample(i), len - 1, 0, 0);
		AIL_set_sample_position(csample(i), len - 1);
	}
	for (k = 0; k < 16 && csample(i)->status == SMP_PLAYING; k++) {
		setactive(k & 1);
		ncb[0] = ncb[1] = 0;
		servesafe();
		imageon();
		callpascal1(sym("L8e9c0"), imagedig);
		imageoff();
		digserve(ourdig);
		if (!samedig("mssdigital: a sample played through its loops"))
			return 0;
	}
	return 1;
}

/* ours, an end of a buffer that takes its sample's end off */
static void AILCALLBACK
eobtakeseos(HSAMPLE S)
{
	AIL_register_EOS_callback(S, NULL);
}

/*
 * Ours alone, where the C departs from the assembly: a sample's values
 * past its 16, the 17th first, which the C leaves and reads as 0, an
 * IMA ADPCM position in blocks of 0 bytes, which the C takes as block 0,
 * the least buffers of the formats 4, 6 and past 7, at a hardware rate
 * of 0 too, which the C sizes from samples of 0 bytes, a callback that a
 * callback before it takes off, which the C passes over, a negative
 * count of samples, which the C serves as 0, and preferences of stereo
 * past 1 and a driver whose formats lie outside the order, which the C
 * configures from the first order and its first format, and the trace
 * of the configuration, its call and its results, which the C prints
 * from the values and the device's name. Ours alone too: the callback
 * of a VOC file's end, one of the sample's values, where its address
 * fits their 32 bits, a DMA reserve of 64K, whose memory the host's test
 * of a 64K page takes, and half buffers on a page's start under VDM,
 * which stay there.
 */
static void
digfixed(void)
{
	static const S32 orders[4][4] = {
		{ DIG_F_MONO_8, DIG_F_MONO_16, DIG_F_STEREO_8, DIG_F_STEREO_16 },
		{ DIG_F_MONO_16, DIG_F_MONO_8, DIG_F_STEREO_16, DIG_F_STEREO_8 },
		{ DIG_F_STEREO_8, DIG_F_STEREO_16, DIG_F_MONO_8, DIG_F_MONO_16 },
		{ DIG_F_STEREO_16, DIG_F_STEREO_8, DIG_F_MONO_16, DIG_F_MONO_8 },
	};
	static SAMPLE was;
	static char line[64 + sizeof cstr];
	IO_PARMS io;
	HSAMPLE S;
	U32 x, r, hw;
	S32 f, c, n, stereo, bits, sel, vdm, reserve;
	const S32 *order;
	int k, i;

	apijunk();
	AIL_startup();
	allocinit();
	rnddigdriver();
	fixddt(&testddt);
	rndio(&io);
	io.IO = 0x220;
	ourdig = AIL_install_DIG_driver_image(&digdrv, sizeof digdrv, &io);
	S = ourdig != NULL ? AIL_allocate_sample_handle(ourdig) : NULL;
	if (S == NULL) {
		fail("mssdigital: ours alone, the driver or its sample missing: %.60s", AIL_error);
		AIL_shutdown();
		ourdig = NULL;
		return;
	}
	for (k = 0; k < 64; k++) {
		x = k % 4 == 0 ? 16 + rnd() % 4 : 16 + rnd() % 0x7ffffff0;
		memcpy(&was, S, sizeof was);
		AIL_set_sample_user_data(S, x, (S32)rnd());
		c = AIL_sample_user_data(S, x);
		c |= memcmp(&was, S, sizeof was) != 0;
		f = 0;
		if (!same(&f, &c, 4)) {
			fail("mssdigital: the sample's value %u gives %d, or moves the others", x, c);
			break;
		}
	}
	c = 0;
	if ((uintptr_t)oureos == (U32)(uintptr_t)oureos) {
		memcpy(cdata, "Creative Voice File\x1a", 20);
		put16le(cdata + 20, 26);
		put16le(cdata + 22, 0x10a);
		put16le(cdata + 24, 0x1129);
		cdata[26] = 0;
		AIL_init_sample(S);
		AIL_set_sample_user_data(S, 8, (S32)(U32)(uintptr_t)oureos);
		ncb[1] = 0;
		c = AIL_set_sample_file(S, cdata, -1) != 0 || ncb[1] != 1 || cblog[1][0] != (2u<<16 | (U32)(S - ourdig->samples));
		AIL_set_sample_user_data(S, 8, 0);
	}
	f = 0;
	if (!same(&f, &c, 4))
		fail("mssdigital: a VOC file's end calls its callback %d times", ncb[1]);
	for (k = 0; k < 16; k++) {
		AIL_init_sample(S);
		AIL_set_sample_type(S, k % 2 ? DIG_F_ADPCM_MASK|DIG_F_STEREO_16 : DIG_F_ADPCM_MASK|DIG_F_MONO_16, DIG_PCM_SIGN);
		AIL_set_sample_adpcm_block_size(S, 0);
		AIL_set_sample_position(S, rnd());
		c = S->pos[S->current_buffer] != 0 || S->adpcm.blockleft != 0 || S->adpcm.offset != (k % 2 ? 32u : 16u);
		f = 0;
		if (!same(&f, &c, 4)) {
			fail("mssdigital: a position in IMA ADPCM blocks of 0 bytes moves the sample past block 0");
			break;
		}
	}
	hw = ourdig->DMA_rate;
	for (k = 0; k < 64; k++) {
		f = k % 4 == 0 ? 4 : k % 4 == 1 ? 6 : 8 + (S32)(rnd() % 1000);
		x = k % 8 == 0 ? hw : k % 8 == 1 ? hw / 2 : k % 8 == 2 ? hw / 4 : rnd() % 100000;
		if (k % 16 == 15)
			ourdig->DMA_rate = 0;
		c = AIL_minimum_sample_buffer_size(ourdig, x, f);
		r = (x == (U32)ourdig->DMA_rate || 2*x == (U32)ourdig->DMA_rate || 4*x == (U32)ourdig->DMA_rate) ? 0 : 256;
		ourdig->DMA_rate = hw;
		if (!same(&r, &c, 4)) {
			fail("mssdigital: the least buffer of format %d at %u hertz is %d, want %u", f, x, c, r);
			break;
		}
	}
	AIL_init_sample(S);
	AIL_set_sample_address(S, cdata, 64);
	AIL_register_EOB_callback(S, eobtakeseos);
	AIL_register_EOS_callback(S, oureos);
	ncb[1] = 0;
	AIL_start_sample(S);
	for (k = 0; k < 16 && S->status == SMP_PLAYING; k++) {
		setactive(k & 1);
		digserve(ourdig);
	}
	c = S->status != SMP_DONE || ncb[1] != 0 || S->EOS != NULL;
	f = 0;
	if (!same(&f, &c, 4))
		fail("mssdigital: a sample's end taken off by its buffer's end is called");
	AIL_init_sample(S);
	AIL_set_sample_address(S, cdata, 4096);
	AIL_start_sample(S);
	n = ourdig->n_samples;
	ourdig->n_samples = -1 - (S32)(rnd() % 16);
	setactive(0);
	digserve(ourdig);
	setactive(1);
	digserve(ourdig);
	c = ourdig->n_active_samples;
	ourdig->n_samples = n;
	f = 0;
	if (!same(&f, &c, 4))
		fail("mssdigital: a negative count of samples serves %d", c);
	for (k = 0; k < 16; k++) {
		AIL_shutdown();
		ourdig = NULL;
		apijunk();
		AIL_startup();
		allocinit();
		stereo = k % 2 ? 2 + (S32)(rnd() % 100) : (S32)(rnd() % 2);
		bits = rnd() % 2;
		AIL_set_preference(DIG_USE_STEREO, stereo);
		AIL_set_preference(DIG_USE_16_BITS, bits);
		rnddigdriver();
		if (k % 4 >= 2)
			memset(testddt.format_supported, 0, 4);
		fixddt(&testddt);
		rndio(&io);
		io.IO = 0x220;
		ourdig = AIL_install_DIG_driver_image(&digdrv, sizeof digdrv, &io);
		sel = stereo*2 | bits;
		order = orders[(U32)sel <= 3 ? sel : 0];
		r = order[0];
		for (i = 0; i < 4; i++)
			if (testddt.format_supported[order[i]]) {
				r = order[i];
				break;
			}
		c = ourdig != NULL ? ourdig->hw_format : -1;
		if (!same(&r, &c, 4)) {
			fail("mssdigital: stereo %d and 16 bits %d, formats %d%d%d%d, play format %d, want %u", stereo, bits,
				testddt.format_supported[0], testddt.format_supported[1], testddt.format_supported[2], testddt.format_supported[3], c, r);
			break;
		}
	}
	AIL_shutdown();
	ourdig = NULL;
	apijunk();
	envclear();
	envnames[0] = "MSS_DEBUG";
	envvalues[0] = "trace";
	dropmem("trace");
	AIL_startup();
	allocinit();
	rnddigdriver();
	fixddt(&testddt);
	rndio(&io);
	io.IO = 0x220;
	ourdig = AIL_install_DIG_driver_image(&digdrv, sizeof digdrv, &io);
	c = ourdig == NULL;
	if (ourdig != NULL) {
		AIL_digital_configuration(ourdig, &f, &n, cstr);
		snprintf(line, sizeof line, "%15sResult = %d, %X, %s\r\n", "", (int)f, (unsigned)n, cstr);
		c |= (memcount("trace", line) != 1) << 1;
		AIL_digital_configuration(ourdig, NULL, NULL, NULL);
		c |= (memcount("trace", "               Result = 0, 0, \r\n") != 1) << 2;
		c |= (memcount("trace", "AIL_digital_configuration(0x") != 2) << 3;
		c |= (memcount("trace", ",0x0,0x0,0x0)\r\n") != 1) << 4;
	}
	f = 0;
	if (!same(&f, &c, 4))
		fail("mssdigital: the configuration's trace of its results gives %d", c);
	AIL_shutdown();
	ourdig = NULL;
	envclear();
	dropmem("trace");
	apijunk();
	AIL_startup();
	allocinit();
	rnddigdriver();
	fixddt(&testddt);
	rndio(&io);
	io.IO = 0x220;
	vdm = AIL_set_preference(AIL_ALLOW_VDM_EXECUTION, 0);
	reserve = AIL_set_preference(DIG_DMA_RESERVE, 0x10000);
	ourdig = AIL_install_DIG_driver_image(&digdrv, sizeof digdrv, &io);
	c = ourdig == NULL;
	f = 0;
	if (!same(&f, &c, 4))
		fail("mssdigital: ours alone, a DMA reserve of 64K gives no driver: %.60s", AIL_error);
	AIL_set_preference(DIG_DMA_RESERVE, reserve);
	AIL_shutdown();
	ourdig = NULL;
	apijunk();
	AIL_startup();
	allocinit();
	rnddigdriver();
	fixddt(&testddt);
	rndio(&io);
	io.IO = 0x220;
	AIL_set_preference(AIL_ALLOW_VDM_EXECUTION, 1);
	pagesize[1] = 0x2000;
	ourdig = AIL_install_DIG_driver_image(&digdrv, sizeof digdrv, &io);
	pagesize[1] = 0;
	c = ourdig == NULL || ((uintptr_t)ourdig->DMA_buf & 0xfff) != 0 || ourdig->DMA[0] != ourdig->DMA_buf;
	f = 0;
	if (!same(&f, &c, 4))
		fail("mssdigital: ours alone, half buffers on a page's start under VDM move: %.60s", AIL_error);
	AIL_set_preference(AIL_ALLOW_VDM_EXECUTION, vdm);
	AIL_shutdown();
	ourdig = NULL;
	allocinit();
}

/*
 * The digital driver of mssimpl.asm and its samples, both sides: the
 * driver installed from a test driver's image at random preferences
 * and formats, after installs that fail, or find the device through the
 * environment or the driver's configurations, and installs at the edges
 * of the configuration, its samples taken and released, set up,
 * started, stopped, ended, looped, double-buffered and moved, their
 * callbacks called and changed, their values set, of the system's those
 * but the two a VOC file keeps its blocks in, its callback 0, their
 * volume and pan and the master volume past their bounds, their state
 * read, NULL samples too, VOC files of each form of their first block
 * of sound, the half buffers served as the driver plays them, by the
 * service and by IRQ 0, a sample played through its loops, the driver's
 * configuration and least buffers asked, the driver uninstalled.
 */
static void
mssdigitaltest(void)
{
	Timers t;
	IO_PARMS io;
	int32_t args[1];
	uint32_t a, c, x, y;
	S32 format;
	U32 flags, off, len, fileat;
	HSAMPLE S;
	AILSAMPLECB cb;
	int k, op, i, j, n, traced;

	pcinit();
	dosreal = 1;
	countsreset();
	allocinit();
	setsym("Ld10f2", datasel());
	setsym("Ld10d6", addr(oldirq0));
	if (adata == NULL) {
		adata = lowalloc(Ndata + Ntail);
		cdata = lowalloc(Ndata + Ntail);
		memset(adata + Ndata, 0, Ntail);
		memset(cdata + Ndata, 0, Ntail);
	}
	imagedig = 0;
	ourdig = NULL;
	fileat = Ndata/2;
	traced = 0;
	for (k = 0; k < 4000; k++) {
		if (k % 200 == 0) {
			if (k != 0) {
				if (traced && ourdig != NULL && !digtraced())
					return;
				imageon();
				abicall(sym("_AIL_shutdown"), 0, args);
				imageoff();
				AIL_shutdown();
				imagedig = 0;
				ourdig = NULL;
				if (!samedig("mssdigital: AIL_shutdown"))
					return;
			}
			apijunk();
			rndtimers(&t);
			slowtimers(&t);
			t.depth = 0;
			t.locks = 0;
			t.ticks %= 1000;
			settimers(&t);
			lowinit();
			closeall();
			dropmem("trace");
			dropmem("trace0");
			traced = k % 600 == 200;
			envclear();
			envnames[0] = "MSS_DEBUG";
			envvalues[0] = traced ? "trace" : NULL;
			digenv();
			i = 1 + rnd() % 0xffff;
			setpits(i, 4 + rnd() % 16);
			imageon();
			abicall(sym("_AIL_startup"), 0, args);
			imageoff();
			setsym("Ld10da", codesel());
			renamemem("trace", "trace0");
			AIL_startup();
			allocinit();
			ncalls[0] = ncalls[1] = 0;
			ncb[0] = ncb[1] = 0;
			digprefs();
			rndbytes(cdata, Ndata);
			clamp(cdata, Ndata);
			memcpy(adata, cdata, Ndata);
			fileat = Ndata/2;
			rndio(&io);
			if (!traced) {
				for (j = 2 + rnd() % 6; j > 0; j--)
					if (!digfail())
						return;
				if (!digconfigs(40))
					return;
			}
			aliason();
			renumber();
			if (k % 600 == 400) {
				if (!diginstallini() || !samedig("mssdigital: AIL_install_DIG_INI"))
					return;
			} else if (!diginstall(&io) || !samedig("mssdigital: AIL_install_DIG_driver_image"))
				return;
			if (traced && ourdig != NULL) {
				alias(imagedig, (uintptr_t)ourdig);
				aliasarray(imagesamples, Imagesample, (uintptr_t)ourdig->samples, sizeof(SAMPLE), ourdig->n_samples);
				aliasrange(ptr32(adata), (uintptr_t)cdata, Ndata);
				alias(addr(stubsob), (uintptr_t)oursob);
				alias(addr(stubeob), (uintptr_t)oureob);
				alias(addr(stubeos), (uintptr_t)oureos);
				alias(sym("L11fc44"), (uintptr_t)&servecall);
				for (j = 0; j < 4; j++)
					alias(ptr32(&ivals[j]), (uintptr_t)&cvals[j]);
				alias(ptr32(istr), (uintptr_t)cstr);
				tracereset();
			}
			if (!traced && ourdig != NULL) {
				if (!vocforms(fileat))
					return;
				fileat += 64;
			}
		}
		if (ourdig == NULL) {
			k += 199 - k % 200;
			continue;
		}
		n = ourdig->n_samples < Nsamples ? ourdig->n_samples : Nsamples;
		i = rnd() % n;
		op = rnd() % 31;
		a = c = 0;
		switch (op) {
		case 0:
			x = icall("_AIL_allocate_sample_handle", 1, imagedig, 0, 0, 0);
			a = x == 0 ? 0xffffffff : (x - imagesamples) / Imagesample;
			S = AIL_allocate_sample_handle(ourdig);
			c = S == NULL ? 0xffffffff : (U32)(S - ourdig->samples);
			break;
		case 1:
			icall("_AIL_release_sample_handle", 1, isample(i), 0, 0, 0);
			AIL_release_sample_handle(csample(i));
			break;
		case 2:
			icall("_AIL_init_sample", 1, isample(i), 0, 0, 0);
			AIL_init_sample(csample(i));
			break;
		case 3:
			rndformat(&format, &flags);
			icall("_AIL_set_sample_type", 3, isample(i), format, flags, 0);
			AIL_set_sample_type(csample(i), format, flags);
			break;
		case 4:
			off = rnd() % (Ndata/2);
			len = rnd() % (Ndata/2 - off);
			if (rnd() % 8 == 0)
				len = 0;
			icall("_AIL_set_sample_address", 3, isample(i), ptr32(adata + off), len, 0);
			AIL_set_sample_address(csample(i), cdata + off, len);
			break;
		case 5:
			x = rnd() % 4 == 0 ? rnd() % 100000 : 4000 + rnd() % 44000;
			icall("_AIL_set_sample_playback_rate", 2, isample(i), x, 0, 0);
			AIL_set_sample_playback_rate(csample(i), x);
			break;
		case 6:
			x = rndlevel();
			icall("_AIL_set_sample_volume", 2, isample(i), x, 0, 0);
			AIL_set_sample_volume(csample(i), x);
			break;
		case 7:
			x = rndlevel();
			icall("_AIL_set_sample_pan", 2, isample(i), x, 0, 0);
			AIL_set_sample_pan(csample(i), x);
			break;
		case 8:
			x = rnd() % 4;
			icall("_AIL_set_sample_loop_count", 2, isample(i), x, 0, 0);
			AIL_set_sample_loop_count(csample(i), x);
			a = icall("_AIL_sample_loop_count", 1, isample(i), 0, 0, 0);
			c = AIL_sample_loop_count(csample(i));
			break;
		case 9:
			x = rnd() % 8 == 0 ? 0 : rnd() % 4096;
			y = rnd() % 2 ? 0xffffffff : rnd() % 8 == 0 ? x : x + rnd() % 8192;
			icall("_AIL_set_sample_loop_block", 3, isample(i), x, y, 0);
			AIL_set_sample_loop_block(csample(i), x, y);
			break;
		case 10:
			if ((csample(i)->format & DIG_F_ADPCM_MASK) && csample(i)->adpcm.blocksize == 0)
				break;
			x = rnd() % 8192;
			if (rnd() % 4 == 0 && csample(i)->len[csample(i)->current_buffer & 1] != 0)
				x = csample(i)->len[csample(i)->current_buffer & 1] + rnd() % 3 - 1;
			icall("_AIL_set_sample_position", 2, isample(i), x, 0, 0);
			AIL_set_sample_position(csample(i), x);
			a = icall("_AIL_sample_position", 1, isample(i), 0, 0, 0);
			c = AIL_sample_position(csample(i));
			break;
		case 11:
			icall("_AIL_start_sample", 1, isample(i), 0, 0, 0);
			AIL_start_sample(csample(i));
			break;
		case 12:
			icall("_AIL_stop_sample", 1, isample(i), 0, 0, 0);
			AIL_stop_sample(csample(i));
			break;
		case 13:
			icall("_AIL_resume_sample", 1, isample(i), 0, 0, 0);
			AIL_resume_sample(csample(i));
			break;
		case 14:
			icall("_AIL_end_sample", 1, isample(i), 0, 0, 0);
			AIL_end_sample(csample(i));
			break;
		case 15:
			a = icall("_AIL_sample_buffer_ready", 1, isample(i), 0, 0, 0);
			c = AIL_sample_buffer_ready(csample(i));
			if ((S32)c >= 0) {
				off = rnd() % (Ndata/2);
				len = rnd() % 4 == 0 ? 0 : rnd() % (Ndata/2 - off);
				y = rnd() % 8 == 0 ? c ^ 1 : c;
				icall("_AIL_load_sample_buffer", 4, isample(i), y, ptr32(adata + off), len);
				AIL_load_sample_buffer(csample(i), y, cdata + off, len);
			}
			break;
		case 16:
			x = rnd() % 4;
			y = x == 0 ? 0 : x == 1 ? addr(stubsob) : x == 2 ? addr(stubeob) : addr(stubeos);
			cb = x == 0 ? NULL : x == 1 ? oursob : x == 2 ? oureob : oureos;
			switch (rnd() % 3) {
			case 0:
				a = icall("_AIL_register_SOB_callback", 2, isample(i), y, 0, 0);
				c = cbnum((uintptr_t)AIL_register_SOB_callback(csample(i), cb), 1);
				break;
			case 1:
				a = icall("_AIL_register_EOB_callback", 2, isample(i), y, 0, 0);
				c = cbnum((uintptr_t)AIL_register_EOB_callback(csample(i), cb), 1);
				break;
			default:
				a = icall("_AIL_register_EOS_callback", 2, isample(i), y, 0, 0);
				c = cbnum((uintptr_t)AIL_register_EOS_callback(csample(i), cb), 1);
				break;
			}
			a = cbnum(a, 0);
			break;
		case 17:
			x = rnd() % 14;
			if (x >= 9)
				x += 2;
			y = x == 8 ? 0 : rnd() % 4 == 0 ? rnd() % 4 - 1 : rnd();
			icall("_AIL_set_sample_user_data", 3, isample(i), x, y, 0);
			AIL_set_sample_user_data(csample(i), x, y);
			a = icall("_AIL_sample_user_data", 2, isample(i), x, 0, 0);
			c = AIL_sample_user_data(csample(i), x);
			break;
		case 18:
			x = rnd() % 4 == 0 ? rnd() % 4096 : 256u << rnd() % 4;
			if (x == 0)
				x = 256;
			icall("_AIL_set_sample_adpcm_block_size", 2, isample(i), x, 0, 0);
			AIL_set_sample_adpcm_block_size(csample(i), x);
			break;
		case 19:
			x = rndlevel();
			icall("_AIL_set_digital_master_volume", 2, imagedig, x, 0, 0);
			AIL_set_digital_master_volume(ourdig, x);
			a = icall("_AIL_digital_master_volume", 1, imagedig, 0, 0, 0);
			c = AIL_digital_master_volume(ourdig);
			break;
		case 20:
			pastsamples(SMP_PLAYING);
			a = icall("_AIL_active_sample_count", 1, imagedig, 0, 0, 0);
			c = AIL_active_sample_count(ourdig);
			pastsamples(Junk*0x01010101u);
			break;
		case 21:
			if (fileat + 2048 > Ndata)
				break;
			off = fileat;
			rndformat(&format, &flags);
			icall("_AIL_set_sample_type", 3, isample(i), format, flags, 0);
			AIL_set_sample_type(csample(i), format, flags);
			x = rnd() % 2 ? rnd() % 4 - 1 : 0xffffffff;
			switch (rnd() % 3) {
			case 0:
				len = rndwav(cdata + off, 2048);
				break;
			case 1:
				len = rndvoc(cdata + off, 2048);
				if (rnd() % 4 == 0) {
					y = rnd() % 2 ? 0xffffffff : 1;
					icall("_AIL_set_sample_user_data", 3, isample(i), 14, y, 0);
					AIL_set_sample_user_data(csample(i), 14, y);
				}
				break;
			default:
				len = 64;
				rndbytes(cdata + off, len);
				clamp(cdata + off, len);
				break;
			}
			fileat += (len + 15) & ~15u;
			memcpy(adata + off, cdata + off, len);
			if (rnd() % 16 == 0) {
				a = icall("_AIL_set_sample_file", 3, isample(i), 0, x, 0);
				c = AIL_set_sample_file(csample(i), NULL, x);
				break;
			}
			a = icall("_AIL_set_sample_file", 3, isample(i), ptr32(adata + off), x, 0);
			c = AIL_set_sample_file(csample(i), cdata + off, x);
			break;
		case 22:
			x = rnd() % 16;
			y = rnd() % 4 == 0 ? rnd() : rnd() % 4;
			a = nullimage(x, y);
			c = nullours(x, y);
			break;
		case 23:
			a = icall("_AIL_sample_pan", 1, isample(i), 0, 0, 0);
			c = AIL_sample_pan(csample(i));
			a = a*31 + icall("_AIL_sample_volume", 1, isample(i), 0, 0, 0);
			c = c*31 + AIL_sample_volume(csample(i));
			a = a*31 + icall("_AIL_sample_playback_rate", 1, isample(i), 0, 0, 0);
			c = c*31 + AIL_sample_playback_rate(csample(i));
			a = a*31 + icall("_AIL_sample_status", 1, isample(i), 0, 0, 0);
			c = c*31 + AIL_sample_status(csample(i));
			x = rnd() % 16;
			memset(ivals, 0x5a, sizeof ivals);
			memset(cvals, 0x5a, sizeof cvals);
			a = a*31 + icall5("_AIL_sample_buffer_info", 5, isample(i), x & 1 ? ptr32(&ivals[0]) : 0,
				x & 2 ? ptr32(&ivals[1]) : 0, x & 4 ? ptr32(&ivals[2]) : 0, x & 8 ? ptr32(&ivals[3]) : 0);
			c = c*31 + AIL_sample_buffer_info(csample(i), x & 1 ? &cvals[0] : NULL,
				x & 2 ? &cvals[1] : NULL, x & 4 ? &cvals[2] : NULL, x & 8 ? &cvals[3] : NULL);
			a = a*31 + sum((uint8_t*)ivals, sizeof ivals);
			c = c*31 + sum((uint8_t*)cvals, sizeof cvals);
			break;
		case 24:
			if (traced)
				break;
			x = rnd() % 8;
			memset(ivals, 0x5a, sizeof ivals);
			memset(cvals, 0x5a, sizeof cvals);
			memset(istr, 0x5a, sizeof istr);
			memset(cstr, 0x5a, sizeof cstr);
			icall("_AIL_digital_configuration", 4, imagedig, x & 1 ? ptr32(&ivals[0]) : 0,
				x & 2 ? ptr32(&ivals[1]) : 0, x & 4 ? ptr32(istr) : 0);
			AIL_digital_configuration(ourdig, x & 1 ? (S32*)&cvals[0] : NULL,
				x & 2 ? (S32*)&cvals[1] : NULL, x & 4 ? cstr : NULL);
			a = sum((uint8_t*)ivals, sizeof ivals)*31 + sum((uint8_t*)istr, sizeof istr);
			c = sum((uint8_t*)cvals, sizeof cvals)*31 + sum((uint8_t*)cstr, sizeof cstr);
			break;
		case 25:
			if (!leastbuffers(&a, &c))
				return;
			break;
		case 26:
			if ((csample(i)->format & DIG_F_ADPCM_MASK) == 0)
				break;
			y = csample(i)->adpcm.blocksize;
			x = rnd() % 4 == 0 ? 0x80000000u + rnd() % 4 : 0x80000000u | rnd();
			icall("_AIL_set_sample_adpcm_block_size", 2, isample(i), x, 0, 0);
			AIL_set_sample_adpcm_block_size(csample(i), x);
			x = rnd() % 4 == 0 ? 0xffffffffu - rnd() % 4 : rnd() % 8192;
			icall("_AIL_set_sample_position", 2, isample(i), x, 0, 0);
			AIL_set_sample_position(csample(i), x);
			a = icall("_AIL_sample_position", 1, isample(i), 0, 0, 0);
			c = AIL_sample_position(csample(i));
			icall("_AIL_set_sample_adpcm_block_size", 2, isample(i), y, 0, 0);
			AIL_set_sample_adpcm_block_size(csample(i), y);
			break;
		case 30:
			if (!loopplay(i))
				return;
			break;
		default:
			setactive(rnd() % 8 == 0 ? -1 : (S16)(rnd() % 2));
			ncb[0] = ncb[1] = 0;
			servesafe();
			if (op == 27) {
				imageon();
				callirq0(sym("L8c312"));
				imageoff();
				msstick();
			} else {
				imageon();
				callpascal1(sym("L8e9c0"), imagedig);
				imageoff();
				digserve(ourdig);
			}
			break;
		}
		if (!same(&a, &c, 4)) {
			fail("mssdigital: operation %d on sample %d gives %#x, want %#x", op, i, c, a);
			return;
		}
		if (!samedig("mssdigital") || !sametimers("mssdigital") || (traced && !sameapi("mssdigital", "trace0", "trace"))) {
			fail("mssdigital: after operation %d on sample %d", op, i);
			return;
		}
	}
	imageon();
	abicall(sym("_AIL_shutdown"), 0, args);
	imageoff();
	AIL_shutdown();
	imagedig = 0;
	ourdig = NULL;
	envclear();
	closeall();
	dropmem("trace");
	dropmem("trace0");
	dropmem("DIG.INI");
	dropmem("DRV\\TEST.DIG");
	dropmem("TEST.DIG");
	allocinit();
	digfixed();
}

/*
 * The game's samples and voices: each entry of SAMPLES.HQR and of the
 * English voices that the HQR holds whole (method 0), WAV files of PCM
 * and IMA ADPCM, set on a sample of both sides with AIL_set_sample_file
 * and played through the half buffers at random volumes, pans and
 * rates to their end.
 */
static void
mssgamesamplestest(void)
{
	static char *dirs[] = { ".", "VOX", "VOX" };
	static char *files[] = { "SAMPLES.HQR", "EN_000.VOX", "EN_001.VOX" };
	Timers t;
	IO_PARMS io;
	int32_t args[1];
	uint8_t *d;
	U32 n, first, k, o, size, m, a, c, x;
	int f, rounds, played;

	pcinit();
	dosreal = 1;
	countsreset();
	allocinit();
	setsym("Ld10f2", datasel());
	setsym("Ld10d6", addr(oldirq0));
	if (adata == NULL) {
		adata = lowalloc(Ndata + Ntail);
		cdata = lowalloc(Ndata + Ntail);
		memset(adata + Ndata, 0, Ntail);
		memset(cdata + Ndata, 0, Ntail);
	}
	played = 0;
	for (f = 0; f < (int)nelem(files); f++) {
		d = readgame(dirs[f], files[f], &n);
		if (d == NULL)
			return;
		apijunk();
		rndtimers(&t);
		slowtimers(&t);
		t.depth = 0;
		t.locks = 0;
		t.ticks %= 1000;
		settimers(&t);
		lowinit();
		envclear();
		setpits(0x8000, 8);
		imageon();
		abicall(sym("_AIL_startup"), 0, args);
		imageoff();
		setsym("Ld10da", codesel());
		AIL_startup();
		allocinit();
		ncalls[0] = ncalls[1] = 0;
		ncb[0] = ncb[1] = 0;
		digprefs();
		rndio(&io);
		io.IO = 0x220;
		renumber();
		if (!diginstall(&io) || ourdig == NULL || !samedig("mssgamesamples: AIL_install_DIG_driver_image"))
			return;
		memcpy(&first, d, 4);
		for (k = 0; k < first/4 - 1; k++) {
			memcpy(&o, d + 4*k, 4);
			if (o == 0 || o + 10 > n)
				continue;
			memcpy(&size, d + o, 4);
			m = d[o + 8] | d[o + 9]<<8;
			if (m != 0 || size > Ndata || o + 10 + size > n)
				continue;
			memcpy(adata, d + o + 10, size);
			memcpy(cdata, d + o + 10, size);
			x = rnd() % ourdig->n_samples;
			icall("_AIL_init_sample", 1, isample(x), 0, 0, 0);
			AIL_init_sample(csample(x));
			a = icall("_AIL_set_sample_file", 3, isample(x), ptr32(adata), 0xffffffff, 0);
			c = AIL_set_sample_file(csample(x), cdata, -1);
			if (!same(&a, &c, 4)) {
				fail("mssgamesamples: %s entry %u: AIL_set_sample_file gives %u, want %u", files[f], k, c, a);
				return;
			}
			a = rnd() % 128;
			icall("_AIL_set_sample_volume", 2, isample(x), a, 0, 0);
			AIL_set_sample_volume(csample(x), a);
			a = rnd() % 128;
			icall("_AIL_set_sample_pan", 2, isample(x), a, 0, 0);
			AIL_set_sample_pan(csample(x), a);
			if (rnd() % 2) {
				a = csample(x)->playback_rate * (64 + rnd() % 128) / 128;
				icall("_AIL_set_sample_playback_rate", 2, isample(x), a, 0, 0);
				AIL_set_sample_playback_rate(csample(x), a);
			}
			icall("_AIL_start_sample", 1, isample(x), 0, 0, 0);
			AIL_start_sample(csample(x));
			for (rounds = 0; rounds < 4096 && csample(x)->status == SMP_PLAYING; rounds++) {
				setactive(rounds & 1);
				servesafe();
				imageon();
				callpascal1(sym("L8e9c0"), imagedig);
				imageoff();
				digserve(ourdig);
				if (!samedig("mssgamesamples")) {
					fail("mssgamesamples: %s entry %u, half %d", files[f], k, rounds);
					return;
				}
			}
			played++;
		}
		free(d);
		imageon();
		abicall(sym("_AIL_shutdown"), 0, args);
		imageoff();
		AIL_shutdown();
		imagedig = 0;
		ourdig = NULL;
	}
	a = played > 300;
	c = 1;
	if (!same(&c, &a, 4))
		fail("mssgamesamples: %d samples played", played);
	allocinit();
}

enum
{
	Wavgood,	/* a stream file of a random format */
	Wavbad,	/* one the streams refuse or play badly */
	Wavmono8,	/* one in 8 bits mono, whose frames are its bytes */
	Wavshort,	/* one of a random format, its data cut short */
	Wavadpcm,	/* one in IMA ADPCM mono of blocks of 300 bytes */
};

/*
 * A random WAV file in memory for a stream, named name: its format
 * chunk and its data of n bytes after chunks of others, mono or stereo,
 * in 8 or 16 bits or IMA ADPCM of 512 bytes a channel's block, or 256 to
 * 1279 at times, in 8 bits mono for Wavmono8. For Wavbad, a file the streams refuse or play
 * badly: of another kind, of another format, its chunks' names in
 * capitals, of 12 bits, without its data, its data cut short, its frames
 * of 3 bytes, or empty. For Wavshort, its data cut short alone, said
 * 24K to 32K longer than they are. For
 * Wavadpcm, IMA ADPCM mono of blocks of 300 bytes.
 */
static void
rndstreamwav(char *name, U32 n, int how)
{
	Memfile *m;
	uint8_t h[64];
	U32 at, chans, bits, rate, k, kind;
	uint8_t *d;

	m = makemem(name);
	if (m == NULL)
		return;
	kind = how == Wavbad ? 1 + rnd() % 8 : how == Wavshort ? 6 : 0;
	chans = 1 + rnd() % 2;
	bits = rnd() % 3 == 0 ? 4 : rnd() % 2 ? 8 : 16;
	if (kind == 7)
		bits = 8 + rnd() % 2 * 8;
	if (how == Wavmono8) {
		chans = 1;
		bits = 8;
	}
	if (how == Wavadpcm) {
		chans = 1;
		bits = 4;
	}
	rate = 8000 + rnd() % 36000;
	memcpy(h, kind == 1 && rnd() % 2 ? "RIFX" : "RIFF", 4);
	memcpy(h + 8, kind == 1 && h[3] == 'F' ? "WAVX" : "WAVE", 4);
	at = 12;
	if (rnd() % 3 == 0) {
		memcpy(h + at, "LIST", 4);
		put32le(h + at + 4, 3);
		at += 12;
	}
	memcpy(h + at, kind == 3 ? "FMT " : "fmt ", 4);
	put32le(h + at + 4, 16);
	put16le(h + at + 8, kind == 2 ? 2 : bits == 4 ? 0x11 : 1);
	put16le(h + at + 10, chans);
	put32le(h + at + 12, rate);
	put32le(h + at + 16, rate*chans*bits/8);
	if (how == Wavadpcm)
		put16le(h + at + 20, 300);
	else if (bits == 4)
		put16le(h + at + 20, (rnd() % 4 == 0 ? 256 + rnd() % 1024 : 512)*chans);
	else
		put16le(h + at + 20, kind == 7 ? 3 : chans*bits/8);
	put16le(h + at + 22, kind == 4 ? 12 : bits);
	at += 24;
	if (kind == 5)
		n = 0;
	else {
		memcpy(h + at, kind == 3 ? "DATA" : "data", 4);
		put32le(h + at + 4, kind == 6 ? n + (how == Wavshort ? 0x6000 : 1) + rnd() % 0x2000 : n);
		at += 8;
	}
	put32le(h + 4, at - 8 + n);
	if (kind == 8)
		at = n = 0;
	d = malloc(at + n + 1);
	if (d == NULL) {
		fail("mss: out of memory");
		return;
	}
	memcpy(d, h, at);
	for (k = 0; k < n; k++)
		d[at + k] = rnd() % 89;
	free(m->data);
	m->data = d;
	m->size = at + n;
	m->cap = at + n;
}

typedef struct Streamstate Streamstate;

/* a stream as both sides hold it, its addresses as numbers and its buffers as their sums */
struct Streamstate
{
	U32	present;
	S32	samp;	/* the sample's number */
	S32	fileh;
	U32	bufs[3];
	S32	bufsize;
	S32	readsize;
	U32	buf1;
	S32	size1;
	U32	buf2;
	S32	size2;
	U32	buf3;
	S32	size3;
	U32	datarate;
	S32	filerate;
	S32	filetype;
	U32	fileflags;
	S32	totallen;
	U32	blocksize;
	S32	padding;
	S32	padded;
	S32	bufstart;
	S32	loadedsome;
	U32	startpos;
	S32	totalread;
	U32	loopsleft;
	U32	error;
	S32	preload;
	S32	closed;
	S32	noback;
	S32	alldone;
	S32	primeamount;
	S32	readatleast;
	S32	playcontrol;
	U32	callback;
	S32	user_data[8];
	S32	next;	/* the next stream's number in the test's */
	U32	filepos;	/* its file's place */
};

enum
{
	Nstreams = 4,
};

static uint32_t	imagestreams[Nstreams];
static HSTREAM	ourstreams[Nstreams];
static int	streambad[Nstreams];	/* 1 where the stream reads s3.wav, which stays as it is while it is open */

/* the test's number of a stream at a, or -1 */
static S32
streamnum(uint32_t a, int side)
{
	int i;

	if (a == 0)
		return -1;
	for (i = 0; i < Nstreams; i++)
		if (side == 0 ? imagestreams[i] == a : (U32)(uintptr_t)ourstreams[i] == a)
			return i;
	return -2;
}

void	imagestreamcb(uint32_t s);

/* the streams' callbacks at their end, each side's, logged among the samples' */
void
imagestreamcb(uint32_t s)
{
	if (ncb[0] < (int)Ncallbacks)
		cblog[0][ncb[0]++] = 3u<<16 | (U16)streamnum(s, 0);
}

static void AILCALLBACK
ourstreamend(HSTREAM s)
{
	if (ncb[1] < (int)Ncallbacks)
		cblog[1][ncb[1]++] = 3u<<16 | (U16)streamnum((U32)(uintptr_t)s, 1);
}

#ifndef REPLAY
void	stubstreamend(void);

__asm__(
	".text\n"
	"stubstreamend:\n"
	"	pushl %ecx\n"
	"	pushl %edx\n"
	"	pushl 12(%esp)\n"
	"	call imagestreamcb\n"
	"	addl $4, %esp\n"
	"	popl %edx\n"
	"	popl %ecx\n"
	"	ret $4\n"
);
#else
#define stubstreamend	stubnone
#endif

/* the place of the file of the handle h on side k */
static U32
fileplace(S32 h, int k)
{
	Handle *p;
	int keep;

	keep = fileside;
	fileside = k;
	p = handle(h);
	fileside = keep;
	if (p == NULL)
		return 0xffffffff;
	return p->pos;
}

static void
getstreams(Streamstate *a, Streamstate *c)
{
	uint8_t *s;
	U32 v[0xbc/4];
	HSTREAM t;
	int i, k;

	memset(a, 0, Nstreams*sizeof *a);
	memset(c, 0, Nstreams*sizeof *c);
	for (i = 0; i < Nstreams; i++) {
		if (imagestreams[i] != 0) {
			s = (uint8_t*)(uintptr_t)imagestreams[i];
			memcpy(v, s, sizeof v);
			a[i].present = 1;
			a[i].samp = v[0] == 0 ? -1 : (S32)((v[0] - imagesamples) / Imagesample);
			a[i].fileh = v[1];
			for (k = 0; k < 3; k++)
				a[i].bufs[k] = v[2+k] == 0 ? 0 : sum((uint8_t*)(uintptr_t)v[2+k], v[8] > 0 ? v[8] : 0);
			memcpy(&a[i].bufsize, s + 0x20, 0x94 - 0x20);
			a[i].callback = v[0x94/4] == 0 ? 0 : v[0x94/4] == addr(stubstreamend) ? 1 : 2;
			memcpy(a[i].user_data, s + 0x98, 32);
			a[i].next = streamnum(v[0xb8/4], 0);
			a[i].filepos = fileplace(a[i].fileh, 0);
		}
		t = ourstreams[i];
		if (t != NULL) {
			c[i].present = 1;
			c[i].samp = t->samp == NULL ? -1 : (S32)(t->samp - ourdig->samples);
			c[i].fileh = t->fileh;
			for (k = 0; k < 3; k++)
				c[i].bufs[k] = t->bufs[k] == NULL ? 0 : sum(t->bufs[k], t->bufsize > 0 ? t->bufsize : 0);
			memcpy(&c[i].bufsize, &t->bufsize, 0x94 - 0x20);
			c[i].callback = t->callback == NULL ? 0 : t->callback == ourstreamend ? 1 : 2;
			memcpy(c[i].user_data, t->user_data, 32);
			c[i].next = streamnum((U32)(uintptr_t)t->next, 1);
			c[i].filepos = fileplace(t->fileh, 1);
		}
	}
}

/* whether both sides' streams agree, a failure reported after what */
static int
samestreams(char *what)
{
	Streamstate a[Nstreams], c[Nstreams];
	U32 *x, *y;
	int i;

	getstreams(a, c);
	if (same(a, c, sizeof c))
		return samedig(what);
	x = (U32*)a;
	y = (U32*)c;
	for (i = 0; i < (int)(sizeof c / 4); i++)
		if (x[i] != y[i]) {
			fail("%s: the streams' long %d is %#x, want %#x", what, i, y[i], x[i]);
			break;
		}
	return 0;
}

/* the stream at v of side k by its number from 1, 0 for NULL, -1 for another */
static uint32_t
streamof(int k, uint32_t v)
{
	int j;

	if (v == 0)
		return 0;
	for (j = 0; j < Nstreams; j++)
		if (k == 0 ? imagestreams[j] == v : ourstreams[j] != NULL && (U32)(uintptr_t)ourstreams[j] == v)
			return j + 1;
	return 0xffffffff;
}

/* the test's streams closed on both sides */
static void
closestreams(void)
{
	int i;

	for (i = 0; i < Nstreams; i++) {
		if (imagestreams[i] != 0)
			icall("_AIL_close_stream", 1, imagestreams[i], 0, 0, 0);
		if (ourstreams[i] != NULL)
			AIL_close_stream(ourstreams[i]);
		imagestreams[i] = 0;
		ourstreams[i] = NULL;
		streambad[i] = 0;
	}
}

/*
 * An IMA ADPCM WAV file in memory for a stream, named name, of n bytes
 * of data and blocks of 0 bytes.
 */
static void
zeroblockwav(char *name, U32 n)
{
	Memfile *m;
	uint8_t *d;

	m = makemem(name);
	if (m == NULL)
		return;
	d = calloc(1, 44 + n);
	if (d == NULL) {
		fail("mss: out of memory");
		return;
	}
	memcpy(d, "RIFF", 4);
	put32le(d + 4, 36 + n);
	memcpy(d + 8, "WAVEfmt ", 8);
	put32le(d + 16, 16);
	put16le(d + 20, 0x11);
	put16le(d + 22, 1);
	put32le(d + 24, 22050);
	put32le(d + 28, 11025);
	put16le(d + 32, 0);
	put16le(d + 34, 4);
	memcpy(d + 36, "data", 4);
	put32le(d + 40, n);
	free(m->data);
	m->data = d;
	m->size = 44 + n;
	m->cap = 44 + n;
}

/*
 * Ours alone, where the C departs from the assembly: a stream's values
 * past its next stream's, the 10th first, which the C leaves and reads
 * as 0, a stream that finds the timers taken, which the C takes off the
 * list it heads, its memory given back and its error, as the assembly
 * sets it, "Out of memory.", and IMA ADPCM in blocks of 0 bytes, which
 * the C pads with 0 bytes and moves in to the byte.
 */
static void
streamfixed(void)
{
	static struct _STREAM was;
	IO_PARMS io;
	HSTREAM s;
	HTIMER t[16];
	U32 x;
	S32 c, f;
	int k, nt, n;

	apijunk();
	AIL_startup();
	allocinit();
	rnddigdriver();
	fixddt(&testddt);
	rndio(&io);
	io.IO = 0x220;
	ourdig = AIL_install_DIG_driver_image(&digdrv, sizeof digdrv, &io);
	s = NULL;
	for (k = 0; k < 64 && ourdig != NULL && s == NULL; k++) {
		rndstreamwav("s0.wav", 0x10000, Wavgood);
		s = AIL_open_stream(ourdig, "s0.wav", 0);
	}
	if (s == NULL) {
		fail("mssstreams: ours alone, the driver or its stream missing: %.60s", AIL_error);
		AIL_shutdown();
		ourdig = NULL;
		return;
	}
	for (k = 0; k < 64; k++) {
		x = k % 4 == 0 ? 9 + rnd() % 4 : 9 + rnd() % 0x7ffffff0;
		memcpy(&was, s, sizeof was);
		AIL_set_stream_user_data(s, x, (S32)rnd());
		c = AIL_stream_user_data(s, x);
		c |= memcmp(&was, s, sizeof was) != 0;
		f = 0;
		if (!same(&f, &c, 4)) {
			fail("mssstreams: the stream's value %u gives %d, or moves the others", x, c);
			break;
		}
	}
	AIL_close_stream(s);
	for (nt = 0; nt < 16 && (t[nt] = AIL_register_timer(NULL)) != -1; nt++)
		;
	n = live[1];
	s = AIL_open_stream(ourdig, "s0.wav", 0);
	c = s != NULL;
	c |= (strcmp(AIL_error, "Out of memory.") != 0) << 3;
	c |= (live[1] != n) << 4;
	if (nt > 0)
		AIL_release_timer_handle(t[--nt]);
	s = AIL_open_stream(ourdig, "s0.wav", 0);
	c |= (s == NULL) << 1;
	if (s != NULL) {
		c |= (AIL_stream_user_data(s, 8) != 0) << 2;
		AIL_close_stream(s);
	}
	while (nt > 0)
		AIL_release_timer_handle(t[--nt]);
	f = 0;
	if (!same(&f, &c, 4))
		fail("mssstreams: a stream out of timers, then one with a timer, give %d", c);
	zeroblockwav("s0.wav", 0x10000);
	s = AIL_open_stream(ourdig, "s0.wav", 0);
	c = s == NULL;
	for (k = 0; k < 16 && s != NULL; k++) {
		x = rnd() % 0x11000;
		AIL_set_stream_position(s, x);
		c |= (s->padding != 0) << 1;
		c |= (s->bufstart != (S32)(x < (U32)s->totallen ? x : (U32)s->totallen)) << 2;
	}
	if (s != NULL)
		AIL_close_stream(s);
	f = 0;
	if (!same(&f, &c, 4))
		fail("mssstreams: IMA ADPCM in blocks of 0 bytes gives %d", c);
	AIL_shutdown();
	ourdig = NULL;
	closeall();
	allocinit();
}

/*
 * Every call of the streams' API that takes a NULL stream, a NULL
 * driver or, where named is clear, a NULL file name, the image's, then
 * ours: the sum of their results and of the values they write at vals.
 */
static U32
nullstreamimage(U32 index, U32 value, S32 *vals, int named)
{
	U32 h;

	h = icall("_AIL_stream_user_data", 2, 0, index, 0, 0);
	h = h*31 + icall("_AIL_register_stream_callback", 2, 0, addr(stubstreamend), 0, 0);
	h = h*31 + icall("_AIL_stream_loop_count", 1, 0, 0, 0, 0);
	h = h*31 + icall("_AIL_stream_playback_rate", 1, 0, 0, 0, 0);
	h = h*31 + icall("_AIL_stream_pan", 1, 0, 0, 0, 0);
	h = h*31 + icall("_AIL_stream_volume", 1, 0, 0, 0, 0);
	h = h*31 + icall("_AIL_stream_position", 1, 0, 0, 0, 0);
	h = h*31 + icall("_AIL_stream_status", 1, 0, 0, 0, 0);
	h = h*31 + icall("_AIL_service_stream", 2, 0, value & 1, 0, 0);
	h = h*31 + icall("_AIL_open_stream", 3, 0, ptr32("s0.wav"), 0, 0);
	if (!named)
		h = h*31 + icall("_AIL_open_stream", 3, imagedig, 0, 0, 0);
	icall("_AIL_set_stream_user_data", 3, 0, index, value, 0);
	icall("_AIL_set_stream_loop_count", 2, 0, value, 0, 0);
	icall("_AIL_set_stream_playback_rate", 2, 0, value, 0, 0);
	icall("_AIL_set_stream_pan", 2, 0, value, 0, 0);
	icall("_AIL_set_stream_volume", 2, 0, value, 0, 0);
	icall("_AIL_pause_stream", 2, 0, value & 1, 0, 0);
	icall("_AIL_start_stream", 1, 0, 0, 0, 0);
	icall("_AIL_set_stream_position", 2, 0, value, 0, 0);
	icall("_AIL_close_stream", 1, 0, 0, 0, 0);
	memset(vals, 0x5a, 16);
	icall5("_AIL_stream_info", 5, 0, ptr32(&vals[0]), ptr32(&vals[1]), ptr32(&vals[2]), ptr32(&vals[3]));
	return h*31 + sum((uint8_t*)vals, 16);
}

static U32
nullstreamours(U32 index, U32 value, S32 *vals, int named)
{
	U32 h;

	h = AIL_stream_user_data(NULL, index);
	h = h*31 + (U32)(uintptr_t)AIL_register_stream_callback(NULL, ourstreamend);
	h = h*31 + AIL_stream_loop_count(NULL);
	h = h*31 + AIL_stream_playback_rate(NULL);
	h = h*31 + AIL_stream_pan(NULL);
	h = h*31 + AIL_stream_volume(NULL);
	h = h*31 + AIL_stream_position(NULL);
	h = h*31 + AIL_stream_status(NULL);
	h = h*31 + AIL_service_stream(NULL, value & 1);
	h = h*31 + (AIL_open_stream(NULL, "s0.wav", 0) != NULL);
	if (!named)
		h = h*31 + (AIL_open_stream(ourdig, NULL, 0) != NULL);
	AIL_set_stream_user_data(NULL, index, value);
	AIL_set_stream_loop_count(NULL, value);
	AIL_set_stream_playback_rate(NULL, value);
	AIL_set_stream_pan(NULL, value);
	AIL_set_stream_volume(NULL, value);
	AIL_pause_stream(NULL, value & 1);
	AIL_start_stream(NULL);
	AIL_set_stream_position(NULL, value);
	AIL_close_stream(NULL);
	memset(vals, 0x5a, 16);
	AIL_stream_info(NULL, &vals[0], &vals[1], &vals[2], &vals[3]);
	return h*31 + sum((uint8_t*)vals, 16);
}

/*
 * Stream i, where it is free, opened on both sides from s4.wav and
 * played through its loops for ever, of each kind in turn: 8 bits mono
 * of 0x5fff to 0x6001 bytes in buffers of 4K, which the first plays
 * from one buffer, a file of any format past them, one whose data are
 * cut short within its second or third buffer of 4K, which the first
 * service reads, or IMA ADPCM in buffers of 4K whose data end 4 bytes
 * before their last buffer's end, the 132 bytes of their last block's
 * padding past it, then 256 steps: its buffers served, filled up or
 * not, its position read, its sample served and IRQ 0, the driver
 * playing its halves in turn. The stream closes after, its file free
 * for the next.
 */
static int	streamturn;	/* the kind of the next stream to loop, begun again by each test */

static int
streamloop(int i)
{
	static const U32 mems[] = { 0x3000, 0x3000, 0 };
	U32 a, c, n, mem, x;
	int how, k;

	if (ourstreams[i] != NULL)
		return 1;
	switch (streamturn++ % 4) {
	case 0:
		how = Wavmono8;
		n = 0x5fff + rnd() % 3;
		break;
	case 1:
		how = Wavgood;
		n = 0x6000 + rnd() % 0x6000;
		break;
	case 2:
		how = Wavshort;
		n = (1 + rnd() % 2)*0x1000 + rnd() % 0x1000;
		break;
	default:
		how = Wavadpcm;
		n = 0x6ffc;
		break;
	}
	rndstreamwav("s4.wav", n, how);
	mem = how == Wavgood ? mems[rnd() % nelem(mems)] : 0x3000;
	imagestreams[i] = icall("_AIL_open_stream", 3, imagedig, ptr32("s4.wav"), mem, 0);
	ourstreams[i] = AIL_open_stream(ourdig, "s4.wav", mem);
	a = imagestreams[i] != 0;
	c = ourstreams[i] != NULL;
	if (!same(&a, &c, 4)) {
		fail("mssstreams: a stream to loop opens %u, want %u", c, a);
		return 0;
	}
	if (ourstreams[i] == NULL)
		return 1;
	icall("_AIL_set_stream_loop_count", 2, imagestreams[i], 0, 0, 0);
	AIL_set_stream_loop_count(ourstreams[i], 0);
	icall("_AIL_start_stream", 1, imagestreams[i], 0, 0, 0);
	AIL_start_stream(ourstreams[i]);
	for (k = 0; k < 256; k++) {
		a = c = 0;
		switch (k % 4) {
		case 0:
			x = k / 4 % 2;
			a = icall("_AIL_service_stream", 2, imagestreams[i], x, 0, 0);
			c = AIL_service_stream(ourstreams[i], x);
			break;
		case 1:
			a = icall("_AIL_stream_position", 1, imagestreams[i], 0, 0, 0);
			c = AIL_stream_position(ourstreams[i]);
			break;
		case 2:
			setactive(k / 4 % 2);
			servesafe();
			imageon();
			callpascal1(sym("L8e9c0"), imagedig);
			imageoff();
			digserve(ourdig);
			break;
		default:
			servesafe();
			imageon();
			callirq0(sym("L8c312"));
			imageoff();
			msstick();
			break;
		}
		if (!same(&a, &c, 4)) {
			fail("mssstreams: step %d of a stream played through its loops gives %#x, want %#x", k, c, a);
			return 0;
		}
		if (!samestreams("mssstreams: a stream played through its loops") || !sametimers("mssstreams: a stream played through its loops"))
			return 0;
	}
	icall("_AIL_close_stream", 1, imagestreams[i], 0, 0, 0);
	AIL_close_stream(ourstreams[i]);
	imagestreams[i] = 0;
	ourstreams[i] = NULL;
	return samestreams("mssstreams: a stream played through its loops closed");
}

/*
 * The streams of mssimpl.asm, both sides: WAV files of each format
 * streamed, some small enough to play from one buffer, and files of a
 * handle given, opened with the memory of their buffers given and by
 * default and at the edges of a page, started, paused, moved, to the
 * edges of IMA ADPCM's blocks too, served by the game's calls, by their
 * timer and as their sample asks, their volume, pan, rate, loops, values
 * and callbacks set, closed, traced at times. Files the streams refuse
 * or read short, files of a handle that is none, a stream out of memory
 * or of samples, and NULL streams, and streams played through their
 * loops, their positions read as they wrap. Every stream closes at
 * times, the last one releasing the streams' timer. The value past the
 * eighth is the next stream, which the test reads by its number and
 * empties at times.
 */
static void
mssstreamstest(void)
{
	static char *names[] = { "s0.wav", "s1.wav", "s2.wav", "s3.wav", "missing.wav" };
	static char *nonames[] = { "\\\\\\\\-1", "\\\\\\\\-5", "\\\\\\x.wav" };
	static const U32 mems[] = { 0, 0, 0, 1, 11, 12, 0x2fff, 0x3000, 0x3001, 0x3003, 0x3005, 0x6000, 0x9000, 0x18000 };
	static char handlename[2][32];
	static S32 ai[4], ci[4];
	static uint32_t isamp[Nsamples];
	static HSAMPLE csamp[Nsamples];
	Timers t;
	IO_PARMS io;
	int32_t args[1];
	uint32_t a, c, x, y;
	S32 h;
	char *name, *aname;
	int k, op, i, j, n, traced;

	pcinit();
	dosreal = 1;
	countsreset();
	allocinit();
	setsym("Ld10f2", datasel());
	setsym("Ld10d6", addr(oldirq0));
	memset(imagestreams, 0, sizeof imagestreams);
	memset(ourstreams, 0, sizeof ourstreams);
	memset(streambad, 0, sizeof streambad);
	imagedig = 0;
	ourdig = NULL;
	traced = 0;
	streamturn = 0;
	for (k = 0; k < 3000; k++) {
		if (k % 300 == 0) {
			if (k != 0) {
				closestreams();
				imageon();
				abicall(sym("_AIL_shutdown"), 0, args);
				imageoff();
				AIL_shutdown();
				imagedig = 0;
				ourdig = NULL;
				closeall();
				if (!samestreams("mssstreams: AIL_shutdown"))
					return;
			}
			apijunk();
			rndtimers(&t);
			slowtimers(&t);
			t.depth = 0;
			t.locks = 0;
			t.ticks %= 1000;
			settimers(&t);
			lowinit();
			envclear();
			dropmem("trace");
			dropmem("trace0");
			traced = k / 300 % 3 == 1;
			envnames[0] = "MSS_DEBUG";
			envvalues[0] = traced ? "trace" : NULL;
			i = 1 + rnd() % 0xffff;
			setpits(i, 4 + rnd() % 16);
			imageon();
			abicall(sym("_AIL_startup"), 0, args);
			imageoff();
			setsym("Ld10da", codesel());
			renamemem("trace", "trace0");
			AIL_startup();
			allocinit();
			ncalls[0] = ncalls[1] = 0;
			ncb[0] = ncb[1] = 0;
			digprefs();
			rndio(&io);
			io.IO = 0x220;
			aliason();
			renumber();
			if (!diginstall(&io) || !samedig("mssstreams: AIL_install_DIG_driver_image"))
				return;
			rndstreamwav("s0.wav", rnd() % 0x4000, Wavgood);
			rndstreamwav("s1.wav", 0x10000 + rnd() % 0x20000, Wavgood);
			if (rnd() % 2)
				rndstreamwav("s2.wav", 0x5fff + rnd() % 3, Wavmono8);
			else
				rndstreamwav("s2.wav", rnd() % 2 ? 0x6000 + rnd() % 9 - 4 : 0x6000 + rnd() % 0xa000, Wavgood);
			rndstreamwav("s3.wav", rnd() % 0x10000, Wavbad);
			dropmem("missing.wav");
			if (traced && ourdig != NULL) {
				alias(imagedig, (uintptr_t)ourdig);
				aliasarray(imagesamples, Imagesample, (uintptr_t)ourdig->samples, sizeof(SAMPLE), ourdig->n_samples);
				alias(addr(stubstreamend), (uintptr_t)ourstreamend);
				alias(sym("L11fc44"), (uintptr_t)&servecall);
				for (j = 0; j < 4; j++)
					alias(ptr32(&ai[j]), (uintptr_t)&ci[j]);
				tracereset();
			}
		}
		if (ourdig == NULL) {
			k += 299 - k % 300;
			continue;
		}
		i = rnd() % Nstreams;
		op = rnd() % 22;
		if (ourstreams[i] == NULL)
			op = rnd() % 8 == 0 ? 14 : 0;
		if (rnd() % 64 == 0)
			op = 22;
		else if (rnd() % 32 == 0)
			op = 23;
		a = c = 0;
		switch (op) {
		case 0:
			if (ourstreams[i] != NULL)
				break;
			name = names[rnd() % nelem(names)];
			aname = name;
			if (strcmp(name, "s3.wav") == 0 && !streambad[0] && !streambad[1] && !streambad[2] && !streambad[3])
				rndstreamwav(name, rnd() % 0x10000, Wavbad);
			streambad[i] = strcmp(name, "s3.wav") == 0;
			if (rnd() % 8 == 0) {
				fileside = 0;
				h = mssopen(name, 0);
				snprintf(handlename[0], sizeof handlename[0], "\\\\\\\\%d", (int)h);
				fileside = 1;
				h = mssopen(name, 0);
				snprintf(handlename[1], sizeof handlename[1], "\\\\\\\\%d", (int)h);
				aname = handlename[0];
				name = handlename[1];
			} else if (rnd() % 16 == 0)
				aname = name = nonames[rnd() % nelem(nonames)];
			x = rnd() % 4 == 0 ? 0x3000 + rnd() % 0x30000 : mems[rnd() % nelem(mems)];
			n = 0;
			if (rnd() % 16 == 0)
				for (; n < Nsamples; n++) {
					isamp[n] = icall("_AIL_allocate_sample_handle", 1, imagedig, 0, 0, 0);
					csamp[n] = AIL_allocate_sample_handle(ourdig);
					a = isamp[n] != 0;
					c = csamp[n] != NULL;
					if (!same(&a, &c, 4)) {
						fail("mssstreams: AIL_allocate_sample_handle gives %u, want %u", c, a);
						return;
					}
					if (csamp[n] == NULL)
						break;
				}
			setallocfault(rnd() % 4 == 0 ? 1 + rnd() % 5 : 0);
			imagestreams[i] = icall("_AIL_open_stream", 3, imagedig, ptr32(aname), x, 0);
			ourstreams[i] = AIL_open_stream(ourdig, name, x);
			setallocfault(0);
			while (n > 0) {
				n--;
				icall("_AIL_release_sample_handle", 1, isamp[n], 0, 0, 0);
				AIL_release_sample_handle(csamp[n]);
			}
			a = imagestreams[i] != 0;
			c = ourstreams[i] != NULL;
			break;
		case 1:
			icall("_AIL_close_stream", 1, imagestreams[i], 0, 0, 0);
			AIL_close_stream(ourstreams[i]);
			imagestreams[i] = 0;
			ourstreams[i] = NULL;
			streambad[i] = 0;
			break;
		case 2:
			icall("_AIL_start_stream", 1, imagestreams[i], 0, 0, 0);
			AIL_start_stream(ourstreams[i]);
			break;
		case 3:
			x = rnd() % 2;
			icall("_AIL_pause_stream", 2, imagestreams[i], x, 0, 0);
			AIL_pause_stream(ourstreams[i], x);
			break;
		case 4:
		case 5:
			x = rnd() % 2;
			a = icall("_AIL_service_stream", 2, imagestreams[i], x, 0, 0);
			c = AIL_service_stream(ourstreams[i], x);
			break;
		case 6:
			x = rnd() % (ourstreams[i]->totallen + 4096);
			y = ourstreams[i]->blocksize;
			if (rnd() % 4 == 0 && y != 0)
				x = x / y * y + (y >> 1) + rnd() % 2;
			icall("_AIL_set_stream_position", 2, imagestreams[i], x, 0, 0);
			AIL_set_stream_position(ourstreams[i], x);
			break;
		case 7:
			a = icall("_AIL_stream_position", 1, imagestreams[i], 0, 0, 0);
			c = AIL_stream_position(ourstreams[i]);
			break;
		case 8:
			a = icall("_AIL_stream_status", 1, imagestreams[i], 0, 0, 0);
			c = AIL_stream_status(ourstreams[i]);
			break;
		case 9:
			x = rndlevel();
			switch (rnd() % 3) {
			case 0:
				icall("_AIL_set_stream_volume", 2, imagestreams[i], x, 0, 0);
				AIL_set_stream_volume(ourstreams[i], x);
				a = icall("_AIL_stream_volume", 1, imagestreams[i], 0, 0, 0);
				c = AIL_stream_volume(ourstreams[i]);
				break;
			case 1:
				icall("_AIL_set_stream_pan", 2, imagestreams[i], x, 0, 0);
				AIL_set_stream_pan(ourstreams[i], x);
				a = icall("_AIL_stream_pan", 1, imagestreams[i], 0, 0, 0);
				c = AIL_stream_pan(ourstreams[i]);
				break;
			default:
				x = 8000 + rnd() % 36000;
				icall("_AIL_set_stream_playback_rate", 2, imagestreams[i], x, 0, 0);
				AIL_set_stream_playback_rate(ourstreams[i], x);
				a = icall("_AIL_stream_playback_rate", 1, imagestreams[i], 0, 0, 0);
				c = AIL_stream_playback_rate(ourstreams[i]);
				break;
			}
			break;
		case 10:
			x = rnd() % 4;
			icall("_AIL_set_stream_loop_count", 2, imagestreams[i], x, 0, 0);
			AIL_set_stream_loop_count(ourstreams[i], x);
			a = icall("_AIL_stream_loop_count", 1, imagestreams[i], 0, 0, 0);
			c = AIL_stream_loop_count(ourstreams[i]);
			break;
		case 11:
			x = rnd() % 9;
			y = rnd();
			if (x == 8 && rnd() % 4 == 0)
				y = 0;
			if (x < 8 || y == 0) {
				icall("_AIL_set_stream_user_data", 3, imagestreams[i], x, y, 0);
				AIL_set_stream_user_data(ourstreams[i], x, y);
			}
			a = icall("_AIL_stream_user_data", 2, imagestreams[i], x, 0, 0);
			c = AIL_stream_user_data(ourstreams[i], x);
			if (x == 8) {
				a = streamof(0, a);
				c = streamof(1, c);
			}
			break;
		case 12:
			x = rnd() % 2;
			a = icall("_AIL_register_stream_callback", 2, imagestreams[i], x ? addr(stubstreamend) : 0, 0, 0);
			c = (U32)(uintptr_t)AIL_register_stream_callback(ourstreams[i], x ? ourstreamend : NULL);
			a = a == 0 ? 0 : a == addr(stubstreamend) ? 1 : 2;
			c = c == 0 ? 0 : c == (U32)(uintptr_t)ourstreamend ? 1 : 2;
			break;
		case 13:
			memset(ai, 0x5a, sizeof ai);
			memset(ci, 0x5a, sizeof ci);
			icall5("_AIL_stream_info", 5, imagestreams[i], ptr32(&ai[0]), ptr32(&ai[1]), ptr32(&ai[2]), ptr32(&ai[3]));
			AIL_stream_info(ourstreams[i], &ci[0], &ci[1], &ci[2], &ci[3]);
			a = sum((uint8_t*)ai, 16);
			c = sum((uint8_t*)ci, 16);
			break;
		case 14:
			x = rnd() % 10;
			y = rnd() % 4 == 0 ? rnd() : rnd() % 4;
			a = nullstreamimage(x, y, ai, traced);
			c = nullstreamours(x, y, ci, traced);
			break;
		case 15:
			x = rnd() % 2;
			a = icall("_AIL_service_stream", 2, imagestreams[i], x, 0, 0);
			c = AIL_service_stream(ourstreams[i], x);
			break;
		case 22:
			closestreams();
			break;
		case 23:
			if (!streamloop(i))
				return;
			break;
		default:
			j = rnd() % 4;
			setactive(rnd() % 8 == 0 ? -1 : (S16)(rnd() % 2));
			servesafe();
			if (j == 0) {
				imageon();
				callirq0(sym("L8c312"));
				imageoff();
				msstick();
			} else {
				imageon();
				callpascal1(sym("L8e9c0"), imagedig);
				imageoff();
				digserve(ourdig);
			}
			break;
		}
		if (!same(&a, &c, 4)) {
			fail("mssstreams: operation %d on stream %d gives %#x, want %#x", op, i, c, a);
			return;
		}
		if (!samestreams("mssstreams") || !sametimers("mssstreams") || (traced && !sameapi("mssstreams", "trace0", "trace"))) {
			fail("mssstreams: after operation %d on stream %d", op, i);
			return;
		}
	}
	closestreams();
	imageon();
	abicall(sym("_AIL_shutdown"), 0, args);
	imageoff();
	AIL_shutdown();
	imagedig = 0;
	ourdig = NULL;
	closeall();
	envclear();
	dropmem("trace");
	dropmem("trace0");
	streamfixed();
	dropmem("s0.wav");
	dropmem("s1.wav");
	dropmem("s2.wav");
	dropmem("s3.wav");
	dropmem("s4.wav");
	allocinit();
}

/*
 * The game's music streamed on both sides, as lib386/ail/stream.c
 * plays it: each file of MUSIC opened with the buffers' default memory,
 * moved, started, served by the game's calls and the timer as the
 * driver plays its halves, paused, its volume changed, closed.
 */
static void
mssgamestreamstest(void)
{
	static char path[1024];
	Timers t;
	IO_PARMS io;
	int32_t args[1];
	uint32_t a, c, x;
	int f, rounds, i;

	pcinit();
	dosreal = 1;
	countsreset();
	allocinit();
	setsym("Ld10f2", datasel());
	setsym("Ld10d6", addr(oldirq0));
	memset(imagestreams, 0, sizeof imagestreams);
	memset(ourstreams, 0, sizeof ourstreams);
	for (f = 0; f < (int)nelem(music); f++) {
		apijunk();
		rndtimers(&t);
		slowtimers(&t);
		t.depth = 0;
		t.locks = 0;
		t.ticks %= 1000;
		settimers(&t);
		lowinit();
		envclear();
		setpits(0x8000, 8);
		imageon();
		abicall(sym("_AIL_startup"), 0, args);
		imageoff();
		setsym("Ld10da", codesel());
		AIL_startup();
		allocinit();
		ncalls[0] = ncalls[1] = 0;
		ncb[0] = ncb[1] = 0;
		digprefs();
		rndio(&io);
		io.IO = 0x220;
		renumber();
		if (!diginstall(&io) || ourdig == NULL || !samedig("mssgamestreams: AIL_install_DIG_driver_image"))
			return;
		snprintf(path, sizeof path, "%s/MUSIC/%s", gamedir, music[f]);
		imagestreams[0] = icall("_AIL_open_stream", 3, imagedig, ptr32(path), 0, 0);
		ourstreams[0] = AIL_open_stream(ourdig, path, 0);
		a = imagestreams[0] != 0;
		c = ourstreams[0] != NULL;
		if (!same(&a, &c, 4) || ourstreams[0] == NULL) {
			fail("mssgamestreams: AIL_open_stream of %s gives %u, want %u, the error %.60s", path, c, a, AIL_error);
			return;
		}
		x = rnd() % 2 ? 0 : rnd() % ourstreams[0]->totallen;
		icall("_AIL_set_stream_position", 2, imagestreams[0], x, 0, 0);
		AIL_set_stream_position(ourstreams[0], x);
		icall("_AIL_start_stream", 1, imagestreams[0], 0, 0, 0);
		AIL_start_stream(ourstreams[0]);
		for (rounds = 0; rounds < 400; rounds++) {
			i = rnd() % 16;
			if (i == 0) {
				x = rnd() % 2;
				icall("_AIL_pause_stream", 2, imagestreams[0], x, 0, 0);
				AIL_pause_stream(ourstreams[0], x);
			} else if (i == 1) {
				x = rnd() % 128;
				icall("_AIL_set_stream_volume", 2, imagestreams[0], x, 0, 0);
				AIL_set_stream_volume(ourstreams[0], x);
			} else if (i < 6) {
				a = icall("_AIL_service_stream", 2, imagestreams[0], 0, 0, 0);
				c = AIL_service_stream(ourstreams[0], 0);
				if (!same(&a, &c, 4)) {
					fail("mssgamestreams: AIL_service_stream gives %d, want %d", c, a);
					return;
				}
			} else {
				setactive(rounds & 1);
				servesafe();
				imageon();
				if (i < 8)
					callirq0(sym("L8c312"));
				else
					callpascal1(sym("L8e9c0"), imagedig);
				imageoff();
				if (i < 8)
					msstick();
				else
					digserve(ourdig);
			}
			if (!samestreams("mssgamestreams")) {
				fail("mssgamestreams: %s, round %d", path, rounds);
				return;
			}
		}
		a = icall("_AIL_stream_position", 1, imagestreams[0], 0, 0, 0);
		c = AIL_stream_position(ourstreams[0]);
		if (!same(&a, &c, 4)) {
			fail("mssgamestreams: AIL_stream_position gives %d, want %d", c, a);
			return;
		}
		closestreams();
		imageon();
		abicall(sym("_AIL_shutdown"), 0, args);
		imageoff();
		AIL_shutdown();
		imagedig = 0;
		ourdig = NULL;
		closeall();
	}
	allocinit();
}

/*
 * The tests of the MIDI side, the CD's audio and the quick API, the
 * translations of mssapi.asm's and mssimpl.asm's rest:
 *
 *	mssredbook	the AIL_redbook_ functions traced and called, the
 *			CD's audio the test's, alike on both sides
 *	mssmidi		the MIDI driver installed from its image, its file and
 *			MDI.INI, its sequences initialized on random XMIDI
 *			files and served, their channels, volumes, tempos,
 *			loops, branches, callbacks and timbres set, messages
 *			sent, traced at times
 *	msswave		the wave synthesizer over both drivers, its notes
 *			played and ended by messages and sequences
 *	mssquick	the quick API's sounds of XMIDI, WAV and VOC files
 *			loaded, copied, played, halted, set and unloaded, and
 *			the samples of whole files
 *	mssmidifixed	ours alone where the C departs from the assembly
 *	mssgamemidi	the setup's SETUP.MID, as XMIDI the test converts,
 *			played whole on the timbres of DRIVERS/SAMPLE.AD
 */

enum
{
	Nrb = 256,	/* the calls of the CD's audio a test logs */
};

/* each side's calls of the CD's audio: the function and its arguments */
static U32	rblog[2][Nrb][4];
static int	nrb[2];

/* the arguments of each function of the CD's audio, by its number */
static const int	rbargs[17] = { 1, 1, 1, 1, 1, 1, 1, 2, 1, 1, 1, 3, 1, 1, 1, 1, 2 };

U32	redbookcall(U32 fn, U32 a, U32 b, U32 c, U32 d);

/*
 * The test's CD audio, both sides': each call of the function fn
 * logged, but the times of track_info's, which go to a and b, its
 * result the arguments mixed.
 */
U32
redbookcall(U32 fn, U32 a, U32 b, U32 c, U32 d)
{
	U32 *l, v;

	(void)d;
	v = fn * 0x9e3779b9u;
	if (fn < nelem(rbargs)) {
		v ^= a * 0x85ebca6bu;
		if (rbargs[fn] > 1)
			v ^= b * 0xc2b2ae35u;
		if (rbargs[fn] > 2)
			v ^= c * 0x27d4eb2fu;
	}
	if (nrb[fileside] < (int)Nrb) {
		l = rblog[fileside][nrb[fileside]++];
		l[0] = fn;
		l[1] = a;
		l[2] = fn < nelem(rbargs) && rbargs[fn] > 1 ? b : 0;
		l[3] = fn < nelem(rbargs) && rbargs[fn] > 2 ? c : 0;
	}
	return v ^ v >> 15;
}

/* the times of a track the test's CD gives */
static void
redbooktimes(U32 hand, U32 track, U32 *start, U32 *end)
{
	if (start != NULL)
		*start = redbookcall(7, hand, track, 0, 0) % 3600000;
	if (end != NULL)
		*end = (redbookcall(7, hand, track ^ 1, 0, 0) % 3600000) | 1;
}

#ifndef REPLAY
void	redbookinfo(U32 hand, U32 track, uint32_t start, uint32_t end);

/* the image's track_info's times through the 32-bit addresses it gives */
void
redbookinfo(U32 hand, U32 track, uint32_t start, uint32_t end)
{
	redbooktimes(hand, track, (U32*)(uintptr_t)start, (U32*)(uintptr_t)end);
}

#define RBSTUB(n)\
	"stubrb" #n ":\n"\
	"	pushl %ecx\n"\
	"	pushl %edx\n"\
	"	pushl 24(%esp)\n"\
	"	pushl 24(%esp)\n"\
	"	pushl 24(%esp)\n"\
	"	pushl 24(%esp)\n"\
	"	pushl $" #n "\n"\
	"	call redbookcall\n"\
	"	addl $20, %esp\n"\
	"	popl %edx\n"\
	"	popl %ecx\n"\
	"	ret\n"

void	stubrb0(void), stubrb1(void), stubrb2(void), stubrb3(void), stubrb4(void);
void	stubrb5(void), stubrb6(void), stubrbinfo(void), stubrb8(void), stubrb9(void);
void	stubrb10(void), stubrb11(void), stubrb12(void), stubrb13(void), stubrb14(void);
void	stubrb15(void), stubrb16(void);

/* the image's functions of the CD's audio, MSCDEX's through DPMI, turned to the test's */
__asm__(
	".text\n"
	RBSTUB(0) RBSTUB(1) RBSTUB(2) RBSTUB(3) RBSTUB(4) RBSTUB(5) RBSTUB(6)
	RBSTUB(8) RBSTUB(9) RBSTUB(10) RBSTUB(11) RBSTUB(12) RBSTUB(13)
	RBSTUB(14) RBSTUB(15) RBSTUB(16)
	"stubrbinfo:\n"
	"	pushl %ecx\n"
	"	pushl %edx\n"
	"	pushl 24(%esp)\n"
	"	pushl 24(%esp)\n"
	"	pushl 24(%esp)\n"
	"	pushl 24(%esp)\n"
	"	call redbookinfo\n"
	"	addl $16, %esp\n"
	"	popl %edx\n"
	"	popl %ecx\n"
	"	ret\n"
);
#endif


/* the image's functions of the CD's audio made the test's, once */
static void
redbookinit(void)
{
#ifndef REPLAY
	/* the functions of the CD's audio, in the order of their numbers */
	static char *rbnames[17] = {
		"_AIL_API_redbook_open", "_AIL_API_redbook_open_drive", "_AIL_API_redbook_close",
		"_AIL_API_redbook_eject", "_AIL_API_redbook_retract", "_AIL_API_redbook_status",
		"_AIL_API_redbook_tracks", "_AIL_API_redbook_track_info", "_AIL_API_redbook_id",
		"_AIL_API_redbook_position", "_AIL_API_redbook_track", "_AIL_API_redbook_play",
		"_AIL_API_redbook_stop", "_AIL_API_redbook_pause", "_AIL_API_redbook_resume",
		"_AIL_API_redbook_volume", "_AIL_API_redbook_set_volume",
	};
	static void (*stubs[17])(void) = {
		stubrb0, stubrb1, stubrb2, stubrb3, stubrb4, stubrb5, stubrb6, stubrbinfo,
		stubrb8, stubrb9, stubrb10, stubrb11, stubrb12, stubrb13, stubrb14, stubrb15, stubrb16,
	};
	static int done;
	int i;

	if (done)
		return;
	done = 1;
	for (i = 0; i < 17; i++)
		jumpto(rbnames[i], stubs[i]);
#endif
}

/* the port's CD audio, cd.c's in the game, the test's here */
HREDBOOK
AIL_API_redbook_open(U32 which)
{
	return redbookcall(0, which, 0, 0, 0);
}

HREDBOOK
AIL_API_redbook_open_drive(U32 drive)
{
	return redbookcall(1, drive, 0, 0, 0);
}

void
AIL_API_redbook_close(HREDBOOK hand)
{
	redbookcall(2, hand, 0, 0, 0);
}

void
AIL_API_redbook_eject(HREDBOOK hand)
{
	redbookcall(3, hand, 0, 0, 0);
}

void
AIL_API_redbook_retract(HREDBOOK hand)
{
	redbookcall(4, hand, 0, 0, 0);
}

U32
AIL_API_redbook_status(HREDBOOK hand)
{
	return redbookcall(5, hand, 0, 0, 0);
}

U32
AIL_API_redbook_tracks(HREDBOOK hand)
{
	return redbookcall(6, hand, 0, 0, 0);
}

void
AIL_API_redbook_track_info(HREDBOOK hand, U32 tracknum, U32 *startmsec, U32 *endmsec)
{
	redbooktimes(hand, tracknum, startmsec, endmsec);
}

U32
AIL_API_redbook_id(HREDBOOK hand)
{
	return redbookcall(8, hand, 0, 0, 0);
}

U32
AIL_API_redbook_position(HREDBOOK hand)
{
	return redbookcall(9, hand, 0, 0, 0);
}

U32
AIL_API_redbook_track(HREDBOOK hand)
{
	return redbookcall(10, hand, 0, 0, 0);
}

U32
AIL_API_redbook_play(HREDBOOK hand, U32 startmsec, U32 endmsec)
{
	return redbookcall(11, hand, startmsec, endmsec, 0);
}

U32
AIL_API_redbook_stop(HREDBOOK hand)
{
	return redbookcall(12, hand, 0, 0, 0);
}

U32
AIL_API_redbook_pause(HREDBOOK hand)
{
	return redbookcall(13, hand, 0, 0, 0);
}

U32
AIL_API_redbook_resume(HREDBOOK hand)
{
	return redbookcall(14, hand, 0, 0, 0);
}

U32
AIL_API_redbook_volume(HREDBOOK hand)
{
	return redbookcall(15, hand, 0, 0, 0);
}

U32
AIL_API_redbook_set_volume(HREDBOOK hand, U32 volume)
{
	return redbookcall(16, hand, volume, 0, 0);
}

/* the files in memory of the MIDI side's tests dropped */
static void
mididrop(void)
{
	static char *names[] = {
		"TEST.MDI", "DRV\\TEST.MDI", "MISSING.MDI", "MDI.INI", "SOUND.DAT", "MISSING.SND", "DIG.INI", "DRV\\TEST.DIG", "TEST.DIG",
	};
	int i;

	for (i = 0; i < (int)nelem(names); i++)
		dropmem(names[i]);
}

/*
 * MSS started on both sides, its trace in "trace0" and "trace" where
 * traced asks, the MIDI side's TIMB chunk empty and its GTL prefix
 * MSS's own.
 */
static void
startboth(int traced)
{
	Timers t;
	int32_t args[1];
	U32 n;

	apijunk();
	rndtimers(&t);
	slowtimers(&t);
	t.depth = 0;
	t.locks = 0;
	t.ticks %= 1000;
	settimers(&t);
	lowinit();
	closeall();
	dropmem("trace");
	dropmem("trace0");
	mididrop();
	envclear();
	envnames[0] = "MSS_DEBUG";
	envvalues[0] = traced ? "trace" : NULL;
	n = 1 + rnd() % 0xffff;
	setpits(n, 4 + rnd() % 16);
	imageon();
	abicall(sym("_AIL_startup"), 0, args);
	imageoff();
	setsym("Ld10da", codesel());
	renamemem("trace", "trace0");
	AIL_startup();
	allocinit();
	if (!replaying) {
		memset((void*)sym("L11fc98"), 0, sizeof xmitimb);
		strcpy((char*)sym("Ld1b98"), "FATMAN");
	}
	memset(xmitimb, 0, sizeof xmitimb);
	strcpy(gtlprefix, "FATMAN");
}

/* MSS shut down on both sides */
static void
stopboth(void)
{
	int32_t args[1];

	imageon();
	abicall(sym("_AIL_shutdown"), 0, args);
	imageoff();
	AIL_shutdown();
	envclear();
	closeall();
	dropmem("trace");
	dropmem("trace0");
	mididrop();
	allocinit();
}

/*
 * The AIL_redbook_ functions on both sides, on random handles, tracks,
 * times and volumes, track_info's times at times NULL, traced at
 * times: their results, their calls of the CD's audio and their traces.
 */
static void
mssredbooktest(void)
{
	static U32 times[2][4];
	uint32_t a, c, h, x, y;
	int k, fn, traced;

	pcinit();
	redbookinit();
	countsreset();
	allocinit();
	setsym("Ld10f2", datasel());
	setsym("Ld10d6", addr(oldirq0));
	memset(times, 0, sizeof times);
	traced = 0;
	for (k = 0; k < 2000; k++) {
		if (k % 100 == 0) {
			if (k != 0)
				stopboth();
			traced = k % 200 == 100;
			startboth(traced);
			aliason();
			renumber();
			if (traced) {
				aliasrange(ptr32(times[0]), (uintptr_t)times[1], sizeof times[0]);
				tracereset();
			}
		}
		nrb[0] = nrb[1] = 0;
		fn = rnd() % 17;
		h = rnd() % 4 == 0 ? rnd() : rnd() % 16;
		x = rnd() % 2 ? rnd() : rnd() % 100;
		y = rnd();
		a = c = 0;
		switch (fn) {
		case 0:
			a = icall("_AIL_redbook_open", 1, x, 0, 0, 0);
			c = AIL_redbook_open(x);
			break;
		case 1:
			x = 'A' + rnd() % 26;
			a = icall("_AIL_redbook_open_drive", 1, x, 0, 0, 0);
			c = AIL_redbook_open_drive(x);
			break;
		case 2:
			icall("_AIL_redbook_close", 1, h, 0, 0, 0);
			AIL_redbook_close(h);
			break;
		case 3:
			icall("_AIL_redbook_eject", 1, h, 0, 0, 0);
			AIL_redbook_eject(h);
			break;
		case 4:
			icall("_AIL_redbook_retract", 1, h, 0, 0, 0);
			AIL_redbook_retract(h);
			break;
		case 5:
			a = icall("_AIL_redbook_status", 1, h, 0, 0, 0);
			c = AIL_redbook_status(h);
			break;
		case 6:
			a = icall("_AIL_redbook_tracks", 1, h, 0, 0, 0);
			c = AIL_redbook_tracks(h);
			break;
		case 7:
			memset(times, 0, sizeof times);
			x = rnd() % 4;
			icall("_AIL_redbook_track_info", 4, h, y, x & 1 ? 0 : ptr32(&times[0][0]), x & 2 ? 0 : ptr32(&times[0][1]));
			AIL_redbook_track_info(h, y, x & 1 ? NULL : &times[1][0], x & 2 ? NULL : &times[1][1]);
			break;
		case 8:
			a = icall("_AIL_redbook_id", 1, h, 0, 0, 0);
			c = AIL_redbook_id(h);
			break;
		case 9:
			a = icall("_AIL_redbook_position", 1, h, 0, 0, 0);
			c = AIL_redbook_position(h);
			break;
		case 10:
			a = icall("_AIL_redbook_track", 1, h, 0, 0, 0);
			c = AIL_redbook_track(h);
			break;
		case 11:
			a = icall("_AIL_redbook_play", 3, h, x, y, 0);
			c = AIL_redbook_play(h, x, y);
			break;
		case 12:
			a = icall("_AIL_redbook_stop", 1, h, 0, 0, 0);
			c = AIL_redbook_stop(h);
			break;
		case 13:
			a = icall("_AIL_redbook_pause", 1, h, 0, 0, 0);
			c = AIL_redbook_pause(h);
			break;
		case 14:
			a = icall("_AIL_redbook_resume", 1, h, 0, 0, 0);
			c = AIL_redbook_resume(h);
			break;
		case 15:
			a = icall("_AIL_redbook_volume", 1, h, 0, 0, 0);
			c = AIL_redbook_volume(h);
			break;
		case 16:
			x = rnd() % 4 == 0 ? rnd() : rnd() % 128;
			a = icall("_AIL_redbook_set_volume", 2, h, x, 0, 0);
			c = AIL_redbook_set_volume(h, x);
			break;
		}
		if (!same(&a, &c, 4)) {
			fail("mssredbook: function %d gives %#x, want %#x", fn, c, a);
			return;
		}
		if (!same(&nrb[0], &nrb[1], sizeof nrb[1]) || !same(rblog[0], rblog[1], nrb[1]*sizeof rblog[1][0])) {
			fail("mssredbook: function %d calls the CD's audio %d times, want %d", fn, nrb[1], nrb[0]);
			return;
		}
		if (!same(times[0], times[1], sizeof times[1])) {
			fail("mssredbook: function %d gives the times %u %u, want %u %u", fn, times[1][0], times[1][1], times[0][0], times[0][1]);
			return;
		}
		if (!sameapi("mssredbook", "trace0", "trace")) {
			fail("mssredbook: after function %d", fn);
			return;
		}
	}
	stopboth();
}

enum
{
	Imagemddt = Lowa + 0x1000,	/* the MIDI driver's tables in the image's low memory */
	Imagemdst = Lowa + 0x1100,
	Lowmidi = Lowa + 0x1400,	/* the strings of its tables, 64 bytes each */
	Imagexmidi = 0x1d8,	/* the bytes of the image's MDI_DRIVER */
	Imageseq = 0x71c,	/* of its SEQUENCE */
	Nseqs = 8,	/* the sequences a test's driver takes at most */
	Nmcalls = 4096,	/* the requests the test's MIDI driver logs */
	Nmdata = 1<<18,	/* the bytes of a side's data for the sequences */
	Nmtail = 1<<12,	/* the zeros after them, which a system exclusive message's copy reads */
	Nbig = (1<<24) + (1<<12),	/* the bytes of a side's XMIDI file of 16 MB */
	Ica = 256,	/* the bytes of a side's array of indirect controllers */
};

typedef struct Mcall Mcall;

/*
 * a request of the MIDI driver, logged: its registers but those the
 * image's requests hold as its stack left them, the header's I/O
 * parameters and the state table's sum
 */
struct Mcall
{
	S16	r[6];
	S16	io[4];
	U32	dst;
};

static Mcall	mcalls[2][Nmcalls];
static int	nmcalls[2];
static MDI_DDT	testmddt;
static MDI_DST	testmdst;
static U8	timbres[2][256][32];	/* the timbres each side's driver installed, a bit each */
static U8	library[256][32];	/* those the test's library holds */
static int	insfail;	/* MDI_INIT_INS_MGR fails */
static S16	midiport;	/* the I/O port of the test's device */
static U32	midisize;	/* the size of its file where a round sets it, else 0 */

/* the MIDI driver's state table of side k */
static MDI_DST*
dstof(int k)
{
	return k == 0 ? low(Imagemdst) : &testmdst;
}

/*
 * The test's MIDI driver, both sides': each request logged,
 * DRV_GET_INFO giving the image's tables, DRV_VERIFY_IO the device at
 * midiport, DRV_PARSE_ENV as the digital driver, the instruments ready
 * but where insfail asks, a TIMB chunk's timbres installed while the
 * test's library holds them, a timbre's status whether it is
 * installed, the other requests answering their registers mixed.
 */
static void
testmidi(int side, VDI_HDR *h, VDI_CALL *r)
{
	MDI_DST *d;
	Mcall *c;
	S8 *s;
	U32 n, i, bank, patch;
	int k;

	d = dstof(side);
	if (nmcalls[side] < (int)Nmcalls) {
		c = &mcalls[side][nmcalls[side]++];
		c->r[0] = r->AX;
		c->r[1] = r->BX;
		c->r[2] = r->CX;
		c->r[3] = r->DX;
		c->r[4] = r->SI;
		c->r[5] = r->DI;
		c->io[0] = h->IO.IO;
		c->io[1] = h->IO.IRQ;
		c->io[2] = h->IO.DMA_8_bit;
		c->io[3] = h->IO.DMA_16_bit;
		c->dst = sum((uint8_t*)d, sizeof *d);
		if ((U16)r->AX == MDI_MIDI_XMIT || (U16)r->AX == MDI_GET_T_STATUS)
			c->r[3] = 0;
		if ((U16)r->AX == MDI_MIDI_XMIT || (U16)r->AX == MDI_GET_T_STATUS || (U16)r->AX == MDI_PROT_UNPROT_T)
			c->r[4] = c->r[5] = 0;
	}
	switch ((U16)r->AX) {
	case DRV_GET_INFO:
		r->AX = Imagemddt & 0xf;
		r->DX = (S16)(Imagemddt >> 4);
		r->BX = Imagemdst & 0xf;
		r->CX = (S16)(Imagemdst >> 4);
		return;
	case DRV_VERIFY_IO:
		r->AX = h->IO.IO == midiport;
		return;
	case DRV_PARSE_ENV:
		s = h->scratch;
		if (s[0] == 'x') {
			r->AX = -1;
			return;
		}
		h->IO.IO = 0;
		for (k = 0; s[k] != '\0' && k < 4; k++)
			h->IO.IO = (S16)((U16)h->IO.IO << 4 ^ (s[k] & 0xf));
		h->IO.IRQ = (S16)strlen((char*)s);
		r->AX = 0;
		return;
	case MDI_INIT_INS_MGR:
		r->AX = !insfail;
		return;
	case MDI_MIDI_XMIT:
		r->AX = (S16)((U16)r->CX * 3);
		return;
	case MDI_INSTALL_T_SET:
		n = d->MIDI_data[8] | d->MIDI_data[9] << 8;
		r->AX = 1;
		for (i = 0; i < n && 10 + 2*i < sizeof d->MIDI_data - 1; i++) {
			patch = d->MIDI_data[10 + 2*i];
			bank = d->MIDI_data[11 + 2*i];
			if ((library[bank][patch >> 3] & 1 << (patch & 7)) == 0) {
				r->AX = 0;
				r->BX = (S16)(bank << 8 | patch);
				return;
			}
			timbres[side][bank][patch >> 3] |= 1 << (patch & 7);
		}
		return;
	case MDI_GET_T_STATUS:
		bank = (U16)r->CX >> 8;
		patch = r->CX & 0xff;
		r->AX = (timbres[side][bank][patch >> 3] & 1 << (patch & 7)) != 0;
		return;
	case MDI_PROT_UNPROT_T:
		r->AX = (S16)((U16)r->CX ^ (U16)r->DX << 3);
		return;
	}
	r->AX = (S16)((U16)r->AX ^ (U16)r->CX ^ (U16)r->DX << 1);
	r->BX = (S16)(r->BX + 1);
	r->CX = (S16)(r->CX ^ 0x5a5a);
	r->DX = (S16)~r->DX;
	r->SI = (S16)(r->SI + r->DI);
	r->DI = (S16)(r->DI - 1);
}

/* ours, the port's MIDI driver's call */
static void
ourmidicall(Digdriver *d, VDI_CALL *r)
{
	testmidi(1, &d->hdr, r);
}

#ifndef REPLAY
/* whether a driver's ID is a MIDI driver's, in upper or lower case */
static int
midiid(char *id)
{
	static const char m[] = "AIL3MDI";
	int i, c;

	for (i = 0; i < 7; i++) {
		c = id[i];
		if (c >= 'a' && c <= 'z')
			c -= 'a' - 'A';
		if (c != m[i])
			return 0;
	}
	return 1;
}

/* the image's int 66h through DPMI 0300h for the test's MIDI driver, as imagerealcall's */
static void
midirealcall(uint32_t s, VDI_HDR *h)
{
	uint8_t *p;
	VDI_CALL r;

	p = (uint8_t*)(uintptr_t)s;
	r.AX = (S16)(p[0x1c] | p[0x1d]<<8);
	r.BX = (S16)(p[0x10] | p[0x11]<<8);
	r.CX = (S16)(p[0x18] | p[0x19]<<8);
	r.DX = (S16)(p[0x14] | p[0x15]<<8);
	r.SI = (S16)(p[4] | p[5]<<8);
	r.DI = (S16)(p[0] | p[1]<<8);
	testmidi(0, h, &r);
	p[0x1c] = r.AX;
	p[0x1d] = (U16)r.AX >> 8;
	p[0x10] = r.BX;
	p[0x11] = (U16)r.BX >> 8;
	p[0x18] = r.CX;
	p[0x19] = (U16)r.CX >> 8;
	p[0x14] = r.DX;
	p[0x15] = (U16)r.DX >> 8;
	p[4] = r.SI;
	p[5] = (U16)r.SI >> 8;
	p[0] = r.DI;
	p[1] = (U16)r.DI >> 8;
}

/* the image's calls of DPMI, its MIDI driver's the test's, the others as imageint takes them */
static void
midiint(int n, Regs *r, uint32_t *flags)
{
	uint8_t *p;
	U32 a, num;
	VDI_HDR *h;

	if (n == 0x31 && (r->eax & 0xffff) == 0x300 && (r->ebx & 0xff) == 0x66) {
		p = (uint8_t*)(uintptr_t)r->edi;
		num = p[0x10] | p[0x11]<<8;
		if (num < 16) {
			memcpy(&a, (uint8_t*)sym("L11f934") + 4*num, 4);
			if (a != 0) {
				memcpy(&a, (uint8_t*)(uintptr_t)a + 8, 4);
				h = (VDI_HDR*)(uintptr_t)a;
				if (midiid((char*)h->ID)) {
					midirealcall(r->edi, h);
					*flags &= ~1u;
					return;
				}
			}
		}
	}
	imageint(n, r, flags);
}
#endif

/* The image's code that runs, its MIDI driver the test's. */
static void
midion(void)
{
	fileside = 0;
#ifndef REPLAY
	faulton(imageout, imagein, midiint);
#endif
}

/* the image's routine at name called with up to 5 arguments, its MIDI driver the test's */
static uint32_t
mcall5(char *name, int n, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4)
{
	int32_t args[5];
	uint32_t v;

	args[0] = (int32_t)a0;
	args[1] = (int32_t)a1;
	args[2] = (int32_t)a2;
	args[3] = (int32_t)a3;
	args[4] = (int32_t)a4;
	midion();
	v = (uint32_t)abicall(sym(name), n, args);
	imageoff();
	abiok(name);
	return v;
}

static uint32_t
mcall(char *name, int n, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
	return mcall5(name, n, a0, a1, a2, a3, 0);
}

/*
 * The calls of the MIDI side's callbacks, each side's: the callback,
 * the sequence's number, its values.
 */
enum
{
	Cbprefix = 1,
	Cbtrigger,
	Cbbeat,
	Cbeos,
	Cbevent,
	Cbtimbre,
	Nmcb = 4096,
};

static U32	mcblog[2][Nmcb][4];
static int	nmcb[2];
static uint32_t	imageseqs;	/* the image's sequences, the first's address */
static uint32_t	imagemdi;	/* the image's MIDI driver */
static Xmidi	*ourmdi;
static int	serveagain;	/* our callbacks call our service, in midiodd */
static int	reenter;	/* they do so now, in our service */

/* the number of side k's sequence S, from 1, or 0 for NULL, 0xff for another */
static U32
seqnum(int k, uintptr_t S)
{
	uintptr_t first, size;
	U32 n;

	if (S == 0)
		return 0;
	if (k == 0) {
		first = imageseqs;
		size = Imageseq;
		n = imagemdi != 0 ? *(U32*)(uintptr_t)(imagemdi + 0x20) : 0;
	} else {
		first = ourmdi != NULL ? (uintptr_t)ourmdi->sequences : 0;
		size = sizeof(SEQUENCE);
		n = ourmdi != NULL ? (U32)ourmdi->n_sequences : 0;
	}
	if (first == 0 || S < first || (S - first) % size != 0 || (S - first) / size >= n)
		return 0xff;
	return (U32)((S - first) / size) + 1;
}

/* the number of side k's driver at mdi: 1 for its MIDI driver, 0 for NULL, 0xff for another */
static U32
mdinum(int k, uintptr_t mdi)
{
	if (mdi == 0)
		return 0;
	return mdi == (k == 0 ? (uintptr_t)imagemdi : (uintptr_t)ourmdi) ? 1 : 0xff;
}

/*
 * A callback's call on side k logged, its answer: the prefix's value
 * from its channel and value, the event trap's and the timbre trap's 1
 * for some of their arguments.
 */
static S32
mcb(int k, U32 kind, uintptr_t mdi, uintptr_t S, S32 a, S32 b, S32 c)
{
	U32 *l;

	if (nmcb[k] < (int)Nmcb) {
		l = mcblog[k][nmcb[k]++];
		l[0] = kind << 16 | mdinum(k, mdi) << 8 | seqnum(k, S);
		l[1] = a;
		l[2] = b;
		l[3] = c;
	}
	if (k == 1 && reenter) {
		reenter = 0;
		timercallback[(U32)ourmdi->timer / 4]((U32)(uintptr_t)ourmdi);
		reenter = 1;
	}
	switch (kind) {
	case Cbprefix:
		return (S32)(((U32)a * 37 + (U32)b) % 131);
	case Cbevent:
		return ((U32)a ^ (U32)b * 3 ^ (U32)c * 5) % 11 == 0;
	case Cbtimbre:
		return ((U32)a * 7 + (U32)b) % 5 == 0;
	}
	return 0;
}

S32	imagemcb(U32 kind, uint32_t *p);

/* the image's callbacks, Pascal's, their arguments at p from the last */
S32
imagemcb(U32 kind, uint32_t *p)
{
	switch (kind) {
	case Cbprefix:
	case Cbtrigger:
		return mcb(0, kind, 0, p[2], p[1], p[0], 0);
	case Cbbeat:
		return mcb(0, kind, p[3], p[2], p[1], p[0], 0);
	case Cbeos:
		return mcb(0, kind, 0, p[0], 0, 0, 0);
	case Cbevent:
		return mcb(0, kind, p[4], p[3], p[2], p[1], p[0]);
	case Cbtimbre:
		return mcb(0, kind, p[2], 0, p[1], p[0], 0);
	}
	return 0;
}

/* ours */
static S32 AILCALLBACK
ourprefix(HSEQUENCE S, S32 channel, S32 value)
{
	return mcb(1, Cbprefix, 0, (uintptr_t)S, channel, value, 0);
}

static void AILCALLBACK
ourtrigger(HSEQUENCE S, S32 channel, S32 value)
{
	mcb(1, Cbtrigger, 0, (uintptr_t)S, channel, value, 0);
}

static void AILCALLBACK
ourbeat(Xmidi *mdi, HSEQUENCE S, S32 beat, S32 measure)
{
	mcb(1, Cbbeat, (uintptr_t)mdi, (uintptr_t)S, beat, measure, 0);
}

static void AILCALLBACK
ourseqeos(HSEQUENCE S)
{
	mcb(1, Cbeos, 0, (uintptr_t)S, 0, 0, 0);
}

static S32 AILCALLBACK
ourevent(Xmidi *mdi, HSEQUENCE S, S32 status, S32 data_1, S32 data_2)
{
	return mcb(1, Cbevent, (uintptr_t)mdi, (uintptr_t)S, status, data_1, data_2);
}

static S32 AILCALLBACK
ourtimbre(Xmidi *mdi, S32 bank, S32 patch)
{
	return mcb(1, Cbtimbre, (uintptr_t)mdi, 0, bank, patch, 0);
}

#ifndef REPLAY
#define MCBSTUB(name, kind, n)\
	#name ":\n"\
	"	pushl %ecx\n"\
	"	pushl %edx\n"\
	"	leal 12(%esp), %eax\n"\
	"	pushl %eax\n"\
	"	pushl $" #kind "\n"\
	"	call imagemcb\n"\
	"	addl $8, %esp\n"\
	"	popl %edx\n"\
	"	popl %ecx\n"\
	"	ret $" #n "\n"

void	stubprefix(void), stubtrigger(void), stubbeat(void), stubseqeos(void), stubevent(void), stubtimbre(void);

__asm__(
	".text\n"
	MCBSTUB(stubprefix, 1, 12)
	MCBSTUB(stubtrigger, 2, 12)
	MCBSTUB(stubbeat, 3, 16)
	MCBSTUB(stubseqeos, 4, 4)
	MCBSTUB(stubevent, 5, 20)
	MCBSTUB(stubtimbre, 6, 12)
);
#else
#define stubprefix	stubnone
#define stubtrigger	stubnone
#define stubbeat	stubnone
#define stubseqeos	stubnone
#define stubevent	stubnone
#define stubtimbre	stubnone
#endif

/* the image's callback of each kind, and ours */
static uint32_t
imagecbof(U32 kind)
{
	switch (kind) {
	case Cbprefix:
		return addr(stubprefix);
	case Cbtrigger:
		return addr(stubtrigger);
	case Cbbeat:
		return addr(stubbeat);
	case Cbeos:
		return addr(stubseqeos);
	case Cbevent:
		return addr(stubevent);
	case Cbtimbre:
		return addr(stubtimbre);
	}
	return 0;
}

/* a callback of side k by number: 0 NULL, 1 to 6 the test's, 10 another, MSS's own */
static U32
mcbnum(int k, uintptr_t f)
{
	U32 kind;

	if (f == 0)
		return 0;
	if (k == 0) {
		for (kind = Cbprefix; kind <= Cbtimbre; kind++)
			if (f == imagecbof(kind))
				return kind;
		return 10;
	}
	if (f == (uintptr_t)ourprefix)
		return Cbprefix;
	if (f == (uintptr_t)ourtrigger)
		return Cbtrigger;
	if (f == (uintptr_t)ourbeat)
		return Cbbeat;
	if (f == (uintptr_t)ourseqeos)
		return Cbeos;
	if (f == (uintptr_t)ourevent)
		return Cbevent;
	if (f == (uintptr_t)ourtimbre)
		return Cbtimbre;
	return 10;
}

typedef struct Mseq Mseq;
typedef struct Mstate Mstate;

/* a sequence as both sides hold it, its addresses as offsets into the side's data or as blocks, its callbacks as numbers */
struct Mseq
{
	U32	tag;
	U32	status;
	U32	driver;
	U32	ptrs[5];	/* TIMB, RBRN, EVNT, EVNT_ptr, ICA */
	U32	callbacks[4];
	S32	v[18];	/* loop_count to time_per_beat */
	U32	FOR_ptrs[4];
	S32	FOR_loop_count[4];
	S32	chan_map[16];
	S32	shadow[18*16];
	S32	note_count;
	S32	note[3][32];
	U32	user_data[8];
	U32	system_data[8];
};

/* the MIDI driver as both sides hold it */
struct Mstate
{
	U8	digio[24];	/* the I/O parameters of the driver last installed */
	U32	present;
	U32	tag;
	U32	drvr;	/* its driver's number */
	U32	tables;	/* 1 where its tables are the test's */
	S32	timer;
	S32	interval_time;
	S32	disable;
	U32	sequences;	/* the block they start */
	S32	n_sequences;
	S32	lock[16];
	U32	locker[16];	/* sequences by number */
	U32	owner[16];
	U32	user[16];
	S32	state[16];
	S32	notes[16];
	U32	traps[2];
	S32	message_count;
	S32	offset;
	S32	master_volume;
	U32	system_data[8];
	U32	dst;	/* the sum of its state table */
	U32	timb;	/* of xmitimb */
	char	prefix[128];
	Mseq	s[Nseqs];
};

static uint8_t	*mdata[2];	/* each side's XMIDI files, Nmdata bytes and Nmtail of zeros */
static uint8_t	*ica[2];	/* each side's indirect controllers */
static uint8_t	*bigdata[2];	/* each side's XMIDI file of 16 MB, its pages untouched but its chunks' */

/*
 * The address v of side k, where it lies within a block of MSS's
 * allocator, as the block's name and its offset there, or v.
 */
static U32
blockoff(int k, U32 v)
{
	Block *b;
	int j;

	for (j = nblocks[k] - 1; j >= 0; j--) {
		b = &blocks[k][j];
		if (b->num != 0xffffffff && v - (U32)(uintptr_t)b->p < b->n)
			return Blockname + (b->num << 20) + (v - (U32)(uintptr_t)b->p);
	}
	return v;
}

/* an address of side k as an offset into its data, its file of 16 MB, its ICA array, its samples' data, a block's name or its value */
static U32
moff(int k, uintptr_t a)
{
	uint8_t *d;

	if (mdata[k] != NULL && a >= (uintptr_t)mdata[k] && a < (uintptr_t)mdata[k] + Nmdata + Nmtail)
		return 0x80000000u | (U32)(a - (uintptr_t)mdata[k]);
	if (bigdata[k] != NULL && a >= (uintptr_t)bigdata[k] && a < (uintptr_t)bigdata[k] + Nbig)
		return 0x10000000u | (U32)(a - (uintptr_t)bigdata[k]);
	if (ica[k] != NULL && a >= (uintptr_t)ica[k] && a < (uintptr_t)ica[k] + Ica)
		return 0x40000000u | (U32)(a - (uintptr_t)ica[k]);
	d = k == 0 ? adata : cdata;
	if (d != NULL && a >= (uintptr_t)d && a < (uintptr_t)d + Ndata + Ntail)
		return 0x20000000u | (U32)(a - (uintptr_t)d);
	return blockoff(k, (U32)a);
}

/* the image's sequence i's long at the offset off */
static U32
iseqlong(int i, U32 off)
{
	U32 v;

	memcpy(&v, (uint8_t*)(uintptr_t)(imageseqs + i*Imageseq + off), 4);
	return v;
}

static void
getimageseq(Mseq *m, int i)
{
	int j;

	m->tag = iseqlong(i, 0);
	m->status = iseqlong(i, 8);
	m->driver = mdinum(0, iseqlong(i, 4));
	for (j = 0; j < 5; j++)
		m->ptrs[j] = moff(0, iseqlong(i, 0xc + 4*j));
	for (j = 0; j < 4; j++)
		m->callbacks[j] = mcbnum(0, iseqlong(i, 0x20 + 4*j));
	for (j = 0; j < 18; j++)
		m->v[j] = iseqlong(i, 0x30 + 4*j);
	for (j = 0; j < 4; j++) {
		m->FOR_ptrs[j] = moff(0, iseqlong(i, 0x78 + 4*j));
		m->FOR_loop_count[j] = iseqlong(i, 0x88 + 4*j);
	}
	for (j = 0; j < 16; j++)
		m->chan_map[j] = iseqlong(i, 0x98 + 4*j);
	for (j = 0; j < 18*16; j++)
		m->shadow[j] = iseqlong(i, 0xd8 + 4*j);
	m->note_count = iseqlong(i, 0x558);
	for (j = 0; j < 32; j++) {
		m->note[0][j] = iseqlong(i, 0x55c + 4*j);
		m->note[1][j] = iseqlong(i, 0x5dc + 4*j);
		m->note[2][j] = iseqlong(i, 0x65c + 4*j);
	}
	for (j = 0; j < 8; j++) {
		m->user_data[j] = blockname(0, iseqlong(i, 0x6dc + 4*j));
		m->system_data[j] = blockname(0, iseqlong(i, 0x6fc + 4*j));
	}
}

static void
getourseq(Mseq *m, SEQUENCE *S)
{
	S32 *v;
	int j;

	memcpy(&m->tag, S->tag, sizeof m->tag);
	m->status = S->status;
	m->driver = mdinum(1, (uintptr_t)S->driver);
	m->ptrs[0] = moff(1, (uintptr_t)S->TIMB);
	m->ptrs[1] = moff(1, (uintptr_t)S->RBRN);
	m->ptrs[2] = moff(1, (uintptr_t)S->EVNT);
	m->ptrs[3] = moff(1, (uintptr_t)S->EVNT_ptr);
	m->ptrs[4] = moff(1, (uintptr_t)S->ICA);
	m->callbacks[0] = mcbnum(1, (uintptr_t)S->prefix_callback);
	m->callbacks[1] = mcbnum(1, (uintptr_t)S->trigger_callback);
	m->callbacks[2] = mcbnum(1, (uintptr_t)S->beat_callback);
	m->callbacks[3] = mcbnum(1, (uintptr_t)S->EOS);
	v = &S->loop_count;
	for (j = 0; j < 18; j++)
		m->v[j] = v[j];
	for (j = 0; j < 4; j++) {
		m->FOR_ptrs[j] = moff(1, (uintptr_t)S->FOR_ptrs[j]);
		m->FOR_loop_count[j] = S->FOR_loop_count[j];
	}
	memcpy(m->chan_map, S->chan_map, sizeof m->chan_map);
	memcpy(m->shadow, &S->shadow, sizeof m->shadow);
	m->note_count = S->note_count;
	memcpy(m->note[0], S->note_chan, sizeof m->note[0]);
	memcpy(m->note[1], S->note_num, sizeof m->note[1]);
	memcpy(m->note[2], S->note_time, sizeof m->note[2]);
	for (j = 0; j < 8; j++) {
		m->user_data[j] = blockname(1, (U32)S->user_data[j]);
		m->system_data[j] = blockname(1, (U32)S->system_data[j]);
	}
}

/* the image's driver's long at the offset off */
static U32
imdilong(U32 off)
{
	U32 v;

	memcpy(&v, (uint8_t*)(uintptr_t)(imagemdi + off), 4);
	return v;
}

static void
getmstate(Mstate *a, Mstate *c)
{
	int i;

	memset(a, 0, sizeof *a);
	memset(c, 0, sizeof *c);
	if (!replaying)
		memcpy(a->digio, (void*)sym("L11fac4"), sizeof a->digio);
	memcpy(c->digio, &digio, sizeof c->digio);
	if (imagemdi != 0) {
		a->present = 1;
		a->tag = imdilong(0);
		a->drvr = driverof(imdilong(4), 0);
		a->tables = imdilong(8) == Imagemddt && imdilong(0xc) == Imagemdst;
		a->timer = imdilong(0x10);
		a->interval_time = imdilong(0x14);
		a->disable = imdilong(0x18);
		a->sequences = blockname(0, imdilong(0x1c));
		a->n_sequences = imdilong(0x20);
		for (i = 0; i < 16; i++) {
			a->lock[i] = imdilong(0x24 + 4*i);
			a->locker[i] = seqnum(0, imdilong(0x64 + 4*i));
			a->owner[i] = seqnum(0, imdilong(0xa4 + 4*i));
			a->user[i] = seqnum(0, imdilong(0xe4 + 4*i));
			a->state[i] = imdilong(0x124 + 4*i);
			a->notes[i] = imdilong(0x164 + 4*i);
		}
		a->traps[0] = mcbnum(0, imdilong(0x1a4));
		a->traps[1] = mcbnum(0, imdilong(0x1a8));
		a->message_count = imdilong(0x1ac);
		a->offset = imdilong(0x1b0);
		a->master_volume = imdilong(0x1b4);
		for (i = 0; i < 8; i++)
			a->system_data[i] = blockname(0, imdilong(0x1b8 + 4*i));
		for (i = 0; i < a->n_sequences && i < Nseqs; i++)
			getimageseq(&a->s[i], i);
	}
	if (ourmdi != NULL) {
		c->present = 1;
		memcpy(&c->tag, ourmdi->tag, sizeof c->tag);
		c->drvr = driverof((U32)(uintptr_t)ourmdi->drvr, 1);
		c->tables = ourmdi->DDT == &testmddt && ourmdi->DST == &testmdst;
		c->timer = ourmdi->timer;
		c->interval_time = ourmdi->interval_time;
		c->disable = ourmdi->disable;
		c->sequences = blockname(1, (U32)(uintptr_t)ourmdi->sequences);
		c->n_sequences = ourmdi->n_sequences;
		for (i = 0; i < 16; i++) {
			c->lock[i] = ourmdi->lock[i];
			c->locker[i] = seqnum(1, (uintptr_t)ourmdi->locker[i]);
			c->owner[i] = seqnum(1, (uintptr_t)ourmdi->owner[i]);
			c->user[i] = seqnum(1, (uintptr_t)ourmdi->user[i]);
			c->state[i] = ourmdi->state[i];
			c->notes[i] = ourmdi->notes[i];
		}
		c->traps[0] = mcbnum(1, (uintptr_t)ourmdi->event_trap);
		c->traps[1] = mcbnum(1, (uintptr_t)ourmdi->timbre_trap);
		c->message_count = ourmdi->message_count;
		c->offset = ourmdi->offset;
		c->master_volume = ourmdi->master_volume;
		for (i = 0; i < 8; i++)
			c->system_data[i] = blockname(1, (U32)ourmdi->system_data[i]);
		for (i = 0; i < ourmdi->n_sequences && i < Nseqs; i++)
			getourseq(&c->s[i], &ourmdi->sequences[i]);
	}
	if (!replaying) {
		if (a->present)
			a->dst = sum(low(Imagemdst), sizeof(MDI_DST));
		a->timb = sum((uint8_t*)sym("L11fc98"), sizeof xmitimb);
		strto(a->prefix, (char*)sym("Ld1b98"), sizeof a->prefix);
	}
	if (c->present)
		c->dst = sum((uint8_t*)&testmdst, sizeof testmdst);
	c->timb = sum(xmitimb, sizeof xmitimb);
	strto(c->prefix, gtlprefix, sizeof c->prefix);
}

/*
 * Whether both sides' MIDI drivers, their requests, their callbacks and,
 * untraced, their calls of the files agree, a failure reported after
 * what: a trace's writes count among the calls, and its lines before
 * the aliases print addresses as long as the host makes them.
 */
static int
samemidi(char *what)
{
	Mstate a, c;
	U32 *x, *y;
	int i;

	getmstate(&a, &c);
	if (!same(&a, &c, sizeof c)) {
		x = (U32*)&a;
		y = (U32*)&c;
		for (i = 0; i < (int)(sizeof c / 4); i++)
			if (x[i] != y[i]) {
				fail("%s: the MIDI driver's long %d is %#x, want %#x", what, i, y[i], x[i]);
				break;
			}
		return 0;
	}
	if (!same(&nmcalls[0], &nmcalls[1], sizeof nmcalls[1]) || !same(mcalls[0], mcalls[1], nmcalls[1]*sizeof mcalls[1][0])) {
		for (i = 0; i < nmcalls[0] && i < nmcalls[1]; i++)
			if (memcmp(&mcalls[0][i], &mcalls[1][i], sizeof mcalls[1][i]) != 0)
				break;
		fail("%s: %d requests of the MIDI driver, want %d, the %dth %#x, want %#x", what, nmcalls[1], nmcalls[0], i,
			(U16)mcalls[1][i].r[0], (U16)mcalls[0][i].r[0]);
		return 0;
	}
	if (!same(&nmcb[0], &nmcb[1], sizeof nmcb[1]) || !same(mcblog[0], mcblog[1], nmcb[1]*sizeof mcblog[1][0])) {
		fail("%s: %d calls of the callbacks, want %d", what, nmcb[1], nmcb[0]);
		return 0;
	}
	if (!tracing && !same(&fileops[0], &fileops[1], sizeof fileops[1])) {
		fail("%s: the calls of the files differ", what);
		return 0;
	}
	return samedrivers(what);
}

/* the big-endian long v at p */
static void
put32be(uint8_t *p, U32 v)
{
	p[0] = v >> 24;
	p[1] = v >> 16;
	p[2] = v >> 8;
	p[3] = v;
}

/* the number v of 7 bits a byte at p, the most significant first, in k bytes at least: the bytes written */
static U32
putvln(uint8_t *p, U32 v, U32 k)
{
	U32 n, i;

	for (n = 1; n < 4 && (v >> 7*n) != 0; n++)
		;
	if (n < k)
		n = k;
	for (i = 0; i < n; i++)
		p[i] = (v >> 7*(n - 1 - i) & 0x7f) | (i + 1 < n ? 0x80 : 0);
	return n;
}

/* a data byte of a message: below 128 most often, at the edges of XMIDI's switches often */
static U8
rnddata(void)
{
	static const U8 edges[] = { 0, 1, 63, 64, 126, 127 };

	if (rnd() % 8 == 0)
		return edges[rnd() % nelem(edges)];
	return rnd() % 16 == 0 ? rnd() % 256 : rnd() % 128;
}

/* the controllers a sequence's log keeps, which its channel's release sends again */
static const U8	logs[] = { 1, 6, 7, 10, 11, 64, 91, 93, 107, 111, 112, 114 };

/* the controllers the events take, XMIDI's among them */
static const U8	controllers[] = {
	1, 6, 7, 10, 11, 64, 91, 93, 100, 101, 107, 108, 109, 110, 111, 112,
	114, 115, 116, 117, 118, 119, 0x7b, 0x26, 0x40, 2, 120, 127,
};

/* the events leave out indirect controllers, for sequences without an ICA array, whose values MSS reads from address 0 */
static int	noica;

/*
 * The events' notes lie within 4 octaves and their bend ranges within
 * one, for the wave synthesizer, whose rates would pass what the
 * assembly's mixer divides, and their banks below 4, apart from the
 * drums' bank 127, whose root keys pass the table of notes at times.
 */
static int	wavesafe;

enum
{
	Ngroups = 48,	/* the groups of events a sequence holds at most */
	Nmarks = 8,	/* its branches */
	Nxmi = 4096,	/* the bytes of its events at most */
};

/*
 * The events of a sequence at p, n bytes at most: groups of 1 to 3
 * events that an interval ends, but the last, which the end ends, and
 * at times a group's 32 or 33 notes first, as many as a sequence's
 * queue holds or more. At times the first group holds 32 notes alone,
 * and a group a bank's controller and an indirect controller's prefix
 * on one channel alone, which the longest interval ends. A branch goes
 * to another group, a loop ends in another group than the one it starts
 * in, and a group's branch comes before its loop's start or end, so
 * that the service meets an interval between a jump and its target. A
 * loop counts 0 to 3 often, and its end acts three times in four. At
 * times a group starts 1 to 4 loops and the next one branches or ends
 * a loop first, as they run, the first group most often. A channel's
 * mute comes at 63 and 64 often. A system exclusive message's length
 * comes near 512 bytes at times, half of those 513 with its status and
 * its length's bytes. The groups' starts go to starts. It gives the
 * bytes.
 */
static U32
rndevents(uint8_t *p, U32 n, U32 *starts, int ngroups, U16 *marks, int *targets, int nmarks)
{
	U32 at, len, st, d;
	int g, e, ne, m, c, loops, jump, full, j, k;

	at = 0;
	jump = 0;
	for (g = 0; g < ngroups && at + 64 < n; g++) {
		starts[g] = at;
		full = 0;
		if (rnd() % (g == 0 ? 16 : 512) == 0 && at + 33*7 + 64 < n) {
			st = rnd() % 16;
			full = g == 0;
			k = full ? 32 : 32 + rnd() % 2;
			for (j = 0; j < k; j++) {
				p[at++] = 0x90 | st;
				p[at++] = wavesafe ? 36 + rnd() % 49 : rnd() % 128;
				p[at++] = 1 + rnd() % 127;
				at += putvln(p + at, 0x200 + rnd() % 0x200, 1);
			}
		}
		loops = 0;
		if (jump == 1) {
			m = rnd() % nmarks;
			if (targets[m] != g) {
				p[at++] = 0xb0 | rnd() % 16;
				p[at++] = 109;
				p[at++] = marks[m];
			}
			jump = 0;
		} else if (jump == 2) {
			p[at++] = 0xb0 | rnd() % 16;
			p[at++] = 117;
			p[at++] = 64 + rnd() % 64;
			loops = 1;
			jump = 0;
		} else if (rnd() % (g == 0 ? 4 : 32) == 0) {
			k = 1 + rnd() % 4;
			for (j = 0; j < k; j++) {
				p[at++] = 0xb0 | rnd() % 16;
				p[at++] = 116;
				p[at++] = rnd() % 4;
			}
			loops = 1;
			jump = nmarks > 0 && rnd() % 2 ? 1 : 2;
		} else if (!full && !noica && rnd() % 32 == 0) {
			st = rnd() % 3 == 0 ? 8 : rnd() % 2;
			p[at++] = 0xb0 | st;
			p[at++] = 114;
			p[at++] = wavesafe ? rnd() % 4 : rnddata();
			p[at++] = 0xb0 | st;
			p[at++] = 115;
			p[at++] = rnd() % 128;
			full = 1;
		}
		ne = full ? 0 : 1 + rnd() % 3;
		for (e = 0; e < ne && at + 64 < n; e++) {
			st = rnd() % 4 == 0 ? rnd() % 16 : rnd() % 3 == 0 ? 8 : rnd() % 2;
			switch (rnd() % 14) {
			case 0:
			case 1:
			case 2:
			case 3:
				p[at++] = 0x90 | st;
				p[at++] = wavesafe ? 36 + rnd() % 49 : rnddata();
				p[at++] = rnd() % 8 == 0 ? 0 : rnddata();
				d = rnd() % 4 == 0 ? rnd() % 0x4000 : 1 + rnd() % 64;
				if (rnd() % 32 == 0)
					for (j = 0; j < 4; j++)
						p[at++] = 0x80 | (j == 0 ? 0 : rnd() % 128);
				else
					at += putvln(p + at, d, rnd() % 4 == 0 ? 1 + rnd() % 4 : 1);
				break;
			case 4:
			case 5:
			case 6:
				c = rnd() % 8 == 0 ? 7 : rnd() % 8 == 0 ? 116 + rnd() % 2 : controllers[rnd() % nelem(controllers)];
				if (c == 109) {
					m = nmarks > 0 ? rnd() % nmarks : 0;
					if (nmarks == 0 || targets[m] == g || loops)
						c = 7;
					p[at++] = 0xb0 | st;
					p[at++] = c;
					p[at++] = c == 109 ? marks[m] : rnddata();
					break;
				}
				if (c == 116 || c == 117) {
					if (loops)
						c = 1;
					loops = 1;
				}
				if (c == 115 && noica)
					c = 1;
				p[at++] = 0xb0 | st;
				p[at++] = c;
				if (c == 115)
					p[at++] = rnd() % 8 == 0 ? 0 : rnd() % 128;
				else if (c == 6 && wavesafe)
					p[at++] = rnd() % 13;
				else if (c == 114 && wavesafe)
					p[at++] = rnd() % 4;
				else if (c == 107 && rnd() % 2)
					p[at++] = 63 + rnd() % 2;
				else if (c == 116 && rnd() % 2)
					p[at++] = rnd() % 4;
				else if (c == 117) {
					m = rnd() % 8;
					p[at++] = m == 0 ? 63 : m == 1 ? 64 : m == 2 ? rnddata() : 64 + rnd() % 64;
				} else
					p[at++] = rnddata();
				break;
			case 7:
				p[at++] = 0xc0 | st;
				p[at++] = rnddata();
				break;
			case 8:
				p[at++] = 0xe0 | st;
				p[at++] = rnddata();
				p[at++] = rnddata();
				break;
			case 9:
				p[at++] = (rnd() % 3 == 0 ? 0xa0 : rnd() % 2 ? 0x80 : 0xd0) | st;
				p[at++] = wavesafe ? 36 + rnd() % 49 : rnddata();
				if ((p[at - 2] & 0xf0) != 0xd0)
					p[at++] = rnddata();
				break;
			case 10:
				p[at++] = rnd() % 2 ? 0xf0 : 0xf7;
				len = rnd() % 16 == 0 && at + 0x204 + 64 < n ? (rnd() % 2 ? 0x1fe : 0x1fc + rnd() % 8) : rnd() % 17;
				at += putvln(p + at, len, 1 + rnd() % 2);
				rndbytes(p + at, len);
				at += len;
				break;
			case 11:
				p[at++] = 0xff;
				p[at++] = 0x51;
				p[at++] = 3;
				p[at++] = rnd() % 32;
				p[at++] = rnd();
				p[at++] = rnd();
				break;
			case 12:
				p[at++] = 0xff;
				p[at++] = 0x58;
				p[at++] = 4;
				p[at++] = 1 + rnd() % 12;
				p[at++] = rnd() % 8 == 0 ? rnd() % 256 : rnd() % 6;
				p[at++] = rnd();
				p[at++] = rnd();
				break;
			default:
				p[at++] = 0xff;
				p[at++] = rnd() % 30 == 0 ? 0x2f : 1 + rnd() % 8;
				len = p[at - 1] == 0x2f ? 0 : rnd() % 16;
				at += putvln(p + at, len, 1);
				rndbytes(p + at, len);
				at += len;
				break;
			}
		}
		if (g + 1 < ngroups && at + 64 < n)
			p[at++] = full ? 0x7f : rnd() % 8 == 0 ? rnd() % 0x80 : 1 + rnd() % 8;
	}
	p[at++] = 0xff;
	p[at++] = 0x2f;
	p[at++] = 0;
	return at;
}

/*
 * A TIMB chunk at p of k timbres, each bank 0 and patch 0 where zero
 * asks, its length extra more than it holds: it gives its bytes.
 */
static U32
puttimb(uint8_t *p, U32 k, int zero, U32 extra)
{
	U32 i;

	memcpy(p, "TIMB", 4);
	put32be(p + 4, 2 + 2*k + extra);
	put16le(p + 8, k);
	for (i = 0; i < k; i++) {
		p[10 + 2*i] = zero ? 0 : rnd() % 4 == 0 ? rnd() : rnd() % 16;
		p[11 + 2*i] = zero ? 0 : rnd() % 4 == 0 ? rnd() : rnd() % 4;
	}
	return 10 + 2*k;
}

/* a FORM of a type MSS passes over, whose name begins as XMID's, at p: it gives its bytes */
static U32
otherform(uint8_t *p)
{
	memcpy(p, "FORM", 4);
	put32be(p + 4, 10);
	memcpy(p + 8, "XMIA", 4);
	rndbytes(p + 12, 6);
	return 18;
}

/*
 * A random XMIDI file at p, n bytes at most: a FORM XDIR at times, then
 * a CAT XMID of 1 to 3 sequences or a FORM XMID, each its chunks TIMB,
 * RBRN and EVNT, or some, and others MSS passes over, of 64 KB at
 * times, whose names begin as MSS's at times, as do the forms of other
 * types among them. At times the CAT's name differs from MSS's in its
 * last letter, a sequence lacks its EVNT chunk, a chunk's length claims
 * 16 MB more than it holds, a TIMB chunk's timbres are all the test's
 * trap takes, 128 or more of them, a TIMB chunk comes after the EVNT
 * chunk and claims 64 or 128 KB more than it holds, zeros after it to
 * its 512th byte, an RBRN chunk counts below 0, which sends every
 * branch to its first target, its sequence's branches left to the API,
 * or a form ends at its EVNT chunk's first byte. It gives its bytes.
 */
static U32
rndxmidi(uint8_t *p, U32 n)
{
	static const char *junk[] = { "JUNK", "TIMA", "RBRA", "EVNA" };
	static uint8_t ev[Nxmi];
	U32 starts[Ngroups], at, cat, form, len, k, i, ne, big;
	U16 marks[Nmarks];
	int targets[Nmarks], ngroups, nmarks, nseq, cats, s, j, evnt, cut, zero, neg, timb, late;

	at = 0;
	if (rnd() % 4 != 0) {
		memcpy(p, "FORM", 4);
		put32be(p + 4, 14);
		memcpy(p + 8, "XDIRINFO", 8);
		put32be(p + 16, 2);
		put16le(p + 20, 1);
		at = 22;
	}
	if (rnd() % 16 == 0)
		at += otherform(p + at);
	cats = rnd() % 4 != 0;
	nseq = cats ? 1 + rnd() % 3 : 1;
	cat = at;
	if (cats) {
		j = rnd() % 32;
		memcpy(p + at, j == 0 ? "CATA" : j == 1 ? "FORA" : "CAT ", 4);
		memcpy(p + at + 8, "XMID", 4);
		at += 12;
	}
	for (s = 0; s < nseq; s++) {
		if (cats && rnd() % 16 == 0)
			at += otherform(p + at);
		form = at;
		memcpy(p + at, "FORM", 4);
		memcpy(p + at + 8, "XMID", 4);
		at += 12;
		big = rnd() % 16 == 0 ? 1 + rnd() % 3 : 0;
		evnt = rnd() % 32 != 0;
		cut = rnd() % 32 == 0;
		timb = rnd() % 3 != 0;
		late = timb && rnd() % 16 == 0;
		zero = rnd() % 8 == 0;
		k = zero && rnd() % 2 ? 128 + rnd() % 124 : rnd() % 4 == 0 ? rnd() % 252 : rnd() % 12;
		if (at + 10 + 2*k + Nxmi + 64 > n)
			k = 0;
		if (timb && !late)
			at += puttimb(p + at, k, zero, big == 1 ? 0x1000000 : 0);
		if (rnd() % 8 == 0) {
			len = rnd() % 4 == 0 && at + 0x10100 + Nxmi < n ? 0x10006 : 6;
			memcpy(p + at, "JUNK", 4);
			put32be(p + at + 4, len);
			rndbytes(p + at + 8, len);
			at += 8 + len;
		}
		ngroups = 2 + rnd() % (Ngroups - 1);
		nmarks = rnd() % 3 == 0 ? 0 : 1 + rnd() % Nmarks;
		for (j = 0; j < nmarks; j++) {
			marks[j] = rnd() % 4 == 0 ? rnd() : rnd() % 16;
			targets[j] = rnd() % ngroups;
		}
		neg = nmarks > 0 && rnd() % 16 == 0;
		ne = rndevents(ev, Nxmi, starts, ngroups, marks, targets, neg ? 0 : nmarks);
		for (j = 0; j < ngroups && starts[j] < ne; j++)
			;
		ngroups = j;
		if (nmarks > 0) {
			memcpy(p + at, "RBRN", 4);
			put32be(p + at + 4, (2 + 6*nmarks) | (big == 2 ? 0x1000000 : 0));
			put16le(p + at + 8, neg ? 0x8000 | nmarks : nmarks);
			for (j = 0; j < nmarks; j++) {
				put16le(p + at + 10 + 6*j, marks[j]);
				put32le(p + at + 12 + 6*j, targets[j] < ngroups ? starts[targets[j]] : 0);
			}
			at += 10 + 6*nmarks;
		}
		len = at - form - 8 + 1;
		if (evnt) {
			memcpy(p + at, "EVNT", 4);
			put32be(p + at + 4, ne | (big == 3 ? 0x1000000 : 0));
			memcpy(p + at + 8, ev, ne);
			at += 8 + ne;
		}
		if (late && at + 0x200 + 64 <= n) {
			i = at;
			at += puttimb(p + at, k, zero, rnd() % 2 ? 0x10000 : 0x20000);
			memset(p + at, 0, i + 0x200 - at);
			at = i + 0x200;
		}
		if (rnd() % 8 == 0) {
			memcpy(p + at, junk[rnd() % nelem(junk)], 4);
			put32be(p + at + 4, 6);
			rndbytes(p + at + 8, 6);
			at += 14;
		}
		if (!cut || !evnt)
			len = at - form - 8;
		put32be(p + form + 4, len);
	}
	if (cats)
		put32be(p + cat + 4, at - cat - 8);
	return at;
}

/* a MIDI driver's image as both sides install it: an Mdidriver and junk after it, as many bytes on hosts of 32 and 64 bits */
typedef union Midiimage Midiimage;

union Midiimage
{
	Mdidriver	m;
	U8	b[0x200];
};

static Midiimage	mididrv;
static uint32_t	midicfgs;	/* the linear address of the configurations its header lists, in low memory */

/* the strings of the MIDI driver's tables and environment, in low memory */
static const char	*midistrings[] = {
	"MDI_LIB", ".AD", ".OPL", ".ad", ".XMI", "", "MDI_ENV", "MDI_NONE", ".ADX", ".OPL3",
};

/* those of the suffixes of its timbres' files */
static const int	midisuffixes[] = { 1, 1, 2, 3, 3, 4, 5, 8, 9 };

/* the real-mode address of the i'th string of midistrings */
static U32
midistring(int i)
{
	return realaddr(Lowmidi + 64*i);
}

/* the MIDI driver's strings and configurations written in low memory, after lowinit */
static void
midilow(void)
{
	int i;

	for (i = 0; i < (int)nelem(midistrings); i++)
		snprintf(low(Lowmidi + 64*i), 64, "%s", midistrings[i]);
	midicfgs = Lowmidi + 64*nelem(midistrings);
}

/*
 * A random MIDI driver of the test, both sides': its header's ID,
 * version, device, I/O configurations, environment and service rate,
 * its tables' strings, its state table's bytes, the timbres its library
 * holds, its device's port.
 */
static void
rndmididriver(void)
{
	static const char *devs[] = {
		"Tandy 3-voice music", "IBM internal speaker music", "tandy 3-VOICE music", "Roland MPU-401",
		"Tandy 3-voice musi", "Tandy 3-voice music box", "IBM internal speaker musics",
	};
	static const S16 ports[] = { 0x330, 0x220, 0x388, 0x300 };
	VDI_HDR *h;
	IO_PARMS *c;
	int i, n;

	rnddriver((Testimage*)&mididrv, 1);
	h = &mididrv.m.d.hdr;
	h->driver_version = rnd() % 4 == 0 ? 0x111 + rnd() % 2 : rnd() % 2 ? 0x112 + rnd() % 0x100 : 0x100 + rnd() % 0x12;
	snprintf((char*)h->dev_name, sizeof h->dev_name, "%s", devs[rnd() % nelem(devs)]);
	h->service_rate = rnd() % 2 ? 0 : 1 + rnd() % 100;
	n = rnd() % 3 == 0 ? 0 : 1 + rnd() % 3;
	h->num_IO_configurations = n;
	c = low(midicfgs);
	for (i = 0; i < n; i++) {
		c[i].IO = rnd() % 2 ? ports[rnd() % nelem(ports)] : (S16)rnd();
		c[i].IRQ = rnd() % 16;
		c[i].DMA_8_bit = rnd() % 8;
		c[i].DMA_16_bit = rnd() % 8;
		c[i].IO_reserved[0] = rnd() % 3 - 1;
		c[i].IO_reserved[1] = rnd();
		c[i].IO_reserved[2] = rnd() % 2;
		c[i].IO_reserved[3] = 0;
	}
	h->common_IO_configurations = n > 0 ? realaddr(midicfgs) : 0;
	h->environment_string = rnd() % 2 ? midistring(rnd() % 3 ? 6 : 7) : 0;
	mididrv.m.d.call = ourmidicall;
	mididrv.m.d.ddt = NULL;
	mididrv.m.d.dst = NULL;
	mididrv.m.ddt = &testmddt;
	mididrv.m.dst = &testmdst;
	memset(&testmddt, 0, sizeof testmddt);
	testmddt.library_environment = rnd() % 3 == 0 ? 0 : midistring(rnd() % 3 ? 0 : 7);
	testmddt.GTL_suffix = rnd() % 4 == 0 ? 0 : midistring(midisuffixes[rnd() % nelem(midisuffixes)]);
	testmddt.num_voices = rnd();
	memcpy(low(Imagemddt), &testmddt, sizeof testmddt);
	rndbytes(&testmdst, sizeof testmdst);
	memcpy(low(Imagemdst), &testmdst, sizeof testmdst);
	rndbytes(library, sizeof library);
	for (i = 0; i < 256; i++)
		for (n = 0; n < 32; n++)
			library[i][n] |= rnd() % 4 != 0 ? 0xff : 0;
	memset(timbres, 0, sizeof timbres);
	insfail = rnd() % 10 == 0;
	midiport = ports[rnd() % nelem(ports)];
}

/* the preferences of the MIDI driver set on both sides */
static void
midiprefs(void)
{
	S32 p[20];
	int i;

	for (i = 0; i < 20; i++)
		p[i] = AIL_preference[i];
	p[MDI_SERVICE_RATE] = rnd() % 4 == 0 ? 1 + rnd() % 1000 : rnd() % 4 == 0 ? 100 : 30 + rnd() % 200;
	p[MDI_SEQUENCES] = rnd() % 8 == 0 ? rnd() % 2 : 1 + rnd() % Nseqs;
	p[MDI_DEFAULT_VOLUME] = rnd() % 8 == 0 ? (S32)rnd() : rnd() % 3 == 0 ? 127 : (S32)(rnd() % 128);
	p[MDI_QUANT_ADVANCE] = rnd() % 8 == 0 ? (S32)(rnd() % 64) - 8 : (S32)(rnd() % 4);
	p[MDI_ALLOW_LOOP_BRANCHING] = rnd() % 2;
	p[MDI_DEFAULT_BEND_RANGE] = rnd() % 4 == 0 ? (S32)rnd() : (S32)(rnd() % 25);
	p[AIL_SCAN_FOR_HARDWARE] = rnd() % 2;
	p[MDI_DOUBLE_NOTE_OFF] = rnd() % 3 == 0;
	for (i = 0; i < 20; i++) {
		mcall("_AIL_set_preference", 2, i, p[i], 0, 0);
		AIL_set_preference(i, p[i]);
	}
}

/* the I/O parameters a MIDI driver is installed at: the device's, others, or those below 1 */
static void
rndmidiio(IO_PARMS *io)
{
	int i;

	io->IO = rnd() % 4 != 0 ? midiport : rnd() % 3 == 0 ? 0 : rnd() % 2 ? 1 : (S16)rnd();
	io->IRQ = rnd() % 3 == 0 ? 0 : rnd() % 16;
	io->DMA_8_bit = rnd() % 3 == 0 ? -1 : (S16)(rnd() % 8);
	io->DMA_16_bit = rnd() % 3 == 0 ? 0 : rnd() % 8;
	for (i = 0; i < 4; i++)
		io->IO_reserved[i] = rnd() % 3 == 0 ? 0 : rnd() % 2 ? -1 : rnd() % 4 == 0 ? 1 : (S32)rnd();
}

/* the image's and our MIDI drivers, their sequences, after an install */
static void
midiset(uint32_t img, HMDIDRIVER mdi)
{
	imagemdi = img;
	ourmdi = (Xmidi*)mdi;
	imageseqs = img != 0 ? imdilong(0x1c) : 0;
	if (ourmdi == NULL)
		imagemdi = imageseqs = 0;
}

/*
 * The file name of the test's MIDI driver, in memory, at times 20 KB
 * long within a byte, or midisize long, zeros after the driver: MSS
 * takes a driver of .AD files of more than 20 KB for General MIDI's.
 */
static int
midifile(char *name)
{
	Memfile *m;
	U32 n;

	dropmem(name);
	m = makemem(name);
	if (m == NULL)
		return 0;
	free(m->data);
	n = midisize != 0 ? midisize : rnd() % 2 ? 0x4fff + rnd() % 3 : sizeof mididrv;
	m->data = malloc(n);
	if (m->data == NULL) {
		fail("mss: out of memory");
		return 0;
	}
	memset(m->data, 0, n);
	memcpy(m->data, &mididrv, sizeof mididrv);
	m->size = m->cap = n;
	return 1;
}

/*
 * The MIDI driver installed on both sides: from its image at io or
 * NULL, from its file, in the driver directory at times, or through
 * MDI.INI, by how. The driver directory is DRV at times, then empty or
 * a backslash alone at times. It gives 0 where the sides differ.
 */
static int
midiinstall(IO_PARMS *io, int how)
{
	static IO_PARMS aio, cio;
	static uint32_t aout;
	static HMDIDRIVER cout;
	Memfile *m;
	uint32_t a, c, img;
	HMDIDRIVER mdi;
	int nio, k;
	char *name, *dir;

	aio = *io;
	cio = *io;
	aliasrange(ptr32(&aio), (uintptr_t)&cio, sizeof aio);
	alias(ptr32(&aout), (uintptr_t)&cout);
	alias(ptr32(&mididrv), (uintptr_t)&mididrv);
	nio = rnd() % 8 == 0;
	name = rnd() % 8 == 0 ? "MISSING.MDI" : rnd() % 2 ? "TEST.MDI" : "DRV\\TEST.MDI";
	if (how != 0) {
		if (!midifile(rnd() % 2 ? "TEST.MDI" : "DRV\\TEST.MDI"))
			return 0;
		k = rnd() % 8;
		if (k < 4) {
			mcall("_AIL_set_driver_directory", 1, ptr32("DRV"), 0, 0, 0);
			AIL_set_driver_directory("DRV");
		}
		if (k == 2 || k == 3) {
			dir = k == 2 ? "" : "\\";
			mcall("_AIL_set_driver_directory", 1, ptr32(dir), 0, 0, 0);
			AIL_set_driver_directory(dir);
		}
	}
	switch (how) {
	case 0:
		img = mcall("_AIL_install_MDI_driver_image", 3, ptr32(&mididrv), sizeof mididrv, nio ? 0 : ptr32(&aio), 0);
		mdi = AIL_install_MDI_driver_image(&mididrv, sizeof mididrv, nio ? NULL : &cio);
		break;
	case 1:
		img = mcall("_AIL_install_MDI_driver_file", 2, ptr32(name), nio ? 0 : ptr32(&aio), 0, 0);
		mdi = AIL_install_MDI_driver_file(name, nio ? NULL : &cio);
		break;
	default:
		dropmem("MDI.INI");
		if (rnd() % 4 != 0) {
			m = makemem("MDI.INI");
			if (m == NULL)
				return 0;
			mappend(m, "; the test's\r\nDRIVER ");
			mappend(m, name);
			mappend(m, rnd() % 2 ? "\r\nDEVICE Test MIDI\r\nIO_ADDR 330\r\nIRQ 9\n" : "\r\nDEVICE Test MIDI\r\nIO_ADDR 220\n");
		}
		aout = 0;
		cout = NULL;
		a = mcall("_AIL_install_MDI_INI", 1, ptr32(&aout), 0, 0, 0);
		c = AIL_install_MDI_INI(&cout);
		if (!same(&a, &c, 4)) {
			fail("mssmidi: AIL_install_MDI_INI gives %u, want %u", c, a);
			return 0;
		}
		img = aout;
		mdi = cout;
		break;
	}
	a = img != 0;
	c = mdi != NULL;
	if (!same(&a, &c, 4)) {
		fail("mssmidi: the install %d gives %u, want %u", how, c, a);
		return 0;
	}
	midiset(img, mdi);
	return 1;
}

/* the image's sequence i, and ours, NULL past the driver's */
static uint32_t
iseq(int i)
{
	if (imagemdi == 0 || i < 0 || i >= (int)imdilong(0x20))
		return 0;
	return imageseqs + i*Imageseq;
}

static SEQUENCE*
cseq(int i)
{
	if (ourmdi == NULL || i < 0 || i >= ourmdi->n_sequences)
		return NULL;
	return &ourmdi->sequences[i];
}

/*
 * The junk of the allocator in the fields of every sequence past its
 * tag, driver and status, zeroed on both sides. The junk past our last
 * sequence, where its block holds it, stays as the allocator left it,
 * and the status of a sequence past the last one there is set to
 * SEQ_PLAYING, which a loop past the sequences would count. It gives 0
 * where MSS wrote past its sequences.
 */
static int
seqsclear(void)
{
	uint32_t a, k;
	uint8_t *p, *end;
	int i;

	for (i = 0; i < ourmdi->n_sequences; i++) {
		a = iseq(i);
		if (a != 0)
			memset((void*)(uintptr_t)(a + 12), 0, Imageseq - 12);
		memset((uint8_t*)cseq(i) + offsetof(SEQUENCE, TIMB), 0, sizeof(SEQUENCE) - offsetof(SEQUENCE, TIMB));
	}
	p = (uint8_t*)&ourmdi->sequences[ourmdi->n_sequences];
	memcpy(&k, (uint8_t*)ourmdi->sequences - 8, 4);
	end = (uint8_t*)ourmdi->sequences - 4 + (1u << k) - 16;
	for (i = 0; i < 12 && p + i < end; i++)
		if (p[i] != Junk) {
			fail("mss: MSS writes past its %d sequences", ourmdi->n_sequences);
			return 0;
		}
	if (p + 12 <= end) {
		a = SEQ_PLAYING;
		memcpy(p + offsetof(SEQUENCE, status), &a, 4);
	}
	return 1;
}

/*
 * Whether sequence i has events to play: MSS starts a sequence it never
 * initialized, whose events lie at address 8.
 */
static int
playable(int i)
{
	return cseq(i) != NULL && cseq(i)->EVNT != NULL;
}

/* the sequences' ICA arrays set on both sides to the test's, since the assembly reads a NULL one's values from address 0 */
static void
seqica(int i)
{
	mcall("_AIL_register_ICA_array", 2, iseq(i), ptr32(ica[0]), 0, 0);
	AIL_register_ICA_array(cseq(i), ica[1]);
}

/*
 * The channels the API locks locked on both sides until none is left,
 * ours in held, the results folded into *a and *c: it gives how many.
 */
static int
lockall(uint32_t *held, uint32_t *a, uint32_t *c)
{
	uint32_t x, y;
	int n;

	for (n = 0; n < 9; n++) {
		x = mcall("_AIL_lock_channel", 1, imagemdi, 0, 0, 0);
		y = AIL_lock_channel(ourmdi);
		*a = *a * 31 + x;
		*c = *c * 31 + y;
		if (y == 0)
			break;
		held[n] = y;
	}
	return n;
}

/* the n channels of held released on both sides, the last first */
static void
releaseall(uint32_t *held, int n)
{
	while (n-- > 0) {
		mcall("_AIL_release_channel", 2, imagemdi, held[n], 0, 0);
		AIL_release_channel(ourmdi, held[n]);
	}
}

/* the XMIDI files of a round, both sides' alike, their offsets in files */
static int
midifiles(U32 *files)
{
	U32 at, n;
	int i;

	memset(mdata[1], 0, Nmdata + Nmtail);
	at = 0;
	for (i = 0; i < 6 && at + 0x4000 < Nmdata; i++) {
		files[i] = at;
		if (rnd() % 16 == 0) {
			n = 64 + rnd() % 64;
			rndbytes(mdata[1] + at, n);
			if (rnd() % 2)
				memcpy(mdata[1] + at, "FORM", 4), put32be(mdata[1] + at + 4, 16);
		} else
			n = rndxmidi(mdata[1] + at, Nmdata - at - 0x100);
		at += (n + 15) & ~15u;
	}
	memcpy(mdata[0], mdata[1], Nmdata + Nmtail);
	return i;
}

/* the test's callbacks of kind, or NULL at times, for the image and for ours */
static uint32_t
imagecb(U32 kind, int none)
{
	return none ? 0 : imagecbof(kind);
}

/*
 * The services of the sequences, n of them, on both sides: the timer's
 * call, under a call of the API as in the timer's interrupt, where the
 * trace would print the stack's addresses of the requests, or IRQ 0's.
 */
static void
midiserve(int n, int irq)
{
	U32 i;

	for (i = 0; i < (U32)n; i++) {
		if (irq) {
			midion();
			callirq0(sym("L8c312"));
			imageoff();
			msstick();
		} else {
			setsym("L11f920", 1);
			midion();
			callpascal1(sym("L917c0"), imagemdi);
			imageoff();
			setsym("L11f920", 0);
			traceindent = 1;
			reenter = serveagain;
			timercallback[(U32)ourmdi->timer / 4]((U32)(uintptr_t)ourmdi);
			reenter = 0;
			traceindent = 0;
		}
	}
}

/*
 * midiserve's services, at times while the driver's calls hold them,
 * or with our callbacks calling our service again as a timer's
 * interrupt in them would, which turns it away, as the image's would.
 */
static void
midiodd(int n, int irq)
{
	int busy;

	busy = rnd() % 16 == 0;
	serveagain = rnd() % 4 == 0;
	if (busy) {
		if (!replaying)
			*(U32*)(uintptr_t)(imagemdi + 0x18) += 1;
		ourmdi->disable++;
	}
	midiserve(n, irq);
	if (busy) {
		if (!replaying)
			*(U32*)(uintptr_t)(imagemdi + 0x18) -= 1;
		ourmdi->disable--;
	}
	serveagain = 0;
}

/* the MIDI driver uninstalled on both sides */
static void
midiuninstall(void)
{
	mcall("_AIL_uninstall_MDI_driver", 1, imagemdi, 0, 0, 0);
	AIL_uninstall_MDI_driver((HMDIDRIVER)ourmdi);
	imagemdi = imageseqs = 0;
	ourmdi = NULL;
}

/*
 * The MIDI driver's install from its image at io on both sides as it
 * fails: MSS's allocator out of memory at one of the install's
 * allocations, every timer taken, or the digital driver's image given.
 * It gives 0 where the sides differ.
 */
static int
midifail(IO_PARMS *io)
{
	static IO_PARMS aio, cio;
	uint32_t it[16], img, a, c;
	HTIMER t[16];
	HMDIDRIVER mdi;
	int kind, ni, nt;
	S16 rate;

	aio = *io;
	cio = *io;
	aliasrange(ptr32(&aio), (uintptr_t)&cio, sizeof aio);
	alias(ptr32(&mididrv), (uintptr_t)&mididrv);
	kind = rnd() % 3;
	rate = mididrv.m.d.hdr.service_rate;
	ni = nt = 0;
	if (kind == 0)
		setallocfault(1 + rnd() % 4);
	else if (kind == 1) {
		mididrv.m.d.hdr.service_rate = 0;
		while (ni < 16 && (it[ni] = mcall("_AIL_register_timer", 1, 0, 0, 0, 0)) != 0xffffffff)
			mcall("_AIL_set_timer_user", 2, it[ni++], 0, 0, 0);
		while (nt < 16 && (t[nt] = AIL_register_timer(NULL)) != -1)
			AIL_set_timer_user(t[nt++], 0);
	} else {
		rnddigdriver();
		alias(ptr32(&digdrv), (uintptr_t)&digdrv);
	}
	if (kind == 2) {
		img = mcall("_AIL_install_MDI_driver_image", 3, ptr32(&digdrv), sizeof digdrv, ptr32(&aio), 0);
		mdi = AIL_install_MDI_driver_image(&digdrv, sizeof digdrv, &cio);
	} else {
		img = mcall("_AIL_install_MDI_driver_image", 3, ptr32(&mididrv), sizeof mididrv, ptr32(&aio), 0);
		mdi = AIL_install_MDI_driver_image(&mididrv, sizeof mididrv, &cio);
	}
	setallocfault(0);
	while (ni > 0)
		mcall("_AIL_release_timer_handle", 1, it[--ni], 0, 0, 0);
	while (nt > 0)
		AIL_release_timer_handle(t[--nt]);
	mididrv.m.d.hdr.service_rate = rate;
	a = img != 0;
	c = mdi != NULL;
	if (!same(&a, &c, 4)) {
		fail("mssmidi: the failing install %d gives %u, want %u", kind, c, a);
		return 0;
	}
	if (mdi != NULL) {
		midiset(img, mdi);
		midiuninstall();
	}
	return samemidi("mssmidi: the failing install");
}

/* a chunk's name, its big-endian length and its events, at p: it gives the bytes */
static U32
putchunk(uint8_t *p, char *name, U32 len, const uint8_t *ev, U32 n)
{
	memcpy(p, name, 4);
	put32be(p + 4, len);
	memcpy(p + 8, ev, n);
	return 8 + n;
}

/*
 * Sequence i initialized on both sides on a FORM XMID of 16 MB, then on
 * a CAT XMID of 16 MB as its sequences 0 and 1, each a chunk of 16 MB
 * less a byte inside that MSS passes over, then a sequence of other
 * events past it, which MSS leaves out, in a round untraced: a trace
 * would print the files' addresses, and an alias of their 16 MB would
 * take too many of the values a trace prints. It gives 0 where the
 * sides differ.
 */
static int
bigsequence(int i)
{
	static const uint8_t ev[2][6] = {
		{ 0xb0, 7, 100, 0xff, 0x2f, 0 },
		{ 0xc0, 5, 0xff, 0x2f, 0, 0 },
	};
	uint8_t *p;
	uint32_t a, c;
	U32 at, k, n, junk;
	int side;

	junk = 0xffffff;
	for (k = 0; k < 3; k++) {
		for (side = 0; side < 2; side++) {
			p = bigdata[side];
			at = 0;
			if (k == 0) {
				memcpy(p, "FORM", 4);
				put32be(p + 4, 4 + 8 + sizeof ev[0] + 8 + junk);
				memcpy(p + 8, "XMID", 4);
				at = 12;
			} else {
				memcpy(p, "CAT ", 4);
				put32be(p + 4, 4 + 20 + sizeof ev[0] + 8 + junk);
				memcpy(p + 8, "XMID", 4);
				memcpy(p + 12, "FORM", 4);
				put32be(p + 16, 4 + 8 + sizeof ev[0]);
				memcpy(p + 20, "XMID", 4);
				at = 24;
			}
			at += putchunk(p + at, "EVNT", sizeof ev[0], ev[0], sizeof ev[0]);
			at += putchunk(p + at, "JUNK", junk, ev[0], 0) + junk;
			if (k != 0) {
				memcpy(p + at, "FORM", 4);
				put32be(p + at + 4, 4 + 8 + sizeof ev[1]);
				memcpy(p + at + 8, "XMID", 4);
				at += 12;
			}
			putchunk(p + at, "EVNT", sizeof ev[1], ev[1], sizeof ev[1]);
		}
		n = k == 2;
		a = mcall("_AIL_init_sequence", 3, iseq(i), ptr32(bigdata[0]), n, 0);
		c = AIL_init_sequence(cseq(i), bigdata[1], n);
		if (!same(&a, &c, 4) || !samemidi("mssmidi: AIL_init_sequence of 16 MB")) {
			fail("mssmidi: AIL_init_sequence of the file of 16 MB %u gives %u, want %u", k, c, a);
			return 0;
		}
	}
	seqica(i);
	return 1;
}

/*
 * The MIDI driver installed on both sides, from its image, its file or
 * MDI.INI, after an install that fails at times, its device and tables
 * random, a file of 20 KB for .AD timbres in a round in four, port 1
 * given and named by the environment in a round in eight, the scan for
 * the hardware off, its sequences initialized on random XMIDI files, at
 * times in the timers' interrupt, and played by its service, which the
 * driver's calls hold at times, their channels, volumes, tempos, loops,
 * branches, callbacks and timbres set, messages and system exclusive
 * messages sent, at times traced, every field of the driver and its
 * sequences, its requests and the callbacks' calls compared after each
 * call. The API and the sequences lock and release channels, beside
 * each other at times: the API takes every channel or none as a
 * sequence locks one, every channel as it stops, beside a lock of 63,
 * or as it resumes, at times. A sequence stops with an indirect
 * controller's prefix left at times, and takes a volume of 128 over a
 * channel's of 127. The channels, user data and prefixes stay within
 * the assembly's tables.
 */
static void
mssmiditest(void)
{
	static S32 apos[2], cpos[2];
	static U8 sysex[2][600];
	static char libdir[160], envport[8];
	IO_PARMS io;
	U32 files[6], none, kind;
	uint32_t a, c, x, y, z, w, locked, held[9];
	int k, op, i, n, nfiles, traced, round, j;

	pcinit();
	redbookinit();
	dosreal = 1;
	countsreset();
	allocinit();
	setsym("Ld10f2", datasel());
	setsym("Ld10d6", addr(oldirq0));
	if (mdata[0] == NULL) {
		mdata[0] = lowalloc(Nmdata + Nmtail);
		mdata[1] = lowalloc(Nmdata + Nmtail);
		ica[0] = lowalloc(Ica);
		ica[1] = lowalloc(Ica);
		memset(mdata[0], 0, Nmdata + Nmtail);
		memset(mdata[1], 0, Nmdata + Nmtail);
	}
	if (bigdata[0] == NULL) {
		bigdata[0] = lowalloc(Nbig);
		bigdata[1] = lowalloc(Nbig);
	}
	imagemdi = imageseqs = 0;
	ourmdi = NULL;
	nfiles = 0;
	traced = 0;
	locked = 0;
	for (k = 0; k < 6000; k++) {
		if (k % 150 == 0) {
			if (k != 0) {
				if (ourmdi != NULL)
					midiuninstall();
				if (!sametimers("mssmidi: AIL_uninstall_MDI_driver"))
					return;
				if (traced && !sameapi("mssmidi: AIL_uninstall_MDI_driver", "trace0", "trace"))
					return;
				stopboth();
				if (!samemidi("mssmidi: AIL_shutdown"))
					return;
			}
			round = k / 150;
			traced = round % 3 == 1;
			startboth(traced);
			midilow();
			envnames[1] = "MDI_LIB";
			memset(libdir, 0, sizeof libdir);
			w = rnd() % 4 == 0 ? 144 : 126 + rnd() % 4;
			for (j = 0; j < (int)w; j++)
				libdir[j] = "0123456789abcdefghijklmnopqrstuvwxyz"[j % 36];
			x = rnd() % 4;
			envvalues[1] = x == 0 ? NULL : x == 1 ? "C:\\SOUND\\LIB\\" : x == 2 ? "" : libdir;
			envnames[2] = "MDI_ENV";
			envvalues[2] = rnd() % 3 == 0 ? "x" : rnd() % 2 ? "330" : "";
			aliason();
			renumber();
			ncalls[0] = ncalls[1] = 0;
			nmcalls[0] = nmcalls[1] = 0;
			nmcb[0] = nmcb[1] = 0;
			midiprefs();
			rndmididriver();
			if (rnd() % 2) {
				snprintf(envport, sizeof envport, "%X", (U16)midiport);
				envvalues[2] = envport;
			}
			rndmidiio(&io);
			if (round % 8 == 4) {
				io.IO = 1;
				envvalues[2] = "1";
				mididrv.m.d.hdr.environment_string = midistring(6);
				mcall("_AIL_set_preference", 2, AIL_SCAN_FOR_HARDWARE, 0, 0, 0);
				AIL_set_preference(AIL_SCAN_FOR_HARDWARE, 0);
			}
			midisize = round % 8 == 2 || round % 8 == 3 ? 0x5000 : 0;
			if (midisize != 0) {
				testmddt.GTL_suffix = midistring(1);
				memcpy(low(Imagemddt), &testmddt, sizeof testmddt);
			}
			strcpy(gtlprefix, rnd() % 2 ? "FATMAN" : "C:\\TIMB\\SAMPLE");
			strcpy((char*)sym("Ld1b98"), gtlprefix);
			nfiles = midifiles(files);
			rndbytes(ica[1], Ica);
			memcpy(ica[0], ica[1], Ica);
			if (round % 4 == 1 && !midifail(&io))
				return;
			x = midiinstall(&io, round % 4 == 3 ? 2 : round % 4 == 2 ? 1 : 0);
			midisize = 0;
			if (!x || !samemidi("mssmidi: the install"))
				return;
			if (ourmdi == NULL) {
				insfail = 0;
				io.IO = midiport;
				if (!midiinstall(&io, 0) || !samemidi("mssmidi: the second install"))
					return;
			}
			if (ourmdi != NULL && !seqsclear())
				return;
			if (traced) {
				if (!sameapi("mssmidi: the install", "trace0", "trace"))
					return;
				if (ourmdi != NULL) {
					alias(imagemdi, (uintptr_t)ourmdi);
					aliasarray(imageseqs, Imageseq, (uintptr_t)ourmdi->sequences, sizeof(SEQUENCE), ourmdi->n_sequences);
				}
				aliasrange(ptr32(mdata[0]), (uintptr_t)mdata[1], Nmdata + Nmtail);
				aliasrange(ptr32(ica[0]), (uintptr_t)ica[1], Ica);
				aliasrange(ptr32(apos), (uintptr_t)cpos, sizeof apos);
				aliasrange(ptr32(sysex[0]), (uintptr_t)sysex[1], sizeof sysex[0]);
				for (kind = Cbprefix; kind <= Cbtimbre; kind++)
					alias(imagecbof(kind), kind == Cbprefix ? (uintptr_t)ourprefix : kind == Cbtrigger ? (uintptr_t)ourtrigger
						: kind == Cbbeat ? (uintptr_t)ourbeat : kind == Cbeos ? (uintptr_t)ourseqeos
						: kind == Cbevent ? (uintptr_t)ourevent : (uintptr_t)ourtimbre);
				tracereset();
			}
			if (round % 8 == 0 && !traced && ourmdi != NULL && ourmdi->n_sequences > 0 && !bigsequence(0))
				return;
		}
		if (ourmdi == NULL) {
			k += 149 - k % 150;
			continue;
		}
		nmcalls[0] = nmcalls[1] = 0;
		nmcb[0] = nmcb[1] = 0;
		n = ourmdi->n_sequences;
		i = n > 0 ? (int)(rnd() % n) : 0;
		if (rnd() % 32 == 0)
			i = -1;
		op = rnd() % 49;
		a = c = 0;
		none = rnd() % 4 == 0;
		switch (op) {
		case 0:
			x = mcall("_AIL_allocate_sequence_handle", 1, imagemdi, 0, 0, 0);
			a = seqnum(0, x);
			c = seqnum(1, (uintptr_t)AIL_allocate_sequence_handle((HMDIDRIVER)ourmdi));
			break;
		case 1:
			mcall("_AIL_release_sequence_handle", 1, iseq(i), 0, 0, 0);
			AIL_release_sequence_handle(cseq(i));
			break;
		case 2:
		case 3:
		case 4:
			j = nfiles > 0 ? (int)(rnd() % nfiles) : 0;
			x = rnd() % 4 == 0 ? rnd() % 6 - 1 : 0;
			if (rnd() % 16 == 0)
				x = rnd();
			y = rnd() % 8 == 0;
			setsym("Ld10ea", y);
			timerdepth = y;
			a = mcall("_AIL_init_sequence", 3, iseq(i), ptr32(mdata[0] + files[j]), x, 0);
			c = AIL_init_sequence(cseq(i), mdata[1] + files[j], x);
			setsym("Ld10ea", 0);
			timerdepth = 0;
			if (i < 0 || i >= n)
				break;
			if (rnd() % 8 == 0 && !samemidi("mssmidi: AIL_init_sequence"))
				return;
			seqica(i);
			if (c == 0)
				break;
			x = rnd();
			mcall("_AIL_register_prefix_callback", 2, iseq(i), imagecb(Cbprefix, x & 1), 0, 0);
			AIL_register_prefix_callback(cseq(i), x & 1 ? NULL : ourprefix);
			mcall("_AIL_register_trigger_callback", 2, iseq(i), imagecb(Cbtrigger, x & 2), 0, 0);
			AIL_register_trigger_callback(cseq(i), x & 2 ? NULL : ourtrigger);
			mcall("_AIL_register_beat_callback", 2, iseq(i), imagecb(Cbbeat, x & 4), 0, 0);
			AIL_register_beat_callback(cseq(i), x & 4 ? NULL : ourbeat);
			mcall("_AIL_register_sequence_callback", 2, iseq(i), imagecb(Cbeos, x & 8), 0, 0);
			AIL_register_sequence_callback(cseq(i), x & 8 ? NULL : ourseqeos);
			if (x & 0x30) {
				mcall("_AIL_start_sequence", 1, iseq(i), 0, 0, 0);
				AIL_start_sequence(cseq(i));
			}
			break;
		case 5:
		case 6:
			if (!playable(i))
				break;
			mcall("_AIL_start_sequence", 1, iseq(i), 0, 0, 0);
			AIL_start_sequence(cseq(i));
			break;
		case 7:
			mcall("_AIL_stop_sequence", 1, iseq(i), 0, 0, 0);
			AIL_stop_sequence(cseq(i));
			break;
		case 8:
			mcall("_AIL_resume_sequence", 1, iseq(i), 0, 0, 0);
			AIL_resume_sequence(cseq(i));
			break;
		case 9:
			mcall("_AIL_end_sequence", 1, iseq(i), 0, 0, 0);
			AIL_end_sequence(cseq(i));
			break;
		case 10:
			x = rnd() % 8 == 0 ? 128 : rnd() % 4 == 0 ? rnd() % 400 - 100 : rnd() % 128;
			if (rnd() % 4 == 0 && cseq(i) != NULL)
				x = cseq(i)->volume;
			y = rnd() % 2 ? 0 : rnd() % 4 == 0 ? rnd() % 20000 - 1000 : rnd() % 3000;
			if (x == 128 && cseq(i) != NULL && rnd() % 2) {
				mcall("_AIL_set_XMIDI_master_volume", 2, imagemdi, 127, 0, 0);
				AIL_set_XMIDI_master_volume(ourmdi, 127);
				z = rnd() % 16;
				mcall5("_AIL_send_channel_voice_message", 5, 0, iseq(i), 0xb0 | z, 7, 127);
				AIL_send_channel_voice_message(NULL, cseq(i), 0xb0 | z, 7, 127);
				y = 0;
			}
			mcall("_AIL_set_sequence_volume", 3, iseq(i), x, y, 0);
			AIL_set_sequence_volume(cseq(i), x, y);
			break;
		case 11:
			x = rnd() % 4 == 0 ? rnd() % 1000 : 50 + rnd() % 150;
			y = rnd() % 2 ? 0 : rnd() % 4 == 0 ? rnd() % 20000 - 1000 : rnd() % 3000;
			mcall("_AIL_set_sequence_tempo", 3, iseq(i), x, y, 0);
			AIL_set_sequence_tempo(cseq(i), x, y);
			break;
		case 12:
			x = rnd() % 4 == 0 ? (uint32_t)-1 : rnd() % 4;
			mcall("_AIL_set_sequence_loop_count", 2, iseq(i), x, 0, 0);
			AIL_set_sequence_loop_count(cseq(i), x);
			break;
		case 13:
			a = mcall("_AIL_sequence_status", 1, iseq(i), 0, 0, 0);
			c = AIL_sequence_status(cseq(i));
			a = a * 31 + mcall("_AIL_sequence_tempo", 1, iseq(i), 0, 0, 0);
			c = c * 31 + AIL_sequence_tempo(cseq(i));
			a = a * 31 + mcall("_AIL_sequence_volume", 1, iseq(i), 0, 0, 0);
			c = c * 31 + AIL_sequence_volume(cseq(i));
			a = a * 31 + mcall("_AIL_sequence_loop_count", 1, iseq(i), 0, 0, 0);
			c = c * 31 + AIL_sequence_loop_count(cseq(i));
			break;
		case 14:
			x = rnd() % 4 == 0 ? rnd() % 400 - 100 : rnd() % 3 == 0 ? 127 : rnd() % 128;
			mcall("_AIL_set_XMIDI_master_volume", 2, imagemdi, x, 0, 0);
			AIL_set_XMIDI_master_volume(ourmdi, x);
			a = mcall("_AIL_XMIDI_master_volume", 1, imagemdi, 0, 0, 0);
			c = AIL_XMIDI_master_volume(ourmdi);
			break;
		case 15:
			x = rnd() % 4 == 0 ? rnd() : rnd() % 4;
			y = rnd() % 4 == 0 ? rnd() : rnd() % 16;
			a = mcall("_AIL_install_timbre", 3, imagemdi, x, y, 0);
			c = AIL_install_timbre(ourmdi, x, y);
			break;
		case 16:
			x = rnd() % 4 == 0 ? rnd() : rnd() % 4;
			y = rnd() % 4 == 0 ? rnd() : rnd() % 16;
			z = rnd() % 3;
			if (z == 0) {
				mcall("_AIL_protect_timbre", 3, imagemdi, x, y, 0);
				AIL_protect_timbre(ourmdi, x, y);
			} else if (z == 1) {
				mcall("_AIL_unprotect_timbre", 3, imagemdi, x, y, 0);
				AIL_unprotect_timbre(ourmdi, x, y);
			} else {
				a = mcall("_AIL_timbre_status", 3, imagemdi, x, y, 0);
				c = AIL_timbre_status(ourmdi, x, y);
			}
			break;
		case 17:
			a = mcall("_AIL_lock_channel", 1, imagemdi, 0, 0, 0);
			c = AIL_lock_channel(ourmdi);
			locked = c;
			break;
		case 18:
			x = locked != 0 && rnd() % 4 != 0 ? locked : 1 + rnd() % 16;
			mcall("_AIL_release_channel", 2, imagemdi, x, 0, 0);
			AIL_release_channel(ourmdi, x);
			break;
		case 19:
			x = 1 + rnd() % 16;
			y = 1 + rnd() % 16;
			mcall("_AIL_map_sequence_channel", 3, iseq(i), x, y, 0);
			AIL_map_sequence_channel(cseq(i), x, y);
			break;
		case 20:
			x = rnd() % 2 == 0 ? 1 + rnd() % 16 : rnd() % 3 == 0 ? 9 : 1 + rnd() % 2;
			y = rnd() % 4 == 0 ? rnd() % 20 : x;
			z = controllers[rnd() % nelem(controllers)];
			a = mcall("_AIL_true_sequence_channel", 2, iseq(i), x, 0, 0);
			c = AIL_true_sequence_channel(cseq(i), x);
			a = a * 31 + mcall("_AIL_channel_notes", 2, iseq(i), y, 0, 0);
			c = c * 31 + AIL_channel_notes(cseq(i), y);
			a = a * 31 + mcall("_AIL_controller_value", 3, iseq(i), x, z, 0);
			c = c * 31 + AIL_controller_value(cseq(i), x, z);
			break;
		case 21:
			kind = Cbprefix + rnd() % 4;
			x = imagecb(kind, none);
			switch (kind) {
			case Cbprefix:
				a = mcbnum(0, mcall("_AIL_register_prefix_callback", 2, iseq(i), x, 0, 0));
				c = mcbnum(1, (uintptr_t)AIL_register_prefix_callback(cseq(i), none ? NULL : ourprefix));
				break;
			case Cbtrigger:
				a = mcbnum(0, mcall("_AIL_register_trigger_callback", 2, iseq(i), x, 0, 0));
				c = mcbnum(1, (uintptr_t)AIL_register_trigger_callback(cseq(i), none ? NULL : ourtrigger));
				break;
			case Cbbeat:
				a = mcbnum(0, mcall("_AIL_register_beat_callback", 2, iseq(i), x, 0, 0));
				c = mcbnum(1, (uintptr_t)AIL_register_beat_callback(cseq(i), none ? NULL : ourbeat));
				break;
			default:
				a = mcbnum(0, mcall("_AIL_register_sequence_callback", 2, iseq(i), x, 0, 0));
				c = mcbnum(1, (uintptr_t)AIL_register_sequence_callback(cseq(i), none ? NULL : ourseqeos));
				break;
			}
			break;
		case 22:
			if (rnd() % 2) {
				a = mcbnum(0, mcall("_AIL_register_event_callback", 2, imagemdi, imagecb(Cbevent, none), 0, 0));
				c = mcbnum(1, (uintptr_t)AIL_register_event_callback(ourmdi, none ? NULL : ourevent));
			} else {
				a = mcbnum(0, mcall("_AIL_register_timbre_callback", 2, imagemdi, imagecb(Cbtimbre, none), 0, 0));
				c = mcbnum(1, (uintptr_t)AIL_register_timbre_callback(ourmdi, none ? NULL : ourtimbre));
			}
			break;
		case 23:
			x = rnd() % 16;
			y = rnd();
			mcall("_AIL_set_sequence_user_data", 3, iseq(i), x, y, 0);
			AIL_set_sequence_user_data(cseq(i), x, y);
			if (rnd() % 2)
				x = rnd() % 16;
			a = mcall("_AIL_sequence_user_data", 2, iseq(i), x, 0, 0);
			c = AIL_sequence_user_data(cseq(i), x);
			break;
		case 24:
			if (i >= 0 && i < n)
				seqica(i);
			break;
		case 25:
			x = rnd() % 4 == 0 ? rnd() : rnd() % 16;
			mcall("_AIL_branch_index", 2, iseq(i), x, 0, 0);
			AIL_branch_index(cseq(i), x);
			break;
		case 26:
			apos[0] = apos[1] = cpos[0] = cpos[1] = -7;
			x = traced ? 0 : rnd() % 4;
			mcall("_AIL_sequence_position", 3, iseq(i), x & 1 ? 0 : ptr32(&apos[0]), x & 2 ? 0 : ptr32(&apos[1]), 0);
			AIL_sequence_position(cseq(i), x & 1 ? NULL : &cpos[0], x & 2 ? NULL : &cpos[1]);
			a = apos[0] * 31 + apos[1];
			c = cpos[0] * 31 + cpos[1];
			break;
		case 27:
		case 28:
		case 29:
			x = rnd() % 4;
			y = rnd() % 4 == 0 ? rnd() % 256 : 0x80 + rnd() % 0x70;
			z = rnd() % 2 ? controllers[rnd() % nelem(controllers)] : rnddata();
			if ((y & 0xf0) == 0xb0 && rnd() % 4 == 0)
				z = 7;
			w = rnddata();
			if (rnd() % 16 == 0 || (z == 7 && rnd() % 4 == 0))
				w = traced ? rnd() % 0x10000 : rnd();
			if ((y & 0xf0) == 0xb0 && z == 115)
				w = rnd() % Ica;
			if ((x & 2) && (y & 0xf0) == 0xb0 && z == 115 && (cseq(i) == NULL || cseq(i)->ICA == NULL))
				z = 1;
			if (rnd() % 8 == 0) {
				x = rnd() % 2 ? 1 : 2 + rnd() % 2;
				y = 0xb0 | rnd() % 16;
				z = 7;
				w = rnd() % 2 == 0 ? 127 + rnd() % 3 : traced ? rnd() % 0x10000 : rnd();
			}
			mcall5("_AIL_send_channel_voice_message", 5, x & 1 ? imagemdi : 0, x & 2 ? iseq(i) : 0, y, z, w);
			AIL_send_channel_voice_message(x & 1 ? ourmdi : NULL, x & 2 ? cseq(i) : NULL, y, z, w);
			break;
		case 30:
			x = rnd() % 4 == 0 ? 300 + rnd() % 300 : rnd() % 64;
			sysex[1][0] = rnd() % 2 ? 0xf0 : 0xf7;
			y = 1 + putvln(sysex[1] + 1, x, 1 + rnd() % 2);
			rndbytes(sysex[1] + y, sizeof sysex[1] - y);
			memcpy(sysex[0], sysex[1], sizeof sysex[0]);
			mcall("_AIL_send_sysex_message", 2, imagemdi, ptr32(sysex[0]), 0, 0);
			AIL_send_sysex_message(ourmdi, sysex[1]);
			break;
		case 31:
			a = mcall("_AIL_active_sequence_count", 1, imagemdi, 0, 0, 0);
			c = AIL_active_sequence_count(ourmdi);
			a = a * 31 + mcall("_AIL_MDI_driver_type", 1, imagemdi, 0, 0, 0);
			c = c * 31 + AIL_MDI_driver_type((HMDIDRIVER)ourmdi);
			break;
		case 33:
			setsym("L11f920", 1);
			traceindent = 1;
			if (rnd() % 2) {
				x = rnd() % 4 != 0 ? rnd() % 64 : rnd() % 2 ? 0x1ff + rnd() % 3 : rnd() % 2 ? 0x201 : 0x200 + rnd() % 64;
				rndbytes(sysex[1], sizeof sysex[1]);
				memcpy(sysex[0], sysex[1], sizeof sysex[0]);
				mcall("L92e00", 3, imagemdi, ptr32(sysex[0]), x, 0);
				xmisysex(ourmdi, sysex[1], x);
			} else if (playable(i)) {
				mcall("L91fc0", 1, iseq(i), 0, 0, 0);
				xmirewind(cseq(i));
			}
			setsym("L11f920", 0);
			traceindent = 0;
			break;
		case 32:
			memset(sysex[1], 0, sizeof sysex[1]);
			x = rnd() % 4;
			if (x == 0)
				strcpy((char*)sysex[1], "SAMPLE");
			else if (x == 1)
				strcpy((char*)sysex[1], "C:\\GTL\\FAT.MAN");
			else if (x == 2)
				strcpy((char*)sysex[1], "D:\\SOUND\\");
			else {
				w = rnd() % 2 ? 2 : 1 + rnd() % 100;
				for (y = 0; y < w; y++)
					sysex[1][y] = "AB.\\x"[rnd() % 5];
			}
			memcpy(sysex[0], sysex[1], sizeof sysex[0]);
			mcall("_AIL_set_GTL_filename_prefix", 1, ptr32(sysex[0]), 0, 0, 0);
			AIL_set_GTL_filename_prefix((char*)sysex[1]);
			break;
		case 36:
			for (j = 0; j < 9; j++) {
				x = mcall("_AIL_lock_channel", 1, imagemdi, 0, 0, 0);
				y = AIL_lock_channel(ourmdi);
				a = a * 31 + x;
				c = c * 31 + y;
				if (y == 0)
					break;
				held[j] = y;
			}
			while (j-- > 0)
				if (rnd() % 4 != 0) {
					mcall("_AIL_release_channel", 2, imagemdi, held[j], 0, 0);
					AIL_release_channel(ourmdi, held[j]);
				}
			break;
		case 35:
			if (cseq(i) == NULL || cseq(i)->status == SEQ_FREE)
				break;
			for (j = 1; j < 9; j++)
				for (n = -2; n < (int)nelem(logs); n++) {
					if (rnd() % 4 == 0)
						continue;
					y = (n == -2 ? 0xc0 : n == -1 ? 0xe0 : 0xb0) | j;
					z = n < 0 ? rnddata() : logs[n];
					w = rnddata();
					mcall5("_AIL_send_channel_voice_message", 5, 0, iseq(i), y, z, w);
					AIL_send_channel_voice_message(NULL, cseq(i), y, z, w);
				}
			a = mcall("_AIL_lock_channel", 1, imagemdi, 0, 0, 0);
			c = AIL_lock_channel(ourmdi);
			locked = c;
			for (j = 1; j < 9; j++) {
				z = rnd() % 2 ? 111 : cseq(i)->ICA != NULL ? 115 : 7;
				w = rnddata() & 0x7f;
				mcall5("_AIL_send_channel_voice_message", 5, 0, iseq(i), 0xb0 | j, z, w);
				AIL_send_channel_voice_message(NULL, cseq(i), 0xb0 | j, z, w);
			}
			if (c != 0 && rnd() % 4 != 0) {
				mcall("_AIL_release_channel", 2, imagemdi, c, 0, 0);
				AIL_release_channel(ourmdi, c);
			}
			break;
		case 34:
			x = rnd() % 3;
			y = x == 0 ? 0xf1 + rnd() % 14 : x == 1 ? 0xc0 | rnd() % 32 : rnd() % 2 ? 0x80 | rnd() % 64 : 0xe0 | rnd() % 16;
			z = 0x1fc + rnd() % (x == 0 ? 3 : 4);
			w = 1 + rnd() % 3;
			rndbytes(testmdst.MIDI_data, sizeof testmdst.MIDI_data);
			if (!replaying) {
				memcpy(low(Imagemdst + 256), testmdst.MIDI_data, sizeof testmdst.MIDI_data);
				*(U32*)(uintptr_t)(imagemdi + 0x1ac) = w;
				*(U32*)(uintptr_t)(imagemdi + 0x1b0) = z;
			}
			ourmdi->message_count = w;
			ourmdi->offset = z;
			x = rnd() % 128;
			w = rnd() % 128;
			mcall5("_AIL_send_channel_voice_message", 5, imagemdi, 0, y, x, w);
			AIL_send_channel_voice_message(ourmdi, NULL, y, x, w);
			break;
		case 37:
			if (!playable(i) || cseq(i)->status != SEQ_PLAYING)
				break;
			for (x = 0; x < 32; x++)
				if (cseq(i)->note_chan[x] != -1)
					break;
			j = rnd() % 4 == 0 ? 15 : x < 32 && rnd() % 4 != 0 ? cseq(i)->note_chan[x] : (int)(rnd() % 16);
			w = rnd() % 2 == 0 ? 63 + rnd() % 3 : rnd() % 4 == 0 ? rnddata() : 64 + rnd() % 64;
			n = 0;
			x = rnd() % 8;
			if (x == 0)
				for (y = 2; y <= 9; y++) {
					mcall("_AIL_release_channel", 2, imagemdi, y, 0, 0);
					AIL_release_channel(ourmdi, y);
				}
			else if (x == 1)
				n = lockall(held, &a, &c);
			mcall5("_AIL_send_channel_voice_message", 5, 0, iseq(i), 0xb0 | j, 110, w);
			AIL_send_channel_voice_message(NULL, cseq(i), 0xb0 | j, 110, w);
			releaseall(held, n);
			z = rnd() % 2 == 0 ? 0 : 1 + rnd() % 2;
			if (z == 0) {
				y = rnd() % 5;
				if (y == 4) {
					seqica(i);
					w = rnd() % 4;
					mcall5("_AIL_send_channel_voice_message", 5, 0, iseq(i), 0xb0 | j, 114, w);
					AIL_send_channel_voice_message(NULL, cseq(i), 0xb0 | j, 114, w);
					w = rnd() % 128;
					mcall5("_AIL_send_channel_voice_message", 5, 0, iseq(i), 0xb0 | j, 115, w);
					AIL_send_channel_voice_message(NULL, cseq(i), 0xb0 | j, 115, w);
				} else if (y != 0) {
					y = y == 1 ? 64 : y == 2 ? 111 : 112;
					w = 63 + rnd() % 2;
					mcall5("_AIL_send_channel_voice_message", 5, 0, iseq(i), 0xb0 | j, y, w);
					AIL_send_channel_voice_message(NULL, cseq(i), 0xb0 | j, y, w);
				}
				x = rnd() % 4;
				if (x == 0) {
					y = 1 + rnd() % 8;
					mcall5("_AIL_send_channel_voice_message", 5, 0, iseq(i), 0xb0 | y, 110, 63);
					AIL_send_channel_voice_message(NULL, cseq(i), 0xb0 | y, 110, 63);
				}
				n = x <= 1 ? lockall(held, &a, &c) : 0;
				mcall("_AIL_stop_sequence", 1, iseq(i), 0, 0, 0);
				AIL_stop_sequence(cseq(i));
				if (!samemidi("mssmidi: AIL_stop_sequence"))
					return;
				if (n == 0 && rnd() % 3 == 0)
					n = lockall(held, &a, &c);
				mcall("_AIL_resume_sequence", 1, iseq(i), 0, 0, 0);
				AIL_resume_sequence(cseq(i));
				releaseall(held, n);
			} else if (z == 1) {
				w = rnd() % 64;
				mcall5("_AIL_send_channel_voice_message", 5, 0, iseq(i), 0xb0 | j, 110, w);
				AIL_send_channel_voice_message(NULL, cseq(i), 0xb0 | j, 110, w);
			}
			break;
		case 38:
			if (!playable(i) || cseq(i)->status != SEQ_PLAYING)
				break;
			for (j = 0; j < 9; j++) {
				x = mcall("_AIL_lock_channel", 1, imagemdi, 0, 0, 0);
				y = AIL_lock_channel(ourmdi);
				a = a * 31 + x;
				c = c * 31 + y;
				if (y == 0)
					break;
				held[j] = y;
			}
			if (j == 0)
				break;
			n = rnd() % j;
			mcall("_AIL_release_channel", 2, imagemdi, held[n], 0, 0);
			AIL_release_channel(ourmdi, held[n]);
			w = rnd() % 2 ? 0 : 9 + rnd() % 7;
			mcall5("_AIL_send_channel_voice_message", 5, 0, iseq(i), 0xb0 | w, 110, 127);
			AIL_send_channel_voice_message(NULL, cseq(i), 0xb0 | w, 110, 127);
			x = 1 + rnd() % 16;
			y = rnd() % 2 ? held[n] - 1 : held[n] + 1;
			mcall("_AIL_map_sequence_channel", 3, iseq(i), x, y, 0);
			AIL_map_sequence_channel(cseq(i), x, y);
			while (j-- > 0)
				if (j != n) {
					mcall("_AIL_release_channel", 2, imagemdi, held[j], 0, 0);
					AIL_release_channel(ourmdi, held[j]);
				}
			break;
		default:
			midiodd(1 + rnd() % 32, op == 44);
			break;
		}
		if (!same(&a, &c, 4)) {
			fail("mssmidi: operation %d on sequence %d gives %#x, want %#x", op, i, c, a);
			return;
		}
		if (!samemidi("mssmidi") || !sametimers("mssmidi") || (traced && !sameapi("mssmidi", "trace0", "trace"))) {
			fail("mssmidi: after operation %d on sequence %d", op, i);
			return;
		}
	}
	if (ourmdi != NULL)
		midiuninstall();
	stopboth();
}

typedef struct Wstate Wstate;

/* a wave synthesizer as both sides hold it, its addresses as offsets into the side's data or as numbers */
struct Wstate
{
	U32	present;
	U32	mdi;
	U32	dig;
	U32	library;
	U32	traps[2];
	S32	controls[18*16];
	U32	wave[16];
	U32	S[16];	/* samples by number, from 1 */
	S32	n_voices;
	S32	voice[6][16];	/* chan, note, root, rate, vel and time */
	U32	event;
};

static uint32_t	imagews;	/* the image's synthesizer */
static HWAVESYNTH	ourws;

/* the number of side k's sample at S, from 1, 0 for NULL, 0xff for another */
static U32
samplenum(int k, uintptr_t S)
{
	uintptr_t first, size;
	U32 n;

	if (S == 0)
		return 0;
	if (k == 0) {
		first = imagesamples;
		size = Imagesample;
		n = imagedig != 0 ? *(U32*)(uintptr_t)(imagedig + 0x64) : 0;
	} else {
		first = ourdig != NULL ? (uintptr_t)ourdig->samples : 0;
		size = sizeof(SAMPLE);
		n = ourdig != NULL ? (U32)ourdig->n_samples : 0;
	}
	if (first == 0 || S < first || (S - first) % size != 0 || (S - first) / size >= n)
		return 0xff;
	return (U32)((S - first) / size) + 1;
}

static void
getwstate(Wstate *a, Wstate *c)
{
	U32 v[0x69c/4];
	int i, j;

	memset(a, 0, sizeof *a);
	memset(c, 0, sizeof *c);
	if (imagews != 0) {
		memcpy(v, (void*)(uintptr_t)imagews, sizeof v);
		a->present = 1;
		a->mdi = mdinum(0, v[0]);
		a->dig = v[1] == imagedig;
		a->library = moff(0, v[2]);
		a->traps[0] = mcbnum(0, v[3]);
		a->traps[1] = mcbnum(0, v[4]);
		memcpy(a->controls, &v[5], sizeof a->controls);
		for (i = 0; i < 16; i++) {
			a->wave[i] = moff(0, v[0x125 + i]);
			a->S[i] = samplenum(0, v[0x135 + i]);
		}
		a->n_voices = v[0x145];
		for (j = 0; j < 6; j++)
			for (i = 0; i < 16; i++)
				a->voice[j][i] = v[0x146 + 16*j + i];
		a->event = v[0x1a6];
	}
	if (ourws != NULL) {
		c->present = 1;
		c->mdi = mdinum(1, (uintptr_t)ourws->mdi);
		c->dig = ourws->dig == ourdig;
		c->library = moff(1, (uintptr_t)ourws->library);
		c->traps[0] = mcbnum(1, (uintptr_t)ourws->prev_event_fn);
		c->traps[1] = mcbnum(1, (uintptr_t)ourws->prev_timb_fn);
		memcpy(c->controls, &ourws->controls, sizeof c->controls);
		for (i = 0; i < 16; i++) {
			c->wave[i] = moff(1, (uintptr_t)ourws->wave[i]);
			c->S[i] = samplenum(1, (uintptr_t)ourws->S[i]);
		}
		c->n_voices = ourws->n_voices;
		memcpy(c->voice[0], ourws->chan, sizeof c->voice[0]);
		memcpy(c->voice[1], ourws->note, sizeof c->voice[1]);
		memcpy(c->voice[2], ourws->root, sizeof c->voice[2]);
		memcpy(c->voice[3], ourws->rate, sizeof c->voice[3]);
		memcpy(c->voice[4], ourws->vel, sizeof c->voice[4]);
		memcpy(c->voice[5], ourws->time, sizeof c->voice[5]);
		c->event = ourws->event;
	}
	if (a->n_voices < 0 || a->n_voices > 16 || c->n_voices < 0 || c->n_voices > 16) {
		memset(a->voice, 0, sizeof a->voice);
		memset(c->voice, 0, sizeof c->voice);
	}
}

/* whether both sides' synthesizers, MIDI and digital drivers agree, a failure reported after what */
static int
samewave(char *what)
{
	Wstate a, c;
	U32 *x, *y;
	int i;

	getwstate(&a, &c);
	if (!same(&a, &c, sizeof c)) {
		x = (U32*)&a;
		y = (U32*)&c;
		for (i = 0; i < (int)(sizeof c / 4); i++)
			if (x[i] != y[i]) {
				fail("%s: the synthesizer's long %d is %#x, want %#x", what, i, y[i], x[i]);
				break;
			}
		return 0;
	}
	return samemidi(what) && samedig(what);
}

/*
 * A wave library of n waves at p, the bank -1 after them, a wave of
 * bank 0 and patch 99 past it, which MSS leaves out, and their data
 * after that, in the formats the mixer plays, their root keys within
 * the table of notes, its last at times, past it at times for the
 * drums of bank 127, which MSS plays at their own rates and finds by
 * keys of 36 to 48, all 84 where high is set and their rates then 4000,
 * at which the mixer takes the notes bent past 127. It gives its bytes.
 */
static U32
rndlibrary(uint8_t *p, int n, int high)
{
	U32 at, len, flags, k;
	S32 format;
	int i;

	at = 32*(n + 2);
	for (i = 0; i < n; i++) {
		rndformat(&format, &flags);
		len = 64 + rnd() % 4000;
		put32le(p + 32*i, i % 8 == 7 ? 127 : rnd() % 4);
		if (i % 8 == 7)
			k = 36 + rnd() % 13;
		else if (rnd() % 4 == 0)
			k = rnd() % 128;
		else
			k = rnd() % 8;
		put32le(p + 32*i + 4, k == 99 ? 98 : k);
		if (high)
			put32le(p + 32*i + 8, 84);
		else if (i % 8 == 7 && rnd() % 4 == 0)
			put32le(p + 32*i + 8, 128 + rnd() % 128);
		else
			put32le(p + 32*i + 8, rnd() % 4 == 0 ? 127 : 36 + rnd() % 49);
		put32le(p + 32*i + 12, at);
		put32le(p + 32*i + 16, len);
		put32le(p + 32*i + 20, format);
		put32le(p + 32*i + 24, flags);
		put32le(p + 32*i + 28, high ? 4000 : 4000 + rnd() % 18000);
		rndbytes(p + at, len);
		clamp(p + at, len);
		at += (len + 3) & ~3u;
	}
	put32le(p + 32*n, 0xffffffff);
	memcpy(p + 32*(n + 1), p, 32);
	put32le(p + 32*(n + 1), 0);
	put32le(p + 32*(n + 1) + 4, 99);
	return at;
}

/*
 * A library of 513 waves at p, one past those MSS looks through, of
 * small samples, its last two waves of bank 0 and patches 0 and 1, the
 * others of banks 4 and up. It gives its bytes.
 */
static U32
biglibrary(uint8_t *p)
{
	U32 at, flags;
	S32 format;
	int i;

	at = 32*514;
	for (i = 0; i < 513; i++) {
		rndformat(&format, &flags);
		put32le(p + 32*i, i < 511 ? 4 + rnd() % 100 : 0);
		put32le(p + 32*i + 4, i < 511 ? rnd() % 8 : (U32)(i - 511));
		put32le(p + 32*i + 8, 36 + rnd() % 49);
		put32le(p + 32*i + 12, at);
		put32le(p + 32*i + 16, 64);
		put32le(p + 32*i + 20, format);
		put32le(p + 32*i + 24, flags);
		put32le(p + 32*i + 28, 4000 + rnd() % 18000);
		rndbytes(p + at, 64);
		clamp(p + at, 64);
		at += 64;
	}
	put32le(p + 32*513, 0xffffffff);
	return at;
}

/*
 * The voices past the synthesizer's on both sides, whose fields MSS
 * leaves alone, each of the channel of its number, of note 60 and of
 * time 0, which a loop past the voices would take for a voice that
 * plays or the oldest.
 */
static void
wsguard(void)
{
	U32 v[3];
	int k;

	for (k = ourws->n_voices; k < 16; k++) {
		v[0] = k;
		v[1] = 60;
		v[2] = 0;
		if (!replaying && imagews != 0) {
			memcpy((uint8_t*)(uintptr_t)imagews + 4*(0x146 + k), &v[0], 4);
			memcpy((uint8_t*)(uintptr_t)imagews + 4*(0x156 + k), &v[1], 4);
			memcpy((uint8_t*)(uintptr_t)imagews + 4*(0x196 + k), &v[2], 4);
		}
		ourws->chan[k] = k;
		ourws->note[k] = 60;
		ourws->time[k] = 0;
	}
}

/*
 * The wave synthesizer created on both sides over the digital and the
 * MIDI drivers, from a random library, longer than MSS looks through
 * at times, of 1 to 16 voices, or asking more of a driver of more
 * samples in every fourth round, the voices past them guarded, at times
 * where the allocator fails: notes played and ended through the MIDI
 * driver's messages and its sequences, the last note's again at times,
 * bent past either end of the table of notes, the high ones in every
 * fourth round whose drivers install, 127 at times, on a library whose
 * waves the mixer then takes, the channels' programs, banks, volumes,
 * pans, expression, pitch and bend ranges followed, their values at 126
 * and 127 and past 127 at times, the expression any long at times, the
 * pitch at its center or a step from it at times, a high note's bend
 * range to the table's end at times, a high note of a low velocity bent
 * a step from the center over 12 notes, its expression below 0 at
 * times, all notes ended, the voices stolen, the synthesizer
 * destroyed, and NULL at times, every field compared after each call.
 */
static void
msswavetest(void)
{
	IO_PARMS io, mio;
	U32 files[6];
	uint32_t a, c, x, y, z, lib, lastch, lastnote;
	int k, op, i, nfiles, round, traced, high, tried, wide, up;

	pcinit();
	redbookinit();
	dosreal = 1;
	countsreset();
	allocinit();
	setsym("Ld10f2", datasel());
	setsym("Ld10d6", addr(oldirq0));
	if (mdata[0] == NULL) {
		mdata[0] = lowalloc(Nmdata + Nmtail);
		mdata[1] = lowalloc(Nmdata + Nmtail);
		ica[0] = lowalloc(Ica);
		ica[1] = lowalloc(Ica);
		memset(mdata[0], 0, Nmdata + Nmtail);
		memset(mdata[1], 0, Nmdata + Nmtail);
	}
	if (adata == NULL) {
		adata = lowalloc(Ndata + Ntail);
		cdata = lowalloc(Ndata + Ntail);
		memset(adata + Ndata, 0, Ntail);
		memset(cdata + Ndata, 0, Ntail);
	}
	imagemdi = imageseqs = 0;
	ourmdi = NULL;
	imagedig = 0;
	ourdig = NULL;
	imagews = 0;
	ourws = NULL;
	tried = 0;
	for (round = 0; round < 24; round++) {
		traced = round % 4 == 1;
		startboth(traced);
		midilow();
		aliason();
		renumber();
		ncalls[0] = ncalls[1] = 0;
		ncb[0] = ncb[1] = 0;
		nmcalls[0] = nmcalls[1] = 0;
		nmcb[0] = nmcb[1] = 0;
		digprefs();
		midiprefs();
		x = rnd() % 13;
		mcall("_AIL_set_preference", 2, MDI_DEFAULT_BEND_RANGE, x, 0, 0);
		AIL_set_preference(MDI_DEFAULT_BEND_RANGE, x);
		wide = round % 4 == 3;
		if (wide) {
			x = 17 + rnd() % 16;
			mcall("_AIL_set_preference", 2, DIG_MIXER_CHANNELS, x, 0, 0);
			AIL_set_preference(DIG_MIXER_CHANNELS, x);
		}
		rndio(&io);
		if (!diginstall(&io) || !samedig("msswave: the digital install"))
			return;
		rndmididriver();
		insfail = 0;
		rndmidiio(&mio);
		mio.IO = midiport;
		if (!midiinstall(&mio, 0) || !samemidi("msswave: the MIDI install"))
			return;
		if (ourmdi == NULL || ourdig == NULL) {
			if (ourmdi != NULL)
				midiuninstall();
			stopboth();
			imagedig = 0;
			ourdig = NULL;
			continue;
		}
		if (!seqsclear())
			return;
		wavesafe = 1;
		nfiles = midifiles(files);
		wavesafe = 0;
		rndbytes(ica[1], Ica);
		memcpy(ica[0], ica[1], Ica);
		lib = rnd() % 1024 * 16;
		rndbytes(cdata, Ndata);
		clamp(cdata, Ndata);
		high = tried % 4 == 1;
		if (tried++ % 8 == 3)
			biglibrary(cdata + lib);
		else
			rndlibrary(cdata + lib, 1 + rnd() % 40, high);
		memcpy(adata, cdata, Ndata);
		if (high) {
			mcall("_AIL_set_preference", 2, MDI_DEFAULT_BEND_RANGE, 12, 0, 0);
			AIL_set_preference(MDI_DEFAULT_BEND_RANGE, 12);
		}
		if (traced) {
			alias(imagedig, (uintptr_t)ourdig);
			alias(imagemdi, (uintptr_t)ourmdi);
			aliasarray(imageseqs, Imageseq, (uintptr_t)ourmdi->sequences, sizeof(SEQUENCE), ourmdi->n_sequences);
			aliasrange(ptr32(adata), (uintptr_t)cdata, Ndata + Ntail);
			aliasrange(ptr32(mdata[0]), (uintptr_t)mdata[1], Nmdata + Nmtail);
			aliasrange(ptr32(ica[0]), (uintptr_t)ica[1], Ica);
			tracereset();
		}
		x = wide ? (round % 8 == 3 ? 17 : 17 + rnd() % 20) : rnd() % 8 == 0 ? 1 : 1 + rnd() % 16;
		setallocfault(rnd() % 8 == 0 && !high);
		imagews = mcall("_AIL_create_wave_synthesizer", 4, imagedig, imagemdi, ptr32(adata + lib), x);
		ourws = AIL_create_wave_synthesizer(ourdig, (HMDIDRIVER)ourmdi, cdata + lib, x);
		setallocfault(0);
		if (!samewave("msswave: AIL_create_wave_synthesizer")
		|| (traced && !sameapi("msswave: AIL_create_wave_synthesizer", "trace0", "trace")))
			return;
		if (ourws == NULL)
			imagews = 0;
		else
			wsguard();
		lastch = 0;
		lastnote = 60;
		for (k = 0; k < 300 && ourws != NULL; k++) {
			nmcalls[0] = nmcalls[1] = 0;
			nmcb[0] = nmcb[1] = 0;
			ncb[0] = ncb[1] = 0;
			op = rnd() % 16;
			i = ourmdi->n_sequences > 0 ? (int)(rnd() % ourmdi->n_sequences) : 0;
			x = rnd() % 16;
			a = c = 0;
			switch (op) {
			case 0:
			case 1:
			case 2:
			case 3:
				if (rnd() % 8 == 0)
					x = 9;
				if (x == 9)
					y = 36 + rnd() % 13;
				else if (high && rnd() % 2)
					y = rnd() % 4 == 0 ? 127 : 116 + rnd() % 12;
				else
					y = rnd() % 8 == 0 ? rnd() % 12 : 36 + rnd() % 49;
				z = rnd() % 4 == 0 ? 0 : rnd() % 128;
				if (z == 0 && rnd() % 2) {
					x = lastch;
					y = lastnote;
				}
				mcall5("_AIL_send_channel_voice_message", 5, imagemdi, 0, 0x90 | x, y, z);
				AIL_send_channel_voice_message(ourmdi, NULL, 0x90 | x, y, z);
				lastch = x;
				lastnote = y;
				break;
			case 4:
			case 5:
				y = rnd() % 8 == 0 ? rnd() % 12 : 36 + rnd() % 49;
				z = rnd() % 128;
				if (rnd() % 2) {
					x = lastch;
					y = lastnote;
				}
				mcall5("_AIL_send_channel_voice_message", 5, imagemdi, 0, 0x80 | x, y, z);
				AIL_send_channel_voice_message(ourmdi, NULL, 0x80 | x, y, z);
				break;
			case 6:
			case 7:
				y = rnd() % 3 == 0 ? 114 : controllers[rnd() % nelem(controllers)];
				if (y == 114)
					z = rnd() % 4;
				else if (y == 6)
					z = rnd() % 13;
				else if (y == 11 && rnd() % 4 == 0)
					z = traced ? rnd() % 0x10000 : rnd();
				else
					z = rnd() % 4 == 0 ? 126 + rnd() % 2 : rnd() % 8 == 0 ? 128 + rnd() % 128 : rnd() % 128;
				if (rnd() % 2)
					x = lastch;
				mcall5("_AIL_send_channel_voice_message", 5, imagemdi, 0, 0xb0 | x, y, z);
				AIL_send_channel_voice_message(ourmdi, NULL, 0xb0 | x, y, z);
				break;
			case 8:
				y = rnd() % 8 == 0 ? 99 : rnd() % 8;
				mcall5("_AIL_send_channel_voice_message", 5, imagemdi, 0, 0xc0 | x, y, 0);
				AIL_send_channel_voice_message(ourmdi, NULL, 0xc0 | x, y, 0);
				break;
			case 9:
				if (high && rnd() % 4 == 0) {
					x = lastch == 9 ? 0 : lastch;
					up = rnd() % 2;
					y = up ? 112 + rnd() % 12 : 120 + rnd() % 8;
					z = 1 + rnd() % 63;
					mcall5("_AIL_send_channel_voice_message", 5, imagemdi, 0, 0x90 | x, y, z);
					AIL_send_channel_voice_message(ourmdi, NULL, 0x90 | x, y, z);
					lastch = x;
					lastnote = y;
					mcall5("_AIL_send_channel_voice_message", 5, imagemdi, 0, 0xb0 | x, 6, 12);
					AIL_send_channel_voice_message(ourmdi, NULL, 0xb0 | x, 6, 12);
					if (rnd() % 2) {
						z = 128 + rnd() % 128;
						mcall5("_AIL_send_channel_voice_message", 5, imagemdi, 0, 0xb0 | x, 11, z);
						AIL_send_channel_voice_message(ourmdi, NULL, 0xb0 | x, 11, z);
					}
					y = up ? 1 : 127;
					z = up ? 64 : 63;
					mcall5("_AIL_send_channel_voice_message", 5, imagemdi, 0, 0xe0 | x, y, z);
					AIL_send_channel_voice_message(ourmdi, NULL, 0xe0 | x, y, z);
					break;
				}
				if (rnd() % 2)
					x = lastch;
				y = rnd() % 128;
				z = rnd() % 128;
				if (rnd() % 4 == 0) {
					y = rnd() % 3;
					z = y == 1 ? 63 : 64;
					y = y == 0 ? 1 : y == 1 ? 127 : 0;
				}
				mcall5("_AIL_send_channel_voice_message", 5, imagemdi, 0, 0xe0 | x, y, z);
				AIL_send_channel_voice_message(ourmdi, NULL, 0xe0 | x, y, z);
				if (rnd() % 2)
					break;
				z = high && lastnote >= 116 && rnd() % 2 ? 128 - lastnote : rnd() % 13;
				mcall5("_AIL_send_channel_voice_message", 5, imagemdi, 0, 0xb0 | x, 6, z);
				AIL_send_channel_voice_message(ourmdi, NULL, 0xb0 | x, 6, z);
				break;
			case 10:
				if (!playable(i)) {
					y = nfiles > 0 ? rnd() % nfiles : 0;
					mcall("_AIL_init_sequence", 3, iseq(i), ptr32(mdata[0] + files[y]), 0, 0);
					AIL_init_sequence(cseq(i), mdata[1] + files[y], 0);
					seqica(i);
				}
				if (playable(i)) {
					mcall("_AIL_start_sequence", 1, iseq(i), 0, 0, 0);
					AIL_start_sequence(cseq(i));
				}
				break;
			case 11:
				mcall("_AIL_end_sequence", 1, iseq(i), 0, 0, 0);
				AIL_end_sequence(cseq(i));
				break;
			case 12:
				y = rnd() % 4;
				z = rnd() % 4;
				a = mcall("_AIL_install_timbre", 3, imagemdi, y, z, 0);
				c = AIL_install_timbre(ourmdi, y, z);
				break;
			default:
				midiserve(1 + rnd() % 16, 0);
				break;
			}
			servesafe();
			if (!same(&a, &c, 4)) {
				fail("msswave: operation %d gives %#x, want %#x", op, c, a);
				return;
			}
			if (!samewave("msswave") || (traced && !sameapi("msswave", "trace0", "trace"))) {
				fail("msswave: after operation %d", op);
				return;
			}
		}
		if (ourws != NULL) {
			mcall("_AIL_destroy_wave_synthesizer", 1, imagews, 0, 0, 0);
			AIL_destroy_wave_synthesizer(ourws);
			imagews = 0;
			ourws = NULL;
			if (!samewave("msswave: AIL_destroy_wave_synthesizer")
			|| (traced && !sameapi("msswave: AIL_destroy_wave_synthesizer", "trace0", "trace")))
				return;
		}
		if (rnd() % 4 == 0) {
			mcall("_AIL_destroy_wave_synthesizer", 1, 0, 0, 0, 0);
			AIL_destroy_wave_synthesizer(NULL);
			if (!samewave("msswave: AIL_destroy_wave_synthesizer of NULL")
			|| (traced && !sameapi("msswave: AIL_destroy_wave_synthesizer of NULL", "trace0", "trace")))
				return;
		}
		midiuninstall();
		if (traced && !sameapi("msswave: AIL_uninstall_MDI_driver", "trace0", "trace"))
			return;
		stopboth();
		imagedig = 0;
		ourdig = NULL;
	}
}

enum
{
	Naudio = 8,	/* the quick sounds a test keeps */
	Fakedriver = 0x5a5a5a5a,	/* a driver's handle the quick API's startup replaces */
};

typedef struct Qaudio Qaudio;
typedef struct Qstate Qstate;

/* a quick sound as both sides hold it */
struct Qaudio
{
	U32	data;	/* the block of its file */
	S32	type;
	U32	handle;	/* its sequence's or sample's number, the type's bit 8 */
	S32	status;
	U32	next;
	S32	speed;
	S32	volume;
	S32	extravol;
};

/* the quick API as both sides hold it, its sounds the test's */
struct Qstate
{
	U32	list;
	S32	started;
	U32	dig;
	U32	mdi;
	Qaudio	a[Naudio];
};

static uint32_t	iaudio[Naudio];	/* the image's sounds, 0 for none */
static HAUDIO	caudio[Naudio];

static void
getqaudio(Qaudio *q, int k, U32 *v)
{
	q->data = blockname(k, v[0]);
	q->type = v[1];
	q->handle = v[1] == 1 ? 0x100 | seqnum(k, v[2]) : v[1] == 2 ? 0x200 | samplenum(k, v[2]) : v[2] != 0;
	q->status = v[3];
	q->next = blockname(k, v[4]);
	q->speed = v[5];
	q->volume = v[6];
	q->extravol = v[7];
}

static void
getqstate(Qstate *a, Qstate *c)
{
	U32 v[8];
	int i;

	memset(a, 0, sizeof *a);
	memset(c, 0, sizeof *c);
	if (!replaying) {
		a->list = blockname(0, getsym("Ld1c44"));
		a->started = getsym("Ld1c4c");
		a->dig = getsym("L11fea4") == imagedig;
		a->mdi = getsym("L11fea8") == imagemdi;
	}
	c->list = blockname(1, (U32)(uintptr_t)quicklist);
	c->started = quickstarted;
	c->dig = quickdig == ourdig;
	c->mdi = (Xmidi*)quickmdi == ourmdi;
	for (i = 0; i < Naudio; i++) {
		if (iaudio[i] != 0) {
			memcpy(v, (void*)(uintptr_t)iaudio[i], sizeof v);
			getqaudio(&a->a[i], 0, v);
		}
		if (caudio[i] != NULL) {
			v[0] = (U32)(uintptr_t)caudio[i]->data;
			v[1] = caudio[i]->type;
			v[2] = (U32)(uintptr_t)caudio[i]->handle;
			v[3] = caudio[i]->status;
			v[4] = (U32)(uintptr_t)caudio[i]->next;
			v[5] = caudio[i]->speed;
			v[6] = caudio[i]->volume;
			v[7] = caudio[i]->extravol;
			getqaudio(&c->a[i], 1, v);
		}
	}
}

/*
 * Whether both sides' digital drivers and samples agree, as samedig
 * has them, the samples' data in the files MSS read as offsets in their
 * blocks and the VOC files' blocks as offsets in theirs or in the
 * test's data, a failure reported after what.
 */
static int
samesounds(char *what)
{
	Digstate a, c;
	U32 *x, *y;
	int i, j;

	getdig(&a, &c);
	for (i = 0; i < Nsamples; i++)
		for (j = 0; j < 2; j++) {
			a.s[i].start[j] = blockoff(0, a.s[i].start[j]);
			c.s[i].start[j] = blockoff(1, c.s[i].start[j]);
			a.s[i].system_data[1 + j] = moff(0, (U32)a.s[i].system_data[1 + j]);
			c.s[i].system_data[1 + j] = moff(1, (U32)c.s[i].system_data[1 + j]);
		}
	if (!same(&a, &c, sizeof c)) {
		x = (U32*)&a;
		y = (U32*)&c;
		for (i = 0; i < (int)(sizeof c / 4); i++)
			if (x[i] != y[i]) {
				fail("%s: the digital driver's long %d is %#x, want %#x", what, i, y[i], x[i]);
				break;
			}
		return 0;
	}
	if (!same(&ncb[0], &ncb[1], sizeof ncb[1]) || !same(cblog[0], cblog[1], ncb[1]*sizeof cblog[1][0])) {
		fail("%s: %d callbacks, want %d", what, ncb[1], ncb[0]);
		return 0;
	}
	return 1;
}

/* whether both sides' quick API, drivers, samples and timers agree, a failure reported after what */
static int
samequick(char *what)
{
	Qstate a, c;
	U32 *x, *y;
	int i;

	getqstate(&a, &c);
	if (!same(&a, &c, sizeof c)) {
		x = (U32*)&a;
		y = (U32*)&c;
		for (i = 0; i < (int)(sizeof c / 4); i++)
			if (x[i] != y[i]) {
				fail("%s: the quick API's long %d is %#x, want %#x", what, i, y[i], x[i]);
				break;
			}
		return 0;
	}
	return samesounds(what) && samemidi(what) && sametimers(what);
}

/*
 * The EOF callback of sample j set to v on both sides, where a value
 * left on a free sample would be called at the end of the file a
 * sample of it plays.
 */
static void
eofcallback(int j, U32 v)
{
	if (!replaying)
		memcpy((uint8_t*)(uintptr_t)isample(j) + 0x888, &v, 4);
	csample(j)->system_data[0] = (S32)v;
}

/* whether the address p lies in the test's data of our side or past it in its zeros */
static int
incdata(uintptr_t p)
{
	return p >= (uintptr_t)cdata && p < (uintptr_t)cdata + Ndata + Ntail;
}

/*
 * The samples that play the test's data released on both sides, before
 * a file written there changes it under them.
 */
static void
filesdrop(void)
{
	HSAMPLE S;
	int i;

	for (i = 0; i < ourdig->n_samples; i++) {
		S = &ourdig->samples[i];
		if (S->status == SMP_FREE)
			continue;
		if (incdata((uintptr_t)S->start[0]) || incdata((uintptr_t)S->start[1]) || incdata((uintptr_t)(U32)S->system_data[1])) {
			mcall("_AIL_release_sample_handle", 1, isample(i), 0, 0, 0);
			AIL_release_sample_handle(S);
		}
	}
}

/*
 * The sound i unloaded on both sides, and those that share its file,
 * whose file the test takes from them first: MSS, whose list of sounds
 * stays empty, frees a file as often as the sounds that share it are
 * unloaded.
 */
static void
quickdrop(int i)
{
	void *d;
	int j;

	d = caudio[i]->data;
	for (j = 0; j < Naudio; j++)
		if (caudio[j] != NULL && j != i && caudio[j]->data == d) {
			if (iaudio[j] != 0)
				memset((void*)(uintptr_t)iaudio[j], 0, 4);
			caudio[j]->data = NULL;
			mcall("L71db0", 1, iaudio[j], 0, 0, 0);
			quickunload(caudio[j]);
			iaudio[j] = 0;
			caudio[j] = NULL;
		}
	mcall("L71db0", 1, iaudio[i], 0, 0, 0);
	quickunload(caudio[i]);
	iaudio[i] = 0;
	caudio[i] = NULL;
}

/*
 * A file of a sound in memory of each kind the quick API loads, or
 * another, a sample's data, IMA ADPCM's indexes within its table,
 * followed by the zeros the mixer reads past them, as many as the
 * digital tests leave, at times a WAV file of an empty data chunk,
 * whose sample ends as it starts, and XMIDI files lacking their FORM
 * XDIR, whose FORM or XDIR's last letter differs, or whose FORM XDIR
 * claims 16 MB more. It gives 1 for the WAV file of an empty data
 * chunk.
 */
static int
quickfile(char *name)
{
	static const uint8_t empty[44] = {
		'R', 'I', 'F', 'F', 36, 0, 0, 0, 'W', 'A', 'V', 'E',
		'f', 'm', 't', ' ', 16, 0, 0, 0, 1, 0, 1, 0, 0x22, 0x56, 0, 0, 0x22, 0x56, 0, 0, 1, 0, 8, 0,
		'd', 'a', 't', 'a', 0, 0, 0, 0,
	};
	static uint8_t b[0x6000 + Ntail];
	Memfile *m;
	U32 n;
	int r, k, ends;

	r = rnd() % 8;
	rndbytes(b, 0x4000);
	clamp(b, 0x4000);
	noica = 1;
	ends = 0;
	if (r < 3)
		n = rndxmidi(b, sizeof b);
	else if (r < 5) {
		n = rndwav(b, 0x4000);
		if (rnd() % 4 == 0) {
			memcpy(b, empty, sizeof empty);
			n = sizeof empty;
			ends = 1;
		}
	} else if (r < 7)
		n = rndvoc(b, 0x4000);
	else {
		n = 64;
		rndbytes(b, n);
	}
	noica = 0;
	if (r >= 3 && r < 7) {
		memset(b + n, 0, Ntail);
		n += Ntail;
	}
	k = rnd() % 16;
	if (r < 3 && memcmp(b + 8, "XDIR", 4) != 0 && k > 1) {
		memmove(b + 22, b, n);
		memcpy(b, "FORM", 4);
		put32be(b + 4, 14);
		memcpy(b + 8, "XDIRINFO", 8);
		put32be(b + 16, 2);
		put16le(b + 20, 1);
		n += 22;
	}
	if (r < 3 && k == 2)
		b[3] = 'A';
	if (r < 3 && k == 3)
		b[11] = 'A';
	if (r < 3 && k == 4)
		b[4] = 1;
	dropmem(name);
	m = makemem(name);
	if (m == NULL)
		return 0;
	free(m->data);
	m->data = malloc(n);
	if (m->data == NULL)
		return 0;
	memcpy(m->data, b, n);
	m->size = m->cap = n;
	return ends;
}

/* the first sound of ours from i on that plays, of the type given but for 0, or i */
static int
quickplaying(int i, S32 type)
{
	int j, k;

	for (j = 0; j < Naudio; j++) {
		k = (i + j) % Naudio;
		if (caudio[k] != NULL && caudio[k]->status == QSTAT_PLAYING && (type == 0 || caudio[k]->type == type))
			return k;
	}
	return i;
}

/* what the start of the quick API's startup gives, and its calls on each side */
static S32	startvalue;
static int	starts[2];

S32	imagestart(void);

/* the start of the quick API's startup, the image's and ours */
S32
imagestart(void)
{
	starts[0]++;
	return startvalue;
}

static S32 AILCALL
ourstart(void)
{
	starts[1]++;
	return startvalue;
}

#ifndef REPLAY
void	stubstart(void);

__asm__(
	".text\n"
	"stubstart:\n"
	"	pushl %ecx\n"
	"	pushl %edx\n"
	"	call imagestart\n"
	"	popl %edx\n"
	"	popl %ecx\n"
	"	ret\n"
);
#else
#define stubstart	stubnone
#endif

/*
 * The quick API's startup on both sides, the image's L95750, dead code
 * in LBA2.DOS, its drivers those DIG.INI and MDI.INI name, the test's,
 * a handle of the test's at the quick API's drivers before, the
 * output's rate, bits and channels each other than the preferences
 * before, its trace compared where traced is set. Each round of
 * mssquick's that starts the API takes one of its ways: round 3 both
 * drivers, the test's start giving 1, round 9 DIG.INI missing then,
 * round 19 MDI.INI missing then, round 15 MDI.INI missing, the start
 * giving 0, round 21 neither driver, round 7 the digital alone and
 * round 23 the MIDI alone, the API started already. It gives 0 where
 * the sides differ, and the startup's result in *up.
 */
static int
quickstartboth(int round, int traced, int *up)
{
	static const U32 prefs[3] = { DIG_HARDWARE_SAMPLE_RATE, DIG_USE_16_BITS, DIG_USE_STEREO };
	static const S32 before[3][3] = { { 8000, 1, 1 }, { 8000, 0, 0 }, { 44100, 1, 1 } };
	static const int32_t output[3][3] = { { 0, 0, 0 }, { 22050, 16, 2 }, { 11025, 8, 1 } };
	Memfile *m;
	int32_t args[6];
	uint32_t a, c, x, y;
	char ini[96];
	int usedig, usemidi, k;

	usedig = round != 21 && round != 23;
	usemidi = round != 21 && round != 7;
	if (usedig) {
		rnddigdriver();
		fixddt(&testddt);
		memcpy(low(Imageddt), &testddt, sizeof testddt);
		dropmem("DIG.INI");
		if (round != 9) {
			m = makemem("DIG.INI");
			if (m == NULL)
				return 0;
			mappend(m, "DRIVER TEST.DIG\r\nDEVICE Test device\r\nIO_ADDR 220\r\n");
		}
		if (!digfile(1))
			return 0;
	}
	if (usemidi) {
		rndmididriver();
		insfail = 0;
		if (!midifile("TEST.MDI"))
			return 0;
		dropmem("MDI.INI");
		if (round != 15 && round != 19) {
			m = makemem("MDI.INI");
			if (m == NULL)
				return 0;
			snprintf(ini, sizeof ini, "DRIVER TEST.MDI\r\nDEVICE Test MIDI\r\nIO_ADDR %X\r\n", (U16)midiport);
			mappend(m, ini);
		}
	}
	x = round == 23;
	setsym("Ld1c4c", x);
	quickstarted = x;
	setsym("L11fea4", Fakedriver);
	setsym("L11fea8", Fakedriver);
	quickdig = (HDIGDRIVER)(uintptr_t)Fakedriver;
	quickmdi = (HMDIDRIVER)(uintptr_t)Fakedriver;
	startvalue = round == 3 || round == 9 || round == 19 ? 1 : round == 15 ? 0 : rnd() % 2;
	k = round == 7 ? 1 : round == 9 ? 2 : 0;
	for (x = 0; x < 3; x++) {
		mcall("_AIL_set_preference", 2, prefs[x], before[k][x], 0, 0);
		AIL_set_preference(prefs[x], before[k][x]);
	}
	starts[0] = starts[1] = 0;
	alias(sym("L11fea4"), (uintptr_t)&quickdig);
	alias(sym("L11fea8"), (uintptr_t)&quickmdi);
	args[0] = (int32_t)addr(stubstart);
	args[1] = usedig;
	args[2] = usemidi;
	args[3] = output[k][0];
	args[4] = output[k][1];
	args[5] = output[k][2];
	midion();
	a = (uint32_t)abicall(sym("L95750"), 6, args);
	imageoff();
	abiok("L95750");
	*up = AIL_API_quick_startup(ourstart, usedig, usemidi, args[3], args[4], args[5]);
	x = getsym("L11fea4");
	y = getsym("L11fea8");
	a = (a * 31 + starts[0]) * 16 + (x == Fakedriver) * 8 + (x != 0) * 4 + (y == Fakedriver) * 2 + (y != 0);
	c = ((uint32_t)*up * 31 + starts[1]) * 16 + ((uintptr_t)quickdig == Fakedriver) * 8 + (quickdig != NULL) * 4
		+ ((uintptr_t)quickmdi == Fakedriver) * 2 + (quickmdi != NULL);
	if (!same(&a, &c, 4)) {
		fail("mssquick: the quick API's startup gives %#x, want %#x", c, a);
		return 0;
	}
	if (mssstarted) {
		imagedig = x == Fakedriver ? 0 : x;
		ourdig = (uintptr_t)quickdig == Fakedriver ? NULL : quickdig;
		if (imagedig != 0)
			memcpy(&imagesamples, (uint8_t*)(uintptr_t)imagedig + 0x60, 4);
		if (ourdig != NULL)
			samplesclear();
		midiset(y == Fakedriver ? 0 : y, (uintptr_t)quickmdi == Fakedriver ? NULL : quickmdi);
		if (ourmdi != NULL && !seqsclear())
			return 0;
	}
	if (traced && !sameapi("mssquick: the quick API's startup", "trace0", "trace"))
		return 0;
	return samequick("mssquick: the quick API's startup");
}

/*
 * The quick API on both sides over the digital and the MIDI drivers, or
 * one of them, which the test installs, or the API's startup: sounds of
 * XMIDI, WAV and VOC files loaded, copied, played, played for ever or
 * ended as they start with a wait, halted, their speed and volume set
 * and their status read, those that play at times, served to their
 * ends, unloaded, the API's drivers read and the API shut down,
 * stopped, started, or started with MSS. The samples of whole files are
 * allocated and played to their ends, the files' callbacks set and
 * read. The allocator fails at times, and every fourth round's digital
 * driver has one sample. Every field is compared after each call.
 */
static void
mssquicktest(void)
{
	static uint32_t apdig, apmdi;
	static HDIGDRIVER cpdig;
	static HMDIDRIVER cpmdi;
	IO_PARMS io, mio;
	HSAMPLE S;
	uint32_t a, c, x, y, z;
	U32 off, len;
	int k, op, i, j, round, digs, midis, startup, started, up, fake, missing, ends;

	pcinit();
	redbookinit();
	dosreal = 1;
	countsreset();
	allocinit();
	setsym("Ld10f2", datasel());
	setsym("Ld10d6", addr(oldirq0));
	if (mdata[0] == NULL) {
		mdata[0] = lowalloc(Nmdata + Nmtail);
		mdata[1] = lowalloc(Nmdata + Nmtail);
		ica[0] = lowalloc(Ica);
		ica[1] = lowalloc(Ica);
		memset(mdata[0], 0, Nmdata + Nmtail);
		memset(mdata[1], 0, Nmdata + Nmtail);
	}
	if (adata == NULL) {
		adata = lowalloc(Ndata + Ntail);
		cdata = lowalloc(Ndata + Ntail);
		memset(adata + Ndata, 0, Ntail);
		memset(cdata + Ndata, 0, Ntail);
	}
	for (round = 0; round < 24; round++) {
		startboth(round % 4 == 1);
		midilow();
		aliason();
		renumber();
		ncalls[0] = ncalls[1] = 0;
		ncb[0] = ncb[1] = 0;
		nmcalls[0] = nmcalls[1] = 0;
		nmcb[0] = nmcb[1] = 0;
		imagedig = 0;
		ourdig = NULL;
		imagemdi = imageseqs = 0;
		ourmdi = NULL;
		digprefs();
		midiprefs();
		if (round % 4 == 2) {
			mcall("_AIL_set_preference", 2, DIG_MIXER_CHANNELS, 1, 0, 0);
			AIL_set_preference(DIG_MIXER_CHANNELS, 1);
		}
		digs = round % 3 != 2;
		midis = round % 3 != 1;
		startup = round % 6 == 3 || round % 8 == 7 || round == 19;
		started = round % 6 == 5 ? 2 : round % 6 == 1 ? 0 : 1;
		up = 1;
		if (startup) {
			if (!quickstartboth(round, round % 4 == 1, &up))
				return;
		} else {
			if (digs) {
				rndio(&io);
				if (!diginstall(&io) || !samedig("mssquick: the digital install"))
					return;
			}
			if (midis) {
				rndmididriver();
				insfail = 0;
				rndmidiio(&mio);
				mio.IO = midiport;
				if (!midiinstall(&mio, 0) || !samemidi("mssquick: the MIDI install"))
					return;
				if (ourmdi != NULL && !seqsclear())
					return;
			}
		}
		if (round % 4 == 1) {
			if (ourdig != NULL) {
				alias(imagedig, (uintptr_t)ourdig);
				aliasarray(imagesamples, Imagesample, (uintptr_t)ourdig->samples, sizeof(SAMPLE), ourdig->n_samples);
			}
			if (ourmdi != NULL) {
				alias(imagemdi, (uintptr_t)ourmdi);
				aliasarray(imageseqs, Imageseq, (uintptr_t)ourmdi->sequences, sizeof(SEQUENCE), ourmdi->n_sequences);
			}
			alias(ptr32(&digdrv), (uintptr_t)&digdrv);
			alias(ptr32(&mididrv), (uintptr_t)&mididrv);
			aliasrange(ptr32(adata), (uintptr_t)cdata, Ndata + Ntail);
			aliasrange(ptr32(&apdig), (uintptr_t)&cpdig, 4);
			aliasrange(ptr32(&apmdi), (uintptr_t)&cpmdi, 4);
			alias(sym("L11fc44"), (uintptr_t)&servecall);
			tracereset();
		}
		if (!startup) {
			setsym("L11fea4", imagedig);
			setsym("L11fea8", imagemdi);
			setsym("Ld1c4c", started);
			quickdig = ourdig;
			quickmdi = (HMDIDRIVER)ourmdi;
			quickstarted = started;
		}
		setsym("Ld1c44", 0);
		quicklist = NULL;
		ends = 0;
		memset(iaudio, 0, sizeof iaudio);
		memset(caudio, 0, sizeof caudio);
		rndbytes(ica[1], Ica);
		memcpy(ica[0], ica[1], Ica);
		rndbytes(cdata, Ndata);
		clamp(cdata, Ndata);
		memcpy(adata, cdata, Ndata);
		for (k = 0; k < 300 && up; k++) {
			nmcalls[0] = nmcalls[1] = 0;
			nmcb[0] = nmcb[1] = 0;
			ncb[0] = ncb[1] = 0;
			op = rnd() % 20;
			i = rnd() % Naudio;
			a = c = 0;
			switch (op) {
			case 0:
			case 1:
				if (caudio[i] != NULL)
					quickdrop(i);
				missing = rnd() % 8 == 0;
				y = quickfile(missing ? "MISSING.SND" : "SOUND.DAT");
				if (!missing)
					ends = y;
				x = rnd() % 4 == 0 && rnd() % 2;
				if (ends && rnd() % 2)
					x = 1;
				setallocfault(rnd() % 16 == 0);
				if (x) {
					y = rnd() % 3;
					z = (y == 0 || ends) && rnd() % 2;
					iaudio[i] = mcall("_AIL_quick_load_and_play", 3, ptr32("SOUND.DAT"), y, z, 0);
					caudio[i] = AIL_quick_load_and_play("SOUND.DAT", y, z);
				} else {
					iaudio[i] = mcall("_AIL_quick_load", 1, ptr32("SOUND.DAT"), 0, 0, 0);
					caudio[i] = AIL_quick_load("SOUND.DAT");
				}
				setallocfault(0);
				a = iaudio[i] != 0;
				c = caudio[i] != NULL;
				if (caudio[i] == NULL)
					iaudio[i] = 0;
				break;
			case 2:
				y = rnd() % Naudio;
				if (caudio[i] == NULL || caudio[y] != NULL)
					break;
				setallocfault(rnd() % 16 == 0);
				iaudio[y] = mcall("_AIL_quick_copy", 1, iaudio[i], 0, 0, 0);
				caudio[y] = AIL_quick_copy(caudio[i]);
				setallocfault(0);
				a = iaudio[y] != 0;
				c = caudio[y] != NULL;
				if (caudio[y] == NULL)
					iaudio[y] = 0;
				break;
			case 3:
			case 4:
				x = rnd() % 4 == 0 ? 0 : 1 + rnd() % 3;
				a = mcall("_AIL_quick_play", 2, iaudio[i], x, 0, 0);
				c = AIL_quick_play(caudio[i], x);
				break;
			case 5:
				mcall("_AIL_quick_halt", 1, iaudio[i], 0, 0, 0);
				AIL_quick_halt(caudio[i]);
				break;
			case 6:
				a = mcall("_AIL_quick_status", 1, iaudio[i], 0, 0, 0);
				c = AIL_quick_status(caudio[i]);
				break;
			case 7:
				if (rnd() % 2)
					i = quickplaying(i, 0);
				x = rnd() % 4 == 0 ? (uint32_t)-1 : rnd() % 2 ? 50 + rnd() % 150 : 4000 + rnd() % 40000;
				mcall("_AIL_quick_set_speed", 2, iaudio[i], x, 0, 0);
				AIL_quick_set_speed(caudio[i], x);
				break;
			case 8:
				if (rnd() % 2)
					i = quickplaying(i, rnd() % 2 ? 1 : 0);
				x = rnd() % 4 == 0 ? (uint32_t)-1 : rnd() % 128;
				y = rnd() % 4 == 0 ? (uint32_t)-1 : rnd() % 128;
				mcall("_AIL_quick_set_volume", 3, iaudio[i], x, y, 0);
				AIL_quick_set_volume(caudio[i], x, y);
				break;
			case 9:
				if (caudio[i] != NULL)
					quickdrop(i);
				else if (rnd() % 2) {
					mcall("L71db0", 1, 0, 0, 0, 0);
					quickunload(NULL);
				}
				break;
			case 10:
				apdig = apmdi = 0x5a5a5a5a;
				cpdig = (HDIGDRIVER)(uintptr_t)0x5a5a5a5a;
				cpmdi = (HMDIDRIVER)(uintptr_t)0x5a5a5a5a;
				x = rnd() % 4;
				mcall("_AIL_quick_unload", 2, x & 1 ? 0 : ptr32(&apdig), x & 2 ? 0 : ptr32(&apmdi), 0, 0);
				AIL_quick_unload(x & 1 ? NULL : &cpdig, x & 2 ? NULL : &cpmdi);
				a = (apdig == imagedig) | (apdig == 0x5a5a5a5a) << 1 | (apmdi == imagemdi) << 2 | (apmdi == 0x5a5a5a5a) << 3;
				c = (cpdig == ourdig) | (cpdig == (HDIGDRIVER)(uintptr_t)0x5a5a5a5a) << 1 | ((Xmidi*)cpmdi == ourmdi) << 2
					| (cpmdi == (HMDIDRIVER)(uintptr_t)0x5a5a5a5a) << 3;
				break;
			case 11:
				if (ourdig == NULL)
					break;
				filesdrop();
				off = rnd() % (Ndata/2);
				rndbytes(cdata + off, 0x4000);
				clamp(cdata + off, 0x4000);
				y = rnd() % 2;
				len = y ? rndwav(cdata + off, 0x4000) : rndvoc(cdata + off, 0x4000);
				if (rnd() % 8 == 0)
					cdata[off + (y ? 8 + rnd() % 4 : rnd() % 8)] = '#';
				memset(cdata + off + len, 0, Ntail);
				memcpy(adata + off, cdata + off, len + Ntail);
				x = rnd() % 4 == 0 ? rnd() % 4 - 1 : 0xffffffff;
				for (j = 0; j < ourdig->n_samples && csample(j)->status != SMP_FREE; j++)
					;
				fake = j < ourdig->n_samples && rnd() % 2;
				if (fake)
					eofcallback(j, 0x5a5a);
				y = mcall("_AIL_allocate_file_sample", 3, imagedig, ptr32(adata + off), x, 0);
				S = AIL_allocate_file_sample(ourdig, cdata + off, x);
				if (fake && csample(j)->status == SMP_FREE)
					eofcallback(j, 0);
				a = samplenum(0, y);
				c = samplenum(1, (uintptr_t)S);
				if (S != NULL && rnd() % 4 != 0) {
					mcall("_AIL_start_sample", 1, y, 0, 0, 0);
					AIL_start_sample(S);
				}
				break;
			case 12:
				if (ourdig == NULL)
					break;
				x = rnd() % ourdig->n_samples;
				y = 1 + rnd() % 0xffff;
				a = mcall("_AIL_register_EOF_callback", 2, isample(x), y, 0, 0);
				c = (U32)(uintptr_t)AIL_register_EOF_callback(csample(x), (AILSAMPLECB)(uintptr_t)y);
				a = a * 31 + mcall("_AIL_register_EOF_callback", 2, isample(x), 0, 0, 0);
				c = c * 31 + (U32)(uintptr_t)AIL_register_EOF_callback(csample(x), NULL);
				break;
			default:
				if (ourdig != NULL) {
					setactive(rnd() % 2);
					servesafe();
					midion();
					callpascal1(sym("L8e9c0"), imagedig);
					imageoff();
					digserve(ourdig);
				}
				if (ourmdi != NULL)
					midiserve(1 + rnd() % 8, 0);
				break;
			}
			if (!same(&a, &c, 4)) {
				fail("mssquick: operation %d on sound %d gives %#x, want %#x", op, i, c, a);
				return;
			}
			if (!samequick("mssquick") || (round % 4 == 1 && !sameapi("mssquick", "trace0", "trace"))) {
				fail("mssquick: after operation %d on sound %d", op, i);
				return;
			}
		}
		for (i = 0; i < Naudio; i++)
			if (caudio[i] != NULL)
				quickdrop(i);
		mcall("_AIL_quick_shutdown", 0, 0, 0, 0, 0);
		AIL_quick_shutdown();
		memset(iaudio, 0, sizeof iaudio);
		memset(caudio, 0, sizeof caudio);
		if (!mssstarted) {
			imagedig = 0;
			ourdig = NULL;
			imagemdi = imageseqs = 0;
			ourmdi = NULL;
		}
		if (!samequick("mssquick: AIL_quick_shutdown") || !sameapi("mssquick: AIL_quick_shutdown", "trace0", "trace"))
			return;
		if (ourmdi != NULL)
			midiuninstall();
		stopboth();
		imagedig = 0;
		ourdig = NULL;
	}
}

/*
 * Ours alone where the C departs from the assembly, which faults there
 * or goes past its tables: the channels outside 1 to 16, each beside
 * values a read past the channels would meet, the user data
 * past 15, the GTL prefixes of 128 bytes and empty, a message of no data
 * at MIDI_data's end, the indirect controllers without an ICA array and
 * below 0, a TIMB chunk past 251 timbres with a trap, the position
 * traced at NULL, the synthesizer's notes and roots past 127, a
 * synthesizer of 0 voices, a service rate of 0, and a prefix and a
 * suffix past the timbres' file's name.
 */
static int	ntimbres;	/* alltimbres's calls */

/* a timbre trap that installs every timbre itself */
static S32 AILCALLBACK
alltimbres(Xmidi *mdi, S32 bank, S32 patch)
{
	(void)mdi;
	(void)bank;
	(void)patch;
	ntimbres++;
	return 1;
}

static void
mssmidifixedtest(void)
{
	static U8 xmi[2048], ev[64], timb[sizeof xmitimb];
	static char longname[300], prefix[sizeof gtlprefix];
	static SEQUENCE seq;
	static Xmidi drv;
	S32 got[24], want[24], before[16];
	IO_PARMS io;
	Xmidi *mdi;
	SEQUENCE *S;
	HWAVESYNTH W;
	Memfile *m;
	U32 n, i, at;

	pcinit();
	dosreal = 1;
	countsreset();
	memcpy(timb, xmitimb, sizeof timb);
	memcpy(prefix, gtlprefix, sizeof prefix);
	apijunk();
	lowinit();
	closeall();
	dropmem("trace");
	envclear();
	envnames[0] = "MSS_DEBUG";
	envvalues[0] = "trace";
	setpits(0x8000, 8);
	AIL_startup();
	allocinit();
	aliason();
	midilow();
	for (i = 0; i < 20; i++)
		AIL_set_preference(i, AIL_preference[i]);
	AIL_set_preference(MDI_SERVICE_RATE, 120);
	AIL_set_preference(MDI_SEQUENCES, 4);
	AIL_set_preference(MDI_DEFAULT_VOLUME, 100);
	AIL_set_preference(MDI_DEFAULT_BEND_RANGE, 2);
	rndmididriver();
	insfail = 0;
	memset(&io, 0, sizeof io);
	io.IO = midiport;
	memset(got, 0, sizeof got);
	memset(want, 0, sizeof want);
	mdi = (Xmidi*)AIL_install_MDI_driver_image(&mididrv, sizeof mididrv, &io);
	got[0] = mdi != NULL;
	want[0] = 1;
	if (mdi == NULL) {
		same(got, want, sizeof got);
		fail("mssmidifixed: the driver does not install");
		return;
	}
	S = AIL_allocate_sequence_handle((HMDIDRIVER)mdi);
	if (S == NULL) {
		fail("mssmidifixed: no sequence");
		return;
	}
	S->FOR_loop_count[3] = 5;
	S->shadow.program[0] = 5;
	memcpy(&seq, S, sizeof seq);
	AIL_map_sequence_channel(S, 0, 3);
	AIL_map_sequence_channel(S, 17, 3);
	AIL_map_sequence_channel(S, 2, 0);
	AIL_map_sequence_channel(S, 2, 17);
	got[1] = memcmp(&seq, S, sizeof seq) == 0;
	got[2] = AIL_true_sequence_channel(S, 0) + AIL_true_sequence_channel(S, 17) + AIL_true_sequence_channel(S, (S32)0x80000000);
	mdi->lock[0] = 1;
	n = mdi->n_sequences;
	mdi->n_sequences = 1;
	mdi->locker[0] = (SEQUENCE*)(uintptr_t)1;
	memcpy(&drv, mdi, sizeof drv);
	AIL_release_channel(mdi, 0);
	AIL_release_channel(mdi, 17);
	got[3] = memcmp(&drv, mdi, sizeof drv) == 0;
	mdi->n_sequences = n;
	mdi->locker[0] = NULL;
	mdi->lock[0] = 0;
	want[1] = 1;
	want[3] = 1;
	memcpy(before, S->user_data, sizeof S->user_data);
	memcpy(before + 8, S->system_data, sizeof S->system_data);
	AIL_set_sequence_user_data(S, 16, 7);
	AIL_set_sequence_user_data(S, 0xffffffff, 7);
	got[4] = memcmp(before, S->user_data, sizeof S->user_data) == 0 && memcmp(before + 8, S->system_data, sizeof S->system_data) == 0
		&& memcmp(S + 1, "HSEQ", 4) == 0;
	got[5] = AIL_sequence_user_data(S, 16) + AIL_sequence_user_data(S, 1000);
	want[4] = 1;
	memset(longname, 'A', sizeof longname - 1);
	longname[sizeof longname - 1] = '\0';
	AIL_set_GTL_filename_prefix(longname);
	got[6] = strlen(gtlprefix);
	want[6] = 127;
	AIL_set_GTL_filename_prefix("");
	got[7] = strlen(gtlprefix);
	AIL_set_driver_directory(longname);
	got[8] = AIL_install_MDI_driver_file(longname, &io) == NULL;
	got[9] = strlen(gtlprefix) < sizeof gtlprefix;
	want[8] = 1;
	want[9] = 1;
	AIL_set_driver_directory("");
	mdi->message_count = 1;
	mdi->offset = 0x1ff;
	memset(mdi->DST->MIDI_data, 0, sizeof mdi->DST->MIDI_data);
	nmcalls[1] = 0;
	AIL_send_channel_voice_message(mdi, NULL, 0xf1, 0x12, 0x34);
	got[10] = nmcalls[1];
	got[11] = mdi->DST->MIDI_data[0] << 8 | mdi->DST->MIDI_data[1];
	want[10] = 2;
	want[11] = 0xf112;
	S->ICA = NULL;
	S->shadow.indirect[3] = 77;
	AIL_send_channel_voice_message(NULL, S, 0xb3, 0x73, 5);
	got[12] = S->shadow.indirect[3];
	want[12] = 5;
	memset(xmi, 0, sizeof xmi);
	memcpy(xmi, "FORM", 4);
	memcpy(xmi + 8, "XMID", 4);
	at = 12;
	memcpy(xmi + at, "TIMB", 4);
	put32be(xmi + at + 4, 2 + 2*300);
	put16le(xmi + at + 8, 300);
	for (i = 0; i < 300; i++) {
		xmi[at + 10 + 2*i] = i;
		xmi[at + 11 + 2*i] = i >> 8;
	}
	at += 10 + 600;
	n = 0;
	ev[n++] = 0xb3;
	ev[n++] = 0x73;
	ev[n++] = 0x90;
	ev[n++] = 1;
	ev[n++] = 0xff;
	ev[n++] = 0x2f;
	ev[n++] = 0;
	memcpy(xmi + at, "EVNT", 4);
	put32be(xmi + at + 4, n);
	memcpy(xmi + at + 8, ev, n);
	at += 8 + n;
	put32be(xmi + 4, at - 8);
	AIL_register_timbre_callback(mdi, alltimbres);
	ntimbres = 0;
	S->status = SEQ_DONE;
	got[13] = AIL_init_sequence(S, xmi, 0);
	got[14] = xmitimb[8] | xmitimb[9] << 8;
	got[15] = ntimbres;
	want[13] = 1;
	want[15] = 300;
	AIL_register_timbre_callback(mdi, NULL);
	AIL_register_ICA_array(S, ica[1] != NULL ? ica[1] : xmi);
	AIL_start_sequence(S);
	timercallback[(U32)mdi->timer / 4]((U32)(uintptr_t)mdi);
	got[16] = S->shadow.indirect[3];
	want[16] = -1;
	tracereset();
	traceindent = 0;
	AIL_sequence_position(S, NULL, NULL);
	m = findmem("trace");
	got[17] = m != NULL && m->size > 14 && memcmp(m->data + m->size - 14, "Result = 0:0\r\n", 14) == 0;
	want[17] = 1;
	AIL_end_sequence(S);
	W = AIL_create_wave_synthesizer(NULL, (HMDIDRIVER)mdi, xmi, 0);
	got[18] = W != NULL && W->n_voices == 0;
	if (W != NULL) {
		W->wave[2] = (WAVE_ENTRY*)xmi;
		nmcalls[1] = 0;
		AIL_send_channel_voice_message(mdi, NULL, 0x92, 60, 100);
		got[18] += nmcalls[1];
		AIL_destroy_wave_synthesizer(W);
	}
	want[18] = 2;
	AIL_uninstall_MDI_driver((HMDIDRIVER)mdi);
	memset(longname, 'B', 125);
	longname[125] = '\0';
	AIL_set_GTL_filename_prefix(longname);
	rndmididriver();
	testmddt.GTL_suffix = midistring(1);
	insfail = 0;
	io.IO = midiport;
	mdi = (Xmidi*)AIL_install_MDI_driver_image(&mididrv, sizeof mididrv, &io);
	got[20] = mdi != NULL && strlen(mdi->DST->GTL_filename) == 127 && memcmp(mdi->DST->GTL_filename + 124, "B.A", 3) == 0;
	want[20] = 1;
	if (mdi != NULL)
		AIL_uninstall_MDI_driver((HMDIDRIVER)mdi);
	AIL_set_preference(MDI_SERVICE_RATE, 0);
	rndmididriver();
	insfail = 0;
	io.IO = midiport;
	mdi = (Xmidi*)AIL_install_MDI_driver_image(&mididrv, sizeof mididrv, &io);
	got[19] = mdi != NULL && mdi->interval_time == 0;
	want[19] = 1;
	if (mdi != NULL)
		AIL_uninstall_MDI_driver((HMDIDRIVER)mdi);
	AIL_shutdown();
	envclear();
	closeall();
	dropmem("trace");
	allocinit();
	memcpy(xmitimb, timb, sizeof timb);
	memcpy(gtlprefix, prefix, sizeof prefix);
	if (!same(got, want, sizeof got))
		for (i = 0; i < nelem(got); i++)
			if (got[i] != want[i]) {
				fail("mssmidifixed: check %u gives %d, want %d", i, got[i], want[i]);
				break;
			}
}

enum
{
	Nsmf = 1<<15,	/* the events of a standard MIDI file the test converts at most */
};

typedef struct Smfev Smfev;

/* an event of a standard MIDI file, its time in the file's ticks */
struct Smfev
{
	U32	tick;
	U32	order;	/* its place in the file, to keep the order of events of a tick */
	U8	b[4];	/* its status and data, a meta event's type in b[1] */
	U32	tempo;	/* a tempo's microseconds a quarter */
	U8	*data;	/* a meta or system exclusive event's data */
	U32	len;
};

static Smfev	smf[Nsmf];

static int
smfcmp(const void *a, const void *b)
{
	const Smfev *x, *y;

	x = a;
	y = b;
	if (x->tick != y->tick)
		return x->tick < y->tick ? -1 : 1;
	return x->order < y->order ? -1 : x->order > y->order;
}

/* the number of 7 bits a byte at *p, *p past it */
static U32
smfvln(uint8_t **p, uint8_t *end)
{
	U32 v;

	v = 0;
	while (*p < end) {
		v = v << 7 | (**p & 0x7f);
		if ((*(*p)++ & 0x80) == 0)
			break;
	}
	return v;
}

/*
 * The events of the standard MIDI file at f of n bytes, its tracks
 * merged by time, in smf: their count, or -1 for another file. The
 * ticks of a quarter go to *division.
 */
static int
smfread(uint8_t *f, U32 n, U32 *division)
{
	uint8_t *p, *end;
	U32 tracks, t, len, tick, run, order;
	int ne;
	Smfev *e;

	if (n < 14 || memcmp(f, "MThd", 4) != 0)
		return -1;
	tracks = f[10] << 8 | f[11];
	*division = f[12] << 8 | f[13];
	p = f + 8 + (f[4] << 24 | f[5] << 16 | f[6] << 8 | f[7]);
	ne = 0;
	order = 0;
	for (t = 0; t < tracks && p + 8 <= f + n; t++) {
		len = (U32)p[4] << 24 | p[5] << 16 | p[6] << 8 | p[7];
		end = p + 8 + len;
		if (end > f + n)
			end = f + n;
		p += 8;
		tick = 0;
		run = 0;
		while (p < end && ne < (int)Nsmf) {
			tick += smfvln(&p, end);
			e = &smf[ne];
			memset(e, 0, sizeof *e);
			e->tick = tick;
			e->order = order++;
			if (*p == 0xff) {
				e->b[0] = 0xff;
				e->b[1] = p[1];
				p += 2;
				e->len = smfvln(&p, end);
				e->data = p;
				if (e->b[1] == 0x51 && e->len >= 3)
					e->tempo = (U32)p[0] << 16 | p[1] << 8 | p[2];
				p += e->len;
			} else if (*p == 0xf0 || *p == 0xf7) {
				e->b[0] = *p++;
				e->len = smfvln(&p, end);
				e->data = p;
				p += e->len;
			} else {
				if (*p & 0x80)
					run = *p++;
				e->b[0] = run;
				e->b[1] = *p++;
				if ((run & 0xf0) != 0xc0 && (run & 0xf0) != 0xd0)
					e->b[2] = *p++;
			}
			ne++;
		}
		p = end;
	}
	qsort(smf, ne, sizeof smf[0], smfcmp);
	return ne;
}

/*
 * The standard MIDI file at f of n bytes as XMIDI at x, as XMIDI's
 * converters write it: a FORM XDIR, a CAT XMID of one sequence, its
 * TIMB chunk of the programs it takes and its EVNT chunk, intervals of
 * 120 a second at its tempos, each note with its time, its notes' ends
 * dropped. It gives its bytes, or 0 for another file.
 */
static U32
smftoxmidi(uint8_t *f, U32 n, uint8_t *x, U32 max)
{
	static U8 used[16][128];
	U32 division, tempo, last, at, form, cat, ev, timb, k, i, j, d, iv;
	uint64_t us, ustick;
	int ne, ch, prog[16];

	ne = smfread(f, n, &division);
	if (ne <= 0 || division == 0 || (division & 0x8000))
		return 0;
	memcpy(x, "FORM", 4);
	put32be(x + 4, 14);
	memcpy(x + 8, "XDIRINFO", 8);
	put32be(x + 16, 2);
	put16le(x + 20, 1);
	cat = 22;
	memcpy(x + cat, "CAT ", 4);
	memcpy(x + cat + 8, "XMID", 4);
	form = cat + 12;
	memcpy(x + form, "FORM", 4);
	memcpy(x + form + 8, "XMID", 4);
	timb = form + 12;
	memset(used, 0, sizeof used);
	for (i = 0; i < 16; i++)
		prog[i] = 0;
	k = 0;
	for (i = 0; i < (U32)ne; i++)
		if ((smf[i].b[0] & 0xf0) == 0xc0)
			prog[smf[i].b[0] & 0xf] = smf[i].b[1] & 0x7f;
		else if ((smf[i].b[0] & 0xf0) == 0x90 && smf[i].b[2] != 0 && (smf[i].b[0] & 0xf) != 9) {
			ch = smf[i].b[0] & 0xf;
			if (!used[0][prog[ch]]) {
				used[0][prog[ch]] = 1;
				k++;
			}
		}
	memcpy(x + timb, "TIMB", 4);
	put32be(x + timb + 4, 2 + 2*k);
	put16le(x + timb + 8, k);
	j = 0;
	for (i = 0; i < 128; i++)
		if (used[0][i]) {
			x[timb + 10 + 2*j] = i;
			x[timb + 11 + 2*j] = 0;
			j++;
		}
	ev = timb + 10 + 2*k;
	memcpy(x + ev, "EVNT", 4);
	at = ev + 8;
	tempo = 500000;
	last = 0;
	us = 0;
	ustick = 0;
	iv = 0;
	for (i = 0; i < (U32)ne && at + 64 < max; i++) {
		us += (uint64_t)(smf[i].tick - last) * tempo / division;
		last = smf[i].tick;
		d = (U32)(us * 120 / 1000000) - iv;
		iv += d;
		for (; d > 0; d -= d > 127 ? 127 : d)
			x[at++] = d > 127 ? 127 : d;
		if (smf[i].b[0] == 0xff) {
			if (smf[i].b[1] == 0x51 && smf[i].tempo != 0)
				tempo = smf[i].tempo;
			if (smf[i].b[1] == 0x2f || smf[i].len > 32)
				continue;
			x[at++] = 0xff;
			x[at++] = smf[i].b[1];
			at += putvln(x + at, smf[i].len, 1);
			memcpy(x + at, smf[i].data, smf[i].len);
			at += smf[i].len;
		} else if (smf[i].b[0] == 0xf0 || smf[i].b[0] == 0xf7) {
			if (smf[i].len > 64)
				continue;
			x[at++] = smf[i].b[0];
			at += putvln(x + at, smf[i].len, 1);
			memcpy(x + at, smf[i].data, smf[i].len);
			at += smf[i].len;
		} else if ((smf[i].b[0] & 0xf0) == 0x90 && smf[i].b[2] != 0) {
			for (j = i + 1; j < (U32)ne; j++)
				if ((smf[j].b[0] == (0x80 | (smf[i].b[0] & 0xf)) || (smf[j].b[0] == smf[i].b[0] && smf[j].b[2] == 0))
				&& smf[j].b[1] == smf[i].b[1])
					break;
			ustick = j < (U32)ne ? (uint64_t)(smf[j].tick - smf[i].tick) * tempo / division : 500000;
			memcpy(x + at, smf[i].b, 3);
			at += 3;
			at += putvln(x + at, 1 + (U32)(ustick * 120 / 1000000), 1);
		} else if ((smf[i].b[0] & 0xf0) == 0x80 || (smf[i].b[0] & 0xf0) == 0x90)
			continue;
		else {
			memcpy(x + at, smf[i].b, (smf[i].b[0] & 0xf0) == 0xc0 || (smf[i].b[0] & 0xf0) == 0xd0 ? 2 : 3);
			at += (smf[i].b[0] & 0xf0) == 0xc0 || (smf[i].b[0] & 0xf0) == 0xd0 ? 2 : 3;
		}
	}
	x[at++] = 0xff;
	x[at++] = 0x2f;
	x[at++] = 0;
	put32be(x + ev + 4, at - ev - 8);
	put32be(x + form + 4, at - form - 8);
	put32be(x + cat + 4, at - cat - 8);
	return at;
}

/*
 * The game's files of the MIDI side: SETUP.MID, the setup's music,
 * converted to XMIDI by the test and played whole on both sides, its
 * timbres those of the FM drivers' library DRIVERS/SAMPLE.AD and
 * SAMPLE.OPL, which the test's driver installs, the sequence's volume
 * and tempo changed along, traced in part.
 */
static void
mssgamemiditest(void)
{
	static char *suffixes[2] = { ".AD", ".OPL" };
	IO_PARMS io;
	uint8_t *f, *gtl;
	uint32_t size, gsize, a, c, k, i, n;
	int round;

	f = readgame(".", "SETUP.MID", &size);
	gtl = readgame("DRIVERS", "SAMPLE.AD", &gsize);
	if (f == NULL || gtl == NULL) {
		free(f);
		free(gtl);
		return;
	}
	pcinit();
	redbookinit();
	dosreal = 1;
	countsreset();
	allocinit();
	setsym("Ld10f2", datasel());
	setsym("Ld10d6", addr(oldirq0));
	if (mdata[0] == NULL) {
		mdata[0] = lowalloc(Nmdata + Nmtail);
		mdata[1] = lowalloc(Nmdata + Nmtail);
		ica[0] = lowalloc(Ica);
		ica[1] = lowalloc(Ica);
	}
	memset(mdata[1], 0, Nmdata + Nmtail);
	n = smftoxmidi(f, size, mdata[1], Nmdata);
	free(f);
	if (n == 0) {
		fail("mssgamemidi: SETUP.MID is no standard MIDI file");
		free(gtl);
		return;
	}
	memcpy(mdata[0], mdata[1], Nmdata + Nmtail);
	for (round = 0; round < 2; round++) {
		startboth(round == 1);
		midilow();
		aliason();
		renumber();
		ncalls[0] = ncalls[1] = 0;
		nmcalls[0] = nmcalls[1] = 0;
		nmcb[0] = nmcb[1] = 0;
		midiprefs();
		mcall("_AIL_set_preference", 2, MDI_SERVICE_RATE, 120, 0, 0);
		AIL_set_preference(MDI_SERVICE_RATE, 120);
		mcall("_AIL_set_preference", 2, MDI_SEQUENCES, 2, 0, 0);
		AIL_set_preference(MDI_SEQUENCES, 2);
		rndmididriver();
		insfail = 0;
		snprintf(low(Lowmidi + 64), 64, "%s", suffixes[round]);
		testmddt.GTL_suffix = midistring(1);
		memcpy(low(Imagemddt), &testmddt, sizeof testmddt);
		memset(library, 0, sizeof library);
		for (i = 0; i + 6 <= gsize && gtl[i] != 0xff; i += 6)
			library[gtl[i + 1]][gtl[i] >> 3] |= 1 << (gtl[i] & 7);
		strcpy((char*)sym("Ld1b98"), "DRIVERS\\SAMPLE");
		strcpy(gtlprefix, "DRIVERS\\SAMPLE");
		memset(&io, 0, sizeof io);
		io.IO = midiport;
		for (i = 0; i < 16 && ourmdi == NULL; i++)
			if (!midiinstall(&io, 0) || !samemidi("mssgamemidi: the install")) {
				free(gtl);
				return;
			}
		if (ourmdi == NULL) {
			fail("mssgamemidi: the driver does not install: %s", AIL_error);
			break;
		}
		if (!seqsclear())
			break;
		rndbytes(ica[1], Ica);
		memcpy(ica[0], ica[1], Ica);
		if (round == 1) {
			alias(imagemdi, (uintptr_t)ourmdi);
			aliasarray(imageseqs, Imageseq, (uintptr_t)ourmdi->sequences, sizeof(SEQUENCE), ourmdi->n_sequences);
			aliasrange(ptr32(mdata[0]), (uintptr_t)mdata[1], Nmdata + Nmtail);
			aliasrange(ptr32(ica[0]), (uintptr_t)ica[1], Ica);
			tracereset();
		}
		a = mcall("_AIL_init_sequence", 3, iseq(0), ptr32(mdata[0]), 0, 0);
		c = AIL_init_sequence(cseq(0), mdata[1], 0);
		if (!same(&a, &c, 4) || !samemidi("mssgamemidi: AIL_init_sequence")) {
			fail("mssgamemidi: AIL_init_sequence gives %d, want %d", c, a);
			break;
		}
		mcall("_AIL_register_ICA_array", 2, iseq(0), ptr32(ica[0]), 0, 0);
		AIL_register_ICA_array(cseq(0), ica[1]);
		mcall("_AIL_start_sequence", 1, iseq(0), 0, 0, 0);
		AIL_start_sequence(cseq(0));
		for (k = 0; k < 400000 && cseq(0)->status == SEQ_PLAYING; k++) {
			nmcalls[0] = nmcalls[1] = 0;
			nmcb[0] = nmcb[1] = 0;
			if (k % 4000 == 1999) {
				a = 40 + k / 4000 % 80;
				mcall("_AIL_set_sequence_volume", 3, iseq(0), a, k % 3 * 500, 0);
				AIL_set_sequence_volume(cseq(0), a, k % 3 * 500);
				mcall("_AIL_set_sequence_tempo", 3, iseq(0), 60 + k / 4000 % 100, 0, 0);
				AIL_set_sequence_tempo(cseq(0), 60 + k / 4000 % 100, 0);
			}
			midiserve(1, 0);
			if (k % 64 == 0 && (!samemidi("mssgamemidi") || (round == 1 && k < 20000 && !sameapi("mssgamemidi", "trace0", "trace")))) {
				fail("mssgamemidi: after %u services", k);
				free(gtl);
				return;
			}
			if (round == 1 && k == 20000) {
				tracing = 0;
				setsym("L11f924", 0);
			}
		}
		if (cseq(0)->status == SEQ_PLAYING) {
			fail("mssgamemidi: SETUP.MID plays on after %u services", k);
			break;
		}
		if (!samemidi("mssgamemidi: the end"))
			break;
		midiuninstall();
		stopboth();
	}
	free(gtl);
}

/*
 * For asmk.c's tests of smkmss.asm, which plays Smacker's sound through
 * MSS: MSS started on both sides as mssgamesamples starts it, the test's
 * digital driver installed on both where install is set, its handles in
 * *image and *ours, 0 when the install differs. Where install is 0 the
 * driver's image stays ready, as mssdigimage gives it.
 */
int
mssdigup(int install, uint32_t *image, void **ours)
{
	Timers t;
	IO_PARMS io;
	int32_t args[1];
	U32 i;

	pcinit();
	dosreal = 1;
	countsreset();
	allocinit();
	setsym("Ld10f2", datasel());
	setsym("Ld10d6", addr(oldirq0));
	if (adata == NULL) {
		adata = lowalloc(Ndata + Ntail);
		cdata = lowalloc(Ndata + Ntail);
		memset(adata + Ndata, 0, Ntail);
		memset(cdata + Ndata, 0, Ntail);
	}
	apijunk();
	rndtimers(&t);
	slowtimers(&t);
	t.depth = 0;
	t.locks = 0;
	t.ticks %= 1000;
	settimers(&t);
	lowinit();
	closeall();
	envclear();
	digenv();
	i = 1 + rnd() % 0xffff;
	setpits(i, 4 + rnd() % 16);
	imageon();
	abicall(sym("_AIL_startup"), 0, args);
	imageoff();
	setsym("Ld10da", codesel());
	AIL_startup();
	allocinit();
	ncalls[0] = ncalls[1] = 0;
	ncb[0] = ncb[1] = 0;
	digprefs();
	renumber();
	imagedig = 0;
	ourdig = NULL;
	imagesamples = 0;
	if (install) {
		rndio(&io);
		io.IO = 0x220;
		if (!diginstall(&io) || !samedig("smkmss: AIL_install_DIG_driver_image"))
			return 0;
	} else {
		rnddigdriver();
		fixddt(&testddt);
		memcpy(low(Imageddt), &testddt, sizeof testddt);
	}
	*image = imagedig;
	*ours = ourdig;
	return 1;
}

/* The test's digital driver's image, both sides', its bytes in *size. */
void*
mssdigimage(uint32_t *size)
{
	*size = sizeof digdrv;
	return &digdrv;
}

/* The digital drivers the image and ours installed themselves, image and ours, the image's samples found. */
void
mssdigset(uint32_t image, void *ours)
{
	imagedig = image;
	ourdig = ours;
	imagesamples = 0;
	if (imagedig != 0)
		memcpy(&imagesamples, (uint8_t*)(uintptr_t)imagedig + 0x60, 4);
}

/* The image called with the test's PC where on is set, or ours. */
void
mssimage(int on)
{
	if (on)
		imageon();
	else
		imageoff();
}

/*
 * The digital driver served on side s, the image's (0) with the half
 * it plays set and the samples made safe on both sides, ours (1) after:
 * through IRQ 0's handler and the timers where irq is set, else
 * straight.
 */
void
mssdigserve(int s, int half, int irq)
{
	if (ourdig == NULL)
		return;
	if (s == 0) {
		setactive(half);
		servesafe();
		imageon();
		if (irq)
			callirq0(sym("L8c312"));
		else
			callpascal1(sym("L8e9c0"), imagedig);
		imageoff();
		return;
	}
	if (irq)
		msstick();
	else
		digserve(ourdig);
}

/* The n bytes at p named on side s as MSS's blocks are, so that both sides' names of them compare. */
void
mssblock(int s, void *p, uint32_t n)
{
	numblock(s, p, n);
}

/* Whether both sides' digital drivers, samples, callbacks and API agree, a failure reported after what. */
int
mssdigsame(char *what)
{
	return samedig(what) && sameapi(what, "trace0", "trace");
}

/* MSS shut down on both sides. */
void
mssdigdown(void)
{
	int32_t args[1];

	imageon();
	abicall(sym("_AIL_shutdown"), 0, args);
	imageoff();
	AIL_shutdown();
	imagedig = 0;
	ourdig = NULL;
	imagesamples = 0;
	closeall();
	allocinit();
}

Test amsstests[] = {
	{ "mixmerge", mixmergetest, NULL },
	{ "mixdecode", mixdecodetest, NULL },
	{ "mixout", mixouttest, NULL },
	{ "mixsample", mixsampletest, NULL },
	{ "mixcopy", mixcopytest, NULL },
	{ "mixclear", mixcleartest, NULL },
	{ "mixmusic", mixmusictest, "MUSIC" },
	{ "mssfile", mssfiletest, NULL },
	{ "msstimers", msstimerstest, NULL },
	{ "mssclock", mssclocktest, NULL },
	{ "mssticks", msstickstest, NULL },
	{ "mssstartup", mssstartuptest, NULL },
	{ "msssprintf", msssprintftest, NULL },
	{ "msstrace", msstracetest, NULL },
	{ "mssdrivers", mssdriverstest, NULL },
	{ "mssini", mssinitest, NULL },
	{ "mssdigital", mssdigitaltest, NULL },
	{ "mssgamesamples", mssgamesamplestest, "SAMPLES.HQR" },
	{ "mssstreams", mssstreamstest, NULL },
	{ "mssgamestreams", mssgamestreamstest, "MUSIC" },
	{ "mssredbook", mssredbooktest, NULL },
	{ "mssmidi", mssmiditest, NULL },
	{ "msswave", msswavetest, NULL },
	{ "mssquick", mssquicktest, NULL },
	{ "mssmidifixed", mssmidifixedtest, NULL },
	{ "mssgamemidi", mssgamemiditest, "SETUP.MID" },
};
int namsstests = nelem(amsstests);
