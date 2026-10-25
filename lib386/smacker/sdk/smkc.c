#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <smacker/rad.h>
#include <smacker/smack.h>
#include <smacker/smk.h>

/*
 * Smacker 3.0h's C, smkc.asm, RAD's own compiled by Watcom: a video's
 * file opened and read, from the bytes read ahead or straight, its
 * frames' parts, palettes and sound, their timing on Ld08f0's clock,
 * and the functions the game calls. The sound plays through the hooks
 * SmackSoundUseMSS sets (smkmss.asm). The object SmackOpen returns is
 * smk.h's Smk, its first part smack.h's Smack.
 */

enum
{
	Signature = 0x324b4d53,	/* 'SMK2' */
	Ring = 1,		/* SmackerType's: a ring frame after the last */
	Interlace = 2,
	Double = 4,
	Yinterlace = 0x100000,	/* SmackOpen's: the rows interlaced, doubled, or neither, whatever the file says */
	Ydouble = 0x200000,
	Ynone = 0x300000,
	Given = 0x2000000,	/* SmackOpen's: the object is the caller's, its first word the file's handle */
	Track1 = 13,		/* the bit of the first track in the flags */
	Compressed = 0x80,	/* the bits of TrackType's top byte */
	Present = 0x40,
	Bits16 = 0x20,
	Stereo = 0x10,
	Palette = 1,		/* a frame type's bit, the tracks' above it */
	Nwork = 0x2000,		/* the sound's small trees */
	Ahead = 0x1000,		/* the reads ahead's */
};

/* Lcf904 is smkc.asm Lcf904: the tracks playing */
U32	Lcf904;

/* Lcf908 is smkc.asm Lcf908: La3af0's work, the sound's small trees */
U8	*Lcf908;

/* Lcf90c is smkc.asm Lcf90c: the rate of reading SmackSimulate sets, bytes a second, 0 none */
U32	Lcf90c;

/* Lcf910 is smkc.asm Lcf910: the frame rate SmackFrameRate sets, as MSPerFrame has it */
S32	Lcf910;

/* Lcf914 is smkc.asm Lcf914 to Lcf920: the sound's hooks: a track's start, its reset, its check, its volume and pan */
U8	(*Lcf914)(Smktrack*, U32);
void	(*Lcf918)(Smktrack*);
U8	(*Lcf91c)(Smktrack*);
void	(*Lcf920)(Smktrack*, U32, U32);

/* Lcf924 is smkc.asm's text after Lcf920 */
char	Lcf924[] = "*** Smacker Version: 3.0h***";

/* Lcf941 is smkc.asm Lcf941: a palette's 6 bits of colour as 8, and 3 bytes */
U8	Lcf941[67] = {
	0x00, 0x04, 0x08, 0x0c, 0x10, 0x14, 0x18, 0x1c, 0x20, 0x24, 0x28, 0x2c, 0x30, 0x34, 0x38, 0x3c,
	0x41, 0x45, 0x49, 0x4d, 0x51, 0x55, 0x59, 0x5d, 0x61, 0x65, 0x69, 0x6d, 0x71, 0x75, 0x79, 0x7d,
	0x82, 0x86, 0x8a, 0x8e, 0x92, 0x96, 0x9a, 0x9e, 0xa2, 0xa6, 0xaa, 0xae, 0xb2, 0xb6, 0xba, 0xbe,
	0xc3, 0xc7, 0xcb, 0xcf, 0xd3, 0xd7, 0xdb, 0xdf, 0xe3, 0xe7, 0xeb, 0xef, 0xf3, 0xf7, 0xfb, 0xff,
	0x00, 0x00, 0x00,
};

/* L11f910 is smkc.asm L11f910 to L11f91c: the sound's hooks: a track's reset, the service, a track's position, its end */
void	(*L11f910)(Smktrack*);
void	(*L11f914)(void);
U32	(*L11f918)(Smktrack*);
void	(*L11f91c)(Smktrack*);

static void	L6d720(Smk*);
static void*	L6f700(Smk*, U32);

static U32
get32(U8 *p)
{
	return p[0] | p[1]<<8 | p[2]<<16 | (U32)p[3]<<24;
}

/* frame i's bytes, as its word of the sizes holds them */
static U32
framebytes(Smk *s, U32 i)
{
	return get32(s->sizes + 4*i);
}

/* q's low 32 bits, counted in smkfixed where q has more: the assembly's division faulted there */
static U32
low32(uint64_t q)
{
	if (q >> 32)
		smkfixed++;
	return (U32)q;
}

/*
 * L6c3b0 is smkc.asm L6c3b0: n bytes of the ring from ring to end
 * copied to buf from out on, turning about at end: where the next begin
 */
U8*
L6c3b0(U8 *buf, U8 *out, U8 *ring, U8 *end, U32 n)
{
	U32 k;

	k = (U32)(end - out);
	if (k <= n) {
		if (k != 0) {
			memcpy(buf, out, k);
			buf += k;
			n -= k;
		}
		out = ring;
	}
	if (n != 0) {
		memcpy(buf, out, n);
		out += n;
	}
	return out;
}

/*
 * SmackWait is smkc.asm SMACKWAIT: whether the next frame is still to
 * come, by the sound's position where a track times the frames, else by
 * the clock, the bytes ahead read meanwhile
 */
U32
SmackWait(Smack *smk)
{
	Smk *s;
	U32 now, due;

	s = (Smk*)smk;
	if (s == NULL)
		return 0;
	if (s->ReadError)
		return 0;
	if (Lcf904)
		L11f914();
	if (s->timer != 0xffffffff) {
		if (s->syncing == 0 || s->soundoff != 0)
			return 0;
		now = L11f918(s->tracks[s->timer]);
		if (now >= (s->tracks[s->timer]->played >> 10) + s->tracks[s->timer]->base) {
			s->syncing = 0;
			return 0;
		}
		goto wait;
	}
	if (s->late)
		return 0;
	now = Ld08f0() * 100;
	if (s->due == 0xffffffff) {
		s->due = now + s->frametime;
		goto wait;
	}
	if (now < s->due)
		goto wait;
	due = s->frametime + s->due;
	s->due = due;
	if (now - due > s->frametime)
		s->due = now + s->frametime;
	if (s->frametime != 0)
		s->late = 1;
	return 0;
wait:
	L6f5f0(s);
	return 1;
}

