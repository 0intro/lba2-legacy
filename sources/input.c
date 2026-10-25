#include	"c_extern.h"

// Input
U32		WaitNoKey	= 0	;

#ifdef	LBA_EDITOR
U32		WaitNoClick	= 0	;
#endif

U32             LastInput       = 0     ;
U32		NbInput	= MAX_INPUT ;

#ifdef	__WATCOMC__
T_DEF_KEY      	DefKeysDefault[MAX_INPUT+1] =
#else
T_DEF_KEY      	DefKeysDefault[MAX_INPUT_EXTENDED+1] =
#endif
		{
			{K_GRAY_UP,K_NUMPAD_8},		// I_UP
			{K_GRAY_DOWN,K_NUMPAD_2},	// I_DOWN
			{K_GRAY_LEFT,K_NUMPAD_4},	// I_LEFT
			{K_GRAY_RIGHT,K_NUMPAD_6},	// I_RIGHT
			{K_ALT_LEFT,K_ALT_RIGHT},	// I_THROW
			{K_CTRL_LEFT,K_CTRL_RIGHT},	// I_COMPORTEMENT
			{K_SHIFT_LEFT,K_SHIFT_RIGHT},	// I_INVENTORY
			{K_SPACE,K_NUMPAD_5},		// I_ACTION_M
			{K_W,K_GRAY_END},		// I_ACTION_ALWAYS
			{K_ENTER,K_NUMPAD_ENTER},	// I_RETURN
			{K_F10,0},			// I_MENUS
			{K_H,K_TAB},			// I_HOLOMAP
			{K_P,0},			// I_PAUSE
			{K_X,0},			// I_ESQUIVE
			{K_F5,0},			// I_NORMAL
			{K_F6,0},			// I_SPORTIF
			{K_F7,0},			// I_AGRESSIF
			{K_F8,0},			// I_DISCRET
			{K_F1,0},			// I_HELP
			{K_F2,K_S},			// I_SAVE
			{K_F3,K_L},			// I_LOAD
			{K_F4,K_O},			// I_OPTIONS
			{K_BACKSPACE,K_CARRE},		// I_CAMERA
			{K_NUMPAD_PLUS,K_GRAY_PAGE_UP},	// I_CAMERA_LEVEL_PLUS
			{K_NUMPAD_MOINS,K_GRAY_PAGE_DOWN},// I_CAMERA_LEVEL_MOINS
			{K_1,0},			// I_WEAPON_1
			{K_2,0},			// I_WEAPON_2
			{K_3,0},			// I_WEAPON_3
			{K_4,0},			// I_WEAPON_4
			{K_5,0},			// I_WEAPON_5
			{K_6,0},			// I_WEAPON_6
			{K_7,0},			// I_WEAPON_7
			{K_N,0},			// I_PINGOUIN
			{K_J,0},			// I_JETPACK
			{K_C,0},			// I_PROTECTION
			{K_F,0},			// I_FOUDRE
#ifndef	__WATCOMC__
			// FEATURE: the Classic's three inputs, with ExtendedInputs. Taken from the Classic 3.2.4.
			{K_9,K_NUMPAD_7},		// I_PREVIOUS
			{K_0,K_NUMPAD_9},		// I_NEXT
			{K_GRAY_SUPPR,K_D},		// I_DELETE
#endif
		} ;

#ifdef	_WIN32
// for WIN95

