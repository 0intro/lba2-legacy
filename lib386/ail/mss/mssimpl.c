#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <ail/mss.h>
#include <ail/mssdig.h>
#include <ail/mssmdi.h>
#include <ail/mssdos.h>
#include <ail/mssint.h>

enum
{
	Single = 1,	/* a sample's service_type: its one buffer */
	Double = 2,	/* two buffers in turn */
};

/* mssimpl.asm's _DATA at Ld1b8c, those of the digital side */
static S32	servebusy;	/* digserve in progress */
static S32	diglocked;	/* the digital side's data locked */

/* mssimpl.asm's _BSS at L11fc40, those of the digital side */
static SAMPLE	*serving;	/* the sample digserve merges */
VDI_CALL	servecall;	/* its call of DIG_VSE */
static S32	servecount;	/* the samples left to serve */
static HDIGDRIVER	servedig;	/* the driver digserve serves */
static S32	servehalf;	/* the half the driver plays */
static U32	serveflags;	/* the interrupts' flags DIG_SS_LOCK held */
static S32	serveactive;	/* the samples digserve merged */

/*
 * AIL_API_sample_buffer_info is mssimpl.asm's: the positions and lengths
 * of S's two buffers where asked, and whether it starved.
 */
S32
AIL_API_sample_buffer_info(HSAMPLE S, U32 *pos0, U32 *len0, U32 *pos1, U32 *len1)
{
	if (pos0 != NULL)
		*pos0 = S->pos[0];
	if (pos1 != NULL)
		*pos1 = S->pos[1];
	if (len0 != NULL)
		*len0 = S->len[0];
	if (len1 != NULL)
		*len1 = S->len[1];
	return S->starved;
}

/*
 * AIL_API_digital_configuration is mssimpl.asm's: the hardware's rate,
 * its format and its device's name, where asked.
 */
void
AIL_API_digital_configuration(HDIGDRIVER dig, S32 *rate, S32 *format, char *string)
{
	if (rate != NULL)
		*rate = dig->DMA_rate;
	if (format != NULL)
		*format = dig->hw_format;
	if (string != NULL)
		strcpy(string, (char*)dig->drvr->VHDR->dev_name);
}

/*
 * AIL_API_sample_buffer_ready is mssimpl.asm's: the buffer of S to fill
 * next, 0 or 1, or -1 while S plays both, the first two once they start.
 */
S32
AIL_API_sample_buffer_ready(HSAMPLE S)
{
	U32 cur;

	if (S == NULL)
		return -1;
	if (S->last_buffer == -2) {
		S->done[1] = 0;
		S->last_buffer = -1;
		return 0;
	}
	if (S->last_buffer == -1) {
		S->last_buffer = S->current_buffer;
		return 1;
	}
	cur = S->current_buffer;
	if ((U32)S->last_buffer == cur)
		return -1;
	S->last_buffer = cur;
	return cur ^ 1;
}

/*
 * The scales of n values of an 8-bit sample, from acc on by step, into
 * l, and into r where given, each then times its channel's factor of
 * the pan out of 128.
 */
static void
scale8(S32 *l, S32 *r, U32 acc, U32 step, int n, S32 lf, S32 rf)
{
	S32 t;
	int k;

	for (k = 0; k < n; k++) {
		t = (S32)acc >> 7;
		if (r != NULL) {
			*l++ = (S32)((U32)t * (U32)lf) >> 7;
			*r++ = (S32)((U32)t * (U32)rf) >> 7;
		} else
			*l++ = t;
		acc += step;
	}
}

/*
 * buildscale is mssimpl.asm L8ebd0: S's volume and pan held to 0 to 127,
 * and its scales built of them and the master volume: in 16 bits the
 * factors of each channel out of 128, in 8 bits each byte's value, for
 * both channels where the data or the driver are in stereo, signed or
 * flipped as its flags say.
 */
void
buildscale(SAMPLE *S)
{
	S32 v, pan, lf, rf;
	U32 step, neg;

	if (S->volume > 127)
		S->volume = 127;
	else if (S->volume < 0)
		S->volume = 0;
	if (S->pan > 127)
		S->pan = 127;
	else if (S->pan < 0)
		S->pan = 0;
	v = (S32)((U32)S->volume * (U32)S->driver->master_volume) / 127;
	pan = S->pan;
	if (v < 0)
		v = 0;
	if (v > 127)
		v = 127;
	lf = pantable[127 - pan];
	rf = pantable[pan];
	if (S->format & (DIG_F_16BITS_MASK|DIG_F_ADPCM_MASK)) {
		S->vol_scale[0][0] = lf * v / 127;
		S->vol_scale[1][0] = rf * v / 127;
		return;
	}
	if (v != 0)
		v++;
	step = (U32)v << 8;
	neg = (((U32)v << 17) - (U32)v) << 15;
	if ((S->driver->hw_format & DIG_F_STEREO_MASK) || (S->format & DIG_F_STEREO_MASK)) {
		if (S->flags & DIG_PCM_SIGN) {
			scale8(S->vol_scale[0], S->vol_scale[1], 0, step, 128, lf, rf);
			scale8(S->vol_scale[0] + 128, S->vol_scale[1] + 128, neg, step, 128, lf, rf);
		} else
			scale8(S->vol_scale[0], S->vol_scale[1], neg, step, 256, lf, rf);
	} else if (S->flags & DIG_PCM_SIGN) {
		scale8(S->vol_scale[0], NULL, 0, step, 128, 0, 0);
		scale8(S->vol_scale[0] + 128, NULL, neg, step, 128, 0, 0);
	} else
		scale8(S->vol_scale[0], NULL, neg, step, 256, 0, 0);
}

/*
 * servesample is mssimpl.asm L8eea0: S's buffers merged into the build
 * buffer up to its end, S's loops played, its second buffer taken where
 * it plays two in turn, and once done its callbacks of each block, of
 * each buffer's end and of its end called as many times as they came.
 * FIXED: a callback that takes another off before it is called has the
 * assembly call address 0: the C skips it.
 */
static void
servesample(SAMPLE *S)
{
	S32 dest, sobs, eobs, eoss;
	U32 cur, next, left;

	sobs = 0;
	eobs = 0;
	eoss = 0;
	if (S->status != SMP_PLAYING)
		return;
	dest = 0;
	while (dest < S->driver->build_size) {
		cur = S->current_buffer;
		left = S->len[cur] - S->pos[cur];
		if (S->loop_count != 1 && S->loop_end != -1 && (U32)S->loop_end < S->len[cur])
			left = S->loop_end - S->pos[cur];
		if ((S32)left > 0) {
			if (S->SOB != NULL)
				sobs++;
			dest = mixsample(S, left, dest);
			continue;
		}
		if (S->EOB != NULL)
			eobs++;
		if (S->loop_count != 1) {
			AIL_API_set_sample_position(S, S->loop_start);
			if (S->loop_count != 0)
				S->loop_count--;
			continue;
		}
		if (S->service_type == Double) {
			next = cur ^ 1;
			if (S->done[next] == 0) {
				if (S->len[next] == 0 || S->pos[next] != 0) {
					S->starved = 1;
					break;
				}
				S->current_buffer = next;
				continue;
			}
		}
		S->status = SMP_DONE;
		S->starved = 1;
		if (S->EOS != NULL)
			eoss++;
		break;
	}
	while (sobs-- > 0)
		if (S->SOB != NULL)
			S->SOB(S);
	while (eobs-- > 0)
		if (S->EOB != NULL)
			S->EOB(S);
	while (eoss-- > 0)
		if (S->EOS != NULL)
			S->EOS(S);
}

/*
 * digserve is mssimpl.asm L8e9c0, the service of the half buffers: once
 * the driver plays the other half, the samples playing merged into the
 * build buffer and copied into the half it leaves, the driver told where
 * its format asks, and its playback stopped after three idle halves.
 * Under DIG_SS_LOCK, the interrupts are held throughout. FIXED: a
 * negative count of samples has the assembly serve past its samples:
 * the C takes it as 0.
 */
void
digserve(HDIGDRIVER dig)
{
	S32 q;

	if (servebusy)
		return;
	servebusy = 1;
	servedig = dig;
	if (AIL_preference[DIG_SS_LOCK])
		serveflags = mssdisable();
	if (!servedig->playing)
		goto out;
	servehalf = *servedig->buffer_flag;
	if (servehalf == -1 || servehalf == servedig->last_buffer)
		goto out;
	servedig->last_buffer = servehalf;
	mixclear(servedig);
	serveactive = 0;
	servecount = servedig->n_samples;
	serving = servedig->samples;
	if (servecount < 0)
		servecount = 0;
	for (; servecount != 0; servecount--, serving++)
		if (serving->status == SMP_PLAYING) {
			serveactive++;
			servesample(serving);
		}
	servedig->n_active_samples = serveactive;
	mixcopy(servedig, servehalf ^ 1);
	if (servedig->hw_mode_flags & DIG_BUFFER_SERVICE) {
		servecall.CX = 0;
		servecall.DX = servehalf ^ 1;
		AIL_call_driver(servedig->drvr, DIG_VSE, &servecall, NULL);
	}
	if (servedig->n_active_samples != 0)
		servedig->quiet = 0;
	else {
		q = servedig->quiet++;
		if (q == 2 && servedig->playing) {
			AIL_call_driver(servedig->drvr, DIG_STOP_P_REQ, NULL, NULL);
			servedig->playing = 0;
		}
	}
out:
	if (AIL_preference[DIG_SS_LOCK])
		mssrestore(serveflags);
	servebusy = 0;
}

/* servetimer is the timer of mssimpl.asm L8e9c0, its user the driver */
static void AILCALLBACK
servetimer(U32 user)
{
	digserve((HDIGDRIVER)(uintptr_t)user);
}

/*
 * startplayback is mssimpl.asm L8f010: the driver's playback of its
 * half buffers begun at its rate and in its format, unless it runs.
 * The DOS driver's request held what the stack did in SI and DI, the
 * C's 0.
 */
static void
startplayback(HDIGDRIVER dig)
{
	VDI_CALL in;

	if (dig->playing)
		return;
	memset(&in, 0, sizeof in);
	in.DX = dig->hw_format;
	in.CX = dig->DMA_rate;
	AIL_call_driver(dig->drvr, DIG_START_P_CMD, &in, NULL);
	dig->playing = 1;
}

/* stopplayback is mssimpl.asm L8efe0: the driver's playback stopped, where it ran */
static void
stopplayback(HDIGDRIVER dig)
{
	if (!dig->playing)
		return;
	AIL_call_driver(dig->drvr, DIG_STOP_P_REQ, NULL, NULL);
	dig->playing = 0;
}

/*
 * AIL_API_load_sample_buffer is mssimpl.asm's: S's buffer buff_num set
 * to len bytes at buffer, the data's end where len is 0, and S playing
 * its buffers in turn, unless it played or len is 0.
 */
void
AIL_API_load_sample_buffer(HSAMPLE S, U32 buff_num, void *buffer, U32 len)
{
	if (S == NULL)
		return;
	S->pos[buff_num] = 0;
	S->done[buff_num] = len == 0;
	S->len[buff_num] = len;
	S->start[buff_num] = buffer;
	S->starved = 0;
	if (len == 0 || S->status == SMP_PLAYING)
		return;
	S->status = SMP_PLAYING;
	S->service_type = Double;
	startplayback(S->driver);
}

/*
 * The quotient of a by b, as idiv gives it. FIXED: the assembly's
 * division faults for a b of 0 and where the quotient passes 32 bits:
 * the C gives 0 for the first and the quotient's low 32 bits for the
 * second.
 */
static S32
idiv(S32 a, S32 b)
{
	if (b == 0)
		return 0;
	if (b == -1)
		return (S32)(0u - (U32)a);
	return a / b;
}

/*
 * AIL_API_minimum_sample_buffer_size is mssimpl.asm L8d4e0: the bytes a
 * buffer of a sample of format at playback_rate must hold to fill a
 * half of the driver's, past the resampling's tolerance, 4 more where
 * the hardware's rate is another than 1, 2 or 4 times the sample's, in
 * 256 at once. FIXED: for the formats 4, 6 and past 7, the assembly
 * takes the size of a sample from the EBX its caller left, MSS's
 * tracing flag: the C takes 0.
 */
S32
AIL_API_minimum_sample_buffer_size(HDIGDRIVER dig, S32 playback_rate, S32 format)
{
	static const S32 halfbytes[8] = { 2, 4, 4, 8, 0, 1, 0, 2 };
	S32 b, n, t;
	U32 r, hw;

	b = (U32)format < 8 ? halfbytes[format] : 0;
	n = idiv((S32)((U32)dig->half_buffer_size * (U32)b), (S32)((U32)dig->channels_per_sample * (U32)dig->bytes_per_channel * 2));
	n = idiv((S32)((U32)n * (U32)playback_rate), dig->DMA_rate);
	t = (S32)((U32)AIL_preference[DIG_RESAMPLING_TOLERANCE] * (U32)n);
	r = (U32)n + (U32)(t / 32768);
	hw = dig->DMA_rate;
	if ((U32)playback_rate != hw && (U32)playback_rate*2 != hw && (U32)playback_rate*4 != hw)
		r += 4;
	return (r + 0xff) & ~0xffu;
}

/* AIL_API_digital_master_volume is mssimpl.asm's: the volume of all samples */
S32
AIL_API_digital_master_volume(HDIGDRIVER dig)
{
	return dig->master_volume;
}

/*
 * AIL_API_set_digital_master_volume is mssimpl.asm's: the volume of all
 * samples, each sample's scales built again but the free ones'.
 */
void
AIL_API_set_digital_master_volume(HDIGDRIVER dig, S32 master_volume)
{
	S32 i;

	dig->master_volume = master_volume;
	for (i = 0; i < dig->n_samples; i++)
		if (dig->samples[i].status != SMP_FREE)
			buildscale(&dig->samples[i]);
}

/*
 * AIL_API_sample_user_data is mssimpl.asm's: S's value of number index,
 * 0 for a NULL S. FIXED: an index past 15 has the assembly read past S's
 * values: the C gives 0.
 */
S32
AIL_API_sample_user_data(HSAMPLE S, U32 index)
{
	if (S == NULL)
		return 0;
	if (index < 8)
		return S->user_data[index];
	if (index < 16)
		return S->system_data[index - 8];
	return 0;
}

/*
 * AIL_API_set_sample_user_data is mssimpl.asm's: S's value of number
 * index, those past 7 its system's. FIXED: an index past 15 has the
 * assembly write past S's values: the C leaves them.
 */
void
AIL_API_set_sample_user_data(HSAMPLE S, U32 index, S32 value)
{
	if (S == NULL)
		return;
	if (index < 8)
		S->user_data[index] = value;
	else if (index < 16)
		S->system_data[index - 8] = value;
}

/* AIL_API_register_EOS_callback is mssimpl.asm's: S's callback at its end, the old one given */
AILSAMPLECB
AIL_API_register_EOS_callback(HSAMPLE S, AILSAMPLECB EOS)
{
	AILSAMPLECB old;

	if (S == NULL)
		return NULL;
	old = S->EOS;
	S->EOS = EOS;
	return old;
}

/* AIL_API_register_EOB_callback is mssimpl.asm's: S's callback at each buffer's end */
AILSAMPLECB
AIL_API_register_EOB_callback(HSAMPLE S, AILSAMPLECB EOB)
{
	AILSAMPLECB old;

	if (S == NULL)
		return NULL;
	old = S->EOB;
	S->EOB = EOB;
	return old;
}

/* AIL_API_register_SOB_callback is mssimpl.asm's: S's callback at each block merged */
AILSAMPLECB
AIL_API_register_SOB_callback(HSAMPLE S, AILSAMPLECB SOB)
{
	AILSAMPLECB old;

	if (S == NULL)
		return NULL;
	old = S->SOB;
	S->SOB = SOB;
	return old;
}

/*
 * AIL_API_end_sample is mssimpl.asm's: S done where it was taken, its
 * buffer's and its own end called back.
 */
void
AIL_API_end_sample(HSAMPLE S)
{
	if (S == NULL || S->status == SMP_FREE || S->status == SMP_DONE)
		return;
	S->status = SMP_DONE;
	S->starved = 1;
	if (S->EOB != NULL)
		S->EOB(S);
	if (S->EOS != NULL)
		S->EOS(S);
}

/* AIL_API_resume_sample is mssimpl.asm's: S playing again where it was stopped */
void
AIL_API_resume_sample(HSAMPLE S)
{
	if (S == NULL || S->status != SMP_STOPPED)
		return;
	S->status = SMP_PLAYING;
	startplayback(S->driver);
}

/* AIL_API_stop_sample is mssimpl.asm's: S stopped where it played */
void
AIL_API_stop_sample(HSAMPLE S)
{
	if (S != NULL && S->status == SMP_PLAYING)
		S->status = SMP_STOPPED;
}

/*
 * AIL_API_start_sample is mssimpl.asm's: S playing its buffer from its
 * start, where S is taken and its buffer holds data.
 */
void
AIL_API_start_sample(HSAMPLE S)
{
	U32 cur;

	if (S == NULL || S->status == SMP_FREE)
		return;
	cur = S->current_buffer;
	if (S->len[cur] == 0 || S->start[cur] == NULL)
		return;
	S->pos[cur] = 0;
	S->service_type = Single;
	S->status = SMP_PLAYING;
	startplayback(S->driver);
}

/* AIL_API_set_sample_loop_block is mssimpl.asm's: the part of S its loops play */
void
AIL_API_set_sample_loop_block(HSAMPLE S, S32 loop_start_offset, S32 loop_end_offset)
{
	if (S == NULL)
		return;
	S->loop_start = loop_start_offset;
	S->loop_end = loop_end_offset;
}

/* AIL_API_set_sample_loop_count is mssimpl.asm's: S's plays, 0 for ever */
void
AIL_API_set_sample_loop_count(HSAMPLE S, S32 loop_count)
{
	if (S != NULL)
		S->loop_count = loop_count;
}

/* AIL_API_sample_loop_count is mssimpl.asm's: S's plays left, -1 for a NULL S */
S32
AIL_API_sample_loop_count(HSAMPLE S)
{
	if (S == NULL)
		return -1;
	return S->loop_count;
}

/*
 * AIL_API_set_sample_position is mssimpl.asm's: S's buffer's position,
 * in IMA ADPCM the number of the block nearest it, a block to decode
 * first, MSS's own fault. FIXED: a block of 0 bytes has the assembly's
 * division fault: the C takes block 0.
 */
void
AIL_API_set_sample_position(HSAMPLE S, U32 pos)
{
	U32 half;

	if (S == NULL)
		return;
	if (S->format & DIG_F_ADPCM_MASK) {
		half = (U32)((S32)S->adpcm.blocksize / 2);
		pos = S->adpcm.blocksize == 0 ? 0 : (half + pos) / S->adpcm.blocksize;
		S->adpcm.blockleft = 0;
		S->adpcm.offset = (S->format & DIG_F_STEREO_MASK) ? 32 : 16;
	}
	S->pos[S->current_buffer] = pos;
}

/* AIL_API_sample_position is mssimpl.asm's: S's buffer's position, 0 for a NULL S */
U32
AIL_API_sample_position(HSAMPLE S)
{
	if (S == NULL)
		return 0;
	return S->pos[S->current_buffer];
}

/* AIL_API_set_sample_pan is mssimpl.asm's: S's pan, its scales built again where it changes */
void
AIL_API_set_sample_pan(HSAMPLE S, S32 pan)
{
	if (S == NULL || pan == S->pan)
		return;
	S->pan = pan;
	buildscale(S);
}

/* AIL_API_sample_pan is mssimpl.asm's: S's pan, 0 for a NULL S */
S32
AIL_API_sample_pan(HSAMPLE S)
{
	if (S == NULL)
		return 0;
	return S->pan;
}

/* AIL_API_set_sample_volume is mssimpl.asm's: S's volume, its scales built again where it changes */
void
AIL_API_set_sample_volume(HSAMPLE S, S32 volume)
{
	if (S == NULL || volume == S->volume)
		return;
	S->volume = volume;
	buildscale(S);
}

/* AIL_API_sample_volume is mssimpl.asm's: S's volume, 0 for a NULL S */
S32
AIL_API_sample_volume(HSAMPLE S)
{
	if (S == NULL)
		return 0;
	return S->volume;
}

/* AIL_API_set_sample_playback_rate is mssimpl.asm's: S's rate in hertz */
void
AIL_API_set_sample_playback_rate(HSAMPLE S, S32 playback_rate)
{
	if (S != NULL)
		S->playback_rate = playback_rate;
}

/* AIL_API_sample_playback_rate is mssimpl.asm's: S's rate, 0 for a NULL S */
S32
AIL_API_sample_playback_rate(HSAMPLE S)
{
	if (S == NULL)
		return 0;
	return S->playback_rate;
}

/*
 * AIL_API_set_sample_type is mssimpl.asm's: S's format and flags, a
 * group of IMA ADPCM to decode first, its scales built again, where
 * either changes.
 */
void
AIL_API_set_sample_type(HSAMPLE S, S32 format, U32 flags)
{
	if (S == NULL || (format == S->format && flags == S->flags))
		return;
	S->format = format;
	S->flags = flags;
	if (format & DIG_F_ADPCM_MASK)
		S->adpcm.offset = (format & DIG_F_STEREO_MASK) ? 32 : 16;
	buildscale(S);
}

/* AIL_API_set_sample_address is mssimpl.asm's: S's data, len bytes at start, its one buffer */
void
AIL_API_set_sample_address(HSAMPLE S, void *start, U32 len)
{
	if (S == NULL)
		return;
	S->start[1] = NULL;
	S->len[1] = 0;
	S->start[0] = start;
	S->len[0] = len;
}

