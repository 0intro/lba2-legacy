/*══════════════════════════════════════════════════════════════════════════*
	     ██▀▀▀ █▀▀▀█ █   █ █▀▀▀▀       █▀▀▀▀ █▀▀▀█ █▄ ▄█ █▀▀▀▀
	     ▀▀▀▀█ ██▀▀█ ██ ▄▀ ██▀▀        ██ ▀█ ██▀▀█ ██▀ █ ██▀▀
	     ▀▀▀▀▀ ▀▀  ▀ ▀▀▀   ▀▀▀▀▀       ▀▀▀▀▀ ▀▀  ▀ ▀▀  ▀ ▀▀▀▀▀
 *══════════════════════════════════════════════════════════════════════════*/
/*──────────────────────────────────────────────────────────────────────────*/

#include 	"c_extern.h"

extern	char	PlayerName[MAX_SIZE_PLAYER_NAME+1] ;

extern	S32	LastMyJoy ;
extern	S32	LastMyFire ;
extern	S32	LastJoyFlag ;

#ifndef	EDITLBA2
#ifdef __cplusplus
extern "C" U8	*PtrLib3DBufferAnim ;	// P_ANIM.ASM (lib_3D)
#else
extern	U8	*PtrLib3DBufferAnim ;	// P_ANIM.ASM (lib_3D)
#endif

#pragma	aux	PtrLib3DBufferAnim	"*"
#endif

extern	S32	InvSelect 	    ;	// GAMEMENU.C

U8	*PtrSave ;

#ifdef	__WATCOMC__
#define	SAVE_PICTURE	(BufSpeak+150000L)
#else
// FEATURE: a save's picture packed past the lines ScaleBox scales it on, ModeDesiredX apart on the wide screen. The port's own.
#define	SAVE_PICTURE	(BufSpeak+50000L+120*ModeDesiredX)
#endif

#if defined(DEBUG_TOOLS)||defined(TEST_TOOLS)||defined(EDITLBA2)
T_REAL_VALUE_HR	TempoRealAngle ;
S32		LastStepFalling ;
S32		LastStepShifting ;
#endif

#ifdef	DEMO
S32	CurrentDemoSave = 0 ;
S32	NewDemoSave = 0 ;

char	*ListDemoSave[NB_DEMOSAVE] = {
	"demo0.lba",
	"demo1.lba",
	"demo2.lba"
	} ;
#endif

/*══════════════════════════════════════════════════════════════════════════*
    █▀▀█  █   █ █▀▀▀▀ █▀▀▀▀ █▀▀▀▀ █▀▀▀█       █▀▀▀▀ █   █ ██▄ █ █▀▀▀▀ ██▀▀▀
    ██▀▀█ ██  █ ██▀▀  ██▀▀  ██▀▀  ██▀█▀       ██▀▀  ██  █ ██▀██ ██    ▀▀▀▀█
    ▀▀▀▀▀ ▀▀▀▀▀ ▀▀    ▀▀    ▀▀▀▀▀ ▀▀  ▀       ▀▀    ▀▀▀▀▀ ▀▀  ▀ ▀▀▀▀▀ ▀▀▀▀▀
 *══════════════════════════════════════════════════════════════════════════*/
#define	PtrOpen()	PtrSave=Screen

//-------- Lecture
#define	LbaRead(ptr,size)	memcpy( ptr, PtrSave, size ) ;\
				PtrSave += size ;

#define	LbaReadByte(ptr)	ptr = *PtrSave++ ;

#define	LbaReadWord(ptr)	ptr = PeekS16(PtrSave) ;\
				PtrSave += 2 ;

#define	LbaReadLong(ptr)	ptr = PeekS32(PtrSave) ;\
				PtrSave += 4 ;

#define	LbaReadWordAt(ptr)	PokeS16(ptr, PeekS16(PtrSave)) ;\
				PtrSave += 2 ;

#define	LbaReadLongAt(ptr)	PokeS32(ptr, PeekS32(PtrSave)) ;\
				PtrSave += 4 ;

//-------- Ecriture
#define	LbaWrite(ptr,size)	memcpy( PtrSave, ptr, size ) ;\
				PtrSave += size ;

#define	LbaWriteByte(val)	*PtrSave++ = val ;

#define	LbaWriteWord(val)	PokeS16(PtrSave, val) ;\
				PtrSave += 2 ;

#define	LbaWriteLong(val)	PokeS32(PtrSave, val) ;\
				PtrSave += 4 ;

//-------- Structures aux pointeurs
#ifdef	__WATCOMC__
#define	LbaWriteObj3D(obj)	LbaWrite( obj, sizeof(*(obj))-sizeof((obj)->CurrentFrame) )
#define	LbaReadObj3D(obj)	LbaRead( obj, sizeof(*(obj))-sizeof((obj)->CurrentFrame) )
#define	LbaWriteExtra(ext)	LbaWrite( ext, sizeof(T_EXTRA) )
#define	LbaReadExtras(ext,n)	LbaRead( ext, sizeof(T_EXTRA)*(n) )
#define	LbaWriteFlow(flow)	LbaWrite( flow, sizeof(S_PART_FLOW) )
#define	LbaReadFlow(flow)	LbaRead( flow, sizeof(S_PART_FLOW) )

#define	SIZE_SAVE_OBJ3D		(sizeof(T_OBJ_3D)-sizeof(((T_OBJ_3D*)0)->CurrentFrame))
#define	SIZE_SAVE_EXTRA		sizeof(T_EXTRA)
#define	SIZE_SAVE_FLOW		sizeof(S_PART_FLOW)
#else
#define	OBJ3D_DOS	offsetof(T_OBJ_3D,Body), 5, offsetof(T_OBJ_3D,CurrentFrame)
#define	EXTRA_DOS	offsetof(T_EXTRA,PtrBody), 1, sizeof(T_EXTRA)
#define	FLOW_DOS	offsetof(S_PART_FLOW,PtrListDot), 1, sizeof(S_PART_FLOW)

#define	LbaWriteObj3D(obj)	(PtrSave = dosput( PtrSave, obj, OBJ3D_DOS ))
#define	LbaReadObj3D(obj)	(PtrSave = dosget( PtrSave, obj, OBJ3D_DOS ))
#define	LbaWriteExtra(ext)	(PtrSave = dosput( PtrSave, ext, EXTRA_DOS ))
#define	LbaReadExtras(ext,n)	(PtrSave = GetExtras( PtrSave, ext, n ))
#define	LbaWriteFlow(flow)	(PtrSave = dosput( PtrSave, flow, FLOW_DOS ))
#define	LbaReadFlow(flow)	(PtrSave = dosget( PtrSave, flow, FLOW_DOS ))

// a structure's bytes in the DOS build's layout, its pointers 32 bits
#define	DOSSIZE(d)		DOSSIZE3(d)
#define	DOSSIZE3(ptr,n,end)	((end)-(n)*(sizeof(void*)-4))
#define	SIZE_SAVE_OBJ3D		DOSSIZE( OBJ3D_DOS )
#define	SIZE_SAVE_EXTRA		DOSSIZE( EXTRA_DOS )
#define	SIZE_SAVE_FLOW		DOSSIZE( FLOW_DOS )

/*
 * A save holds an object's T_OBJ_3D but its frame, each extra and each
 * flow in the DOS build's layout, so that it has that layout on every
 * host: the pointers' fields (Body, NextBody and Anim, which hold a
 * number or a pointer, Texture and NextTexture, an extra's PtrBody and
 * a flow's PtrListDot) go as 32 bits.
 */
static U8	*GetExtras( U8 *p, T_EXTRA *ext, S32 n )
{
	for( ; n>0; n--, ext++ )
		p = dosget( p, ext, EXTRA_DOS ) ;

	return p ;
}
#endif

/*──────────────────────────────────────────────────────────────────────────*/
// Resultat pas terrible
#ifndef	EDITLBA2
void	RemapPicture( U8 *buf, U32 size )
{
	S32	n ;
	U8	newpal[256] ;
	U8	*ptr ;
	U8	r,v,b ;

//	if( PtrPal==PtrPalNormal )	return ;
	// Mettre un moyen plus clean !!!!!!
	if( !memcmp(PtrPal,PtrPalNormal,768) )	return ;

	ptr = PtrPal ;
	for( n=0; n<768; n++ )	*ptr++ >>= 2 ;

	ptr = PtrPalNormal ;
	for( n=0; n<768; n++ )	*ptr++ >>= 2 ;

//	ptr = PtrPal+10*3 ;
	ptr = PtrPal ;
//	for( n=10; n<245; n++ )
	/*
	 * FIXED: LBA2.DOS and LBA2.EXE remap colours 0 to 254 and leave
	 * newpal[255] unset, so that the picture's pixels of colour 255
	 * take the stack's byte. The 256 colours are remapped.
	 */
#ifdef	FIXES
	for( n=0; n<256; n++ )
#else
	for( n=0; n<255; n++ )
#endif
	{
		// ATTENTION: ne pas passer les (*ptr++) directement en
		// parametre sinon, l'empilage du C passerait b,v,r
		r = *ptr++ ;
		v = *ptr++ ;
		b = *ptr++ ;

		newpal[n] = SearchBoundColRGB( r, v, b,
					       PtrPalNormal, 0, 255 ) ;
//		newpal[n] = SearchBoundColRGB( r, v, b,
//					       PtrPalNormal, 10, 245 ) ;
	}

	for( n=0; n<size; n++, buf++ )
	{
		*buf = newpal[*buf] ;
	}

	ptr = PtrPal ;
	for( n=0; n<768; n++ )	*ptr++ <<= 2 ;

	ptr = PtrPalNormal ;
	for( n=0; n<768; n++ )	*ptr++ <<= 2 ;
}

#ifdef	DEMO
S32	SetDemoSaveGame( S32 num )
{
	NewDemoSave = CurrentDemoSave = num ;

	if( num<NB_DEMOSAVE )
	{
		strcpy( GamePathname, PATH_SAVE ) ;
		strcat( GamePathname, ListDemoSave[CurrentDemoSave] ) ;

		return TRUE ;
	}

	return FALSE ;
}
#endif	// DEMO

/*══════════════════════════════════════════════════════════════════════════*
	  █▀▀▀▄  █    ██▀▀▀ █  ▄▀       █▀▀▀▀ █   █ ██▄ █ █▀▀▀▀ ██▀▀▀
	  ██  █  ██   ▀▀▀▀█ ██▀▄        ██▀▀  ██  █ ██▀██ ██    ▀▀▀▀█
	  ▀▀▀▀   ▀▀   ▀▀▀▀▀ ▀▀  ▀       ▀▀    ▀▀▀▀▀ ▀▀  ▀ ▀▀▀▀▀ ▀▀▀▀▀
 *══════════════════════════════════════════════════════════════════════════*/
/*──────────────────────────────────────────────────────────────────────────*/
// Version Jeu uniquement
void	AutoSaveGame(void)
{
#ifndef	DEMO
	U8	memonumversion = NumVersion ;
	char	memoplayername[MAX_SIZE_PLAYER_NAME+1] ;
	char	memogamepathname[_MAX_PATH] ;

	if( DemoSlide OR PLAY_THE_END )	return ;

	SaveTimer() ;

	strcpy( memoplayername, PlayerName ) ;
	strcpy( memogamepathname, GamePathname ) ;

	strcpy( GamePathname, AUTOSAVE_FILENAME ) ;
	strcpy( PlayerName, AUTOSAVE_NAME ) ;

#ifdef	DEBUG_TOOLS
	{
	// ATTENTION : tempo uniquement interne a adeline
	char *pt ;

	DefFileBufferInit( "C:\\DOS\\EXTEND\\NAME.ME", BufSpeak, 640*480 ) ;

	pt = DefFileBufferReadString( "Poste" )	;

	if( pt AND *pt )
	{
		strcat( PlayerName, " " ) ;
		strncat( PlayerName, pt, MAX_SIZE_PLAYER_NAME-9 )  ;
	}
	}
#endif

	NumVersion = NUM_VERSION ;	// Sauvegarde non compactee

	SaveGame( FALSE ) ;

	NumVersion = memonumversion ;
	strcpy( PlayerName, memoplayername ) ;
	strcpy( GamePathname, memogamepathname ) ;

	RestoreTimer() ;
#endif	// DEMO
}

