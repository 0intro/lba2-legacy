#include "c_extern.h"

/*
 * grille_a.asm: the cube of an interior's bricks, BufCube, SIZE_CUBE_Z
 * slices of SIZE_CUBE_X columns of SIZE_CUBE_Y cells, each cell a
 * block's number (0 for none) and the brick's place in the block, and
 * the blocks, TabBlock, a table of their offsets, then each block's
 * three sizes and, for each brick, its collision, its code and its
 * number.
 */

enum
{
	Headerblock = 3,	/* the bytes of a block's sizes */
	Brickbytes = 4,		/* a brick's in a block */
	Columnbytes = SIZE_CUBE_Y*2,
	Slicebytes = SIZE_CUBE_X*SIZE_CUBE_Y*2,
};

/* grille_a.asm's CodeJeu: the code of the brick under an object */
U8	CodeJeu;

/* grille_a.asm's XMap, YMap, ZMap: the cell of the cube the last search took */
S32	XMap;
S32	YMap;
S32	ZMap;

/* grille_a.asm's XScreen, YScreen: where Map2Screen puts a cell on the screen */
S32	XScreen;
S32	YScreen;

/* grille_a.asm's BufCube, BufMap, TabBlock, BufferBrick */
PTR_U8	BufCube;
PTR_U8	BufMap;
PTR_U8	TabBlock;
PTR_U8	BufferBrick;

/* GetAdrBlock is grille_a.asm GetAdrBlock: block numblock of TabBlock */
U8*
GetAdrBlock(S32 numblock)
{
	return TabBlock + PeekU32(TabBlock + 4*(U32)numblock);
}

/*
 * the cell of BufCube at world xw, yw, zw, XMap, YMap and ZMap set as
 * the assembly sets them, yw shifted arithmetically (ysar) or logically:
 * NULL out of the cube, *below set where the point lies under it
 */
static U8*
cell(S32 xw, S32 yw, S32 zw, int ysar, U8 *below)
{
	XMap = (U32)xw >> 9;
	if (ysar)
		YMap = yw >> 8;
	else
		YMap = (U32)yw >> 8;
	ZMap = (U32)zw >> 9;
	*below = 0;
	if (XMap < 0 || XMap >= SIZE_CUBE_X)
		return NULL;
	if (YMap <= -1) {
		*below = 1;
		return NULL;
	}
	if (YMap >= SIZE_CUBE_Y)
		return NULL;
	if (ZMap < 0 || ZMap >= SIZE_CUBE_Z)
		return NULL;
	return BufCube + XMap*Columnbytes + YMap*2 + ZMap*Slicebytes;
}

/* the collision of the brick of a cell that holds a block */
static U8
brickcol(U8 *ptc)
{
	return *(GetAdrBlock(ptc[0] - 1) + Headerblock + ptc[1]*Brickbytes);
}

/*
 * WorldColBrickFull is grille_a.asm WorldColBrickFull: WorldColBrick's
 * collision, or 1 where a brick lies in the ymax units over the cell,
 * up to the cube's top. Below the cube, the assembly leaves in EBX the
 * caller's EBP, as its pragma allows.
 */
U8
WorldColBrickFull(S32 xw, S32 yw, S32 zw, S32 ymax)
{
	U8 *ptc, col, below;
	U32 n, y;

	ptc = cell(xw, yw, zw, 1, &below);
	if (ptc == NULL)
		return below;
	if (ptc[0] != 0)
		col = brickcol(ptc);
	else
		col = ptc[1];
	n = ((U32)ymax + 255) >> 8;
	for (y = YMap; y < SIZE_CUBE_Y - 1; ) {
		ptc += 2;
		y++;
		if (PeekU16(ptc) != 0)
			return 1;
		if (--n == 0)
			break;
	}
	return col;
}

/*
 * WorldColBrick is grille_a.asm WorldColBrick: the collision of the
 * brick at world xw, yw, zw, the cell's own where it holds no block, 0
 * out of the cube, 1 below it.
 */