/* L6c560 is smkc.asm L6c560, Smacker's SmackSoundCheck: the sound's service, where tracks play */
void
L6c560(void)
{
	if (Lcf904)
		L11f914();
}

/*
 * L6ec70 is smkc.asm L6ec70: the first of the tracks *flags names,
 * taken out of them, 0xff for none
 */
U32
L6ec70(U32 *flags)
{
	U32 bit;
	U8 i;

	bit = 1 << Track1;
	for (i = 0; i < 7; i++, bit <<= 1)
		if (*flags & bit) {
			*flags &= ~bit;
			return i;
		}
	return 0xff;
}

/* SmackVolumePan is smkc.asm SMACKVOLUMEPAN: the volume and pan of the tracks trackflag names, 0x10000 at most */
void
SmackVolumePan(Smack *smk, U32 trackflag, U32 volume, U32 pan)
{
	Smk *s;
	U32 i;

	s = (Smk*)smk;
	if (s == NULL || s->timer == 0xffffffff)
		return;
	if (volume > 0x10000)
		volume = 0x10000;
	if (pan > 0x10000)
		pan = 0x10000;
	while (trackflag & SMACKTRACKS) {
		i = L6ec70(&trackflag);
		if (i >= 7 || s->tracks[i] == NULL || Lcf920 == NULL)
			continue;
		Lcf920(s->tracks[i], volume, pan);
	}
}

/* L6c610 is smkc.asm L6c610, Smacker's SmackSoundInTrack: whether one of the tracks trackflag names has sound */
U32
L6c610(Smk *s, U32 trackflag)
{
	U32 i;

	if (s == NULL)
		return 0;
	while (trackflag & SMACKTRACKS) {
		i = L6ec70(&trackflag);
		if ((s->TrackType[i] >> 24 & Present) && (s->TrackType[i] & 0xffffff) != 0)
			return 1;
	}
	return 0;
}

/*
 * L6c680 is smkc.asm L6c680, Smacker's SmackToBufferRect: the next
 * rectangle the frame changed in LastRect, 0 when there is none: for
 * how 1 all of them in one, for 0 and others those that fill four
 * fifths of the one that holds them, for 3 the whole when the palette
 * changed, for 2 none
 */
U32
L6c680(Smk *s, U32 how)
{
	U32 x0, y0, x1, y1, x, y, area, bottom;

	if (s == NULL)
		return 0;
	if (Lcf904)
		L11f914();
	if (s->rectstate == 0 || how == 2)
		return 0;
	if (s->rectstate == 3) {
		s->rectstate = 0;
		if (how == 3)
			goto whole;
		return 0;
	}
	if (s->blitstart == 0) {
		s->blitstart = Ld08f0();
		if (s->decompstart != 0) {
			s->decomptime += s->blitstart - s->decompstart;
			s->decompstart = 0;
		}
	}
	if (s->rectstate == 1) {
		if (!La4340(s->desc, s->rect)) {
			s->rectstate = 0;
			if (s->NewPalette == 0)
				return 0;
			goto whole;
		}
		s->rectstate = 2;
	}
	x0 = s->rect[0];
	y0 = s->rect[1];
	x1 = s->rect[2] + x0;
	y1 = s->rect[1] + s->rect[3];
	if (how == 1) {
		while (La4340(s->desc, s->rect)) {
			if (x0 > (U32)s->rect[0])
				x0 = s->rect[0];
			if ((U32)(s->rect[0] + s->rect[2]) > x1)
				x1 = s->rect[0] + s->rect[2];
			y1 = s->rect[1] + s->rect[3];
		}
		s->rectstate = 3;
	} else {
		area = (U32)s->rect[2] * (U32)s->rect[3];
		area = area*5 >> 2;
		for (;;) {
			if (!La4340(s->desc, s->rect)) {
				s->rectstate = 3;
				break;
			}
			area += (U32)s->rect[2] * (U32)s->rect[3] * 5 >> 2;
			x = s->rect[0];
			if (x0 <= x)
				x = x0;
			y = s->rect[0] + s->rect[2];
			if (x1 > y)
				y = x1;
			bottom = s->rect[1] + s->rect[3];
			if (area < (bottom - y0) * (y - x))
				break;
			x1 = y;
			y1 = bottom;
			x0 = x;
		}
	}
	if (s->OpenFlags & Ynone) {
		y0 *= 2;
		y1 *= 2;
	}
	s->LastRectx = x0 + s->LeftOfs;
	s->LastRecty = y0 + s->TopOfs;
	s->LastRectw = x1 - x0;
	s->LastRecth = y1 - y0;
	return 1;
whole:
	s->LastRectx = 0;
	s->LastRecty = 0;
	s->LastRectw = 0;
	s->LastRecth = 0;
	return 1;
}

/* L6c930 is smkc.asm L6c930, Smacker's SmackGoto: the frame frame, counted from 1, read and ready */
void
L6c930(Smk *s, U32 frame)
{
	if (s == NULL || s->ReadError)
		return;
	if (frame != 0)
		frame--;
	if (frame == s->FrameNum)
		return;
	s->FrameNum = frame;
	L6f030(s);
	L6eca0(s);
}

/*
 * L6c970 is smkc.asm L6c970, Smacker's SmackGetTrackData: the frame's
 * sound of the first track trackflag names into dst, unpacked: its
 * bytes, 0 when it has none
 */
U32
L6c970(Smk *s, U8 *dst, U32 trackflag)
{
	U8 *p;
	U32 i, n;

	if (s == NULL)
		return 0;
	if (s->ReadError)
		return 0;
	i = L6ec70(&trackflag);
	if (i >= 7)
		return 0;
	p = s->sound[i];
	if (p == NULL)
		return 0;
	if (s->TrackType[i] >> 24 & Compressed) {
		n = get32(p + 4);
		if (n == 0 || n == 0xffffffff)
			return n;
		if (Lcf908 == NULL) {
			Lcf908 = L6f700(s, Nwork);
			if (Lcf908 == NULL)
				return 0;
		}
		La3af0(p + 8, n, Lcf908, dst, dst + 0x1000000, dst);
		return get32(p + 4);
	}
	n = get32(p) - 4;
	if (n != 0 && n != 0xffffffff)
		memcpy(dst, p + 4, n);
	return get32(p) - 4;
}

