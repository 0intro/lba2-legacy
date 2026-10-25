#include <stddef.h>
#include <system/adeline.h>
#include "dec_xcf.h"

/*
 * dec_xcf.asm: the frames of the movies of XCF, 320 bytes a line, in
 * blocks of 8 by 8 pixels, 40 a line of blocks. The data starts with the
 * offset of its unaligned bytes, then six bits of opcode a block, four
 * opcodes to 3 bytes, a line of blocks to 30, then the aligned bytes the
 * blocks read, then the unaligned ones. A block's opcode picks its
 * routine in TabFunc, which reads the next of either kind of bytes, and
 * in a family of four, the correction in TabCorrect that follows it.
 */

enum
{
	Scanline = 320,
	Blocks = 40,		/* the blocks of a line */
	Codebytes = 3,		/* the bytes of four opcodes */
};

typedef struct Xcf Xcf;

/* the assembly's registers the routines share */
struct Xcf
{
	U8	*pad;	/* ESI: the next aligned byte */
	U8	*other;	/* EBP: the next unaligned byte */
	U8	*blk;	/* EDI: the block's first pixel */
	U32	op;	/* EDX: the block's opcode */
};

/* dec_xcf.asm's CurLine and CurCol: the block's line and column */
static U8	CurLine;
static U8	CurCol;

/* dec_xcf.asm's XCF_BaseOldScr, XCF_BaseNewScr, XCF_BaseData: the frames before and to come, and the data */
PTR_VOID	XCF_BaseOldScr;
PTR_VOID	XCF_BaseNewScr;
PTR_VOID	XCF_BaseData;

/* dec_xcf.asm's DeltaBase: the frame before less the frame to come */
static ptrdiff_t	DeltaBase;

/* dec_xcf.asm's NewScr: the block's first pixel */
static U8	*NewScr;

/* dec_xcf.asm's Codes and CurCodes: the next opcodes' bytes, and the opcodes left of the last 3, over a byte of 0xff */
static U8	*Codes;
static U32	CurCodes;

/*
 * dec_xcf.asm's PTR_Padd_Data and PTR_Other_Data: the data's two kinds
 * of bytes as the frame starts, which the C reads from its Xcf where the
 * assembly reads them: volatile keeps the stores
 */
static U8	*volatile PTR_Padd_Data;
static U8	*volatile PTR_Other_Data;

/*
 * dec_xcf.asm's Dummy: Bank2Decode's banks, the low one less the high
 * one, then the high one, which the C reads from lo and hi where the
 * assembly reads its bytes: volatile keeps the store
 */
static volatile U32	Dummy;

/* dec_xcf.asm's Tab_Addr: the sources of a block's four squares */
static U8	*Tab_Addr[4];

/* dec_xcf.asm's TabOfs: the place of each square of a block, 2 pixels in and down */
static const S32	TabOfs[4] = {
	2*Scanline + 2,
	2*Scanline + 2 + 4,
	(2+4)*Scanline + 2,
	(2+4)*Scanline + 2 + 4,
};

/*
 * dec_xcf.asm's Patterns: the offsets of a block's 64 pixels in the four
 * orders of the routines that walk it, across, down, and in two zigzags
 * of the diagonals, which XCF_InitDecompressor computes and the tests
 * read.
 */
S32	Patterns[256];

/* dec_xcf.asm's TabLines, the offsets of a block's eight lines, dead data the C leaves out */

/* dec_xcf.asm's XCF_Patch_MaxLine: the last line of blocks, which XCF_DecompressorHeight patches */
U8	patch_XCF_Patch_MaxLine = 23;

/* dec_xcf.asm's XCF_Patch_CodeLen: the offset of the aligned bytes in the data, which XCF_DecompressorHeight patches */
U32	patch_XCF_Patch_CodeLen = 720 + 4;

