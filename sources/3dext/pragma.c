#include "defines.h"

/*
 * The code of lba_ext.h's and terrain.c's pragmas, which Watcom put in
 * place of each call, as functions for the port.
 */

/* Min3 is lba_ext.h's Min3: the least of a, b and c */
S32
Min3(S32 a, S32 b, S32 c)
{
	if (a >= b)
		a = b;
	return a < c ? a : c;
}

/* Max3 is lba_ext.h's Max3: the greatest of a, b and c */
S32
Max3(S32 a, S32 b, S32 c)
{
	if (a <= b)
		a = b;
	return a > c ? a : c;
}

/*
 * MaskVisible is terrain.c's MaskVisible: of a corner of the map at ptr
 * and its neighbours, at 1, 65 and 66, the bits all four hold in the low
 * byte and 0x2000 where one holds bit 5.
 */
U32
MaskVisible(U8 *ptr)
{
	U32 all, any;

	all = ptr[0] & ptr[65] & ptr[1] & ptr[66];
	any = ptr[0] | ptr[65] | ptr[1] | ptr[66];
	return all | (any & 0x20) << 8;
}
