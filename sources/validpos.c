#include 	"c_extern.h"

S32	ValideCube		;

S32	ValidePos     = TRUE 	;
S32	LastValidePos = TRUE 	;
// FIXED: whether BufferValidePos holds a save's valid position, which RestartValidePos walks.
#ifdef	FIXES
S32	ValidePosLoaded = FALSE ;
#endif

T_OBJET	ValideHero ;
U32	SizeOfBufferValidePos	;
U8	*BufferValidePos	;

//▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀
void	SaveValidePos( void )
{
	T_OBJET	memoobj ;
	S32	timerrefhr = TimerRefHR ;
	T_OBJET	*ptrobj = &ListObjet[NUM_PERSO] ;

	if( ptrobj->LifePoint<=0 )	return ;

	ValideCube = NumCube  ;

	memcpy( &memoobj, ptrobj, sizeof(T_OBJET) ) ;
	memcpy( ptrobj, &ValideHero, sizeof(T_OBJET) ) ;

	PtrSave = BufferValidePos ;

	SaveContexte( timerrefhr ) ;

	SizeOfBufferValidePos = (U32)(PtrSave-BufferValidePos) ;
	// FIXED: the game's own valid position.
#ifdef	FIXES
	ValidePosLoaded = FALSE ;
#endif

	memcpy( ptrobj, &memoobj, sizeof(T_OBJET) ) ;

#ifdef	DEBUG_TOOLS
	if( SizeOfBufferValidePos>=SIZE_BUFFER_VALIDE_POS )
	{
		Message( "Warning: BufferValidePos trop petit (\207a a d\226 patch\202) !", TRUE ) ;
	}
#endif
}

//▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀
#ifdef	FIXES
S32	RestartValidePos( void )
#else
void	RestartValidePos( void )
#endif
{
	S32	flagload ;
	S32	savetimerrefhr ;

	/*
	 * FIXED: LBA2.DOS and LBA2.EXE restore at a clover the valid
	 * position a save holds as it comes, and LoadContexte fills the
	 * game's lists past their ends with its damaged counts and numbers.
	 * The walk of a save's context goes over it first, against the scene
	 * of ValideCube that UseOneClover went to, and RestartValidePos
	 * returns FALSE where it fails, the hero then getting up where he
	 * is, as where his position is valid.
	 */
#ifdef	FIXES
	if( ValidePosLoaded AND !ContexteHolds( BufferValidePos, SizeOfBufferValidePos ) )	return FALSE ;
#endif

	PtrSave = BufferValidePos ;

	flagload = LoadContexte( &savetimerrefhr ) ;

	if( !flagload )	InitLoadedGame( ) ;
	else		LoadFile3dObjects() ;

	NewCube = -1 ;

	ChoicePalette() ;
	CameraCenter( 0 ) ;
	RestoreTimer() ;
	SetTimerHR( savetimerrefhr ) ;
	SaveTimer() ;

#ifdef	FIXES
	return TRUE ;
#endif
}