/*
 * L6caa0 is smkc.asm L6caa0, Smacker's SmackColorRemap: the video's
 * colours remapped to those nearest in the palette pal of n colours of
 * the type t (bit 0 words, 1 blue first, 2 four bytes, 3 the colour from
 * the second), the search from each colour's place in pal
 */
void
L6caa0(Smk *s, U8 *pal, U32 n, U32 t)
{
	U8 remap[256], *p, *q, *end, best;
	U32 size, r, g, b, k, i, d, min, dr, dg, db, x;

	if (s == NULL)
		return;
	if (Lcf904)
		L11f914();
	if (n > 256)
		n = 256;
	r = 0;
	g = 1;
	b = 2;
	size = 3;
	if (t & 4) {
		size = 4;
		if (t & 8) {
			r = 1;
			g = 2;
			b = 3;
		}
	}
	if (t & 2) {
		x = r;
		r = b;
		b = x;
	}
	if (t & 1) {
		size *= 2;
		r *= 2;
		g *= 2;
		b *= 2;
	}
	p = s->Palette;
	end = pal + n*size;
	/*
	 * FIXED: for a palette of 0 colours the remapping took a byte the
	 * stack held. The C takes 0.
	 */
	best = 0;
	if (n == 0)
		smkfixed++;
	for (k = 0; k < 256; k++) {
		q = pal + k*size;
		dr = p[0];
		dg = p[1];
		db = p[2];
		p += 3;
		min = 0xffffffff;
		for (i = 0; i < n; i++, q += size) {
			if (q >= end)
				q = pal;
			d = (dr - q[r]) * (dr - q[r]);
			d += (dg - q[g]) * (dg - q[g]);
			d += (db - q[b]) * (db - q[b]);
			if (d >= min)
				continue;
			best = (U8)((S32)(q - pal) / (S32)size);
			if (d == 0)
				break;
			min = d;
		}
		remap[k] = best;
	}
	La4460(s->tables, remap);
}

/* L6cd30 is smkc.asm L6cd30, Smacker's SmackColorTrans: the video's colours through trans */
void
L6cd30(Smk *s, U8 *trans)
{
	if (s == NULL)
		return;
	if (Lcf904)
		L11f914();
	La4460(s->tables, trans);
	if (Lcf904)
		L11f914();
}

/*
 * SmackToBuffer is smkc.asm SMACKTOBUFFER: the frames into buf, pitch
 * bytes a row, from left and top, upside down from the destheight-th
 * row when flags is set. The descriptor, La3720's, is kept from one
 * call to the next, and freed when buf is NULL.
 */
void
SmackToBuffer(Smack *smk, U32 left, U32 top, U32 pitch, U32 destheight, void *buf, U32 flags)
{
	Smk *s;
	Smkdesc *d;
	U32 rows, h, size, row;
	S32 p, block;

	s = (Smk*)smk;
	if (s == NULL)
		return;
	if (buf == NULL) {
		if (s->desc == NULL)
			return;
		radfree(s->desc);
		s->desc = NULL;
		s->mem -= s->descsize;
		return;
	}
	rows = 3;
	p = (S32)pitch;
	h = s->Height;
	if (s->OpenFlags & Yinterlace) {
		h >>= 1;
		p *= 2;
	} else if (s->OpenFlags & Ydouble) {
		h >>= 1;
		rows = 7;
	}
	d = s->desc;
	if (d == NULL || d->mode != 1) {
		if (d != NULL) {
			radfree(d);
			s->mem -= s->descsize;
		}
		size = La4320(s->Width, h) + (U32)offsetof(Smkdesc, done);
		s->descsize = size;
		d = L6f700(s, size);
		s->desc = d;
		if (d == NULL)
			return;
		memset(d, 0, size);
	}
	s->TopOfs = top;
	s->LeftOfs = left;
	d->mode = 1;
	d->doubled = (s->OpenFlags & Ydouble) != 0;
	row = flags ? destheight - top - 1 : top;
	d->dst = (U8*)buf + left + pitch*row;
	d->bw = s->Width >> 2;
	d->bh = h >> 2;
	block = (S32)rows * p;
	if (flags) {
		d->back = -(block + 4);
		d->solidback = -block;
		d->pitch = -p;
		d->rowstep = -((S32)(rows + 2)*p - (p - (S32)s->Width));
	} else {
		d->back = block - 4;
		d->solidback = block;
		d->pitch = p;
		d->rowstep = block + p - (S32)s->Width;
	}
	d->width = s->Width;
	d->height = h;
}

/*
 * SmackToScreen, which smkc.asm keeps after SMACKTOBUFFER, and L6d500,
 * which lays out its banks, set the screen's frames up through VESA's
 * banks: they stay in assembly.
 */

/* SmackNextFrame is smkc.asm SMACKNEXTFRAME: the next frame read and ready, the first after the last */
void
SmackNextFrame(Smack *smk)
{
	Smk *s;
	U32 n;

	s = (Smk*)smk;
	if (s == NULL)
		return;
	if (s->ReadError) {
		s->FrameNum++;
		return;
	}
	if (Lcf904)
		L11f914();
	L6d720(s);
	n = s->FrameNum;
	s->FrameNum = n + 1;
	s->frame += framebytes(s, n);
	if (s->FrameNum < s->Frames && !(s->OpenFlags & SMACKPRELOADALL)) {
		s->frame = s->buf;
		s->FrameSize = framebytes(s, s->FrameNum);
		L6f300(s, s->buf, s->FrameSize);
	}
	L6eca0(s);
	if (Lcf904)
		L11f914();
}

