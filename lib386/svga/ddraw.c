//──────────────────────────────────────────────────────────────────────────
#define	INITGUID

//──────────────────────────────────────────────────────────────────────────
#include	<system/adeline.h>
#include	<system/logprint.h>
#include	<system/winsys.h>
#include	<svga/logphys.h>
#include	<svga/initmode.h>
#include	<svga/dirtybox.h>
#include	<svga/ddraw.h>

//──────────────────────────────────────────────────────────────────────────
LPDIRECTDRAWSURFACE		lpDDS	= NULL	;

//──────────────────────────────────────────────────────────────────────────
LPDIRECTDRAWPALETTE		lpDDPal	= NULL	;

PALETTE				WinPal = { 0x300, 256 }	; // Palette entries

//──────────────────────────────────────────────────────────────────────────
static	LPDIRECTDRAW2		lpDD2	= NULL	;

//──────────────────────────────────────────────────────────────────────────
static	WINDOW_PROC_PTR		OldDdrawWindowProc;

//──────────────────────────────────────────────────────────────────────────
WINDOW_PROC	DdrawWindowProc	;

//──────────────────────────────────────────────────────────────────────────
static S32	ScreenLocked = 0;

//──────────────────────────────────────────────────────────────────────────
S32	DdrawWindowProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
	switch(message)
	{
	case WM_SETFOCUS:
		if(!AppActive)
		{
			BoxStaticAdd(0, 0, ModeDesiredX-1, ModeDesiredY-1) ;
			BoxCleanClip = TRUE	;
		}
		break		;
	}

	return	OldDdrawWindowProc(hWnd, message, wParam, lParam) ;
}

//──────────────────────────────────────────────────────────────────────────
void RestoreObjects(void)
{
   	HRESULT         ddrval	;

        ddrval = IDirectDrawSurface_Restore(lpDDS);
   	if( ddrval != DD_OK )
   	{
	   	exit(1)		;
   	}

	ClearPrimary()		;
}

//──────────────────────────────────────────────────────────────────────────
static void ReleaseObjects(void)
{
	if(lpDDPal)
	{
		IDirectDrawPalette_Release(lpDDPal)	;
		lpDDPal = NULL		;
	}
	if(lpDDS)
	{
		IDirectDrawSurface_Release(lpDDS)	;
		lpDDS = NULL		;
	}
}

//──────────────────────────────────────────────────────────────────────────
static HRESULT CALLBACK WinModeCallback(LPDDSURFACEDESC pdds, LPVOID lParam)
{
	((MODE_CALLBACK *)lParam)(pdds->dwWidth, pdds->dwHeight, pdds->ddpfPixelFormat.dwRGBBitCount, 2, 0);
	return DDENUMRET_OK	;
}

//──────────────────────────────────────────────────────────────────────────
void	ScanVESAModes(MODE_CALLBACK *modecallback)
{
	IDirectDraw2_EnumDisplayModes(lpDD2, 0, NULL, (LPVOID)modecallback, WinModeCallback);
}

//──────────────────────────────────────────────────────────────────────────
S32	InitVESA(void)
{
	LPDIRECTDRAW	lpDD		;
   	HRESULT         ddrval		;

	// check if already initialized
	if(lpDD2)	return	TRUE	;

   	// Create DDraw object (through interface)
   	ddrval = DirectDrawCreate( NULL, &lpDD, NULL );
   	if( ddrval != DD_OK )
   	{
		return FALSE	;
   	}

	// Get DDraw2 Interface and release DDraw Interface
	ddrval = IDirectDraw_QueryInterface(lpDD, &IID_IDirectDraw2, (LPVOID *)&lpDD2);
	IDirectDraw_Release(lpDD)	;
   	if( ddrval != S_OK )
   	{
		return FALSE	;
   	}

   	// Get exclusive mode
   	ddrval = IDirectDraw2_SetCooperativeLevel(lpDD2, 	GetActiveWindow(),
		   	                          DDSCL_EXCLUSIVE
		   	                        | DDSCL_ALLOWREBOOT
		   	                        | DDSCL_FULLSCREEN
		   	                   );
   	if( ddrval != DD_OK )
   	{
		IDirectDraw2_Release(lpDD2);
		lpDD2 = NULL	;
		return FALSE	;
   	}

	OldDdrawWindowProc = WindowProc	;
	WindowProc = DdrawWindowProc	;

   	return	TRUE	;
}

