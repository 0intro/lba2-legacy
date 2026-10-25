//--------------------------------------------------------------------------
#ifndef	LIB_SVGA_LOGPHYS
#define	LIB_SVGA_LOGPHYS

//--------------------------------------------------------------------------
#include	"initmode.h"

//--------------------------------------------------------------------------
#ifdef	__cplusplus
extern	"C"	{
#endif

//--------------------------------------------------------------------------
extern	void 	*Phys			;

#pragma	aux	Phys		"*"

//--------------------------------------------------------------------------
extern	void	*Log			;

#pragma	aux	Log		"*"

//--------------------------------------------------------------------------
extern	void	*Screen			;

#pragma	aux	Screen		"*"

//--------------------------------------------------------------------------
extern	U32	ModeResX		;
extern	U32	ModeResY		;
extern	U32	ModeMemory		;

//--------------------------------------------------------------------------
extern	U32	BytesScanLine		;

//--------------------------------------------------------------------------
extern	U32	TabOffLine[]		;
extern	U32	TabOffPhysLine[]	;

#pragma	aux	TabOffLine	"*"
#pragma	aux	TabOffPhysLine	"*"

//--------------------------------------------------------------------------
#ifdef	__WATCOMC__
#define	CopyScreen(src, dst)	FastCopy(dst, src, ModeDesiredSize)
#else
// FEATURE: the whole screen copied from the buffers, which the wide screen's window moves into (sys/video.c). The port's own.
#define	CopyScreen(src, dst)	FastCopy(screenbase(dst), screenbase(src), ModeDesiredSize)
#endif

//--------------------------------------------------------------------------
#ifdef	__cplusplus
}
#endif

//--------------------------------------------------------------------------
#endif//LIB_SVGA_LOGPHYS

//--------------------------------------------------------------------------