/* the 8 by 8 pixels at src on the block, a line at a time, as Copy8x8 copies them */
static void
copy8x8(U8 *blk, U8 *src)
{
	U32 a, b;
	int r;

	for (r = 0; r < 8; r++) {
		a = PeekU32(src + r*Scanline);
		b = PeekU32(src + r*Scanline + 4);
		PokeU32(blk + r*Scanline, a);
		PokeU32(blk + r*Scanline + 4, b);
	}
}

/* the 4 by 4 pixels at src at dst, two lines at a time, as CopyMotion4 copies them */
static void
copy4x4(U8 *dst, U8 *src)
{
	U32 a, b;

	a = PeekU32(src);
	b = PeekU32(src + Scanline);
	PokeU32(dst, a);
	PokeU32(dst + Scanline, b);
	a = PeekU32(src + 2*Scanline);
	b = PeekU32(src + 3*Scanline);
	PokeU32(dst + 2*Scanline, a);
	PokeU32(dst + 3*Scanline, b);
}

/* CopyMotion4 is dec_xcf.asm CopyMotion4: the block's four squares from Tab_Addr */
static void
CopyMotion4(Xcf *x)
{
	copy4x4(x->blk, Tab_Addr[0]);
	copy4x4(x->blk + 4, Tab_Addr[1]);
	copy4x4(x->blk + 4*Scanline, Tab_Addr[2]);
	copy4x4(x->blk + 4*Scanline + 4, Tab_Addr[3]);
}

/* the signed nibble of x from its bit lo */
static S32
nibble(U32 x, int lo)
{
	return (S32)(x << (28 - lo)) >> 28;
}

/* three bytes of p, low first */
static U32
peek24(const U8 *p)
{
	return p[0] | p[1]<<8 | (U32)p[2]<<16;
}

/* Raw is dec_xcf.asm Raw: the block's 64 pixels as they are, a line at a time */
static int
Raw(Xcf *x)
{
	U32 a, b;
	int r;

	for (r = 0; r < 8; r++) {
		a = PeekU32(x->pad + 8*r);
		b = PeekU32(x->pad + 8*r + 4);
		PokeU32(x->blk + r*Scanline, a);
		PokeU32(x->blk + r*Scanline + 4, b);
	}
	x->pad += 64;
	PTR_Padd_Data = x->pad;
	return 0;
}

/* Correct_16 is dec_xcf.asm Correct_16: a bit a pixel, the next color for each set */
static void
Correct_16(Xcf *x)
{
	U8 *d;
	U32 bits;
	int h, r, c;

	d = x->blk;
	for (h = 0; h < 2; h++) {
		bits = PeekU32(x->pad);
		x->pad += 4;
		for (r = 0; r < 4; r++)
			for (c = 0; c < 8; c++, bits >>= 1)
				if (bits & 1)
					d[r*Scanline + c] = *x->other++;
		d += 4*Scanline;
	}
}

/* four colors at the four places, six bits each, of three bytes of the unaligned ones */
static void
correct4(Xcf *x)
{
	U32 colors, places;
	int k;

	colors = PeekU32(x->pad);
	places = peek24(x->other);
	x->pad += 4;
	x->other += Codebytes;
	for (k = 0; k < 4; k++, places >>= 6, colors >>= 8)
		x->blk[Patterns[places & 63]] = colors;
}

/* Correct_8 is dec_xcf.asm Correct_8: eight pixels set at their places */
static void
Correct_8(Xcf *x)
{
	correct4(x);
	correct4(x);
}

/* Correct_4 is dec_xcf.asm Correct_4: four pixels set at their places */
static void
Correct_4(Xcf *x)
{
	correct4(x);
}

/* ZeroMotionDecode is dec_xcf.asm ZeroMotionDecode: the block as it was */
static int
ZeroMotionDecode(Xcf *x)
{
	copy8x8(x->blk, x->blk + DeltaBase);
	return x->op - 1;
}

/* SMotion8Decode is dec_xcf.asm SMotion8Decode: the block from 8 pixels at most away, a nibble each way */
static int
SMotion8Decode(Xcf *x)
{
	U32 b;

	b = *x->other++;
	copy8x8(x->blk, x->blk + DeltaBase + nibble(b, 0) + nibble(b, 4)*Scanline + 4*Scanline + 4);
	return x->op - 5;
}

