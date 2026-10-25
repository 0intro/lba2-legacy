#include <stdint.h>
#include <system/adeline.h>
#include <3d/regle3.h>

/* RegleTrois is regle3.asm RegleTrois: Val1 + (Val2-Val1)*CurrentStep/NbSteps, Val2 without steps */
S32
RegleTrois(S32 Val1, S32 Val2, S32 NbSteps, S32 CurrentStep)
{
	int64_t q;

	if (NbSteps <= 0)
		return Val2;
	/*
	 * FIXED: LBA2.DOS and LBA2.EXE divide by idiv in place of each
	 * call, which faults where the quotient passes 32 bits, a
	 * CurrentStep far past NbSteps. The assembly, through LongIDiv, and
	 * the C keep the quotient's low 32 bits.
	 */
	q = (int64_t)(S32)((U32)Val2 - (U32)Val1) * CurrentStep / NbSteps;
	return (S32)((U32)q + (U32)Val1);
}

/*
 * LongIDiv is regle3.asm LongIDiv: n divided by d as idiv divides it,
 * toward 0, in 64 bits: the quotient's low long, the remainder in *r,
 * its sign n's, and in *over 1 where the quotient leaves the longs. A d
 * of 0 gives 0 and 0, *over 1.
 */
S32
LongIDiv(int64_t n, S32 d, S32 *r, int *over)
{
	uint64_t m, q;
	U32 v;
	int neg;

	if (d == 0) {
		*r = 0;
		*over = 1;
		return 0;
	}
	m = n < 0 ? 0 - (uint64_t)n : (uint64_t)n;
	v = d < 0 ? 0 - (U32)d : (U32)d;
	q = m / v;
	*r = (S32)(U32)(m % v);
	if (n < 0)
		*r = (S32)(0 - (U32)*r);
	neg = (n < 0) != (d < 0);
	*over = q > (uint64_t)INT32_MAX + (uint64_t)neg;
	if (neg)
		q = 0 - q;
	return (S32)(U32)q;
}