/*──────────────────────────────────────────────────────────────────────────*/
void	CurrentSaveGame(void)
{
	U8	memonumversion = NumVersion ;
	char	memoplayername[MAX_SIZE_PLAYER_NAME+1] ;
	char	memogamepathname[_MAX_PATH] ;

	if( DemoSlide OR PLAY_THE_END )	return ;

	SaveTimer() ;

	strcpy( memoplayername, PlayerName ) ;
	strcpy( memogamepathname, GamePathname ) ;

	strcpy( GamePathname, CURRENTSAVE_FILENAME ) ;
	strcpy( PlayerName, CURRENTSAVE_NAME ) ;

#ifdef	DEBUG_TOOLS
	{
	// ATTENTION : tempo uniquement interne a adeline
	char *pt ;

	DefFileBufferInit( "C:\\DOS\\EXTEND\\NAME.ME", BufSpeak, 640*480 ) ;

	pt = DefFileBufferReadString( "Poste" )	;

	if( pt AND *pt )
	{
		strcat( PlayerName, " " ) ;
		strncat( PlayerName, pt, MAX_SIZE_PLAYER_NAME-9 )  ;
	}
	}
#endif

	NumVersion = NUM_VERSION ;	// Sauvegarde non compactee

	SaveGame( FALSE ) ;

	NumVersion = memonumversion ;
	strcpy( PlayerName, memoplayername ) ;
	strcpy( GamePathname, memogamepathname ) ;

	RestoreTimer() ;
}
#endif	// EDITLBA2

/*──────────────────────────────────────────────────────────────────────────*/
void	SaveGame( S32 flagmess )
{
	U8	*sizeptr ;
	U8	*memoptr ;
	S32	sizefile ;
#ifndef	EDITLBA2
	S32	savetimerrefhr ;
//	char string[30] ;
//	S32	x0, y0, x1, y1 ;

	// Image 160x120
	ScaleBox( 0, 0, 639, 479, Log, 0, 0, 159, 119, BufSpeak+50000L ) ;	// old Screen
#ifdef	FIXES
	SaveBlock( BufSpeak+50000L, SAVE_PICTURE, 0, 0, 159, 119 ) ;
	RemapPicture( SAVE_PICTURE, 160*120 ) ;
#else
	SaveBlock( BufSpeak+50000L, BufSpeak+150000L, 0, 0, 159, 119 ) ;
	RemapPicture( BufSpeak+150000L, 160*120 ) ;
#endif

	if( flagmess )
	{
/*		strcpy( string, "Sauvegarde en cours ..." ) ;
		ColorFont( LBAWHITE ) ;
		// cadre
		x0 = 320 - SizeFont( string )/2 - 50 ;
		x1 = 320 + SizeFont( string )/2 + 50 ;
		y0 = 240-25 ;
		y1 = 240+25 ;
		ShadeBoxBlk( 0, 0, 639, 479, SCREEN_SHADE_LVL ) ;
		BackupAngles( x0, y0, x1, y1 ) ;
		ShadeBoxBlk( x0, y0, x1, y1, MENU_SHADE_LVL ) ;
		DrawCadre( x0, y0, x1, y1, ALL_ANGLES ) ;
		RestoreAngles( x0, y0, x1, y1 ) ;
		Font( x0+50, y0+7, string ) ;
		BoxStaticFullflip() ;
*/	}

	RestoreTimer() ;
	savetimerrefhr = TimerRefHR ;
	SaveTimer() ;

	PtrSave = BufSpeak+50000L ;	// old Screen
#else
	PtrSave = (U8*)Screen ;
#endif

	if( flagmess )	// non AUTOSAVE ni CURRENTSAVE
	{
		NumVersion &= SAVE_COMPRESS ;	// ecrase old num version
		NumVersion |= NUM_VERSION ;
	}

	LbaWriteByte( NumVersion ) ;

#ifdef	EDITLBA2
	LbaWriteLong( NewCube ) ;
#else
	LbaWriteLong( NumCube ) ;
#endif

	LbaWrite( PlayerName, strlen(PlayerName)+1 ) ;

	if( NumVersion&SAVE_COMPRESS )
	{
		sizeptr = PtrSave ;
		LbaWriteLong( sizefile ) ;
		memoptr = PtrSave ;
	}

#ifndef	EDITLBA2
#ifdef	FIXES
	LbaWrite( SAVE_PICTURE, 160*120 ) ;
#else
	LbaWrite( BufSpeak+150000L, 160*120 ) ;
#endif
#else
	LbaWrite( PtrScreenSave, 160*120 ) ;
#endif

#ifdef	EDITLBA2
	SaveContexte( KeepTimerRefHR ) ;
#else
	SaveContexte( savetimerrefhr ) ;
#endif

	// sauve position valide si nécessaire
	LbaWriteLong( ValidePos ) ;
	LbaWriteLong( LastValidePos ) ;

	if( !ValidePos )
	{
		LbaWriteLong( ValideCube ) ;
		LbaWriteLong( SizeOfBufferValidePos ) ;
		LbaWrite( BufferValidePos, SizeOfBufferValidePos ) ;
	}

	if( NumVersion&SAVE_COMPRESS )	// Version compactee
	{
		S32	size ;

		sizefile = PtrSave-memoptr ;

		size = Compress_LZSS( (char *)memoptr, (char *)PtrSave, sizefile ) ;
		memcpy( memoptr, PtrSave, size ) ;

		PtrSave = sizeptr ;
		LbaWriteLong( sizefile ) ;
		PtrSave = memoptr+size ;
	}

#ifndef	EDITLBA2
	Save( GamePathname, BufSpeak+50000L, PtrSave-(BufSpeak+50000L) ) ;
#else
	Save( GamePathname, (U8*)Screen, PtrSave-(U8*)Screen ) ;
#endif
}

/*──────────────────────────────────────────────────────────────────────────*/
/*
 * FIXED: LBA2.DOS and LBA2.EXE take a save's sizes as it holds them: a
 * save larger than its buffer loads past it, a name without a 0 within
 * MAX_SIZE_PLAYER_NAME runs past PlayerName, a save cut within its size
 * or its data gives memcpy a negative size, and a damaged size puts the
 * copy and the expansion anywhere. A save loads where it fits its room,
 * SAVE_ROOM_SCREEN in Screen and SAVE_ROOM_BUFSPEAK in BufSpeak from
 * 50000, below the Load list's pointers (ChoosePlayerName), LbaReadName
 * copies the name where a 0 ends it, SaveFits tells whether the data
 * and its expansion fit the room, and the loaders fail otherwise, as
 * where the load fails.
 */
#ifdef	FIXES
#define	SAVE_ROOM_SCREEN	(640*480+RECOVER_AREA)
#define	SAVE_ROOM_BUFSPEAK	((S32)(MAX_PLAYER*(MAX_SIZE_PLAYER_NAME+1))-50000)

static	S32	LbaReadName( void )
{
	char	name[MAX_SIZE_PLAYER_NAME+1] ;
	S32	n ;

	for( n=0; n<=MAX_SIZE_PLAYER_NAME; n++ )
	{
		LbaReadByte( name[n] ) ;
		if( name[n] == 0 )
		{
			strcpy( PlayerName, name ) ;
			return TRUE ;
		}
	}

	return FALSE ;
}

// size bytes of data after the off bytes read, sizefile once expanded
static	S32	SaveFits( S32 sizefile, S32 size, S32 off, S32 room )
{
	return( size>=0 AND sizefile>=0 AND sizefile<=room-off-RECOVER_AREA-size ) ;
}

/*──────────────────────────────────────────────────────────────────────────*/
/*
 * FIXED: LBA2.DOS and LBA2.EXE expand a compressed save from the bytes
 * it holds, and a save cut within its data, as a full disk or a crash
 * leaves it, has ExpandLZ go on through the bytes the buffer held
 * before, which LoadContexte then takes for the save's counts and fills
 * the game's lists with. LzFits walks the stream as ExpandLZ reads it,
 * a byte of flags before each 8 items, a set flag a byte and a clear
 * one a word, its low 4 bits a copy's length less 2 and the others its
 * distance back less 1, and tells whether its size bytes give sizefile
 * bytes, each copy within the bytes before it. The loaders fail
 * otherwise, as where the load fails.
 */
static	S32	LzFits( U8 *src, S32 size, S32 sizefile )
{
	S32	in, out, n, bits ;
	U8	info ;

	in = 0 ;
	out = 0 ;
	while( out < sizefile )
	{
		if( in >= size )	return FALSE ;
		info = src[in++] ;

		for( bits=0; bits<8 AND out<sizefile; bits++, info>>=1 )
		{
			if( info&1 )
			{
				if( in >= size )	return FALSE ;
				in++ ;
				out++ ;
			}
			else
			{
				if( in+2 > size )	return FALSE ;
				n = PeekU16( src+in ) ;
				in += 2 ;
				if( (n>>4)+1 > out )	return FALSE ;
				out += (n&15)+2 ;
			}
		}
	}

	return TRUE ;
}

/*──────────────────────────────────────────────────────────────────────────*/
/*
 * FIXED: LBA2.DOS and LBA2.EXE parse an uncompressed save on past the
 * file's bytes where it was cut, through the bytes the buffer held
 * before, which LoadContexte takes for the save's counts and fills the
 * game's lists with. SaveWhole clears the room past the file's bytes, so
 * that a read there gives 0, and tells whether the file holds the
 * picture and the context's fields up to Checksum, SAVE_SIZE_FIRST bytes
 * in every save, which LoadGameNumCube and LoadGameScreen read. SaveHolds
 * then walks the rest as LoadContexte and LoadGame read it, for
 * LoadGame. The loaders fail where the file holds less, as where the
 * load fails.
 */
// the variables, 42 bytes of globals, a byte for each arrow, 10 for each
// object of the inventory and Checksum's 4
#define	SAVE_SIZE_FIRST	((S32)(MAX_VARS_GAME*sizeof(ListVarGame[0])+MAX_VARS_CUBE*sizeof(ListVarCube[0]))\
			+42+MAX_OBJECTIF+MAX_CUBE+MAX_INVENTORY*10+4)

static	S32	SaveWhole( U8 *buffer, S32 room )
{
	S32	size ;

	size = FileSize( GamePathname ) ;
	memset( buffer+size, 0, room-size ) ;

	return( size >= (PtrSave-buffer)+160*120+SAVE_SIZE_FIRST ) ;
}

#ifndef	EDITLBA2
// an object's 45 fields LoadContexte reads, 104 bytes, its arrays and its T_OBJ_3D
#define	SIZE_SAVE_OBJET	(104+sizeof(((T_OBJET*)0)->Coord)+sizeof(((T_OBJET*)0)->BoundAngle)\
			+sizeof(((T_OBJET*)0)->ExeSwitch)+SIZE_SAVE_OBJ3D)

