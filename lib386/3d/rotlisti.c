#include <stdint.h>
#include <system/adeline.h>
#include <3d/datamat.h>
#include <3d/rotlist.h>

/*
 * rotlisti.asm's code that RotateListI and rotralii.asm's
 * RotTransListI patch before they run NextPointRotListI, each site
 * named by its label: what the assembly writes into the instruction
 * there. The deltas are Src less Dst in bytes, which NextPointRotListI
 * reads a point at from its place in Dst, their 32 bits taking Src and
 * Dst within 2 GB of each other.
 */
S32	patch_Delta0;	/* to a point's X */
S32	patch_Delta1;	/* to its Y */
S32	patch_Delta2;	/* to its Z */
S32	patch_M11, patch_M12, patch_M13;	/* the matrix's rotation */
S32	patch_M21, patch_M23;
S32	patch_M22_M32;	/* M22 less M32, the sum M32 began taken into M22 */
S32	patch_M31, patch_M32, patch_M33;
S32	patch_MTX, patch_MTY, patch_MTZ;	/* each row's 2^13 and translation in 2.14, less its first two terms' product */
uintptr_t	patch_End;	/* Dst's end */

/* the word at d plus delta, as movsx reads it */
static U32
word(U8 *d, S32 delta)
{
	const U8 *p;

	p = (const U8*)((uintptr_t)d + (uintptr_t)(intptr_t)delta);
	return (U32)(S32)(S16)(p[0] | p[1]<<8);
}

/* the long v at p, its first byte the lowest */
static void
put32(U8 *p, U32 v)
{
	p[0] = (U8)v;
	p[1] = (U8)(v >> 8);
	p[2] = (U8)(v >> 16);
	p[3] = (U8)(v >> 24);
}

/*
 * NextPointRotListI is rotlisti.asm NextPointRotListI: each point of Dst
 * up to patch_End the point at its place plus the deltas turned and
 * moved by the patched matrix, each row's first two terms by Winograd's
 * product, (x + M12)(y + M11) less xy and M11 M12. The assembly writes X
 * and the words after it as a long, then Y as a word, then Z and Grp as
 * a long.
 */
void
NextPointRotListI(TYPE_VT16 *Dst)
{
	U8 *d;
	U32 x, y, z, xy, a, b, c, e;

	d = (U8*)Dst;
	/*
	 * FIXED: LBA2.DOS and LBA2.EXE test the end after each point for its
	 * very address, so that from a count of 0 or less they run through
	 * memory. The assembly and the C test before each point that it
	 * lies below the end.
	 */
	while ((uintptr_t)d < patch_End) {
		x = word(d, patch_Delta0);
		y = word(d, patch_Delta1);
		b = x + (U32)patch_M12;
		e = y + (U32)patch_M11;
		a = x;
		xy = x * y;
		z = word(d, patch_Delta2);
		b *= e;
		d += 8;
		e = z * (U32)patch_M13;
		b -= xy;
		a += (U32)patch_M32;
		b = b + e + (U32)patch_MTX;
		e = y + (U32)patch_M21;
		c = y + (U32)patch_M31;
		c *= a;
		a += (U32)patch_M22_M32;
		b = (U32)((S32)b >> 14);
		a *= e;
		put32(d-8, b);
		b = z * (U32)patch_M23;
		c -= xy;
		z *= (U32)patch_M33;
		a -= xy;
		c = c + z + (U32)patch_MTZ;
		a = a + b + (U32)patch_MTY;
		c = (U32)((S32)c >> 14);
		a = (U32)((S32)a >> 14);
		d[-6] = (U8)a;
		d[-5] = (U8)(a >> 8);
		put32(d-4, c);
	}
}

/*
 * RotateListI is rotlisti.asm RotateListI: Dst the NbPoints points of
 * Src turned by Mat's rotation, rounded by 2^13 added: the patches set,
 * then NextPointRotListI run.
 */
void
RotateListI(TYPE_MAT *Mat, TYPE_VT16 *Dst, TYPE_VT16 *Src, S32 NbPoints)
{
	patch_Delta0 = (S32)((uintptr_t)Src - (uintptr_t)Dst);
	patch_Delta1 = patch_Delta0 + 2;
	patch_End = (uintptr_t)Dst + (uintptr_t)((intptr_t)NbPoints * 8);
	patch_Delta2 = patch_Delta0 + 4;
	patch_M11 = Mat->I.M11;
	patch_M12 = Mat->I.M12;
	patch_MTX = (S32)(~((U32)Mat->I.M11 * (U32)Mat->I.M12) + (1<<13) + 1);
	patch_M13 = Mat->I.M13;
	patch_M21 = Mat->I.M21;
	patch_M22_M32 = (S32)((U32)Mat->I.M22 - (U32)Mat->I.M32);
	patch_MTY = (S32)(~((U32)Mat->I.M21 * (U32)Mat->I.M22) + (1<<13) + 1);
	patch_M23 = Mat->I.M23;
	patch_M31 = Mat->I.M31;
	patch_M32 = Mat->I.M32;
	patch_MTZ = (S32)(~((U32)Mat->I.M31 * (U32)Mat->I.M32) + (1<<13) + 1);
	patch_M33 = Mat->I.M33;
	NextPointRotListI(Dst);
}