/* Motion8Decode is dec_xcf.asm Motion8Decode: the block from anywhere in the first 65536 pixels of the frame before */
static int
Motion8Decode(Xcf *x)
{
	U32 w;

	w = PeekU16(x->other);
	x->other += 2;
	copy8x8(x->blk, (U8*)XCF_BaseOldScr + w);
	return x->op - 9;
}

/* ROMotion8Decode is dec_xcf.asm ROMotion8Decode: the block from a word's pixels away */
static int
ROMotion8Decode(Xcf *x)
{
	S32 d;

	d = PeekS16(x->other);
	x->other += 2;
	copy8x8(x->blk, x->blk + DeltaBase + d + 4*Scanline + 4);
	return x->op - 48;
}

/* RCMotion8Decode is dec_xcf.asm RCMotion8Decode: the block from a byte's columns and a byte's lines away */
static int
RCMotion8Decode(Xcf *x)
{
	S32 dx, dy;

	dx = (S8)x->other[0];
	dy = (S8)x->other[1];
	x->other += 2;
	copy8x8(x->blk, x->blk + DeltaBase + dx + dy*Scanline + 4*Scanline + 4);
	return x->op - 52;
}

/* SMotion4Decode is dec_xcf.asm SMotion4Decode: each square from 8 pixels at most away, a byte each */
static int
SMotion4Decode(Xcf *x)
{
	U32 m;
	int k;

	m = PeekU32(x->pad);
	x->pad += 4;
	for (k = 0; k < 4; k++, m >>= 8)
		Tab_Addr[k] = x->blk + DeltaBase + TabOfs[k] + nibble(m, 0) + nibble(m, 4)*Scanline;
	CopyMotion4(x);
	return x->op - 13;
}

/* Motion4Decode is dec_xcf.asm Motion4Decode: each square from anywhere in the first 65536 pixels of the frame before */
static int
Motion4Decode(Xcf *x)
{
	int k;

	for (k = 0; k < 4; k++)
		Tab_Addr[k] = (U8*)XCF_BaseOldScr + PeekU16(x->pad + 2*k);
	x->pad += 8;
	CopyMotion4(x);
	return x->op - 17;
}

/* ROMotion4Decode is dec_xcf.asm ROMotion4Decode: each square from a word's pixels away */
static int
ROMotion4Decode(Xcf *x)
{
	int k;

	for (k = 0; k < 4; k++) {
		Tab_Addr[k] = x->blk + DeltaBase + PeekS16(x->pad) + TabOfs[k];
		x->pad += 2;
	}
	CopyMotion4(x);
	return x->op - 56;
}

/*
 * RCMotion4Decode is dec_xcf.asm RCMotion4Decode: each square from a
 * byte's columns and a byte's lines away.
 *
 * FIXED: LBA2.DOS and LBA2.EXE leave the pointer to the unaligned bytes
 * at the block's place in the frame before, where the next blocks read
 * them. The assembly and the C keep it.
 */
static int
RCMotion4Decode(Xcf *x)
{
	U8 *base;
	S32 dx, dy;
	int k;

	base = x->blk + DeltaBase;
	for (k = 0; k < 4; k++) {
		dx = (S8)x->pad[0];
		dy = (S8)x->pad[1];
		x->pad += 2;
		Tab_Addr[k] = base + dx + TabOfs[k] + dy*Scanline;
	}
	CopyMotion4(x);
	return x->op - 60;
}

/* Uni8Decode is dec_xcf.asm Uni8Decode: the block of one color */
static int
Uni8Decode(Xcf *x)
{
	U32 c;
	int r;

	c = *x->other++ * 0x01010101u;
	for (r = 0; r < 8; r++) {
		PokeU32(x->blk + r*Scanline, c);
		PokeU32(x->blk + r*Scanline + 4, c);
	}
	return x->op - 21;
}

