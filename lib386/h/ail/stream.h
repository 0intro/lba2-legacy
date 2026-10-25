//--------------------------------------------------------------------------
#ifndef	LIB_AIL_STREAM
#define	LIB_AIL_STREAM

//--------------------------------------------------------------------------
#ifdef __cplusplus
extern "C" {
#endif

//--------------------------------------------------------------------------
//	OpenStream :			Initialize Stream API
//
//	Returns	:			nothing
//--------------------------------------------------------------------------
void	OpenStream(void)			;

//--------------------------------------------------------------------------
//	PlayStream :			start a stream
//
//			name:		pathname to WAV file to stream
//
//	Returns	:			nothing
//--------------------------------------------------------------------------
void	PlayStream(char *name)		;

//--------------------------------------------------------------------------
//	ChangeVolumeStream :		change the volume of the playing
//					stream
//
//			volume:		stream volume (0-127)
//
//	Returns	:			nothing
//--------------------------------------------------------------------------
void	ChangeVolumeStream(S32 volume)	;

//--------------------------------------------------------------------------
//	GetVolumeStream :		get the volume of the playing
//					stream
//
//	Returns	:			stream volume (0-127)
//--------------------------------------------------------------------------
S32	GetVolumeStream(void)		;

//--------------------------------------------------------------------------
//	StopStream :			stop playing stream
//
//	Returns	:			nothing
//--------------------------------------------------------------------------
void	StopStream(void)			;

//--------------------------------------------------------------------------
//	PauseStream :			pause playing stream
//
//	Returns	:			nothing
//--------------------------------------------------------------------------
void	PauseStream(void)			;

//--------------------------------------------------------------------------
//	ResumeStream :			resume playing stream
//
//	Returns	:			nothing
//--------------------------------------------------------------------------
void	ResumeStream(void)			;

//--------------------------------------------------------------------------
//	IsStreamPlaying :		return TRUE if a stream is playing
//					or paused
//					return FALSE otherwise
//
//	Returns	:			TRUE/FALSE
//--------------------------------------------------------------------------
S32	IsStreamPlaying(void)		;

//--------------------------------------------------------------------------
//	StreamName :			return the name of the playing stream
//					(if nothing is playing return "")
//
//	Returns	:			pathname
//--------------------------------------------------------------------------
char	*StreamName(void)			;

//--------------------------------------------------------------------------
#ifdef __cplusplus
}
#endif

//--------------------------------------------------------------------------
#endif//LIB_AIL_STREAM

//--------------------------------------------------------------------------
