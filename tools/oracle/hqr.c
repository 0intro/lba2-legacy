#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "abi.h"
#include "asmoracle.h"

/*
 * The entries of the game's HQR files, for the tests on its data, read
 * as lib386/system/hqfile.c reads them: the file opens with a table of
 * longs, each an entry's offset, the last the file's end, and an entry
 * opens with its header, the size it expands to, the size it takes, and
 * its method, a word: 0 stored, 1 LZSS and 2 LZMIT, which ExpandLZ
 * expands by copies of 2 and 3 bytes and more, in place from the end of
 * a buffer of RECOVER_AREA bytes more.
 */

enum
{
	Header = 10,	/* an entry's header */
	Recover = 512,	/* lz.h's RECOVER_AREA */
};

static uint32_t
get32(const uint8_t *p)
{
	return p[0] | p[1]<<8 | p[2]<<16 | (uint32_t)p[3]<<24;
}

/* The game's file name, open, or NULL. */
static FILE*
gamefile(char *name)
{
	char path[1024];
	int n;

	if (gamedir == NULL)
		return NULL;
	n = snprintf(path, sizeof path, "%s/%s", gamedir, name);
	if (n < 0 || (size_t)n >= sizeof path)
		return NULL;
	return fopen(path, "rb");
}

/*
 * size bytes at d expanded from s, as ExpandLZ does: a byte of 8 flags
 * before 8 items, a set flag a byte that follows, a clear one a word,
 * its low 4 bits a count less min and its high 12 an offset back less
 * 1.
 */
static void
expand(uint8_t *d, const uint8_t *s, uint32_t size, uint32_t min)
{
	uint8_t *end, *from;
	uint32_t w, n, bit;

	end = d + size;
	while (d < end) {
		bit = *s++ | 0x100;
		for (; bit != 1 && d < end; bit >>= 1) {
			if (bit & 1) {
				*d++ = *s++;
				continue;
			}
			w = s[0] | s[1]<<8;
			s += 2;
			from = d - (w >> 4) - 1;
			for (n = (w & 15) + min; n != 0 && d < end; n--)
				*d++ = *from++;
		}
	}
}

/*
 * Entry index of the game's file name, in a buffer malloc'd, its size
 * in *size, or NULL where the file or the entry is missing.
 */
void*
hqr(char *name, int index, uint32_t *size)
{
	FILE *f;
	uint8_t h[Header], *b;
	uint32_t off, n, packed;
	int method;

	if ((f = gamefile(name)) == NULL)
		return NULL;
	b = NULL;
	if (fread(h, 1, 4, f) != 4 || index < 0 || (uint32_t)index*4 >= get32(h))
		goto out;
	if (fseek(f, 4L*index, SEEK_SET) != 0 || fread(h, 1, 4, f) != 4 || (off = get32(h)) == 0)
		goto out;
	if (fseek(f, (long)off, SEEK_SET) != 0 || fread(h, 1, Header, f) != Header)
		goto out;
	n = get32(h);
	packed = get32(h+4);
	method = h[8] | h[9]<<8;
	if (method > 2 || (method != 0 && packed > n + Recover))
		goto out;
	b = malloc(n + Recover);
	if (b == NULL)
		goto out;
	if (method == 0) {
		if (fread(b, 1, n, f) != n)
			goto bad;
	} else {
		if (fread(b + n - packed + Recover, 1, packed, f) != packed)
			goto bad;
		expand(b, b + n - packed + Recover, n, method + 1);
	}
	*size = n;
	goto out;
bad:
	free(b);
	b = NULL;
out:
	fclose(f);
	return b;
}

/*
 * Entry index of the game's file name as the file holds it, in a buffer
 * malloc'd, its size expanded in *size, packed in *packed, and its
 * method in *method, or NULL where the file or the entry is missing.
 */
void*
hqrpacked(char *name, int index, uint32_t *size, uint32_t *packed, int *method)
{
	FILE *f;
	uint8_t h[Header], *b;
	uint32_t off, n;

	if ((f = gamefile(name)) == NULL)
		return NULL;
	b = NULL;
	if (fread(h, 1, 4, f) != 4 || index < 0 || (uint32_t)index*4 >= get32(h))
		goto out;
	if (fseek(f, 4L*index, SEEK_SET) != 0 || fread(h, 1, 4, f) != 4 || (off = get32(h)) == 0)
		goto out;
	if (fseek(f, (long)off, SEEK_SET) != 0 || fread(h, 1, Header, f) != Header)
		goto out;
	*size = get32(h);
	*method = h[8] | h[9]<<8;
	n = *method == 0 ? *size : get32(h+4);
	*packed = n;
	b = malloc(n + 1);
	if (b != NULL && fread(b, 1, n, f) != n) {
		free(b);
		b = NULL;
	}
out:
	fclose(f);
	return b;
}

/* The entries of the game's file name, 0 where it is missing. */
int
hqrentries(char *name)
{
	FILE *f;
	uint8_t h[4];
	int n;

	if ((f = gamefile(name)) == NULL)
		return 0;
	n = 0;
	if (fread(h, 1, 4, f) == 4)
		n = (int)(get32(h) / 4) - 1;
	fclose(f);
	return n;
}