// an object's record from LoadContexte: its fields after Coord, after BoundAngle
#define	SAVE_OBJ_COORD	(34+sizeof(((T_OBJET*)0)->Coord))
#define	SAVE_OBJ_BOUND	(SAVE_OBJ_COORD+33+sizeof(((T_OBJET*)0)->BoundAngle))
// and its T_OBJ_3D, in the DOS build's layout
#define	SAVE_OBJ_OBJ	(SAVE_OBJ_BOUND+37+sizeof(((T_OBJET*)0)->ExeSwitch))

// whether an offset into a script of size bytes is -1 or within it
#define	SaveOffset(v,size)	((v)>=-1 AND (v)<(size))

/*
 * FIXED: LBA2.DOS and LBA2.EXE take the numbers a save's objects,
 * extras and incrusts hold for the scene's scripts and the resources'
 * tables as they come, and a damaged one reads or writes past them once
 * the game runs: a sprite's number the rows of PtrZvExtra, PtrZvExtraRaw
 * or PtrZvAnim3DS (InitSprite), an animation's ListAnim3DS, an object's
 * IndexFile3D BufferFile3D's table (InitLoadedGame), its offsets its
 * track and its life (DoTrack, DoLife, CleanTrack), a pof's Body
 * BufferPof's table, an impact BufferImpact's, a brick of the
 * labyrinth's place the cube's columns about it (AffOneBrick). The
 * walk holds each within its table, the sprites' rows as the game
 * loaded them, the scripts' sizes as the scene stores them before each,
 * and fails otherwise.
 */
// whether n is -1 or a sprite of the tables InitSprite reads for an object's flags
static	S32	SaveSprite( S32 n, U32 flags )
{
	if( n==-1 )	return TRUE ;
	if( n<0 )	return FALSE ;
	if( flags&ANIM_3DS )	return( n<NbZvAnim3DS ) ;
	return( n<(n>=100 ? NbZvExtra : NbZvExtraRaw) ) ;
}

/*
 * Whether the n objects' records at o hold numbers within the game's
 * lists, the ne extras' records at e: CarryBy -1, an object or a decor,
 * Info3 an object or a brick of the track as Move reads it,
 * NUM_PINGOUIN's Info1 -1 or an incrust, and where WAIT_COORD is set
 * Coord.A3DS.Num -1 or an extra whose PosX is one of
 * Obj_ListRotatedPoints's 550 points, its sprites, Coord.A3DS's under
 * ANIM_3DS, IndexFile3D where it has a body, and its offsets into its
 * scripts, but the hero's labels and memos, which the game keeps from
 * scene to scene and his scripts set before they read them, and its
 * Texture and NextTexture -1 or NULL.
 */
static	S32	SaveObjets( U8 *o, S32 n, U8 *e, S32 ne )
{
	S32	k, v, t, l ;
	U32	f ;

	for( k=0; k<n; k++, o+=SIZE_SAVE_OBJET )
	{
		v = PeekS16(o+SAVE_OBJ_BOUND+8) ;	// CarryBy
		if( v!=-1 AND ((v&~CARRY_BY_DECORS)<0
		OR  (v&~CARRY_BY_DECORS)>=((v&CARRY_BY_DECORS) ? NbObjDecors : n)) )	return FALSE ;

		v = PeekS32(o+30) ;	// Info3
		switch( o[SAVE_OBJ_BOUND+10] )	// Move
		{
			case MOVE_FOLLOW:
			case MOVE_SAME_XZ:
			case MOVE_SAME_XZ_BETA:
				if( v<0 OR v>=n )	return FALSE ;
				break ;

			case MOVE_CIRCLE:
			case MOVE_CIRCLE2:
				if( v<0 OR v>=NbBrickTrack )	return FALSE ;
				break ;
		}

		v = PeekS32(o+22) ;	// Info1
		if( k==NUM_PINGOUIN AND (v<-1 OR v>=MAX_INCRUST_DISP) )	return FALSE ;

		if( PeekU32(o+SAVE_OBJ_BOUND+24)&WAIT_COORD )	// WorkFlags
		{
			v = PeekS32(o+34) ;	// Coord.A3DS.Num
			if( v<-1 OR v>=ne )	return FALSE ;
			if( v!=-1 AND (U32)PeekS32(e+v*SIZE_SAVE_EXTRA)>=550 )	return FALSE ;
		}

		f = PeekU32(o+SAVE_OBJ_BOUND+20) ;	// Flags
		// Coord.A3DS: Num, Deb and Fin
		if( (f&ANIM_3DS) AND (PeekS32(o+34)<0 OR PeekS32(o+34)>=NbAnim3DS
		OR  !SaveSprite( PeekS32(o+38), f ) OR !SaveSprite( PeekS32(o+42), f )) )	return FALSE ;
		if( f&SPRITE_3D )
		{
			if( !SaveSprite( PeekS16(o+SAVE_OBJ_COORD+8), f ) )	return FALSE ;	// Sprite
		}
		else if( (U32)PeekS32(o+SAVE_OBJ_COORD+12)>=PeekU32(BufferFile3D)/4 )	return FALSE ;	// IndexFile3D

		// OffsetTrack and OffsetLife, and OffsetLabelTrack, MemoLabelTrack and MemoComportement but the hero's, which he keeps from scene to scene
		t = PeekS16(ListObjet[k].PtrTrack-2) ;
		l = PeekS16(ListObjet[k].PtrLife-2) ;
		if( !SaveOffset( PeekS16(o+SAVE_OBJ_BOUND), t ) OR !SaveOffset( PeekS16(o+SAVE_OBJ_BOUND+4), l ) )	return FALSE ;
		if( k!=NUM_PERSO AND (!SaveOffset( PeekS16(o+SAVE_OBJ_COORD+10), t ) OR !SaveOffset( PeekS16(o+SAVE_OBJ_BOUND+16), t )
		OR  !SaveOffset( PeekS16(o+SAVE_OBJ_BOUND+18), l )) )	return FALSE ;

		/*
		 * FIXED: LBA2.DOS and LBA2.EXE take an object's Texture and
		 * NextTexture as a save holds them, the pointers of the program
		 * that wrote it where they are neither -1 nor NULL, and draw the
		 * object's polygons through them. The game keeps them at -1, and
		 * the walk holds them to -1 or NULL.
		 */
		f = PeekU32(o+SAVE_OBJ_OBJ+36) ;	// Texture
		if( f!=0 AND f!=0xFFFFFFFF )	return FALSE ;
		f = PeekU32(o+SAVE_OBJ_OBJ+40) ;	// NextTexture
		if( f!=0 AND f!=0xFFFFFFFF )	return FALSE ;
	}

	return TRUE ;
}

/*
 * Whether the n extras' records at e hold numbers within the game's
 * lists, no objects in the save: Owner 255 or an object, and Timer's
 * low byte an object under EXTRA_SEARCH_OBJ and an extra under
 * EXTRA_SEARCH_KEY, and its sprites, its pof, its impact and its brick
 * of the labyrinth within their tables. Owner, Flags and Timer lie at
 * 58, 40 and 44, the DOS build's layout.
 */
static	S32	SaveExtras( U8 *e, S32 n, S32 no )
{
	S32	k ;
	U32	u ;

	for( k=0; k<n; k++, e+=SIZE_SAVE_EXTRA )
	{
		if( e[58]!=255 AND e[58]>=no )	return FALSE ;
		if( (PeekU32(e+40)&EXTRA_SEARCH_OBJ) AND e[44]>=no )	return FALSE ;
		if( (PeekU32(e+40)&EXTRA_SEARCH_KEY) AND e[44]>=MAX_EXTRAS )	return FALSE ;

		// Sprite at 32: a raw sprite, or under bit 15 AffSpecial's pof, its Body at 48, or a brick of the labyrinth
		u = (U16)PeekS16(e+32) ;
		if( u!=0xFFFF AND !(u&32768) AND u>=(U32)NbZvExtraRaw )	return FALSE ;
		if( u==32768 AND (U16)PeekS16(e+48)>=PeekU32(BufferPof)/4 )	return FALSE ;
		if( u==32768+4 AND (PeekS32(e)<SIZE_BRICK_XZ OR PeekS32(e)>=(SIZE_CUBE_X-1)*SIZE_BRICK_XZ
		OR  PeekS32(e+4)<SIZE_BRICK_Y OR PeekS32(e+4)>=(SIZE_CUBE_Y-1)*SIZE_BRICK_Y
		OR  PeekS32(e+8)<0 OR PeekS32(e+8)>=(SIZE_CUBE_Z-1)*SIZE_BRICK_XZ) )	return FALSE ;
		// Body to Divers, at 54, under EXTRA_ANIM_SPRITE, and Impact at 60 under EXTRA_NEW_IMPACT
		if( (PeekU32(e+40)&EXTRA_ANIM_SPRITE) AND ((U16)PeekS16(e+48)>=NbZvExtraRaw OR (U16)PeekS16(e+54)>=NbZvExtraRaw) )	return FALSE ;
		if( (PeekU32(e+40)&EXTRA_NEW_IMPACT) AND (U32)PeekS32(e+60)>=PeekU32(BufferImpact)/4 )	return FALSE ;
	}

	return TRUE ;
}

/*
 * Whether the n incrusts at i hold numbers within the game's lists, no
 * objects in the save: the object a Move of 1 follows, its Info's low
 * byte, and of 2, Move's high byte, a system text's Num one of
 * DefSysText's 4, and a sprite's one of InitSprite's. Num, Type, Info and
 * Move lie at 0, 6, 8 and 10.
 */
static	S32	SaveIncrusts( U8 *i, S32 n, S32 no )
{
	S32	k ;

	for( k=0; k<n; k++, i+=sizeof(T_INCRUST_DISP) )
	{
		if( i[10]==1 AND i[8]>=no )	return FALSE ;
		if( i[10]==2 AND i[11]>=no )	return FALSE ;
		if( i[6]==INCRUST_SYS_TEXT AND (U16)PeekS16(i)>=4 )	return FALSE ;
		if( i[6]==INCRUST_SPRITE AND !SaveSprite( PeekS16(i), 0 ) )	return FALSE ;
	}

	return TRUE ;
}

/*
 * The end of a context's data from p, as LoadContexte reads it, where
 * the data holds it whole within end, each count within its list: the
 * patches' sizes the scene's, and the second half where its checksum is
 * Checksum and its SceneStartX other than -1. NULL otherwise.
 */
