#ifndef	SAVEGAME_H
#define	SAVEGAME_H

extern	U8	*PtrSave ;

#ifdef	DEMO
#define	NB_DEMOSAVE	3
extern	S32	CurrentDemoSave ;
extern	S32	NewDemoSave ;
extern	char	*ListDemoSave[NB_DEMOSAVE] ;

/*--------------------------------------------------------------------------*/
extern	S32	SetDemoSaveGame( S32 num ) ;
/*--------------------------------------------------------------------------*/
#endif

/*--------------------------------------------------------------------------*/
extern void AutoSaveGame(void);
/*--------------------------------------------------------------------------*/
extern void CurrentSaveGame(void);
/*--------------------------------------------------------------------------*/
extern void SaveGame(S32 flagmess);
/*--------------------------------------------------------------------------*/
extern void LoadGameNumCube(void);
/*--------------------------------------------------------------------------*/
#ifdef	FIXES
extern S32 LoadGamePlayerName(void);
#else
extern void LoadGamePlayerName(void);
#endif
/*--------------------------------------------------------------------------*/
extern U8   *LoadGameScreen(void);
/*--------------------------------------------------------------------------*/
extern S32  LoadGame(void);
/*--------------------------------------------------------------------------*/
extern S32  LoadGameOldVersion(void) ;
/*--------------------------------------------------------------------------*/
extern void SaveContexte( S32 savetimerrefhr ) ;
/*--------------------------------------------------------------------------*/
extern S32  LoadContexte( S32 *savetimerrefhr ) ;
/*--------------------------------------------------------------------------*/
#ifdef	FIXES
extern S32  ContexteHolds( U8 *p, S32 size ) ;
/*--------------------------------------------------------------------------*/
#endif

#endif	// SAVEGAME_H
