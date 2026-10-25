//──────────────────────────────────────────────────────────────────────────
#ifndef	LIB_AIL
#define	LIB_AIL

//──────────────────────────────────────────────────────────────────────────
#ifndef	_BUILDING_LIB

#ifdef	_WIN32

#ifdef	__SW_3R
#pragma library ("NT_AILR.LIB")
#else//	__SW_3R
#pragma library ("NT_AILS.LIB")
#endif//__SW_3R

#else//	_WIN32

#ifdef	__SW_3R
#pragma library ("DOS_AILR.LIB")
#else//	__SW_3R
#pragma library ("DOS_AILS.LIB")
#endif//__SW_3R

#endif//_WIN32

#endif//_BUILDING_LIB

//──────────────────────────────────────────────────────────────────────────
#include	<ail/timer.h>
#include	<ail/common.h>
#include	<ail/midi.h>
#include	<ail/sample.h>
#include	<ail/stream.h>
#include	<ail/middig.h>
#include	<ail/cd.h>

//──────────────────────────────────────────────────────────────────────────
#endif//LIB_AIL

//──────────────────────────────────────────────────────────────────────────