/* L6d600 is smkc.asm L6d600, Smacker's SmackSummary: the playing's numbers so far */
void
L6d600(Smk *s, Smksum *sum)
{
	U32 t;

	L6d720(s);
	sum->TotalTime = Ld08f0() - s->started;
	sum->MS100PerFrame = s->frametime;
	sum->TotalOpenTime = s->opentime;
	sum->TotalFrames = s->done;
	sum->SkippedFrames = s->skipped;
	sum->TotalBlitTime = s->blittime;
	sum->TotalReadTime = s->readtime - s->openread;
	sum->TotalBackReadTime = s->aheadtime;
	sum->TotalDecompTime = s->decomptime;
	t = s->readtime + s->aheadtime;
	/*
	 * FIXED: the rate's division faulted where its quotient passed 32
	 * bits. The C keeps the quotient's low 32 bits.
	 */
	sum->TotalReadSpeed = t ? low32((uint64_t)(s->bytesread + s->aheadread) * 1000 / t) : 0;
	sum->SlowestFrameTime = s->slowest;
	sum->SlowestFrameNum = s->slowestnum + 1;
	sum->Slowest2FrameTime = s->slowest2;
	sum->Slowest2FrameNum = s->slowest2num + 1;
	sum->AverageFrameSize = s->average;
	sum->HighestMemAmount = s->memmost;
	sum->TotalExtraMemory = s->aheadsize;
	sum->HighestExtraUsed = s->aheadmost;
	sum->Highest1SecRate = s->highrate;
	sum->Highest1SecFrame = s->highframe + 1;
	sum->SoundSkips = s->timer != 0xffffffff ? s->tracks[s->timer]->skips : 0;
}

/*
 * L6d720 is smkc.asm L6d720: the times of the frame just done added
 * up: the frame's, its two slowest kept, the blit's and the decoding's
 */
static void
L6d720(Smk *s)
{
	U32 now, t;

	now = 0xffffffff;
	if (s->framestart != 0) {
		now = Ld08f0();
		t = now - s->framestart;
		s->framestart = 0;
		if (t > s->slowest) {
			if (s->slowestnum != s->FrameNum) {
				s->slowest2 = s->slowest;
				s->slowest2num = s->slowestnum;
				s->slowestnum = s->FrameNum;
			}
			s->slowest = t;
		} else if (t > s->slowest2 && s->slowestnum != s->FrameNum) {
			s->slowest2 = t;
			s->slowest2num = s->FrameNum;
		}
	}
	if (s->blitstart != 0) {
		if (now == 0xffffffff)
			now = Ld08f0();
		s->blittime += now - s->blitstart;
		s->blitstart = 0;
	}
	if (s->decompstart != 0) {
		if (now == 0xffffffff)
			now = Ld08f0();
		s->decomptime += now - s->decompstart;
		s->decompstart = 0;
	}
}

/*
 * SmackDoFrame is smkc.asm SMACKDOFRAME: the frame's sound to its
 * tracks, then its video unless it comes too late: whether it did
 */
U32
SmackDoFrame(Smack *smk)
{
	Smk *s;
	U32 now;
	U8 skip, late;

	s = (Smk*)smk;
	if (s == NULL)
		return 0;
	if (s->ReadError)
		return 0;
	now = Ld08f0();
	s->decompstart = now;
	s->framestart = now;
	if (s->started == 0)
		s->started = now;
	if (s->NewPalette)
		s->palframe = s->FrameNum;
	s->done++;
	L6d9b0(s);
	if (s->frametime == 0) {
		skip = 0;
		late = 0;
	} else {
		late = L6d930(s);
		skip = late;
		if (s->OpenFlags & SMACKNOSKIP)
			skip = 0;
	}
	if (s->desc != NULL) {
		if (skip)
			s->skipped++;
		else {
			s->rectstate = 1;
			La3720(s->video, s->tables, s->desc);
		}
	}
	if (Lcf904)
		L11f914();
	return late;
}

/* L6d930 is smkc.asm L6d930: whether the frame comes after its sound, which then stops waiting */
U8
L6d930(Smk *s)
{
	Smktrack *t;
	U32 pos;

	if (s->timer == 0xffffffff || s->soundoff != 0)
		return 0;
	if (s->syncing == 0)
		return 1;
	t = s->tracks[s->timer];
	if (t->none != 0)
		return 0;
	pos = L11f918(t);
	t = s->tracks[s->timer];
	if (pos < (t->due >> 10) + t->base)
		return 0;
	s->syncing = 0;
	return 1;
}

/* the bytes of track i's sound in frame data p, 0 for none */
static U32
soundsize(Smk *s, U32 i, U8 *p)
{
	if (p == NULL)
		return 0;
	if (s->TrackType[i] >> 24 & Compressed)
		return get32(p + 4);
	return get32(p) - 4;
}

/* n bytes of c into t's ring from in on, turning about at its end: where the next go */
static U8*
fill(Smktrack *t, U8 *in, U8 c, U32 n)
{
	U32 k;

	k = (U32)(t->end - in);
	if (n < k) {
		memset(in, c, n);
		return in + n;
	}
	memset(in, c, k);
	memset(t->ring, c, n - k);
	return t->ring + (n - k);
}

/*
 * L6d9b0 is smkc.asm L6d9b0: the frame's sound into its tracks' rings,
 * unpacked, as much as each has room for, the silence a track that ran
 * out of sound skipped before it, and the time the frames' sound takes
 * on the timing track
 */
