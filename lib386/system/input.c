#include <system/adeline.h>
#include <system/initkeyb.h>
#include <system/input.h>

#ifndef	_WIN32
#include <system/dossys.h>
#endif

//***************************************************************************
	U32	Input		;
#ifndef	__WATCOMC__
	U32	InputHigh	;
#endif

//***************************************************************************
static	U32	NoRepeatInput	;
#ifndef	__WATCOMC__
static	U32	NoRepeatInputHigh	;
#endif

//***************************************************************************
static	S32	NbKeys		;
static	U32	*InputKeys	;
static	U32	*InputMasks	;

//***************************************************************************
void	DefineInputKeys(S32 nbkeys, U32 *keys, U32 *inputmasks)
{
	NbKeys		= nbkeys	;
	InputKeys	= keys		;
	InputMasks	= inputmasks	;
}

#ifndef	__WATCOMC__
//***************************************************************************
/*
 * FEATURE: DefineMenuKeys gives the menus' keys, the defaults of the
 * keys DefineInputKeys gives, which GetInput64 reads beside those while
 * the gamepad's menus' tables hold, for each key the tables press
 * (PadMenuKey), so that a key rebound leaves the menus their arrows,
 * Return and the rest, the gamepad's among them. The port's own.
 */
static	S32	NbMenuKeys	;
static	U32	*MenuKeys	;
static	U32	*MenuMasks	;

void	DefineMenuKeys(S32 nbkeys, U32 *keys, U32 *inputmasks)
{
	NbMenuKeys	= nbkeys	;
	MenuKeys	= keys		;
	MenuMasks	= inputmasks	;
}
#endif

//***************************************************************************
#ifdef	__WATCOMC__
void    GetInput(U32 norepeat)
{
	S32     i	;

	// update TabKeys
	ManageKeyboard()		;

	// update NoRepeatInput
	NoRepeatInput	|= norepeat	;

	// reset Input
	Input = 0 			;

        // Rebuild Input
        for(i=0; i<NbKeys; i++)
        {
                if(CheckKey(InputKeys[i]))	Input |= InputMasks[i]	;
        }

	// compute new NoRepeatInput
	norepeat	=  NoRepeatInput & Input ;

	// mask Input
	Input		&= ~NoRepeatInput;

	// update NoRepeatInput
	NoRepeatInput	=  norepeat	;
}
#else
/*
 * FEATURE: the inputs of 64 bits, GetInput TLBA2C.exe 0x4893c0: each
 * key's mask two words, the low one for Input and the high one for
 * InputHigh, norepeat and norepeathigh the inputs that wait for
 * their release. The high words hold 0 but with the game's
 * ExtendedInputs. Taken from the Classic 3.2.4.
 */
void    GetInput64(U32 norepeat, U32 norepeathigh)
{
	S32     i	;

	// update TabKeys
	ManageKeyboard()		;

	// update NoRepeatInput
	NoRepeatInput	|= norepeat	;
	NoRepeatInputHigh	|= norepeathigh	;

	// reset Input
	Input = 0 			;
	InputHigh = 0			;

        // Rebuild Input
        for(i=0; i<NbKeys; i++)
        {
                if(CheckKey(InputKeys[i]))
                {
                        Input |= InputMasks[i*2]	;
                        InputHigh |= InputMasks[i*2+1]	;
                }
        }

        // FEATURE: the menus' keys beside the keys while the gamepad's menus' tables hold. The port's own.
        for(i=0; i<NbMenuKeys; i++)
        {
                if(PadMenuKey(MenuKeys[i]) AND CheckKey(MenuKeys[i]))
                {
                        Input |= MenuMasks[i*2]	;
                        InputHigh |= MenuMasks[i*2+1]	;
                }
        }

	// compute new NoRepeatInput
	norepeat	=  NoRepeatInput & Input ;
	norepeathigh	=  NoRepeatInputHigh & InputHigh ;

	// mask Input
	Input		&= ~NoRepeatInput;
	InputHigh	&= ~NoRepeatInputHigh;

	// update NoRepeatInput
	NoRepeatInput	=  norepeat	;
	NoRepeatInputHigh	=  norepeathigh	;
}

//***************************************************************************
// FEATURE: the low word's inputs, as GetInput read them. Taken from the Classic 3.2.4.
void    GetInput(U32 norepeat)
{
	GetInput64( norepeat, 0 ) ;
}
#endif

//***************************************************************************
// Added le 06/06/97 (function becose NoRepeatInput is static)
void    ClearNoRepeatInput( void )
{
	NoRepeatInput	=  0	;
#ifndef	__WATCOMC__
	NoRepeatInputHigh	=  0	;
#endif
}

#ifndef	__WATCOMC__
//***************************************************************************
/*
 * FEATURE: ClearInput TLBA2C.exe 0x489350: every key and every button
 * of the gamepad let go, the inputs and those that wait for their
 * release cleared, as the gamepad leaves the menus' table for the
 * game's with the game's EnableGamepad, so that the keys that table
 * pressed go up. Taken from the Classic 3.2.4.
 *
 * FIXED: TLBA2C.exe lets every key go, the keyboard's too, and forgets
 * the inputs that wait for their release, so that a key held as a menu
 * or a message closes is seen pressed again at its next repeat, where
 * it acts again. The gamepad's buttons alone are let go, each with its
 * key.
 */
void    ClearInput( void )
{
	ClearPadButtons() ;
	Input		=  0	;
	InputHigh	=  0	;
}
#endif

//***************************************************************************
