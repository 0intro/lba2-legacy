/*
 * mss.h: the interface of the Miles Sound System 3.6B for DOS (MSS.LIB)
 * that LBA2 calls, written from LBA2.DOS: the functions take their
 * arguments on the stack and leave them to the caller (__cdecl), and
 * call back the game as Pascal does (lib386/ail/sample.c's
 * SampleCallBack). Other compilers than Watcom take C's convention for
 * both, and the exact-width types.
 */
#ifndef MSS_H
#define MSS_H

#ifdef __cplusplus
extern "C" {
#endif

#ifndef TYPEDEFS
#define TYPEDEFS
typedef unsigned char	U8;
typedef signed char	S8;
#ifdef __WATCOMC__
typedef unsigned short	U16;
typedef signed short	S16;
typedef unsigned long	U32;
typedef signed long	S32;
#else
typedef uint16_t	U16;
typedef int16_t		S16;
typedef uint32_t	U32;
typedef int32_t		S32;
#endif
#endif

#ifndef YES
#define YES	1
#endif
#ifndef NO
#define NO	0
#endif

#ifdef __WATCOMC__
#define AILCALL		__cdecl
#define AILCALLBACK	__pascal
#else
#define AILCALL
#define AILCALLBACK
#endif

typedef struct _IO_PARMS {
	S16	IO;
	S16	IRQ;
	S16	DMA_8_bit;
	S16	DMA_16_bit;
	S32	IO_reserved[4];
} IO_PARMS;

/* a driver's header, which lib386/ail/midi.c reads for its name */
typedef struct _VDI_HDR {
	S8	ID[8];
	U32	driver_version;
	U32	common_IO_configurations;
	U16	num_IO_configurations;
	U32	environment_string;
	IO_PARMS IO;
	S16	service_rate;
	U16	busy;
	U16	driver_num;
	U16	this_ISR;
	U32	prev_ISR;
	S8	scratch[128];
	S8	dev_name[80];
} VDI_HDR;

typedef struct _AIL_DRIVER {
	U32	buf;
	U32	size;
	VDI_HDR	*VHDR;
} AIL_DRIVER;

typedef struct _MDI_DRIVER {
	AIL_DRIVER *drvr;
} MDI_DRIVER;

typedef struct _DIG_DRIVER	*HDIGDRIVER;
typedef MDI_DRIVER		*HMDIDRIVER;
typedef struct _SAMPLE		*HSAMPLE;
typedef struct _SEQUENCE	*HSEQUENCE;
typedef struct _STREAM		*HSTREAM;
typedef struct _WAVE_SYNTH	WAVE_SYNTH, *HWAVESYNTH;
typedef S32			HTIMER;
typedef U32			HREDBOOK;

typedef void (AILCALLBACK *AILTIMERCB)(U32 user);
typedef void (AILCALLBACK *AILSEQUENCECB)(HSEQUENCE S);
typedef void (AILCALLBACK *AILTRIGGERCB)(HSEQUENCE S, S32 channel, S32 value);

extern char	AIL_error[256];

/* the values of AIL_install_DIG_INI and AIL_install_MDI_INI */
#define AIL_INIT_SUCCESS	0
#define AIL_NO_INI_FILE		1
#define AIL_INIT_FAILURE	-1

/* a sample's status */
#define SMP_FREE		0x0001
#define SMP_DONE		0x0002
#define SMP_PLAYING		0x0004
#define SMP_STOPPED		0x0008

/* the kinds of MIDI driver */
#define MDIDRVRTYPE_GM		0
#define MDIDRVRTYPE_FM_2	1
#define MDIDRVRTYPE_FM_4	2
#define MDIDRVRTYPE_SPKR	3

/* a CD's status */
#define REDBOOK_ERROR		0
#define REDBOOK_PLAYING		1
#define REDBOOK_PAUSED		2
#define REDBOOK_STOPPED		3

/* the format AIL_digital_configuration gives */
#define DIG_F_16BITS_MASK	1
#define DIG_F_STEREO_MASK	2

/*
 * the preferences, numbered in turn: LBA2.DOS's InitSampleDriver sets
 * 1, 3, 4, 7, 8 and 17
 */
#define DIG_SERVICE_RATE		0
#define DIG_HARDWARE_SAMPLE_RATE	1
#define DIG_DMA_RESERVE			2
#define DIG_LATENCY			3
#define DIG_MIXER_CHANNELS		4
#define DIG_DEFAULT_VOLUME		5
#define DIG_RESAMPLING_TOLERANCE	6
#define DIG_USE_STEREO			7
#define DIG_USE_16_BITS			8
#define DIG_ALLOW_16_BIT_DMA		9
#define DIG_SS_LOCK			10
#define MDI_SERVICE_RATE		11
#define MDI_SEQUENCES			12
#define MDI_DEFAULT_VOLUME		13
#define MDI_QUANT_ADVANCE		14
#define MDI_ALLOW_LOOP_BRANCHING	15
#define MDI_DEFAULT_BEND_RANGE		16
#define AIL_SCAN_FOR_HARDWARE		17
#define AIL_ALLOW_VDM_EXECUTION		18

void		AILCALL AIL_startup(void);
void		AILCALL AIL_shutdown(void);
S32		AILCALL AIL_set_preference(U32 number, S32 value);
S32		AILCALL AIL_get_preference(U32 number);

S32		AILCALL AIL_vmm_lock_range(void *p1, void *p2);
S32		AILCALL AIL_vmm_unlock_range(void *p1, void *p2);
S32		AILCALL AIL_vmm_lock(void *start, U32 size);
S32		AILCALL AIL_vmm_unlock(void *start, U32 size);

HTIMER		AILCALL AIL_register_timer(AILTIMERCB callback);
void		AILCALL AIL_set_timer_period(HTIMER timer, U32 microseconds);
void		AILCALL AIL_set_timer_frequency(HTIMER timer, U32 hertz);
void		AILCALL AIL_start_timer(HTIMER timer);
void		AILCALL AIL_stop_timer(HTIMER timer);

HDIGDRIVER	AILCALL AIL_install_DIG_driver_file(char *filename, IO_PARMS *IO);
S32		AILCALL AIL_install_DIG_INI(HDIGDRIVER *dig);
void		AILCALL AIL_digital_configuration(HDIGDRIVER dig, S32 *rate, S32 *format, char *string);

HSAMPLE		AILCALL AIL_allocate_sample_handle(HDIGDRIVER dig);
void		AILCALL AIL_init_sample(HSAMPLE S);
void		AILCALL AIL_end_sample(HSAMPLE S);
S32		AILCALL AIL_set_sample_file(HSAMPLE S, void *file_image, S32 block);
void		AILCALL AIL_start_sample(HSAMPLE S);
void		AILCALL AIL_stop_sample(HSAMPLE S);
void		AILCALL AIL_resume_sample(HSAMPLE S);
void		AILCALL AIL_set_sample_playback_rate(HSAMPLE S, S32 playback_rate);
void		AILCALL AIL_set_sample_volume(HSAMPLE S, S32 volume);
void		AILCALL AIL_set_sample_pan(HSAMPLE S, S32 pan);
void		AILCALL AIL_set_sample_loop_count(HSAMPLE S, S32 loop_count);
void		AILCALL AIL_set_sample_user_data(HSAMPLE S, U32 index, S32 value);
U32		AILCALL AIL_sample_status(HSAMPLE S);
S32		AILCALL AIL_sample_playback_rate(HSAMPLE S);
S32		AILCALL AIL_sample_pan(HSAMPLE S);
S32		AILCALL AIL_sample_loop_count(HSAMPLE S);
U32		AILCALL AIL_sample_position(HSAMPLE S);
S32		AILCALL AIL_sample_user_data(HSAMPLE S, U32 index);

HSTREAM		AILCALL AIL_open_stream(HDIGDRIVER dig, char *filename, S32 stream_mem);
void		AILCALL AIL_close_stream(HSTREAM stream);
void		AILCALL AIL_start_stream(HSTREAM stream);
void		AILCALL AIL_pause_stream(HSTREAM stream, S32 onoff);
S32		AILCALL AIL_service_stream(HSTREAM stream, S32 fillup);
void		AILCALL AIL_set_stream_volume(HSTREAM stream, S32 volume);
void		AILCALL AIL_set_stream_position(HSTREAM stream, S32 offset);
S32		AILCALL AIL_stream_position(HSTREAM stream);
S32		AILCALL AIL_stream_status(HSTREAM stream);

HREDBOOK	AILCALL AIL_redbook_open_drive(U32 drive);
void		AILCALL AIL_redbook_close(HREDBOOK hand);
U32		AILCALL AIL_redbook_status(HREDBOOK hand);
U32		AILCALL AIL_redbook_tracks(HREDBOOK hand);
void		AILCALL AIL_redbook_track_info(HREDBOOK hand, U32 tracknum, U32 *startmsec, U32 *endmsec);
U32		AILCALL AIL_redbook_play(HREDBOOK hand, U32 startmsec, U32 endmsec);
U32		AILCALL AIL_redbook_stop(HREDBOOK hand);
U32		AILCALL AIL_redbook_position(HREDBOOK hand);
U32		AILCALL AIL_redbook_set_volume(HREDBOOK hand, U32 volume);
U32		AILCALL AIL_redbook_volume(HREDBOOK hand);

HMDIDRIVER	AILCALL AIL_install_MDI_driver_file(char *filename, IO_PARMS *IO);
S32		AILCALL AIL_install_MDI_INI(HMDIDRIVER *mdi);
void		AILCALL AIL_uninstall_MDI_driver(HMDIDRIVER mdi);
S32		AILCALL AIL_MDI_driver_type(HMDIDRIVER mdi);
HSEQUENCE	AILCALL AIL_allocate_sequence_handle(HMDIDRIVER mdi);
S32		AILCALL AIL_init_sequence(HSEQUENCE S, void *start, S32 sequence_num);
void		AILCALL AIL_start_sequence(HSEQUENCE S);
void		AILCALL AIL_stop_sequence(HSEQUENCE S);
void		AILCALL AIL_resume_sequence(HSEQUENCE S);
void		AILCALL AIL_end_sequence(HSEQUENCE S);
void		AILCALL AIL_set_sequence_volume(HSEQUENCE S, S32 volume, S32 milliseconds);
void		AILCALL AIL_set_sequence_loop_count(HSEQUENCE S, S32 loop_count);
void		AILCALL AIL_branch_index(HSEQUENCE S, U32 marker);
AILSEQUENCECB	AILCALL AIL_register_sequence_callback(HSEQUENCE S, AILSEQUENCECB callback);
AILTRIGGERCB	AILCALL AIL_register_trigger_callback(HSEQUENCE S, AILTRIGGERCB callback);

HWAVESYNTH	AILCALL AIL_create_wave_synthesizer(HDIGDRIVER dig, HMDIDRIVER mdi, void *wave_lib, S32 polyphony);
void		AILCALL AIL_destroy_wave_synthesizer(HWAVESYNTH W);

#ifdef __cplusplus
}
#endif

#endif