void
L6d9b0(Smk *s)
{
	Smktrack *t, *timer;
	U8 *p, c;
	U32 flags, i, size, pad, k;

	if (s->timer == 0xffffffff || s->soundoff != 0)
		return;
	if (s->frametime != 0)
		s->syncing = 1;
	timer = s->tracks[s->timer];
	timer->played += timer->perframe;
	timer->due += timer->perframe;
	if (timer->played > 0xfa00000 && timer->due > 0x2000000) {
		timer->played -= 0xfa00000;
		timer->due -= 0xfa00000;
		timer->base += 0x3e800;
	}
	flags = s->OpenFlags;
	i = L6ec70(&flags);
	p = s->sound[i];
	size = soundsize(s, i, p);
	s->tracks[i]->none = size == 0;
	if (s->tracks[i]->none)
		goto end;
	if (Lcf904)
		L11f914();
	for (;;) {
		t = s->tracks[i];
		if (t->bytes + size > t->size) {
			size = t->size - t->bytes;
			t->overflows++;
		}
		if (t->waited) {
			t->behind = 0;
			t->waited = 0;
		}
		pad = 0;
		if (t->behind) {
			t->waited = 1;
			if (size < t->largest && t->total != 0) {
				pad = t->largest - size;
				if (t->bytes + size + pad > t->size)
					pad = t->size - t->bytes - size;
				if (pad != 0) {
					t->skips++;
					c = t->bits16 ? 0 : 0x80;
					t->in = fill(t, t->in, c, pad);
					t->base += pad;
					if (t->in >= t->end)
						t->in = t->ring + (t->in - t->end);
				}
			}
		}
		if (s->TrackType[i] >> 24 & Compressed)
			La3af0(p + 8, size, Lcf908, t->ring, t->end, t->in);
		else if (size > (U32)(t->end - t->in)) {
			/* the rest from p's k-th word, where its k-th byte was meant, as smkc.asm copies it */
			k = (U32)(t->end - t->in);
			memcpy(t->in, p + 4, k);
			memcpy(t->ring, p + 4 + 4*k, size - k);
		} else
			memcpy(t->in, p + 4, size);
		t->total += size + pad;
		t->bytes += size + pad;
		t->in += size;
		if (t->in >= t->end)
			t->in = t->ring + (t->in - t->end);
		i = L6ec70(&flags);
		if (i == 0xff)
			break;
		p = s->sound[i];
		size = soundsize(s, i, p);
	}
end:
	if ((timer->played >> 10) + timer->base > timer->total) {
		timer->due -= timer->played;
		timer->played = 0;
		timer->base = timer->total;
	}
}

/* SmackClose is smkc.asm SMACKCLOSE: the video's tracks ended, its file closed, its memory freed */
void
SmackClose(Smack *smk)
{
	Smk *s;
	U32 i, given;

	s = (Smk*)smk;
	if (s == NULL)
		return;
	if (s->timer != 0xffffffff) {
		for (i = 0; i < 7; i++) {
			if (s->tracks[i] == NULL)
				continue;
			L11f91c(s->tracks[i]);
			radfree(s->tracks[i]->ring);
			radfree(s->tracks[i]);
			Lcf904--;
			s->tracks[i] = NULL;
		}
		s->timer = 0xffffffff;
	}
	if (Lcf904 == 0 && Lcf908 != NULL) {
		radfree(Lcf908);
		Lcf908 = NULL;
	}
	if (s->file != -1 && !(s->OpenFlags & SMACKFILEHANDLE))
		L8c121(s->file);
	if (s->desc != NULL)
		radfree(s->desc);
	if (s->tables != NULL)
		radfree(s->tables);
	if (s->types != NULL)
		radfree(s->types);
	if (s->buf != NULL)
		radfree(s->buf);
	if (s->ahead != NULL)
		radfree(s->ahead);
	given = s->OpenFlags & Given;
	memset(s, 0, sizeof *s);
	if (!given)
		radfree(s);
	L11fc30();
}

/*
 * L6df10 is smkc.asm L6df10, Smacker's SmackSoundOnOff: the sound on
 * again, each track from its position, the silence the frame's sound is
 * late by, or off, the rings emptied
 */
U32
L6df10(Smk *s, U32 on)
{
	Smktrack *t;
	U32 i, pos, ahead, need, pad;
	U8 c;

	if (s == NULL)
		return 0;
	if (s->timer == 0xffffffff)
		return 0;
	if (on) {
		if (!s->soundoff)
			goto end;
		s->soundoff = 0;
		for (i = 0; i < 7; i++) {
			t = s->tracks[i];
			if (t == NULL)
				continue;
			if (Lcf91c != NULL && !Lcf91c(t))
				return 0;
			pos = L11f918(t);
			t->base = pos;
			ahead = t->total - pos;
			t->due -= t->played;
			t->played = 0;
			if (s->FrameNum == 0)
				continue;
			need = (t->largest - ((t->played >> 10) + t->base)) & ~3u;
			if (ahead >= need)
				continue;
			pad = need - ahead;
			if (t->bytes + pad > t->size)
				pad = t->size - t->bytes;
			pad &= ~3u;
			c = t->bits16 ? 0 : 0x80;
			t->in = fill(t, t->in, c, pad);
			t->bytes += pad;
			t->total += pad;
		}
	} else {
		if (s->soundoff)
			goto end;
		s->soundoff = 1;
		for (i = 0; i < 7; i++) {
			t = s->tracks[i];
			if (t == NULL)
				continue;
			if (Lcf918 != NULL)
				Lcf918(t);
			t->in = t->ring;
			t->out = t->ring;
			t->total -= t->bytes;
			t->bytes = 0;
		}
	}
end:
	L11f914();
	return 1;
}

/* L6e150 is smkc.asm L6e150, Smacker's SmackFrameRate: the frames of a second the next videos take, as MSPerFrame has it */
void
L6e150(S32 rate)
{
	if (rate > 0)
		rate = 100000 / -rate;
	Lcf910 = rate;
}

/* L6e170 is smkc.asm L6e170, Smacker's SmackSimulate: the bytes of a second the next videos read at, 0 as fast as they can */
void
L6e170(U32 rate)
{
	Lcf90c = rate;
}

/*
 * SmackOpen is smkc.asm SMACKOPEN: the video of the file name, or of the
 * handle name is with SMACKFILEHANDLE, from its position: its header,
 * its frames' sizes and types, its trees read, the frames read whole or
 * ahead, the first frame ready, the tracks of flags started. NULL when
 * the file fails to open, its signature is other than SMK2's, or memory
 * runs out.
 */
