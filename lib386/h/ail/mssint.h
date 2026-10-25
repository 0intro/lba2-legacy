/*
 * mssint.h: MSS 3.6B's internals, as its translations into C share them,
 * lib386/ail/mss's, and their tests read them: the drivers, the
 * samples and their decoder laid out as LBA2.DOS lays them out, and what
 * one module of MSS takes from another. Read after mss.h.
 */

/* the formats of a sample and of the hardware, DIG_F_ */
enum
{
	DIG_F_MONO_8 = 0,
	DIG_F_MONO_16 = 1,
	DIG_F_STEREO_8 = 2,
	DIG_F_STEREO_16 = 3,
	DIG_F_ADPCM_MASK = 4,
};

/* a format's flags and a driver's modes */
enum
{
	DIG_PCM_SIGN = 0x0001,	/* signed samples */
	DIG_PCM_ORDER = 0x0002,	/* the right channel first */
	DIG_PCM_POLARITY = 0x0004,	/* 16 bits big-endian */
	DIG_PCM_SPLIT = 0x0008,	/* each channel in a half of the half buffer */
	DIG_BUFFER_SERVICE = 0x0010,	/* the driver told of each half filled */
	DIG_DUAL_DMA = 0x0020,	/* each channel in a buffer of its own */
};

typedef struct Aildriver Aildriver;
typedef struct _DIG_DRIVER DIG_DRIVER;
typedef struct _SAMPLE SAMPLE;
typedef struct _ADPCMDATA ADPCMDATA;

typedef struct _AIL_INI AIL_INI;
struct _VDI_CALL;	/* mssdig.h's VDI_CALL */

typedef void (AILCALLBACK *AILSAMPLECB)(HSAMPLE S);
typedef void *(AILCALLBACK *AILMEMALLOCCB)(U32 size);
typedef void (AILCALLBACK *AILMEMFREECB)(void *ptr);
typedef char *(AILCALLBACK *AILGETENVCB)(char *name);
typedef void (AILCALLBACK *AILSPRINTFCB)(char *buf, char *fmt, S32 n, uintptr_t *args);

/* a driver installed: MSS's AIL_DRIVER, whose first words mss.h names otherwise */
struct Aildriver
{
	U32	seg;	/* the image's real-mode address */
	U32	sel;	/* its selector */
	void	*buf;	/* the image */
	U32	size;	/* its bytes */
	VDI_HDR	*VHDR;	/* its header, at buf */
	S32	type;	/* 0 digital, 1 MIDI */
	S32	initialized;	/* its device set up */
	S32	PM_ISR;	/* the interrupt its handler took, or -1 */
	HTIMER	server;	/* the timer of its DRV_SERVE, or -1 */
	void	(*destructor)(void *descriptor);
	void	*descriptor;	/* the digital or MIDI driver over it */
};

/* a sample's IMA ADPCM decoder */
struct _ADPCMDATA
{
	U32	blocksize;	/* the bytes of a block, its header's among them */
	U32	blockleft;	/* the block's bytes left to decode, 0 before a header */
	U32	offset;	/* the byte of buf of the next sample to merge, past 16 (32 in stereo) a group to decode first */
	U8	buf[36];	/* a group decoded: 8 samples and the step index at 16, or in stereo 8 pairs and the indexes at 32 and 34 */
};

/* a voice of the digital driver */
struct _SAMPLE
{
	char	tag[4];	/* "HSAM" */
	HDIGDRIVER	driver;
	U32	status;	/* SMP_ */
	void	*start[2];	/* a buffer's data */
	U32	len[2];	/* its bytes */
	U32	pos[2];	/* the next to merge */
	U32	done[2];	/* given empty: the data end there */
	U32	current_buffer;
	S32	last_buffer;
	S32	starved;	/* the buffers ran out */
	S32	loop_count;	/* the plays left, 0 forever */
	S32	loop_start;
	S32	loop_end;	/* -1 the buffer's end */
	S32	format;	/* DIG_F_ */
	U32	flags;	/* DIG_PCM_ */
	S32	playback_rate;	/* in hertz */
	S32	volume;	/* 0 to 127 */
	S32	pan;	/* 0 left to 127 right */
	S32	vol_scale[2][256];	/* the left and the right: in 16 bits the factor out of 128, in 8 bits each byte's value */
	S32	service_type;	/* 1 one buffer, 2 two in turn */
	AILSAMPLECB	SOB;	/* at the start of each block merged */
	AILSAMPLECB	EOB;	/* at the end of each buffer */
	AILSAMPLECB	EOS;	/* at the end of the sample */
	S32	user_data[8];
	S32	system_data[8];
	ADPCMDATA	adpcm;
};

/* the digital driver installed */
struct _DIG_DRIVER
{
	char	tag[4];	/* "HDIG" */
	Aildriver	*drvr;
	struct _DIG_DDT	*DDT;	/* the driver's description table */
	struct _DIG_DST	*DST;	/* its state table */
	HTIMER	timer;	/* the service of the half buffers */
	S32	half_buffer_size;	/* in bytes */
	S32	DMA_rate;	/* in hertz */
	S32	hw_format;	/* DIG_F_ */
	U32	hw_mode_flags;	/* DIG_PCM_ and the driver's modes */
	U32	DMA_seg;	/* the half buffers' real-mode address */
	U32	DMA_sel;	/* their selector */
	void	*DMA_buf;	/* the half buffers */
	void	*DMA[2];	/* each one */
	S16	*buffer_flag;	/* the half the driver plays, in its state table */
	S32	last_buffer;	/* the half it played at the last service */
	S32	channels_per_sample;
	S32	bytes_per_channel;
	S32	channels_per_buffer;
	S32	samples_per_buffer;	/* in a half buffer */
	S32	build_size;	/* the build buffer's bytes */
	S32	*build_buffer;	/* the half to come, 32 bits a channel */
	S32	playing;	/* the driver plays */
	S32	quiet;	/* the services in a row that found every sample idle */
	SAMPLE	*samples;
	S32	n_samples;
	S32	n_active_samples;	/* those the last service merged */
	S32	master_volume;	/* 0 to 127 */
	S32	system_data[8];
};

