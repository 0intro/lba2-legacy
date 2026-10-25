/*
 * mssw.h: the interface of the Miles Sound System 3.6B for Win32
 * (MSS32.DLL) that LBA2 calls, written from LBA2.EXE: the functions are
 * imported from the DLL and take their arguments as Windows does
 * (_AIL_startup@0 and its kin), and call back the game the same way
 * (lib386/ail/sample.cpp's SampleCallBack).
 */
#ifndef MSSW_H
#define MSSW_H

#ifdef __cplusplus
extern "C" {
#endif

#ifndef TYPEDEFS
#define TYPEDEFS
typedef unsigned char	U8;
typedef signed char	S8;
typedef unsigned short	U16;
typedef signed short	S16;
typedef unsigned long	U32;
typedef signed long	S32;
#endif

#ifndef YES
#define YES	1
#endif
#ifndef NO
#define NO	0
#endif

#define AILCALL		WINAPI
#define AILCALLBACK	WINAPI
#define DXDEC		__declspec(dllimport)

typedef struct _DIG_DRIVER	*HDIGDRIVER;
typedef struct _MDI_DRIVER	*HMDIDRIVER;
typedef struct _SAMPLE		*HSAMPLE;
typedef struct _STREAM		*HSTREAM;
typedef S32			HTIMER;
typedef U32			HREDBOOK;

typedef void (AILCALLBACK *AILTIMERCB)(U32 user);

/* a sample's status */
#define SMP_FREE		0x0001
#define SMP_DONE		0x0002
#define SMP_PLAYING		0x0004
#define SMP_STOPPED		0x0008

/* a CD's status */
#define REDBOOK_ERROR		0
#define REDBOOK_PLAYING		1
#define REDBOOK_PAUSED		2
#define REDBOOK_STOPPED		3

/* the format AIL_digital_configuration gives */
#define DIG_F_16BITS_MASK	1
#define DIG_F_STEREO_MASK	2

/* the preference LBA2.EXE's InitSampleDriver sets */
#define DIG_USE_WAVEOUT		15

DXDEC void	AILCALL AIL_startup(void);
DXDEC void	AILCALL AIL_shutdown(void);
DXDEC S32	AILCALL AIL_set_preference(U32 number, S32 value);
DXDEC S32	AILCALL AIL_get_preference(U32 number);

DXDEC HTIMER	AILCALL AIL_register_timer(AILTIMERCB callback);
DXDEC void	AILCALL AIL_set_timer_period(HTIMER timer, U32 microseconds);
DXDEC void	AILCALL AIL_start_timer(HTIMER timer);
DXDEC void	AILCALL AIL_stop_timer(HTIMER timer);

DXDEC S32	AILCALL AIL_waveOutOpen(HDIGDRIVER *drvr, LPHWAVEOUT *lphWaveOut, S32 wDeviceID, LPWAVEFORMAT lpFormat);
DXDEC void	AILCALL AIL_digital_configuration(HDIGDRIVER dig, S32 *rate, S32 *format, char *string);

DXDEC HSAMPLE	AILCALL AIL_allocate_sample_handle(HDIGDRIVER dig);
DXDEC void	AILCALL AIL_init_sample(HSAMPLE S);
DXDEC void	AILCALL AIL_end_sample(HSAMPLE S);
DXDEC S32	AILCALL AIL_set_sample_file(HSAMPLE S, void *file_image, S32 block);
DXDEC void	AILCALL AIL_start_sample(HSAMPLE S);
DXDEC void	AILCALL AIL_stop_sample(HSAMPLE S);
DXDEC void	AILCALL AIL_resume_sample(HSAMPLE S);
DXDEC void	AILCALL AIL_set_sample_playback_rate(HSAMPLE S, S32 playback_rate);
DXDEC void	AILCALL AIL_set_sample_volume(HSAMPLE S, S32 volume);
DXDEC void	AILCALL AIL_set_sample_pan(HSAMPLE S, S32 pan);
DXDEC void	AILCALL AIL_set_sample_loop_count(HSAMPLE S, S32 loop_count);
DXDEC void	AILCALL AIL_set_sample_user_data(HSAMPLE S, U32 index, S32 value);
DXDEC U32	AILCALL AIL_sample_status(HSAMPLE S);
DXDEC S32	AILCALL AIL_sample_playback_rate(HSAMPLE S);
DXDEC S32	AILCALL AIL_sample_pan(HSAMPLE S);
DXDEC S32	AILCALL AIL_sample_loop_count(HSAMPLE S);
DXDEC U32	AILCALL AIL_sample_position(HSAMPLE S);
DXDEC S32	AILCALL AIL_sample_user_data(HSAMPLE S, U32 index);

DXDEC HSTREAM	AILCALL AIL_open_stream(HDIGDRIVER dig, char *filename, S32 stream_mem);
DXDEC void	AILCALL AIL_close_stream(HSTREAM stream);
DXDEC void	AILCALL AIL_start_stream(HSTREAM stream);
DXDEC void	AILCALL AIL_pause_stream(HSTREAM stream, S32 onoff);
DXDEC S32	AILCALL AIL_service_stream(HSTREAM stream, S32 fillup);
DXDEC void	AILCALL AIL_set_stream_volume(HSTREAM stream, S32 volume);
DXDEC void	AILCALL AIL_set_stream_position(HSTREAM stream, S32 offset);
DXDEC S32	AILCALL AIL_stream_position(HSTREAM stream);
DXDEC S32	AILCALL AIL_stream_status(HSTREAM stream);

DXDEC HREDBOOK	AILCALL AIL_redbook_open_drive(U32 drive);
DXDEC void	AILCALL AIL_redbook_close(HREDBOOK hand);
DXDEC U32	AILCALL AIL_redbook_status(HREDBOOK hand);
DXDEC U32	AILCALL AIL_redbook_tracks(HREDBOOK hand);
DXDEC void	AILCALL AIL_redbook_track_info(HREDBOOK hand, U32 tracknum, U32 *startmsec, U32 *endmsec);
DXDEC U32	AILCALL AIL_redbook_play(HREDBOOK hand, U32 startmsec, U32 endmsec);
DXDEC U32	AILCALL AIL_redbook_stop(HREDBOOK hand);
DXDEC U32	AILCALL AIL_redbook_position(HREDBOOK hand);
DXDEC U32	AILCALL AIL_redbook_set_volume(HREDBOOK hand, U32 volume);
DXDEC U32	AILCALL AIL_redbook_volume(HREDBOOK hand);

#ifdef __cplusplus
}
#endif

#endif