T_DEF_KEY      	DefKeysDefault95[MAX_INPUT+1] =
		{
			{K_GRAY_UP,K_NUMPAD_8},		// I_UP
			{K_GRAY_DOWN,K_NUMPAD_2},	// I_DOWN
			{K_GRAY_LEFT,K_NUMPAD_4},	// I_LEFT
			{K_GRAY_RIGHT,K_NUMPAD_6},	// I_RIGHT
			{K_ALT,0},			// I_THROW
			{K_CTRL,0},			// I_COMPORTEMENT
			{K_SHIFT,0},			// I_INVENTORY
			{K_SPACE,K_NUMPAD_5},		// I_ACTION_M
			{K_W,K_GRAY_END},		// I_ACTION_ALWAYS
			{K_ENTER,K_NUMPAD_ENTER},	// I_RETURN
			{K_F10,0},			// I_MENUS
			{K_H,K_TAB},			// I_HOLOMAP
			{K_P,0},			// I_PAUSE
			{K_X,0},			// I_ESQUIVE
			{K_F5,0},			// I_NORMAL
			{K_F6,0},			// I_SPORTIF
			{K_F7,0},			// I_AGRESSIF
			{K_F8,0},			// I_DISCRET
			{K_F1,0},			// I_HELP
			{K_F2,K_S},			// I_SAVE
			{K_F3,K_L},			// I_LOAD
			{K_F4,K_O},			// I_OPTIONS
			{K_BACKSPACE,K_CARRE},		// I_CAMERA
			{K_NUMPAD_PLUS,K_GRAY_PAGE_UP},	// I_CAMERA_LEVEL_PLUS
			{K_NUMPAD_MOINS,K_GRAY_PAGE_DOWN},// I_CAMERA_LEVEL_MOINS
			{K_1,0},			// I_WEAPON_1
			{K_2,0},			// I_WEAPON_2
			{K_3,0},			// I_WEAPON_3
			{K_4,0},			// I_WEAPON_4
			{K_5,0},			// I_WEAPON_5
			{K_6,0},			// I_WEAPON_6
			{K_7,0},			// I_WEAPON_7
			{K_N,0},			// I_PINGOUIN
			{K_J,0},			// I_JETPACK
			{K_C,0},			// I_PROTECTION
			{K_F,0},			// I_FOUDRE
		} ;
#endif

#ifdef	__WATCOMC__
T_DEF_KEY      	MemoDefKeys[MAX_INPUT+1] ;
T_DEF_KEY      	DefKeys[MAX_INPUT+1] ;

// tableau de configuration des touches utilisé au cours du jeux
U32		TabInputBit[MAX_INPUT*2+1]  ;
#else
// FEATURE: room for the Classic's 39 inputs, each mask a low and a high word. Taken from the Classic 3.2.4.
T_DEF_KEY      	MemoDefKeys[MAX_INPUT_EXTENDED+1] ;
T_DEF_KEY      	DefKeys[MAX_INPUT_EXTENDED+1] ;

U32		TabInputBit[MAX_INPUT_EXTENDED*2*2]  ;

/*
 * FEATURE: the gamepad's map with EnableGamepad, lba2.cfg's GInput%d_1
 * and GInput%d_2, a button's code PAD_KEY plus its number, the sticks'
 * directions and the triggers 21 to 30, and its defaults, TLBA2C.exe
 * 0x855ad8: forward and back on the triggers, the turns on either stick,
 * the specials on the pad, the previous and next behaviours on the right
 * stick. Taken from the Classic 3.2.4.
 */
