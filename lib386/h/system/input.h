//──────────────────────────────────────────────────────────────────────────
#ifndef	LIB_SYSTEM_INPUT
#define LIB_SYSTEM_INPUT

//──────────────────────────────────────────────────────────────────────────
#ifdef	__cplusplus
extern	"C"	{
#endif

//──────────────────────────────────────────────────────────────────────────
extern	U32	Input	;

//──────────────────────────────────────────────────────────────────────────
extern	void	DefineInputKeys(S32 nbkeymasks, U32 *keys, U32 *inputmasks);

//──────────────────────────────────────────────────────────────────────────
extern	void    GetInput(U32 norepeat)	;

//──────────────────────────────────────────────────────────────────────────
extern	void    ClearNoRepeatInput( void ) ;

#ifndef	__WATCOMC__
//──────────────────────────────────────────────────────────────────────────
// FEATURE: inputs 32 to 63, the high word of the inputs, with the game's ExtendedInputs. Taken from the Classic 3.2.4.
extern	U32	InputHigh ;

//──────────────────────────────────────────────────────────────────────────
extern	void    GetInput64(U32 norepeat, U32 norepeathigh) ;

//──────────────────────────────────────────────────────────────────────────
// FEATURE: the keys, the gamepad's buttons and the inputs let go, with the game's EnableGamepad. Taken from the Classic 3.2.4.
extern	void    ClearInput( void ) ;

//──────────────────────────────────────────────────────────────────────────
// FEATURE: the menus' keys, read beside the keys while the gamepad's menus' tables hold. The port's own.
extern	void	DefineMenuKeys(S32 nbkeymasks, U32 *keys, U32 *inputmasks);
#endif

//──────────────────────────────────────────────────────────────────────────
#ifdef	__cplusplus
}
#endif

//──────────────────────────────────────────────────────────────────────────
#endif//LIB_SYSTEM_INPUT

//──────────────────────────────────────────────────────────────────────────