//──────────────────────────────────────────────────────────────────────────
void	EndVESA(void)
{
	// check if initialized
	if(!lpDD2)	return	;

	// Release objects
	ReleaseObjects()	;

   	// Back to normal mode
	IDirectDraw2_SetCooperativeLevel(lpDD2, 	GetActiveWindow(),
	   	                        DDSCL_NORMAL
		                  );

	// Release DDraw2 object
	IDirectDraw2_Release(lpDD2)	;
	lpDD2 = NULL		;
}

//──────────────────────────────────────────────────────────────────────────
static HRESULT CALLBACK DetectVESAMode(LPDDSURFACEDESC pdds, LPVOID lParam)
{
	lParam = lParam	;

	if(	(ModeDesiredX<=pdds->dwWidth)				&&
		(ModeDesiredY<=pdds->dwHeight)				&&
		(ModeDesiredDepth==pdds->ddpfPixelFormat.dwRGBBitCount)	&&
		(pdds->dwWidth*pdds->dwHeight<(unsigned)ModeResX*(unsigned)ModeResY)	)
	{
		ModeResX	= pdds->dwWidth	;
		ModeResY	= pdds->dwHeight;
		BytesScanLine	= pdds->lPitch	;
	}

	return DDENUMRET_OK	;
}

//──────────────────────────────────────────────────────────────────────────
static void CreateIdentityPalette(void)
{
	PALETTE	tmppal = { 0x300, 256 }	;	// Palette entries
	HDC	dc			;
	HANDLE	hpal			;
	S32	i			;

	memset(tmppal.ppe, 0, sizeof(PALETTEENTRY)*256);

	for(i=0; i<256; i++)
	{
		tmppal.ppe[i].peFlags	= PC_NOCOLLAPSE	;
	}

	hpal	= CreatePalette((LOGPALETTE *)&tmppal)	;

	dc	= GetDC(NULL)				;

	if(hpal)
	{
		hpal = SelectPalette(dc, hpal, FALSE)	;
		RealizePalette(dc)			;
		hpal = SelectPalette(dc, hpal, FALSE)	;
		DeleteObject(hpal)			;
	}

	GetSystemPaletteEntries(dc, 0, 10, &WinPal.ppe[0])	;
	GetSystemPaletteEntries(dc, 246, 10, &WinPal.ppe[246])	;

	ReleaseDC(NULL, dc)	;
}

//──────────────────────────────────────────────────────────────────────────
static void ResetPalette(void)
{
	S32	i ;

	memset(WinPal.ppe, 0, sizeof(PALETTEENTRY)*256);

	for(i=0; i<256; i++)
	{
		WinPal.ppe[i].peFlags	= PC_NOCOLLAPSE	;
	}
}