/* Uni4Decode is dec_xcf.asm Uni4Decode: each square of one color */
static int
Uni4Decode(Xcf *x)
{
	U32 c;
	int k, r;

	c = PeekU32(x->pad);
	x->pad += 4;
	for (k = 0; k < 4; k++, c >>= 8)
		for (r = 0; r < 4; r++)
			PokeU32(x->blk + (k & 2)*2*Scanline + (k & 1)*4 + r*Scanline, (c & 0xff)*0x01010101u);
	return x->op - 25;
}

/* VR8Decode2 is dec_xcf.asm VR8Decode2: two colors, a bit a pixel */
static int
VR8Decode2(Xcf *x)
{
	U8 c0, c1;
	U32 bits;
	int h, r, c;

	c0 = x->other[0];
	c1 = x->other[1];
	x->other += 2;
	for (h = 0; h < 2; h++) {
		bits = PeekU32(x->pad);
		x->pad += 4;
		for (r = 0; r < 4; r++)
			for (c = 0; c < 8; c++, bits >>= 1)
				x->blk[(4*h + r)*Scanline + c] = bits & 1 ? c1 : c0;
	}
	return 0;
}

/* VR8Decode4 is dec_xcf.asm VR8Decode4: four colors, two bits a pixel */
static int
VR8Decode4(Xcf *x)
{
	U8 *colors;
	U32 bits;
	int k, p;

	colors = x->pad;
	for (k = 0; k < 4; k++) {
		bits = PeekU32(x->pad + 4 + 4*k);
		for (p = 0; p < 16; p++, bits >>= 2)
			x->blk[(2*k + p/8)*Scanline + p%8] = colors[bits & 3];
	}
	x->pad += 4 + 16;
	return 0;
}

/* VR8Decode8 is dec_xcf.asm VR8Decode8: eight colors, three bits a pixel */
static int
VR8Decode8(Xcf *x)
{
	U32 bits;
	int r, c;

	for (r = 0; r < 8; r++) {
		bits = peek24(x->pad);
		x->pad += 3;
		for (c = 0; c < 8; c++, bits >>= 3)
			x->blk[r*Scanline + c] = x->other[bits & 7];
	}
	x->other += 8;
	return 0;
}

/* VR8Decode16 is dec_xcf.asm VR8Decode16: sixteen colors, four bits a pixel */
static int
VR8Decode16(Xcf *x)
{
	U32 bits;
	int r, c;

	for (r = 0; r < 8; r++) {
		bits = PeekU32(x->pad);
		x->pad += 4;
		for (c = 0; c < 8; c++, bits >>= 4)
			x->blk[r*Scanline + c] = x->other[bits & 15];
	}
	x->other += 16;
	return 0;
}

/* the squares of a block, in the order the VR4 routines take them */
static const S32	square[4] = { 0, 4, 4*Scanline, 4*Scanline + 4 };

/* VR4OneDecode2 is dec_xcf.asm VR4OneDecode2: a square of two colors, a bit a pixel */
static void
VR4OneDecode2(U8 *d, U8 *pad)
{
	U32 bits;
	int r, c;

	bits = PeekU16(pad);
	for (r = 0; r < 4; r++)
		for (c = 0; c < 4; c++, bits >>= 1)
			d[r*Scanline + c] = pad[2 + (bits & 1)];
}

/* VR4Decode2 is dec_xcf.asm VR4Decode2: each square of two colors */
static int
VR4Decode2(Xcf *x)
{
	int k;

	for (k = 0; k < 4; k++, x->pad += 4)
		VR4OneDecode2(x->blk + square[k], x->pad);
	return 0;
}

/* VR4OneDecode4 is dec_xcf.asm VR4OneDecode4: a square of four colors, two bits a pixel */
static void
VR4OneDecode4(U8 *d, U8 *pad)
{
	U32 bits;
	int r, c;

	bits = PeekU32(pad);
	for (r = 0; r < 4; r++)
		for (c = 0; c < 4; c++)
			d[r*Scanline + c] = pad[4 + (bits >> (8*r + 2*c) & 3)];
}