/* AIL_API_set_sample_adpcm_block_size is mssimpl.asm's: the bytes of S's blocks */
void
AIL_API_set_sample_adpcm_block_size(HSAMPLE S, U32 blocksize)
{
	if (S != NULL)
		S->adpcm.blocksize = blocksize;
}

/* AIL_API_sample_status is mssimpl.asm's: S's status, 0 for a NULL S */
U32
AIL_API_sample_status(HSAMPLE S)
{
	if (S == NULL)
		return 0;
	return S->status;
}

/*
 * AIL_API_init_sample is mssimpl.asm's: S done, its buffers empty, a one-shot
 * of 8 bits in mono at 11025 hertz, at the default volume, in the middle
 * where the driver plays in stereo and on the left otherwise.
 */
void
AIL_API_init_sample(HSAMPLE S)
{
	if (S == NULL)
		return;
	S->status = SMP_DONE;
	S->start[0] = NULL;
	S->len[0] = 0;
	S->pos[0] = 0;
	S->done[0] = 0;
	S->start[1] = NULL;
	S->len[1] = 0;
	S->pos[1] = 0;
	S->done[1] = 1;
	S->current_buffer = 0;
	S->last_buffer = -2;
	S->starved = 1;
	S->loop_count = 1;
	S->loop_start = 0;
	S->loop_end = -1;
	S->format = DIG_F_MONO_8;
	S->flags = 0;
	S->playback_rate = 11025;
	S->adpcm.blocksize = 256;
	S->adpcm.blockleft = 0;
	S->volume = AIL_preference[DIG_DEFAULT_VOLUME];
	S->adpcm.offset = 16;
	S->pan = (S->driver->hw_format & DIG_F_STEREO_MASK) ? 64 : 0;
	S->SOB = NULL;
	S->EOB = NULL;
	S->EOS = NULL;
	S->service_type = Single;
	buildscale(S);
}

/* AIL_API_release_sample_handle is mssimpl.asm's: S free */
void
AIL_API_release_sample_handle(HSAMPLE S)
{
	if (S != NULL)
		S->status = SMP_FREE;
}

/*
 * AIL_API_allocate_sample_handle is mssimpl.asm's: the driver's first
 * free sample, initialized, or NULL and the error set. A negative count
 * of samples has it take the first.
 */
HSAMPLE
AIL_API_allocate_sample_handle(HDIGDRIVER dig)
{
	HSAMPLE S;
	S32 i;

	AIL_lock();
	for (i = 0; i < dig->n_samples; i++)
		if (dig->samples[i].status == SMP_FREE)
			break;
	if (i == dig->n_samples) {
		strcpy(AIL_error, "Out of sample handles\n");
		AIL_unlock();
		return NULL;
	}
	S = &dig->samples[i];
	AIL_init_sample(S);
	AIL_unlock();
	return S;
}

/* AIL_API_active_sample_count is mssimpl.asm's: the driver's samples playing */
S32
AIL_API_active_sample_count(HDIGDRIVER dig)
{
	S32 i, n;

	n = 0;
	for (i = 0; i < dig->n_samples; i++)
		if (dig->samples[i].status == SMP_PLAYING)
			n++;
	return n;
}

/* AIL_API_uninstall_DIG_driver is mssimpl.asm's: the driver uninstalled */
void
AIL_API_uninstall_DIG_driver(HDIGDRIVER dig)
{
	AIL_uninstall_driver(dig->drvr);
}

/* diglock is mssimpl.asm L8f060: the digital side's data locked, the mixer's too */
static void
diglock(void)
{
	if (diglocked)
		return;
	AIL_vmm_lock((void*)pantable, 128);
	AIL_vmm_lock(&servebusy, 4);
	AIL_vmm_lock(&servedig, 4);
	AIL_vmm_lock(&servecall, sizeof servecall);
	AIL_vmm_lock(&serveflags, 4);
	AIL_vmm_lock(&serveactive, 4);
	AIL_vmm_lock(&servecount, 4);
	AIL_vmm_lock(&servehalf, 4);
	AIL_vmm_lock(&serving, 4);
	mixlock();
	diglocked = 1;
}

/* digunlock is mssimpl.asm L8d260, dead code in MSS: that data unlocked */
void
digunlock(void)
{
	if (!diglocked)
		return;
	AIL_vmm_unlock((void*)pantable, 128);
	AIL_vmm_unlock(&servebusy, 4);
	AIL_vmm_unlock(&servedig, 4);
	AIL_vmm_unlock(&servecall, sizeof servecall);
	AIL_vmm_unlock(&serveflags, 4);
	AIL_vmm_unlock(&serveactive, 4);
	AIL_vmm_unlock(&servecount, 4);
	AIL_vmm_unlock(&servehalf, 4);
	AIL_vmm_unlock(&serving, 4);
	diglocked = 0;
}

/*
 * verifyio is mssimpl.asm L8e440: whether the device is at IO, its
 * parameters below 0 the driver's first configuration's, which go to
 * the driver's header, asked with the DMA channels the preference
 * allows. The DOS driver's request held what the stack did in CX, SI
 * and DI, the C's 0.
 */
static S32
verifyio(HDIGDRIVER dig, IO_PARMS *IO)
{
	IO_PARMS io, *d;
	VDI_CALL in;
	VDI_HDR *h;
	int k;

	io = *IO;
	h = dig->drvr->VHDR;
	if (h->num_IO_configurations > 0) {
		d = linearof(h->common_IO_configurations);
		if (io.IO < 0)
			io.IO = d->IO;
		if (io.IRQ < 0)
			io.IRQ = d->IRQ;
		if (io.DMA_8_bit < 0)
			io.DMA_8_bit = d->DMA_8_bit;
		if (io.DMA_16_bit < 0)
			io.DMA_16_bit = d->DMA_16_bit;
		for (k = 0; k < 4; k++)
			if (io.IO_reserved[k] < 0)
				io.IO_reserved[k] = d->IO_reserved[k];
	}
	h->IO = io;
	memset(&in, 0, sizeof in);
	in.DX = AIL_preference[DIG_ALLOW_16_BIT_DMA] ? 3 : 1;
	return AIL_call_driver(dig->drvr, DRV_VERIFY_IO, &in, NULL);
}

/* the formats tried in turn, by the preferences DIG_USE_STEREO and DIG_USE_16_BITS */
static const S32	formats[4][4] = {
	{ DIG_F_MONO_8, DIG_F_MONO_16, DIG_F_STEREO_8, DIG_F_STEREO_16 },
	{ DIG_F_MONO_16, DIG_F_MONO_8, DIG_F_STEREO_16, DIG_F_STEREO_8 },
	{ DIG_F_STEREO_8, DIG_F_STEREO_16, DIG_F_MONO_8, DIG_F_MONO_16 },
	{ DIG_F_STEREO_16, DIG_F_STEREO_8, DIG_F_MONO_16, DIG_F_MONO_8 },
};

/*
 * digconfig is mssimpl.asm L8e560: the hardware's format, the first the
 * driver plays in the preferences' order, its rate, the driver's least,
 * nominal or most, or of those the nearest DIG_HARDWARE_SAMPLE_RATE, and
 * its half buffers, of DIG_LATENCY's length in a power of two within the
 * driver's and DIG_DMA_RESERVE's bounds, written in the driver's state,
 * the samples held and the playback stopped meanwhile. It gives 0, the
 * error set, where VDM's half buffers are too small. On DOS the half
 * buffers' addresses were real-mode ones, the C's are DMA_buf's. FIXED:
 * preferences past 1 leave the assembly's order of formats as its stack
 * held it, a driver that plays other formats alone its format as its
 * memory held it, and a reserve below 16 bytes its half buffers'
 * size as EBX held it: the C takes the first order, the first format of
 * the order and the latency's size.
 */
static S32
digconfig(HDIGDRIVER dig)
{
	const S32 *order;
	DIG_MODE *m;
	S32 wasplaying, sel, rate, pref, best, d, minbuf, maxbuf, p, pick;
	S32 rates[3];
	U8 *base;
	int i;

	wasplaying = dig->playing;
	if (wasplaying) {
		for (i = 0; i < dig->n_samples; i++) {
			dig->samples[i].system_data[7] = dig->samples[i].status;
			if (dig->samples[i].status == SMP_PLAYING)
				dig->samples[i].status = SMP_STOPPED;
		}
		stopplayback(dig);
		mixclear(dig);
		mixcopy(dig, 0);
		mixcopy(dig, 1);
	}
	sel = AIL_preference[DIG_USE_STEREO]*2 | AIL_preference[DIG_USE_16_BITS];
	order = formats[(U32)sel <= 3 ? sel : 0];
	dig->hw_format = order[0];
	for (i = 0; i < 4; i++)
		if (dig->DDT->format_supported[order[i]]) {
			dig->hw_format = order[i];
			break;
		}
	m = &dig->DDT->format_data[dig->hw_format];
	dig->hw_mode_flags = m->flags;
	pref = AIL_preference[DIG_HARDWARE_SAMPLE_RATE];
	switch ((U32)pref) {
	case 0:
		rate = m->min_sample_rate;
		break;
	case 1:
		rate = m->nom_sample_rate;
		break;
	case 2:
		rate = m->max_sample_rate;
		break;
	default:
		rates[0] = m->min_sample_rate;
		rates[1] = m->nom_sample_rate;
		rates[2] = m->max_sample_rate;
		best = 0x7fffffff;
		pick = 0;
		for (i = 0; i < 3; i++) {
			d = (S32)((U32)pref - (U32)rates[i]);
			if (d < 0)
				d = (S32)(0u - (U32)d);
			if (d <= best) {
				best = d;
				pick = i;
			}
		}
		rate = rates[pick];
		break;
	}
	dig->DMA_rate = rate;
	dig->channels_per_sample = (dig->hw_format & DIG_F_STEREO_MASK) ? 2 : 1;
	dig->bytes_per_channel = (dig->hw_format & DIG_F_16BITS_MASK) ? 2 : 1;
	dig->half_buffer_size = (S32)((U32)idiv((S32)((U32)rate * (U32)AIL_preference[DIG_LATENCY]), 1000)
		* (U32)dig->bytes_per_channel * (U32)dig->channels_per_sample);
	minbuf = m->min_DMA_half_buffer_size;
	maxbuf = m->max_DMA_half_buffer_size;
	if (AIL_preference[AIL_ALLOW_VDM_EXECUTION]) {
		if (maxbuf > 0x800)
			maxbuf = 0x800;
		if (minbuf > 0x800) {
			strcpy(AIL_error, "Minimum DMA buffer size too large for VDM\n");
			return 0;
		}
	}
	best = 0x7fffffff;
	pick = dig->half_buffer_size;
	for (p = 8; p <= AIL_preference[DIG_DMA_RESERVE] / 2; p *= 2) {
		d = (S32)((U32)p - (U32)dig->half_buffer_size);
		if (d < 0)
			d = (S32)(0u - (U32)d);
		if (d <= best) {
			best = d;
			pick = p;
		}
	}
	dig->half_buffer_size = pick;
	if (pick < minbuf)
		dig->half_buffer_size = minbuf;
	if (maxbuf < dig->half_buffer_size)
		dig->half_buffer_size = maxbuf;
	base = dig->DMA_buf;
	if (AIL_preference[AIL_ALLOW_VDM_EXECUTION])
		base = (U8*)(((uintptr_t)base + 0xfff) & ~(uintptr_t)0xfff);
	dig->DST->DMA_buffer_A = base;
	dig->DST->DMA_buffer_B = base + dig->half_buffer_size;
	dig->DMA[0] = dig->DST->DMA_buffer_A;
	dig->DMA[1] = dig->DST->DMA_buffer_B;
	if (wasplaying) {
		for (i = 0; i < dig->n_samples; i++)
			dig->samples[i].status = dig->samples[i].system_data[7];
		mixclear(dig);
		mixcopy(dig, 0);
		mixcopy(dig, 1);
		startplayback(dig);
	}
	return 1;
}

/*
 * digdestroy is mssimpl.asm L8e3a0, the driver's destructor: its
 * playback stopped and its half buffers silenced, its service ended, its
 * memory freed.
 */
static void
digdestroy(void *descriptor)
{
	HDIGDRIVER dig;

	dig = descriptor;
	if (dig->playing) {
		AIL_call_driver(dig->drvr, DIG_STOP_P_REQ, NULL, NULL);
		dig->playing = 0;
		mixclear(dig);
		mixcopy(dig, 0);
		mixcopy(dig, 1);
		AIL_delay(10);
	}
	AIL_release_timer_handle(dig->timer);
	mssdosfree(dig->DMA_buf, dig->DMA_seg, dig->DMA_sel);
	AIL_mem_free_lock(dig->samples);
	AIL_mem_free_lock(dig->build_buffer);
	AIL_mem_free_lock(dig);
}

/* The device the driver set up at hdr.IO let go, as diginit's failures do. */
static void
devicedone(Aildriver *drvr)
{
	if (drvr->PM_ISR != -1)
		AIL_restore_USE16_ISR(drvr->PM_ISR);
	AIL_call_driver(drvr, DRV_SHUTDOWN_DEV, NULL, NULL);
	drvr->initialized = 0;
}

/*
 * diginit is mssimpl.asm L8dd60: the digital driver over drvr, its
 * device found at IO, at the environment's parameters or at those the
 * driver lists, its half buffers configured, its samples made and its
 * service begun, or NULL and the error set. The DOS driver gave its
 * tables in DRV_GET_INFO's registers, the port's in its image, and on
 * DOS the half buffers took memory within one 64K page.
 */
static HDIGDRIVER
diginit(Aildriver *drvr, IO_PARMS *IO)
{
	HDIGDRIVER dig;
	Digdriver *d;
	VDI_CALL out;
	IO_PARMS io, *env, *cfg;
	S32 found, reserve, i;
	U32 lo, hi, seg, sel;
	void *buf;

	diglock();
	dig = AIL_mem_alloc_lock(sizeof *dig);
	if (dig == NULL) {
		strcpy(AIL_error, "Could not allocate memory for driver\n");
		return NULL;
	}
	memcpy(dig->tag, "HDIG", 4);
	dig->drvr = drvr;
	if (drvr->type != 0) {
		strcpy(AIL_error, ".DIG driver required\n");
		AIL_mem_free_lock(dig);
		return NULL;
	}
	AIL_call_driver(drvr, DRV_GET_INFO, NULL, &out);
	d = drvr->buf;
	dig->DDT = d->ddt;
	dig->DST = d->dst;
	dig->buffer_flag = &dig->DST->active_buffer;
	dig->last_buffer = -1;
	dig->master_volume = 127;
	dig->playing = 0;
	dig->quiet = 0;
	dig->n_active_samples = 0;
	memset(&digio, 0xff, sizeof digio);
	found = 0;
	if (IO != NULL) {
		digio = *IO;
		if (verifyio(dig, IO)) {
			found = 1;
			io = *IO;
		}
	}
	if (!found) {
		env = AIL_get_IO_environment(dig->drvr);
		if (env != NULL) {
			digio = *env;
			if (verifyio(dig, env)) {
				found = 1;
				io = *env;
			}
		}
	}
	if (!found && AIL_preference[AIL_SCAN_FOR_HARDWARE] == 1)
		for (i = 0; i < dig->drvr->VHDR->num_IO_configurations; i++) {
			cfg = (IO_PARMS*)linearof(dig->drvr->VHDR->common_IO_configurations) + i;
			if (i == 0)
				digio = *cfg;
			if (verifyio(dig, cfg)) {
				found = 1;
				io = *cfg;
				break;
			}
		}
	if (!found) {
		strcpy(AIL_error, "Digital sound hardware not found\n");
		AIL_mem_free_lock(dig);
		return NULL;
	}
	digio = io;
	reserve = AIL_preference[AIL_ALLOW_VDM_EXECUTION] ? 0x2000 : AIL_preference[DIG_DMA_RESERVE];
	dig->DMA_buf = NULL;
	do {
		if (!mssdosalloc((S32)((U32)reserve + 15) / 16, &buf, &seg, &sel)) {
			strcpy(AIL_error, "Could not allocate DMA buffers\n");
			AIL_mem_free_lock(dig);
			return NULL;
		}
		if (dig->DMA_buf != NULL)
			mssdosfree(dig->DMA_buf, dig->DMA_seg, dig->DMA_sel);
		dig->DMA_seg = seg;
		dig->DMA_sel = sel;
		dig->DMA_buf = buf;
		lo = (seg >> 12) & 0xf0000;
		hi = ((seg >> 12) + reserve - 1) & 0xf0000;
	} while (lo != hi);
	if (!digconfig(dig)) {
		mssdosfree(dig->DMA_buf, dig->DMA_seg, dig->DMA_sel);
		AIL_mem_free_lock(dig);
		return NULL;
	}
	AIL_call_driver(dig->drvr, DRV_INIT_DEV, NULL, NULL);
	dig->drvr->initialized = 1;
	dig->samples_per_buffer = idiv(dig->half_buffer_size, (S32)((U32)dig->channels_per_sample * (U32)dig->bytes_per_channel));
	dig->channels_per_buffer = idiv(dig->half_buffer_size, dig->bytes_per_channel);
	dig->build_size = (S32)((U32)dig->channels_per_buffer << 2);
	dig->build_buffer = AIL_mem_alloc_lock(dig->build_size);
	if (dig->build_buffer == NULL) {
		strcpy(AIL_error, "Could not allocate build buffer\n");
		devicedone(drvr);
		mssdosfree(dig->DMA_buf, dig->DMA_seg, dig->DMA_sel);
		AIL_mem_free_lock(dig);
		return NULL;
	}
	dig->n_samples = AIL_preference[DIG_MIXER_CHANNELS];
	dig->samples = AIL_mem_alloc_lock(dig->n_samples * sizeof(SAMPLE));
	if (dig->samples == NULL) {
		strcpy(AIL_error, "Could not allocate SAMPLE structures\n");
		devicedone(drvr);
		mssdosfree(dig->DMA_buf, dig->DMA_seg, dig->DMA_sel);
		AIL_mem_free_lock(dig->build_buffer);
		AIL_mem_free_lock(dig);
		return NULL;
	}
	for (i = 0; i < dig->n_samples; i++) {
		memcpy(dig->samples[i].tag, "HSAM", 4);
		dig->samples[i].status = SMP_FREE;
		dig->samples[i].driver = dig;
	}
	dig->timer = AIL_register_timer(servetimer);
	if (dig->timer == -1) {
		strcpy(AIL_error, "Out of timer handles\n");
		devicedone(drvr);
		mssdosfree(dig->DMA_buf, dig->DMA_seg, dig->DMA_sel);
		AIL_mem_free_lock(dig->samples);
		AIL_mem_free_lock(dig->build_buffer);
		AIL_mem_free_lock(dig);
		return NULL;
	}
	AIL_set_timer_user(dig->timer, (U32)(uintptr_t)dig);
	AIL_set_timer_frequency(dig->timer, AIL_preference[DIG_SERVICE_RATE]);
	AIL_start_timer(dig->timer);
	dig->drvr->destructor = digdestroy;
	dig->drvr->descriptor = dig;
	mixclear(dig);
	mixcopy(dig, 0);
	mixcopy(dig, 1);
	return dig;
}

/*
 * AIL_API_install_DIG_INI is mssimpl.asm's: the driver DIG.INI names
 * installed at its I/O in *dig. It gives AIL_INIT_SUCCESS,
 * AIL_NO_INI_FILE, or 2 where the driver failed.
 */
S32
AIL_API_install_DIG_INI(HDIGDRIVER *dig)
{
	AIL_INI ini;

	if (!AIL_API_read_INI(&ini, "DIG.INI")) {
		strcpy(AIL_error, "Unable to open file DIG.INI\n");
		return AIL_NO_INI_FILE;
	}
	*dig = AIL_install_DIG_driver_file(ini.driver_name, &ini.IO);
	if (*dig == NULL)
		return 2;
	return AIL_INIT_SUCCESS;
}

/*
 * AIL_API_install_DIG_driver_image is mssimpl.asm's: the driver of the
 * image installed at IO, or NULL.
 */
HDIGDRIVER
AIL_API_install_DIG_driver_image(void *driver_image, S32 size, IO_PARMS *IO)
{
	Aildriver *drvr;
	HDIGDRIVER dig;

	drvr = AIL_install_driver(driver_image, size);
	if (drvr == NULL)
		return NULL;
	dig = diginit(drvr, IO);
	if (dig == NULL)
		AIL_uninstall_driver(drvr);
	return dig;
}

/*
 * AIL_API_install_DIG_driver_file is mssimpl.asm's: the driver of the
 * file, in the current directory or the driver directory, installed at
 * IO, or NULL and the error set. FIXED: a path past 255 characters runs
 * the assembly's copy past its buffer: the C cuts it.
 */
HDIGDRIVER
AIL_API_install_DIG_driver_file(char *filename, IO_PARMS *IO)
{
	char path[256];
	U8 *image;
	Aildriver *drvr;
	HDIGDRIVER dig;

	image = AIL_file_read(filename, (void*)-1);
	if (image == NULL) {
		if (AIL_driverdir[0] == '\0') {
			strcpy(AIL_error, "Driver file not found\n");
			return NULL;
		}
		snprintf(path, sizeof path, "%s%s", AIL_driverdir, filename);
		image = AIL_file_read(path, (void*)-1);
		if (image == NULL) {
			strcpy(AIL_error, "Driver file not found\n");
			return NULL;
		}
	}
	drvr = AIL_install_driver(image + 4, *(U32*)image);
	AIL_mem_free_lock(image);
	if (drvr == NULL)
		return NULL;
	dig = diginit(drvr, IO);
	if (dig == NULL)
		AIL_uninstall_driver(drvr);
	return dig;
}

