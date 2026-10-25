#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

/*
 * lowalloc(n): n bytes below 2 GB, where the old code's pointers kept in
 * 32 bits hold, as the port's arena lies: mmap's MAP_32BIT on amd64's
 * Linux, VirtualAlloc from 256 MB up on 64-bit Windows, malloc on the
 * 32-bit hosts. It exits where it finds none.
 */

static void*
nomem(size_t n)
{
	fprintf(stderr, "lowalloc: no %lu bytes below 2 GB\n", (unsigned long)n);
	exit(2);
	return NULL;
}

#if defined(_WIN64)
#include <windows.h>

void*
lowalloc(size_t n)
{
	uintptr_t a;
	void *p;

	for (a = (uintptr_t)1<<28; a < (uintptr_t)1<<31; a += (uintptr_t)1<<24) {
		p = VirtualAlloc((void*)a, n, MEM_COMMIT|MEM_RESERVE, PAGE_READWRITE);
		if (p != NULL)
			return p;
	}
	return nomem(n);
}
#elif defined(__linux__) && defined(__x86_64__)
#include <sys/mman.h>

void*
lowalloc(size_t n)
{
	void *p;

	p = mmap(NULL, n, PROT_READ|PROT_WRITE, MAP_PRIVATE|MAP_ANONYMOUS|MAP_32BIT, -1, 0);
	if (p == MAP_FAILED)
		return nomem(n);
	return p;
}
#else
void*
lowalloc(size_t n)
{
	void *p;

	p = malloc(n);
	if (p == NULL)
		return nomem(n);
	return p;
}
#endif

/*
 * portfopen, portfclose and portexit are sys/compat.h's names for
 * fopen, fclose and exit, which the tests and the translations compiled
 * with it call: the C library's here, on the host's paths, where the
 * port's files and its program are absent.
 */
FILE*
portfopen(const char *name, const char *mode)
{
	return fopen(name, mode);
}

int
portfclose(FILE *f)
{
	return fclose(f);
}

void
portexit(int status)
{
	exit(status);
}