Smack*
SmackOpen(const char *name, U32 flags, U32 extrabuf)
{
	Smk *s;
	S32 file;
	U32 t0, start, fps, n, last, k, size, total, largest, win, best, high, ext, i, v;
	U8 *sz;
	U8 *work;

	if (name == NULL)
		return NULL;
	largest = 0;
	total = 0;
	Ld08fc();
	t0 = Ld08f0();
	start = 0;
	if (flags & SMACKFILEHANDLE) {
		if (flags & Given)
			file = (S32)((const Smk*)name)->Version;
		else
			file = (S32)(intptr_t)name;
		if (file != -1)
			start = L8c115(file, 0);
	} else
		file = L8c000(name, 0);
	if (file == -1) {
		L11fc30();
		return NULL;
	}
	if (flags & Given)
		s = (Smk*)(uintptr_t)name;
	else {
		s = radmalloc(sizeof *s);
		/*
		 * FIXED: without memory for the object, a file opened by
		 * name was closed by the handle the object would have held,
		 * read from 0x3a4: a fault. The C closes it by its handle.
		 */
		if (s == NULL) {
			if (!(flags & SMACKFILEHANDLE)) {
				smkfixed++;
				L8c121(file);
			}
			L11fc30();
			return NULL;
		}
	}
	memset(s, 0, sizeof *s);
	s->mem = sizeof *s;
	s->file = file;
	s->first = start;
	if (flags & SMACKSIMULATE)
		s->simulate = Lcf90c;
	s->Version = 0;
	L6f300(s, (U8*)s, (U32)offsetof(Smk, NewPalette));
	if (s->Version != Signature)
		goto fail;
	if (flags & SMACKFRAMERATE)
		s->MSPerFrame = Lcf910;
	if (s->MSPerFrame < 0)
		s->frametime = -(U32)s->MSPerFrame;
	else
		s->frametime = (U32)s->MSPerFrame * 100;
	fps = s->frametime != 0 ? 100000 / s->frametime : 100000;
	if (fps == 0)
		fps = 1;
	n = s->Frames + (s->SmackerType & Ring);
	s->types = L6f700(s, 5*n + 4);
	if (s->types == NULL)
		goto fail;
	s->sizes = s->types + n;
	L6f300(s, s->sizes, 4*n);
	L6f300(s, s->types, n);
	s->first += 5*n;
	s->tables = L6f700(s, La0a90() + s->codesize + s->absize + s->detailsize + s->typesize);
	if (s->tables == NULL) {
		radfree(s->types);
		goto fail;
	}
	size = (s->tablesize + 0x1003) & ~3u;
	if (size < 0x2000)
		size = 0x2000;
	work = L6f700(s, size);
	if (work == NULL)
		goto failtables;
	L6f300(s, work + 0x1000, s->tablesize);
	La0aa0(work, s->tables, s->codesize, s->absize, s->detailsize, s->typesize);
	radfree(work);
	s->mem -= s->tablesize + 0x1000;
	s->first += (U32)offsetof(Smk, NewPalette) + s->tablesize;
	last = s->Frames - 1 + (s->SmackerType & Ring);
	sz = s->sizes;
	best = 0;
	high = 0;
	k = 0;
	/*
	 * FIXED: a video of 0 frames read the sizes of 2^32 frames and
	 * divided by 0: faults. The C skips the scan.
	 */
	if (n == 0) {
		smkfixed++;
		goto stats;
	}
	if (last < fps) {
		do {
			v = get32(sz + 4*k);
			best += v;
			if (v > largest)
				largest = v;
			total += v;
		} while (++k <= last);
	} else {
		win = 0;
		for (k = 0; k < fps; k++)
			win += get32(sz + 4*k);
		for (k = 0;;) {
			if (win > best && k != 0) {
				best = win;
				high = k;
			}
			v = get32(sz + 4*k);
			win -= v;
			win += get32(sz + 4*(k + fps));
			if (v > largest)
				largest = v;
			total += v;
			if (++k > last - fps)
				break;
		}
		for (; k <= last; k++) {
			v = get32(sz + 4*k);
			if (v > largest)
				largest = v;
			total += v;
		}
		/*
		 * FIXED: where every second after the first held 0 bytes,
		 * the busiest second's frame was left as the stack held it.
		 * The C takes 0.
		 */
		if (best == 0)
			smkfixed++;
	}
stats:
	s->highframe = high;
	s->highrate = best;
	s->average = k != 0 ? total / k : 0;
	if (flags & SMACKPRELOADALL)
		s->bufsize = total;
	else {
		if (extrabuf == SMACKAUTOEXTRA) {
			ext = s->frametime != 0 ? s->highrate : 0x3000;
			if (ext > total >> 2)
				ext = total >> 2;
			if (ext < 0x3000)
				ext = 0x3000;
			extrabuf = ext;
		}
		extrabuf = (extrabuf + 0xfff) >> 12 << 12;
		if (extrabuf < 0x2000)
			extrabuf = 0x2000;
		if (total*4 / 5 <= extrabuf) {
			flags |= SMACKPRELOADALL;
			s->bufsize = total;
		} else {
			s->aheadsize = extrabuf;
			s->bufsize = largest;
			if (extrabuf != 0) {
				s->ahead = L6f700(s, extrabuf + Ahead);
				s->aheadout = s->ahead;
				s->aheadin = s->ahead;
				if (s->ahead == NULL)
					goto failtables;
				s->aheadend = s->ahead + s->aheadsize;
			}
		}
	}
	s->buf = L6f700(s, s->bufsize + 8);
	if (s->buf == NULL) {
		if (s->ahead != NULL)
			radfree(s->ahead);
		goto failtables;
	}
	s->pos = s->first;
	if (flags & SMACKPRELOADALL) {
		L6f300(s, s->buf, total);
		if (!(flags & SMACKFILEHANDLE))
			L8c121(s->file);
		s->file = -1;
		s->frame = s->buf;
	} else {
		k = s->first & 0xfff;
		if (k != 0) {
			L8c059(s->file, s->ahead, Ahead - k, &k);
			s->aheadin = s->ahead + k;
			s->aheadbytes = k;
		}
		if (!(s->OpenFlags & SMACKPRELOADALL)) {
			s->frame = s->buf;
			s->FrameSize = framebytes(s, s->FrameNum);
			L6f300(s, s->buf, s->FrameSize);
		}
	}
	s->palframe = 0xffffffff;
	L6eca0(s);
	s->timer = 0xffffffff;
	s->OpenFlags = flags & 0xffc01fff;
	while (flags & SMACKTRACKS) {
		i = L6ec70(&flags);
		s->tracks[i] = L6f700(s, sizeof(Smktrack));
		if (s->tracks[i] == NULL)
			continue;
		if (L6e9f0(s, i))
			s->OpenFlags |= 1u << (Track1 + i);
		else {
			radfree(s->tracks[i]);
			s->mem -= sizeof(Smktrack);
			s->tracks[i] = NULL;
		}
	}
	s->due = 0xffffffff;
	if (flags & SMACKLOADEXTRA)
		while (L6f5f0(s) != 0)
			;
	switch (flags & Ynone) {
	case Yinterlace:
		s->SmackerType = (s->SmackerType & ~6u) | Interlace;
		break;
	case Ydouble:
		s->SmackerType = (s->SmackerType & ~6u) | Double;
		break;
	case Ynone:
		s->SmackerType &= ~6u;
		break;
	}
	switch (s->SmackerType & 6) {
	case Interlace:
		s->OpenFlags |= Yinterlace;
		break;
	case Double:
		s->OpenFlags |= Ydouble;
		break;
	}
	if (s->OpenFlags & Ynone)
		s->Height *= 2;
	s->opentime = Ld08f0() - t0;
	s->readtime += s->aheadtime;
	s->aheadtime = 0;
	s->bytesread += s->aheadread;
	s->openread = s->readtime;
	return (Smack*)s;
failtables:
	radfree(s->tables);
	radfree(s->types);
fail:
	file = s->file;
	if (!(flags & Given))
		radfree(s);
	if (!(flags & SMACKFILEHANDLE))
		L8c121(file);
	L11fc30();
	return NULL;
}

