#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <ail/mss.h>
#include <ail/mssint.h>
#include "dat.h"
#include "fns.h"

/*
 * The CD's audio, as MSS's redbook played it through MSCDEX
 * (AIL_API_redbook_*, which mssapi.c's AIL_redbook_ wrappers call). The
 * CD is drive D:, a directory or a CD's image (files.c), and its audio
 * tracks are files at its root, TRACK02.WAV and on, 16-bit stereo at
 * 44100 Hz, as tools/cdtracks.py makes them from a CD's image and as
 * files.c gives an image's tracks. Track 1 is the data,
 * from 0:02:00 to 66:44:29 as on the EU CD, and each audio track
 * follows the one before after 2 s. Where the directory holds none, the
 * disc is the EU CD, its track 2 of 17354 frames played as silence.
 * Times are milliseconds from the disc's start. Play runs from a time
 * to another within one track, its frames taken as the port's clock
 * passes them (cdtick) and handed to a stream of their own, a few
 * ahead.
 */

enum
{
	Ntrack = 99,
	Rate = 44100,
	Second = 75,	/* the CD's frames */
	Leadin = 2*Second,	/* track 1's start */
	Data = 300179,	/* the EU CD's track 1, in frames */
	Eutrack = 17354,	/* and its track 2 */
	Gap = 2*Second,	/* before each audio track */
	Chunk = Rate/Second,	/* the samples of a frame, 588 */
};

typedef struct Track Track;

/* an audio track */
struct Track
{
	char	name[24];	/* D:\TRACKnn.WAV, empty for silence */
	uint32_t	data;	/* its samples' first byte in the file */
	uint32_t	n;	/* its samples */
	uint32_t	start;	/* its first frame on the disc */
};

static Track	tracks[Ntrack];
static int	ntracks;	/* the disc's, track 1 among them */
static int	opened;

static int	fd = -1;	/* the track playing, -1 for silence */
static int	coded;	/* its sound a decoder's (portcoded) */
static int	cur;	/* the track playing, 0 for none */
static int	paused;
static uint32_t	from;	/* its samples played from */
static uint32_t	to;	/* and to */
static uint32_t	fed;	/* its samples handed to the stream */
static uint64_t	began;	/* ns, when its first sample played */
static uint64_t	played;	/* the frames handed to the stream, every track's, a replay's measure of the CD */
static uint32_t	stopped;	/* ms, where play stopped */
static uint32_t	vol = 127;

static uint32_t
le32(const uint8_t *p)
{
	return p[0] | p[1]<<8 | p[2]<<16 | (uint32_t)p[3]<<24;
}

/*
 * The samples of WAV file name, 16-bit stereo at Rate, from t->data on,
 * those the file holds at most: 0 if it has none, or a chunk runs past
 * its end.
 */
static uint32_t
wavopen(Track *t)
{
	uint8_t h[12], c[8], fmt[16];
	uint64_t at, size;
	uint32_t n;
	long end;
	int w;

	if ((w = open(t->name, O_RDONLY|O_BINARY)) < 0)
		return 0;
	if ((end = lseek(w, 0, SEEK_END)) < 0 || lseek(w, 0, SEEK_SET) < 0)
		goto bad;
	size = (unsigned long)end < UINT32_MAX ? (uint64_t)end : UINT32_MAX;
	if (read(w, h, sizeof h) != (int)sizeof h || memcmp(h, "RIFF", 4) != 0 || memcmp(h+8, "WAVE", 4) != 0)
		goto bad;
	at = sizeof h;
	memset(fmt, 0, sizeof fmt);
	while (at + sizeof c <= size && read(w, c, sizeof c) == (int)sizeof c) {
		n = le32(c+4);
		at += sizeof c;
		if (memcmp(c, "data", 4) == 0) {
			if (fmt[0] != 1 || fmt[2] != 2 || le32(fmt+4) != Rate || fmt[14] != 16)
				goto bad;
			if (n > size - at)
				n = size - at;
			t->data = at;
			close(w);
			return n / 4;
		}
		if (memcmp(c, "fmt ", 4) == 0 && n >= sizeof fmt && read(w, fmt, sizeof fmt) != (int)sizeof fmt)
			goto bad;
		at += (uint64_t)n + (n&1);
		if (at > size || lseek(w, (long)at, SEEK_SET) < 0)
			goto bad;
	}
bad:
	close(w);
	return 0;
}

