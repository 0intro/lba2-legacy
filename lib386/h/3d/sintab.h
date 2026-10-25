//****************************************************************************
#ifndef	LIB_3D_SINTAB
#define	LIB_3D_SINTAB

//****************************************************************************
#ifdef	__cplusplus
extern	"C"	{
#endif

//****************************************************************************
extern	S16	SinTab[]	;
#ifdef	__WATCOMC__
extern	S16	CosTab[]	;
#else//	__WATCOMC__
#define	CosTab	(SinTab+1024)	// SinTab's from its 1024th on, as the assembly's label
#endif//__WATCOMC__

#pragma aux	SinTab	"*"
#pragma aux	CosTab	"*"


//****************************************************************************
#ifdef	__cplusplus
}
#endif

//****************************************************************************
#endif//LIB_3D_SINTAB

//****************************************************************************