enum
{
	Tracebuf = 1024,	/* the bytes of a line of the trace, the assembly's 128 and more */
};

/* a driver's INI file */
struct _AIL_INI
{
	char	device_name[128];
	char	driver_name[128];
	IO_PARMS	IO;
};

/* mssapi.c */
extern AILGETENVCB	mssgetenv;	/* MSS's getenv, AIL_startup's */
extern AILSPRINTFCB	msssprintf;	/* MSS's sprintf, AIL_startup's */
extern S32	mssstarted;	/* AIL_startup ran */
extern char	AIL_driverdir[256];	/* AIL_set_driver_directory's */
extern S32	traceindent;	/* the depth of the AIL_ calls in progress */
extern S32	tracing;	/* the AIL_ calls traced */
extern S32	tracesys;	/* MSS's calls of itself traced too */
extern U32	tracestart;	/* timerms at the trace's start */
extern S32	tracefile;	/* the trace's file */
extern Aildriver	*AIL_drivers[16];	/* the drivers installed */
extern S32	AIL_preference[20];	/* the preferences, DIG_SERVICE_RATE first */
extern IO_PARMS	digio;	/* the I/O parameters of the digital driver last installed */
extern IO_PARMS	envio;	/* AIL_get_IO_environment's */
extern uintptr_t	dosbase;	/* where the host keeps DOS's memory below 1 MB, 0 at its own addresses: linearof's base */
void	traceputs(char *s);
S32	traceprefix(void);
void	traceline(char *fmt, S32 n, uintptr_t *args);
void	apilock(void);
void	apiunlock(void);
void	apidataunlock(void);
void	AILCALLBACK driverserve(U32 user);
void	AIL_init(void);
char	*AIL_last_error(void);
S32	AIL_API_set_preference(U32 number, S32 value);
void	AIL_API_delay(S32 intervals);
char	*AIL_API_set_driver_directory(char *dir);
IO_PARMS	*AIL_API_get_IO_environment(Aildriver *drvr);
void	AIL_API_uninstall_driver(Aildriver *drvr);
Aildriver	*AIL_API_install_driver(U8 *driver_image, U32 n_bytes);
S32	AILCALL AIL_API_read_INI(AIL_INI *ini, char *filename);
char	*AILCALL AIL_set_driver_directory(char *dir);
U32	AILCALL AIL_get_real_vect(U32 vectnum);
void	AILCALL AIL_set_real_vect(U32 vectnum, U32 real_ptr);
void	AILCALL AIL_set_USE16_ISR(S32 IRQ, U32 real_base, U32 ISR_offset);
void	AILCALL AIL_restore_USE16_ISR(S32 IRQ);
S32	AILCALL AIL_call_driver(Aildriver *drvr, S32 fn, struct _VDI_CALL *in, struct _VDI_CALL *out);
void	AILCALL AIL_delay(S32 intervals);
U32	AILCALL AIL_set_timer_user(HTIMER timer, U32 user);
void	AILCALL AIL_set_timer_divisor(HTIMER timer, U32 PIT_divisor);
S32	AILCALL AIL_interrupt_divisor(void);
void	AILCALL AIL_start_all_timers(void);
void	AILCALL AIL_stop_all_timers(void);
void	AILCALL AIL_release_timer_handle(HTIMER timer);
void	AILCALL AIL_release_all_timers(void);
IO_PARMS	*AILCALL AIL_get_IO_environment(Aildriver *drvr);
Aildriver	*AILCALL AIL_install_driver(U8 *driver_image, U32 n_bytes);
void	AILCALL AIL_uninstall_driver(Aildriver *drvr);
int	samename(char *a, char *b, int n);
void	*linearof(U32 realfar);

/* mssasm.c: the timers, a handle 4 times a timer's number, the BIOS's the last */
extern AILTIMERCB	timercallback[16];
extern S32	timerstatus[16];	/* 0 free, 1 stopped, 2 running */
extern U32	timerelapsed[16];	/* the microseconds since its last call fell due */
extern U32	timerperiod[16];	/* in microseconds */
extern U32	timerpending[16];	/* its calls due */
extern U32	timeruser[16];	/* the value its callback takes */
extern U32	timerticks;	/* the interrupts since the clock's base */
extern U32	timerlastms;	/* the clock's last milliseconds given */
extern U32	timerbasems;	/* its milliseconds at its base */
extern U32	timerlast;	/* the interrupts counted at the last */
extern U32	pitdivisor;	/* the PIT's divisor, 0 for 65536 */
extern U32	pitperiod;	/* its period, in microseconds */
extern U32	timerdepth;	/* the interrupts in progress */
extern S32	timerlocks;	/* AIL_lock's holds */
extern const U8	pantable[128];	/* a channel's factor out of 128 by the pan away from it */
void	AIL_lock(void);
void	AIL_unlock(void);
U32	timerms(void);
void	timerinit(void);
void	timerdone(void);
S32	AIL_background(void);
U32	AIL_API_get_real_vect(U32 vectnum);
void	AIL_API_set_real_vect(U32 vectnum, U32 real_ptr);
void	AIL_API_set_USE16_ISR(S32 IRQ, U32 real_base, U32 ISR_offset);
void	AIL_API_restore_USE16_ISR(S32 IRQ);
S32	AIL_API_call_driver(Aildriver *drvr, S32 fn, struct _VDI_CALL *in, struct _VDI_CALL *out);
HTIMER	AIL_API_register_timer(AILTIMERCB callback);
U32	AIL_API_set_timer_user(HTIMER timer, U32 user);
void	AIL_API_release_timer_handle(HTIMER timer);
void	AIL_API_release_all_timers(void);
void	AIL_API_start_timer(HTIMER timer);
void	AIL_API_start_all_timers(void);
void	AIL_API_stop_timer(HTIMER timer);
void	AIL_API_stop_all_timers(void);
void	AIL_API_set_timer_period(HTIMER timer, U32 microseconds);
void	AIL_API_set_timer_frequency(HTIMER timer, U32 hertz);
void	AIL_API_set_timer_divisor(HTIMER timer, U32 PIT_divisor);
S32	AIL_API_interrupt_divisor(void);

