//──────────────────────────────────────────────────────────────────────────
#ifndef	LIB_OBJECT
#define LIB_OBJECT

//──────────────────────────────────────────────────────────────────────────
#ifndef	_BUILDING_LIB

#ifdef	_WIN32

#pragma library ("NT_OBJ.LIB")

#else//	_WIN32

#ifdef	cedric
#pragma library ("F:\PROJET\LIB386\OBJECT\DOS_OBJ.LIB")
#else
#pragma library ("DOS_OBJ.LIB")
#endif
#endif//_WIN32

#endif//_BUILDING_LIB

//──────────────────────────────────────────────────────────────────────────
#include <system/adeline.h>

//──────────────────────────────────────────────────────────────────────────
#include <object/aff_obj.h>

//──────────────────────────────────────────────────────────────────────────
#endif//LIB_OBJECT

//──────────────────────────────────────────────────────────────────────────
