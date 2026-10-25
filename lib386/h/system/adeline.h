//──────────────────────────────────────────────────────────────────────────
#ifndef LIB_SYSTEM_ADELINE
#define LIB_SYSTEM_ADELINE

//──────────────────────────────────────────────────────────────────────────
#ifdef	_WIN32
#include	<windows.h>
#include 	<windowsx.h>
#include	<winbase.h>
#include 	<mmsystem.h>
#ifndef	_NO_DDRAW
#include 	<ddraw.h>
#endif//_NO_DDRAW
#endif//_WIN32

//──────────────────────────────────────────────────────────────────────────
#ifndef	__WATCOMC__
#include	<stdint.h>
#endif//__WATCOMC__

//──────────────────────────────────────────────────────────────────────────
#ifndef TYPEDEFS
#define TYPEDEFS

//──────────────────────────────────────────────────────────────────────────
#ifdef __cplusplus
extern "C" {
#endif

//──────────────────────────────────────────────────────────────────────────
typedef	unsigned	char		U8	;
typedef	signed		char		S8	;
#ifdef	__WATCOMC__
typedef	unsigned	short		U16	;
typedef	signed		short		S16	;
typedef	unsigned	long		U32	;
typedef	signed		long		S32	;
#else//	__WATCOMC__
typedef	uint16_t			U16	;
typedef	int16_t				S16	;
typedef	uint32_t			U32	;
typedef	int32_t				S32	;
#endif//__WATCOMC__

typedef	struct
	{
		U32	Low ;
		U32	High;
	}				U64	;
typedef	struct
	{
		U32	Low ;
		S32	High;
	}				S64	;

typedef	void				(VOID_FUNC)(void);

typedef	U64	*			PTR_U64	;
typedef	S64	*			PTR_S64	;
typedef	U32	*			PTR_U32	;
typedef	S32	*			PTR_S32	;
typedef	U16	*			PTR_U16	;
typedef	S16	*			PTR_S16	;
typedef	U8	*			PTR_U8	;
typedef	S8	*			PTR_S8	;

typedef	VOID_FUNC	*		PTR_VOID_FUNC;

typedef	void	*			PTR_VOID;

//──────────────────────────────────────────────────────────────────────────
#pragma	aux	Flat_Name	"*"

#pragma	aux	(Flat_Name)	U64
#pragma	aux	(Flat_Name)	S64
#pragma	aux	(Flat_Name)	U32
#pragma	aux	(Flat_Name)	S32
#pragma	aux	(Flat_Name)	U16
#pragma	aux	(Flat_Name)	S16
#pragma	aux	(Flat_Name)	U8
#pragma	aux	(Flat_Name)	S8

#pragma aux     (Flat_Name)     VOID_FUNC

#pragma aux     (Flat_Name)     PTR_U64
#pragma aux     (Flat_Name)     PTR_S64
#pragma aux     (Flat_Name)     PTR_U32
#pragma aux     (Flat_Name)     PTR_S32
#pragma aux     (Flat_Name)     PTR_U16
#pragma aux     (Flat_Name)     PTR_S16
#pragma aux     (Flat_Name)     PTR_U8
#pragma aux     (Flat_Name)     PTR_S8

#pragma aux     (Flat_Name)     PTR_VOID

#pragma aux     (Flat_Name)     PTR_VOID_FUNC

//──────────────────────────────────────────────────────────────────────────
// DO NOT USE THOSE TYPES !!!

#ifdef	__WATCOMC__

typedef unsigned char  UBYTE;
typedef unsigned short UWORD;
typedef unsigned long  ULONG;

#ifndef	_WIN32

typedef char  BYTE;
typedef short WORD;

#endif//_WIN32

typedef long  LONG;

#else//	__WATCOMC__

typedef unsigned char  UBYTE;
typedef U16            UWORD;
typedef U32            ULONG;
typedef char           BYTE;
typedef S16            WORD;
typedef S32            LONG;

#endif//__WATCOMC__

//──────────────────────────────────────────────────────────────────────────
// a word or a long of a buffer of bytes at any address, read, written or
// changed as the 386 does it, low byte first: in place for Watcom's
// builds, as the 1997 code did, a byte at a time elsewhere
#ifdef	__WATCOMC__

#define	PeekU16( ptr )		(*(U16 *)(ptr))
#define	PeekS16( ptr )		(*(S16 *)(ptr))
#define	PeekU32( ptr )		(*(U32 *)(ptr))
#define	PeekS32( ptr )		(*(S32 *)(ptr))
#define	PokeU16( ptr, val )	(*(U16 *)(ptr) = (val))
#define	PokeS16( ptr, val )	(*(S16 *)(ptr) = (val))
#define	PokeU32( ptr, val )	(*(U32 *)(ptr) = (val))
#define	PokeS32( ptr, val )	(*(S32 *)(ptr) = (val))
#define	AndS16( ptr, val )	(*(S16 *)(ptr) &= (val))
#define	OrS16( ptr, val )	(*(S16 *)(ptr) |= (val))
#define	PeekPtr( ptr )		(*(void **)(ptr))
#define	PokePtr( ptr, val )	(*(void **)(ptr) = (val))

#else//	__WATCOMC__

static	inline	U16	PeekU16( const void *ptr )
{
	const	U8	*p = ptr ;

	return (U16)(p[0] | p[1]<<8) ;
}

static	inline	S16	PeekS16( const void *ptr )
{
	return (S16)PeekU16( ptr ) ;
}

static	inline	U32	PeekU32( const void *ptr )
{
	const	U8	*p = ptr ;

	return (U32)p[0] | (U32)p[1]<<8 | (U32)p[2]<<16 | (U32)p[3]<<24 ;
}

static	inline	S32	PeekS32( const void *ptr )
{
	return (S32)PeekU32( ptr ) ;
}

static	inline	void	PokeU16( void *ptr, U16 val )
{
	U8	*p = ptr ;

	p[0] = (U8)val ;
	p[1] = (U8)(val>>8) ;
}

static	inline	void	PokeS16( void *ptr, S16 val )
{
	PokeU16( ptr, (U16)val ) ;
}

static	inline	void	PokeU32( void *ptr, U32 val )
{
	U8	*p = ptr ;

	p[0] = (U8)val ;
	p[1] = (U8)(val>>8) ;
	p[2] = (U8)(val>>16) ;
	p[3] = (U8)(val>>24) ;
}

static	inline	void	PokeS32( void *ptr, S32 val )
{
	PokeU32( ptr, (U32)val ) ;
}

static	inline	void	AndS16( void *ptr, U16 val )
{
	PokeU16( ptr, (U16)(PeekU16( ptr ) & val) ) ;
}

static	inline	void	OrS16( void *ptr, U16 val )
{
	PokeU16( ptr, (U16)(PeekU16( ptr ) | val) ) ;
}

// a pointer kept in a long of a buffer: its 32 bits, the port's memory
// lying below 2 GB
static	inline	void	*PeekPtr( const void *ptr )
{
	return (void *)(uintptr_t)PeekU32( ptr ) ;
}

static	inline	void	PokePtr( void *ptr, void *val )
{
	PokeU32( ptr, (U32)(uintptr_t)val ) ;
}

#endif//__WATCOMC__

//──────────────────────────────────────────────────────────────────────────
#define	AND		&&
#define	OR		||

//──────────────────────────────────────────────────────────────────────────
#define	TRUE		1
#define	FALSE		0

//──────────────────────────────────────────────────────────────────────────
#ifdef  _WIN32

//──────────────────────────────────────────────────────────────────────────
typedef	S32 (WINDOW_PROC)(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam);

#pragma	aux	(Flat_Name)	WINDOW_PROC

//──────────────────────────────────────────────────────────────────────────
typedef	WINDOW_PROC * WINDOW_PROC_PTR	;

#pragma	aux	(Flat_Name)	WINDOW_PROC_PTR

//──────────────────────────────────────────────────────────────────────────
#endif//_WIN32

//──────────────────────────────────────────────────────────────────────────
#ifdef	_WIN32

//──────────────────────────────────────────────────────────────────────────
#define	AIL_vmm_lock(a, b)
#define	AIL_vmm_unlock(a, b)

//──────────────────────────────────────────────────────────────────────────
#else//	_WIN32

//──────────────────────────────────────────────────────────────────────────
#ifndef		ManageTime
#define		ManageTime()
#endif//	ManageTime
#define		ManageSystem()	ManageEvents()

//──────────────────────────────────────────────────────────────────────────
#endif//_WIN32

//──────────────────────────────────────────────────────────────────────────
#ifndef _WIN32
#ifndef  DPMI
#define  DPMI	// we use DOS/4GW... mainly for DLLLOAD.C (Miles)
#endif// DPMI
#endif//_WIN32

//──────────────────────────────────────────────────────────────────────────
#endif//TYPEDEFS

//──────────────────────────────────────────────────────────────────────────
#ifdef __cplusplus
}
#endif

//──────────────────────────────────────────────────────────────────────────
#endif//LIB_SYSTEM_ADELINE

//──────────────────────────────────────────────────────────────────────────
