//──────────────────────────────────────────────────────────────────────────
#ifndef	LIB_SYSTEM
#define	LIB_SYSTEM

//──────────────────────────────────────────────────────────────────────────
#ifndef	_BUILDING_LIB

#ifdef	_WIN32

#ifdef	__SW_3R
#pragma library ("NT_SYSR.LIB")
#else//	__SW_3R
#pragma library ("NT_SYSS.LIB")
#endif//__SW_3R

#pragma library ("MSS32.LIB")

#else//	_WIN32

#ifdef	__SW_3R
#pragma library ("DOS_SYSR.LIB")
#else//	__SW_3R
#pragma library ("DOS_SYSS.LIB")
#endif//__SW_3R

#pragma library ("MSS.LIB")

#endif//_WIN32

#endif//_BUILDING_LIB

//──────────────────────────────────────────────────────────────────────────
#include	<stdlib.h>

//──────────────────────────────────────────────────────────────────────────
#include	<system/adeline.h>
#include	<system/fastcpy.h>
#include	<system/fastset.h>
#include	<system/availmem.h>
#include	<system/a_malloc.h>
#include	<system/n_malloc.h>
#include	<system/s_malloc.h>
#include	<system/dosmallo.h>
#include	<system/cpu.h>
#include	<system/dispcpu.h>
#include	<system/dispos.h>
//#include	<SYSTEM\DLLLOAD.H>
#include	<system/exit.h>
#include	<system/filebak.h>
#include	<system/filecopy.h>
#include	<system/filename.h>
#include	<system/files.h>
#include	<system/hqfile.h>
#include	<system/deffile.h>
#include	<system/hqmem.h>
#include	<system/hqr.h>
#include	<system/hqrload.h>
#include	<system/hqrmem.h>
#include	<system/hqrmload.h>
#include	<system/hqrress.h>
#include	<system/initkeyb.h>
#include	<system/input.h>
#include	<system/loadmall.h>
#include	<system/loadsave.h>
#include	<system/lz.h>
#include	<system/patch.h>
#include	<system/initimer.h>
#include	<system/logprint.h>
#include	<system/itoa.h>
#include	<system/cmdline.h>
#include	<system/diskdir.h>

#ifdef	_WIN32
#include	<system/winsys.h>
#include	<ail/mssw.h>
#else// _WIN32
#include	<system/dossys.h>
#include	<ail/mss.h>
#endif//_WIN32

//──────────────────────────────────────────────────────────────────────────
#define INIT_SVGA               (1<<0)
#define INIT_SAMPLE             (1<<1)
#define INIT_MIDI               (1<<2)
#define INIT_SMACKER            (1<<3)
#define INIT_VESA               (1<<4)

#define INIT_SYSTEM             (1<<6)
#define INIT_KEYB               (1<<7)
#define INIT_TIMER              (1<<8)
#define INIT_MOUSE              (1<<9)
#define IGNORE_VESA_ERROR       (1<<10)

#define SMART_LOG               (1<<12)
#define INIT_DEFFILE		(1<<13)
#define INIT_3D                 (1<<14)
#define INIT_ADELINE            (1<<16)
#define INIT_LOG	        (1<<17)
#define INIT_QUIET	        (1<<18)


//──────────────────────────────────────────────────────────────────────────
#define Rnd(n)  (rand()%(n))

//──────────────────────────────────────────────────────────────────────────
S32		MULDIV64( S32 x, S32 mul, S32 div ); // (x*mul)/div

#pragma	aux	MULDIV64= 				\
		"	imul	edx		"	\
		"	idiv	ecx		"	\
		parm	caller 	[eax] [edx] [ecx]	\
		modify	exact	[eax edx]

//──────────────────────────────────────────────────────────────────────────
// Hard coded breakpoint
void            BREAKPOINT(void);

#pragma	aux	BREAKPOINT = "int 3"

//──────────────────────────────────────────────────────────────────────────
// Tuning functions

//──────────────────────────────────────────────────────────────────────────
void	StartCycleCounter(U64 *counter)	;

#pragma	aux	StartCycleCounter =	\
"	.586			"	\
"	rdtsc			"	\
"	mov	[edi], eax	"	\
"	mov	[edi+4], edx	"	\
	parm		[edi]		\
	modify	exact	[eax edx]

//──────────────────────────────────────────────────────────────────────────
U32	GetCycleCounter(U64 *counter)	;

#pragma	aux	GetCycleCounter =	\
"	.586			"	\
"	rdtsc			"	\
"	mov	ecx, [edi]	"	\
"	mov	[edi], eax	"	\
"	mov	[edi+4], edx	"	\
"	sub	eax, ecx	"	\
	parm		[edi]		\
	modify	exact	[eax edx]	\
	value		[eax]

//──────────────────────────────────────────────────────────────────────────
U32	MeanCycleCounter(U64 *counter, U32 iter);

#pragma	aux	MeanCycleCounter =	\
"	.586			"	\
"	rdtsc			"	\
"	mov	ecx, [edi]	"	\
"	mov	ebx, [edi+4]	"	\
"	mov	[edi], eax	"	\
"	mov	[edi+4], edx	"	\
"	sub	eax, ecx	"	\
"	sbb	edx, ebx	"	\
"	div	esi		"	\
	parm		[edi] [esi]	\
	modify	exact	[eax edx]	\
	value		[eax]

//──────────────────────────────────────────────────────────────────────────
#endif//LIB_SYSTEM

//──────────────────────────────────────────────────────────────────────────