static	U8	*ContexteWalk( U8 *p, U8 *end )
{
	U8	*g, *objets, *extras, *incrusts ;
	S32	n, k, nbobjets, nbextras, nbincrusts, start ;

	p += SAVE_SIZE_FIRST ;
	if( p > end )	return NULL ;

	/*
	 * FIXED: LBA2.DOS and LBA2.EXE take the numbers a save holds for the
	 * game's lists as they come, and a damaged one indexes past its list
	 * once the game runs: Comportement ListComportement, MagicLevel the
	 * magic's tables of 5 levels, NumObjFollow ListObjet, an inventory
	 * object's IdObj3D its TabObj3D, MagicBall and ExtraConque ListExtra,
	 * InvSelect TabIndir, NumBuggy ListObjet, CurrentArdoise and NbArdoise
	 * ListArdoise, VueCamera the camera's views. The walk holds each within
	 * its list, MagicBall and ExtraConque at -1 too, and ValideCube, the
	 * cube a clover takes the hero back to, to one of MAX_CUBE, as
	 * LoadGameNumCube holds NewCube. The load fails otherwise, as where
	 * the load fails.
	 */
	g = p-SAVE_SIZE_FIRST+MAX_VARS_GAME*sizeof(ListVarGame[0])+MAX_VARS_CUBE*sizeof(ListVarCube[0]) ;
	if( g[0]>=MAX_COMPORTEMENTS OR g[5]>4 OR g[39]>=MAX_OBJETS )	return NULL ;
	// SceneStartX, -1 where LoadContexte starts the hero at the scene's start and stops at the checksum
	start = PeekS32(g+10) ;
	// after the 42 bytes of globals and the arrows, each inventory object's PtMagie, FlagInv and IdObj3D
	for( g+=42+MAX_OBJECTIF+MAX_CUBE, k=0; k<MAX_INVENTORY; k++, g+=10 )
	{
		if( PeekS16(g+8)<0 OR PeekS16(g+8)>=(S32)sizeof(TabInv[0].TabObj3D) )	return NULL ;
	}

	if( PeekS32(p-4) == Checksum AND start != -1 )
	{
		g = p ;
		// 51 bytes of globals, then 7 longs for each dart
		p += 51+MAX_DARTS*28 ;

		if( p+4 > end )	return NULL ;
		// MagicBall, InvSelect and ExtraConque
		if( PeekS32(g+22)<-1 OR PeekS32(g+22)>=MAX_EXTRAS
		OR  PeekS32(g+38)<0 OR PeekS32(g+38)>=MAX_BOX_INVENTORY
		OR  PeekS32(g+42)<-1 OR PeekS32(g+42)>=MAX_EXTRAS )	return NULL ;
		n = PeekS32(p) ;
		// FIXED: the objects LoadScene set up, NbObjets of them, where the others hold an earlier scene's scripts.
		if( n<0 OR n>NbObjets )	return NULL ;
		objets = p+4 ;
		nbobjets = n ;
		p += 4+n*SIZE_SAVE_OBJET ;

		if( p+8 > end )	return NULL ;
		n = PeekS32(p) ;
		if( n<0 OR n>NbPatches )	return NULL ;
		p += 8 ;
		for( k=0; k<n; k++ )	p += ListPatches[k].Size ;

		if( p+1 > end )	return NULL ;
		n = *p++ ;
		if( n>MAX_EXTRAS )	return NULL ;
		extras = p ;
		nbextras = n ;
		p += n*SIZE_SAVE_EXTRA ;

		if( p+4 > end )	return NULL ;
		n = PeekS32(p) ;
		// FIXED: the scene's zones, NbZones of them in its buffer.
		if( n<0 OR n>NbZones )	return NULL ;
		p += 4+n*16 ;

		if( p+1 > end )	return NULL ;
		n = *p++ ;
		if( n>MAX_INCRUST_DISP )	return NULL ;
		incrusts = p ;
		nbincrusts = n ;
		p += n*sizeof(T_INCRUST_DISP) ;

		if( p+1 > end )	return NULL ;
		n = *p++ ;
		if( n>MAX_FLOWS )	return NULL ;
		for( k=0; k<n; k++ )
		{
			p += SIZE_SAVE_FLOW ;
			if( p+1 > end OR *p>MAX_FLOW_DOTS )	return NULL ;
			// FIXED: the flow's NbDot within its MAX_FLOW_DOTS dots, which AnimParticleFlow writes and AffParticleFlow draws.
			if( PeekS32(p-SIZE_SAVE_FLOW+12)<0 OR PeekS32(p-SIZE_SAVE_FLOW+12)>MAX_FLOW_DOTS )	return NULL ;
			p += 1+(*p)*sizeof(S_ONE_DOT) ;
		}

		// 77 bytes of the camera's and other globals, the buggies, the slates
		g = p ;
		p += 77+sizeof(S_BUGGY)*MAX_BUGGYS+MAX_ARDOISE ;

		if( p > end )	return NULL ;
		// NumBuggy, CurrentArdoise, NbArdoise and VueCamera
		if( (g[70]&~BUGGY_PRESENT)>=MAX_OBJETS OR p[-6]>=MAX_ARDOISE OR p[-5]>MAX_ARDOISE
		OR  PeekS32(p-4)<0 OR PeekS32(p-4)>=NB_VUE_CAMERA )	return NULL ;

		/*
		 * FIXED: LBA2.DOS and LBA2.EXE take the numbers the objects,
		 * extras and incrusts of a save hold for the game's lists as they
		 * come, and a damaged one indexes past its list once the game
		 * runs: an object's CarryBy ListObjet or ListDecors, its Info3
		 * ListObjet or ListBrickTrack, the penguin's Info1
		 * ListIncrustDisp, Coord.A3DS.Num under WAIT_COORD ListExtra and
		 * the extra's PosX Obj_ListRotatedPoints, an extra's Owner and
		 * Timer ListObjet or ListExtra, an incrust's Info and Move
		 * ListObjet and its Num DefSysText. The walk holds each within
		 * its list, the objects within the save's, and fails otherwise.
		 */
		if( !SaveObjets( objets, nbobjets, extras, nbextras )
		OR  !SaveExtras( extras, nbextras, nbobjets )
		OR  !SaveIncrusts( incrusts, nbincrusts, nbobjets ) )	return NULL ;
	}

	return( p ) ;
}

/*
 * Whether a save's data, from its picture at p to end, holds the save
 * whole: its context, then LoadGame's valid position.
 */
static	S32	SaveWalk( U8 *p, U8 *end )
{
	S32	n ;

	p = ContexteWalk( p+160*120, end ) ;
	if( !p )	return FALSE ;

	// LoadGame's valid position
	if( p+8 > end )	return FALSE ;
	if( PeekS32(p) )	return( p+8 <= end ) ;
	if( p+16 > end )	return FALSE ;
	if( PeekS32(p+8)<0 OR PeekS32(p+8)>=MAX_CUBE )	return FALSE ;
	n = PeekS32(p+12) ;
	if( n<0 OR n>SIZE_BUFFER_VALIDE_POS )	return FALSE ;

	return( p+16+n <= end ) ;
}

// an uncompressed save's room cleared and its data walked, for LoadGame
static	S32	SaveHolds( U8 *buffer, S32 room )
{
	return( SaveWhole( buffer, room ) AND SaveWalk( PtrSave, buffer+FileSize( GamePathname ) ) ) ;
}

// whether size bytes at p hold a context whole, for RestartValidePos
S32	ContexteHolds( U8 *p, S32 size )
{
	return( ContexteWalk( p, p+size ) != NULL ) ;
}
#endif
#endif

// Version 4 : LBA II only !!
/*
 * FIXED: LBA2.DOS and LBA2.EXE parse what is left in Screen when the
 * load fails. PtrSave is then NULL, and the callers return. Taken from
 * the Classic 3.2.4.
 */
// FIXED: a save loaded where it fits SAVE_ROOM_SCREEN.
#ifdef	FIXES
#define	LoadGameV4(name)	PtrSave = FileSize( name )<=SAVE_ROOM_SCREEN AND Load( name, (U8*)Screen ) ? (U8*)Screen : NULL ;
#else
#define	LoadGameV4(name)	Load( name, (U8*)Screen ) ;\
				PtrSave = (U8*)Screen ;
#endif

#ifndef	EDITLBA2
/*──────────────────────────────────────────────────────────────────────────*/
void	LoadGameNumCube( void)
{
	U8	numversion ;
#ifdef	FIXES
	S32	newcube ;

	LoadGameV4( GamePathname ) ;
	if( !PtrSave )	return ;

	newcube = NewCube ;
#else
	U8	wbyte ;
	U8	*ptr  ;

	LoadGameV4( GamePathname ) ;
#endif
	LbaReadByte( numversion ) ;	// num version
	LbaReadLong( NewCube ) ;

	/*
	 * FIXED: LBA2.DOS and LBA2.EXE go to the cube a save names whatever
	 * it is: LoadScene reads scene.hqr before its first scene for a
	 * damaged one below 0, and TabArrow holds MAX_CUBE cubes. The cube is
	 * one of MAX_CUBE, NewCube as it was otherwise, and LoadGame fails.
	 */
#ifdef	FIXES
	if( NewCube<0 OR NewCube>=MAX_CUBE )
	{
		NewCube = newcube ;
		return ;
	}

	// FIXED: the name read where a 0 ends it.
	if( !LbaReadName() )	return ;

	// FIXED: an uncompressed save read where the file holds it up to Checksum.
	if( !(numversion&SAVE_COMPRESS) AND !SaveWhole( (U8*)Screen, SAVE_ROOM_SCREEN ) )	return ;
#else
	ptr = (U8 *)PlayerName ;
	do
	{
		LbaReadByte( wbyte ) ;
		*ptr++ = wbyte ;

	} while( wbyte != 0 ) ;
#endif

	if( numversion&SAVE_COMPRESS )	// Version compactee
	{
		U8	*ptrdecomp ;
		S32	sizefile ;
		S32	size ;

		LbaReadLong( sizefile ) ;
		size = FileSize( GamePathname )-(PtrSave-(U8*)Screen) ;

		// FIXED: the save expanded where it fits SAVE_ROOM_SCREEN.
#ifdef	FIXES
		if( !SaveFits( sizefile, size, PtrSave-(U8*)Screen, SAVE_ROOM_SCREEN ) )	return ;
		// FIXED: and where its data holds it whole.
		if( !LzFits( PtrSave, size, sizefile ) )	return ;

		ptrdecomp = (U8*)PtrSave + sizefile + RECOVER_AREA ;
		// FIXED: memcpy overlaps where the data runs past sizefile and RECOVER_AREA, as a damaged size makes it: memmove.
		memmove( ptrdecomp, PtrSave, size ) ;
#else
		ptrdecomp = (U8*)PtrSave + sizefile + RECOVER_AREA ;
		memcpy( ptrdecomp, PtrSave, size ) ;
#endif
		ExpandLZ( PtrSave, ptrdecomp, sizefile, 2 ) ;
	}

	PtrSave += 160*120 ;	// Skip Image

	// list Var game
	LbaRead( ListVarGame, MAX_VARS_GAME*sizeof(ListVarGame[0]) ) ;
}

/*──────────────────────────────────────────────────────────────────────────*/
/*
 * FIXED: LBA2.DOS and LBA2.EXE copy the save's name until a 0, past an
 * empty or cut file's bytes into what the buffer held before, and past
 * PlayerName. The name is copied, and TRUE returned, where a 0 ends it
 * within the file and MAX_SIZE_PLAYER_NAME. PlayerName stays as it was
 * otherwise.
 */
#ifdef	FIXES
S32	LoadGamePlayerName( void)
#else
void	LoadGamePlayerName( void)
#endif
{
#ifdef	FIXES
	U32	size ;
	U32	n ;
#else
	U8	wbyte ;
	S32	newcube ;
	U8	*ptr ;
#endif

#ifdef	EDITLBA2
	PtrSave = BufTempo ;
#else
	PtrSave = BufSpeak+50000L ;
#endif

	// FIXED: the save loaded where it fits SAVE_ROOM_BUFSPEAK.
#ifdef	FIXES
	size = FileSize( GamePathname )<=SAVE_ROOM_BUFSPEAK ? Load( GamePathname, PtrSave ) : 0 ;

	// after num version and num cube
	for( n=0; n<=MAX_SIZE_PLAYER_NAME AND 5+n<size; n++ )
	{
		if( PtrSave[5+n] == 0 )
		{
			memcpy( PlayerName, PtrSave+5, n+1 ) ;
			return TRUE ;
		}
	}

	return FALSE ;
#else
	Load( GamePathname, PtrSave ) ;

	LbaReadByte( wbyte ) ;	// num version
	LbaReadLong( newcube ) ;

	ptr = (U8 *)PlayerName ;
	do
	{
		LbaReadByte( wbyte ) ;
		*ptr++ = wbyte ;

	} while( wbyte != 0 ) ;
#endif
}
#endif

#define	NB_GAME_CHOICE	5