/* the little-endian words and longs of a file */
static U32
u16at(U8 *p)
{
	return p[0] | p[1]<<8;
}

static U32
u32at(U8 *p)
{
	return p[0] | p[1]<<8 | p[2]<<16 | (U32)p[3]<<24;
}

/* the RIFF chunk after the one at p, its size rounded up to a word */
static U8*
nextchunk(U8 *p)
{
	U32 n;

	n = u32at(p + 4);
	return p + 8 + n + (n & 1);
}

/*
 * wavfile is mssimpl.asm L8f4b0: S set to play the WAV file at f, from
 * its chunks "fmt " and "data": mono or stereo, in 8 bits unsigned, 16
 * signed or IMA ADPCM of 4, its rate, its block's bytes and its data.
 */
static void
wavfile(U8 *f, HSAMPLE S)
{
	U8 *fmt, *data;
	S32 format, flags;
	U32 bits;

	format = 0;
	for (fmt = f + 12; !samename((char*)fmt, "fmt ", 4); fmt = nextchunk(fmt))
		;
	flags = 0;
	if (u16at(fmt + 10) == 2)
		format = DIG_F_STEREO_8;
	bits = u16at(fmt + 22);
	if (bits == 4)
		format |= DIG_F_ADPCM_MASK;
	if (bits == 4 || bits == 16) {
		format |= DIG_F_16BITS_MASK;
		flags = DIG_PCM_SIGN;
	}
	AIL_set_sample_type(S, format, flags);
	AIL_set_sample_playback_rate(S, (S32)u32at(fmt + 12));
	for (data = f + 12; !samename((char*)data, "data", 4); data = nextchunk(data))
		;
	if (format & DIG_F_ADPCM_MASK)
		AIL_set_sample_adpcm_block_size(S, (U32)(S16)u16at(fmt + 20));
	AIL_set_sample_address(S, data + 8, u32at(data + 4));
}

/* voclen is mssimpl.asm L8f910: the bytes of a VOC block's data after its header of 4 */
static U32
voclen(U8 *b)
{
	return u32at(b) >> 8;
}

/*
 * vocend is mssimpl.asm L8f8d0: a VOC file played to its end, its
 * callback called, the sample released where MSS allocated it, and
 * marked so.
 */
static void
vocend(HSAMPLE S)
{
	if (S->system_data[0] != 0)
		((AILSAMPLECB)(uintptr_t)(U32)S->system_data[0])(S);
	if (S->system_data[6] > 0)
		AIL_release_sample_handle(S);
	S->system_data[6] = -1;
}

/*
 * vocblocks is mssimpl.asm L8f658: the blocks of the VOC file from
 * system_data[1] read up to the next of sound S plays, which S is set
 * to and, where start is set, started, system_data[1] left on the block
 * after it. A marker sets system_data[5] where it is the block
 * system_data[4] asks for, -1 for all, and a block of sound plays where
 * system_data[5] is set. The repeats loop through system_data[2] and
 * [3]. The file's terminator ends the sample.
 */
static void
vocblocks(HSAMPLE S, S32 start)
{
	U8 *b;
	S32 n, done;

	done = 0;
	do {
		b = (U8*)(uintptr_t)(U32)S->system_data[1];
		switch (b[0]) {
		case 0:
			vocend(S);
			return;
		case 1:
			if (S->system_data[5] == 0)
				break;
			AIL_set_sample_address(S, b + 6, voclen(b) - 2);
			AIL_set_sample_playback_rate(S, 1000000 / (256 - b[4]));
			AIL_set_sample_type(S, DIG_F_MONO_8, 0);
			if (start)
				AIL_start_sample(S);
			done = 1;
			break;
		case 4:
			if (S->system_data[4] == -1)
				break;
			S->system_data[5] = (S16)u16at(b + 4) == S->system_data[4];
			break;
		case 6:
			S->system_data[2] = (S32)(uintptr_t)b;
			S->system_data[3] = u16at(b + 4);
			break;
		case 7:
			n = S->system_data[3];
			if (n != 0xffff) {
				S->system_data[3] = n - 1;
				if (n == 0)
					break;
			}
			b = (U8*)(uintptr_t)(U32)S->system_data[2];
			break;
		case 8:
			if (S->system_data[5] == 0)
				break;
			if (b[7] != 0) {
				AIL_set_sample_type(S, DIG_F_STEREO_8, 0);
				AIL_set_sample_playback_rate(S, 128000000 / (65536 - u16at(b + 4)));
			} else {
				AIL_set_sample_type(S, DIG_F_MONO_8, 0);
				AIL_set_sample_playback_rate(S, 256000000 / (65536 - u16at(b + 4)));
			}
			b += voclen(b) + 4;
			AIL_set_sample_address(S, b + 6, voclen(b) - 2);
			if (start)
				AIL_start_sample(S);
			done = 1;
			break;
		case 9:
			if (S->system_data[5] == 0)
				break;
			AIL_set_sample_address(S, b + 16, voclen(b) - 12);
			AIL_set_sample_playback_rate(S, (S32)u32at(b + 4));
			if (b[9] == 1 && u16at(b + 10) == 0)
				AIL_set_sample_type(S, DIG_F_MONO_8, 0);
			else if (b[9] == 2 && u16at(b + 10) == 0)
				AIL_set_sample_type(S, DIG_F_STEREO_8, 0);
			else if (b[9] == 1 && u16at(b + 10) == 4)
				AIL_set_sample_type(S, DIG_F_MONO_16, DIG_PCM_SIGN);
			else if (b[9] == 2 && u16at(b + 10) == 4)
				AIL_set_sample_type(S, DIG_F_STEREO_16, DIG_PCM_SIGN);
			if (start)
				AIL_start_sample(S);
			done = 1;
			break;
		}
		S->system_data[1] = (S32)(uintptr_t)(b + voclen(b) + 4);
	} while (!done);
}

/*
 * AIL_API_set_sample_file is mssimpl.asm's: S set to play the WAV or
 * VOC file at file_image, in a VOC file the block of the marker block,
 * or all for -1: 1, or 0 and the error set.
 */
S32
AIL_API_set_sample_file(HSAMPLE S, void *file_image, S32 block)
{
	U8 *f;

	f = file_image;
	if (f == NULL)
		return 0;
	if (samename((char*)f, "Creative", 8)) {
		S->system_data[1] = (S32)(uintptr_t)(f + u16at(f + 20));
		S->system_data[4] = block;
		S->system_data[5] = block == -1;
		S->system_data[6] = 0;
		vocblocks(S, 0);
	} else if (samename((char*)f + 8, "WAVE", 4)) {
		S->system_data[6] = 0;
		wavfile(f, S);
	} else {
		strcpy(AIL_error, "Unrecognized digital audio file type\n");
		return 0;
	}
	if (S->system_data[6] == -1) {
		strcpy(AIL_error, "Invalid or missing data block\n");
		return 0;
	}
	return 1;
}

/* mssimpl.asm's _DATA at Ld1b94, the file samples' */
static S32	filelocked;	/* their code locked, on DOS */

/*
 * filelock is mssimpl.asm L8f920, which AIL_API_allocate_file_sample
 * inlines: the file samples' code locked, on DOS.
 */
static void
filelock(void)
{
	if (!filelocked)
		filelocked = 1;
}

/* fileunlock is mssimpl.asm L8f120, dead code in MSS: that code unlocked */
void
fileunlock(void)
{
	if (filelocked)
		filelocked = 0;
}

/*
 * AIL_API_register_EOF_callback is mssimpl.asm's: S's callback at the
 * end of its file, the old one given, NULL for a NULL S.
 */
AILSAMPLECB
AIL_API_register_EOF_callback(HSAMPLE S, AILSAMPLECB callback)
{
	AILSAMPLECB old;

	if (S == NULL)
		return NULL;
	old = (AILSAMPLECB)(uintptr_t)(U32)S->system_data[0];
	S->system_data[0] = (S32)(uintptr_t)callback;
	return old;
}

/*
 * wavend is mssimpl.asm L8f470, the callback at the end of a WAV file's
 * sample: the file's callback called, the sample released where MSS
 * allocated it, and marked so.
 */
static void AILCALLBACK
wavend(HSAMPLE S)
{
	if (S->system_data[0] != 0)
		((AILSAMPLECB)(uintptr_t)(U32)S->system_data[0])(S);
	if (S->system_data[6] > 0)
		AIL_release_sample_handle(S);
	S->system_data[6] = -1;
}

/* vocnext is mssimpl.asm L8f610, the callback at the end of a VOC file's block: its next ones played */
static void AILCALLBACK
vocnext(HSAMPLE S)
{
	vocblocks(S, 1);
}

/*
 * AIL_API_allocate_file_sample is mssimpl.asm's: a sample of the driver
 * set to play the WAV or VOC file at file_image, in a VOC file the
 * block of the marker block, or all for -1, and released at its end,
 * or NULL and the error set.
 */
HSAMPLE
AIL_API_allocate_file_sample(HDIGDRIVER dig, void *file_image, S32 block)
{
	HSAMPLE S;
	U8 *f;
	int wav;

	filelock();
	f = file_image;
	if (f == NULL)
		return NULL;
	if (samename((char*)f, "Creative", 8))
		wav = 0;
	else if (samename((char*)f + 8, "WAVE", 4))
		wav = 1;
	else {
		strcpy(AIL_error, "Unrecognized digital audio file type\n");
		return NULL;
	}
	S = AIL_allocate_sample_handle(dig);
	if (S == NULL)
		return NULL;
	AIL_init_sample(S);
	S->system_data[0] = 0;
	if (!wav) {
		S->system_data[1] = (S32)(uintptr_t)(f + u16at(f + 20));
		S->system_data[4] = block;
		S->system_data[6] = 1;
		S->system_data[5] = block == -1;
		AIL_register_EOS_callback(S, vocnext);
		vocblocks(S, 0);
	} else {
		S->system_data[6] = 1;
		AIL_register_EOS_callback(S, wavend);
		wavfile(f, S);
	}
	if (S->system_data[6] == -1) {
		strcpy(AIL_error, "Invalid or missing data block\n");
		return NULL;
	}
	return S;
}

/* mssimpl.asm's _DATA at Ld1b98, the MIDI side's */
char	gtlprefix[128] = "FATMAN";
static S32	xmiserving;	/* xmiserve in progress */
static S32	mdilocked;	/* the MIDI side's data locked */
static U8	timbreset[12] = { 'T', 'I', 'M', 'B', 0, 0, 0, 4, 1, 0, 0xff, 0xff };	/* the TIMB chunk of a timbre, its patch and bank last */

enum
{
	Ntimbres = (512 - 10) / 2,	/* the timbres of a TIMB chunk within xmitimb */
};

/* mssimpl.asm's _BSS at L11fc64, the XMIDI service's */
static U8	*xmiptr;	/* past a system exclusive message's length */
static U8	*xmievent;	/* a channel's message */
static U32	xmistatus;
static U32	xmilen;	/* the bytes of a meta event's data, of a system exclusive message */
static U32	xmimeta;	/* a meta event's type */
static U32	xmichannel;
static SEQUENCE	*xmiseq;	/* the sequence served */
static S32	xminote;	/* a note's place in the queue, the beat for the beat callback */
static S32	xmimeasure;	/* the measure for it */
static S32	xmileft;	/* the sequences left to serve */
static S32	xmiquant;	/* sixteen times an interval's microseconds */
static S32	xmitemp;	/* a tempo, the time signature's shift */
static S32	xmidone;	/* the sequence ended or looped in the interval */
U8	xmitimb[512];

/* a and b into the n bytes at d, cut there */
static void
joincut(char *d, size_t n, char *a, char *b)
{
	size_t k;

	for (k = 0; k + 1 < n && *a != '\0'; k++)
		d[k] = *a++;
	for (; k + 1 < n && *b != '\0'; k++)
		d[k] = *b++;
	d[k] = '\0';
}

/* mdilock is mssimpl.asm L93100: the MIDI side's data locked, on DOS its code too */
static void
mdilock(void)
{
	if (mdilocked)
		return;
	AIL_vmm_lock(gtlprefix, sizeof gtlprefix);
	AIL_vmm_lock(&xmiserving, 4);
	AIL_vmm_lock(&xmiseq, 4);
	AIL_vmm_lock(&xminote, 4);
	AIL_vmm_lock(&xmimeasure, 4);
	AIL_vmm_lock(&xmileft, 4);
	AIL_vmm_lock(&xmidone, 4);
	AIL_vmm_lock(&xmiquant, 4);
	AIL_vmm_lock(&xmitemp, 4);
	AIL_vmm_lock(&xmichannel, 4);
	AIL_vmm_lock(&xmistatus, 4);
	AIL_vmm_lock(&xmimeta, 4);
	AIL_vmm_lock(&xmilen, 4);
	AIL_vmm_lock(&xmiptr, 4);
	AIL_vmm_lock(&xmievent, 4);
	mdilocked = 1;
}

/* mdiunlock is mssimpl.asm L8f950, dead code in MSS: that data unlocked, but the measure */
void
mdiunlock(void)
{
	if (!mdilocked)
		return;
	AIL_vmm_unlock(gtlprefix, sizeof gtlprefix);
	AIL_vmm_unlock(&xmiserving, 4);
	AIL_vmm_unlock(&xmiseq, 4);
	AIL_vmm_unlock(&xminote, 4);
	AIL_vmm_unlock(&xmileft, 4);
	AIL_vmm_unlock(&xmidone, 4);
	AIL_vmm_unlock(&xmiquant, 4);
	AIL_vmm_unlock(&xmitemp, 4);
	AIL_vmm_unlock(&xmichannel, 4);
	AIL_vmm_unlock(&xmistatus, 4);
	AIL_vmm_unlock(&xmimeta, 4);
	AIL_vmm_unlock(&xmilen, 4);
	AIL_vmm_unlock(&xmiptr, 4);
	AIL_vmm_unlock(&xmievent, 4);
	mdilocked = 0;
}

/* readvln is mssimpl.asm L92dd0: the number of up to 4 bytes of 7 bits at *p, the most significant first, *p past them */
static U32
readvln(U8 **p)
{
	U32 v;
	int n, b;

	v = 0;
	for (n = 4; n > 0; n--) {
		b = *(*p)++;
		v = v << 7 | (b & 0x7f);
		if ((b & 0x80) == 0)
			break;
	}
	return v;
}

/*
 * mdiflush is mssimpl.asm L93050: the messages in the driver's
 * MIDI_data sent, where it holds some. The DOS driver's request held
 * what the stack did in DX, SI and DI, the C's 0.
 */
static void
mdiflush(Xmidi *mdi)
{
	VDI_CALL in;

	if (mdi->message_count <= 0)
		return;
	memset(&in, 0, sizeof in);
	in.CX = (S16)mdi->message_count;
	AIL_call_driver(mdi->drvr, MDI_MIDI_XMIT, &in, NULL);
	mdi->message_count = 0;
	mdi->offset = 0;
}

/*
 * AIL_API_send_sysex_message is mssimpl.asm's: the system exclusive
 * message at buffer, its status and length first, sent alone, 512 bytes
 * of it at most.
 */
void
AIL_API_send_sysex_message(Xmidi *mdi, void *buffer)
{
	U8 *p;
	U32 n;

	mdi->disable++;
	p = (U8*)buffer + 1;
	n = readvln(&p);
	n += (U32)(p - (U8*)buffer);
	mdiflush(mdi);
	if (n > 0x200)
		n = 0x200;
	memcpy(mdi->DST->MIDI_data, buffer, n);
	mdi->message_count++;
	mdiflush(mdi);
	mdi->disable--;
}

/*
 * xmisysex is mssimpl.asm L92e00, dead code in MSS: the system
 * exclusive message of len bytes at buffer sent alone, 512 bytes of it
 * at most.
 */
void
xmisysex(Xmidi *mdi, void *buffer, U32 len)
{
	mdiflush(mdi);
	memcpy(mdi->DST->MIDI_data, buffer, len > 0x200 ? 0x200 : len);
	mdi->message_count++;
	mdiflush(mdi);
}

/*
 * messagesize is mssimpl.asm L930a0, dead code in MSS, which L92ed0 and
 * L917c0 inline: the bytes of a channel's message of status, 0 for
 * another.
 */
static S32
messagesize(S32 status)
{
	switch (status & 0xf0) {
	case 0x80:
	case 0x90:
	case 0xa0:
	case 0xb0:
	case 0xe0:
		return 3;
	case 0xc0:
	case 0xd0:
		return 2;
	}
	return 0;
}

/*
 * xmimessage is mssimpl.asm L92ed0: the message of status, data_1 and
 * data_2 put in the driver's MIDI_data, twice for a note's end where
 * MDI_DOUBLE_NOTE_OFF asks, the messages there sent first where they
 * leave it too little room. FIXED: a status of no data has the
 * assembly put its two bytes past MIDI_data from its last byte: the C
 * sends the messages first.
 */
static void
xmimessage(Xmidi *mdi, S32 status, S32 data_1, S32 data_2)
{
	U8 *d;
	S32 n, size, room;

	n = 1;
	if (AIL_preference[MDI_DOUBLE_NOTE_OFF] != 0)
		if ((status & 0xf0) == 0x80 || ((status & 0xf0) == 0x90 && data_2 == 0))
			n = 2;
	while (n-- > 0) {
		size = messagesize(status);
		room = size < 2 ? 2 : size;
		if ((U32)room + (U32)mdi->offset > 0x200 && mdi->message_count > 0)
			mdiflush(mdi);
		d = mdi->DST->MIDI_data;
		d[mdi->offset++] = status;
		d[mdi->offset++] = data_1;
		if (size == 3)
			d[mdi->offset++] = data_2;
		mdi->message_count++;
	}
}

/* the field of log for the controller of channel ch, or NULL for one MSS leaves out */
static S32*
logged(CTRL_LOG *log, S32 ch, S32 controller)
{
	switch ((U32)controller) {
	case 0x01:
		return &log->mod[ch];
	case 0x06:
		return &log->bend_range[ch];
	case 0x07:
		return &log->vol[ch];
	case 0x0a:
		return &log->pan[ch];
	case 0x0b:
		return &log->exp[ch];
	case 0x40:
		return &log->sus[ch];
	case 0x5b:
		return &log->reverb[ch];
	case 0x5d:
		return &log->chorus[ch];
	case 0x6b:
		return &log->c_mute[ch];
	case 0x6e:
		return &log->c_lock[ch];
	case 0x6f:
		return &log->c_prot[ch];
	case 0x70:
		return &log->c_v_prot[ch];
	case 0x72:
		return &log->bank[ch];
	case 0x73:
		return &log->indirect[ch];
	case 0x77:
		return &log->callback[ch];
	}
	return NULL;
}

/*
 * writelog is mssimpl.asm L928b0: the program, the pitch or the
 * controller of a channel's message logged, its values signed bytes.
 */
static void
writelog(CTRL_LOG *log, S32 status, S32 data_1, S32 data_2)
{
	S32 ch, *p;

	ch = status & 0x0f;
	switch (status & 0xf0) {
	case 0xc0:
		log->program[ch] = (S8)data_1;
		break;
	case 0xe0:
		log->pitch_l[ch] = (S8)data_1;
		log->pitch_h[ch] = (S8)data_2;
		break;
	case 0xb0:
		p = logged(log, ch, data_1);
		if (p != NULL)
			*p = (S8)data_2;
		break;
	}
}

/*
 * readlog is mssimpl.asm L92a80: the program, the pitch's 14 bits or the
 * controller writelog logged for status and data_1, -1 for another.
 */
static S32
readlog(CTRL_LOG *log, S32 status, S32 data_1)
{
	S32 ch, *p;

	ch = status & 0x0f;
	switch (status & 0xf0) {
	case 0xc0:
		return log->program[ch];
	case 0xe0:
		return (S32)((U32)log->pitch_h[ch] << 7 | (U32)log->pitch_l[ch]);
	case 0xb0:
		p = logged(log, ch, data_1);
		if (p != NULL)
			return *p;
		break;
	}
	return -1;
}

static void	sendvoice(SEQUENCE *S, S32 status, S32 data_1, S32 data_2, S32 indirect);

/* flushchannel is mssimpl.asm L922e0: S's notes of its channel ch ended, the driver's MIDI_data sent */
static void
flushchannel(SEQUENCE *S, S32 ch)
{
	int i;

	for (i = 0; i < 32; i++)
		if (S->note_chan[i] == ch) {
			sendvoice(S, S->note_chan[i] | 0x80, S->note_num[i], 0, 0);
			S->note_chan[i] = -1;
		}
	mdiflush(S->driver);
}

/*
 * sendvoice is mssimpl.asm L92440: the message of status, data_1 and
 * data_2 of S's channel sent on its physical one. Its controllers are
 * logged, those of XMIDI acted on: the indirect value taken for data_2
 * where indirect asks, the callbacks, the loops, the branches, the
 * locks and the protections. A channel the API or another sequence
 * locked drops it, a note counts on its channel, a muted channel drops
 * its notes, the event trap takes it, or the driver. FIXED: for an
 * indirect controller, a sequence without an ICA array has the
 * assembly read the byte at address data_2, and a value below 0, as
 * the log's signed bytes give it, the bytes before the array: the C
 * leaves the indirect value.
 */