/* The disc's table of contents, its audio tracks the files found in turn. */
static void
toc(void)
{
	Track *t;
	uint32_t at;

	ntracks = 1;
	at = Leadin + Data;
	for (t = &tracks[1]; t < tracks + Ntrack; t++) {
		snprintf(t->name, sizeof t->name, "D:\\TRACK%02d.WAV", (int)(t - tracks) + 1);
		if ((t->n = wavopen(t)) == 0)
			break;
		at += Gap;
		t->start = at;
		at += (t->n + Chunk - 1) / Chunk;
		ntracks++;
	}
	if (ntracks == 1) {
		t = &tracks[1];
		t->name[0] = '\0';
		t->n = Eutrack * Chunk;
		t->start = at + Gap;
		ntracks++;
	}
	tracks[0].start = Leadin;
	tracks[0].n = Data * Chunk;
}

static uint32_t
framems(uint32_t frame)
{
	return (uint32_t)((uint64_t)frame * 1000 / Second);
}

/* The play stopped where it is, its stream emptied. */
static void
halt(void)
{
	if (fd >= 0)
		close(fd);
	fd = -1;
	cur = 0;
	paused = 0;
	sdlcdstop();
}

/* The time on the disc now, in ms. */
static uint32_t
now(void)
{
	Track *t;
	uint64_t s;

	if (cur == 0)
		return stopped;
	t = &tracks[cur - 1];
	s = from;
	if (!paused)
		s += (clocknow() - began) * Rate / 1000000000;
	if (s > to)
		s = to;
	return framems(t->start) + (uint32_t)(s * 1000 / Rate);
}

/*
 * cdtick: the frames of the track playing that the port's clock has
 * passed, and Ahead more, read and handed to the stream, each summed in
 * a record, a decoder's by its place, whose samples differ by build. At
 * its end the play stops.
 */
void
cdtick(uint64_t ns)
{
	uint8_t buf[Chunk*4], place[64];
	uint64_t due;
	uint32_t n;
	int len;

	if (cur == 0 || paused)
		return;
	due = (ns - began) * Rate / 1000000000 + (uint64_t)Ahead * Chunk;
	while (fed < to - from && fed < due) {
		n = Chunk;
		if (n > to - from - fed)
			n = to - from - fed;
		if (fd < 0)
			memset(buf, 0, 4*n);
		else if (read(fd, buf, 4*n) != (int)(4*n)) {
			to = from + fed;
			break;
		}
		sdlcd(buf, (int)(4*n));
		if (fd >= 0 && coded) {
			len = snprintf((char*)place, sizeof place, "%s %lu", tracks[cur - 1].name, (unsigned long)(from + fed));
			summedcd(++played, place, len);
		} else
			summedcd(++played, buf, (int)(4*n));
		fed += n;
	}
	if (fed >= to - from && (ns - began) * Rate / 1000000000 >= to - from) {
		stopped = now();
		if (fd >= 0)
			close(fd);
		fd = -1;
		cur = 0;
	}
}

HREDBOOK AILCALL
AIL_API_redbook_open_drive(U32 drive)
{
	if (drive != 'D' && drive != 'd')
		return 0;
	if (!opened)
		toc();
	opened = 1;
	return 1;
}

HREDBOOK AILCALL
AIL_API_redbook_open(U32 which)
{
	return which == 0 ? AIL_API_redbook_open_drive('D') : 0;
}

void AILCALL
AIL_API_redbook_close(HREDBOOK hand)
{
	if (hand != 0)
		halt();
}

U32 AILCALL
AIL_API_redbook_status(HREDBOOK hand)
{
	if (hand == 0)
		return REDBOOK_ERROR;
	if (cur != 0)
		return paused ? REDBOOK_PAUSED : REDBOOK_PLAYING;
	return REDBOOK_STOPPED;
}