/*──────────────────────────────────────────────────────────────────────────*/
U8	*LoadGameScreen( void)
{
#ifdef	FIXES
	U8	*buffer ;
#else
	U8	wbyte ;
	U8	*ptr ;
#endif

#ifdef	EDITLBA2
	PtrSave = BufTempo ;
#else
	PtrSave = BufSpeak+50000L ;
#endif
#ifdef	FIXES
	buffer = PtrSave ;

	// FIXED: the save loaded where it fits SAVE_ROOM_BUFSPEAK.
	if( FileSize( GamePathname )>SAVE_ROOM_BUFSPEAK
	OR !Load( GamePathname, PtrSave ) )	return( NULL ) ;
#else
	if( !Load( GamePathname, PtrSave ) )	return( NULL ) ;
#endif

	LbaReadByte( NumVersion ) ;	// num version
	LbaReadLong( NewCube ) ;

	// FIXED: the name read where a 0 ends it.
#ifdef	FIXES
	if( !LbaReadName() )	return( NULL ) ;

	// FIXED: an uncompressed save read where the file holds it up to Checksum.
	if( !(NumVersion&SAVE_COMPRESS) AND !SaveWhole( buffer, SAVE_ROOM_BUFSPEAK ) )	return( NULL ) ;
#else
	ptr = (U8 *)PlayerName ;
	do
	{
		LbaReadByte( wbyte ) ;
		*ptr++ = wbyte ;

	} while( wbyte != 0 ) ;
#endif

	if( NumVersion&SAVE_COMPRESS )	// Version compactee
	{
		U8	*ptrdecomp ;
		S32	sizefile ;
		S32	size ;

		LbaReadLong( sizefile ) ;
#ifdef	EDITLBA2
		size = FileSize( GamePathname )-(PtrSave-BufTempo) ;
#else
		size = FileSize( GamePathname )-(PtrSave-(BufSpeak+50000L)) ;
#endif

		// FIXED: the save expanded where it fits SAVE_ROOM_BUFSPEAK.
#ifdef	FIXES
		if( !SaveFits( sizefile, size, PtrSave-buffer, SAVE_ROOM_BUFSPEAK ) )	return( NULL ) ;
		// FIXED: and where its data holds it whole.
		if( !LzFits( PtrSave, size, sizefile ) )	return( NULL ) ;

		ptrdecomp = (U8*)PtrSave + sizefile + RECOVER_AREA ;
		// FIXED: memcpy overlaps where the data runs past sizefile and RECOVER_AREA, as a damaged size makes it: memmove.
		memmove( ptrdecomp, PtrSave, size ) ;
#else
		ptrdecomp = (U8*)PtrSave + sizefile + RECOVER_AREA ;
		memcpy( ptrdecomp, PtrSave, size ) ;
#endif
		ExpandLZ( PtrSave, ptrdecomp, sizefile, 2 ) ;
	}

	return( PtrSave ) ;
}

/*──────────────────────────────────────────────────────────────────────────*/
S32	LoadGame( void )
{
#ifndef	FIXES
	U8	*ptr ;
	U8	wbyte ;
#endif
#ifndef	EDITLBA2
	S32	flaginit = FALSE ;
	S32	savetimerrefhr ;

	HQ_StopSample() ;
#endif

	LoadGameV4( GamePathname ) ;
#ifdef	FIXES
	if( !PtrSave )	return FALSE ;
#endif

	LbaReadByte( NumVersion ) ;	// num version
	LbaReadLong( NewCube ) ;

	// FIXED: the cube one of MAX_CUBE, as LoadGameNumCube holds it.
#ifdef	FIXES
	if( NewCube<0 OR NewCube>=MAX_CUBE )	return FALSE ;

	// FIXED: the name read where a 0 ends it.
	if( !LbaReadName() )	return FALSE ;

#ifdef	EDITLBA2
	// FIXED: an uncompressed save read where the file holds it up to Checksum.
	if( !(NumVersion&SAVE_COMPRESS) AND !SaveWhole( (U8*)Screen, SAVE_ROOM_SCREEN ) )	return FALSE ;
#else
	// FIXED: an uncompressed save read where the file holds it whole.
	if( !(NumVersion&SAVE_COMPRESS) AND !SaveHolds( (U8*)Screen, SAVE_ROOM_SCREEN ) )	return FALSE ;
#endif
#else
	ptr = (U8 *)PlayerName ;
	do
	{
		LbaReadByte( wbyte ) ;
		*ptr++ = wbyte ;

	} while( wbyte != 0 ) ;
#endif

	if( NumVersion&SAVE_COMPRESS )	// Version compactee
	{
		U8	*ptrdecomp ;
		S32	sizefile ;
		S32	size ;

		LbaReadLong( sizefile ) ;
		size = FileSize( GamePathname )-(PtrSave-(U8*)Screen) ;

		// FIXED: the save expanded where it fits SAVE_ROOM_SCREEN.
#ifdef	FIXES
		if( !SaveFits( sizefile, size, PtrSave-(U8*)Screen, SAVE_ROOM_SCREEN ) )	return FALSE ;
		// FIXED: and where its data holds it whole.
		if( !LzFits( PtrSave, size, sizefile ) )	return FALSE ;

		ptrdecomp = (U8*)PtrSave + sizefile + RECOVER_AREA ;
		// FIXED: memcpy overlaps where the data runs past sizefile and RECOVER_AREA, as a damaged size makes it: memmove.
		memmove( ptrdecomp, PtrSave, size ) ;
		ExpandLZ( PtrSave, ptrdecomp, sizefile, 2 ) ;

#ifndef	EDITLBA2
		/*
		 * FIXED: LBA2.DOS and LBA2.EXE read a damaged save's expanded
		 * data as it comes, and a count it holds wrong fills the game's
		 * lists past their ends. SaveWalk walks the data first, each
		 * count within its list and the context within sizefile, and
		 * the load fails otherwise, as where the load fails.
		 */
		if( !SaveWalk( PtrSave, PtrSave+sizefile ) )	return FALSE ;
#endif
#else
		ptrdecomp = (U8*)PtrSave + sizefile + RECOVER_AREA ;
		memcpy( ptrdecomp, PtrSave, size ) ;
		ExpandLZ( PtrSave, ptrdecomp, sizefile, 2 ) ;
#endif

#ifdef	EDITLBA2
		SizeFile = sizefile + (PtrSave-(U8*)Screen-sizeof(sizefile)) ;
		CompressedSizeFile = size + (PtrSave-(U8*)Screen) ;
#endif
	}
#ifdef	EDITLBA2
	else
	{
		SizeFile = FileSize( GamePathname ) ;
		CompressedSizeFile = 0 ;
	}
#endif

	PtrSave += 160*120 ;

#ifdef	EDITLBA2
	LoadContexte( &KeepTimerRefHR ) ;
#else
	flaginit = LoadContexte( &savetimerrefhr ) ;
#endif

	// recupere position valide si nécessaire
	LbaReadLong( ValidePos ) ;
	LbaReadLong( LastValidePos ) ;

	if( !ValidePos )
	{
		LbaReadLong( ValideCube ) ;
		LbaReadLong( SizeOfBufferValidePos ) ;
		LbaRead( BufferValidePos, SizeOfBufferValidePos ) ;
		// FIXED: a save's valid position, which RestartValidePos walks.
#ifdef	FIXES
		ValidePosLoaded = TRUE ;
#endif
	}

#ifndef	EDITLBA2
	RestartMusic = TRUE ;
	ChoicePalette() ;

	CameraCenter( 0 ) ;
	SetTimerHR( savetimerrefhr ) ;
	SaveTimer() ;

	return flaginit ;
#else
	return	FALSE ;
#endif
}

/*──────────────────────────────────────────────────────────────────────────*/
S32	LoadGameOldVersion( void )
{
	T_INV_OBJ	*ptri ;
	T_ARROW		*ptra ;
	S32		n ;
#ifndef	FIXES
	U8		*ptr ;
#endif
	S32		savetimerrefhr ;
	S32		wlong ;
	U8		wbyte ;

	LoadGameV4( GamePathname ) ;
#ifdef	FIXES
	if( !PtrSave )	return FALSE ;
#endif

	LbaReadByte( NumVersion ) ;	// num version
	LbaReadLong( NewCube ) ;

	// FIXED: the name read where a 0 ends it.
#ifdef	FIXES
	if( !LbaReadName() )	return FALSE ;
#else
	ptr = (U8 *)PlayerName ;
	do
	{
		LbaReadByte( wbyte ) ;
		*ptr++ = wbyte ;

	} while( wbyte != 0 ) ;
#endif

	if( NumVersion&SAVE_COMPRESS )	// Version compactee
	{
		U8	*ptrdecomp ;
		S32	sizefile ;
		S32	size ;

		LbaReadLong( sizefile ) ;
		size = FileSize( GamePathname )-(PtrSave-(U8*)Screen) ;

		// FIXED: the save expanded where it fits SAVE_ROOM_SCREEN.
#ifdef	FIXES
		if( !SaveFits( sizefile, size, PtrSave-(U8*)Screen, SAVE_ROOM_SCREEN ) )	return FALSE ;
		// FIXED: and where its data holds it whole.
		if( !LzFits( PtrSave, size, sizefile ) )	return FALSE ;

		ptrdecomp = (U8*)PtrSave + sizefile /*- size*/ + RECOVER_AREA ;
		// FIXED: memcpy overlaps where the data runs past sizefile and RECOVER_AREA, as a damaged size makes it: memmove.
		memmove( ptrdecomp, PtrSave, size ) ;
#else
		ptrdecomp = (U8*)PtrSave + sizefile /*- size*/ + RECOVER_AREA ;
		memcpy( ptrdecomp, PtrSave, size ) ;
#endif
		ExpandLZ( PtrSave, ptrdecomp, sizefile, 2 ) ;

#ifdef	EDITLBA2
		SizeFile = sizefile + (PtrSave-(U8*)Screen-sizeof(sizefile)) ;
		CompressedSizeFile = size + (PtrSave-(U8*)Screen) ;
#endif
	}
#ifdef	EDITLBA2
	else
	{
		SizeFile = FileSize( GamePathname ) ;
		CompressedSizeFile = 0 ;
	}
#endif

	PtrSave += 160*120 ;

	// list Var game and cube
#ifdef	EDITLBA2
	LbaRead( SaveListVarGame, MAX_VARS_GAME*sizeof(SaveListVarGame[0]) ) ;
	LbaRead( SaveListVarCube, MAX_VARS_CUBE*sizeof(SaveListVarCube[0]) ) ;
#else
	LbaRead( ListVarGame, MAX_VARS_GAME*sizeof(ListVarGame[0]) ) ;
	LbaRead( ListVarCube, MAX_VARS_CUBE*sizeof(ListVarCube[0]) ) ;
#endif

	LbaReadByte( Comportement ) ;

#ifndef	EDITLBA2
	SaveComportement = Comportement ;
#endif

	LbaReadLong( wlong ) ;

	NbGoldPieces = wlong&0xFFFF ;
	NbZlitosPieces = (wlong>>16)&0xFFFF ;

	LbaReadByte( MagicLevel ) ;
	LbaReadByte( MagicPoint ) ;
	LbaReadByte( NbLittleKeys ) ;
	LbaReadWord(  NbCloverBox ) ;

	LbaReadLong( SceneStartX ) ;
	LbaReadLong( SceneStartY ) ;
	LbaReadLong( SceneStartZ ) ;

	LbaReadLong( StartXCube ) ;
	LbaReadLong( StartYCube ) ;
	LbaReadLong( StartZCube ) ;

	LbaReadByte( Weapon ) ;

	LbaReadLong( savetimerrefhr ) ;

	LbaReadByte( NumObjFollow ) ;

	LbaReadByte( SaveComportementHero ) ;
	LbaReadByte( SaveBodyHero ) ;

	ptra = TabArrow ;

	for( n=0; n<(MAX_OBJECTIF+MAX_CUBE); n++, ptra++ )
	{
		LbaReadByte( wbyte ) ;
		wbyte &= 3 ;// seuls les 2 bits de poids faible sont
			    // susceptibles de bouger
		ptra->FlagHolo |= wbyte ;
	}

	// used inventory
	ptri = TabInv ;

	for( n=0; n<MAX_INVENTORY; n++, ptri++ )
	{
		LbaReadLong( ptri->PtMagie ) ;
		LbaReadLong( ptri->FlagInv ) ;
		LbaReadWord( ptri->IdObj3D ) ;
	}

	// Init position StartPos
#ifndef	EDITLBA2
//	SceneStartX = CubeStartX ;
//	SceneStartY = CubeStartY ;
//	SceneStartZ = CubeStartZ ;
	ListObjet[NUM_PERSO].Obj.X = SceneStartX ;
	ListObjet[NUM_PERSO].Obj.Y = SceneStartY ;
	ListObjet[NUM_PERSO].Obj.Z = SceneStartZ ;

	StartXCube = ListObjet[NumObjFollow].Obj.X/SIZE_BRICK_XZ ;
	StartYCube = (ListObjet[NumObjFollow].Obj.Y+SIZE_BRICK_Y)/SIZE_BRICK_Y ;
	StartZCube = ListObjet[NumObjFollow].Obj.Z/SIZE_BRICK_XZ ;

	if( FlagChgCube == 2
	OR  FlagChgCube == 0 )
	{
		CameraCenter( 1 ) ;
	}
	else
	{
		CameraCenter( 0 ) ;
	}
#else
	SceneStartX = -1 ;
#endif

	return TRUE ;
}