static void
sendvoice(SEQUENCE *S, S32 status, S32 data_1, S32 data_2, S32 indirect)
{
	Xmidi *mdi;
	S32 st, ch, phys, n;
	int i;

	mdi = S->driver;
	ch = status & 0x0f;
	st = status & 0xf0;
	phys = S->chan_map[ch];
	if (st == 0xb0 || st == 0xc0 || st == 0xe0)
		writelog(&S->shadow, st | ch, data_1, data_2);
	if (st == 0xb0) {
		if (indirect && S->shadow.indirect[ch] != -1) {
			data_2 = S->shadow.indirect[ch];
			S->shadow.indirect[ch] = -1;
		}
		switch ((U32)data_1) {
		case 0x06:
			sendvoice(S, 0xb0 | ch, 0x64, 0, 0);
			sendvoice(S, 0xb0 | ch, 0x65, 0, 0);
			sendvoice(S, 0xb0 | ch, 0x26, 0, 0);
			break;
		case 0x07:
			data_2 = (S32)((U32)S->volume * (U32)data_2 * (U32)mdi->master_volume) / 16129;
			if (data_2 > 127)
				data_2 = 127;
			if (data_2 < 0)
				data_2 = 0;
			break;
		case 0x6c:
			if (S->prefix_callback != NULL)
				S->shadow.indirect[ch] = S->prefix_callback(S, ch, data_2);
			break;
		case 0x6d:
			AIL_branch_index(S, data_2);
			return;
		case 0x6e:
			if (data_2 >= 64) {
				if (mdi->lock[phys] == 1)
					return;
				n = AIL_lock_channel(mdi);
				if (n == 0)
					return;
				AIL_map_sequence_channel(S, ch + 1, n);
				mdi->locker[n - 1] = S;
				return;
			}
			if (mdi->lock[phys] != 1)
				return;
			flushchannel(S, ch);
			AIL_release_channel(mdi, phys + 1);
			AIL_map_sequence_channel(S, ch + 1, ch + 1);
			return;
		case 0x6f:
			if (mdi->lock[phys] == 1)
				return;
			mdi->lock[phys] = data_2 >= 64 ? 2 : 0;
			return;
		case 0x73:
			if (S->ICA != NULL && data_2 >= 0)
				S->shadow.indirect[ch] = S->ICA[data_2];
			break;
		case 0x74:
			for (i = 0; i < 4; i++)
				if (S->FOR_loop_count[i] == -1)
					break;
			if (i == 4)
				return;
			S->FOR_loop_count[i] = data_2;
			S->FOR_ptrs[i] = S->EVNT_ptr;
			return;
		case 0x75:
			if (data_2 < 64)
				return;
			for (i = 3; i >= 0; i--)
				if (S->FOR_loop_count[i] != -1)
					break;
			if (i < 0)
				return;
			if (S->FOR_loop_count[i] == 0) {
				S->EVNT_ptr = S->FOR_ptrs[i];
				return;
			}
			S->FOR_loop_count[i] = (S32)((U32)S->FOR_loop_count[i] - 1);
			if (S->FOR_loop_count[i] != 0)
				S->EVNT_ptr = S->FOR_ptrs[i];
			else
				S->FOR_loop_count[i] = -1;
			return;
		case 0x76:
			S->beat_count = 0;
			S->beat_fraction = 0;
			S->measure_count = 0;
			S->beat_fraction = (S32)((U32)S->beat_fraction - (U32)S->time_fraction);
			if (S->beat_callback != NULL)
				S->beat_callback(mdi, S, 0, 0);
			return;
		case 0x77:
			if (S->trigger_callback != NULL)
				S->trigger_callback(S, ch, data_2);
			return;
		}
	}
	if (mdi->lock[phys] == 1 && S != mdi->locker[phys])
		return;
	if (st == 0x90)
		mdi->notes[phys]++;
	else if (st == 0x80)
		mdi->notes[phys]--;
	mdi->user[phys] = S;
	if (st == 0x90 && S->shadow.c_mute[ch] >= 64)
		return;
	if (mdi->event_trap != NULL && mdi->event_trap(mdi, S, st | phys, data_1, data_2))
		return;
	xmimessage(mdi, st | phys, data_1, data_2);
}

/*
 * AIL_API_send_channel_voice_message is mssimpl.asm's: the message of
 * status, data_1 and data_2 sent as S's where S is set, as the
 * driver's on its physical channel otherwise, a volume by the master
 * volume, the event trap's or the driver's, MIDI_data sent.
 */
void
AIL_API_send_channel_voice_message(Xmidi *mdi, HSEQUENCE S, S32 status, S32 data_1, S32 data_2)
{
	if (mdi == NULL) {
		if (S == NULL)
			return;
		mdi = S->driver;
	}
	mdi->disable++;
	if (S != NULL)
		sendvoice(S, status, data_1, data_2, 0);
	else {
		if ((status & 0xf0) == 0xb0 && data_1 == 7) {
			data_2 = (S32)((U32)mdi->master_volume * (U32)data_2) / 127;
			if (data_2 > 127)
				data_2 = 127;
			if (data_2 < 0)
				data_2 = 0;
		}
		if (mdi->event_trap == NULL || !mdi->event_trap(mdi, NULL, status, data_1, data_2))
			xmimessage(mdi, status, data_1, data_2);
	}
	mdiflush(mdi);
	mdi->disable--;
}

/*
 * AIL_API_true_sequence_channel is mssimpl.asm's: the physical channel
 * of S's channel, from 1, 0 for a NULL S. FIXED: a channel outside 1
 * to 16 has the assembly read past S's map: the C gives 0.
 */
S32
AIL_API_true_sequence_channel(HSEQUENCE S, S32 channel)
{
	if (S == NULL || (U32)channel - 1 >= 16)
		return 0;
	return (S32)((U32)S->chan_map[channel - 1] + 1);
}

/*
 * AIL_API_map_sequence_channel is mssimpl.asm's: S's channel
 * seq_channel sent on the physical channel phys_channel, from 1, its
 * locker S where the API locked it. FIXED: a channel outside 1 to 16
 * has the assembly write past S's map or the driver's lockers: the C
 * leaves them.
 */
void
AIL_API_map_sequence_channel(HSEQUENCE S, S32 seq_channel, S32 phys_channel)
{
	Xmidi *mdi;

	if (S == NULL || (U32)seq_channel - 1 >= 16 || (U32)phys_channel - 1 >= 16)
		return;
	S->chan_map[seq_channel - 1] = phys_channel - 1;
	mdi = S->driver;
	if (mdi->lock[phys_channel - 1] == 1 && mdi->locker[phys_channel - 1] != S)
		mdi->locker[phys_channel - 1] = S;
}

/* the notes of the sequences of the driver that play on its physical channel ch ended */
static void
endnotes(Xmidi *mdi, S32 ch)
{
	SEQUENCE *S;
	S32 n;
	int i;

	for (n = mdi->n_sequences, S = mdi->sequences; n != 0; n--, S++) {
		if (S->status == SEQ_FREE)
			continue;
		for (i = 0; i < 32; i++)
			if (S->note_chan[i] != -1 && S->chan_map[S->note_chan[i]] == ch) {
				sendvoice(S, S->note_chan[i] | 0x80, S->note_num[i], 0, 0);
				S->note_chan[i] = -1;
			}
	}
}

/* refreshchannel is mssimpl.asm L920a0: the controllers S logged of its channel ch sent again */
static void
refreshchannel(SEQUENCE *S, S32 ch)
{
	CTRL_LOG *l;

	l = &S->shadow;
	if (l->bank[ch] != -1)
		sendvoice(S, 0xb0 | ch, 0x72, l->bank[ch], 0);
	if (l->program[ch] != -1)
		sendvoice(S, 0xc0 | ch, l->program[ch], 0, 0);
	if (l->pitch_h[ch] != -1)
		sendvoice(S, 0xe0 | ch, l->pitch_l[ch], l->pitch_h[ch], 0);
	if (l->c_mute[ch] != -1)
		sendvoice(S, 0xb0 | ch, 0x6b, l->c_mute[ch], 0);
	if (l->c_prot[ch] != -1)
		sendvoice(S, 0xb0 | ch, 0x6f, l->c_prot[ch], 0);
	if (l->c_v_prot[ch] != -1)
		sendvoice(S, 0xb0 | ch, 0x70, l->c_v_prot[ch], 0);
	if (l->mod[ch] != -1)
		sendvoice(S, 0xb0 | ch, 0x01, l->mod[ch], 0);
	if (l->vol[ch] != -1)
		sendvoice(S, 0xb0 | ch, 0x07, l->vol[ch], 0);
	if (l->pan[ch] != -1)
		sendvoice(S, 0xb0 | ch, 0x0a, l->pan[ch], 0);
	if (l->exp[ch] != -1)
		sendvoice(S, 0xb0 | ch, 0x0b, l->exp[ch], 0);
	if (l->sus[ch] != -1)
		sendvoice(S, 0xb0 | ch, 0x40, l->sus[ch], 0);
	if (l->reverb[ch] != -1)
		sendvoice(S, 0xb0 | ch, 0x5b, l->reverb[ch], 0);
	if (l->chorus[ch] != -1)
		sendvoice(S, 0xb0 | ch, 0x5d, l->chorus[ch], 0);
	if (l->bend_range[ch] != -1)
		sendvoice(S, 0xb0 | ch, 0x06, l->bend_range[ch], 0);
}

/*
 * AIL_API_release_channel is mssimpl.asm's: the physical channel the
 * API locked given back, from 1: its sustain released, its notes ended,
 * its lock as before and its owner's controllers sent again. FIXED: a
 * channel outside 1 to 16 has the assembly read past the driver's
 * locks: the C leaves it.
 */
void
AIL_API_release_channel(Xmidi *mdi, S32 channel)
{
	SEQUENCE *owner;
	S32 ch;

	if ((U32)channel - 1 >= 16)
		return;
	ch = channel - 1;
	if (mdi->lock[ch] != 1)
		return;
	mdi->disable++;
	mdi->lock[ch] = mdi->state[ch];
	mdi->user[ch] = mdi->owner[ch];
	xmimessage(mdi, 0xb0 | ch, 0x40, 0);
	endnotes(mdi, ch);
	owner = mdi->owner[ch];
	if (owner != NULL && owner->status != SEQ_FREE)
		refreshchannel(owner, ch);
	mdi->disable--;
}

/*
 * AIL_API_lock_channel is mssimpl.asm's: the physical channel of 2 to
 * 9, the highest of those with the fewest notes playing, those another
 * protects last, locked for the API: its sustain released and its notes
 * ended. It gives the channel, from 1, or 0 for none.
 */
S32
AIL_API_lock_channel(Xmidi *mdi)
{
	S32 best, n, ch;

	mdi->disable++;
	best = -1;
	n = 0x7fffffff;
	for (ch = 8; ch >= 1; ch--) {
		if (ch == 9 || mdi->lock[ch] == 1 || mdi->lock[ch] == 2)
			continue;
		if (n > mdi->notes[ch]) {
			n = mdi->notes[ch];
			best = ch;
		}
	}
	if (best == -1)
		for (ch = 8; ch >= 1; ch--) {
			if (ch == 9 || mdi->lock[ch] == 1)
				continue;
			if (n > mdi->notes[ch]) {
				n = mdi->notes[ch];
				best = ch;
			}
		}
	if (best == -1) {
		mdi->disable--;
		return 0;
	}
	xmimessage(mdi, 0xb0 | best, 0x40, 0);
	endnotes(mdi, best);
	mdi->locker[best] = NULL;
	mdi->state[best] = mdi->lock[best];
	mdi->lock[best] = 1;
	mdi->owner[best] = mdi->user[best];
	mdi->disable--;
	return best + 1;
}

/* AIL_API_register_ICA_array is mssimpl.asm's: S's indirect controllers' values */
void
AIL_API_register_ICA_array(HSEQUENCE S, U8 *array)
{
	if (S != NULL)
		S->ICA = array;
}

/*
 * AIL_API_sequence_user_data is mssimpl.asm's: S's value of number
 * index, those past 7 its system's, 0 for a NULL S. FIXED: an index
 * past 15 has the assembly read past S's values: the C gives 0.
 */
S32
AIL_API_sequence_user_data(HSEQUENCE S, U32 index)
{
	if (S == NULL)
		return 0;
	if (index < 8)
		return S->user_data[index];
	if (index < 16)
		return S->system_data[index - 8];
	return 0;
}

/*
 * AIL_API_set_sequence_user_data is mssimpl.asm's: S's value of number
 * index, those past 7 its system's. FIXED: an index past 15 has the
 * assembly write past S's values: the C leaves them.
 */
void
AIL_API_set_sequence_user_data(HSEQUENCE S, U32 index, S32 value)
{
	if (S == NULL)
		return;
	if (index < 8)
		S->user_data[index] = value;
	else if (index < 16)
		S->system_data[index - 8] = value;
}

/* AIL_API_register_timbre_callback is mssimpl.asm's: the driver's timbre trap, the old one given */
AILTIMBRECB
AIL_API_register_timbre_callback(Xmidi *mdi, AILTIMBRECB callback)
{
	AILTIMBRECB old;

	old = mdi->timbre_trap;
	mdi->timbre_trap = callback;
	return old;
}

/* AIL_API_register_event_callback is mssimpl.asm's: the driver's event trap, the old one given */
AILEVENTCB
AIL_API_register_event_callback(Xmidi *mdi, AILEVENTCB callback)
{
	AILEVENTCB old;

	old = mdi->event_trap;
	mdi->event_trap = callback;
	return old;
}

/* AIL_API_register_beat_callback is mssimpl.asm's: S's callback at each beat, the old one given, NULL for a NULL S */
AILBEATCB
AIL_API_register_beat_callback(HSEQUENCE S, AILBEATCB callback)
{
	AILBEATCB old;

	if (S == NULL)
		return NULL;
	old = S->beat_callback;
	S->beat_callback = callback;
	return old;
}

/* AIL_API_register_sequence_callback is mssimpl.asm's: S's callback at its end, the old one given, NULL for a NULL S */
AILSEQUENCECB
AIL_API_register_sequence_callback(HSEQUENCE S, AILSEQUENCECB callback)
{
	AILSEQUENCECB old;

	if (S == NULL)
		return NULL;
	old = S->EOS;
	S->EOS = callback;
	return old;
}

/* AIL_API_register_trigger_callback is mssimpl.asm's: S's callback of controller 119, the old one given, NULL for a NULL S */
AILTRIGGERCB
AIL_API_register_trigger_callback(HSEQUENCE S, AILTRIGGERCB callback)
{
	AILTRIGGERCB old;

	if (S == NULL)
		return NULL;
	old = S->trigger_callback;
	S->trigger_callback = callback;
	return old;
}

/* AIL_API_register_prefix_callback is mssimpl.asm's: S's callback of controller 108, the old one given, NULL for a NULL S */
AILPREFIXCB
AIL_API_register_prefix_callback(HSEQUENCE S, AILPREFIXCB callback)
{
	AILPREFIXCB old;

	if (S == NULL)
		return NULL;
	old = S->prefix_callback;
	S->prefix_callback = callback;
	return old;
}

/*
 * AIL_API_branch_index is mssimpl.asm's: S's next event that of its
 * branch marker in its RBRN chunk, where it has one, at once, its loops
 * ended where MDI_ALLOW_LOOP_BRANCHING forbids loops across branches. A
 * count below 0 takes the first branch.
 */
void
AIL_API_branch_index(HSEQUENCE S, U32 marker)
{
	U8 *e;
	S32 n, i;

	if (S == NULL || S->RBRN == NULL)
		return;
	n = (S16)u16at(S->RBRN + 8);
	e = S->RBRN + 10;
	for (i = 0; i < n; i++)
		if (u16at(e + 6*i) == marker)
			break;
	if (i == n)
		return;
	S->EVNT_ptr = S->EVNT + 8 + (S32)u32at(e + 6*i + 2);
	S->interval_count = 0;
	if (!AIL_preference[MDI_ALLOW_LOOP_BRANCHING])
		for (i = 0; i < 4; i++)
			S->FOR_loop_count[i] = -1;
}

/*
 * AIL_API_sequence_position is mssimpl.asm's: S's beat and measure, from
 * 0, MDI_QUANT_ADVANCE intervals ahead, where beat and measure are set.
 */
void
AIL_API_sequence_position(HSEQUENCE S, S32 *beat, S32 *measure)
{
	S32 b, m, f;
	int i;

	if (S == NULL)
		return;
	S->driver->disable++;
	b = S->beat_count;
	m = S->measure_count;
	f = S->beat_fraction;
	for (i = 0; i < AIL_preference[MDI_QUANT_ADVANCE]; i++) {
		f = (S32)((U32)f + (U32)S->time_fraction);
		if (f >= S->time_per_beat) {
			b = (S32)((U32)b + 1);
			f = (S32)((U32)f - (U32)S->time_per_beat);
			if (b >= S->time_numerator) {
				m = (S32)((U32)m + 1);
				b = 0;
			}
		}
	}
	if (m < 0)
		m = 0;
	if (measure != NULL)
		*measure = m;
	if (beat != NULL)
		*beat = b;
	S->driver->disable--;
}

/* AIL_API_channel_notes is mssimpl.asm's: the notes of S's channel playing, in the first 16 of its 32, 0 for a NULL S */
S32
AIL_API_channel_notes(HSEQUENCE S, S32 channel)
{
	S32 n;
	int i;

	if (S == NULL)
		return 0;
	n = 0;
	for (i = 0; i < 16; i++)
		if (S->note_chan[i] == (S32)((U32)channel - 1))
			n++;
	return n;
}

/* AIL_API_controller_value is mssimpl.asm's: the value of S's controller of its channel, -1 for a NULL S */
S32
AIL_API_controller_value(HSEQUENCE S, S32 channel, S32 controller_num)
{
	if (S == NULL)
		return -1;
	return readlog(&S->shadow, (S32)(((U32)channel - 1) | 0xb0), controller_num);
}

/* AIL_API_active_sequence_count is mssimpl.asm's: the driver's sequences playing */
S32
AIL_API_active_sequence_count(Xmidi *mdi)
{
	S32 i, n;

	n = 0;
	for (i = 0; i < mdi->n_sequences; i++)
		if (mdi->sequences[i].status == SEQ_PLAYING)
			n++;
	return n;
}

/*
 * The registers of a request of the timbre of bank and patch: the DOS
 * driver's held what the stack did in the others, the C's 0.
 */
static void
timbrecall(VDI_CALL *in, S32 bank, S32 patch)
{
	memset(in, 0, sizeof *in);
	in->CX = (S16)((U32)bank << 8 | (U32)patch);
}

/* AIL_API_unprotect_timbre is mssimpl.asm's: the driver's timbre of bank and patch freed */
void
AIL_API_unprotect_timbre(Xmidi *mdi, S32 bank, S32 patch)
{
	VDI_CALL in;

	timbrecall(&in, bank, patch);
	in.DX = 0;
	AIL_call_driver(mdi->drvr, MDI_PROT_UNPROT_T, &in, NULL);
}

/* AIL_API_protect_timbre is mssimpl.asm's: the driver's timbre of bank and patch protected */
void
AIL_API_protect_timbre(Xmidi *mdi, S32 bank, S32 patch)
{
	VDI_CALL in;

	timbrecall(&in, bank, patch);
	in.DX = 1;
	AIL_call_driver(mdi->drvr, MDI_PROT_UNPROT_T, &in, NULL);
}

/* timbreerror is mssimpl.asm L90ac0: the error of the timbre the driver could not install */
static void
timbreerror(S32 bank, S32 patch)
{
	uintptr_t a[2];

	a[0] = (U32)bank;
	a[1] = (U32)patch;
	msssprintf(AIL_error, "Driver could not install timbre bank %d, patch %d\n", 2, a);
}

/*
 * AIL_API_install_timbre is mssimpl.asm's: the timbre of bank and patch
 * installed, by the timbre trap, or by the driver from a TIMB chunk of
 * it alone and the error set where it failed. It gives 1, or the
 * driver's AX.
 */
S32
AIL_API_install_timbre(Xmidi *mdi, S32 bank, S32 patch)
{
	VDI_CALL out;

	if (mdi->timbre_trap != NULL && mdi->timbre_trap(mdi, bank, patch))
		return 1;
	timbreset[10] = patch;
	timbreset[11] = bank;
	mdi->disable++;
	mdiflush(mdi);
	memcpy(mdi->DST->MIDI_data, timbreset, sizeof timbreset);
	AIL_call_driver(mdi->drvr, MDI_INSTALL_T_SET, NULL, &out);
	mdi->disable--;
	if (out.AX == 0)
		timbreerror((S16)out.BX >> 8, out.BX & 0xff);
	return out.AX;
}

/* AIL_API_timbre_status is mssimpl.asm's: the driver's status of the timbre of bank and patch */
S32
AIL_API_timbre_status(Xmidi *mdi, S32 bank, S32 patch)
{
	VDI_CALL in;

	timbrecall(&in, bank, patch);
	return AIL_call_driver(mdi->drvr, MDI_GET_T_STATUS, &in, NULL);
}

/* AIL_API_XMIDI_master_volume is mssimpl.asm's: the volume of all sequences */
S32
AIL_API_XMIDI_master_volume(Xmidi *mdi)
{
	return mdi->master_volume;
}

/* updatevolume is mssimpl.asm L91f80: the volumes S logged sent again, scaled anew */
static void
updatevolume(SEQUENCE *S)
{
	S32 ch;

	for (ch = 0; ch < 16; ch++)
		if (S->shadow.vol[ch] != -1)
			sendvoice(S, 0xb0 | ch, 0x07, S->shadow.vol[ch], 0);
}

/* AIL_API_set_XMIDI_master_volume is mssimpl.asm's: the volume of all sequences, those playing scaled anew */
void
AIL_API_set_XMIDI_master_volume(Xmidi *mdi, S32 master_volume)
{
	SEQUENCE *S;
	S32 n;

	if (master_volume == mdi->master_volume)
		return;
	mdi->master_volume = master_volume;
	mdi->disable++;
	for (n = mdi->n_sequences, S = mdi->sequences; n != 0; n--, S++)
		if (S->status == SEQ_PLAYING)
			updatevolume(S);
	mdi->disable--;
}

