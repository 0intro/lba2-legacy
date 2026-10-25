//──────────────────────────────────────────────────────────────────────────
#ifndef	LIB_POLYGON
#define	LIB_POLYGON

//──────────────────────────────────────────────────────────────────────────
#ifndef	_BUILDING_LIB

#ifdef	_WIN32

#ifdef	cedric
#pragma library ("F:\PROJET\LIB386\POL_WORK\NT_POLY.LIB")
#else
#pragma library ("NT_POLY.LIB")
#endif



#else//	_WIN32

#ifdef	cedric
#pragma library ("F:\PROJET\LIB386\POL_WORK\DOS_POLY.LIB")
#else
#pragma library ("DOS_POLY.LIB")
#endif

#endif//_WIN32

#endif//_BUILDING_LIB

//──────────────────────────────────────────────────────────────────────────
#include <system/adeline.h>

//──────────────────────────────────────────────────────────────────────────
#include <polygon/poly.h>
#include <polygon/testvue.h>
#include <polygon/clipperz.h>

//──────────────────────────────────────────────────────────────────────────
#endif//LIB_POLYGON

//──────────────────────────────────────────────────────────────────────────