/*──────────────────────────────────────────────────────────────────────────*/
// Sauvegarde de l'etat du jeu dans PtrSave
void	SaveContexte( S32 savetimerrefhr )
{
	T_OBJET		*ptrobj ;
	S_PART_FLOW	*ptrf ;
	T_INV_OBJ	*ptri ;
	T_DART		*ptrd ;
	T_ZONE		*ptrz ;
	T_ARROW		*ptra ;
	S32	n ;
#ifndef	EDITLBA2
	U8	wbyte ;
	U8	wbyte2 ;
	U8	*saveptr ;
	U8	*saveptr2 ;
	T_PATCH		*ptrpatch ;
	T_EXTRA		*ptre ;
	T_INCRUST_DISP	*ptrdisp ;
	S_ONE_DOT	*ptrpt ;
	S32	i ;
#endif

	// list vars game et cube
#ifdef	EDITLBA2
	LbaWrite( SaveListVarGame, MAX_VARS_GAME*sizeof(SaveListVarGame[0]) ) ;
	LbaWrite( SaveListVarCube, MAX_VARS_CUBE*sizeof(SaveListVarCube[0]) ) ;
#else
	LbaWrite( ListVarGame, MAX_VARS_GAME*sizeof(ListVarGame[0]) ) ;
	LbaWrite( ListVarCube, MAX_VARS_CUBE*sizeof(ListVarCube[0]) ) ;
#endif

	// Globales
	LbaWriteByte( Comportement ) ;

	LbaWriteLong( ((NbZlitosPieces<<16)+(NbGoldPieces&0xFFFF)) ) ;
	LbaWriteByte( MagicLevel ) ;
	LbaWriteByte( MagicPoint ) ;
	LbaWriteByte( NbLittleKeys ) ;
	LbaWriteWord( NbCloverBox ) ;

	LbaWriteLong( SceneStartX ) ;
	LbaWriteLong( SceneStartY ) ;
	LbaWriteLong( SceneStartZ ) ;

	LbaWriteLong( StartXCube ) ;
	LbaWriteLong( StartYCube ) ;
	LbaWriteLong( StartZCube ) ;

	LbaWriteByte( Weapon ) ;

	LbaWriteLong( savetimerrefhr ) ;
	LbaWriteByte( NumObjFollow ) ;

	LbaWriteByte( SaveComportementHero ) ;
	LbaWriteByte( SaveBodyHero ) ;

	ptra = TabArrow ;

	for( n=0; n<(MAX_OBJECTIF+MAX_CUBE); n++, ptra++ )
	{
		LbaWriteByte( ptra->FlagHolo ) ;
	}

	// used inventory
	ptri = TabInv ;

	for( n=0; n<MAX_INVENTORY; n++, ptri++ )
	{
		LbaWriteLong( ptri->PtMagie ) ;
		LbaWriteLong( ptri->FlagInv ) ;
		LbaWriteWord( ptri->IdObj3D ) ;
	}

	LbaWriteLong( Checksum )	;

	// Debut d'incompatibilité des sauvegardes

	LbaWriteLong( LastMyFire ) ;
	LbaWriteLong( LastMyJoy ) ;
	LbaWriteLong( LastInput ) ;
	LbaWriteLong( LastJoyFlag ) ;
	LbaWriteByte( Bulle ) ;
	LbaWriteByte( ActionNormal ) ;
	LbaWriteLong( InventoryAction ) ;
	LbaWriteLong( MagicBall ) ;
	LbaWriteByte( MagicBallType ) ;
	LbaWriteByte( MagicBallCount ) ;
	LbaWriteLong( MagicBallFlags ) ;
	LbaWriteByte( FlagClimbing ) ;
	LbaWriteLong( StartYFalling ) ;
	LbaWriteByte( CameraZone ) ;
	LbaWriteLong( InvSelect ) ;
	LbaWriteLong( ExtraConque ) ;
	LbaWriteByte( PingouinActif ) ;

	LbaWriteLong( (S32)PtrZoneClimb ) ;

	// Flechettes
	ptrd = ListDart ;

	for( n=0; n<MAX_DARTS; n++, ptrd++ )
	{
		LbaWriteLong( ptrd->PosX ) ;
		LbaWriteLong( ptrd->PosY ) ;
		LbaWriteLong( ptrd->PosZ ) ;
		LbaWriteLong( ptrd->Alpha ) ;
		LbaWriteLong( ptrd->Beta ) ;
		LbaWriteLong( ptrd->NumCube ) ;
		LbaWriteLong( ptrd->Flags ) ;
	}
//		LbaWrite( ptrd, sizeof( T_DART ) ) ;

	// Objets
	LbaWriteLong( NbObjets ) ; // nb d'objets pour EditLba2

	ptrobj = ListObjet ;

	for( n=0; n<NbObjets; n++, ptrobj++ )
	{
		LbaWriteByte( ptrobj->GenBody ) ;
		LbaWriteByte( ptrobj->Col ) ;
		LbaWriteWord( ptrobj->GenAnim ) ;
		LbaWriteWord( ptrobj->NextGenAnim ) ;
		LbaWriteLong( ptrobj->OldPosX ) ;
		LbaWriteLong( ptrobj->OldPosY ) ;
		LbaWriteLong( ptrobj->OldPosZ ) ;
		LbaWriteLong( ptrobj->Info ) ;
		LbaWriteLong( ptrobj->Info1 ) ;
		LbaWriteLong( ptrobj->Info2 ) ;
		LbaWriteLong( ptrobj->Info3 ) ;

		LbaWrite( &(ptrobj->Coord), sizeof(ptrobj->Coord) ) ;

		LbaWriteWord( ptrobj->SizeSHit ) ;
		LbaWriteByte( ptrobj->HitBy ) ;
		LbaWriteByte( ptrobj->HitForce ) ;
		LbaWriteWord( ptrobj->LifePoint ) ;
		LbaWriteWord( ptrobj->OptionFlags ) ;

//	U8	*PtrAnimAction ;

		LbaWriteWord( ptrobj->Sprite ) ;
		LbaWriteWord( ptrobj->OffsetLabelTrack ) ;

//	T_OBJ_3D Obj	;
//	U8	*PtrFile3D ;

		LbaWriteLong( ptrobj->IndexFile3D ) ;

//	S16	NbBonus ;
		LbaWriteByte( ptrobj->Armure ) ;
//	U8	CoulObj ;

		LbaWriteWord( ptrobj->XMin ) ;
		LbaWriteWord( ptrobj->XMax ) ;
		LbaWriteWord( ptrobj->YMin ) ;
		LbaWriteWord( ptrobj->YMax ) ;
		LbaWriteWord( ptrobj->ZMin ) ;
		LbaWriteWord( ptrobj->ZMax ) ;

		LbaWriteLong( ptrobj->OldBeta ) ;
		LbaWrite( &(ptrobj->BoundAngle),sizeof(ptrobj->BoundAngle) ) ;
//	U8	*PtrTrack ;
		LbaWriteWord( ptrobj->OffsetTrack ) ;
		LbaWriteWord( ptrobj->SRot ) ;
		LbaWriteWord( ptrobj->OffsetLife ) ;
		LbaWriteWord( ptrobj->AnimDial ) ;
		LbaWriteWord( ptrobj->CarryBy ) ;
		LbaWriteByte( ptrobj->Move ) ;
		LbaWriteByte( ptrobj->ObjCol ) ;
		LbaWriteWord( ptrobj->ZoneSce ) ;
		LbaWriteWord( ptrobj->LabelTrack ) ;
		LbaWriteWord( ptrobj->MemoLabelTrack ) ;
		LbaWriteWord( ptrobj->MemoComportement ) ;
		LbaWriteLong( ptrobj->Flags ) ;
		LbaWriteLong( ptrobj->WorkFlags ) ;
		LbaWriteWord( ptrobj->DoorWidth ) ;
		LbaWriteByte( ptrobj->FlagAnim ) ;
		LbaWriteByte( ptrobj->CodeJeu ) ;
		LbaWrite( &(ptrobj->ExeSwitch),sizeof(ptrobj->ExeSwitch) ) ;

//	S16	MessageChapter[MAX_CHAPTER] ;

		LbaWriteLong( ptrobj->SampleAlways ) ;
		LbaWriteByte( ptrobj->SampleVolume ) ;

//	T_ZONE	*PtrZoneRail ;

		// on ne veut pas sauver le champ CurrentFrame
		LbaWriteObj3D( &(ptrobj->Obj) ) ;
	}

	//------------- PATCHES -------------
	LbaWriteLong( NbPatches ) ;

#ifdef	EDITLBA2
	LbaWriteLong( SizePatches ) ;
	LbaWrite( BufferPatches, SizePatches ) ;
#else
	saveptr = PtrSave ;
	PtrSave += 4 ;

	ptrpatch = ListPatches ;

	for( n=0; n<NbPatches; n++, ptrpatch++ )
	{
		switch( ptrpatch->Size )
		{
			case 1:
				LbaWriteByte( *(PtrScene+ptrpatch->Offset) ) ;
				break ;

			case 2:
				LbaWriteWord( PeekS16(PtrScene+ptrpatch->Offset) ) ;
				break ;

			case 4:
				LbaWriteLong( PeekS32(PtrScene+ptrpatch->Offset) ) ;
				break ;

			default:
				LbaWrite( PtrScene+ptrpatch->Offset, ptrpatch->Size ) ;
		}
	}

	PokeU32(saveptr, (U32)(PtrSave-saveptr-4)) ;
#endif
	//-----------------------------------

	// Extras
#ifdef	EDITLBA2
	LbaWriteByte( NbExtras ) ;
	LbaWrite( ListExtra, sizeof(T_EXTRA)*NbExtras ) ;
#else
	saveptr = PtrSave++ ;
	wbyte = 0 ;
	ptre = ListExtra ;

	for( n=0; n<MAX_EXTRAS; n++, ptre++ )
	{
		if( ptre->Sprite!=-1 )
		{
			LbaWriteExtra( ptre ) ;
			wbyte++ ;
		}
	}

	*saveptr = wbyte ;
#endif

	// Zones
	LbaWriteLong( NbZones ) ;	// pour EditLba2

	ptrz = ListZone ;

	for( n=0; n<NbZones; n++, ptrz++ )
	{
		LbaWriteLong( ptrz->Info1 ) ;
		LbaWriteLong( ptrz->Info2 ) ;
		LbaWriteLong( ptrz->Info3 ) ;
		LbaWriteLong( ptrz->Info7 ) ;
	}

	// Incrust
#ifdef	EDITLBA2
	LbaWriteByte( NbIncrust ) ;
	LbaWrite( ListIncrustDisp, sizeof(T_INCRUST_DISP)*NbIncrust ) ;
#else
	saveptr = PtrSave++ ;
	wbyte = 0 ;
	ptrdisp = ListIncrustDisp ;

	for( n=0; n<MAX_INCRUST_DISP; n++, ptrdisp++ )
	{
		if( ptrdisp->Num!=-1 )
		{
#ifdef	__WATCOMC__
			LbaWrite( ptrdisp, sizeof(T_INCRUST_DISP) ) ;
#else
			/*
			 * FEATURE: the place of an incrust that follows the
			 * scene, a number or a text over an actor, counted as
			 * on 640x480, the wide screen's window moved out of it,
			 * so that a save loads at any width. The port's own.
			 */
			T_INCRUST_DISP	disp ;

			disp = *ptrdisp ;
			if( (disp.Type&0xFF)==INCRUST_NUM OR (disp.Type&0xFF)==INCRUST_TEXT )
			{
				disp.X = (S16)(disp.X-FENETRE_X) ;
			}
			LbaWrite( &disp, sizeof(T_INCRUST_DISP) ) ;
#endif
			wbyte++ ;
		}
	}

	*saveptr = wbyte ;
#endif

	// Flows
	ptrf = ListPartFlow ;

#ifndef	EDITLBA2
	saveptr = PtrSave++ ;
	wbyte = 0 ;

	for( n=0; n<MAX_FLOWS; n++, ptrf++ )
	{
		if( ptrf->NbDot>0 )
		{
			LbaWriteFlow( ptrf ) ;

			ptrpt  = ptrf->PtrListDot ;
			wbyte2 = 0 ;
			saveptr2 = PtrSave++ ;

			for( i=0; i<ptrf->NbDot; i++, ptrpt++ )
			{
				if( ptrpt->Mode )
				{
					LbaWrite( ptrpt, sizeof(S_ONE_DOT) );
					wbyte2++ ;
				}
			}

			*saveptr2 = wbyte2 ;
			wbyte++ ;
		}
	}

	*saveptr = wbyte ;
#else
	LbaWriteByte( NbFlows ) ;

	for( n=0; n<NbFlows; n++, ptrf++ )
	{
		LbaWrite( ptrf, sizeof(S_PART_FLOW) ) ;

		LbaWriteByte( NbDots[n] ) ;
		LbaWrite( ListPtrListDot[n], sizeof(S_ONE_DOT)*NbDots[n] );
	}
#endif

	// Infos camera
	LbaWriteLong( VueDistance ) ;
	LbaWriteLong( AlphaCam ) ;
	LbaWriteLong( BetaCam ) ;
	LbaWriteLong( GammaCam ) ;
	LbaWriteLong( AddBetaCam ) ;

	LbaWriteLong( VueOffsetX ) ;
	LbaWriteLong( VueOffsetY ) ;
	LbaWriteLong( VueOffsetZ ) ;

	LbaWriteByte( CinemaMode ) ;
	LbaWriteLong( TimerCinema ) ;
	LbaWriteLong( LastYCinema ) ;
	LbaWriteLong( DebCycleCinema ) ;	// en pixels Y
	LbaWriteLong( DureeCycleCinema ) ;	// en TimerRefHR

#ifdef	EDITLBA2
	LbaWriteLong( EditClipWindowYMin ) ;
	LbaWriteLong( EditClipWindowYMax ) ;
#else
	RestoreClipWindow() ;
	LbaWriteLong( ClipWindowYMin ) ;
	LbaWriteLong( ClipWindowYMax ) ;
#endif

	LbaWriteByte( AnimateTexture ) ;

	LbaWriteLong( ParmSampleDecalage ) ;
	LbaWriteLong( ParmSampleFrequence ) ;
	LbaWriteLong( ParmSampleVolume ) ;

	LbaWriteByte( NumBuggy ) ;

	LbaWrite( ListBuggy, sizeof(S_BUGGY)*MAX_BUGGYS ) ;

	// a integrer dans la prochaine version de sauvegarde
	LbaWrite( ListArdoise, MAX_ARDOISE*sizeof(S8) ) ;

	LbaWriteByte( CurrentArdoise ) ;
	LbaWriteByte( NbArdoise ) ;

	LbaWriteLong( VueCamera ) ;
}