/* AIL_API_sequence_volume is mssimpl.asm's: S's volume, 0 for a NULL S */
S32
AIL_API_sequence_volume(HSEQUENCE S)
{
	if (S == NULL)
		return 0;
	return S->volume;
}

/* AIL_API_sequence_tempo is mssimpl.asm's: S's tempo in percent, 0 for a NULL S */
S32
AIL_API_sequence_tempo(HSEQUENCE S)
{
	if (S == NULL)
		return 0;
	return S->tempo_percent;
}

/* AIL_API_sequence_loop_count is mssimpl.asm's: S's plays left, -1 for a NULL S */
S32
AIL_API_sequence_loop_count(HSEQUENCE S)
{
	if (S == NULL)
		return -1;
	return S->loop_count;
}

/* AIL_API_sequence_status is mssimpl.asm's: S's status, 0 for a NULL S */
U32
AIL_API_sequence_status(HSEQUENCE S)
{
	if (S == NULL)
		return 0;
	return S->status;
}

/* The microseconds of a ramp's step: milliseconds over the steps from a to b. */
static S32
rampstep(S32 milliseconds, S32 a, S32 b)
{
	S32 d;

	d = (S32)((U32)a - (U32)b);
	if (d < 0)
		d = (S32)(0u - (U32)d);
	return (S32)((U32)milliseconds * 1000) / d;
}

/*
 * AIL_API_set_sequence_volume is mssimpl.asm's: S's volume, at once or
 * in steps of 1 over milliseconds.
 */
void
AIL_API_set_sequence_volume(HSEQUENCE S, S32 volume, S32 milliseconds)
{
	if (S == NULL)
		return;
	S->driver->disable++;
	S->volume_target = volume;
	if (S->volume == S->volume_target) {
		S->driver->disable--;
		return;
	}
	if (milliseconds == 0)
		S->volume = S->volume_target;
	else {
		S->volume_accum = 0;
		S->volume_period = rampstep(milliseconds, S->volume, S->volume_target);
	}
	updatevolume(S);
	S->driver->disable--;
}

/*
 * AIL_API_set_sequence_tempo is mssimpl.asm's: S's tempo in percent, at
 * once or in steps of 1 over milliseconds.
 */
void
AIL_API_set_sequence_tempo(HSEQUENCE S, S32 tempo, S32 milliseconds)
{
	if (S == NULL)
		return;
	S->driver->disable++;
	S->tempo_target = tempo;
	if (S->tempo_percent != S->tempo_target) {
		if (milliseconds == 0)
			S->tempo_percent = S->tempo_target;
		else {
			S->tempo_accum = 0;
			S->tempo_period = rampstep(milliseconds, S->tempo_percent, S->tempo_target);
		}
	}
	S->driver->disable--;
}

/* AIL_API_set_sequence_loop_count is mssimpl.asm's: S's plays, 0 for ever */
void
AIL_API_set_sequence_loop_count(HSEQUENCE S, S32 loop_count)
{
	if (S != NULL)
		S->loop_count = loop_count;
}

/* AIL_API_end_sequence is mssimpl.asm's: S stopped and done, its callback at its end called */
void
AIL_API_end_sequence(HSEQUENCE S)
{
	if (S == NULL || S->status == SEQ_FREE || S->status == SEQ_DONE)
		return;
	AIL_stop_sequence(S);
	S->status = SEQ_DONE;
	if (S->EOS != NULL)
		S->EOS(S);
}

/*
 * AIL_API_resume_sequence is mssimpl.asm's: S stopped playing again, the
 * channels it locked locked again, or its own where none is free, and
 * its controllers sent again.
 */
void
AIL_API_resume_sequence(HSEQUENCE S)
{
	S32 ch, n;

	if (S == NULL || S->status != SEQ_STOPPED)
		return;
	for (ch = 0; ch < 16; ch++)
		if (S->shadow.c_lock[ch] >= 64) {
			n = AIL_lock_channel(S->driver) - 1;
			S->chan_map[ch] = n == -1 ? ch : n;
		}
	for (ch = 0; ch < 16; ch++)
		refreshchannel(S, ch);
	S->status = SEQ_PLAYING;
}

/*
 * flushnotes is mssimpl.asm L92380: S's notes ended, the driver's
 * MIDI_data sent, and where it ended some, a wait for them of 3
 * sixtieths of a second outside the timers' interrupt.
 */
static void
flushnotes(SEQUENCE *S)
{
	int i, n;

	n = 0;
	for (i = 0; i < 32; i++)
		if (S->note_chan[i] != -1) {
			n++;
			sendvoice(S, S->note_chan[i] | 0x80, S->note_num[i], 0, 0);
			S->note_chan[i] = -1;
		}
	S->note_count = 0;
	mdiflush(S->driver);
	if (n != 0 && !AIL_background())
		AIL_delay(3);
}

/*
 * AIL_API_stop_sequence is mssimpl.asm's: S playing stopped, its notes
 * ended, its channels' sustain and voices' protection released, its
 * channels' protection ended and the channels it locked released.
 */
void
AIL_API_stop_sequence(HSEQUENCE S)
{
	Xmidi *mdi;
	S32 ch, phys;

	if (S == NULL || S->status != SEQ_PLAYING)
		return;
	S->status = SEQ_STOPPED;
	flushnotes(S);
	mdi = S->driver;
	for (ch = 0; ch < 16; ch++) {
		phys = S->chan_map[ch];
		if (S->shadow.sus[ch] >= 64)
			xmimessage(mdi, 0xb0 | phys, 0x40, 0);
		if (S->shadow.c_prot[ch] >= 64)
			mdi->lock[phys] = 0;
		if (S->shadow.c_v_prot[ch] >= 64)
			xmimessage(mdi, 0xb0 | phys, 0x70, 0);
		if (S->shadow.c_lock[ch] >= 64)
			AIL_release_channel(mdi, phys + 1);
	}
}

/*
 * resetsequence is mssimpl.asm L91fe0: S's channels its own, its
 * controllers, loops and notes cleared, its beats, measures and
 * intervals from the start, in 4/4 at 120 beats a minute.
 */
static void
resetsequence(SEQUENCE *S)
{
	int i;

	for (i = 0; i < 16; i++)
		S->chan_map[i] = i;
	memset(&S->shadow, 0xff, sizeof S->shadow);
	for (i = 0; i < 4; i++)
		S->FOR_loop_count[i] = -1;
	for (i = 0; i < 32; i++)
		S->note_chan[i] = -1;
	S->note_count = 0;
	S->interval_count = 0;
	S->beat_count = 0;
	S->measure_count = -1;
	S->beat_fraction = 0;
	S->time_fraction = 0;
	S->time_numerator = 4;
	S->time_per_beat = 8000000;
	S->interval_num = 0;
}

/* xmirewind is mssimpl.asm L91fc0, dead code in MSS: S reset, from its first event */
void
xmirewind(HSEQUENCE S)
{
	resetsequence(S);
	S->EVNT_ptr = S->EVNT + 8;
}

/* AIL_API_start_sequence is mssimpl.asm's: S stopped and played from its start */
void
AIL_API_start_sequence(HSEQUENCE S)
{
	if (S == NULL || S->status == SEQ_FREE)
		return;
	AIL_stop_sequence(S);
	resetsequence(S);
	S->status = SEQ_PLAYING;
	S->EVNT_ptr = S->EVNT + 8;
}

/* swap32 is mssimpl.asm L92d90: v's bytes in the other order */
static U32
swap32(U32 v)
{
	return v << 24 | (v & 0xff00) << 8 | (v & 0xff0000) >> 8 | v >> 24;
}

/*
 * findsequence is mssimpl.asm L92c40: the form of the sequence n of the
 * XMIDI file at f, past the forms of other types: the file's single
 * FORM XMID for n 0, the n'th FORM XMID of its CAT XMID, or NULL.
 */
static U8*
findsequence(U8 *f, S32 n)
{
	U8 *end;
	U32 len;

	len = 0;
	for (;;) {
		f += len;
		if (memcmp(f, "FORM", 4) != 0 && memcmp(f, "CAT ", 4) != 0)
			return NULL;
		len = swap32(u32at(f + 4)) + 8;
		if (memcmp(f + 8, "XMID", 4) == 0)
			break;
	}
	if (memcmp(f, "FORM", 4) == 0)
		return n == 0 ? f : NULL;
	end = f + len;
	for (f += 12; f < end; f += swap32(u32at(f + 4)) + 8)
		if (memcmp(f + 8, "XMID", 4) == 0 && --n == -1)
			return f;
	return NULL;
}

/*
 * AIL_API_init_sequence is mssimpl.asm's: S made the sequence number
 * sequence_num of the XMIDI file at start, done, its controllers, loops,
 * notes and callbacks cleared, at the default volume and its tempo,
 * played once. The timbres its TIMB chunk asks that the timbre trap
 * leaves are installed by the driver, outside the timers' interrupt. It
 * gives 1, 0 for an invalid sequence or -1 where the driver failed,
 * the error set. FIXED: a TIMB chunk of more than 251 timbres has the
 * assembly give the timbre trap and move those past its copy of 512
 * bytes: the C takes those within it.
 */
S32
AIL_API_init_sequence(HSEQUENCE S, void *start, S32 sequence_num)
{
	Xmidi *mdi;
	VDI_CALL out;
	U8 *f, *p, *end;
	U32 n, i, k;

	if (S == NULL)
		return 0;
	S->status = SEQ_DONE;
	f = findsequence(start, sequence_num);
	if (f == NULL) {
		strcpy(AIL_error, "Invalid XMIDI sequence\n");
		return 0;
	}
	end = f + swap32(u32at(f + 4)) + 8;
	S->TIMB = NULL;
	S->RBRN = NULL;
	S->EVNT = NULL;
	for (p = f + 12; p < end; p += swap32(u32at(p + 4)) + 8) {
		if (memcmp(p, "TIMB", 4) == 0)
			S->TIMB = p;
		if (memcmp(p, "RBRN", 4) == 0)
			S->RBRN = p;
		if (memcmp(p, "EVNT", 4) == 0)
			S->EVNT = p;
	}
	if (S->EVNT == NULL) {
		strcpy(AIL_error, "Invalid XMIDI sequence\n");
		return 0;
	}
	S->ICA = NULL;
	S->prefix_callback = NULL;
	S->trigger_callback = NULL;
	S->beat_callback = NULL;
	S->EOS = NULL;
	S->loop_count = 1;
	resetsequence(S);
	S->EVNT_ptr = S->EVNT + 8;
	S->volume = AIL_preference[MDI_DEFAULT_VOLUME];
	S->volume_target = S->volume;
	S->volume_period = 0;
	S->volume_accum = 0;
	S->tempo_percent = 100;
	S->tempo_target = 100;
	S->tempo_period = 0;
	S->tempo_accum = 0;
	S->tempo_error = 0;
	if (S->TIMB == NULL)
		return 1;
	n = swap32(u32at(S->TIMB + 4)) + 8;
	if (n > sizeof xmitimb)
		n = sizeof xmitimb;
	memcpy(xmitimb, S->TIMB, n);
	mdi = S->driver;
	if (mdi->timbre_trap != NULL)
		for (i = 0; i < u16at(xmitimb + 8) && i < Ntimbres; ) {
			p = xmitimb + 10 + 2*i;
			if (!mdi->timbre_trap(mdi, p[1], p[0])) {
				i++;
				continue;
			}
			for (k = i + 1; k < u16at(xmitimb + 8) && k < Ntimbres; k++)
				memcpy(xmitimb + 10 + 2*(k - 1), xmitimb + 10 + 2*k, 2);
			n = u16at(xmitimb + 8) - 1;
			xmitimb[8] = n;
			xmitimb[9] = n >> 8;
			if (xmitimb[5] < 2)
				xmitimb[4]--;
			xmitimb[5] -= 2;
		}
	if (u16at(xmitimb + 8) == 0)
		return 1;
	if (AIL_background()) {
		strcpy(AIL_error, "No timbres loaded\n");
		return -1;
	}
	mdi->disable++;
	mdiflush(mdi);
	memcpy(mdi->DST->MIDI_data, xmitimb, sizeof xmitimb);
	AIL_call_driver(mdi->drvr, MDI_INSTALL_T_SET, NULL, &out);
	mdi->disable--;
	if (out.AX == 0) {
		timbreerror((S16)out.BX >> 8, out.BX & 0xff);
		return -1;
	}
	return 1;
}

/* AIL_API_release_sequence_handle is mssimpl.asm's: S stopped and free */
void
AIL_API_release_sequence_handle(HSEQUENCE S)
{
	if (S == NULL)
		return;
	AIL_stop_sequence(S);
	S->status = SEQ_FREE;
}

/*
 * AIL_API_allocate_sequence_handle is mssimpl.asm's: the driver's first
 * free sequence, done and reset, its callback at its end NULL, or NULL
 * and the error set. A count of sequences below 0 gives the first.
 */
HSEQUENCE
AIL_API_allocate_sequence_handle(Xmidi *mdi)
{
	SEQUENCE *S;
	S32 i;

	AIL_lock();
	for (i = 0; i < mdi->n_sequences; i++)
		if (mdi->sequences[i].status == SEQ_FREE)
			break;
	if (i == mdi->n_sequences) {
		strcpy(AIL_error, "Out of sequence handles\n");
		AIL_unlock();
		return NULL;
	}
	S = &mdi->sequences[i];
	S->status = SEQ_DONE;
	resetsequence(S);
	S->EOS = NULL;
	AIL_unlock();
	return S;
}

/*
 * AIL_API_set_GTL_filename_prefix is mssimpl.asm's: the path and the
 * name the drivers' timbres' files begin with, its extension cut after
 * its last backslash, or that backslash where it ends it. FIXED: a
 * prefix of 128 bytes and more runs the assembly's copy past its
 * buffer, and an empty one has it look for a dot or a backslash in the
 * bytes before the buffer and cut a dot it finds there: the C cuts the
 * first and leaves the second.
 */
void
AIL_API_set_GTL_filename_prefix(char *prefix)
{
	S32 i;

	joincut(gtlprefix, sizeof gtlprefix, prefix, "");
	for (i = (S32)strlen(gtlprefix) - 1; i > 0; i--) {
		if (gtlprefix[i] == '\\') {
			if (i == (S32)strlen(gtlprefix) - 1)
				gtlprefix[i] = '\0';
			return;
		}
		if (gtlprefix[i] == '.') {
			gtlprefix[i] = '\0';
			return;
		}
	}
}

/*
 * AIL_API_MDI_driver_type is mssimpl.asm's: the kind of the driver's
 * device, a speaker by its name from version 1.12, FM by the suffix of
 * its timbres' file, 4 operators for .OPL, 2 for .AD but in a driver
 * of more than 20 KB, General MIDI otherwise.
 */
S32
AIL_API_MDI_driver_type(Xmidi *mdi)
{
	VDI_HDR *h;
	char *s;

	h = mdi->drvr->VHDR;
	if (h->driver_version >= 0x112) {
		if (samename((char*)h->dev_name, "Tandy 3-voice music", 20))
			return MDIDRVRTYPE_SPKR;
		if (samename((char*)h->dev_name, "IBM internal speaker music", 27))
			return MDIDRVRTYPE_SPKR;
	}
	s = linearof(mdi->DDT->GTL_suffix);
	if (s == NULL || *s == '\0')
		return MDIDRVRTYPE_GM;
	if (samename(s, ".AD", 4))
		return mdi->drvr->size > 0x5000 ? MDIDRVRTYPE_GM : MDIDRVRTYPE_FM_2;
	if (samename(s, ".OPL", 5))
		return MDIDRVRTYPE_FM_4;
	return MDIDRVRTYPE_GM;
}

/* AIL_API_uninstall_MDI_driver is mssimpl.asm's: the driver uninstalled */
void
AIL_API_uninstall_MDI_driver(Xmidi *mdi)
{
	AIL_uninstall_driver(mdi->drvr);
}

/*
 * AIL_API_install_MDI_INI is mssimpl.asm's: the driver MDI.INI names
 * installed at its I/O in *mdi. It gives AIL_INIT_SUCCESS,
 * AIL_NO_INI_FILE, or 2 where the driver failed.
 */
S32
AIL_API_install_MDI_INI(HMDIDRIVER *mdi)
{
	AIL_INI ini;

	if (!AIL_API_read_INI(&ini, "MDI.INI")) {
		strcpy(AIL_error, "Unable to open file MDI.INI\n");
		return AIL_NO_INI_FILE;
	}
	*mdi = AIL_install_MDI_driver_file(ini.driver_name, &ini.IO);
	if (*mdi == NULL)
		return 2;
	return AIL_INIT_SUCCESS;
}

/*
 * mdiverifyio is mssimpl.asm L916e0: whether the device is at IO, its
 * parameters below 1 the driver's first configuration's, which go to
 * the driver's header.
 */
static S32
mdiverifyio(Xmidi *mdi, IO_PARMS *IO)
{
	IO_PARMS io, *d;
	VDI_HDR *h;
	int k;

	io = *IO;
	h = mdi->drvr->VHDR;
	if (h->num_IO_configurations > 0) {
		d = linearof(h->common_IO_configurations);
		if (io.IO < 1)
			io.IO = d->IO;
		if (io.IRQ < 1)
			io.IRQ = d->IRQ;
		if (io.DMA_8_bit < 1)
			io.DMA_8_bit = d->DMA_8_bit;
		if (io.DMA_16_bit < 1)
			io.DMA_16_bit = d->DMA_16_bit;
		for (k = 0; k < 4; k++)
			if (io.IO_reserved[k] < 1)
				io.IO_reserved[k] = d->IO_reserved[k];
	}
	h->IO = io;
	return AIL_call_driver(mdi->drvr, DRV_VERIFY_IO, NULL, NULL);
}

/*
 * mdidestroy is mssimpl.asm L91680, the driver's destructor: its
 * sequences ended, its service ended, its memory freed.
 */
static void
mdidestroy(void *descriptor)
{
	Xmidi *mdi;
	S32 i;

	mdi = descriptor;
	for (i = 0; i < mdi->n_sequences; i++)
		AIL_end_sequence(&mdi->sequences[i]);
	AIL_release_timer_handle(mdi->timer);
	AIL_mem_free_lock(mdi->sequences);
	AIL_mem_free_lock(mdi);
}

/*
 * The events of mssimpl.asm L917c0: S's events read up to its next
 * interval or its end: its notes started and queued with their time,
 * its channels' messages sent, its system exclusive messages sent
 * alone, its meta events of the end, the tempo and the time signature
 * acted on. A play past its last loops ends it. It gives 0 where its
 * notes overflow their queue, which stops it and the service.
 */
static int
xmievents(Xmidi *mdi, SEQUENCE *S)
{
	U8 *p, *q;	/* q carries EVNT_ptr through readvln, as the packing to 2 misaligns the field for 64-bit pointers */

	while (!xmidone) {
		p = S->EVNT_ptr;
		xmistatus = p[0];
		if (xmistatus < 0x80) {
			S->EVNT_ptr = p + 1;
			S->interval_count = p[0];
			return 1;
		}
		switch (xmistatus) {
		case 0xff:
			xmimeta = p[1];
			q = p + 2;
			xmilen = readvln(&q);
			S->EVNT_ptr = q;
			switch (xmimeta) {
			case 0x2f:
				xmidone = 1;
				if (S->loop_count != 0) {
					S->loop_count = (S32)((U32)S->loop_count - 1);
					if (S->loop_count == 0) {
						S->loop_count = 1;
						AIL_stop_sequence(S);
						S->status = SEQ_DONE;
						if (S->EOS != NULL)
							S->EOS(S);
						break;
					}
				}
				S->beat_count = 0;
				S->measure_count = -1;
				S->beat_fraction = 0;
				S->EVNT_ptr = S->EVNT + 8;
				if (S->beat_callback != NULL)
					S->beat_callback(S->driver, S, 0, 0);
				break;
			case 0x51:
				p = S->EVNT_ptr;
				xmitemp = p[0] << 16 | p[1] << 8 | p[2];
				S->time_per_beat = (S32)((U32)xmitemp << 4);
				break;
			case 0x58:
				p = S->EVNT_ptr;
				S->time_numerator = p[0];
				xmitemp = p[1] - 2;
				xmiquant = idiv(16000000, AIL_preference[MDI_SERVICE_RATE]);
				if (xmitemp < 0) {
					xmitemp = -xmitemp;
					S->time_fraction = xmiquant >> (xmitemp & 31);
				} else
					S->time_fraction = (S32)((U32)xmiquant << (xmitemp & 31));
				S->beat_fraction = 0;
				S->beat_count = 0;
				S->measure_count = (S32)((U32)S->measure_count + 1);
				S->beat_fraction = (S32)((U32)S->beat_fraction - (U32)S->time_fraction);
				if (S->beat_callback != NULL)
					S->beat_callback(S->driver, S, S->beat_count, S->measure_count);
				break;
			}
			S->EVNT_ptr += xmilen;
			break;
		case 0xf0:
		case 0xf7:
			xmiptr = p + 1;
			xmilen = readvln(&xmiptr);
			xmilen += (U32)(xmiptr - p);
			mdiflush(mdi);
			memcpy(mdi->DST->MIDI_data, p, xmilen > 0x200 ? 0x200 : xmilen);
			mdi->message_count++;
			mdiflush(mdi);
			S->EVNT_ptr += xmilen;
			break;
		default:
			xmievent = p;
			xmichannel = xmistatus & 0x0f;
			xmistatus &= 0xf0;
			sendvoice(S, p[0], p[1], p[2], 1);
			if (xmistatus == 0x90) {
				for (xminote = 0; xminote < 32; xminote++)
					if (S->note_chan[xminote] == -1)
						break;
				if (xminote == 32) {
					strcpy(AIL_error, "Internal note queue overflow\n");
					AIL_stop_sequence(S);
					xmiserving = 0;
					S->status = SEQ_DONE;
					return 0;
				}
				S->note_count = (S32)((U32)S->note_count + 1);
				S->note_chan[xminote] = xmichannel;
				S->note_num[xminote] = S->EVNT_ptr[1];
				q = S->EVNT_ptr + 3;
				S->note_time[xminote] = readvln(&q);
				S->EVNT_ptr = q;
			} else if (xmievent == S->EVNT_ptr)
				S->EVNT_ptr += messagesize(S->EVNT_ptr[0]);
			break;
		}
	}
	return 1;
}