/* mssfile.c */
extern S32	AIL_file_err;	/* AIL_file_error's */
extern AILMEMALLOCCB	AIL_mem_malloc;	/* MSS's allocator */
extern AILMEMFREECB	AIL_mem_free;
S32	AIL_file_append(char *filename, void *buf, U32 len);
S32	AIL_file_write(char *filename, void *buf, U32 len);
void	*AIL_file_read(char *filename, void *dest);
S32	AIL_file_size(char *filename);
S32	AIL_file_error(void);
void	mssdosfree(void *linear, U32 realfar, U32 sel);
S32	mssdosalloc(U32 paragraphs, void **linear, U32 *realfar, U32 *sel);
void	AIL_mem_free_lock(void *ptr);
void	*AIL_mem_alloc_lock(U32 size);
AILMEMFREECB	AIL_mem_use_free(AILMEMFREECB fn);
AILMEMALLOCCB	AIL_mem_use_malloc(AILMEMALLOCCB fn);

/* mssmix.c: the mixer's routines and their state */

/* how a sample's data join the build buffer, the bits mixsample sets in mixop */
enum
{
	Mdeststereo = 0x01,	/* the build buffer in stereo */
	Mresample = 0x02,	/* the data stepped at their own rate */
	Mvolume = 0x04,	/* scaled by the volume and the pan */
	Msrcstereo = 0x08,	/* the data in stereo */
	Mflip = 0x10,	/* their sign bit flipped, or 8 bits through vol_scale */
	M8bits = 0x20,
	Mswap = 0x40,	/* the right channel first */
	Madpcm = 0x80,
};

/* how the build buffer goes into a half buffer, the bits mixcopy sets in mixop */
enum
{
	Csigned = 0x01,	/* DIG_PCM_SIGN */
	Corder = 0x02,	/* DIG_PCM_ORDER */
	Cpolarity = 0x04,	/* DIG_PCM_POLARITY */
	Csplit = 0x08,	/* DIG_PCM_SPLIT, or two buffers */
	Cstereo = 0x10,
	C16bits = 0x20,
	Cclip = 0x40,	/* more than one sample merged: clipped to 16 bits */
};

typedef struct Mixer Mixer;

/* the registers of a merge, as mixsample hands them to its routine */
struct Mixer
{
	U8	*src;	/* the data's next byte */
	U8	*dest;	/* the build buffer's next word */
	U32	frac;	/* the fraction of the data's step */
	S32	*vol;	/* the sample's vol_scale */
	ADPCMDATA	*adpcm;	/* the sample's decoder */
};

extern U32	mixop;	/* the last routine's bits */
extern U8	*mixsrcend;	/* the data's end */
extern U8	*mixbuild;	/* the build buffer */
extern U8	*mixbuildend;	/* its end */
extern U32	mixfrac;	/* the fraction of a step, in 32 bits */
extern U32	mixstepup;	/* the bytes of a step whose fraction carries */
extern U32	mixstep;	/* the bytes of the other steps */
extern const U16	imasteps[89];	/* IMA ADPCM's steps */
extern const S8	imaindexes[16];	/* each code's change of the step's index */

int	mixmerge(Mixer *m, U32 op);
int	mixout(U8 *src, U8 *dest, U8 *right, U32 n, U32 op);
U32	mixsample(HSAMPLE S, U32 srclen, U32 destoff);
void	mixcopy(HDIGDRIVER dig, S32 half);
void	mixclear(HDIGDRIVER dig);
void	mixlock(void);

/* mssstart.c */
void	startunlock(void);
void	AILCALLBACK tracesprintf(char *buf, char *fmt, S32 n, uintptr_t *args);
void	*AILCALLBACK mallochook(U32 size);
void	AILCALLBACK freehook(void *ptr);
char	*AILCALLBACK getenvhook(char *name);

/* mssimpl.c: the digital driver, its samples and the streams */
extern struct _VDI_CALL	servecall;	/* digserve's call of DIG_VSE */
typedef void (AILCALLBACK *AILSTREAMCB)(HSTREAM stream);
typedef struct _STREAM STREAM;

/* a stream of a WAV file played through a sample, from three buffers in turn */
struct _STREAM
{
	HSAMPLE	samp;
	S32	fileh;	/* the file's handle, -1 once closed */
	U8	*bufs[3];
	S32	bufsizes[3];	/* zeroed at the open and left so */
	S32	bufsize;	/* the bytes of each buffer */
	S32	readsize;	/* those of each read */
	U32	buf1;	/* the buffer read into, 0 to 2 */
	S32	size1;	/* its bytes read */
	U32	buf2;	/* the next */
	S32	size2;
	U32	buf3;	/* the one after */
	S32	size3;
	U32	datarate;	/* bytes a second */
	S32	filerate;	/* samples a second */
	S32	filetype;	/* DIG_F_ */
	U32	fileflags;	/* DIG_PCM_ */
	S32	totallen;	/* the data's bytes */
	U32	blocksize;	/* IMA ADPCM's */
	S32	padding;	/* the silence after the data, to its last block's end */
	S32	padded;	/* the silence added, -1 before */
	S32	bufstart;	/* the position of the data given the sample */
	S32	loadedsome;	/* a buffer given the sample */
	U32	startpos;	/* the data's offset in the file */
	S32	totalread;	/* the data's bytes read */
	U32	loopsleft;	/* the plays left, 0 for ever */
	U32	error;	/* a read fell short */
	S32	preload;	/* the data in one buffer, played as a sample */
	S32	closed;	/* the file's handle closed, or the caller's */
	S32	noback;	/* the services in progress */
	S32	alldone;	/* 1 the data all read, 2 their last buffer given */
	S32	primeamount;	/* the bytes to read after a seek */
	S32	readatleast;	/* those the next service reads */
	S32	playcontrol;	/* 1 started, 8 paused, 16 its sample stopped */
	AILSTREAMCB	callback;	/* at the stream's end */
	S32	user_data[8];
	STREAM	*next;	/* the streams open */
};