T_DEF_KEY      	PadKeysDefault[MAX_INPUT_EXTENDED+1] =
		{
			{PAD_KEY+30,0},			// I_UP: right trigger
			{PAD_KEY+29,0},			// I_DOWN: left trigger
			{PAD_KEY+21,PAD_KEY+25},	// I_LEFT: either stick left
			{PAD_KEY+22,PAD_KEY+26},	// I_RIGHT: either stick right
			{PAD_KEY+10,0},			// I_THROW: right shoulder
			{PAD_KEY+9,0},			// I_COMPORTEMENT: left shoulder
			{PAD_KEY+3,0},			// I_INVENTORY: Y
			{PAD_KEY+2,0},			// I_ACTION_M: X
			{PAD_KEY+0,0},			// I_ACTION_ALWAYS: A
			{PAD_KEY+1,0},			// I_RETURN: B
			{PAD_KEY+6,0},			// I_MENUS: Start
			{PAD_KEY+4,0},			// I_HOLOMAP: Back
			{0,0},				// I_PAUSE
			{PAD_KEY+7,PAD_KEY+8},		// I_ESQUIVE: either stick's click
			{0,0},				// I_NORMAL
			{0,0},				// I_SPORTIF
			{0,0},				// I_AGRESSIF
			{0,0},				// I_DISCRET
			{0,0},				// I_HELP
			{0,0},				// I_SAVE
			{0,0},				// I_LOAD
			{0,0},				// I_OPTIONS
			{0,0},				// I_CAMERA
			{0,0},				// I_CAMERA_LEVEL_PLUS
			{0,0},				// I_CAMERA_LEVEL_MOINS
			{0,0},				// I_WEAPON_1
			{0,0},				// I_WEAPON_2
			{0,0},				// I_WEAPON_3
			{0,0},				// I_WEAPON_4
			{0,0},				// I_WEAPON_5
			{0,0},				// I_WEAPON_6
			{0,0},				// I_WEAPON_7
			{PAD_KEY+12,0},			// I_PINGOUIN: pad down
			{PAD_KEY+11,0},			// I_JETPACK: pad up
			{PAD_KEY+13,0},			// I_PROTECTION: pad left
			{PAD_KEY+14,0},			// I_FOUDRE: pad right
			{PAD_KEY+27,0},			// I_PREVIOUS: right stick up
			{PAD_KEY+28,0},			// I_NEXT: right stick down
			{PAD_KEY+2,0},			// I_DELETE: X
		} ;

T_DEF_KEY      	PadKeys[MAX_INPUT_EXTENDED+1] ;
#endif


/*══════════════════════════════════════════════════════════════════════════*
			██████┐ ██┐ ██┐ ██████┐ ██████┐
			└─██┌─┘ ███┐██│ └─██┌─┘ └─██┌─┘
			  ██│   ██████│   ██│     ██│
			  ██│   ██┌███│   ██│     ██│
			██████┐ ██│└██│ ██████┐   ██│
			└─────┘ └─┘ └─┘ └─────┘   └─┘
 *══════════════════════════════════════════════════════════════════════════*/

#ifndef	__WATCOMC__
//-------------------------------------------------------------------------
/*
 * FEATURE: the gamepad's map and its tables with EnableGamepad. Taken
 * from the Classic 3.2.4.
 *
 * InitPadKeys is TLBA2C.exe 0x46c6d0: each button's key in the game's
 * table the key of the first input the player's map gives it, its first
 * key or else its second, but the deletion's, in the menus' table.
 *
 * FIXED: the Classic passes by the deletion's first button, which then
 * deletes nothing in the menus and is written again as the button the
 * menus' table gives it. Both are read.
 */
void	InitPadKeys( void )
{
	S32	b, n, nb ;
	U32	key ;

	nb = ExtendedInputs ? MAX_INPUT_EXTENDED : MAX_INPUT ;

	for( b=0; b<MAX_PAD_BUTTONS; b++ )
	{
		PadKeyMap[b] = 0 ;

		for( n=0; n<nb; n++ )
		{
			if( PadKeys[n].Key1==(U32)(PAD_KEY+b)
			OR  PadKeys[n].Key2==(U32)(PAD_KEY+b) )
			{
				key = DefKeys[n].Key1 ;
				if( !key )	key = DefKeys[n].Key2 ;

				if( n==38 )	PadKeyMapMenu[b] = key ;
				else		PadKeyMap[b] = key ;
				break ;
			}
		}
	}
}

//-------------------------------------------------------------------------
/*
 * InitPadInputs is TLBA2C.exe 0x46c620: the player's map again from the
 * tables, each input the buttons whose key is one of its own, the
 * deletion's from the menus' table, its first and its last.
 */