/*
 * L6e9f0 is smkc.asm L6e9f0: track i started, its ring as big as a
 * second and a frame of its sound, the timing track the first: whether
 * it is, the sound's hooks saying so
 */
U8
L6e9f0(Smk *s, U32 i)
{
	Smktrack *t;
	U32 rate, stereo, b16, persec;

	if (Lcf914 == NULL)
		return 0;
	rate = s->TrackType[i] >> 24 & Present ? s->TrackType[i] & 0xffffff : 0;
	if (rate == 0)
		return 0;
	stereo = s->TrackType[i] >> 28 & 1;
	b16 = s->TrackType[i] >> 29 & 1;
	persec = (b16 + 1) * rate * (stereo + 1);
	if (Lcf908 == NULL) {
		Lcf908 = L6f700(s, Nwork);
		if (Lcf908 == NULL)
			return 0;
	}
	t = s->tracks[i];
	memset(t, 0, sizeof *t);
	/*
	 * FIXED: the division faulted where its quotient passed 32 bits, a
	 * frame of more than 2^22 bytes of sound. The C keeps the
	 * quotient's low 32 bits.
	 */
	t->perframe = low32((uint64_t)(persec << 10) * s->frametime / 100000);
	t->due = persec << 9;
	t->size = ((t->perframe >> 9) + persec + 0xfff) & ~0xfffu;
	if (t->size < 0x2000)
		t->size = 0x2000;
	t->out = L6f700(s, t->size);
	t->in = t->out;
	t->ring = t->out;
	t->end = t->out + t->size;
	if (t->ring == NULL)
		return 0;
	t->persec = persec;
	t->rate = rate;
	t->bits16 = b16;
	t->stereo = stereo;
	if (!Lcf914(t, s->OpenFlags)) {
		radfree(t->ring);
		s->mem -= t->size;
		return 0;
	}
	t->largest = s->LargestInTrack[i] & ~3u;
	if (s->timer == 0xffffffff)
		s->timer = i;
	Lcf904++;
	return 1;
}

/*
 * L6eca0 is smkc.asm L6eca0: the frame's parts, after the last the
 * first or the ring frame, its palette read: whether it changed
 */
void
L6eca0(Smk *s)
{
	U8 old[0x300], *p, *pal, t, c;
	U32 n, i, k, to;
	S32 d;

	s->late = 0;
	d = (S32)(s->FrameNum - s->Frames);
	if (d >= 0) {
		if (s->SmackerType & Ring) {
			if (d == 0) {
				if (!(s->OpenFlags & SMACKPRELOADALL)) {
					s->frame = s->buf;
					s->FrameSize = framebytes(s, s->FrameNum);
					L6f300(s, s->buf, s->FrameSize);
				}
				goto parts;
			}
			s->FrameNum = 1;
		} else
			s->FrameNum = 0;
		L6f030(s);
	}
parts:
	p = s->frame;
	s->data = p;
	t = s->types[s->FrameNum];
	if (t & Palette)
		p += 4 * p[0];
	for (i = 0; i < 7; i++) {
		s->sound[i] = t & 2<<i ? p : NULL;
		if (s->sound[i] != NULL)
			p += get32(p);
	}
	s->video = p;
	s->SndSize = (U32)(p - s->data);
	if (!(t & Palette)) {
		s->NewPalette = 0;
		return;
	}
	memcpy(old, s->Palette, sizeof old);
	pal = s->Palette;
	p = s->frame + 1;
	/*
	 * FIXED: a palette's runs went on past its 256th colour, over the
	 * object's next fields, and took colours past the old palette's,
	 * from the stack, and a colour of 67 or more past Lcf941. The C
	 * ends each run at the 256th colour of both palettes, and takes 0
	 * for a colour past Lcf941.
	 */
	for (i = 0; (U16)i < 256;) {
		c = *p;
		if (c & 0x80) {
			n = (c & 0x7f) + 1;
			k = i;
			p++;
		} else if (c & 0x40) {
			n = (c & 0x3f) + 1;
			k = p[1];
			p += 2;
		} else {
			if (p[1] >= sizeof Lcf941 || p[2] >= sizeof Lcf941)
				smkfixed++;
			*pal++ = Lcf941[c];
			to = p[1];
			*pal++ = to < sizeof Lcf941 ? Lcf941[to] : 0;
			to = p[2];
			*pal++ = to < sizeof Lcf941 ? Lcf941[to] : 0;
			p += 3;
			i++;
			continue;
		}
		to = n;
		if (i + to > 256)
			to = 256 - i;
		if (k + to > 256)
			to = 256 - k;
		if (to != n)
			smkfixed++;
		memcpy(pal, old + 3*k, 3*to);
		pal += 3*n;
		i += n;
	}
	s->NewPalette = s->palframe != s->FrameNum;
}

/*
 * L6f030 is smkc.asm L6f030: the file ready to read the frame FrameNum,
 * from the bytes read ahead where they hold it, the frame read, and at
 * the first frame the palette cleared and the tracks restarted
 */
