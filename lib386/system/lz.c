#include <stdint.h>
#include <system/adeline.h>
#include <system/lz.h>

/*
 * The byte ExpandLZ patches into its add of a copy's length, at its
 * label PatchBlockSize: the shortest copy, 2 until the first patch.
 * The add takes it signed.
 */
U8	patch_PatchBlockSize = 2;

/*
 * ExpandLZ is lz.asm ExpandLZ: DecompSize bytes into Dst from Src, a
 * byte of flags before each 8 items, its low bit the first's: a set
 * flag a byte that follows, a clear one a word, its low 4 bits a copy's
 * length less MinBloc and the others its distance back less 1. A copy
 * of the byte before repeats it, by words but a byte where the
 * destination is odd, and the others go by words, after a byte where
 * the length is odd.
 */
void
ExpandLZ(void *Dst, void *Src, U32 DecompSize, U32 MinBloc)
{
	U8 *d, *s, *from, info, bits, c;
	U32 left, n, k;
	S32 back;

	patch_PatchBlockSize = (U8)MinBloc;
	d = Dst;
	s = Src;
	left = DecompSize;
	/*
	 * FIXED: LBA2.DOS and LBA2.EXE end at a count of exactly 0, so that
	 * a copy past the end of damaged data, or a size of 0, runs on
	 * through memory. The assembly and the C end at 0 or below, here
	 * and after each copy. Taken from the Classic 3.2.4.
	 */
	if ((S32)left <= 0)
		return;
	bits = 8;
	for (;;) {
		info = *s++;
		do {
			if (info & 1) {
				info >>= 1;
				*d++ = *s++;
				if (--left == 0)
					return;
				continue;
			}
			info >>= 1;
			n = PeekU16(s);
			back = -(S32)(n >> 4) - 1;
			n &= 15;
			s += 2;
			n += (U32)(S8)patch_PatchBlockSize;
			from = d + back;
			left -= n;
			if (back == -1) {
				c = *from;
				if ((uintptr_t)d & 1) {
					*d++ = c;
					n--;
				}
				for (k = n >> 1; k != 0; k--) {
					d[0] = c;
					d[1] = c;
					d += 2;
				}
				if (n & 1)
					*d++ = c;
			} else {
				if (n & 1)
					*d++ = *from++;
				for (k = n >> 1; k != 0; k--) {
					PokeU16(d, PeekU16(from));
					d += 2;
					from += 2;
				}
			}
			if ((S32)left <= 0)
				return;
		} while (--bits != 0);
		bits = 8;
	}
}