static	void	InitPadInputs( void )
{
	S32	b, n, nb ;
	U32	key ;

	nb = ExtendedInputs ? MAX_INPUT_EXTENDED : MAX_INPUT ;

	for( n=0; n<nb; n++ )
	{
		PadKeys[n].Key1 = 0 ;
		PadKeys[n].Key2 = 0 ;

		for( b=0; b<MAX_PAD_BUTTONS; b++ )
		{
			if( n==38 )	key = PadKeyMapMenu[b] ;
			else		key = PadKeyMap[b] ;

			if( key
			AND (key==DefKeys[n].Key1 OR key==DefKeys[n].Key2) )
			{
				if( !PadKeys[n].Key1 )	PadKeys[n].Key1 = PAD_KEY+b ;
				else			PadKeys[n].Key2 = PAD_KEY+b ;
			}
		}
	}
}

//-------------------------------------------------------------------------
// RestoreGamepad is TLBA2C.exe 0x46ca00: the gamepad's default map.
void	RestoreGamepad( void )
{
	memcpy( PadKeys, PadKeysDefault, sizeof(T_DEF_KEY)*MAX_INPUT_EXTENDED ) ;
}

//-------------------------------------------------------------------------
/*
 * SetPadMenuMode is TLBA2C.exe 0x46ca40: the menus' table held or let
 * go, and on leaving it the keys and the inputs let go (ClearInput, as
 * MyClearInput 0x46c770 does), so that the keys it pressed go up. It
 * acts with EnableGamepad alone: with the key at 0 the game's keys stay
 * as they are.
 */
void	SetPadMenuMode( S32 mode )
{
	if( !EnableGamepad )	return ;

	if( mode!=PadMenuMode )
	{
		if( !mode )
		{
			ClearInput() ;
			MyKey = 0 ;
		}
		PadMenuMode = mode ;
	}
}
#endif

//-------------------------------------------------------------------------
#ifdef	__WATCOMC__
void	InitInput( void )
{
	U32	mask ;

	for( NbInput=0; NbInput<MAX_INPUT*2; )
	{
		mask = (1<<(NbInput/2)) ;

		TabInputBit[NbInput++] = mask ;
		TabInputBit[NbInput++] = mask ;
	}

	if( NbInput>64 )	NbInput = 64 ;

	DefineInputKeys( NbInput, (U32*)DefKeys, TabInputBit ) ;
}
#else
/*
 * FEATURE: InitInput TLBA2C.exe 0x46c5b0: each key's mask two words,
 * the inputs' low and high, the high one 0 but with ExtendedInputs,
 * which gives the Classic's 39 inputs, input n's mask 1 shifted by n,
 * their count held to 128. Taken from the Classic 3.2.4.
 */
void	InitInput( void )
{
	uint64_t	mask ;
	U32	nb ;

	if( ExtendedInputs )	nb = MAX_INPUT_EXTENDED ;
	else			nb = MAX_INPUT ;

	for( NbInput=0; NbInput<nb*2; )
	{
		if( ExtendedInputs )	mask = (uint64_t)1<<(NbInput/2) ;
		// the 386 took the count's 5 low bits, which the & takes: C
		// leaves a shift past 31 undefined, and inputs 32 to 35 pass it
		else			mask = (U32)1<<((NbInput/2)&31) ;

		TabInputBit[NbInput*2] = (U32)mask ;
		TabInputBit[NbInput*2+1] = (U32)(mask>>32) ;
		NbInput++ ;
		TabInputBit[NbInput*2] = (U32)mask ;
		TabInputBit[NbInput*2+1] = (U32)(mask>>32) ;
		NbInput++ ;
	}

	if( ExtendedInputs )
	{
		if( NbInput>128 )	NbInput = 128 ;
	}
	else if( NbInput>64 )	NbInput = 64 ;

	// FEATURE: the gamepad's map from its tables with EnableGamepad, as the Classic's InitInput builds it. Taken from the Classic 3.2.4.
	if( EnableGamepad )	InitPadInputs() ;

	DefineInputKeys( NbInput, (U32*)DefKeys, TabInputBit ) ;

	// FEATURE: the default keys in the menus beside the player's, with EnableGamepad. The port's own.
	DefineMenuKeys( NbInput, (U32*)DefKeysDefault, TabInputBit ) ;
}
#endif