U8
WorldColBrick(S32 xw, S32 yw, S32 zw)
{
	U8 *ptc, below;

	ptc = cell(xw, yw, zw, 1, &below);
	if (ptc == NULL)
		return below;
	if (ptc[0] != 0)
		return brickcol(ptc);
	return ptc[1];
}

/*
 * WorldCodeBrick is grille_a.asm WorldCodeBrick: the code of the first
 * brick of the block at world xm, ym, zm, 0 where the cell holds none
 * or ym is below 0.
 *
 * FIXED: LBA2.DOS and LBA2.EXE take the cell without bounds: for a
 * point out of the cube, which PtrWorldCodeBrick keeps from it, they
 * read another column's cell or past BufCube. The assembly and the C
 * return 0 there, as PtrWorldCodeBrick does.
 */
U8
WorldCodeBrick(S32 xm, S32 ym, S32 zm)
{
	U8 *ptc;

	XMap = (U32)xm >> 9;
	if (ym <= -1)
		return 0;
	YMap = (U32)ym >> 8;
	ZMap = (U32)zm >> 9;
	if (XMap >= SIZE_CUBE_X || YMap >= SIZE_CUBE_Y || ZMap >= SIZE_CUBE_Z)
		return 0;
	ptc = BufCube + XMap*Columnbytes + YMap*2 + ZMap*Slicebytes;
	if (ptc[0] == 0)
		return 0;
	return GetAdrBlock(ptc[0] - 1)[Headerblock + 1];
}

/*
 * Map2Screen is grille_a.asm Map2Screen: the cell x, y, z of the cube
 * on the screen, in XScreen and YScreen.
 *
 * FEATURE: the cell placed about the wide screen's interior centre,
 * CENTRE_ECRAN_X, where grille_a.asm places it about 320. The port's
 * own.
 */
void
Map2Screen(S32 x, S32 y, S32 z)
{
	XScreen = (S32)(((U32)x - (U32)z)*24 + CENTRE_ECRAN_X - 8 - 23 - 1);
	YScreen = (S32)(((U32)x + (U32)z)*12 - (U32)y*15 + 240 - 14);
}

/*
 * DecompColonne is grille_a.asm DecompColonne: the column pts of the
 * map unpacked at ptd, a word a cell. Its first byte counts its runs,
 * 256 for 0, and each run's first byte gives in its six low bits the
 * cells less one, and in its two high ones whether they are empty (0),
 * each of a word of its own (1 in bit 6) or all of the word after (2).
 */
void
DecompColonne(U8 *pts, U8 *ptd)
{
	U32 c, k;
	U16 w;
	U8 n, op;

	n = *pts++;
	do {
		op = *pts++;
		c = (op & 0x3f) + 1;
		if ((op & 0xc0) == 0) {
			for (k = 0; k < c; k++, ptd += 2)
				PokeU16(ptd, 0);
		} else if (op & 0x40) {
			for (k = 0; k < c; k++, pts += 2, ptd += 2)
				PokeU16(ptd, PeekU16(pts));
		} else {
			w = PeekU16(pts);
			pts += 2;
			for (k = 0; k < c; k++, ptd += 2)
				PokeU16(ptd, w);
		}
	} while (--n != 0);
}

/*
 * GetBlockBrick is grille_a.asm GetBlockBrick: the block's number at
 * world xw, yw, zw, 0 out of the cube.
 */
U8
GetBlockBrick(S32 xw, S32 yw, S32 zw)
{
	U8 *ptc, below;

	ptc = cell(xw, yw, zw, 0, &below);
	if (ptc == NULL) {
		if (below)
			YMap = 0;
		return below;
	}
	return ptc[0];
}

/*
 * GetWorldColBrickVisible is grille_a.asm GetWorldColBrickVisible: the
 * collision of the brick at world x, y, z, 0 where the cell holds no
 * block or lies out of the cube.
 */
U8
GetWorldColBrickVisible(S32 x, S32 y, S32 z)
{
	U8 *ptc, below;

	ptc = cell(x, y, z, 0, &below);
	if (ptc == NULL) {
		if (below)
			YMap = 0;
		return below;
	}
	if (ptc[0] == 0)
		return 0;
	return brickcol(ptc);
}
