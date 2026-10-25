#include <stdint.h>
#include <smacker/rad.h>
#include <smacker/smack.h>
#include <smacker/smk.h>
#include <ail/mss.h>
#include <ail/mssint.h>

/*
 * Smacker 3.0h's sound through MSS, smkmss.asm: SmackSoundUseMSS sets
 * the sound's hooks smkc calls, and the clock to MSS's. Each track
 * plays its ring through a sample of MSS's digital driver, from two
 * buffers of about a quarter of a second each, which L8bb20 fills from
 * the ring in turn.
 */

/* Ld08e0 is smkmss.asm Ld08e0: the tracks playing, the last started first */
Smktrack	*Ld08e0;

/* Ld08e4 is smkmss.asm Ld08e4: the digital driver SmackSoundUseMSS takes or L8b860 installs, -1 after L8b860's install fails */
void	*Ld08e4;

/* Ld08e8 is smkmss.asm Ld08e8: whether L8b860 installs a driver from the images, which LBA2 leaves 0 */
U32	Ld08e8;

/* Ld08ec is smkmss.asm Ld08ec: the first driver's image */
void	*Ld08ec;

/* Ld08f0 is smkmss.asm Ld08f0: the clock smkc times the frames by, in milliseconds */
U32	(*Ld08f0)(void);

/* L11fc10 is smkmss.asm L11fc10 to L11fc20: the third driver's image, the second's, then the first's size, the second's and the third's */
void	*L11fc10;
void	*L11fc14;
S32	L11fc18;
S32	L11fc1c;
S32	L11fc20;

/* L11fc30 is smkmss.asm L11fc30: the sound's end, which smkc calls as it leaves a video */
void	(*L11fc30)(void);

static void	*const nodriver = (void*)(intptr_t)-1;

/* track t's format, MSS's */
static S32
format(Smktrack *t)
{
	if (t->bits16)
		return t->stereo ? DIG_F_STEREO_16 : DIG_F_MONO_16;
	return t->stereo ? DIG_F_STEREO_8 : DIG_F_MONO_8;
}

/* L8ba40 is smkmss.asm L8ba40: track t's sample set up anew, its format, rate and volume, t its user data */
static void
L8ba40(Smktrack *t)
{
	AIL_init_sample(t->sample);
	AIL_set_sample_type(t->sample, format(t), t->bits16 ? DIG_PCM_SIGN : 0);
	AIL_set_sample_playback_rate(t->sample, t->rate);
	AIL_set_sample_user_data(t->sample, 0, (S32)(intptr_t)t);
	AIL_set_sample_volume(t->sample, 127);
}

/*
 * L8bb20 is smkmss.asm L8bb20, the hook of the sound's service: each
 * track's sample told behind where it ran out, and where it has a
 * buffer free and the ring holds more than MSS's least buffer, or 4
 * bytes at least after a frame of 0 bytes, as many of its words as a
 * buffer takes copied into it and queued, the clock of the buffers
 * queued begun anew first where it ran out
 */
void
L8bb20(void)
{
	Smktrack *t;
	S32 k;
	U32 now, n;

	for (t = Ld08e0; t != NULL; t = t->next) {
		if (AIL_sample_buffer_info(t->sample, NULL, NULL, NULL, NULL) != 0)
			t->behind = 1;
		if (t->bytes <= t->minbuf && (t->none == 0 || t->bytes <= 3))
			continue;
		k = AIL_sample_buffer_ready(t->sample);
		if ((U32)k > 1)
			continue;
		now = Ld08f0();
		n = t->bytes & ~3u;
		if (n > t->half)
			n = t->half & ~3u;
		t->out = L6c3b0(t->buf[k], t->out, t->ring, t->end, n);
		if (t->since == 0 || AIL_sample_buffer_info(t->sample, NULL, NULL, NULL, NULL) != 0) {
			t->since = now;
			t->sent += t->queued;
			t->queued = 0;
		}
		AIL_load_sample_buffer(t->sample, k, t->buf[k], n);
		t->queued += n;
		t->bytes -= n;
	}
}

/*
 * L8bad0 is smkmss.asm L8bad0, the hook of a track's position: the
 * tracks served, then track t's bytes played: those of the buffers
 * before the clock of the buffers queued began, and of these the bytes
 * of the time since, all of them at most, which ends the clock
 */
U32
L8bad0(Smktrack *t)
{
	uint64_t q;
	U32 now, n;

	L8bb20();
	if (t->since == 0)
		n = t->queued;
	else {
		now = Ld08f0();
		q = (uint64_t)t->persec * (now - t->since) / 1000;
		/*
		 * FIXED: the division faulted where its quotient passed 32
		 * bits, the clock begun 2^32 / persec seconds before or more.
		 * The C takes the quotient as 0xffffffff, all the bytes queued.
		 */
		if (q >> 32) {
			smkfixed++;
			q = 0xffffffff;
		}
		n = (U32)q;
	}
	if (n > t->queued) {
		t->since = 0;
		n = t->queued;
	}
	return t->sent + n;
}

