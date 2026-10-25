//──────────────────────────────────────────────────────────────────────────
#ifndef	LIB_FILEIO
#define	LIB_FILEIO

//──────────────────────────────────────────────────────────────────────────
#ifndef	_BUILDING_LIB

#ifdef	_WIN32

#ifdef	__SW_3R
#pragma library ("NT_FIOR.LIB")
#else//	__SW_3R
#pragma library ("NT_FIOS.LIB")
#endif//__SW_3R

#else//	_WIN32

#ifdef	__SW_3R
#pragma library ("DOS_FIOR.LIB")
#else//	__SW_3R
#pragma library ("DOS_FIOS.LIB")
#endif//__SW_3R

#endif//_WIN32

#endif//_BUILDING_LIB

//──────────────────────────────────────────────────────────────────────────
#include	<fileio/loadpcx.h>
#include	<fileio/savepcx.h>

//──────────────────────────────────────────────────────────────────────────
#endif//LIB_FILEIO

//──────────────────────────────────────────────────────────────────────────
