#include <stdint.h>
#include <string.h>
#include <ail/mss.h>
#include <ail/mssdig.h>
#include <ail/mssint.h>
#include "dat.h"
#include "fns.h"

/*
 * The port's digital driver, mssdig.h's Digdriver, which stands for a
 * Sound Blaster 16 and its SB16.DIG: the formats and rates of SB16.DIG's
 * table, the half buffers played in turn on the port's clock, each sent
 * to the sound's stream as it starts. MSS's service, a timer that
 * msstick runs, mixes the half that waits. The port's mss.c gives MSS
 * this driver's image for every .DIG it reads.
 */

enum
{
	Nframe = 16384,	/* the frames of the largest half: SB16.DIG's 16384 bytes of 8-bit mono */
};

static DIG_DDT	ddt;
static DIG_DST	dst;
static Digdriver	driver;

static int	running;
static int	format;	/* the format played, DIG_F_ */
static uint32_t	rate;	/* its rate in hertz */
static uint32_t	half;	/* the bytes of a half */
static uint64_t	next;	/* ns, when the half that waits starts */
static int16_t	frames[2*Nframe];	/* a half as the stream takes it */
static uint64_t	played;	/* the halves played, a replay's measure of the samples */

/* The half n played, as 16-bit stereo, to the stream, summed by its decoders' places where a file of theirs is open. */
static void
playhalf(int n)
{
	char place[512];
	uint8_t *p;
	uint32_t i, nf;
	int16_t l, r;
	int k;

	p = n == 0 ? dst.DMA_buffer_A : dst.DMA_buffer_B;
	nf = half / ((format & DIG_F_STEREO_MASK ? 2 : 1) * (format & DIG_F_16BITS_MASK ? 2 : 1));
	if (nf > Nframe)
		nf = Nframe;
	for (i = 0; i < nf; i++) {
		switch (format) {
		case DIG_F_MONO_8:
			l = r = (int16_t)((p[i] - 128) << 8);
			break;
		case DIG_F_MONO_16:
			l = r = (int16_t)(p[2*i] | p[2*i+1]<<8);
			break;
		case DIG_F_STEREO_8:
			l = (int16_t)((p[2*i] - 128) << 8);
			r = (int16_t)((p[2*i+1] - 128) << 8);
			break;
		default:
			l = (int16_t)(p[4*i] | p[4*i+1]<<8);
			r = (int16_t)(p[4*i+2] | p[4*i+3]<<8);
			break;
		}
		frames[2*i] = l;
		frames[2*i+1] = r;
	}
	sdlwave((const uint32_t*)frames, (int)nf, (int)rate);
	k = codedplaces(place, sizeof place);
	summedwave(++played, (const uint32_t*)frames, (int)nf, k > 0 ? (const uint8_t*)place : NULL, k);
}

/* A half's time in ns at the rate played. */
static uint64_t
halfns(void)
{
	uint32_t nf;

	nf = half / ((format & DIG_F_STEREO_MASK ? 2 : 1) * (format & DIG_F_16BITS_MASK ? 2 : 1));
	return (uint64_t)nf * 1000000000 / rate;
}

/* The playback begun at the port's clock now, half A first. */
static void
start(uint32_t hz, int fmt, uint64_t now)
{
	format = fmt & 3;
	rate = hz != 0 ? hz : 22050;
	half = (uint32_t)((uint8_t*)dst.DMA_buffer_B - (uint8_t*)dst.DMA_buffer_A);
	if (half == 0)
		return;
	running = 1;
	dst.active_buffer = 0;
	playhalf(0);
	next = now + halfns();
}

/* What the driver answers MSS, as int 66h answered. */
static void
call(Digdriver *d, VDI_CALL *r)
{
	(void)d;
	switch ((uint16_t)r->AX) {
	case DRV_VERIFY_IO:
		r->AX = 1;
		break;
	case DIG_START_P_CMD:
		start((uint16_t)r->CX, r->DX, clocknow());
		r->AX = 0;
		break;
	case DIG_STOP_P_REQ:
	case DRV_SHUTDOWN_DEV:
		running = 0;
		r->AX = 0;
		break;
	default:
		r->AX = 0;
		break;
	}
}

/* SB16.DIG's table: every format, 11025 to 44100 Hz, the 16-bit ones signed. */
static void
setddt(void)
{
	int f;

	memset(&ddt, 0, sizeof ddt);
	for (f = DIG_F_MONO_8; f <= DIG_F_STEREO_16; f++) {
		ddt.format_supported[f] = 1;
		ddt.format_data[f].min_sample_rate = 11025;
		ddt.format_data[f].nom_sample_rate = 22050;
		ddt.format_data[f].max_sample_rate = 44100;
		ddt.format_data[f].min_DMA_half_buffer_size = f == DIG_F_MONO_8 ? 128 : 512;
		ddt.format_data[f].max_DMA_half_buffer_size = 16384;
		ddt.format_data[f].flags = f & DIG_F_16BITS_MASK ? DIG_PCM_SIGN : 0;
	}
}

/* The driver's image, as a .DIG file held it, and its bytes in *n. */
const void*
digimage(uint32_t *n)
{
	if (driver.call == NULL) {
		memcpy(driver.hdr.ID, "AIL3DIG\x1a", 8);
		driver.hdr.driver_version = 0x114;
		strcpy((char*)driver.hdr.dev_name, "SDL3");
		setddt();
		dst.active_buffer = -1;
		driver.ddt = &ddt;
		driver.dst = &dst;
		driver.call = call;
	}
	*n = sizeof driver;
	return &driver;
}

/* When the next half starts, or UINT64_MAX when none plays. */
uint64_t
dignext(void)
{
	return running ? next : UINT64_MAX;
}

/* The next half started, at the time dignext gave. */
void
digturn(void)
{
	int n;

	if (!running)
		return;
	n = dst.active_buffer == 0 ? 1 : 0;
	dst.active_buffer = (S16)n;
	playhalf(n);
	next += halfns();
}