//-------------------------------------------------------------------------
void	RestoreInput(void)
{
#ifdef	_WIN32
	T_DEF_KEY *DEFKEYSDEFAULT	;

	if(OSType == OS_WIN95)
	{
		DEFKEYSDEFAULT = DefKeysDefault95;
	}
	else
	{
		DEFKEYSDEFAULT = DefKeysDefault	;
	}
#else
	#define	DEFKEYSDEFAULT	DefKeysDefault
#endif

#ifdef	__WATCOMC__
	memcpy( DefKeys, DEFKEYSDEFAULT, sizeof(T_DEF_KEY)*MAX_INPUT ) ;
#else
	// FEATURE: the Classic's 39 inputs, with ExtendedInputs. Taken from the Classic 3.2.4.
	memcpy( DefKeys, DEFKEYSDEFAULT, sizeof(T_DEF_KEY)*(ExtendedInputs ? MAX_INPUT_EXTENDED : MAX_INPUT) ) ;
#endif
}

//-------------------------------------------------------------------------
void	ReadInputConfig( void )
{
	S32	initkeys = FALSE ;
	S32	winmode ;
	S32	n ;
	char	id[50] ;

	winmode = DefFileBufferReadValueDefault( "WinMode", FALSE ) ;

#ifdef	_WIN32
	if( !winmode )
#else	// _WIN32
	if( winmode )
#endif	// _WIN32
	{
		RestoreInput()	;
	}
	else
	{
#ifdef	_WIN32
		T_DEF_KEY *DEFKEYSDEFAULT	;

		if(OSType == OS_WIN95)
		{
			DEFKEYSDEFAULT = DefKeysDefault95;
		}
		else
		{
			DEFKEYSDEFAULT = DefKeysDefault	;
		}
#else
		#define	DEFKEYSDEFAULT	DefKeysDefault
#endif
		// On peut identifier chaque input avec un tableau de chaine,
		// mais bon, bof !!!

#ifdef	__WATCOMC__
		for( n=0; n<MAX_INPUT; n++ )
#else
		// FEATURE: the Classic's 39 inputs, with ExtendedInputs. Taken from the Classic 3.2.4.
		for( n=0; n<(ExtendedInputs ? MAX_INPUT_EXTENDED : MAX_INPUT); n++ )
#endif
		{
			sprintf( id, "Input%d_1", n ) ;
			DefKeys[n].Key1 = DefFileBufferReadValueDefault( id, DEFKEYSDEFAULT[n].Key1 ) ;
			// Blindage si les Inputs sont configurés à 0
//			if( !DefKeys[n].Key1 )	DefKeys[n].Key1 = DEFKEYSDEFAULT[n].Key1 ;

			sprintf( id, "Input%d_2", n ) ;
			DefKeys[n].Key2 = DefFileBufferReadValueDefault( id, DEFKEYSDEFAULT[n].Key2 ) ;
			// Blindage si les Inputs sont configurés à 0
//			if( !DefKeys[n].Key2 )	DefKeys[n].Key2 = DEFKEYSDEFAULT[n].Key2 ;
		}
#ifndef	__WATCOMC__

		/*
		 * FEATURE: with EnableGamepad, the gamepad's map read with the
		 * keys, GInput%d_1 and GInput%d_2, as TLBA2C.exe's
		 * ReadInputConfig (0x46c900) reads it. Taken from the Classic
		 * 3.2.4.
		 */
		if( EnableGamepad )
		{
			for( n=0; n<(ExtendedInputs ? MAX_INPUT_EXTENDED : MAX_INPUT); n++ )
			{
				sprintf( id, "GInput%d_1", n ) ;
				PadKeys[n].Key1 = DefFileBufferReadValueDefault( id, PadKeysDefault[n].Key1 ) ;

				sprintf( id, "GInput%d_2", n ) ;
				PadKeys[n].Key2 = DefFileBufferReadValueDefault( id, PadKeysDefault[n].Key2 ) ;
			}
		}
#endif
	}

#ifndef	__WATCOMC__
	/*
	 * FEATURE: with EnableGamepad, the gamepad's default map where the
	 * keys take theirs, and its tables. Taken from the Classic 3.2.4.
	 */
	if( EnableGamepad )
	{
#ifdef	_WIN32
		if( !winmode )
#else	// _WIN32
		if( winmode )
#endif	// _WIN32
		{
			RestoreGamepad() ;
		}
		InitPadKeys() ;
	}
#endif

	InitInput() ;
}