//──────────────────────────────────────────────────────────────────────────
S32	DetectInitVESAMode(U32 resX, U32 resY, U32 depth, U32 memory)
{
   	DDSURFACEDESC   ddsd			;
   	DDCAPS   	ddcapshal, ddcapshel	;
   	HRESULT         ddrval			;

	if(!lpDD2 && !InitVESA())
	{
		return	FALSE		;
	}

	if(memory == 1)	return	FALSE	;

	ModeResX		= 40000	;
	ModeResY		= 40000	;

	ModeDesiredX		= resX	;
	ModeDesiredY		= resY	;
	ModeDesiredDepth	= depth	;

	// Release all Objects
	ReleaseObjects()		;

	// get best video mode
	ddrval = IDirectDraw2_EnumDisplayModes(lpDD2, 0, NULL, NULL, DetectVESAMode);
   	if( ddrval != DD_OK )
   	{
		return FALSE	;
   	}
	if(ModeResY==40000)
	{
		return FALSE	;
	}

	// set video mode
	ddrval = IDirectDraw2_SetDisplayMode(lpDD2, ModeResX, ModeResY, ModeDesiredDepth, 0, 0);
   	if( ddrval != DD_OK )
   	{
		return FALSE	;
   	}

	// Create surface
	memset(&ddsd, 0, sizeof(ddsd))			;
   	ddsd.dwSize 		= sizeof( ddsd )	;
   	ddsd.dwFlags		= DDSD_CAPS 		;
	ddsd.ddsCaps.dwCaps 	= DDSCAPS_PRIMARYSURFACE;
   	ddrval = IDirectDraw2_CreateSurface(lpDD2, &ddsd, &lpDDS, NULL );
   	if( ddrval != DD_OK )
   	{
error:		ReleaseObjects()		;
		IDirectDraw2_RestoreDisplayMode(lpDD2)	;
		return FALSE			;
   	}

	// clear surface
	ClearPrimary()		;

	// Get surface caps
	memset(&ddcapshal, 0, sizeof(ddcapshal))	;
   	ddcapshal.dwSize 	= sizeof( ddcapshal )	;
	memset(&ddcapshel, 0, sizeof(ddcapshel))	;
   	ddcapshel.dwSize 	= sizeof( ddcapshel )	;
   	IDirectDraw2_GetCaps(lpDD2, &ddcapshal, &ddcapshel)		;


	// set flag for linear/bank-switched
   	ModeMemory = ddcapshal.dwCaps & DDCAPS_BANKSWITCHED ? 1 : 2	;

	// Create Palette if in 256 colors
	if(ModeDesiredDepth == 8)
	{
		ResetPalette()		;	// clear pal
		CreateIdentityPalette()	;	// get system colors

		// create pal
		ddrval = IDirectDraw2_CreatePalette(lpDD2, DDPCAPS_8BIT|DDPCAPS_ALLOW256, WinPal.ppe, &lpDDPal, NULL );
	   	if( ddrval != DD_OK )
	   	{
			goto error	;
	   	}

		// attach to primary
		ddrval = IDirectDrawSurface_SetPalette(lpDDS, lpDDPal );
	   	if( ddrval != DD_OK )
	   	{
			goto error	;
	   	}
	}

	return TRUE	;
}

//──────────────────────────────────────────────────────────────────────────
void LockPrimary(void)
{
	if(!ScreenLocked)
	{
		DDSURFACEDESC	ddsd	;
		HRESULT		ddrval	;

	        ddsd.dwSize = sizeof(ddsd);
        	ddsd.dwFlags = 0	;

	        while( TRUE )
	        {
			ddrval = IDirectDrawSurface_Lock(lpDDS, NULL, &ddsd, DDLOCK_WAIT|DDLOCK_SURFACEMEMORYPTR, NULL);
			if( ddrval == DD_OK )
			{
			    break;
			}
			if( ddrval == DDERR_SURFACELOST )
			{
			    RestoreObjects();
			    continue;
			}
			if( ddrval != DDERR_WASSTILLDRAWING )
			{
			    LogPrintf("DirectDraw Lock FAILED (%d)", ddrval&0xFFFF);
			    exit(1);
			}
	        }

	        Phys = ddsd.lpSurface	;

	        ScreenLocked++		;
	}
}

//──────────────────────────────────────────────────────────────────────────
void UnlockPrimary(void)
{
	if(ScreenLocked&&!--ScreenLocked)
	{
		IDirectDrawSurface_Unlock(lpDDS, NULL)	;
	}
}

//──────────────────────────────────────────────────────────────────────────
void	ClearPrimary(void)
{
	S32	i, w	;
	U8	*ptr	;

   	LockPrimary()	;

	w = ModeResX*ModeDesiredDepth/8	;

   	ptr = (U8*)Phys			;

	for(i=ModeResY; i>0; i--)
	{
	   	memset((void*)ptr, 0, w);
	   	ptr += w		;

	}

   	UnlockPrimary()	;
}

//──────────────────────────────────────────────────────────────────────────
void	VblVESA(void)
{
	while(IDirectDraw2_WaitForVerticalBlank(lpDD2, DDWAITVB_BLOCKBEGIN, NULL) == DDERR_WASSTILLDRAWING)	;
}

//──────────────────────────────────────────────────────────────────────────