S32	AIL_API_sample_buffer_info(HSAMPLE S, U32 *pos0, U32 *len0, U32 *pos1, U32 *len1);
void	AIL_API_digital_configuration(HDIGDRIVER dig, S32 *rate, S32 *format, char *string);
S32	AIL_API_sample_buffer_ready(HSAMPLE S);
void	buildscale(SAMPLE *S);
void	AIL_API_load_sample_buffer(HSAMPLE S, U32 buff_num, void *buffer, U32 len);
S32	AIL_API_minimum_sample_buffer_size(HDIGDRIVER dig, S32 playback_rate, S32 format);
S32	AIL_API_digital_master_volume(HDIGDRIVER dig);
void	AIL_API_set_digital_master_volume(HDIGDRIVER dig, S32 master_volume);
S32	AIL_API_sample_user_data(HSAMPLE S, U32 index);
void	AIL_API_set_sample_user_data(HSAMPLE S, U32 index, S32 value);
AILSAMPLECB	AIL_API_register_EOS_callback(HSAMPLE S, AILSAMPLECB EOS);
AILSAMPLECB	AIL_API_register_EOB_callback(HSAMPLE S, AILSAMPLECB EOB);
AILSAMPLECB	AIL_API_register_SOB_callback(HSAMPLE S, AILSAMPLECB SOB);
void	AIL_API_end_sample(HSAMPLE S);
void	AIL_API_resume_sample(HSAMPLE S);
void	AIL_API_stop_sample(HSAMPLE S);
void	AIL_API_start_sample(HSAMPLE S);
void	AIL_API_set_sample_loop_block(HSAMPLE S, S32 loop_start_offset, S32 loop_end_offset);
void	AIL_API_set_sample_loop_count(HSAMPLE S, S32 loop_count);
S32	AIL_API_sample_loop_count(HSAMPLE S);
void	AIL_API_set_sample_position(HSAMPLE S, U32 pos);
U32	AIL_API_sample_position(HSAMPLE S);
void	AIL_API_set_sample_pan(HSAMPLE S, S32 pan);
S32	AIL_API_sample_pan(HSAMPLE S);
void	AIL_API_set_sample_volume(HSAMPLE S, S32 volume);
S32	AIL_API_sample_volume(HSAMPLE S);
void	AIL_API_set_sample_playback_rate(HSAMPLE S, S32 playback_rate);
S32	AIL_API_sample_playback_rate(HSAMPLE S);
void	AIL_API_set_sample_type(HSAMPLE S, S32 format, U32 flags);
void	AIL_API_set_sample_address(HSAMPLE S, void *start, U32 len);
void	AIL_API_set_sample_adpcm_block_size(HSAMPLE S, U32 blocksize);
U32	AIL_API_sample_status(HSAMPLE S);
void	AIL_API_init_sample(HSAMPLE S);
void	AIL_API_release_sample_handle(HSAMPLE S);
HSAMPLE	AIL_API_allocate_sample_handle(HDIGDRIVER dig);
S32	AIL_API_active_sample_count(HDIGDRIVER dig);
void	AIL_API_uninstall_DIG_driver(HDIGDRIVER dig);
void	digunlock(void);
S32	AIL_API_install_DIG_INI(HDIGDRIVER *dig);
HDIGDRIVER	AIL_API_install_DIG_driver_image(void *driver_image, S32 size, IO_PARMS *IO);
HDIGDRIVER	AIL_API_install_DIG_driver_file(char *filename, IO_PARMS *IO);
S32	AIL_API_set_sample_file(HSAMPLE S, void *file_image, S32 block);
void	streamlock(void);
void	streamdone(void);
S32	AIL_API_stream_user_data(HSTREAM s, U32 index);
void	AIL_API_set_stream_user_data(HSTREAM s, U32 index, S32 value);
AILSTREAMCB	AIL_API_register_stream_callback(HSTREAM s, AILSTREAMCB callback);
void	AIL_API_stream_info(HSTREAM s, S32 *datarate, S32 *sndtype, S32 *length, S32 *memory);
S32	AIL_API_stream_loop_count(HSTREAM s);
void	AIL_API_set_stream_loop_count(HSTREAM s, S32 count);
S32	AIL_API_stream_playback_rate(HSTREAM s);
void	AIL_API_set_stream_playback_rate(HSTREAM s, S32 rate);
S32	AIL_API_stream_pan(HSTREAM s);
S32	AIL_API_stream_volume(HSTREAM s);
void	AIL_API_set_stream_pan(HSTREAM s, S32 pan);
void	AIL_API_set_stream_volume(HSTREAM s, S32 volume);
void	AIL_API_pause_stream(HSTREAM s, S32 onoff);
void	AIL_API_start_stream(HSTREAM s);
S32	AIL_API_stream_position(HSTREAM s);
void	AIL_API_set_stream_position(HSTREAM s, S32 offset);
S32	AIL_API_stream_status(HSTREAM s);
void	AIL_API_close_stream(HSTREAM s);
HSTREAM	AIL_API_open_stream(HDIGDRIVER dig, char *filename, S32 stream_mem);
S32	AIL_API_service_stream(HSTREAM s, S32 fillup);