/* VR4Decode4 is dec_xcf.asm VR4Decode4: each square of four colors */
static int
VR4Decode4(Xcf *x)
{
	int k;

	for (k = 0; k < 4; k++, x->pad += 8)
		VR4OneDecode4(x->blk + square[k], x->pad);
	return 0;
}

/* VR4OneDecode8 is dec_xcf.asm VR4OneDecode8: a square of eight colors, three bits a pixel */
static void
VR4OneDecode8(U8 *d, U8 *pad, U8 *colors)
{
	U32 bits;
	int h, c;

	for (h = 0; h < 2; h++) {
		bits = peek24(pad + 3*h);
		for (c = 0; c < 4; c++) {
			d[2*h*Scanline + c] = colors[bits >> 3*c & 7];
			d[(2*h + 1)*Scanline + c] = colors[bits >> (12 + 3*c) & 7];
		}
	}
}

/* VR4Decode8 is dec_xcf.asm VR4Decode8: each square of eight colors */
static int
VR4Decode8(Xcf *x)
{
	int k;

	for (k = 0; k < 4; k++, x->other += 8, x->pad += 6)
		VR4OneDecode8(x->blk + square[k], x->pad, x->other);
	return 0;
}

/*
 * CrossOneDecode is dec_xcf.asm CrossOneDecode: a square of the four
 * colors c, its corners and its two diagonals, eight of its pixels from
 * eight bits of bits.
 */
static void
CrossOneDecode(U8 *d, const U8 *c, U32 bits)
{
	d[0] = bits & 1 ? c[1] : c[0];
	d[1] = c[0];
	d[2] = c[0];
	d[3] = bits & 2 ? c[3] : c[0];
	d[Scanline] = c[1];
	d[Scanline+1] = bits & 4 ? c[1] : c[0];
	d[Scanline+2] = bits & 8 ? c[3] : c[0];
	d[Scanline+3] = c[3];
	d[2*Scanline] = c[1];
	d[2*Scanline+1] = bits & 16 ? c[2] : c[1];
	d[2*Scanline+2] = bits & 32 ? c[3] : c[2];
	d[2*Scanline+3] = c[3];
	d[3*Scanline] = bits & 64 ? c[2] : c[1];
	d[3*Scanline+1] = c[2];
	d[3*Scanline+2] = c[2];
	d[3*Scanline+3] = bits & 128 ? c[3] : c[2];
}

/* CrossDecode is dec_xcf.asm CrossDecode: each square of four colors in crosses */
static int
CrossDecode(Xcf *x)
{
	U32 bits;
	int k;

	bits = PeekU32(x->pad);
	x->pad += 4;
	for (k = 0; k < 4; k++, bits >>= 8, x->pad += 4)
		CrossOneDecode(x->blk + square[k], x->pad, bits);
	PTR_Other_Data = x->pad;
	return 0;
}

/* PrimeDecode is dec_xcf.asm PrimeDecode: a main color, and a color of its own for each pixel of a bit set */
static int
PrimeDecode(Xcf *x)
{
	U8 main, bits;
	int r, c;

	main = *x->other++;
	for (r = 0; r < 8; r++) {
		bits = *x->pad++;
		for (c = 0; c < 8; c++, bits >>= 1)
			x->blk[r*Scanline + c] = bits & 1 ? *x->other++ : main;
	}
	return 0;
}

/* Bank1Decode is dec_xcf.asm Bank1Decode: a nibble a pixel over a bank */
static int
Bank1Decode(Xcf *x)
{
	U8 bank;
	U32 n;
	int r, c;

	bank = *x->other++;
	for (r = 0; r < 8; r++) {
		n = PeekU32(x->pad);
		x->pad += 4;
		for (c = 0; c < 8; c++, n >>= 4)
			x->blk[r*Scanline + c] = (n & 15) + bank;
	}
	return 0;
}