/*──────────────────────────────────────────────────────────────────────────*/
// Chargement d'une partie se trouvant dans PtrSave
S32	LoadContexte( S32 *savetimerrefhr )
{
	T_OBJET		*ptrobj ;
	S_PART_FLOW	*ptrf ;
	T_INV_OBJ	*ptri ;
	T_DART		*ptrd ;
	T_ZONE		*ptrz ;
	T_ARROW		*ptra ;
	S32		n ;
	S32		wlong ;
#ifndef	EDITLBA2
	S32		wlong2 ;
	T_EXTRA		*ptrextra ;
	T_PATCH		*ptrpatch ;
	S_ONE_DOT	*ptrdot ;
	S32	flaginit = FALSE ;
	U8	wbyte2 ;
#endif
	U8		wbyte ;

	// list Var game and cube
#ifdef	EDITLBA2
	LbaRead( SaveListVarGame, MAX_VARS_GAME*sizeof(SaveListVarGame[0]) ) ;
	LbaRead( SaveListVarCube, MAX_VARS_CUBE*sizeof(SaveListVarCube[0]) ) ;
#else
	LbaRead( ListVarGame, MAX_VARS_GAME*sizeof(ListVarGame[0]) ) ;
	LbaRead( ListVarCube, MAX_VARS_CUBE*sizeof(ListVarCube[0]) ) ;
#endif

	// Globales
	LbaReadByte( Comportement ) ;

#ifndef	EDITLBA2
	SaveComportement = Comportement ;
#endif

	LbaReadLong( wlong ) ;

	NbGoldPieces = wlong&0xFFFF ;
	NbZlitosPieces = (wlong>>16)&0xFFFF ;

	LbaReadByte( MagicLevel ) ;
	LbaReadByte( MagicPoint ) ;
	LbaReadByte( NbLittleKeys ) ;
	LbaReadWord(  NbCloverBox ) ;

	LbaReadLong( SceneStartX ) ;
	LbaReadLong( SceneStartY ) ;
	LbaReadLong( SceneStartZ ) ;

	LbaReadLong( StartXCube ) ;
	LbaReadLong( StartYCube ) ;
	LbaReadLong( StartZCube ) ;

	LbaReadByte( Weapon ) ;

	LbaReadLong( *savetimerrefhr ) ;

	LbaReadByte( NumObjFollow ) ;

	LbaReadByte( SaveComportementHero ) ;
	LbaReadByte( SaveBodyHero ) ;

	ptra = TabArrow ;

	for( n=0; n<(MAX_OBJECTIF+MAX_CUBE); n++, ptra++ )
	{
		LbaReadByte( wbyte ) ;
		wbyte &= 3 ;// seuls les 2 bits de poids faible sont
			    // susceptibles de bouger
		ptra->FlagHolo |= wbyte ;
	}

	// used inventory
	ptri = TabInv ;

	for( n=0; n<MAX_INVENTORY; n++, ptri++ )
	{
		LbaReadLong( ptri->PtMagie ) ;
		LbaReadLong( ptri->FlagInv ) ;
		LbaReadWord( ptri->IdObj3D ) ;
	}

#ifdef	EDITLBA2
	LbaReadLong( Checksum )	;
#else
	LbaReadLong( wlong )	;

	if( wlong!=Checksum )
	{
#if defined(DEBUG_TOOLS) || defined(TEST_TOOLS)
		Message( "Warning: La sauvegarde ne correspond pas au sc\202nario !", TRUE ) ;
#endif
		SceneStartX=-1 ;
	}
#endif

#ifndef	EDITLBA2
	if( SceneStartX==-1 )
	{
		SceneStartX = CubeStartX ;
		SceneStartY = CubeStartY ;
		SceneStartZ = CubeStartZ ;
		ListObjet[NUM_PERSO].Obj.X = SceneStartX ;
		ListObjet[NUM_PERSO].Obj.Y = SceneStartY ;
		ListObjet[NUM_PERSO].Obj.Z = SceneStartZ ;

		StartXCube = ListObjet[NumObjFollow].Obj.X/SIZE_BRICK_XZ ;
		StartYCube = (ListObjet[NumObjFollow].Obj.Y+SIZE_BRICK_Y)/SIZE_BRICK_Y ;
		StartZCube = ListObjet[NumObjFollow].Obj.Z/SIZE_BRICK_XZ ;

		if( FlagChgCube == 2
		OR  FlagChgCube == 0 )
		{
			CameraCenter( 1 ) ;
		}
		else
		{
			CameraCenter( 0 ) ;
		}

		// Magouille : Pour récupérer le body du heros lors d'un
		// START_POS dans EDITLBA2, il est sauvé dans le dernier
		// VAR_CUBE par EDITLBA2

		ListObjet[NUM_PERSO].GenBody = ListVarCube[MAX_VARS_CUBE-1] ;

		flaginit = TRUE ;
	}
	else
#endif
	{
	// Debut incompatibilité des sauvegardes


#if defined(DEBUG_TOOLS)||defined(TEST_TOOLS)||defined(EDITLBA2)
	if( NumVersion<34 )// Compatibilité sauvegardes
	{
		LbaReadLong( LastStepFalling ) ;
		LbaReadLong( LastStepShifting ) ;
	}
#endif

	LbaReadLong( LastMyFire ) ;
	LbaReadLong( LastMyJoy ) ;
	LbaReadLong( LastInput ) ;
	LbaReadLong( LastJoyFlag ) ;
	LbaReadByte( Bulle ) ;
	LbaReadByte( ActionNormal ) ;
	LbaReadLong( InventoryAction ) ;
	LbaReadLong( MagicBall ) ;
	LbaReadByte( MagicBallType ) ;
	LbaReadByte( MagicBallCount ) ;
	LbaReadLong( MagicBallFlags ) ;
	LbaReadByte( FlagClimbing ) ;
	LbaReadLong( StartYFalling ) ;

#if defined(DEBUG_TOOLS)||defined(TEST_TOOLS)||defined(EDITLBA2)
	if( NumVersion<34 )// Compatibilité sauvegardes
	{
		LbaRead( &RealFalling, sizeof( RealFalling ) ) ;
		LbaReadLong( StepFalling ) ;
		LbaRead( &RealShifting, sizeof( RealShifting ) ) ;
		LbaReadLong( StepShifting ) ;
	}
#endif

	LbaReadByte( CameraZone ) ;
	LbaReadLong( InvSelect ) ;
	LbaReadLong( ExtraConque ) ;
	LbaReadByte( PingouinActif ) ;

	PtrZoneClimb = (T_ZONE*)PeekU32(PtrSave) ;
	PtrSave+=4 ;

	// Flechettes
	ptrd = ListDart ;

	for( n=0; n<MAX_DARTS; n++, ptrd++ )
	{
		LbaReadLong( ptrd->PosX ) ;
		LbaReadLong( ptrd->PosY ) ;
		LbaReadLong( ptrd->PosZ ) ;
		LbaReadLong( ptrd->Alpha ) ;
		LbaReadLong( ptrd->Beta ) ;
		LbaReadLong( ptrd->NumCube ) ;
		LbaReadLong( ptrd->Flags ) ;
	}

	// Objets
	LbaReadLong( NbObjets ) ; // nb d'objets pour EditLba2
	ptrobj = ListObjet ;

	for( n=0; n<NbObjets; n++, ptrobj++ )
	{
		LbaReadByte( ptrobj->GenBody ) ;
		LbaReadByte( ptrobj->Col ) ;
		LbaReadWord( ptrobj->GenAnim ) ;
		LbaReadWord( ptrobj->NextGenAnim ) ;
		LbaReadLong( ptrobj->OldPosX ) ;
		LbaReadLong( ptrobj->OldPosY ) ;
		LbaReadLong( ptrobj->OldPosZ ) ;
		LbaReadLong( ptrobj->Info  ) ;
		LbaReadLong( ptrobj->Info1 ) ;
		LbaReadLong( ptrobj->Info2 ) ;
		LbaReadLong( ptrobj->Info3 ) ;

		LbaRead( &(ptrobj->Coord), sizeof(ptrobj->Coord) ) ;

		LbaReadWord( ptrobj->SizeSHit ) ;
		LbaReadByte( ptrobj->HitBy ) ;
		LbaReadByte( ptrobj->HitForce ) ;
		LbaReadWord( ptrobj->LifePoint ) ;
		LbaReadWord( ptrobj->OptionFlags ) ;

//	U8	*PtrAnimAction ;

		LbaReadWord( ptrobj->Sprite ) ;
		LbaReadWord( ptrobj->OffsetLabelTrack ) ;

//	T_OBJ_3D Obj	;
//	U8	*PtrFile3D ;

		LbaReadLong( ptrobj->IndexFile3D ) ;

//	S16	NbBonus ;
		LbaReadByte( ptrobj->Armure ) ;
//	U8	CoulObj ;

		LbaReadWord( ptrobj->XMin ) ;
		LbaReadWord( ptrobj->XMax ) ;
		LbaReadWord( ptrobj->YMin ) ;
		LbaReadWord( ptrobj->YMax ) ;
		LbaReadWord( ptrobj->ZMin ) ;
		LbaReadWord( ptrobj->ZMax ) ;

		LbaReadLong( ptrobj->OldBeta ) ;

#if defined(DEBUG_TOOLS)||defined(TEST_TOOLS)||defined(EDITLBA2)
		if( NumVersion<34 )// Compatibilité sauvegardes
		{
			LbaRead( &TempoRealAngle, sizeof(TempoRealAngle) ) ;
		}
		else
#endif
		LbaRead( &(ptrobj->BoundAngle), sizeof(ptrobj->BoundAngle) ) ;

//	U8	*PtrTrack ;
		LbaReadWord( ptrobj->OffsetTrack ) ;
		LbaReadWord( ptrobj->SRot ) ;
		LbaReadWord( ptrobj->OffsetLife ) ;
		LbaReadWord( ptrobj->AnimDial ) ;
		LbaReadWord( ptrobj->CarryBy ) ;
		LbaReadByte( ptrobj->Move ) ;
		LbaReadByte( ptrobj->ObjCol ) ;
		LbaReadWord( ptrobj->ZoneSce ) ;
		LbaReadWord( ptrobj->LabelTrack ) ;
		LbaReadWord( ptrobj->MemoLabelTrack ) ;
		LbaReadWord( ptrobj->MemoComportement ) ;
		LbaReadLong( ptrobj->Flags ) ;
		LbaReadLong( ptrobj->WorkFlags ) ;
		LbaReadWord( ptrobj->DoorWidth ) ;
		LbaReadByte( ptrobj->FlagAnim ) ;
		LbaReadByte( ptrobj->CodeJeu ) ;
		LbaRead( &(ptrobj->ExeSwitch),sizeof(ptrobj->ExeSwitch) ) ;

//	S16	MessageChapter[MAX_CHAPTER] ;

#if defined(DEBUG_TOOLS)||defined(TEST_TOOLS)||defined(EDITLBA2)
		if( NumVersion>=35 )// Compatibilité sauvegardes
#endif
			LbaReadLong( ptrobj->SampleAlways ) ;

#if defined(DEBUG_TOOLS)||defined(TEST_TOOLS)||defined(EDITLBA2)
		if( NumVersion>=36 )// Compatibilité sauvegardes
#endif
			LbaReadByte( ptrobj->SampleVolume ) ;

//	T_ZONE	*PtrZoneRail ;

		// on ne veut pas sauver le champ CurrentFrame
		LbaReadObj3D( &(ptrobj->Obj) ) ;
	}

	//------------- PATCHES -------------
	LbaReadLong( NbPatches ) ;

#ifdef	EDITLBA2
	LbaReadLong( SizePatches ) ;
	LbaRead( BufferPatches, SizePatches ) ;
#else
	LbaReadLong( wlong ) ;

	ptrpatch = ListPatches ;

	for( n=0; n<NbPatches; n++, ptrpatch++ )
	{
		switch( ptrpatch->Size )
		{
			case 1:
				LbaReadByte( *(PtrScene+ptrpatch->Offset) ) ;
				break ;

			case 2:
				LbaReadWordAt( PtrScene+ptrpatch->Offset ) ;
				break ;

			case 4:
				LbaReadLongAt( PtrScene+ptrpatch->Offset ) ;
				break ;

			default:
				LbaRead( PtrScene+ptrpatch->Offset, ptrpatch->Size ) ;
		}
	}
#endif
	//-----------------------------------

	// Extras

	LbaReadByte( wbyte ) ;

#ifdef	EDITLBA2
	NbExtras = wbyte ;
#endif

	LbaReadExtras( ListExtra, wbyte ) ;

#ifndef	EDITLBA2
	// Magouille pour éviter de changer le format des sauvegardes
	// Pourrait etre changé en version finale en sauvant ProtectActif
	ProtectActif = 0 ;
	ptrextra = ListExtra ;

	for( n=0; n<wbyte; n++, ptrextra++ )
	{
		if( ptrextra->Flags&EXTRA_PROTECT )
		{
			ProtectActif = 1 ;
			break ;// 1 seul suffit pour qu'il soit actif
		}
	}

	/*
	 * FIXED: LBA2.DOS and LBA2.EXE keep a 3D extra's PtrBody as the save
	 * holds it, the pointer to its body of the program that wrote the
	 * save, and GereExtras reads the body there. The body is found again
	 * from Body, as AffSpecial finds it.
	 */
#ifdef	FIXES
	for( n=0; n<wbyte; n++ )
	{
		if( (U16)ListExtra[n].Sprite==32768+3 )	ListExtra[n].PtrBody = (U8*)GivePtrObjFix( ListExtra[n].Body ) ;
	}
#endif
#endif

	// Zones
	LbaReadLong( NbZones ) ;	// pour EditLba2

	ptrz = ListZone ;

	for( n=0; n<NbZones; n++, ptrz++ )
	{
		LbaReadLong( ptrz->Info1 ) ;
		LbaReadLong( ptrz->Info2 ) ;
		LbaReadLong( ptrz->Info3 ) ;
		LbaReadLong( ptrz->Info7 ) ;

#ifndef	EDITLBA2
		switch( ptrz->Type )
		{
			case 3:	// GRM
				if( ptrz->Info2 )
				{
					IncrustGrm( ptrz ) ;
				}
				break ;
		}
#endif
	}

	// Incrust
	LbaReadByte( wbyte ) ;

#ifdef	EDITLBA2
	NbIncrust = wbyte ;
#endif

	LbaRead( ListIncrustDisp, sizeof(T_INCRUST_DISP)*wbyte ) ;

#ifndef	__WATCOMC__
	// FEATURE: the place of an incrust that follows the scene put back at the wide screen's width. The port's own.
	for( n=0; n<wbyte; n++ )
	{
		if( (ListIncrustDisp[n].Type&0xFF)==INCRUST_NUM OR (ListIncrustDisp[n].Type&0xFF)==INCRUST_TEXT )
		{
			ListIncrustDisp[n].X = (S16)(ListIncrustDisp[n].X+FENETRE_X) ;
		}
	}
#endif

#ifndef	EDITLBA2
	for( n=0; n<wbyte; n++, ptrf++ )
	{
		if( (ListIncrustDisp[n].Type&0xFF)==INCRUST_PLUIE )
		{
			FlagRain = TRUE ;
			RestartRainSample = TRUE ;
		}
	}
#endif

	// Flows
	ptrf = ListPartFlow ;

	LbaReadByte( wbyte ) ;

#ifdef	EDITLBA2
	NbFlows = wbyte ;
#endif

	for( n=0; n<wbyte; n++, ptrf++ )
	{
#ifdef	EDITLBA2
		LbaRead( ptrf, sizeof(S_PART_FLOW) ) ;
		LbaReadByte( NbDots[n] ) ;
		LbaRead( ListPtrListDot[n], sizeof(S_ONE_DOT)*NbDots[n] );
#else
		ptrdot = ptrf->PtrListDot ;
		LbaReadFlow( ptrf ) ;
		ptrf->PtrListDot = ptrdot ;
		LbaReadByte( wbyte2 ) ;
		LbaRead( ptrf->PtrListDot, sizeof(S_ONE_DOT)*wbyte2 ) ;
#endif
	}

	// Infos camera
	LbaReadLong( VueDistance ) ;
	LbaReadLong( AlphaCam ) ;
	LbaReadLong( BetaCam ) ;
	LbaReadLong( GammaCam ) ;
	LbaReadLong( AddBetaCam ) ;

	LbaReadLong( VueOffsetX ) ;
	LbaReadLong( VueOffsetY ) ;
	LbaReadLong( VueOffsetZ ) ;

	LbaReadByte( CinemaMode ) ;
	LbaReadLong( TimerCinema ) ;
	LbaReadLong( LastYCinema ) ;
	LbaReadLong( DebCycleCinema ) ;	// en pixels Y
	LbaReadLong( DureeCycleCinema ) ;	// en TimerRefHR

#ifdef	EDITLBA2
	LbaReadLong( EditClipWindowYMin ) ;
	LbaReadLong( EditClipWindowYMax ) ;
#else
	LbaReadLong( wlong ) ;
	LbaReadLong( wlong2 ) ;

	SetClipWindow( ClipWindowXMin, wlong, ClipWindowXMax, wlong2 ) ;
	MemoClipWindow() ;
#endif

	LbaReadByte( AnimateTexture ) ;

	LbaReadLong( ParmSampleDecalage ) ;
	LbaReadLong( ParmSampleFrequence ) ;
	LbaReadLong( ParmSampleVolume ) ;

	LbaReadByte( NumBuggy ) ;
	LbaRead( ListBuggy, sizeof(S_BUGGY)*MAX_BUGGYS ) ;

	LbaRead( ListArdoise, MAX_ARDOISE*sizeof(S8) ) ;

	LbaReadByte( CurrentArdoise ) ;
	LbaReadByte( NbArdoise ) ;
	LbaReadLong( VueCamera ) ;
	}

#ifndef	EDITLBA2
	TimerAniPoly = 0 ;	// reinit animation de l'eau

	InitRain() 	 ;	// Init Pluie
	LastTimer = 0 	 ;

	return flaginit ;
#else
	return FALSE ;
#endif
}
