#include <stdint.h>
#include <system/adeline.h>
#include <polygon/poly.h>

/* INV64 is poly.h's INV64: 2^31/a, the quotient toward 0 */
S32
INV64(S32 a)
{
	/*
	 * FIXED: LBA2.DOS and LBA2.EXE divide by idiv in place of each
	 * call, which faults for an a of 0, and of 1, whose quotient passes
	 * 32 bits. The assembly and the C give 0 for the first and the
	 * quotient's low 32 bits for the second.
	 */
	if (a == 0)
		return 0;
	return (S32)(U32)(INT64_C(0x80000000) / a);
}