/*
 * Bank2Decode is dec_xcf.asm Bank2Decode: five bits a pixel, a nibble
 * over the bank of the low nibble of a byte of banks, or of its high one
 * where the fifth bit is set.
 */
static int
Bank2Decode(Xcf *x)
{
	U8 banks, lo, hi;
	uint64_t q;
	int r, c, b;

	banks = *x->other;
	hi = banks & 0xf0;
	lo = (U8)(banks << 4) - hi;
	Dummy = hi<<8 | lo;
	for (r = 0; r < 8; r++) {
		q = 0;
		for (b = 4; b >= 0; b--)
			q = q<<8 | x->pad[b];
		x->pad += 5;
		for (c = 0; c < 8; c++, q >>= 5)
			x->blk[r*Scanline + c] = (q & 15) + (q & 16 ? 0 : lo) + hi;
	}
	x->other++;
	return 0;
}

/*
 * BlockDecode is dec_xcf.asm BlockDecode: the pixels in the order of
 * Patterns the opcode picks, a bit each, a new color for each set.
 */
static int
BlockDecode(Xcf *x)
{
	S32 *pat;
	U32 bits;
	U8 color;
	int h, i;

	pat = &Patterns[64*(x->op & 3)];
	color = 0;
	for (h = 0; h < 2; h++) {
		bits = PeekU32(x->pad);
		x->pad += 4;
		for (i = 0; i < 32; i++, bits >>= 1) {
			if (bits & 1)
				color = *x->other++;
			x->blk[*pat++] = color;
		}
	}
	return 0;
}

/*
 * BlockBank1Decode is dec_xcf.asm BlockBank1Decode: as BlockDecode, the
 * colors in a bank, the low nibble of the unaligned byte first, each new
 * one the next nibble, low first.
 */
static int
BlockBank1Decode(Xcf *x)
{
	S32 *pat;
	U32 bits;
	U8 color, shift;
	int h, i;

	pat = &Patterns[64*(x->op & 3)];
	color = *x->other << 4;
	shift = 4;
	for (h = 0; h < 2; h++) {
		bits = PeekU32(x->pad);
		x->pad += 4;
		for (i = 0; i < 32; i++, bits >>= 1) {
			if (bits & 1) {
				color = (color & 0xf0) | (*x->other >> shift & 0x0f);
				shift ^= 4;
				if (shift == 0)
					x->other++;
			}
			x->blk[*pat++] = color;
		}
	}
	if (shift != 0)
		x->other++;
	return 0;
}

/* dec_xcf.asm's TabFunc: the routine of each opcode, which returns its correction in TabCorrect */
static int	(*const TabFunc[64])(Xcf*) = {
	Raw,
	ZeroMotionDecode, ZeroMotionDecode, ZeroMotionDecode, ZeroMotionDecode,
	SMotion8Decode, SMotion8Decode, SMotion8Decode, SMotion8Decode,
	Motion8Decode, Motion8Decode, Motion8Decode, Motion8Decode,
	SMotion4Decode, SMotion4Decode, SMotion4Decode, SMotion4Decode,
	Motion4Decode, Motion4Decode, Motion4Decode, Motion4Decode,
	Uni8Decode, Uni8Decode, Uni8Decode, Uni8Decode,
	Uni4Decode, Uni4Decode, Uni4Decode, Uni4Decode,
	VR8Decode2, VR8Decode4, VR8Decode8, VR8Decode16,
	VR4Decode2, VR4Decode4, VR4Decode8,
	CrossDecode, PrimeDecode,
	Bank1Decode, Bank2Decode,
	BlockDecode, BlockDecode, BlockDecode, BlockDecode,
	BlockBank1Decode, BlockBank1Decode, BlockBank1Decode, BlockBank1Decode,
	ROMotion8Decode, ROMotion8Decode, ROMotion8Decode, ROMotion8Decode,
	RCMotion8Decode, RCMotion8Decode, RCMotion8Decode, RCMotion8Decode,
	ROMotion4Decode, ROMotion4Decode, ROMotion4Decode, ROMotion4Decode,
	RCMotion4Decode, RCMotion4Decode, RCMotion4Decode, RCMotion4Decode,
};