U32 AILCALL
AIL_API_redbook_tracks(HREDBOOK hand)
{
	return hand != 0 ? (U32)ntracks : 0;
}

U32 AILCALL
AIL_API_redbook_track(HREDBOOK hand)
{
	return hand != 0 ? (U32)cur : 0;
}

void AILCALL
AIL_API_redbook_track_info(HREDBOOK hand, U32 tracknum, U32 *startmsec, U32 *endmsec)
{
	Track *t;
	uint32_t s, e;

	s = e = 0;
	if (hand != 0 && tracknum >= 1 && (int)tracknum <= ntracks) {
		t = &tracks[tracknum - 1];
		s = framems(t->start);
		e = framems(t->start + (t->n + Chunk - 1) / Chunk);
	}
	if (startmsec != NULL)
		*startmsec = s;
	if (endmsec != NULL)
		*endmsec = e;
}

U32 AILCALL
AIL_API_redbook_play(HREDBOOK hand, U32 startmsec, U32 endmsec)
{
	Track *t;
	uint64_t s, e;
	int k;

	if (hand == 0)
		return 0;
	halt();
	for (k = ntracks; k > 1; k--)
		if (framems(tracks[k-1].start) <= startmsec)
			break;
	if (k <= 1)
		return 0;
	t = &tracks[k-1];
	s = (uint64_t)(startmsec - framems(t->start)) * Rate / 1000;
	e = endmsec > startmsec ? (uint64_t)(endmsec - framems(t->start)) * Rate / 1000 : t->n;
	if (e > t->n)
		e = t->n;
	if (s >= e)
		return 0;
	if (t->name[0] != '\0') {
		if ((fd = open(t->name, O_RDONLY|O_BINARY)) < 0)
			return 0;
		coded = portcoded(fd);
		if (lseek(fd, (long)(t->data + 4*s), SEEK_SET) < 0) {
			halt();
			return 0;
		}
	}
	cur = k;
	from = (uint32_t)s;
	to = (uint32_t)e;
	fed = 0;
	began = clocknow();
	cdtick(began);
	return 1;
}

U32 AILCALL
AIL_API_redbook_stop(HREDBOOK hand)
{
	if (hand == 0)
		return 0;
	stopped = now();
	halt();
	return 1;
}

/* The play held where it is, the stream emptied. */
U32 AILCALL
AIL_API_redbook_pause(HREDBOOK hand)
{
	uint64_t s;

	if (hand == 0 || cur == 0 || paused)
		return 0;
	s = from + (clocknow() - began) * Rate / 1000000000;
	from = s < to ? (uint32_t)s : to;
	paused = 1;
	sdlcdstop();
	return 1;
}

/* The play held by pause on from where it was. */
U32 AILCALL
AIL_API_redbook_resume(HREDBOOK hand)
{
	if (hand == 0 || cur == 0 || !paused)
		return 0;
	if (fd >= 0 && lseek(fd, (long)(tracks[cur-1].data + 4*from), SEEK_SET) < 0) {
		halt();
		return 0;
	}
	paused = 0;
	fed = 0;
	began = clocknow();
	cdtick(began);
	return 1;
}

U32 AILCALL
AIL_API_redbook_position(HREDBOOK hand)
{
	return hand != 0 ? now() : 0;
}

U32 AILCALL
AIL_API_redbook_set_volume(HREDBOOK hand, U32 volume)
{
	if (hand == 0)
		return 0;
	if (volume > 127)
		volume = 127;
	vol = volume;
	sdlcdgain((float)vol / 127);
	return vol;
}

U32 AILCALL
AIL_API_redbook_volume(HREDBOOK hand)
{
	return hand != 0 ? vol : 0;
}

void AILCALL
AIL_API_redbook_eject(HREDBOOK hand)
{
	(void)hand;
}

void AILCALL
AIL_API_redbook_retract(HREDBOOK hand)
{
	(void)hand;
}

U32 AILCALL
AIL_API_redbook_id(HREDBOOK hand)
{
	return hand != 0 ? 0x4c424132 : 0;
}
