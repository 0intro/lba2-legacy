#include <stddef.h>
#include <stdint.h>
#include <string.h>

/*
 * Watcom C/C++ 10.6's rand, srand and qsort, written from LBA2.DOS's
 * (clib3r.lib's rand and qsort modules) and held to them by asmoracle:
 * the game's chances come from rand, and the order qsort leaves equal
 * elements in is the order the holomap and the menus draw them in.
 * sys/compat.h gives the 1997 code these for the C library's.
 */

typedef int	Cmp(const void*, const void*);

static uint32_t	randseed = 1;

/* watcomrand is Watcom's rand (LBA2.DOS 0x58608). */
int
watcomrand(void)
{
	randseed = randseed*0x41c64e6d + 0x3039;
	return randseed>>16 & 0x7fff;
}

/* watcomsrand is Watcom's srand (LBA2.DOS 0x5862c). */
void
watcomsrand(unsigned seed)
{
	randseed = seed;
}

/* the n bytes at a and b exchanged, a word at a time, then a byte (LBA2.DOS 0x63e58) */
static void
swap(char *a, char *b, size_t n)
{
	char t[4];

	for (; n >= 4; n -= 4, a += 4, b += 4) {
		memcpy(t, b, 4);
		memcpy(b, a, 4);
		memcpy(a, t, 4);
	}
	for (; n > 0; n--, a++, b++) {
		t[0] = *b;
		*b = *a;
		*a = t[0];
	}
}

/* the words at a and b exchanged, as qsort does in place */
static void
swap4(char *a, char *b)
{
	uint32_t x, y;

	memcpy(&x, a, 4);
	memcpy(&y, b, 4);
	memcpy(a, &y, 4);
	memcpy(b, &x, 4);
}

/* the median of a, b and c, compared in this order (LBA2.DOS 0x63e7e) */
static char*
med3(char *a, char *b, char *c, Cmp *cmp)
{
	if (cmp(a, b) > 0) {
		if (cmp(a, c) <= 0)
			return a;
		return cmp(b, c) > 0 ? b : c;
	}
	if (cmp(a, c) >= 0)
		return a;
	return cmp(b, c) > 0 ? c : b;
}

/*
 * watcomqsort is Watcom's qsort (LBA2.DOS 0x63ed6), Bentley and McIlroy's
 * with its comparisons and exchanges in the same order: below 16
 * elements a pass of insertion along every third element from the
 * first, then one along all of them. Above, the middle element, or the
 * median of the first, middle and last past 29, or of the medians of
 * three spread triples past 42, partitions in three, the elements equal
 * to it gathered at both ends and swapped to the middle, the smaller
 * part sorted first and the other stacked. A word-sized element of
 * aligned memory is swapped in place and the pivot read into a copy,
 * other sizes are exchanged by bytes, the pivot swapped to the front.
 */
void
watcomqsort(void *base, size_t n, size_t size, Cmp *cmp)
{
	char *a, *pa, *pb, *pc, *pd, *pl, *pm, *pn, *pv, *pi, *pj, *stkbase[32];
	size_t stkn[32], d, gap, r1, r2, s;
	int swaptype, sp, r;
	uint32_t v;

	a = base;
	if (((uintptr_t)a | size) & 3)
		swaptype = 2;
	else
		swaptype = size > 4;
	sp = 0;
	for (;;) {
		if (n >= 16) {
			pm = a + (n>>1)*size;
			if (n > 29) {
				pl = a;
				pn = a + (n - 1)*size;
				if (n > 42) {
					d = (n>>3) * size;
					pl = med3(pl, pl + d, pl + 2*d, cmp);
					pm = med3(pm - d, pm, pm + d, cmp);
					pn = med3(pn - 2*d, pn - d, pn, cmp);
				}
				pm = med3(pl, pm, pn, cmp);
			}
			if (swaptype != 0) {
				pv = a;
				swap(pv, pm, size);
			} else {
				pv = (char*)&v;
				memcpy(&v, pm, 4);
			}
			pa = pb = a;
			pc = pd = a + (n - 1)*size;
			for (;;) {
				while (pb <= pc && (r = cmp(pb, pv)) <= 0) {
					if (r == 0) {
						if (swaptype != 0)
							swap(pa, pb, size);
						else
							swap4(pa, pb);
						pa += size;
					}
					pb += size;
				}
				while (pc >= pb && (r = cmp(pc, pv)) >= 0) {
					if (r == 0) {
						if (swaptype != 0)
							swap(pc, pd, size);
						else
							swap4(pc, pd);
						pd -= size;
					}
					pc -= size;
				}
				if (pb > pc)
					break;
				if (swaptype != 0)
					swap(pb, pc, size);
				else
					swap4(pb, pc);
				pb += size;
				pc -= size;
			}
			pn = a + n*size;
			s = (ptrdiff_t)(pa - a) < (ptrdiff_t)(pb - pa) ? (size_t)(pa - a) : (size_t)(pb - pa);
			if (s > 0)
				swap(a, pb - s, s);
			s = (size_t)(pd - pc) < (size_t)(pn - pd) - size ? (size_t)(pd - pc) : (size_t)(pn - pd) - size;
			if (s > 0)
				swap(pb, pn - s, s);
			r1 = pb - pa;
			r2 = pd - pc;
			if (r2 >= r1) {
				stkbase[sp] = pn - r2;
				stkn[sp] = r2 / size;
				n = r1 / size;
				sp++;
				continue;
			}
			if (r1 > size) {
				stkbase[sp] = a;
				stkn[sp] = r1 / size;
				a = pn - r2;
				n = r2 / size;
				sp++;
				continue;
			}
		} else if (n > 1) {
			pn = a + n*size;
			for (gap = 3*size; (ptrdiff_t)gap > 0; gap -= 2*size)
				for (pi = a + gap; pi < pn; pi += gap)
					for (pj = pi; pj > a && cmp(pj - gap, pj) > 0; pj -= gap)
						if (swaptype != 0)
							swap(pj, pj - gap, size);
						else
							swap4(pj - gap, pj);
		}
		if (sp == 0)
			return;
		sp--;
		a = stkbase[sp];
		n = stkn[sp];
	}
}
