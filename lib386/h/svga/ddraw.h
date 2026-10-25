//--------------------------------------------------------------------------
#ifdef	_WIN32

//--------------------------------------------------------------------------
#ifndef	LIB_SVGA_DDRAW
#define	LIB_SVGA_DDRAW

//--------------------------------------------------------------------------
// DirectDraw's calls are written with the macros of its C interface: for
// C++ they call the methods, the IID passed by its address as C passes
// it, and for C SetDisplayMode takes the refresh rate DirectX 3's lacks
#ifdef	__cplusplus
#define	IDirectDraw_QueryInterface(p, a, b)		(p)->QueryInterface(*(a), b)
#define	IDirectDraw_Release(p)				(p)->Release()
#define	IDirectDraw2_EnumDisplayModes(p, a, b, c, d)	(p)->EnumDisplayModes(a, b, c, d)
#define	IDirectDraw2_SetCooperativeLevel(p, a, b)	(p)->SetCooperativeLevel(a, b)
#define	IDirectDraw2_Release(p)				(p)->Release()
#define	IDirectDraw2_SetDisplayMode(p, a, b, c, d, e)	(p)->SetDisplayMode(a, b, c, d, e)
#define	IDirectDraw2_CreateSurface(p, a, b, c)		(p)->CreateSurface(a, b, c)
#define	IDirectDraw2_RestoreDisplayMode(p)		(p)->RestoreDisplayMode()
#define	IDirectDraw2_GetCaps(p, a, b)			(p)->GetCaps(a, b)
#define	IDirectDraw2_CreatePalette(p, a, b, c, d)	(p)->CreatePalette(a, b, c, d)
#define	IDirectDraw2_WaitForVerticalBlank(p, a, b)	(p)->WaitForVerticalBlank(a, b)
#define	IDirectDrawSurface_Restore(p)			(p)->Restore()
#define	IDirectDrawSurface_Release(p)			(p)->Release()
#define	IDirectDrawSurface_SetPalette(p, a)		(p)->SetPalette(a)
#define	IDirectDrawSurface_Lock(p, a, b, c, d)		(p)->Lock(a, b, c, d)
#define	IDirectDrawSurface_Unlock(p, a)			(p)->Unlock(a)
#define	IDirectDrawPalette_Release(p)			(p)->Release()
#define	IDirectDrawPalette_SetEntries(p, a, b, c, d)	(p)->SetEntries(a, b, c, d)
#else
#undef	IDirectDraw2_SetDisplayMode
#define	IDirectDraw2_SetDisplayMode(p, a, b, c, d, e)	(p)->lpVtbl->SetDisplayMode(p, a, b, c, d, e)
#endif

//--------------------------------------------------------------------------
#ifdef	__cplusplus
extern	"C"	{
#endif

//--------------------------------------------------------------------------
typedef struct
        {
                WORD            Version         ;
                WORD            NumberOfEntries ;
                PALETTEENTRY    ppe[256]        ;
        }       PALETTE ;

//--------------------------------------------------------------------------
#define			VESA_WINDOWED		1
#define			VESA_LINEAR		2
#define			VESA_LINEAR_OR_WINDOWED	(VESA_LINEAR|VESA_WINDOWED)

//--------------------------------------------------------------------------
extern	LPDIRECTDRAWSURFACE	lpDDS	;

//--------------------------------------------------------------------------
extern	PALETTE			WinPal	;
extern	LPDIRECTDRAWPALETTE	lpDDPal	;

//--------------------------------------------------------------------------
typedef	void	(MODE_CALLBACK)(S32 resx, S32 resy, S32 depth, S32 attrib, S32 pages);

// Attrib = VESA_WINDOWED / VESA_LINEAR / VESA_LINEAR_OR_WINDOWED

//--------------------------------------------------------------------------
extern	void 	RestoreObjects(void)	;

//--------------------------------------------------------------------------
extern	S32	InitVESA(void)		;

//--------------------------------------------------------------------------
extern	void	EndVESA(void)		;

//--------------------------------------------------------------------------
extern	void	ScanVESAModes(MODE_CALLBACK *callback)	;

// Will scan all available modes and call callback with info on each mode

//--------------------------------------------------------------------------
extern	S32	DetectInitVESAMode(U32 ResX, U32 ResY, U32 Depth, U32 Memory);

// Will find the best (lowest) resolution containing the required res
// with same Depth. Memory indicate if linear, windowed, or don't care
// ( VESA_WINDOWED / VESA_LINEAR / VESA_LINEAR_OR_WINDOWED )

//--------------------------------------------------------------------------
extern	VOID_FUNC	LockPrimary	;

//--------------------------------------------------------------------------
extern	VOID_FUNC	UnlockPrimary	;

//--------------------------------------------------------------------------
extern	void 	ClearPrimary(void)		;

//--------------------------------------------------------------------------
extern	void	VblVESA(void)		;

//--------------------------------------------------------------------------
#ifdef	__cplusplus
}
#endif

//--------------------------------------------------------------------------
#endif//LIB_SVGA_DDRAW

//--------------------------------------------------------------------------
#endif//_WIN32

//--------------------------------------------------------------------------
