/*
 * The MMX instructions of the 1997 assembly, on the Pentium MMX's
 * registers: MMn is the low 64 bits of the 387's Rn (x87.h). An
 * instruction sets the stack's top to 0 and every tag valid, and writing
 * MMn sets Rn's exponent to all ones, as the processor does. emms empties
 * the tags and sets the top to 0. A function takes the instruction's
 * name, registers by their numbers, and m for a memory operand on the
 * right, given by its address. movqld and movqst load and store a
 * register. movdt and movdf are iammx.inc's macros for movd to and from
 * an MMX register.
 */

void	emms(void);
void	movq(int, int);
void	movqld(int, const void*);
void	movqst(void*, int);
void	movdt(int, uint32_t);
uint32_t	movdf(int);

void	paddb(int, int);
void	paddw(int, int);
void	paddwm(int, const void*);
void	paddd(int, int);
void	padddm(int, const void*);
void	psubw(int, int);
void	psubd(int, int);
void	psubusw(int, int);
void	pmaddwd(int, int);
void	pmaddwdm(int, const void*);
void	pmulhw(int, int);
void	pmullw(int, int);
void	pand(int, int);
void	pandm(int, const void*);
void	por(int, int);
void	pxor(int, int);
void	pcmpeqd(int, int);
void	pcmpgtd(int, int);

void	psllw(int, int);
void	pslld(int, int);
void	psllq(int, int);
void	psrlw(int, int);
void	psrld(int, int);
void	psrlq(int, int);
void	psraw(int, int);
void	psrad(int, int);

void	punpcklbw(int, int);
void	punpckhbw(int, int);
void	punpcklwd(int, int);
void	punpckhwd(int, int);
void	punpckldq(int, int);
void	punpckhdq(int, int);
void	packssdw(int, int);
void	packuswb(int, int);
