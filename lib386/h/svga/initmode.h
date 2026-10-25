//--------------------------------------------------------------------------
#ifndef	LIB_SVGA_INITMODE
#define	LIB_SVGA_INITMODE

//--------------------------------------------------------------------------
#ifdef	__cplusplus
extern	"C"	{
#endif

//--------------------------------------------------------------------------
#define	MAX_SCREEN_Y_RES	1024

//--------------------------------------------------------------------------
extern	U32	ModeDesiredX		;
extern	U32	ModeDesiredY		;
extern	U32	ModeDesiredDepth	;
extern	U32	ModeDesiredSize		;
extern	U32	ModePages		;

//--------------------------------------------------------------------------
extern	void 	*PhysHard		;// Hardware location (for info only)

#pragma	aux	PhysHard	"*"

//--------------------------------------------------------------------------
extern	void	*MemoLog		;

#pragma	aux	MemoLog		"*"

//--------------------------------------------------------------------------
extern	void	*MemoScreen		;

#pragma	aux	MemoScreen	"*"

//--------------------------------------------------------------------------
extern	S32	ParamsSvga(void)		;

//--------------------------------------------------------------------------
extern	S32	InitGraphSvga(U32 resx, U32 resy, U32 depth)	;

//--------------------------------------------------------------------------
extern	void	ClearGraphSvga(void)				;

#ifndef	__WATCOMC__
//--------------------------------------------------------------------------
// FEATURE: the screen on the whole display or in a window, with FullScreen. Taken from the Classic 3.2.4.
extern	S32	FullScreen					;

extern	S32	SetFullScreen(S32 flag)				;

extern	void	ToggleFullScreen(void)				;
#endif//__WATCOMC__

//--------------------------------------------------------------------------
#ifdef	__cplusplus
}
#endif

//--------------------------------------------------------------------------
#endif//LIB_SVGA_INITMODE

//--------------------------------------------------------------------------