/*
 * The beats of mssimpl.asm L917c0: S's beat advanced by an interval,
 * its position given the beat callback at each beat, from 0,
 * MDI_QUANT_ADVANCE intervals ahead.
 */
static void
xmibeat(SEQUENCE *S)
{
	S->beat_fraction = (S32)((U32)S->beat_fraction + (U32)S->time_fraction);
	if (S->beat_fraction < S->time_per_beat)
		return;
	S->beat_fraction = (S32)((U32)S->beat_fraction - (U32)S->time_per_beat);
	S->beat_count = (S32)((U32)S->beat_count + 1);
	if (S->beat_count >= S->time_numerator) {
		S->beat_count = 0;
		S->measure_count = (S32)((U32)S->measure_count + 1);
	}
	if (S->beat_callback != NULL) {
		AIL_sequence_position(S, &xminote, &xmimeasure);
		S->beat_callback(S->driver, S, xminote, xmimeasure);
	}
}

/* The steps of x toward target, one each period microseconds, an interval's more in *accum. */
static void
ramp(S32 *x, S32 target, S32 *accum, S32 period, S32 interval)
{
	*accum = (S32)((U32)*accum + (U32)interval);
	while (*accum >= period) {
		*accum = (S32)((U32)*accum - (U32)period);
		if (target > *x)
			(*x)++;
		else
			(*x)--;
		if (*x == target)
			break;
	}
}

/*
 * xmiserve is mssimpl.asm L917c0, the timer of the sequences, its user
 * the driver: but where the driver's calls hold it, each sequence
 * playing advanced by an interval at its tempo, its notes ended as
 * their time runs out, its events read as their intervals run out, its
 * beats counted, then its volume and its tempo stepped toward their
 * targets, the volume sent every 8 intervals, then the driver's
 * MIDI_data sent.
 */
static void AILCALLBACK
xmiserve(U32 user)
{
	Xmidi *mdi;
	SEQUENCE *S;

	mdi = (Xmidi*)(uintptr_t)user;
	if (mdi->disable != 0 || xmiserving)
		return;
	xmiserving = 1;
	xmileft = mdi->n_sequences;
	for (xmiseq = mdi->sequences; xmileft != 0; xmileft--, xmiseq++) {
		S = xmiseq;
		if (S->status != SEQ_PLAYING)
			continue;
		S->interval_num = (S32)((U32)S->interval_num + 1);
		xmidone = 0;
		S->tempo_error = (S32)((U32)S->tempo_error + (U32)S->tempo_percent);
		while (S->tempo_error >= 100) {
			S->tempo_error -= 100;
			if (S->note_count > 0)
				for (xminote = 0; xminote < 32; xminote++) {
					if (S->note_chan[xminote] == -1)
						continue;
					S->note_time[xminote] = (S32)((U32)S->note_time[xminote] - 1);
					if (S->note_time[xminote] > 0)
						continue;
					sendvoice(S, S->note_chan[xminote] | 0x80, S->note_num[xminote], 0, 0);
					S->note_chan[xminote] = -1;
					S->note_count = (S32)((U32)S->note_count - 1);
					if (S->note_count == 0)
						break;
				}
			S->interval_count = (S32)((U32)S->interval_count - 1);
			if (S->interval_count <= 0 && !xmievents(mdi, S))
				return;
			if (!xmidone)
				xmibeat(S);
		}
		if (xmidone)
			continue;
		if (S->volume != S->volume_target) {
			ramp(&S->volume, S->volume_target, &S->volume_accum, S->volume_period, S->driver->interval_time);
			if ((S->interval_num & 7) == 0)
				updatevolume(S);
		}
		if (S->tempo_percent != S->tempo_target)
			ramp(&S->tempo_percent, S->tempo_target, &S->tempo_accum, S->tempo_period, S->driver->interval_time);
	}
	mdiflush(mdi);
	xmiserving = 0;
}

/*
 * mdiinit is mssimpl.asm L90fb0: the MIDI driver over drvr, its
 * library's directory from the environment, its timbres' file named,
 * its device found at IO, at the environment's parameters or at those
 * the driver lists, its instruments and its sequences ready and its
 * channels reset, its service begun, or NULL and the error set. The DOS
 * driver gave its tables in DRV_GET_INFO's registers, the port's in its
 * image. FIXED: a prefix and a suffix of 128 bytes and more run the
 * assembly's copy past the timbres' file's name: the C cuts it.
 */
static Xmidi*
mdiinit(Aildriver *drvr, IO_PARMS *IO)
{
	Xmidi *mdi;
	Mdidriver *m;
	VDI_CALL out;
	IO_PARMS io, *env, *cfg;
	char *s;
	S32 found, i, ch;
	size_t n;

	mdilock();
	mdi = AIL_mem_alloc_lock(sizeof *mdi);
	if (mdi == NULL) {
		strcpy(AIL_error, "Could not allocate memory for driver\n");
		return NULL;
	}
	memcpy(mdi->tag, "HMDI", 4);
	mdi->drvr = drvr;
	if (drvr->type != 1) {
		strcpy(AIL_error, ".MDI driver required\n");
		AIL_mem_free_lock(mdi);
		return NULL;
	}
	AIL_call_driver(drvr, DRV_GET_INFO, NULL, &out);
	m = drvr->buf;
	mdi->DDT = m->ddt;
	mdi->DST = m->dst;
	s = linearof(mdi->DDT->library_environment);
	if (s != NULL && *s != '\0') {
		s = mssgetenv(s);
		if (s != NULL && *s != '\0') {
			n = strlen(s);
			if (n > 127)
				n = 127;
			memcpy(mdi->DST->library_directory, s, n);
			mdi->DST->library_directory[n] = '\0';
		}
	}
	s = linearof(mdi->DDT->GTL_suffix);
	if (s != NULL && *s != '\0')
		joincut(mdi->DST->GTL_filename, sizeof mdi->DST->GTL_filename, gtlprefix, s);
	else
		mdi->DST->GTL_filename[0] = '\0';
	memset(&digio, 0xff, sizeof digio);
	found = 0;
	if (IO != NULL) {
		digio = *IO;
		if (mdiverifyio(mdi, IO)) {
			found = 1;
			io = *IO;
		}
	}
	if (!found) {
		env = AIL_get_IO_environment(mdi->drvr);
		if (env != NULL) {
			digio = *env;
			if (mdiverifyio(mdi, env)) {
				found = 1;
				io = *env;
			}
		}
	}
	if (!found && AIL_preference[AIL_SCAN_FOR_HARDWARE] == 1)
		for (i = 0; i < mdi->drvr->VHDR->num_IO_configurations; i++) {
			cfg = (IO_PARMS*)linearof(mdi->drvr->VHDR->common_IO_configurations) + i;
			if (i == 0)
				digio = *cfg;
			if (mdiverifyio(mdi, cfg)) {
				found = 1;
				io = *cfg;
				break;
			}
		}
	if (!found) {
		strcpy(AIL_error, "XMIDI sound hardware not found\n");
		AIL_mem_free_lock(mdi);
		return NULL;
	}
	digio = io;
	AIL_call_driver(mdi->drvr, DRV_INIT_DEV, NULL, NULL);
	mdi->drvr->initialized = 1;
	AIL_call_driver(mdi->drvr, MDI_INIT_INS_MGR, NULL, &out);
	if (out.AX == 0) {
		strcpy(AIL_error, "Could not initialize instrument manager\n");
		AIL_call_driver(mdi->drvr, DRV_SHUTDOWN_DEV, NULL, NULL);
		mdi->drvr->initialized = 0;
		AIL_mem_free_lock(mdi);
		return NULL;
	}
	mdi->n_sequences = AIL_preference[MDI_SEQUENCES];
	mdi->sequences = AIL_mem_alloc_lock((U32)mdi->n_sequences * sizeof(SEQUENCE));
	if (mdi->sequences == NULL) {
		strcpy(AIL_error, "Could not allocate SEQUENCE structures\n");
		AIL_call_driver(mdi->drvr, DRV_SHUTDOWN_DEV, NULL, NULL);
		mdi->drvr->initialized = 0;
		AIL_mem_free_lock(mdi);
		return NULL;
	}
	for (i = 0; i < mdi->n_sequences; i++) {
		memcpy(mdi->sequences[i].tag, "HSEQ", 4);
		mdi->sequences[i].status = SEQ_FREE;
		mdi->sequences[i].driver = mdi;
	}
	mdi->interval_time = idiv(1000000, AIL_preference[MDI_SERVICE_RATE]);
	mdi->event_trap = NULL;
	mdi->timbre_trap = NULL;
	mdi->message_count = 0;
	mdi->offset = 0;
	mdi->disable = 0;
	mdi->master_volume = 127;
	for (ch = 0; ch < 16; ch++) {
		mdi->lock[ch] = 0;
		mdi->locker[ch] = NULL;
		mdi->owner[ch] = NULL;
		mdi->user[ch] = NULL;
		mdi->state[ch] = 0;
		mdi->notes[ch] = 0;
	}
	mdi->timer = AIL_register_timer(xmiserve);
	if (mdi->timer == -1) {
		strcpy(AIL_error, "Out of timer handles\n");
		AIL_call_driver(mdi->drvr, DRV_SHUTDOWN_DEV, NULL, NULL);
		mdi->drvr->initialized = 0;
		AIL_mem_free_lock(mdi->sequences);
		AIL_mem_free_lock(mdi);
		return NULL;
	}
	AIL_set_timer_user(mdi->timer, (U32)(uintptr_t)mdi);
	mdi->drvr->destructor = mdidestroy;
	mdi->drvr->descriptor = mdi;
	for (ch = 0; ch < 16; ch++) {
		xmimessage(mdi, 0xb0 | ch, 0x72, 0);
		xmimessage(mdi, 0xc0 | ch, 0, 0);
		xmimessage(mdi, 0xe0 | ch, 0, 0x40);
		xmimessage(mdi, 0xb0 | ch, 0x70, 0);
		xmimessage(mdi, 0xb0 | ch, 0x01, 0);
		xmimessage(mdi, 0xb0 | ch, 0x07, AIL_preference[MDI_DEFAULT_VOLUME]);
		xmimessage(mdi, 0xb0 | ch, 0x0a, 0x40);
		xmimessage(mdi, 0xb0 | ch, 0x0b, 0x7f);
		xmimessage(mdi, 0xb0 | ch, 0x40, 0);
		xmimessage(mdi, 0xb0 | ch, 0x5b, 0x28);
		xmimessage(mdi, 0xb0 | ch, 0x5d, 0);
		xmimessage(mdi, 0xb0 | ch, 0x64, 0);
		xmimessage(mdi, 0xb0 | ch, 0x65, 0);
		xmimessage(mdi, 0xb0 | ch, 0x26, 0);
		xmimessage(mdi, 0xb0 | ch, 0x06, AIL_preference[MDI_DEFAULT_BEND_RANGE]);
		mdiflush(mdi);
		if ((ch & 3) == 0)
			AIL_delay(3);
	}
	AIL_set_timer_frequency(mdi->timer, AIL_preference[MDI_SERVICE_RATE]);
	AIL_start_timer(mdi->timer);
	return mdi;
}

/*
 * AIL_API_install_MDI_driver_image is mssimpl.asm's: the driver of the
 * image installed at IO, or NULL.
 */
Xmidi*
AIL_API_install_MDI_driver_image(void *driver_image, S32 size, IO_PARMS *IO)
{
	Aildriver *drvr;
	Xmidi *mdi;

	drvr = AIL_install_driver(driver_image, size);
	if (drvr == NULL)
		return NULL;
	mdi = mdiinit(drvr, IO);
	if (mdi == NULL)
		AIL_uninstall_driver(drvr);
	return mdi;
}

/*
 * AIL_API_install_MDI_driver_file is mssimpl.asm's: the driver of the
 * file, in the current directory or the driver directory, installed at
 * IO, or NULL and the error set. Where it takes the driver directory,
 * the timbres' files are looked for in it too while the driver starts.
 * FIXED: a path past 255 characters and a prefix past 127 run the
 * assembly's copies past their buffers: the C cuts them.
 */
Xmidi*
AIL_API_install_MDI_driver_file(char *filename, IO_PARMS *IO)
{
	char path[256], saved[128];
	U8 *image;
	Aildriver *drvr;
	Xmidi *mdi;

	saved[0] = '\0';
	mdi = NULL;
	image = AIL_file_read(filename, (void*)-1);
	if (image == NULL && AIL_driverdir[0] != '\0') {
		snprintf(path, sizeof path, "%s%s", AIL_driverdir, filename);
		strcpy(saved, gtlprefix);
		joincut(gtlprefix, sizeof gtlprefix, AIL_driverdir, saved);
		image = AIL_file_read(path, (void*)-1);
	}
	if (image == NULL)
		strcpy(AIL_error, "Driver file not found\n");
	else {
		drvr = AIL_install_driver(image + 4, *(U32*)image);
		AIL_mem_free_lock(image);
		if (drvr != NULL) {
			mdi = mdiinit(drvr, IO);
			if (mdi == NULL)
				AIL_uninstall_driver(drvr);
		}
	}
	if (saved[0] != '\0')
		strcpy(gtlprefix, saved);
	return mdi;
}

/* mssimpl.asm's _DATA at Ld1c2c, the wave synthesizer's */
static S32	wslocked;	/* its code locked, on DOS */

/* mssimpl.asm L93220: the frequency of each MIDI note, in hertz */
static const S32	notehz[128] = {
	8, 17, 18, 19, 20, 21, 23, 24,
	26, 27, 29, 30, 32, 34, 36, 38,
	41, 43, 46, 49, 51, 55, 58, 61,
	65, 69, 73, 77, 82, 87, 92, 98,
	103, 110, 116, 123, 130, 138, 146, 155,
	164, 174, 185, 196, 207, 220, 233, 247,
	261, 277, 293, 311, 329, 349, 370, 392,
	415, 440, 466, 493, 523, 554, 587, 622,
	659, 698, 740, 784, 830, 880, 932, 987,
	1046, 1108, 1174, 1244, 1318, 1396, 1480, 1568,
	1661, 1760, 1864, 1975, 2093, 2217, 2349, 2488,
	2636, 2793, 2960, 3136, 3322, 3520, 3729, 3951,
	4186, 4435, 4699, 4977, 5273, 5587, 5920, 6272,
	6644, 7040, 7459, 7902, 8372, 8870, 9398, 9955,
	10547, 11174, 11840, 12544, 13289, 14080, 14918, 15804,
	16745, 17740, 18796, 19910, 21094, 22348, 23680, 25088,
};

/* wsunlock is mssimpl.asm L93420, dead code in MSS: the synthesizer's code unlocked, on DOS */
void
wsunlock(void)
{
	if (wslocked)
		wslocked = 0;
}

/*
 * wslock is mssimpl.asm L93e80, which AIL_API_create_wave_synthesizer
 * inlines: the synthesizer's code locked, on DOS.
 */
static void
wslock(void)
{
	if (!wslocked)
		wslocked = 1;
}

/*
 * wsfind is mssimpl.asm L93c90: the wave of bank and patch in the
 * library, its first 512 entries up to the bank -1 that ends it, or
 * NULL.
 */
static WAVE_ENTRY*
wsfind(WAVE_ENTRY *e, S32 bank, S32 patch)
{
	int i;

	for (i = 0; i < 512; i++, e++) {
		if (e->bank == -1)
			break;
		if (e->bank == bank && e->patch == patch)
			return e;
	}
	return NULL;
}

/*
 * wspitch is mssimpl.asm L93b10: the rate of voice i's sample, its
 * wave's rate at the frequency of its note, bent toward the note its
 * channel's bend range away by its pitch, and taken from its wave's
 * root key but on the percussion's channel 10. FIXED: a note or, but
 * on channel 10, a root key past 127 has the assembly read past its
 * table: the C leaves the rate.
 */
static void
wspitch(WAVE_SYNTH *W, S32 i)
{
	S32 ch, note, root, rate, pitch, dir, target, nf, tf, f, r;

	ch = W->chan[i];
	root = W->root[i];
	rate = W->rate[i];
	note = W->note[i];
	pitch = (S32)((U32)W->controls.pitch_h[ch] << 7 | (U32)W->controls.pitch_l[ch]);
	if (pitch > 0x2000) {
		dir = 1;
		pitch -= 0x1fff;
	} else if (pitch < 0x2000) {
		pitch = 0x2000 - pitch;
		dir = -1;
	} else {
		pitch = 0;
		dir = 0;
	}
	target = (S32)((U32)dir * (U32)W->controls.bend_range[ch] + (U32)note);
	if (target < 0)
		target = 0;
	if (target > 127)
		target = 127;
	if ((U32)note > 127 || (ch != 9 && (U32)root > 127))
		return;
	nf = notehz[note];
	tf = notehz[target];
	f = nf + (tf - nf) * pitch / 8192;
	if (ch != 9)
		r = (S32)((U32)((S32)((U32)rate * (U32)nf) / notehz[root]) * (U32)f);
	else
		r = (S32)((U32)rate * (U32)f);
	AIL_set_sample_playback_rate(W->S[i], r / nf);
}

/*
 * wsvolume is mssimpl.asm L93c20: the volume of voice i's sample, its
 * channel's volume by its expression by its note's velocity, and the
 * channel's pan.
 */
static void
wsvolume(WAVE_SYNTH *W, S32 i)
{
	S32 ch, v;

	ch = W->chan[i];
	v = (S32)((U32)W->controls.vol[ch] * (U32)W->controls.exp[ch]) / 127;
	v = (S32)((U32)W->vel[i] * (U32)v) / 127;
	AIL_set_sample_volume(W->S[i], v);
	AIL_set_sample_pan(W->S[i], W->controls.pan[ch]);
}

/* wslog is mssimpl.asm L93cc0, writelog's but for the channel's mute, which it leaves out */
static void
wslog(CTRL_LOG *log, S32 status, S32 data_1, S32 data_2)
{
	if ((status & 0xf0) == 0xb0 && data_1 == 0x6b)
		return;
	writelog(log, status, data_1, data_2);
}

enum
{
	Wspitch,
	Wsvolume,
	Wsend,
};

/* the voices of channel ch playing pitched again, sounded again or ended */
static void
wschannel(WAVE_SYNTH *W, S32 ch, int op)
{
	S32 i;

	for (i = 0; i < W->n_voices; i++) {
		if (W->chan[i] != ch || AIL_sample_status(W->S[i]) != SMP_PLAYING)
			continue;
		if (op == Wspitch)
			wspitch(W, i);
		else if (op == Wsvolume)
			wsvolume(W, i);
		else
			AIL_end_sample(W->S[i]);
	}
}

/*
 * wsevent is mssimpl.asm L936c0, the synthesizer's event trap, its
 * synthesizer the driver's first system value: the channels'
 * controllers logged, their patches' waves found, the drums' by their
 * key in bank 127 on channel 10, a note played on the first voice done
 * or the oldest, a note ended, the voices of a channel following its
 * volume, pan and pitch or ended. It gives 1 for the notes it plays and
 * ends, 0 for the messages the driver sends. FIXED: a synthesizer of 0
 * voices has the assembly play a note on its voice 0, whose sample it
 * never allocated: the C gives 0 at once.
 */
static S32 AILCALLBACK
wsevent(Xmidi *mdi, HSEQUENCE S, S32 status, S32 data_1, S32 data_2)
{
	WAVE_SYNTH *W;
	WAVE_ENTRY *w;
	S32 st, ch, i, k;
	U32 t;

	(void)S;
	W = (WAVE_SYNTH*)(uintptr_t)(U32)mdi->system_data[0];
	st = status & 0xf0;
	ch = status & 0x0f;
	if (st == 0xb0 || st == 0xc0 || st == 0xe0)
		wslog(&W->controls, status, data_1, data_2);
	if (st == 0x90 && data_2 == 0)
		st = 0x80;
	switch (st) {
	case 0xb0:
		switch ((U32)data_1) {
		case 0x06:
			wschannel(W, ch, Wspitch);
			break;
		case 0x07:
		case 0x0a:
		case 0x0b:
			wschannel(W, ch, Wsvolume);
			break;
		case 0x7b:
			wschannel(W, ch, Wsend);
			break;
		}
		return 0;
	case 0xc0:
		W->wave[ch] = wsfind(W->library, W->controls.bank[ch], data_1);
		return 0;
	case 0xe0:
		wschannel(W, ch, Wspitch);
		return 0;
	case 0x90:
		if (ch == 9)
			W->wave[9] = wsfind(W->library, 127, data_1);
		if (W->wave[ch] == NULL || W->n_voices <= 0)
			return 0;
		for (i = 0; i < W->n_voices; i++)
			if (AIL_sample_status(W->S[i]) == SMP_DONE)
				break;
		if (i == W->n_voices) {
			t = 0xffffffff;
			for (k = 0; k < W->n_voices; k++)
				if (W->time[k] <= t) {
					t = W->time[k];
					i = k;
				}
			AIL_end_sample(W->S[i]);
		}
		w = W->wave[ch];
		W->chan[i] = ch;
		W->note[i] = data_1;
		W->root[i] = w->root_key;
		W->rate[i] = w->playback_rate;
		W->vel[i] = data_2;
		W->time[i] = W->event++;
		AIL_init_sample(W->S[i]);
		AIL_set_sample_type(W->S[i], w->format, w->flags);
		AIL_set_sample_address(W->S[i], (U8*)W->library + w->file_offset, w->size);
		wspitch(W, i);
		wsvolume(W, i);
		AIL_start_sample(W->S[i]);
		return 1;
	case 0x80:
		if (ch == 9)
			return 0;
		for (i = 0; i < W->n_voices; i++)
			if (W->chan[i] == ch && W->note[i] == data_1 && AIL_sample_status(W->S[i]) == SMP_PLAYING) {
				AIL_end_sample(W->S[i]);
				return 1;
			}
		return 0;
	}
	return 0;
}

