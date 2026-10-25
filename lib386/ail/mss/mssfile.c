#include <stdint.h>
#include <ail/mss.h>
#include <ail/mssdos.h>
#include <ail/mssint.h>

/* the errors of AIL_file_error */
enum
{
	AIL_OUT_OF_MEMORY = 2,
	AIL_FILE_NOT_FOUND = 3,
	AIL_CANT_WRITE_FILE = 4,
	AIL_CANT_READ_FILE = 5,
};

/* mssfile.asm's _DATA at Lcf998 */
S32	AIL_file_err;	/* the last error of the files */
AILMEMALLOCCB	AIL_mem_malloc;	/* MSS's allocator, AIL_startup's */
AILMEMFREECB	AIL_mem_free;

/*
 * AIL_file_append is mssfile.asm L6fed0: len bytes of buf at the end of
 * the file, which it makes if missing: 1, or 0 and the error set. A
 * short write leaves the file open.
 */
S32
AIL_file_append(char *filename, void *buf, U32 len)
{
	S32 h;

	AIL_file_err = 0;
	h = mssappend(filename);
	if (h == 0 || h == -1) {
		AIL_file_err = AIL_CANT_WRITE_FILE;
		return 0;
	}
	if (msswrite(h, buf, len) != len) {
		AIL_file_err = AIL_CANT_WRITE_FILE;
		return 0;
	}
	mssclose(h);
	return 1;
}

/*
 * AIL_file_write is mssfile.asm L6ff60: the file made of len bytes of
 * buf, as AIL_file_append.
 */
S32
AIL_file_write(char *filename, void *buf, U32 len)
{
	S32 h;

	AIL_file_err = 0;
	h = msscreate(filename);
	if (h == 0 || h == -1) {
		AIL_file_err = AIL_CANT_WRITE_FILE;
		return 0;
	}
	if (msswrite(h, buf, len) != len) {
		AIL_file_err = AIL_CANT_WRITE_FILE;
		return 0;
	}
	mssclose(h);
	return 1;
}

/*
 * AIL_file_read is mssfile.asm L6fff0: the file into dest, or into a
 * block allocated where dest is NULL, the file's size in its first long
 * and the file after it where dest is -1. It gives the block, or NULL
 * and the error set.
 */
void*
AIL_file_read(char *filename, void *dest)
{
	S32 h;
	U32 size;
	U8 *buf, *data;

	AIL_file_err = 0;
	h = mssopen(filename, 0);
	if (h == 0 || h == -1) {
		AIL_file_err = AIL_FILE_NOT_FOUND;
		return NULL;
	}
	size = mssseek(h, 0, 2);
	mssseek(h, 0, 0);
	if (dest == NULL || dest == (void*)-1)
		buf = AIL_mem_alloc_lock(size + 4);
	else
		buf = dest;
	data = buf;
	if (buf == NULL) {
		AIL_file_err = AIL_OUT_OF_MEMORY;
		mssclose(h);
		return NULL;
	}
	if (dest == (void*)-1) {
		data = buf + 4;
		*(U32*)buf = size;
	}
	if (mssread(h, data, size) != size) {
		if ((U8*)dest != buf && buf != NULL) {
			AIL_vmm_unlock(buf, ((U32*)buf)[-1]);
			AIL_mem_free(buf - 4);
		}
		AIL_file_err = AIL_CANT_READ_FILE;
		mssclose(h);
		return NULL;
	}
	mssclose(h);
	return buf;
}

/* AIL_file_size is mssfile.asm L700f0: the file's bytes, or -1 and the error set */
S32
AIL_file_size(char *filename)
{
	S32 h, size;

	AIL_file_err = 0;
	h = mssopen(filename, 0);
	if (h == 0 || h == -1) {
		AIL_file_err = AIL_FILE_NOT_FOUND;
		return -1;
	}
	size = mssseek(h, 0, 2);
	if (size == -1)
		AIL_file_err = AIL_CANT_READ_FILE;
	mssclose(h);
	return size;
}

/* AIL_file_error is mssfile.asm L70150: the last error of the files, 0 for none */
S32
AIL_file_error(void)
{
	return AIL_file_err;
}

/*
 * AIL_vmm_lock_range is mssfile.asm's: on DOS the pages from p1 to p2
 * locked for DPMI, on a host, which pages for itself, 1 for success.
 */
S32 AILCALL
AIL_vmm_lock_range(void *p1, void *p2)
{
	(void)p1;
	(void)p2;
	return 1;
}

/* AIL_vmm_unlock_range is mssfile.asm's: the pages unlocked, as above */
S32 AILCALL
AIL_vmm_unlock_range(void *p1, void *p2)
{
	(void)p1;
	(void)p2;
	return 1;
}

/* AIL_vmm_unlock is mssfile.asm's: size bytes from start unlocked */
S32 AILCALL
AIL_vmm_unlock(void *start, U32 size)
{
	return AIL_vmm_unlock_range(start, (U8*)start + size - 1);
}

/* AIL_vmm_lock is mssfile.asm's: size bytes from start locked */
S32 AILCALL
AIL_vmm_lock(void *start, U32 size)
{
	return AIL_vmm_lock_range(start, (U8*)start + size - 1);
}

/*
 * mssdosfree is mssfile.asm L702e0, which gives DPMI back the block of
 * DOS's memory of the selector sel: on a host, MSS's block.
 */
void
mssdosfree(void *linear, U32 realfar, U32 sel)
{
	(void)realfar;
	(void)sel;
	AIL_mem_free(linear);
}

/*
 * mssdosalloc is mssfile.asm L70320, which takes a block of DOS's
 * memory from DPMI: on a host, from MSS's allocator, its real-mode
 * address and selector 0. It gives 1, the block locked, or 0.
 */
S32
mssdosalloc(U32 paragraphs, void **linear, U32 *realfar, U32 *sel)
{
	U8 *p;

	p = AIL_mem_malloc(paragraphs * 16);
	if (p == NULL)
		return 0;
	*realfar = 0;
	*sel = 0;
	*linear = p;
	AIL_vmm_lock_range(p, p + paragraphs*16 - 1);
	return 1;
}

/*
 * AIL_mem_free_lock is mssfile.asm L703b0: a block of AIL_mem_alloc_lock
 * unlocked and given back.
 */
void
AIL_mem_free_lock(void *ptr)
{
	U8 *p;

	p = ptr;
	if (p == NULL)
		return;
	AIL_vmm_unlock_range(p, p + ((U32*)p)[-1] - 1);
	AIL_mem_free(p - 4);
}

/*
 * AIL_mem_alloc_lock is mssfile.asm L703e0: size bytes from MSS's
 * allocator, locked, their size and 4 in the long before them, or NULL.
 */
void*
AIL_mem_alloc_lock(U32 size)
{
	U8 *p;

	size += 4;
	p = AIL_mem_malloc(size);
	if (p == NULL)
		return NULL;
	AIL_vmm_lock_range(p, p + size - 1);
	*(U32*)p = size;
	return p + 4;
}

/* AIL_mem_use_free is mssfile.asm L70410: MSS's freeing, the old one given */
AILMEMFREECB
AIL_mem_use_free(AILMEMFREECB fn)
{
	AILMEMFREECB old;

	old = AIL_mem_free;
	AIL_mem_free = fn;
	return old;
}

/* AIL_mem_use_malloc is mssfile.asm L70420: MSS's allocator, the old one given */
AILMEMALLOCCB
AIL_mem_use_malloc(AILMEMALLOCCB fn)
{
	AILMEMALLOCCB old;

	old = AIL_mem_malloc;
	AIL_mem_malloc = fn;
	return old;
}
