/*
 * The steps of the fillers' assembly across a line, for the
 * translations of lib386/pol_work.
 */

/*
 * Z along a line, 24.8 as the fillers step it: z its integer part, of
 * which the Z buffer takes the low word, f its fraction in the high
 * byte, the slope's alike in si and sf, the carry of the fractions'
 * add going into the integers'.
 */
static inline void
zstep(U32 *z, U32 *f, U32 si, U32 sf)
{
	*f += sf;
	*z += si + (*f < sf);
}

/* rol of a byte, by n as the 386 counts it: its low 5 bits, of which 8 make a turn */
static inline U8
rol8(U8 v, U32 n)
{
	n &= 7;
	return (U8)(v<<n | v>>((8 - n) & 7));
}

/* an 8-bit color stepped by its slope's byte b, carried from the fractions' f plus sf, as adc steps it */
static inline U8
adc8(U8 a, U8 b, U32 *f, U32 sf)
{
	*f += sf;
	return (U8)(a + b + (*f < sf));
}