/* wstimbre is mssimpl.asm L93ae0, the synthesizer's timbre trap: whether its library holds the wave of bank and patch */
static S32 AILCALLBACK
wstimbre(Xmidi *mdi, S32 bank, S32 patch)
{
	WAVE_SYNTH *W;

	W = (WAVE_SYNTH*)(uintptr_t)(U32)mdi->system_data[0];
	return wsfind(W->library, bank, patch) != NULL;
}

/*
 * AIL_API_destroy_wave_synthesizer is mssimpl.asm's: W's samples
 * released, the driver's traps W took back, W freed.
 */
void
AIL_API_destroy_wave_synthesizer(HWAVESYNTH W)
{
	S32 i;

	if (W == NULL)
		return;
	for (i = 0; i < W->n_voices; i++)
		AIL_release_sample_handle(W->S[i]);
	AIL_register_event_callback(W->mdi, W->prev_event_fn);
	AIL_register_timbre_callback(W->mdi, W->prev_timb_fn);
	AIL_mem_free_lock(W);
}

/*
 * AIL_API_create_wave_synthesizer is mssimpl.asm's: a synthesizer that
 * plays the MIDI driver's notes on samples of the digital driver from
 * the waves of the library at wave_lib, its traps the driver's, of 16
 * voices at most, or NULL and the error set. Where the samples run
 * out, the driver keeps the synthesizer's traps, of a synthesizer
 * freed.
 */
HWAVESYNTH
AIL_API_create_wave_synthesizer(HDIGDRIVER dig, Xmidi *mdi, void *wave_lib, S32 polyphony)
{
	WAVE_SYNTH *W;
	S32 ch, n;

	wslock();
	W = AIL_mem_alloc_lock(sizeof *W);
	if (W == NULL) {
		strcpy(AIL_error, "Insufficient memory for HWAVE descriptor\n");
		return NULL;
	}
	W->mdi = mdi;
	W->dig = dig;
	W->library = wave_lib;
	W->prev_event_fn = AIL_register_event_callback(mdi, wsevent);
	W->prev_timb_fn = AIL_register_timbre_callback(mdi, wstimbre);
	mdi->system_data[0] = (S32)(uintptr_t)W;
	for (ch = 0; ch < 16; ch++) {
		W->controls.vol[ch] = 127;
		W->controls.exp[ch] = 127;
		W->controls.program[ch] = 0;
		W->controls.pitch_l[ch] = 0;
		W->controls.pitch_h[ch] = 64;
		W->controls.bank[ch] = 0;
		W->controls.pan[ch] = 64;
		W->controls.bend_range[ch] = AIL_preference[MDI_DEFAULT_BEND_RANGE];
	}
	W->n_voices = 0;
	n = polyphony > 16 ? 16 : polyphony;
	while (n > W->n_voices) {
		W->S[W->n_voices] = AIL_allocate_sample_handle(W->dig);
		if (W->S[W->n_voices] == NULL) {
			strcpy(AIL_error, "Could not allocate enough SAMPLE handles\n");
			while (--W->n_voices >= 0)
				AIL_release_sample_handle(W->S[W->n_voices]);
			AIL_mem_free_lock(W);
			return NULL;
		}
		W->n_voices++;
	}
	for (ch = 0; ch < 16; ch++)
		W->wave[ch] = NULL;
	for (n = 0; n < W->n_voices; n++)
		W->chan[n] = -1;
	W->event = 0;
	return W;
}

/* mssimpl.asm's _DATA at Ld1c44 and _BSS at L11fea4, the quick API's */
HAUDIO	quicklist;	/* the sounds loaded, NULL: quickinit links a sound to it and leaves it */
static S32	quicklocked;	/* the quick API's data locked */
S32	quickstarted;	/* the API started, 2 where it started MSS */
HDIGDRIVER	quickdig;
HMDIDRIVER	quickmdi;

/* quickunlock is mssimpl.asm L94eb0, dead code in MSS: the quick API's code unlocked, on DOS */
void
quickunlock(void)
{
	if (quicklocked)
		quicklocked = 0;
}

/*
 * AIL_API_quick_set_volume is mssimpl.asm's: the sound's volume and
 * extravol, a sample's pan or the milliseconds a sequence's volume
 * takes, -1 for none, set on the sound playing.
 */
void
AIL_API_quick_set_volume(HAUDIO audio, S32 volume, S32 extravol)
{
	if (audio == NULL)
		return;
	audio->volume = volume;
	audio->extravol = extravol;
	if (AIL_quick_status(audio) != QSTAT_PLAYING)
		return;
	switch ((U32)audio->type) {
	case 1:
		if (audio->volume != -1)
			AIL_set_sequence_volume(audio->handle, audio->volume, audio->extravol == -1 ? 0 : audio->extravol);
		break;
	case 2:
		if (audio->volume != -1)
			AIL_set_sample_volume(audio->handle, audio->volume);
		if (audio->extravol != -1)
			AIL_set_sample_pan(audio->handle, audio->extravol);
		break;
	}
}

/*
 * AIL_API_quick_set_speed is mssimpl.asm's: the sound's speed, a
 * sequence's tempo or a sample's rate, -1 for its own, set on the sound
 * playing.
 */
void
AIL_API_quick_set_speed(HAUDIO audio, S32 speed)
{
	if (audio == NULL)
		return;
	audio->speed = speed;
	if (speed == -1 || AIL_quick_status(audio) != QSTAT_PLAYING)
		return;
	switch ((U32)audio->type) {
	case 1:
		AIL_set_sequence_tempo(audio->handle, audio->speed, 0);
		break;
	case 2:
		AIL_set_sample_playback_rate(audio->handle, audio->speed);
		break;
	}
}

/* AIL_API_quick_status is mssimpl.asm's: the sound's QSTAT_, done for NULL */
S32
AIL_API_quick_status(HAUDIO audio)
{
	if (audio == NULL)
		return QSTAT_DONE;
	return audio->status;
}

/*
 * AIL_API_quick_load_and_play is mssimpl.asm's: the sound of the file
 * loaded and played loop_count times, 0 for ever, and where
 * wait_request asks, waited for to its end, or NULL.
 */
HAUDIO
AIL_API_quick_load_and_play(char *filename, U32 loop_count, S32 wait_request)
{
	HAUDIO audio;

	audio = AIL_quick_load(filename);
	if (audio == NULL)
		return NULL;
	if (!AIL_quick_play(audio, loop_count)) {
		quickunload(audio);
		return NULL;
	}
	if (wait_request && loop_count != 0)
		switch ((U32)audio->type) {
		case 1:
			while (AIL_sequence_status(audio->handle) == SEQ_PLAYING)
				;
			break;
		case 2:
			while (AIL_sample_status(audio->handle) == SMP_PLAYING)
				;
			break;
		}
	return audio;
}

/* AIL_API_quick_halt is mssimpl.asm's: the sound's sequence or sample ended and let go */
void
AIL_API_quick_halt(HAUDIO audio)
{
	if (audio == NULL)
		return;
	AIL_lock();
	if (audio->handle != NULL) {
		switch ((U32)audio->type) {
		case 1:
			AIL_end_sequence(audio->handle);
			break;
		case 2:
			AIL_end_sample(audio->handle);
			break;
		}
		audio->handle = NULL;
	}
	AIL_unlock();
}

/*
 * quicksampleend is mssimpl.asm L95860, the callback at the end of a
 * sound's sample: the sound done, its sample released.
 */
static void AILCALLBACK
quicksampleend(HSAMPLE S)
{
	HAUDIO audio;

	audio = (HAUDIO)(uintptr_t)(U32)AIL_sample_user_data(S, 0);
	audio->handle = NULL;
	audio = (HAUDIO)(uintptr_t)(U32)AIL_sample_user_data(S, 0);
	audio->status = QSTAT_DONE;
	AIL_release_sample_handle(S);
}

/*
 * quicksequenceend is mssimpl.asm L958a0, the callback at the end of a
 * sound's sequence: the sound done, its sequence released.
 */
static void AILCALLBACK
quicksequenceend(HSEQUENCE S)
{
	HAUDIO audio;

	audio = (HAUDIO)(uintptr_t)(U32)AIL_sequence_user_data(S, 0);
	audio->handle = NULL;
	audio = (HAUDIO)(uintptr_t)(U32)AIL_sequence_user_data(S, 0);
	audio->status = QSTAT_DONE;
	AIL_release_sequence_handle(S);
}

/*
 * AIL_API_quick_play is mssimpl.asm's: the sound played loop_count
 * times, 0 for ever, at its speed and volume, on a sequence or a sample
 * of the quick API's drivers. It gives 1, or 0. A sequence that fails
 * to start stays the sound's, released.
 */
S32
AIL_API_quick_play(HAUDIO audio, U32 loop_count)
{
	if (audio == NULL)
		return 0;
	if (audio->handle != NULL)
		AIL_quick_halt(audio);
	switch ((U32)audio->type) {
	case 1:
		audio->handle = AIL_allocate_sequence_handle(quickmdi);
		if (audio->handle == NULL)
			return 0;
		if (AIL_init_sequence(audio->handle, audio->data, 0) != 1) {
			AIL_release_sequence_handle(audio->handle);
			return 0;
		}
		AIL_set_sequence_user_data(audio->handle, 0, (S32)(uintptr_t)audio);
		AIL_register_sequence_callback(audio->handle, quicksequenceend);
		if (audio->speed != -1)
			AIL_set_sequence_tempo(audio->handle, audio->speed, 0);
		if (audio->volume != -1)
			AIL_set_sequence_volume(audio->handle, audio->volume, audio->extravol == -1 ? 0 : audio->extravol);
		AIL_set_sequence_loop_count(audio->handle, loop_count);
		audio->status = QSTAT_PLAYING;
		AIL_start_sequence(audio->handle);
		return 1;
	case 2:
		audio->handle = AIL_allocate_sample_handle(quickdig);
		if (audio->handle == NULL)
			return 0;
		AIL_init_sample(audio->handle);
		if (!AIL_set_sample_file(audio->handle, audio->data, -1)) {
			AIL_release_sample_handle(audio->handle);
			return 0;
		}
		AIL_set_sample_user_data(audio->handle, 0, (S32)(uintptr_t)audio);
		AIL_register_EOS_callback(audio->handle, quicksampleend);
		if (audio->speed != -1)
			AIL_set_sample_playback_rate(audio->handle, audio->speed);
		if (audio->volume != -1)
			AIL_set_sample_volume(audio->handle, audio->volume);
		if (audio->extravol != -1)
			AIL_set_sample_pan(audio->handle, audio->extravol);
		AIL_set_sample_loop_count(audio->handle, loop_count);
		audio->status = QSTAT_PLAYING;
		AIL_start_sample(audio->handle);
		return 1;
	}
	return 0;
}

/*
 * quickfree is mssimpl.asm L952e0, mssapi.asm L71db0's: the sound
 * halted, its file freed but where another sound of the list holds it,
 * the sound taken from the list and freed.
 */
void
quickfree(HAUDIO audio)
{
	HAUDIO a;

	if (audio == NULL)
		return;
	AIL_lock();
	if (audio->handle != NULL) {
		switch ((U32)audio->type) {
		case 1:
			AIL_end_sequence(audio->handle);
			break;
		case 2:
			AIL_end_sample(audio->handle);
			break;
		}
		audio->handle = NULL;
	}
	AIL_unlock();
	if (audio->data != NULL) {
		for (a = quicklist; a != NULL; a = a->next)
			if (a->data == audio->data && a != audio)
				break;
		if (a == NULL)
			AIL_mem_free_lock(audio->data);
		audio->data = NULL;
	}
	if (audio == quicklist) {
		quicklist = audio->next;
		AIL_mem_free_lock(audio);
		return;
	}
	for (a = quicklist; a != NULL; a = a->next)
		if (a->next == audio) {
			a->next = audio->next;
			AIL_mem_free_lock(audio);
			return;
		}
	AIL_mem_free_lock(audio);
}

/*
 * quickinit is mssimpl.asm L95490: the sound of a file read, of a VOC,
 * WAV or XMIDI file the quick API's drivers play, loaded and set to its
 * own speed and volume, or unloaded, NULL and the error set.
 */
static HAUDIO
quickinit(HAUDIO audio)
{
	char *d;

	d = audio->data;
	if (d == NULL) {
		quickunload(audio);
		strcpy(AIL_error, "File not found\n");
		return NULL;
	}
	if (samename(d, "Creative", 8) || samename(d + 8, "WAVE", 4))
		audio->type = 2;
	else if (samename(d, "FORM", 4) && samename(d + 8, "XDIR", 4))
		audio->type = 1;
	else {
		quickunload(audio);
		strcpy(AIL_error, "Unknown file type\n");
		return NULL;
	}
	if (audio->type == 1 && quickmdi == NULL) {
		quickunload(audio);
		strcpy(AIL_error, "XMIDI support not enabled\n");
		return NULL;
	}
	if (audio->type == 2 && quickdig == NULL) {
		quickunload(audio);
		strcpy(AIL_error, "Digital support not enabled\n");
		return NULL;
	}
	audio->status = QSTAT_LOADED;
	audio->speed = -1;
	audio->volume = -1;
	audio->extravol = -1;
	audio->next = quicklist;
	return audio;
}

/* AIL_API_quick_copy is mssimpl.asm's: a sound of the file of audio, or NULL and the error set */
HAUDIO
AIL_API_quick_copy(HAUDIO audio)
{
	HAUDIO a;

	a = AIL_mem_alloc_lock(sizeof *a);
	if (a == NULL) {
		strcpy(AIL_error, "Out of memory\n");
		return NULL;
	}
	memset(a, 0, sizeof *a);
	a->data = audio->data;
	return quickinit(a);
}

/* AIL_API_quick_load is mssimpl.asm's: the sound of the file, read, or NULL and the error set */
HAUDIO
AIL_API_quick_load(char *filename)
{
	HAUDIO a;

	a = AIL_mem_alloc_lock(sizeof *a);
	if (a == NULL) {
		strcpy(AIL_error, "Out of memory\n");
		return NULL;
	}
	memset(a, 0, sizeof *a);
	a->data = AIL_file_read(filename, NULL);
	return quickinit(a);
}

/*
 * AIL_API_quick_unload is mssimpl.asm's, MSS's AIL_quick_handles, which
 * its trace names otherwise: the quick API's drivers, where pdig and
 * pmdi are set.
 */
void
AIL_API_quick_unload(HDIGDRIVER *pdig, HMDIDRIVER *pmdi)
{
	if (pdig != NULL)
		*pdig = quickdig;
	if (pmdi != NULL)
		*pmdi = quickmdi;
}

/*
 * AIL_API_quick_shutdown is mssimpl.asm's: the sounds of the list
 * unloaded, MSS shut down where the quick API started it, the API
 * stopped, where it started a driver.
 */
void
AIL_API_quick_shutdown(void)
{
	if (!quickstarted || (quickmdi == NULL && quickdig == NULL))
		return;
	while (quicklist != NULL)
		quickunload(quicklist);
	if (quickstarted == 2)
		AIL_shutdown();
	quickstarted = 0;
	quickmdi = NULL;
	quickdig = NULL;
}

/* quicklock is mssimpl.asm L958e0: the quick API's data locked, on DOS its code too */
static void
quicklock(void)
{
	if (quicklocked)
		return;
	AIL_vmm_lock(&quickmdi, 4);
	AIL_vmm_lock(&quickdig, 4);
	AIL_vmm_lock(&quicklist, 4);
	AIL_vmm_lock(&quickstarted, 4);
	quicklocked = 1;
}

/*
 * AIL_API_quick_startup is mssimpl.asm L95750, dead code in LBA2.DOS:
 * the quick API started, MSS by start, the MIDI driver of MDI.INI and
 * the digital driver of DIG.INI installed as use_MIDI and use_digital
 * ask, at the output's rate, bits and channels where they are set. It
 * gives 1, or 0 and MSS shut down where it started it.
 */
S32
AIL_API_quick_startup(S32 (AILCALL *start)(void), S32 use_digital, S32 use_MIDI, U32 output_rate, S32 output_bits, S32 output_channels)
{
	if (quickstarted)
		return 0;
	quickstarted = (start() != 0) + 1;
	quicklock();
	if (!use_digital && !use_MIDI)
		return 0;
	quickmdi = NULL;
	quickdig = NULL;
	if (use_MIDI && AIL_install_MDI_INI(&quickmdi) != AIL_INIT_SUCCESS) {
		if (quickstarted == 2)
			AIL_shutdown();
		quickstarted = 0;
		return 0;
	}
	if (output_rate != 0)
		AIL_set_preference(DIG_HARDWARE_SAMPLE_RATE, output_rate);
	if (output_bits != 0)
		AIL_set_preference(DIG_USE_16_BITS, output_bits == 16);
	if (output_channels != 0)
		AIL_set_preference(DIG_USE_STEREO, output_channels == 2);
	if (use_digital && AIL_install_DIG_INI(&quickdig) != AIL_INIT_SUCCESS) {
		if (quickstarted == 2)
			AIL_shutdown();
		quickstarted = 0;
		return 0;
	}
	return 1;
}

/* mssimpl.asm's _DATA at Ld1c50, the streams' */
static S32	streamlocked;	/* the streams' code locked, on DOS */
static HSTREAM	streams;	/* the streams open, the last opened first */
static HTIMER	streamtimer;	/* their service, 16 times a second */
static S32	streamserving;	/* streamserve's calls in progress */
static S32	streambusy;	/* AIL_API_service_stream's calls in progress */

/*
 * streamread is mssimpl.asm L96080: the stream's file read into its
 * buffer buf from *pos, as much as the data has left, a read takes and
 * the buffer holds, *pos moved past it. A read short of it marks the
 * stream in error. At the data's end the stream ends where it plays its
 * last loop, or pads its last block with silence, then seeks the data's
 * start for the next loop. It gives the bytes read and padded.
 */
static S32
streamread(HSTREAM s, U32 buf, S32 *pos)
{
	S32 n, got, pad;
	U8 *p;

	n = s->totallen - s->totalread;
	if (n > s->readsize)
		n = s->readsize;
	if (n > s->bufsize - *pos)
		n = s->bufsize - *pos;
	got = n;
	if (n != 0)
		got = mssread(s->fileh, s->bufs[buf] + *pos, n);
	s->totalread += got;
	*pos += got;
	if (n != got)
		s->error = 1;
	if (s->totallen - s->totalread != 0)
		return got;
	if (s->loopsleft == 1) {
		s->alldone = 1;
		return got;
	}
	if (s->padded == -1)
		s->padded = 0;
	pad = s->padding - s->padded;
	if (pad > s->bufsize - *pos)
		pad = s->bufsize - *pos;
	p = s->bufs[buf] + *pos;
	memset(p, 0, pad);
	*pos += pad;
	got += pad;
	s->padded += pad;
	if (s->padded != s->padding)
		return got;
	if (s->loopsleft != 0)
		s->loopsleft--;
	s->padded = -1;
	s->totalread = 0;
	mssseek(s->fileh, s->startpos, 0);
	return got;
}

/*
 * streamfeed is mssimpl.asm L96a80: the stream's buffer read, where it
 * holds data or the data all came, given to its sample, which a
 * preloaded stream starts playing at once. The buffers turn. It gives
 * the sample's buffer loaded, or -1.
 */
static S32
streamfeed(HSTREAM s)
{
	S32 b;

	if (s->size1 == 0 && s->alldone != 1)
		return -1;
	if (s->playcontrol != 1)
		return -1;
	if (s->preload) {
		AIL_set_sample_address(s->samp, s->bufs[0], s->size1);
		AIL_start_sample(s->samp);
		s->noback = 4;
		s->loadedsome = 1;
		return -1;
	}
	b = AIL_sample_buffer_ready(s->samp);
	if (b == -1)
		return -1;
	AIL_load_sample_buffer(s->samp, b, s->bufs[s->buf1], s->size1);
	s->loadedsome = 1;
	s->bufstart += s->size1;
	if (s->alldone == 1 && s->size1 == 0)
		s->alldone = 2;
	s->buf1 = s->buf2;
	s->buf2 = s->buf3;
	s->buf3++;
	if (s->buf3 == 3)
		s->buf3 = 0;
	s->size1 = s->size2;
	s->size2 = s->size3;
	s->size3 = 0;
	return b;
}

/*
 * streamserve is mssimpl.asm L96a20, the streams' timer and their
 * samples' callback at the end of a buffer: up to two buffers fed to
 * each stream's sample, but where its service is in progress.
 */
static void AILCALLBACK
streamserve(U32 user)
{
	HSTREAM s;

	(void)user;
	streamserving++;
	if (streamserving == 1)
		for (s = streams; s != NULL; s = s->next) {
			if (++s->noback == 1 && streamfeed(s) != -1)
				streamfeed(s);
			s->noback--;
		}
	streamserving--;
}