/* mssapi.c: the AIL_ functions of the digital side mss.h leaves out */
void	AILCALL AIL_set_stream_pan(HSTREAM stream, S32 pan);
S32	AILCALL AIL_stream_volume(HSTREAM stream);
S32	AILCALL AIL_stream_pan(HSTREAM stream);
void	AILCALL AIL_set_stream_playback_rate(HSTREAM stream, S32 rate);
S32	AILCALL AIL_stream_playback_rate(HSTREAM stream);
S32	AILCALL AIL_stream_loop_count(HSTREAM stream);
void	AILCALL AIL_set_stream_loop_count(HSTREAM stream, S32 count);
void	AILCALL AIL_stream_info(HSTREAM stream, S32 *datarate, S32 *sndtype, S32 *length, S32 *memory);
AILSTREAMCB	AILCALL AIL_register_stream_callback(HSTREAM stream, AILSTREAMCB callback);
void	AILCALL AIL_set_stream_user_data(HSTREAM stream, U32 index, S32 value);
S32	AILCALL AIL_stream_user_data(HSTREAM stream, U32 index);
void	AILCALL AIL_set_digital_master_volume(HDIGDRIVER dig, S32 master_volume);
S32	AILCALL AIL_digital_master_volume(HDIGDRIVER dig);
HDIGDRIVER	AILCALL AIL_install_DIG_driver_image(void *driver_image, S32 size, IO_PARMS *IO);
S32	AILCALL AIL_minimum_sample_buffer_size(HDIGDRIVER dig, S32 playback_rate, S32 format);
S32	AILCALL AIL_sample_buffer_ready(HSAMPLE S);
void	AILCALL AIL_load_sample_buffer(HSAMPLE S, U32 buff_num, void *buffer, U32 len);
S32	AILCALL AIL_sample_buffer_info(HSAMPLE S, U32 *pos0, U32 *len0, U32 *pos1, U32 *len1);
void	AILCALL AIL_set_sample_position(HSAMPLE S, U32 pos);
AILSAMPLECB	AILCALL AIL_register_SOB_callback(HSAMPLE S, AILSAMPLECB SOB);
AILSAMPLECB	AILCALL AIL_register_EOB_callback(HSAMPLE S, AILSAMPLECB EOB);
AILSAMPLECB	AILCALL AIL_register_EOS_callback(HSAMPLE S, AILSAMPLECB EOS);
S32	AILCALL AIL_active_sample_count(HDIGDRIVER dig);
void	AILCALL AIL_uninstall_DIG_driver(HDIGDRIVER dig);
void	AILCALL AIL_release_sample_handle(HSAMPLE S);
void	AILCALL AIL_set_sample_adpcm_block_size(HSAMPLE S, U32 blocksize);
void	AILCALL AIL_set_sample_address(HSAMPLE S, void *start, U32 len);
void	AILCALL AIL_set_sample_type(HSAMPLE S, S32 format, U32 flags);
void	AILCALL AIL_set_sample_loop_block(HSAMPLE S, S32 loop_start_offset, S32 loop_end_offset);
S32	AILCALL AIL_sample_volume(HSAMPLE S);

/*
 * The MIDI side: the MIDI driver, its sequences of XMIDI, its timbres,
 * the wave synthesizer, the quick API, the file samples and the CD's
 * audio, laid out as LBA2.DOS lays them out.
 */

/* a sequence's status, SEQ_ */
enum
{
	SEQ_FREE = 0x0001,
	SEQ_DONE = 0x0002,
	SEQ_PLAYING = 0x0004,
	SEQ_STOPPED = 0x0008,
};

/* a quick sound's status, QSTAT_ */
enum
{
	QSTAT_DONE = 1,
	QSTAT_LOADED = 2,
	QSTAT_PLAYING = 3,
};

enum
{
	MDI_DOUBLE_NOTE_OFF = 19,	/* the preference: a note's end sent twice */
};

typedef struct Xmidi Xmidi;
typedef struct _CTRL_LOG CTRL_LOG;
typedef struct _SEQUENCE SEQUENCE;
typedef struct _WAVE_ENTRY WAVE_ENTRY;
typedef struct _AUDIO_TYPE AUDIO_TYPE;
typedef AUDIO_TYPE *HAUDIO;
struct _MDI_DDT;	/* mssmdi.h's MDI_DDT */
struct _MDI_DST;

typedef S32 (AILCALLBACK *AILEVENTCB)(Xmidi *mdi, HSEQUENCE S, S32 status, S32 data_1, S32 data_2);
typedef S32 (AILCALLBACK *AILTIMBRECB)(Xmidi *mdi, S32 bank, S32 patch);
typedef S32 (AILCALLBACK *AILPREFIXCB)(HSEQUENCE S, S32 channel, S32 value);
typedef void (AILCALLBACK *AILBEATCB)(Xmidi *mdi, HSEQUENCE S, S32 beat, S32 measure);

/* the controllers of 16 channels, -1 for those never set */
struct _CTRL_LOG
{
	S32	program[16];
	S32	pitch_l[16];
	S32	pitch_h[16];
	S32	c_lock[16];	/* 110: the channel locked */
	S32	c_prot[16];	/* 111: the channel protected from locks */
	S32	c_mute[16];	/* 107: its notes muted */
	S32	c_v_prot[16];	/* 112: its voices protected */
	S32	bank[16];	/* 114 */
	S32	indirect[16];	/* the value 115 and the prefix callback give the next controller */
	S32	callback[16];	/* 119 */
	S32	mod[16];
	S32	vol[16];
	S32	pan[16];
	S32	exp[16];
	S32	sus[16];
	S32	reverb[16];
	S32	chorus[16];
	S32	bend_range[16];	/* 6, the data of RPN 0 */
};