//-------------------------------------------------------------------------
void	WriteInputConfig( void )
{
	S32	n ;
	char	id[50] ;

	if( !FileSize(PathConfigFile ) )	return ;

#ifdef	_WIN32
	DefFileBufferWriteValue( "WinMode", TRUE ) ;
#else
	DefFileBufferWriteValue( "WinMode", FALSE ) ;
#endif

	// On peut identifier chaque input avec un tableau de chaine,
	// mais bon, bof !!!

#ifdef	__WATCOMC__
	for( n=0; n<MAX_INPUT; n++ )
#else
	// FEATURE: the Classic's 39 inputs, with ExtendedInputs. Taken from the Classic 3.2.4.
	for( n=0; n<(ExtendedInputs ? MAX_INPUT_EXTENDED : MAX_INPUT); n++ )
#endif
	{
		sprintf( id, "Input%d_1", n ) ;
		DefFileBufferWriteValue( id, DefKeys[n].Key1 ) ;

		sprintf( id, "Input%d_2", n ) ;
		DefFileBufferWriteValue( id, DefKeys[n].Key2 ) ;
	}

#ifndef	__WATCOMC__
	// FEATURE: with EnableGamepad, the gamepad's map, as the Classic writes it. Taken from the Classic 3.2.4.
	if( EnableGamepad )
	{
		for( n=0; n<(ExtendedInputs ? MAX_INPUT_EXTENDED : MAX_INPUT); n++ )
		{
			sprintf( id, "GInput%d_1", n ) ;
			DefFileBufferWriteValue( id, PadKeys[n].Key1 ) ;

			sprintf( id, "GInput%d_2", n ) ;
			DefFileBufferWriteValue( id, PadKeys[n].Key2 ) ;
		}
	}
#endif
}

//-------------------------------------------------------------------------
void    MyGetInput(void)
{
#ifdef	_WIN32
	GetJoys((U32*)&TabKeys[256])	;
#endif
	GetInput( 0 ) ;	// no norepeat keys

	MyKey = Key ;

	// Attente d'événement de touche dans la boucle

	if( WaitNoKey )
	{
		if( MyKey )
		{
			MyKey = 0 ;
		}
		else	WaitNoKey = 0 ;
	}

#ifdef	LBA_EDITOR
	MyClick = Click ;

	if( WaitNoClick )
	{
		if( MyClick&WaitNoClick )
		{
			MyClick &= ~(WaitNoClick) ;
		}
		else	WaitNoClick = 0 ;
	}
#endif
}

//***************************************************************************
/*──────────────────────────────────────────────────────────────────────────*/
void	WaitNoInput( void )
{
	MyGetInput() ;

	while( MyKey OR Input
#ifdef	LBA_EDITOR
	OR MyClick
#endif
	)	MyGetInput() ;
}

/*──────────────────────────────────────────────────────────────────────────*/
void	WaitInput( void )
{
	MyGetInput() ;

	while( !MyKey AND !Input
#ifdef	LBA_EDITOR
	AND    !MyClick
#endif
	)	MyGetInput() ;
}
//***************************************************************************
