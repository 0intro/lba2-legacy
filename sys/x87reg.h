/*
 * The 387's state, which sys/x87.c and sys/mmx.c work on, in SoftFloat's
 * extended precision (softfloat/softfloat.h first). A file reading old
 * headers, which sys/compat.h packs, leaves this one out.
 */

typedef struct X87 X87;

struct X87
{
	extFloat80_t	r[8];	/* the registers R0 to R7: ST(i) is r[(top+i)&7] */
	unsigned	top;	/* the top of the stack */
	uint16_t	cw;	/* the control word: precision (bits 8, 9) and rounding (10, 11) */
	uint16_t	tag;	/* 2 bits a register, 3 when empty */
};

extern X87	x87;