/* a sequence of XMIDI */
struct _SEQUENCE
{
	char	tag[4];	/* "HSEQ" */
	Xmidi	*driver;
	U32	status;	/* SEQ_ */
	U8	*TIMB;	/* its chunks in its file */
	U8	*RBRN;
	U8	*EVNT;
	U8	*EVNT_ptr;	/* the next event */
	U8	*ICA;	/* the values of controller 115 */
	AILPREFIXCB	prefix_callback;	/* at controller 108 */
	AILTRIGGERCB	trigger_callback;	/* at controller 119 */
	AILBEATCB	beat_callback;
	AILSEQUENCECB	EOS;	/* at its end */
	S32	loop_count;	/* the plays left, 0 for ever */
	S32	interval_count;	/* the intervals to its next events */
	S32	interval_num;	/* those it played */
	S32	volume;	/* 0 to 127 */
	S32	volume_target;
	S32	volume_accum;	/* the microseconds toward the volume's next step */
	S32	volume_period;	/* those of a step */
	S32	tempo_percent;	/* 100 its own */
	S32	tempo_target;
	S32	tempo_accum;
	S32	tempo_period;
	S32	tempo_error;	/* the percents toward the next interval */
	S32	beat_count;	/* in its measure */
	S32	measure_count;
	S32	time_numerator;	/* the beats of a measure */
	S32	time_fraction;	/* an interval's part of a beat, in sixteenths of microseconds */
	S32	beat_fraction;	/* the beat's so far */
	S32	time_per_beat;
	U8	*FOR_ptrs[4];	/* the loops' starts */
	S32	FOR_loop_count[4];	/* their plays left, 0 for ever, -1 for none */
	S32	chan_map[16];	/* the physical channel of each, from 0 */
	CTRL_LOG	shadow;
	S32	note_count;	/* the notes playing */
	S32	note_chan[32];	/* a note's channel, -1 for none */
	S32	note_num[32];
	S32	note_time[32];	/* its intervals left */
	S32	user_data[8];
	S32	system_data[8];	/* the quick API's sound first */
};

/* the MIDI driver installed: MSS's MDI_DRIVER, whose first words mss.h names otherwise */
struct Xmidi
{
	char	tag[4];	/* "HMDI" */
	Aildriver	*drvr;
	struct _MDI_DDT	*DDT;	/* the driver's description table */
	struct _MDI_DST	*DST;	/* its state table */
	HTIMER	timer;	/* the service of the sequences */
	S32	interval_time;	/* its period, in microseconds */
	S32	disable;	/* the calls in progress that hold the service */
	SEQUENCE	*sequences;
	S32	n_sequences;
	S32	lock[16];	/* a physical channel's: 1 locked by the API, 2 protected, 0 neither */
	SEQUENCE	*locker[16];	/* the sequence it is locked for, NULL for the API */
	SEQUENCE	*owner[16];	/* the one that used it before */
	SEQUENCE	*user[16];	/* the last to send it a message */
	S32	state[16];	/* its lock before */
	S32	notes[16];	/* its notes playing */
	AILEVENTCB	event_trap;	/* each message before the driver */
	AILTIMBRECB	timbre_trap;	/* each timbre before the driver */
	S32	message_count;	/* the messages in the driver's MIDI_data */
	S32	offset;	/* their bytes */
	S32	master_volume;	/* 0 to 127 */
	S32	system_data[8];	/* the wave synthesizer first */
};

/* a wave of a wave synthesizer's library */
struct _WAVE_ENTRY
{
	S32	bank;	/* -1 the library's end */
	S32	patch;
	S32	root_key;	/* the note of its rate */
	U32	file_offset;	/* from the library's start */
	U32	size;	/* its bytes */
	S32	format;	/* DIG_F_ */
	U32	flags;	/* DIG_PCM_ */
	S32	playback_rate;	/* in hertz */
};

/* a wave synthesizer, which plays a MIDI driver's notes on a digital driver's samples */
struct _WAVE_SYNTH
{
	Xmidi	*mdi;
	HDIGDRIVER	dig;
	WAVE_ENTRY	*library;
	AILEVENTCB	prev_event_fn;	/* the driver's traps before */
	AILTIMBRECB	prev_timb_fn;
	CTRL_LOG	controls;
	WAVE_ENTRY	*wave[16];	/* each channel's */
	HSAMPLE	S[16];	/* the voices */
	S32	n_voices;
	S32	chan[16];	/* a voice's channel, -1 for none */
	S32	note[16];
	S32	root[16];
	S32	rate[16];
	S32	vel[16];
	U32	time[16];	/* the event that started it */
	U32	event;	/* the notes played */
};

/* a sound of the quick API */
struct _AUDIO_TYPE
{
	void	*data;	/* its file */
	S32	type;	/* 1 XMIDI, 2 digital */
	void	*handle;	/* its sequence or sample playing */
	S32	status;	/* QSTAT_ */
	HAUDIO	next;
	S32	speed;	/* a tempo or a rate, -1 its own */
	S32	volume;	/* -1 its own */
	S32	extravol;	/* a sample's pan, the milliseconds of a sequence's volume */
};

