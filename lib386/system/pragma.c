#include <stdint.h>
#include <system/adeline.h>
#include <system.h>
#include <system/hqrress.h>

/*
 * The code of system.h's MULDIV64 and of hqrress.c's HQR_GiveBloc, which
 * Watcom put in place of each call, as functions for the port.
 */

/* MULDIV64 is system.h's MULDIV64: x*mul/div, the product on 64 bits, the quotient toward 0 */
S32
MULDIV64(S32 x, S32 mul, S32 div)
{
	/*
	 * FIXED: LBA2.DOS and LBA2.EXE divide by idiv in place of each
	 * call, which faults for a div of 0 and where the quotient passes 32
	 * bits. The assembly and the C give 0 for the first and the
	 * quotient's low 32 bits for the second.
	 */
	if (div == 0)
		return 0;
	return (S32)(U32)((int64_t)x * mul / div);
}

/*
 * HQR_GiveBloc is hqrress.c's HQR_GiveBloc: the first of the nbindex
 * entries at bloc whose Index is index, NULL for none.
 */
T_HQR_BLOC*
HQR_GiveBloc(S32 index, S32 nbindex, T_HQR_BLOC *bloc)
{
	S32 i;

	/*
	 * FIXED: LBA2.DOS and LBA2.EXE shift the count into a byte offset,
	 * which wraps below 0 and from 2^28 entries, so that the search runs
	 * on through memory. The assembly and the C count the entries:
	 * below 1 they find none, and from 2^28 they read them all.
	 */
	for (i = 0; i < nbindex; i++)
		if (bloc[i].Index == index)
			return &bloc[i];
	return NULL;
}
