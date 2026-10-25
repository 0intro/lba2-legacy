/*
 * The roundings of the 3D library's assembly, for its translations: a
 * 2.14 product shifted down by 14 bits and rounded by the bit shifted out
 * last (sar then adc, shrd then adc on 64 bits), or by 2^13 added first
 * (lea then sar). The two differ where the addition overflows.
 */

static inline S32
sar14c(U32 x)
{
	return (S32)((U32)((S32)x >> 14) + (x>>13 & 1));
}

static inline S32
sar14h(U32 x)
{
	return (S32)(x + 0x2000) >> 14;
}

static inline S32
shrd14c(uint64_t x)
{
	return (S32)((U32)(x >> 14) + (U32)(x>>13 & 1));
}