/* mssimpl.c: the file samples, the MIDI driver, the wave synthesizer, the quick API */
extern char	gtlprefix[128];	/* the timbres' files' path and name, AIL_set_GTL_filename_prefix's */
extern U8	xmitimb[512];	/* the TIMB chunk of the sequence initialized last, which goes to the driver whole */
extern HAUDIO	quicklist;	/* the quick API's sounds, NULL as quickinit leaves it */
extern S32	quickstarted;	/* the API started, 2 where it started MSS */
extern HDIGDRIVER	quickdig;	/* its drivers */
extern HMDIDRIVER	quickmdi;
void	fileunlock(void);
AILSAMPLECB	AIL_API_register_EOF_callback(HSAMPLE S, AILSAMPLECB callback);
HSAMPLE	AIL_API_allocate_file_sample(HDIGDRIVER dig, void *file_image, S32 block);
void	mdiunlock(void);
void	AIL_API_send_sysex_message(Xmidi *mdi, void *buffer);
void	xmisysex(Xmidi *mdi, void *buffer, U32 len);
void	AIL_API_send_channel_voice_message(Xmidi *mdi, HSEQUENCE S, S32 status, S32 data_1, S32 data_2);
S32	AIL_API_true_sequence_channel(HSEQUENCE S, S32 channel);
void	AIL_API_map_sequence_channel(HSEQUENCE S, S32 seq_channel, S32 phys_channel);
void	AIL_API_release_channel(Xmidi *mdi, S32 channel);
S32	AIL_API_lock_channel(Xmidi *mdi);
void	AIL_API_register_ICA_array(HSEQUENCE S, U8 *array);
S32	AIL_API_sequence_user_data(HSEQUENCE S, U32 index);
void	AIL_API_set_sequence_user_data(HSEQUENCE S, U32 index, S32 value);
AILTIMBRECB	AIL_API_register_timbre_callback(Xmidi *mdi, AILTIMBRECB callback);
AILEVENTCB	AIL_API_register_event_callback(Xmidi *mdi, AILEVENTCB callback);
AILBEATCB	AIL_API_register_beat_callback(HSEQUENCE S, AILBEATCB callback);
AILSEQUENCECB	AIL_API_register_sequence_callback(HSEQUENCE S, AILSEQUENCECB callback);
AILTRIGGERCB	AIL_API_register_trigger_callback(HSEQUENCE S, AILTRIGGERCB callback);
AILPREFIXCB	AIL_API_register_prefix_callback(HSEQUENCE S, AILPREFIXCB callback);
void	AIL_API_branch_index(HSEQUENCE S, U32 marker);
void	AIL_API_sequence_position(HSEQUENCE S, S32 *beat, S32 *measure);
S32	AIL_API_channel_notes(HSEQUENCE S, S32 channel);
S32	AIL_API_controller_value(HSEQUENCE S, S32 channel, S32 controller_num);
S32	AIL_API_active_sequence_count(Xmidi *mdi);
void	AIL_API_unprotect_timbre(Xmidi *mdi, S32 bank, S32 patch);
void	AIL_API_protect_timbre(Xmidi *mdi, S32 bank, S32 patch);
S32	AIL_API_install_timbre(Xmidi *mdi, S32 bank, S32 patch);
S32	AIL_API_timbre_status(Xmidi *mdi, S32 bank, S32 patch);
S32	AIL_API_XMIDI_master_volume(Xmidi *mdi);
void	AIL_API_set_XMIDI_master_volume(Xmidi *mdi, S32 master_volume);
S32	AIL_API_sequence_volume(HSEQUENCE S);
S32	AIL_API_sequence_tempo(HSEQUENCE S);
S32	AIL_API_sequence_loop_count(HSEQUENCE S);
U32	AIL_API_sequence_status(HSEQUENCE S);
void	AIL_API_set_sequence_volume(HSEQUENCE S, S32 volume, S32 milliseconds);
void	AIL_API_set_sequence_tempo(HSEQUENCE S, S32 tempo, S32 milliseconds);
void	AIL_API_set_sequence_loop_count(HSEQUENCE S, S32 loop_count);
void	AIL_API_end_sequence(HSEQUENCE S);
void	AIL_API_resume_sequence(HSEQUENCE S);
void	AIL_API_stop_sequence(HSEQUENCE S);
void	xmirewind(HSEQUENCE S);
void	AIL_API_start_sequence(HSEQUENCE S);
S32	AIL_API_init_sequence(HSEQUENCE S, void *start, S32 sequence_num);
void	AIL_API_release_sequence_handle(HSEQUENCE S);
HSEQUENCE	AIL_API_allocate_sequence_handle(Xmidi *mdi);
void	AIL_API_set_GTL_filename_prefix(char *prefix);
S32	AIL_API_MDI_driver_type(Xmidi *mdi);
void	AIL_API_uninstall_MDI_driver(Xmidi *mdi);
S32	AIL_API_install_MDI_INI(HMDIDRIVER *mdi);
Xmidi	*AIL_API_install_MDI_driver_image(void *driver_image, S32 size, IO_PARMS *IO);
Xmidi	*AIL_API_install_MDI_driver_file(char *filename, IO_PARMS *IO);
void	wsunlock(void);
void	AIL_API_destroy_wave_synthesizer(HWAVESYNTH W);
HWAVESYNTH	AIL_API_create_wave_synthesizer(HDIGDRIVER dig, Xmidi *mdi, void *wave_lib, S32 polyphony);
void	quickunlock(void);
void	AIL_API_quick_set_volume(HAUDIO audio, S32 volume, S32 extravol);
void	AIL_API_quick_set_speed(HAUDIO audio, S32 speed);
S32	AIL_API_quick_status(HAUDIO audio);
HAUDIO	AIL_API_quick_load_and_play(char *filename, U32 loop_count, S32 wait_request);
void	AIL_API_quick_halt(HAUDIO audio);
S32	AIL_API_quick_play(HAUDIO audio, U32 loop_count);
void	quickfree(HAUDIO audio);
HAUDIO	AIL_API_quick_copy(HAUDIO audio);
HAUDIO	AIL_API_quick_load(char *filename);
void	AIL_API_quick_unload(HDIGDRIVER *pdig, HMDIDRIVER *pmdi);
void	AIL_API_quick_shutdown(void);
S32	AIL_API_quick_startup(S32 (AILCALL *start)(void), S32 use_digital, S32 use_MIDI, U32 output_rate, S32 output_bits, S32 output_channels);

/*
 * The CD's audio, which MSS played through MSCDEX and DPMI, and the
 * port plays in cd.c, which defines them.
 */