/*
 * L8b860 is smkmss.asm L8b860, the hook of a track's start: track t
 * given a sample of the digital driver, installed first from the
 * images where SmackSoundUseMSS took a NULL one, and its buffers, each
 * of a quarter of a second rounded up to 4 KB and MSS's least buffer at
 * least, t put first among the tracks playing: whether it plays
 */
U8
L8b860(Smktrack *t, U32 flags)
{
	Smktrack *next;
	U32 n;

	if (Ld08e4 == NULL) {
		if (Ld08e8 != 0 && Ld08ec != NULL) {
			AIL_set_preference(DIG_RESAMPLING_TOLERANCE, 0);
			AIL_set_preference(DIG_USE_STEREO, (flags & SMACKNEEDPAN) != 0 || t->stereo != 0);
			AIL_set_preference(DIG_USE_16_BITS, t->bits16 != 0);
			Ld08e4 = AIL_install_DIG_driver_image(Ld08ec, L11fc18, NULL);
			if (Ld08e4 == NULL) {
				Ld08e4 = AIL_install_DIG_driver_image(L11fc14, L11fc1c, NULL);
				if (Ld08e4 == NULL)
					Ld08e4 = AIL_install_DIG_driver_image(L11fc10, L11fc20, NULL);
			}
		}
		if (Ld08e4 == NULL) {
			Ld08e4 = nodriver;
			return 0;
		}
	}
	if (Ld08e4 == nodriver)
		return 0;
	n = AIL_minimum_sample_buffer_size(Ld08e4, t->rate, format(t));
	t->minbuf = (n + 3) & ~3u;
	t->half = ((t->persec >> 2) + 0xfff) & ~0xfffu;
	if (t->minbuf > t->half)
		t->half = t->minbuf;
	t->buf[0] = radmalloc(2 * t->half);
	if (t->buf[0] == NULL)
		return 0;
	AIL_vmm_lock(t->buf[0], 2 * t->half);
	t->sample = AIL_allocate_sample_handle(Ld08e4);
	if (t->sample == NULL) {
		radfree(t->buf[0]);
		return 0;
	}
	t->buf[1] = t->buf[0] + t->half;
	L8ba40(t);
	next = Ld08e0;
	Ld08e0 = t;
	t->next = next;
	return 1;
}

/*
 * L8b7b0 is smkmss.asm L8b7b0, the hook of a track's end: where tracks
 * play, track t's sample ended and given back, its buffers freed, and
 * t taken out of the tracks playing
 */
void
L8b7b0(Smktrack *t)
{
	Smktrack *p;

	if (Ld08e0 == NULL)
		return;
	AIL_end_sample(t->sample);
	AIL_release_sample_handle(t->sample);
	AIL_vmm_unlock(t->buf[0], 2 * t->half);
	radfree(t->buf[0]);
	p = Ld08e0;
	if (p == t) {
		Ld08e0 = p->next;
		return;
	}
	for (; p->next != NULL; p = p->next)
		if (p->next == t) {
			p->next = t->next;
			return;
		}
}

/* L8b830 is smkmss.asm L8b830, the hook of a track's reset: track t's sample ended and set up anew, its counts from 0 */
void
L8b830(Smktrack *t)
{
	AIL_end_sample(t->sample);
	t->sent = 0;
	t->queued = 0;
	t->since = 0;
	L8ba40(t);
}

/*
 * L8b720 is smkmss.asm L8b720, the hook of a track's volume and pan:
 * Smacker's volume, full at 0x8000 and above, and its pan, from 0 at
 * the left to 0x10000 at the right, as MSS's 0 to 127, rounded
 */
void
L8b720(Smktrack *t, U32 volume, U32 pan)
{
	if (volume > 0x8000)
		volume = 0x8000;
	AIL_set_sample_volume(t->sample, (S32)((volume * 1270 / 0x8000 + 5) / 10));
	AIL_set_sample_pan(t->sample, (S32)(((uint64_t)pan * 1270 / 0x10000 + 5) / 10));
}

/* L8b790 is smkmss.asm L8b790, which returns at once: the timer's start and the sound's end under MSS */
void
L8b790(void)
{
}

/* L8b7a0 is smkmss.asm L8b7a0: MSS's clock, mssasm.asm's L8c25e, in milliseconds */
U32
L8b7a0(void)
{
	return timerms();
}

/*
 * SmackSoundUseMSS is smkmss.asm SMACKSOUNDUSEMSS: the sound's hooks
 * and the clock set to MSS's at the first call, then the digital
 * driver dd taken while the list of tracks playing is empty: whether
 * it is
 */
U8
SmackSoundUseMSS(void *dd)
{
	if (Ld08f0 == NULL) {
		Lcf91c = NULL;
		L11f914 = L8bb20;
		Lcf914 = L8b860;
		L11f91c = L8b7b0;
		L11f918 = L8bad0;
		L11f910 = L8b830;
		Lcf918 = L8b830;
		Lcf920 = L8b720;
		Ld08fc = L8b790;
		Ld08f0 = L8b7a0;
		L11fc30 = L8b790;
	}
	if (Ld08e0 != NULL)
		return 0;
	Ld08e4 = dd;
	return 1;
}
