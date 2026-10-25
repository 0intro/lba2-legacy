/*
 * The 387 of the 1997 assembly: its registers and the instructions the
 * assembly runs, computed by SoftFloat's extended precision, so that
 * every host gives the bits the 387 gave. The translations of the
 * assembly's x87 forms call them in the assembly's order. A function
 * takes the instruction's name, its memory operand's size (16, 32, 64)
 * or st for ST(0) and ST(i) as Intel writes them (fadd st, st(i)), sti
 * for ST(i) and ST(0) (fadd st(i), st), and a memory operand by its
 * address. Exceptions stay masked, as the game leaves them. The state,
 * which the translations leave alone, is x87reg.h's.
 */

void	fninit(void);
void	fldcw(const uint16_t*);
void	fnstcw(uint16_t*);

void	fld32(const float*);
void	fld64(const double*);
void	fldst(int);
void	fild16(const int16_t*);
void	fild32(const int32_t*);
void	fild64(const int64_t*);
void	fldz(void);
void	fld1(void);

void	fst32(float*);
void	fstp32(float*);
void	fst64(double*);
void	fstp64(double*);
void	fstst(int);
void	fstpst(int);
void	fist16(int16_t*);
void	fistp16(int16_t*);
void	fist32(int32_t*);
void	fistp32(int32_t*);
void	fistp64(int64_t*);

void	fadd32(const float*);
void	fadd64(const double*);
void	faddst(int);
void	faddsti(int);
void	faddp(int);
void	fsub32(const float*);
void	fsub64(const double*);
void	fsubst(int);
void	fsubsti(int);
void	fsubp(int);
void	fsubr32(const float*);
void	fsubr64(const double*);
void	fsubrst(int);
void	fsubrsti(int);
void	fsubrp(int);
void	fmul32(const float*);
void	fmul64(const double*);
void	fmulst(int);
void	fmulsti(int);
void	fmulp(int);
void	fdiv32(const float*);
void	fdiv64(const double*);
void	fdivst(int);
void	fdivsti(int);
void	fdivp(int);
void	fdivr32(const float*);
void	fdivr64(const double*);
void	fdivrst(int);
void	fdivrsti(int);
void	fdivrp(int);

void	fxch(int);
void	fchs(void);