HREDBOOK	AIL_API_redbook_open(U32 which);
HREDBOOK	AIL_API_redbook_open_drive(U32 drive);
void	AIL_API_redbook_close(HREDBOOK hand);
void	AIL_API_redbook_eject(HREDBOOK hand);
void	AIL_API_redbook_retract(HREDBOOK hand);
U32	AIL_API_redbook_status(HREDBOOK hand);
U32	AIL_API_redbook_tracks(HREDBOOK hand);
void	AIL_API_redbook_track_info(HREDBOOK hand, U32 tracknum, U32 *startmsec, U32 *endmsec);
U32	AIL_API_redbook_id(HREDBOOK hand);
U32	AIL_API_redbook_position(HREDBOOK hand);
U32	AIL_API_redbook_track(HREDBOOK hand);
U32	AIL_API_redbook_play(HREDBOOK hand, U32 startmsec, U32 endmsec);
U32	AIL_API_redbook_stop(HREDBOOK hand);
U32	AIL_API_redbook_pause(HREDBOOK hand);
U32	AIL_API_redbook_resume(HREDBOOK hand);
U32	AIL_API_redbook_volume(HREDBOOK hand);
U32	AIL_API_redbook_set_volume(HREDBOOK hand, U32 volume);

/* mssapi.c: the AIL_ functions of the MIDI side mss.h leaves out */
HREDBOOK	AILCALL AIL_redbook_open(U32 which);
void	AILCALL AIL_redbook_eject(HREDBOOK hand);
void	AILCALL AIL_redbook_retract(HREDBOOK hand);
U32	AILCALL AIL_redbook_id(HREDBOOK hand);
U32	AILCALL AIL_redbook_track(HREDBOOK hand);
U32	AILCALL AIL_redbook_pause(HREDBOOK hand);
U32	AILCALL AIL_redbook_resume(HREDBOOK hand);
void	AILCALL AIL_quick_shutdown(void);
HAUDIO	AILCALL AIL_quick_load(char *filename);
void	AILCALL quickunload(HAUDIO audio);
void	AILCALL AIL_quick_unload(HDIGDRIVER *pdig, HMDIDRIVER *pmdi);
S32	AILCALL AIL_quick_play(HAUDIO audio, U32 loop_count);
void	AILCALL AIL_quick_halt(HAUDIO audio);
S32	AILCALL AIL_quick_status(HAUDIO audio);
HAUDIO	AILCALL AIL_quick_load_and_play(char *filename, U32 loop_count, S32 wait_request);
void	AILCALL AIL_quick_set_speed(HAUDIO audio, S32 speed);
void	AILCALL AIL_quick_set_volume(HAUDIO audio, S32 volume, S32 extravol);
HAUDIO	AILCALL AIL_quick_copy(HAUDIO audio);
AILSAMPLECB	AILCALL AIL_register_EOF_callback(HSAMPLE S, AILSAMPLECB callback);
void	AILCALL AIL_release_sequence_handle(HSEQUENCE S);
void	AILCALL AIL_set_sequence_tempo(HSEQUENCE S, S32 tempo, S32 milliseconds);
U32	AILCALL AIL_sequence_status(HSEQUENCE S);
S32	AILCALL AIL_sequence_tempo(HSEQUENCE S);
S32	AILCALL AIL_sequence_volume(HSEQUENCE S);
S32	AILCALL AIL_sequence_loop_count(HSEQUENCE S);
void	AILCALL AIL_set_XMIDI_master_volume(Xmidi *mdi, S32 master_volume);
S32	AILCALL AIL_XMIDI_master_volume(Xmidi *mdi);
HMDIDRIVER	AILCALL AIL_install_MDI_driver_image(void *driver_image, S32 size, IO_PARMS *IO);
void	AILCALL AIL_set_GTL_filename_prefix(char *prefix);
S32	AILCALL AIL_timbre_status(Xmidi *mdi, S32 bank, S32 patch);
S32	AILCALL AIL_install_timbre(Xmidi *mdi, S32 bank, S32 patch);
void	AILCALL AIL_protect_timbre(Xmidi *mdi, S32 bank, S32 patch);
void	AILCALL AIL_unprotect_timbre(Xmidi *mdi, S32 bank, S32 patch);
S32	AILCALL AIL_active_sequence_count(Xmidi *mdi);
S32	AILCALL AIL_controller_value(HSEQUENCE S, S32 channel, S32 controller_num);
S32	AILCALL AIL_channel_notes(HSEQUENCE S, S32 channel);
void	AILCALL AIL_sequence_position(HSEQUENCE S, S32 *beat, S32 *measure);
AILPREFIXCB	AILCALL AIL_register_prefix_callback(HSEQUENCE S, AILPREFIXCB callback);
AILBEATCB	AILCALL AIL_register_beat_callback(HSEQUENCE S, AILBEATCB callback);
AILEVENTCB	AILCALL AIL_register_event_callback(Xmidi *mdi, AILEVENTCB callback);
AILTIMBRECB	AILCALL AIL_register_timbre_callback(Xmidi *mdi, AILTIMBRECB callback);
void	AILCALL AIL_set_sequence_user_data(HSEQUENCE S, U32 index, S32 value);
S32	AILCALL AIL_sequence_user_data(HSEQUENCE S, U32 index);
void	AILCALL AIL_register_ICA_array(HSEQUENCE S, U8 *array);
S32	AILCALL AIL_lock_channel(Xmidi *mdi);
void	AILCALL AIL_release_channel(Xmidi *mdi, S32 channel);
void	AILCALL AIL_map_sequence_channel(HSEQUENCE S, S32 seq_channel, S32 phys_channel);
S32	AILCALL AIL_true_sequence_channel(HSEQUENCE S, S32 channel);
void	AILCALL AIL_send_channel_voice_message(Xmidi *mdi, HSEQUENCE S, S32 status, S32 data_1, S32 data_2);
void	AILCALL AIL_send_sysex_message(Xmidi *mdi, void *buffer);
HSAMPLE	AILCALL AIL_allocate_file_sample(HDIGDRIVER dig, void *file_image, S32 block);