U32
L6f030(Smk *s)
{
	Smktrack *t;
	U32 sum, i, n, k;

	if (s->FrameNum == 0) {
		memset(s->Palette, 0, sizeof s->Palette);
		if (s->timer != 0xffffffff && s->tracks[s->timer]->total != 0) {
			n = 1;
			for (i = s->timer + 1; i < 7; i++)
				if (s->tracks[i] != NULL)
					n++;
			if (n == Lcf904) {
				for (i = 0; i < 7; i++) {
					t = s->tracks[i];
					if (t == NULL)
						continue;
					L11f910(t);
					t->bytes = 0;
					t->base = 0;
					t->total = 0;
					t->in = t->ring;
					t->out = t->ring;
					t->due -= t->played;
					t->played = 0;
				}
			}
		}
	}
	sum = 0;
	for (i = 0; i < s->FrameNum; i++)
		sum += framebytes(s, i);
	if (s->OpenFlags & SMACKPRELOADALL) {
		s->frame = s->buf + sum;
		return 0;
	}
	sum += s->first;
	if (sum >= s->pos && s->pos + s->aheadbytes >= sum) {
		k = sum - s->pos;
		s->aheadbytes -= k;
		s->aheadout += k;
		if (s->aheadout >= s->aheadend) {
			s->aheadout = s->ahead + (s->aheadout - s->aheadend);
			s->aheadend = s->ahead + s->aheadsize;
		}
	} else {
		s->aheadbytes = 0;
		s->aheadin = s->ahead;
		s->aheadout = s->ahead;
		s->aheadend = s->ahead + s->aheadsize;
		L8c0f1(s->file, sum);
		k = sum & 0xfff;
		if (k != 0) {
			s->ahead = NULL;
			k = L6f300(s, s->aheadout, Ahead - k);
			s->aheadbytes = k;
			s->aheadin += k;
			s->ahead = s->aheadout;
		}
	}
	s->pos = sum;
	if (s->OpenFlags & SMACKPRELOADALL)
		return 0;
	s->frame = s->buf;
	s->FrameSize = framebytes(s, s->FrameNum);
	return L6f300(s, s->buf, s->FrameSize);
}

/* L6f2b0 is smkc.asm L6f2b0: the frame FrameNum read from where the file is: its bytes, 0 when SmackOpen read them all */
U32
L6f2b0(Smk *s)
{
	if (s->OpenFlags & SMACKPRELOADALL)
		return 0;
	s->frame = s->buf;
	s->FrameSize = framebytes(s, s->FrameNum);
	return L6f300(s, s->buf, s->FrameSize);
}

/* the time of n bytes at SmackSimulate's rate from t0, waited for, or now */
static U32
simulate(Smk *s, U32 t0, U32 n)
{
	U32 now, t;

	if (s->simulate == 0)
		return Ld08f0();
	/*
	 * FIXED: the division faulted where its quotient passed 32 bits.
	 * The C keeps the quotient's low 32 bits.
	 */
	t = t0 + low32((uint64_t)n * 1000 / s->simulate);
	do
		now = Ld08f0();
	while (now < t);
	return now;
}

/*
 * L6f300 is smkc.asm L6f300: n bytes of the file into dst, the bytes
 * read ahead first, then straight in blocks of 4 KB to 16 KB, the last
 * 4 KB or less through the read ahead: the bytes read, ReadError set
 * when the file ends first
 */
U32
L6f300(Smk *s, U8 *dst, U32 n)
{
	U32 got, direct, k, chunk, t0;

	got = 0;
	direct = 0;
	t0 = Ld08f0();
	if (s->ahead == NULL) {
		L8c059(s->file, dst, n, &direct);
		got = direct;
		goto done;
	}
ahead:
	while (s->aheadbytes != 0) {
		k = (U32)(s->aheadend - s->aheadout);
		if (k > n)
			k = n;
		if (s->aheadbytes < k)
			k = s->aheadbytes;
		memcpy(dst, s->aheadout, k);
		s->aheadbytes -= k;
		s->pos += k;
		s->aheadout += k;
		if (s->aheadout >= s->aheadend) {
			s->aheadout = s->ahead;
			s->aheadend = s->ahead + s->aheadsize;
			if (s->aheadbytes == 0)
				s->aheadin = s->aheadout;
		}
		got += k;
		n -= k;
		dst += k;
		if (n == 0)
			break;
	}
	if (Lcf904)
		L11f914();
	while (n > 0x1000) {
		chunk = n > 0x4000 ? 0x4000 : n >> 12 << 12;
		L8c059(s->file, dst, chunk, &k);
		n -= k;
		dst += k;
		got += k;
		direct += k;
		s->pos += k;
		if (Lcf904)
			L11f914();
		if (chunk != k && n != 0) {
			s->ReadError = 1;
			break;
		}
	}
	if (n != 0) {
		chunk = (n + 0xfff) >> 12 << 12;
		L8c059(s->file, s->ahead, chunk, &k);
		direct += k;
		s->aheadout = s->ahead;
		s->aheadin = s->ahead + k;
		s->aheadbytes = k;
		if (chunk == k || n <= k)
			goto ahead;
		s->ReadError = 1;
	}
done:
	s->bytesread += direct;
	s->readtime += simulate(s, t0, direct) - t0;
	return got;
}

/*
 * L6f5f0 is smkc.asm L6f5f0: 4 KB more read ahead where there is room,
 * up to the last frame: the bytes read
 */
U32
L6f5f0(Smk *s)
{
	U32 got, t0;

	got = 0;
	if (s->FrameNum >= s->Frames)
		return 0;
	if ((S32)(s->aheadsize - s->aheadbytes) < 0x1000)
		return 0;
	t0 = Ld08f0();
	L8c059(s->file, s->aheadin, 0x1000, &got);
	s->aheadbytes += got;
	s->aheadin += got;
	if (s->aheadin > s->aheadend) {
		s->aheadend = s->aheadin;
		s->aheadin = s->ahead;
	}
	if (s->aheadbytes > s->aheadmost)
		s->aheadmost = s->aheadbytes;
	s->aheadread += got;
	s->aheadtime += simulate(s, t0, got) - t0;
	return got;
}

/* L6f700 is smkc.asm L6f700: n bytes of radmalloc, counted in s's memory */
static void*
L6f700(Smk *s, U32 n)
{
	s->mem += n;
	if (s->mem > s->memmost)
		s->memmost = s->mem;
	return radmalloc(n);
}