/* the samples' callback at the end of a buffer, streamserve */
static void AILCALLBACK
streamserveeob(HSAMPLE S)
{
	streamserve((U32)(uintptr_t)S);
}

/* streamend is mssimpl.asm L969f0: the stream's callback at its sample's end */
static void AILCALLBACK
streamend(HSAMPLE S)
{
	HSTREAM s;

	s = (HSTREAM)(uintptr_t)(U32)AIL_sample_user_data(S, 0);
	if (s != NULL && s->callback != NULL)
		s->callback(s);
}

/*
 * streamformat is mssimpl.asm L966c0: the stream's WAV file read up to
 * its data, its format, rate and block's bytes set in the stream and its
 * sample: mono or stereo, 8 bits unsigned, 16 signed or IMA ADPCM of 4.
 * The data's bytes go down to whole frames, and IMA ADPCM pads its last
 * block. It gives 1, or 0 for a file of another kind. FIXED: a block of
 * 0 bytes in IMA ADPCM has the assembly's division fault: the C's
 * padding is 0.
 */
static S32
streamformat(HSTREAM s)
{
	U8 l0[4], l4[4], l8[4];
	U32 n, bits, chans, end;

	memset(l8, 0, sizeof l8);
	mssread(s->fileh, l8, 4);
	if (u32at(l8) != 0x46464952)
		return 0;
	mssread(s->fileh, l8, 4);
	mssread(s->fileh, l8, 4);
	if (u32at(l8) != 0x45564157)
		return 0;
	mssread(s->fileh, l8, 4);
	while (u32at(l8) != 0x20746d66) {
		if (mssread(s->fileh, l8, 4) != 4)
			return 0;
		n = (u32at(l8) + 1) & ~1u;
		mssseek(s->fileh, n, 1);
		mssread(s->fileh, l8, 4);
	}
	mssread(s->fileh, l4, 4);
	end = u32at(l4) + mssseek(s->fileh, 0, 1);
	mssread(s->fileh, l8, 4);
	if ((U16)u32at(l8) != 1 && (U16)u32at(l8) != 0x11)
		return 0;
	chans = u32at(l8) >> 16;
	mssread(s->fileh, l0, 4);
	mssread(s->fileh, l8, 4);
	mssread(s->fileh, l8, 4);
	s->blocksize = u32at(l8) & 0xffff;
	bits = u32at(l8) >> 16;
	mssseek(s->fileh, end, 0);
	mssread(s->fileh, l8, 4);
	while (u32at(l8) != 0x61746164) {
		if (mssread(s->fileh, l8, 4) != 4)
			return 0;
		n = (u32at(l8) + 1) & ~1u;
		mssseek(s->fileh, n, 1);
		mssread(s->fileh, l8, 4);
	}
	mssread(s->fileh, &s->totallen, 4);
	if (bits == 4)
		s->totallen &= ~(4*chans - 1);
	else
		s->totallen &= ~((bits*chans >> 3) - 1);
	s->startpos = mssseek(s->fileh, 0, 1);
	if (bits == 4) {
		s->fileflags = DIG_PCM_SIGN;
		s->filetype = DIG_F_ADPCM_MASK|DIG_F_16BITS_MASK;
	} else if (bits == 8) {
		s->fileflags = 0;
		s->filetype = DIG_F_MONO_8;
	} else if (bits == 16) {
		s->fileflags = DIG_PCM_SIGN;
		s->filetype = DIG_F_MONO_16;
	} else
		return 0;
	if (chans == 2)
		s->filetype |= DIG_F_STEREO_MASK;
	s->filerate = u32at(l0);
	s->datarate = bits * u32at(l0) * chans >> 3;
	s->padding = 0;
	if ((s->filetype & DIG_F_ADPCM_MASK) && s->blocksize != 0) {
		s->padding = (U32)s->totallen % s->blocksize;
		if (s->padding != 0)
			s->padding = s->blocksize - s->padding;
	}
	s->padded = -1;
	AIL_set_sample_playback_rate(s->samp, s->filerate);
	AIL_set_sample_type(s->samp, s->filetype, s->fileflags);
	AIL_set_sample_adpcm_block_size(s->samp, s->blocksize);
	return 1;
}

/*
 * streamlock is mssimpl.asm L96b80, dead code in MSS: the
 * streams' code and data locked.
 */
void
streamlock(void)
{
	if (streamlocked)
		return;
	AIL_vmm_lock(&streams, 4);
	AIL_vmm_lock(&streamtimer, 4);
	AIL_vmm_lock(&streamserving, 4);
	streamlocked = 1;
}

/*
 * streamdone is mssimpl.asm L95950, dead code in MSS: every
 * stream closed, the streams' code unlocked.
 */
void
streamdone(void)
{
	while (streams != NULL)
		AIL_close_stream(streams);
	if (streamlocked)
		streamlocked = 0;
}

/*
 * AIL_API_stream_user_data is mssimpl.asm's: the stream's value of
 * index, the next stream's address for 8, 0 for a NULL stream. FIXED:
 * an index past 8 has the assembly read past the stream: the C gives 0.
 */
S32
AIL_API_stream_user_data(HSTREAM s, U32 index)
{
	if (s == NULL)
		return 0;
	if (index < 8)
		return s->user_data[index];
	if (index == 8)
		return (S32)(uintptr_t)s->next;
	return 0;
}

/*
 * AIL_API_set_stream_user_data is mssimpl.asm's: the stream's value of
 * index set, the next stream's address for 8. FIXED: an index past 8 has
 * the assembly write past the stream: the C leaves it.
 */
void
AIL_API_set_stream_user_data(HSTREAM s, U32 index, S32 value)
{
	if (s == NULL)
		return;
	if (index < 8)
		s->user_data[index] = value;
	else if (index == 8)
		s->next = (HSTREAM)(uintptr_t)(U32)value;
}

/*
 * AIL_API_register_stream_callback is mssimpl.asm's: the callback at the
 * stream's end, the old one given, or -1 for a NULL stream.
 */
AILSTREAMCB
AIL_API_register_stream_callback(HSTREAM s, AILSTREAMCB callback)
{
	AILSTREAMCB old;

	if (s == NULL)
		return (AILSTREAMCB)(uintptr_t)0xffffffff;
	old = s->callback;
	s->callback = callback;
	return old;
}

/*
 * AIL_API_stream_info is mssimpl.asm's: the stream's rate, format and
 * data's bytes, and the memory of its buffers, where asked.
 */
void
AIL_API_stream_info(HSTREAM s, S32 *datarate, S32 *sndtype, S32 *length, S32 *memory)
{
	if (s == NULL)
		return;
	if (datarate != NULL)
		*datarate = s->filerate;
	if (sndtype != NULL)
		*sndtype = s->filetype;
	if (length != NULL)
		*length = s->totallen;
	if (memory != NULL)
		*memory = s->bufsize * (s->preload ? 1 : 3);
}

/* AIL_API_stream_loop_count is mssimpl.asm's: the stream's plays left, -1 for a NULL stream */
S32
AIL_API_stream_loop_count(HSTREAM s)
{
	if (s == NULL)
		return -1;
	if (s->preload)
		return AIL_sample_loop_count(s->samp);
	return s->loopsleft;
}

/* AIL_API_set_stream_loop_count is mssimpl.asm's: the stream's plays, 0 for ever */
void
AIL_API_set_stream_loop_count(HSTREAM s, S32 count)
{
	if (s == NULL)
		return;
	if (s->preload)
		AIL_set_sample_loop_count(s->samp, count);
	else
		s->loopsleft = count;
}

/* AIL_API_stream_playback_rate is mssimpl.asm's: the sample's rate, -1 for a NULL stream */
S32
AIL_API_stream_playback_rate(HSTREAM s)
{
	if (s == NULL)
		return -1;
	return AIL_sample_playback_rate(s->samp);
}

/* AIL_API_set_stream_playback_rate is mssimpl.asm's: the sample's rate */
void
AIL_API_set_stream_playback_rate(HSTREAM s, S32 rate)
{
	if (s != NULL)
		AIL_set_sample_playback_rate(s->samp, rate);
}

/* AIL_API_stream_pan is mssimpl.asm's: the sample's pan, -1 for a NULL stream */
S32
AIL_API_stream_pan(HSTREAM s)
{
	if (s == NULL)
		return -1;
	return AIL_sample_pan(s->samp);
}

/* AIL_API_stream_volume is mssimpl.asm's: the sample's volume, -1 for a NULL stream */
S32
AIL_API_stream_volume(HSTREAM s)
{
	if (s == NULL)
		return -1;
	return AIL_sample_volume(s->samp);
}

/* AIL_API_set_stream_pan is mssimpl.asm's: the sample's pan */
void
AIL_API_set_stream_pan(HSTREAM s, S32 pan)
{
	if (s != NULL)
		AIL_set_sample_pan(s->samp, pan);
}

/* AIL_API_set_stream_volume is mssimpl.asm's: the sample's volume */
void
AIL_API_set_stream_volume(HSTREAM s, S32 volume)
{
	if (s != NULL)
		AIL_set_sample_volume(s->samp, volume);
}

/*
 * AIL_API_pause_stream is mssimpl.asm's: the stream paused, its sample
 * stopped where it played, or going on, its sample resumed where pause
 * stopped it, or started where it stands stopped.
 */
void
AIL_API_pause_stream(HSTREAM s, S32 onoff)
{
	if (s == NULL)
		return;
	if (onoff) {
		if (AIL_stream_status(s) == SMP_PLAYING) {
			AIL_stop_sample(s->samp);
			s->playcontrol |= 0x18;
		} else
			s->playcontrol |= 0x08;
		return;
	}
	if ((s->playcontrol & 7) == 0) {
		AIL_start_stream(s);
		return;
	}
	if (s->playcontrol & 0x10)
		AIL_resume_sample(s->samp);
	s->playcontrol &= ~0x18;
	streamserve(0);
}

/*
 * AIL_API_start_stream is mssimpl.asm's: the stream started from its
 * start, a preloaded one its sample started again where it was loaded,
 * the others' buffers fed at once.
 */
void
AIL_API_start_stream(HSTREAM s)
{
	if (s == NULL)
		return;
	if (s->preload) {
		if (s->loadedsome)
			AIL_start_sample(s->samp);
	} else {
		if (s->loadedsome)
			AIL_set_stream_position(s, 0);
		streamserve(0);
	}
	s->playcontrol = 1;
}

/*
 * AIL_API_stream_position is mssimpl.asm's: the stream's position in
 * its data, the bytes loaded into the sample less those the sample has
 * left, within the data's bytes, or -1 for an error or a NULL
 * stream. FIXED: data of 0 bytes have the assembly's division fault:
 * the C takes 0 for the loaded bytes.
 */
S32
AIL_API_stream_position(HSTREAM s)
{
	U32 pos0, len0, pos1, len1;
	S32 r;

	if (s == NULL || s->error)
		return -1;
	if (s->preload)
		return AIL_sample_position(s->samp);
	AIL_sample_buffer_info(s->samp, &pos0, &len0, &pos1, &len1);
	if (s->totallen + 2*s->bufsize < s->bufstart)
		s->bufstart = s->totallen == 0 ? 0 : s->bufstart % s->totallen;
	r = s->bufstart - (len0 - pos0) - (len1 - pos1);
	return (U32)r % ((U32)s->totallen + 1);
}

/*
 * AIL_API_set_stream_position is mssimpl.asm's: the stream's position
 * in its data, at a block's start in IMA ADPCM, its data's bytes at
 * most. A preloaded stream moves its sample. The others restart their
 * sample where it was loaded, as it was, seek their file and read their
 * buffers anew, the bytes due after a seek at the next service.
 */
void
AIL_API_set_stream_position(HSTREAM s, S32 offset)
{
	S32 rate, volume, pan;
	U32 q;

	if (s == NULL)
		return;
	/* FIXED: a block of 0 bytes has the assembly's division fault: the C keeps the offset. */
	if ((s->filetype & DIG_F_ADPCM_MASK) && s->blocksize != 0) {
		q = (U32)offset / s->blocksize * s->blocksize;
		if ((U32)offset - q > s->blocksize >> 1)
			q += s->blocksize;
		offset = q;
	}
	if (offset > s->totallen)
		offset = s->totallen;
	if (s->preload) {
		AIL_set_sample_position(s->samp, offset);
		return;
	}
	if (s->loadedsome) {
		rate = AIL_sample_playback_rate(s->samp);
		volume = AIL_sample_volume(s->samp);
		pan = AIL_sample_pan(s->samp);
		AIL_end_sample(s->samp);
		AIL_init_sample(s->samp);
		AIL_set_sample_playback_rate(s->samp, rate);
		AIL_set_sample_type(s->samp, s->filetype, s->fileflags);
		AIL_set_sample_adpcm_block_size(s->samp, s->blocksize);
		AIL_set_sample_volume(s->samp, volume);
		AIL_set_sample_pan(s->samp, pan);
	}
	s->totalread = offset;
	s->bufstart = offset;
	mssseek(s->fileh, offset + s->startpos, 0);
	s->buf1 = 0;
	s->buf2 = 1;
	s->buf3 = 2;
	s->size1 = 0;
	s->size2 = 0;
	s->size3 = 0;
	s->loadedsome = 0;
	s->readatleast = s->primeamount;
	s->noback++;
	if (s->playcontrol != 1)
		s->playcontrol = 0;
	s->alldone = 0;
	s->noback--;
}

/*
 * AIL_API_stream_status is mssimpl.asm's: SMP_PLAYING for a stream
 * started before its first buffer, otherwise its sample's status, or -1
 * for an error or a NULL stream.
 */
S32
AIL_API_stream_status(HSTREAM s)
{
	if (s == NULL || s->error)
		return -1;
	if (s->playcontrol == 1 && !s->loadedsome)
		return SMP_PLAYING;
	return AIL_sample_status(s->samp);
}

/*
 * AIL_API_close_stream is mssimpl.asm's: the stream out of the list, the
 * streams' timer released after the last, its sample released, its
 * buffers freed, its file closed where it opened it.
 */
void
AIL_API_close_stream(HSTREAM s)
{
	HSTREAM p;

	if (s == NULL || s->samp == NULL)
		return;
	if (s == streams)
		streams = s->next;
	else
		for (p = streams; p != NULL; p = p->next)
			if (p->next == s) {
				p->next = s->next;
				break;
			}
	if (streams == NULL) {
		AIL_release_timer_handle(streamtimer);
		streamtimer = 0;
	}
	AIL_release_sample_handle(s->samp);
	if (s->bufs[0] != NULL)
		AIL_mem_free_lock(s->bufs[0]);
	if (s->bufs[1] != NULL)
		AIL_mem_free_lock(s->bufs[1]);
	if (s->bufs[2] != NULL)
		AIL_mem_free_lock(s->bufs[2]);
	if (!s->closed)
		mssclose(s->fileh);
	memset(s, 0, sizeof *s);
	AIL_mem_free_lock(s);
}

/*
 * AIL_API_open_stream is mssimpl.asm's: a stream of the WAV file
 * filename, or of the file of the handle written after four
 * backslashes, played through a sample of the driver. Its three buffers
 * share stream_mem, or each holds a quarter of a second, or the least
 * buffer at the file's rate where that is more, in pages of 4096 bytes.
 * Data that leave less than three pages after the buffers go whole into
 * one, played as a sample.
 * The first stream starts the streams' timer, 16 times a second. It
 * gives the stream, or NULL and the error set.
 */
HSTREAM
AIL_API_open_stream(HDIGDRIVER dig, char *filename, S32 stream_mem)
{
	HSTREAM s;
	char *p;
	S32 min, size;
	U32 h;
	int neg;

	if (dig == NULL || filename == NULL)
		return NULL;
	s = AIL_mem_alloc_lock(sizeof *s);
	if (s == NULL) {
		strcpy(AIL_error, "Out of memory\n");
		return NULL;
	}
	memset(s, 0, sizeof *s);
	if (samename("\\\\\\\\", filename, 4)) {
		p = filename + 4;
		neg = 0;
		if (*p == '-') {
			neg = 1;
			p++;
		}
		for (h = 0; (U8)*p >= '0' && (U8)*p <= '9'; p++)
			h = 10*h + (*p - '0');
		if (neg)
			h = -h;
		s->closed = 1;
		s->fileh = h;
	} else
		s->fileh = mssopen(filename, 0);
	if (s->fileh == -1) {
		strcpy(AIL_error, "Error opening file.");
		AIL_mem_free_lock(s);
		return NULL;
	}
	s->samp = AIL_allocate_sample_handle(dig);
	if (s->samp == NULL) {
		strcpy(AIL_error, "Unable to obtain a sample handle.");
		goto close;
	}
	AIL_init_sample(s->samp);
	if (!streamformat(s)) {
		strcpy(AIL_error, "Error getting sound format.");
		goto release;
	}
	min = AIL_minimum_sample_buffer_size(dig, s->filerate, s->fileflags);
	if (stream_mem == 0) {
		s->bufsize = s->datarate >> 2;
		if (min > s->bufsize)
			s->bufsize = min;
		size = s->bufsize;
	} else
		size = stream_mem / 3;
	s->bufsize = (size + 0xfff) & ~0xfff;
	if (s->bufsize == 0)
		s->bufsize = 0x1000;
	if (s->totallen - 3*s->bufsize < 0x3000) {
		s->bufsize = s->totallen;
		s->primeamount = s->totallen;
		s->bufs[0] = AIL_mem_alloc_lock(s->totallen);
		if (s->bufs[0] == NULL)
			goto nomem;
		s->preload = 1;
	} else {
		s->primeamount = 2*min;
		if (2*s->bufsize > s->primeamount)
			s->primeamount = 2*s->bufsize;
		s->bufs[0] = AIL_mem_alloc_lock(s->bufsize);
		if (s->bufs[0] == NULL)
			goto nomem;
		s->bufs[1] = AIL_mem_alloc_lock(s->bufsize);
		if (s->bufs[1] == NULL) {
			AIL_mem_free_lock(s->bufs[0]);
			goto nomem;
		}
		s->bufs[2] = AIL_mem_alloc_lock(s->bufsize);
		if (s->bufs[2] == NULL)
			goto freebufs;
	}
	AIL_set_sample_user_data(s->samp, 0, (S32)(uintptr_t)s);
	AIL_register_EOB_callback(s->samp, streamserveeob);
	AIL_register_EOS_callback(s->samp, streamend);
	s->buf2 = 1;
	s->buf3 = 2;
	s->readsize = s->bufsize / 2;
	s->readatleast = s->primeamount;
	s->loopsleft = 1;
	if (streams != NULL) {
		s->next = streams;
		streams = s;
		return s;
	}
	streams = s;
	streamtimer = AIL_register_timer(streamserve);
	if (streamtimer == -1) {
		/*
		 * FIXED: the assembly leaves the stream it frees at the head of
		 * the list, which the streams' service and the next stream
		 * then read: the C empties the list.
		 */
		streams = NULL;
		strcpy(AIL_error, "Out of timer handles.");
		AIL_mem_free_lock(s->bufs[2]);
		goto freebufs;
	}
	AIL_set_timer_frequency(streamtimer, 16);
	AIL_start_timer(streamtimer);
	return s;

freebufs:
	AIL_mem_free_lock(s->bufs[0]);
	AIL_mem_free_lock(s->bufs[1]);
nomem:
	strcpy(AIL_error, "Out of memory.");
release:
	AIL_release_sample_handle(s->samp);
close:
	if (!s->closed)
		mssclose(s->fileh);
	AIL_mem_free_lock(s);
	return NULL;
}

/*
 * AIL_API_service_stream is mssimpl.asm's: the stream's buffers read
 * from its file, the one it reads, then the next where its sample used
 * up a buffer and the one after where it used up both, each by reads
 * until one gives 0 bytes, the bytes due after a seek at least or, with
 * fillup, to the buffer's end. A preloaded stream's file closed after.
 * It gives the bytes read, or -1 for an error, an ended stream, one
 * whose sample is NULL and a service in progress.
 */
S32
AIL_API_service_stream(HSTREAM s, S32 fillup)
{
	U32 pos0, len0, pos1, len1;
	S32 total, n, second, third;

	total = 0;
	second = 0;
	third = 0;
	if (s == NULL)
		return -1;
	streambusy++;
	if (streambusy != 1 || s->error || s->alldone || s->samp == NULL) {
		streambusy--;
		return -1;
	}
	s->noback++;
	if (s->noback != 1) {
		streambusy--;
		s->noback--;
		return total;
	}
	AIL_sample_buffer_info(s->samp, &pos0, &len0, &pos1, &len1);
	if (pos0 == len0 && pos1 == len1) {
		second = 1;
		third = 1;
		s->readatleast = s->primeamount;
	} else if (pos0 == len0 || pos1 == len1) {
		s->readatleast = s->primeamount;
		second = 1;
	}
	do {
		n = streamread(s, s->buf1, &s->size1);
		if (s->error)
			goto error;
		total += n;
	} while (n != 0 && (total < s->readatleast || fillup));
	if (second)
		do {
			n = streamread(s, s->buf2, &s->size2);
			if (s->error)
				goto error;
			total += n;
		} while (n != 0 && (total < s->readatleast || fillup));
	if (third)
		do {
			n = streamread(s, s->buf3, &s->size3);
			if (s->error)
				goto error;
			total += n;
		} while (n != 0 && (total < s->readatleast || fillup));
	s->readatleast = 0;
	if (s->preload && !s->closed) {
		s->closed = 1;
		mssclose(s->fileh);
		s->fileh = -1;
	}
	streambusy--;
	s->noback--;
	return total;
error:
	s->noback--;
	streambusy--;
	return -1;
}