/*
 * dec_xcf.asm's TabCorrect: the corrections, by an opcode's rank in its
 * family. The first, the assembly's Return, the loop's next block,
 * corrects nothing.
 */
static void	(*const TabCorrect[4])(Xcf*) = { NULL, Correct_4, Correct_8, Correct_16 };

/* the next opcode, from the next 3 bytes of Codes */
static void
loadcodes(Xcf *x)
{
	U32 c;

	c = peek24(Codes);
	Codes += Codebytes;
	x->op = c & 63;
	CurCodes = (c | 0xff000000) >> 6;
}

/*
 * Return is dec_xcf.asm Return: the next block and its opcode, 0 past
 * the last line of blocks.
 */
static int
Return(Xcf *x)
{
	if (CurCol < Blocks - 1) {
		CurCol++;
		NewScr += 8;
		if (CurCodes == 0xff)
			loadcodes(x);
		else {
			x->op = CurCodes & 63;
			CurCodes >>= 6;
		}
		x->blk = NewScr;
		return 1;
	}
	if (CurLine >= patch_XCF_Patch_MaxLine)
		return 0;
	NewScr += 8 + 7*Scanline;
	CurLine++;
	CurCol = 0;
	loadcodes(x);
	x->blk = NewScr;
	return 1;
}

/*
 * XCF_Decompressor is dec_xcf.asm XCF_Decompressor: the frame of the
 * data XCF_BaseData at XCF_BaseNewScr, from the frame before at
 * XCF_BaseOldScr, its lines of blocks as XCF_DecompressorHeight sets
 * them.
 */
void
XCF_Decompressor(void)
{
	Xcf x;
	int k;

	x.pad = (U8*)XCF_BaseData + patch_XCF_Patch_CodeLen;
	x.other = (U8*)XCF_BaseData + PeekU32(XCF_BaseData);
	PTR_Padd_Data = x.pad;
	PTR_Other_Data = x.other;
	Codes = (U8*)XCF_BaseData + 4;
	CurLine = 0;
	CurCol = 0;
	DeltaBase = (U8*)XCF_BaseOldScr - (U8*)XCF_BaseNewScr;
	NewScr = XCF_BaseNewScr;
	loadcodes(&x);
	x.blk = NewScr;
	do {
		k = TabFunc[x.op](&x);
		if (k != 0)
			TabCorrect[k](&x);
	} while (Return(&x));
}

/*
 * XCF_InitDecompressor is dec_xcf.asm XCF_InitDecompressor: Patterns,
 * the block's pixels across, down, and in the zigzag of its diagonals
 * from its top left corner and from its top right one.
 */
void
XCF_InitDecompressor(void)
{
	S32 i, row, col, step;

	row = 0;
	col = 0;
	step = -1;
	for (i = 0; i < 64; i++) {
		Patterns[i] = (i & 7) + (i >> 3)*Scanline;
		Patterns[64 + i] = (i >> 3) + (i & 7)*Scanline;
		Patterns[128 + i] = col + row*Scanline;
		Patterns[192 + i] = (col ^ 7) + row*Scanline;
		row += step;
		if (row < 0) {
			col -= step;
			row = 0;
			step = -step;
			continue;
		}
		col -= step;
		if (col < 0) {
			if (row > 7) {
				col = 1;
				row = 7;
			} else
				col = 0;
			step = -step;
		} else if (row > 7) {
			col += 2;
			row = 7;
			step = -step;
		} else if (col > 7) {
			col = 7;
			row += 2;
			step = -step;
		}
	}
}

/* XCF_DecompressorHeight is dec_xcf.asm XCF_DecompressorHeight: the frames height lines high */
void
XCF_DecompressorHeight(U32 height)
{
	patch_XCF_Patch_MaxLine = (height >> 3) - 1;
	patch_XCF_Patch_CodeLen = (height >> 3)*30 + 4;
}
