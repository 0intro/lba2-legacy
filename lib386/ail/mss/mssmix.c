#include <stdint.h>
#include <string.h>
#include <ail/mss.h>
#include <ail/mssint.h>

/* mssmix.asm's _DATA at Ld7158, the 4 bytes after mixop unused */
U32	mixop;
U8	*mixsrcend;
U8	*mixbuild;
U8	*mixbuildend;
U32	mixfrac;
U32	mixstepup;
U32	mixstep;

/* imasteps is mssmix.asm Ld7178: IMA ADPCM's steps */
const U16	imasteps[89] = {
	7, 8, 9, 10, 11, 12, 13, 14, 16, 17, 19, 21, 23, 25, 28, 31,
	34, 37, 41, 45, 50, 55, 60, 66, 73, 80, 88, 97, 107, 118, 130, 143,
	157, 173, 190, 209, 230, 253, 279, 307, 337, 371, 408, 449, 494, 544, 598, 658,
	724, 796, 876, 963, 1060, 1166, 1282, 1411, 1552, 1707, 1878, 2066, 2272, 2499, 2749, 3024,
	3327, 3660, 4026, 4428, 4871, 5358, 5894, 6484, 7132, 7845, 8630, 9493, 10442, 11487, 12635, 13899,
	15289, 16818, 18500, 20350, 22385, 24623, 27086, 29794, 32767,
};

/* imaindexes is mssmix.asm Ld722a: each code's change of the step's index */
const S8	imaindexes[16] = {
	-1, -1, -1, -1, 2, 4, 6, 8, -1, -1, -1, -1, 2, 4, 6, 8,
};

/* mssmix.asm Ld723a: the end of the data mixlock locks */
static U8	mixend[2];

/*
 * mssmix.asm's table at L9a87c, as a routine for each operation of
 * mixsample: 1 where it has one
 */
static const U8	merges[144] = {
	1, 1, 1, 1, 1, 1, 1, 1, 0, 1, 0, 1, 1, 1, 1, 1,	/* 0x00 */
	1, 1, 1, 1, 1, 1, 1, 1, 0, 1, 0, 1, 1, 1, 1, 1,	/* 0x10 */
	1, 1, 1, 1, 0, 0, 0, 0, 0, 1, 0, 1, 0, 0, 0, 0,	/* 0x20 */
	1, 1, 1, 1, 1, 1, 1, 1, 0, 1, 0, 1, 1, 1, 1, 1,	/* 0x30 */
	0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 1, 1, 1, 1, 1,	/* 0x40 */
	0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 1, 1, 1, 1, 1,	/* 0x50 */
	0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 1, 0, 0, 0, 0,	/* 0x60 */
	0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 1, 1, 1, 1, 1,	/* 0x70 */
	1, 1, 1, 1, 1, 1, 1, 1, 0, 1, 0, 1, 1, 1, 1, 1,	/* 0x80 */
};

/*
 * mssmix.asm's table at L9a67c, as a routine for each operation of
 * mixcopy: 1 where it has one
 */
static const U8	copies[128] = {
	1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,	/* 0x00 */
	1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0,	/* 0x10 */
	1, 1, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,	/* 0x20 */
	1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,	/* 0x30 */
	1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,	/* 0x40 */
	1, 1, 1, 1, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0,	/* 0x50 */
	1, 1, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,	/* 0x60 */
	1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,	/* 0x70 */
};

/* the little-endian words and longs of the data and the buffers */
static S32
s16at(U8 *p)
{
	return (S16)(p[0] | p[1]<<8);
}

static U32
u32at(U8 *p)
{
	return p[0] | p[1]<<8 | p[2]<<16 | (U32)p[3]<<24;
}

static void
put16(U8 *p, U32 v)
{
	p[0] = v;
	p[1] = v >> 8;
}

static void
put32(U8 *p, U32 v)
{
	p[0] = v;
	p[1] = v >> 8;
	p[2] = v >> 16;
	p[3] = v >> 24;
}

/* the build buffer's long at p plus v */
static void
add32(U8 *p, S32 v)
{
	put32(p, u32at(p) + (U32)v);
}

/* x scaled by a factor out of 128 */
static S32
scale(S32 x, S32 v)
{
	return (S32)((U32)x * (U32)v) >> 7;
}

/* a channel of PCM data: 16 bits, or 8 shifted to 16, its sign bit flipped for Mflip */
static S32
chan(U8 *p, U32 op)
{
	U32 x;

	if (op & M8bits)
		x = (U32)(S32)(S8)p[0] << 8;
	else
		x = (U32)s16at(p);
	if (op & Mflip)
		x ^= 0xffff8000;
	return (S32)x;
}

/* the bytes of a resampling routine's next step, the fraction moved on */
static U32
nextstep(Mixer *m)
{
	U32 f;

	f = m->frac + mixfrac;
	if (f < m->frac) {
		m->frac = f;
		return mixstepup;
	}
	m->frac = f;
	return mixstep;
}

/*
 * mergepcm stands for the routines of PCM data in the table at L9a87c,
 * L9b6fa to L9c4b6, each one an operation's: the data merged from
 * m->src, a frame at a time, until mixsrcend or the build buffer's end.
 * Eight bits scaled go through vol_scale, a long for each byte, the
 * others times its first long, the left's, and its 256th, the right's.
 */
static void
mergepcm(Mixer *m, U32 op)
{
	U8 *p, *q;
	S32 *v;
	S32 l, r;
	U32 f, chanbytes;

	v = m->vol;
	chanbytes = (op & M8bits) ? 1 : 2;
	while (m->src < mixsrcend) {
		p = m->src;
		q = p + chanbytes;
		if (op & Mswap) {
			p = q;
			q = m->src;
		}
		if ((op & M8bits) && (op & Mvolume)) {
			l = v[p[0]];
			r = v[256 + ((op & Msrcstereo) ? q[0] : p[0])];
			if (op & Mdeststereo) {
				add32(m->dest, l);
				add32(m->dest + 4, r);
			} else if (op & Msrcstereo)
				add32(m->dest, l + r);
			else
				add32(m->dest, l);
		} else {
			l = chan(p, op);
			r = (op & Msrcstereo) ? chan(q, op) : l;
			if (op & Mdeststereo) {
				if (op & Mvolume) {
					l = scale(l, v[0]);
					r = scale(r, v[256]);
				}
				add32(m->dest, l);
				add32(m->dest + 4, r);
			} else if (op & Msrcstereo)
				add32(m->dest, (S32)((U32)l*(U32)v[0] + (U32)r*(U32)v[256]) >> 7);
			else if (op & Mvolume)
				add32(m->dest, scale(l, v[0]));
			else
				add32(m->dest, l);
		}
		m->dest += (op & Mdeststereo) ? 8 : 4;
		if (op & Mresample) {
			if ((op & (M8bits|Msrcstereo)) == M8bits) {
				f = m->frac + mixfrac;
				m->src += mixstep + (f < m->frac);
				m->frac = f;
			} else
				m->src += nextstep(m);
		} else
			m->src += (op & Msrcstereo) ? 2*chanbytes : chanbytes;
		if (m->dest >= mixbuildend)
			break;
	}
}

/*
 * decode is the routines' decoding of IMA ADPCM: the 8 codes of the
 * long w into the 8 samples of a channel at out, apart by stride bytes,
 * from the last sample there and the step's index after them.
 */
static void
decode(U8 *out, U32 w, int stride)
{
	S32 pred;
	U32 idx, step, diff, code;
	int k;

	pred = s16at(out + 7*stride);
	idx = out[8*stride];
	for (k = 0; k < 8; k++) {
		/*
		 * FIXED: an index past 88, from a block's header or a state set
		 * so, reads the assembly's step past its table: the C reads the
		 * last step for it.
		 */
		step = imasteps[idx < 88 ? idx : 88];
		diff = 0;
		if (w & 4)
			diff = step;
		step >>= 1;
		if (w & 2)
			diff += step;
		step >>= 1;
		if (w & 1)
			diff += step;
		step >>= 1;
		diff += step;
		if (w & 8)
			pred -= (S32)diff;
		else
			pred += (S32)diff;
		code = w & 0xf;
		w >>= 4;
		if (pred > 0x7fff)
			pred = 0x7fff;
		else if (pred < -0x8000)
			pred = -0x8000;
		put16(out + k*stride, pred);
		idx += imaindexes[code];
		if ((S32)idx < 0)
			idx = 0;
		else if ((S8)idx > 88)
			idx = (idx & ~0xffu) | 88;
	}
	out[8*stride] = idx;
}

/*
 * mergeadpcm stands for the routines of IMA ADPCM in the table at
 * L9a87c, L9c4f6 to L9d49e: the samples decoded ahead merged from
 * a->offset, a group of 8 decoded from m->src each time they run out,
 * until the data end there or the build buffer does. Mono data merged
 * into a mono build buffer go in unscaled, whatever their volume.
 */
static void
mergeadpcm(Mixer *m, U32 op)
{
	ADPCMDATA *a;
	S32 *v;
	S32 l, r;
	U32 off, group;

	a = m->adpcm;
	v = m->vol;
	group = (op & Msrcstereo) ? 32 : 16;
	off = a->offset;
	for (;;) {
		while (off >= group) {
			if (m->src >= mixsrcend)
				goto done;
			if (a->blockleft == 0 && (op & Msrcstereo)) {
				a->buf[28] = m->src[0];
				a->buf[29] = m->src[1];
				a->buf[30] = m->src[4];
				a->buf[31] = m->src[5];
				a->buf[32] = m->src[2];
				a->buf[34] = m->src[6];
				a->buf[35] = 0;
				a->blockleft = a->blocksize - 8;
				m->src += 8;
				off -= 4;
			} else if (a->blockleft == 0) {
				a->buf[14] = m->src[0];
				a->buf[15] = m->src[1];
				a->buf[16] = m->src[2];
				a->blockleft = a->blocksize - 4;
				m->src += 4;
				off -= 2;
			} else if (op & Msrcstereo) {
				/*
				 * FIXED: the assembly decodes the right channel after the
				 * left where bit 1 of the address it reached is set, for a
				 * state aligned to 4 bytes as MSS's samples hold it: the C
				 * decodes both wherever the state lies.
				 */
				a->blockleft -= 8;
				decode(a->buf, u32at(m->src), 4);
				decode(a->buf + 2, u32at(m->src + 4), 4);
				m->src += 8;
				off -= 32;
			} else {
				a->blockleft -= 4;
				decode(a->buf, u32at(m->src), 2);
				m->src += 4;
				off -= 16;
			}
		}
		l = s16at(a->buf + off);
		r = (op & Msrcstereo) ? s16at(a->buf + off + 2) : l;
		if (op & Mdeststereo) {
			if (op & Mvolume) {
				l = scale(l, v[0]);
				r = scale(r, v[256]);
			}
			add32(m->dest, l);
			add32(m->dest + 4, r);
			m->dest += 8;
		} else {
			if (op & Msrcstereo)
				l = (S32)((U32)l*(U32)v[0] + (U32)r*(U32)v[256]) >> 7;
			add32(m->dest, l);
			m->dest += 4;
		}
		if (op & Mresample)
			off += nextstep(m);
		else
			off += (op & Msrcstereo) ? 4 : 2;
		if (m->dest >= mixbuildend)
			break;
	}
done:
	a->offset = off;
}

/*
 * The routine of the table at L9a87c for the operation op, as mixsample
 * calls it: 0 where the table has none.
 */
int
mixmerge(Mixer *m, U32 op)
{
	if (op >= sizeof merges || merges[op] == 0)
		return 0;
	if (op & Madpcm)
		mergeadpcm(m, op);
	else
		mergepcm(m, op);
	return 1;
}

/* a long of the build buffer clipped to 16 bits */
static S32
clip(S32 x)
{
	if (x > 0x7fff)
		return 0x7fff;
	if (x < -0x8000)
		return -0x8000;
	return x;
}

/*
 * mixout stands for the routines of the table at L9a67c, L9aabc to
 * L9b6a4, each one an operation's: n frames of the build buffer at src
 * into the half buffer at dest, in 8 bits their bits 8 to 15, the right
 * channel at right where they split. It gives 0 where the table has no
 * routine.
 */
int
mixout(U8 *src, U8 *dest, U8 *right, U32 n, U32 op)
{
	U32 l, r, t;

	if (op >= sizeof copies || copies[op] == 0)
		return 0;
	/* FIXED: n of 0 runs the assembly's loop 2^32 times: the C returns at once. */
	if (n == 0)
		return 1;
	do {
		l = u32at(src);
		r = 0;
		if (op & Cstereo) {
			r = u32at(src + 4);
			src += 8;
		} else
			src += 4;
		if (op & Cclip) {
			l = (U32)clip((S32)l);
			r = (U32)clip((S32)r);
		}
		if ((op & Csigned) == 0) {
			l ^= 0x8000;
			r ^= 0x8000;
		}
		if (op & Corder) {
			t = l;
			l = r;
			r = t;
		}
		if (op & C16bits) {
			if (op & Cpolarity) {
				l = (l & 0xff)<<8 | ((l >> 8) & 0xff);
				r = (r & 0xff)<<8 | ((r >> 8) & 0xff);
			}
			if ((op & Cstereo) == 0) {
				put16(dest, l);
				dest += 2;
			} else if (op & Csplit) {
				put16(dest, l);
				put16(right, r);
				dest += 2;
				right += 2;
			} else {
				put16(dest, l);
				put16(dest + 2, r);
				dest += 4;
			}
		} else {
			if ((op & Cstereo) == 0) {
				*dest++ = l >> 8;
			} else if (op & Csplit) {
				*dest++ = l >> 8;
				*right++ = r >> 8;
			} else {
				dest[0] = l >> 8;
				dest[1] = r >> 8;
				dest += 2;
			}
		}
	} while (--n != 0);
	return 1;
}

/*
 * mixsample is mssmix.asm L9d61a: S's data from its buffer's position,
 * srclen bytes at most, merged into the build buffer from its byte
 * destoff, through the routine for its format, volume, pan and rate,
 * the step's fraction from a half. It moves the buffer's position past
 * the data merged and gives the build buffer's byte reached.
 */
U32
mixsample(HSAMPLE S, U32 srclen, U32 destoff)
{
	HDIGDRIVER dig;
	Mixer m;
	U32 op, rate, ratio, div, d, n, up;

	dig = S->driver;
	op = 0;
	if (dig->hw_format & DIG_F_STEREO_MASK)
		op |= Mdeststereo;
	if (S->format & DIG_F_STEREO_MASK) {
		op |= Msrcstereo;
		if (S->flags & DIG_PCM_ORDER)
			op |= Mswap;
	}
	if ((S->format & (DIG_F_16BITS_MASK|DIG_F_ADPCM_MASK)) == 0)
		op |= M8bits;
	else if (S->format & DIG_F_ADPCM_MASK)
		op |= Madpcm;
	if ((op & (Msrcstereo|Mdeststereo)) == Msrcstereo || S->volume != 127
	|| dig->master_volume != 127 || S->pan != 64)
		op |= Mvolume;
	if ((op & (Mvolume|M8bits)) == (Mvolume|M8bits) || (S->flags & DIG_PCM_SIGN) == 0)
		op |= Mflip;
	mixop = op;
	rate = S->playback_rate;
	if ((S32)rate <= 0)
		rate = 1;
	/*
	 * FIXED: the assembly's division faults for a hardware rate of a
	 * multiple of 65536, and where the quotient passes 32 bits. The C
	 * gives 0 for the first and the quotient's low 32 bits for the
	 * second.
	 */
	div = (U32)dig->DMA_rate << 16;
	ratio = div == 0 ? 0 : (U32)(((uint64_t)rate << 32) / div);
	d = ratio - 0x10000;
	if ((S32)d <= 0)
		d = -d;
	if (d > (U32)AIL_preference[DIG_RESAMPLING_TOLERANCE]) {
		mixfrac = ratio << 16;
		n = ratio >> 16;
		up = n + 1;
		if (op & Msrcstereo) {
			n <<= 1;
			up <<= 1;
		}
		if ((op & M8bits) == 0) {
			n <<= 1;
			up <<= 1;
		}
		mixstepup = up;
		mixstep = n;
		mixop |= Mresample;
	}
	mixbuild = (U8*)dig->build_buffer;
	mixbuildend = mixbuild + dig->build_size;
	m.dest = mixbuild + destoff;
	m.src = (U8*)S->start[S->current_buffer] + S->pos[S->current_buffer];
	mixsrcend = m.src + srclen;
	m.vol = S->vol_scale[0];
	m.adpcm = &S->adpcm;
	m.frac = 0x80000000;
	/*
	 * FIXED: an operation without a routine, IMA ADPCM unsigned or in
	 * the other order, calls the assembly's table's 0 or past its end:
	 * the C leaves the build buffer and the sample as they were.
	 */
	mixmerge(&m, mixop);
	S->pos[S->current_buffer] = m.src - (U8*)S->start[S->current_buffer];
	return m.dest - mixbuild;
}

/*
 * mixcopy is mssmix.asm L9d778: the build buffer into the half buffer
 * half, in the driver's format, clipped where more than one sample
 * merged.
 */
void
mixcopy(HDIGDRIVER dig, S32 half)
{
	U8 *dest, *right;
	U32 off;

	mixop = dig->hw_mode_flags & 0xf;
	if (dig->hw_format == DIG_F_STEREO_8 || dig->hw_format == DIG_F_STEREO_16)
		mixop |= Cstereo;
	if (dig->hw_format == DIG_F_MONO_16 || dig->hw_format == DIG_F_STEREO_16)
		mixop |= C16bits;
	if ((U32)dig->n_active_samples > 1)
		mixop |= Cclip;
	right = NULL;
	if ((dig->hw_mode_flags & DIG_DUAL_DMA) == 0) {
		dest = dig->DMA[half];
		if (dig->hw_mode_flags & DIG_PCM_SPLIT)
			right = dest + ((U32)dig->half_buffer_size >> 1);
	} else {
		mixop |= Csplit;
		dest = dig->DMA[0];
		right = dest + dig->half_buffer_size;
		off = ((U32)dig->half_buffer_size >> 1) * (U32)half;
		dest += off;
		right += off;
	}
	/*
	 * FIXED: a mode without a routine, of the driver's flags, calls the
	 * assembly's table's 0: the C leaves the half buffer as it was.
	 */
	mixout((U8*)dig->build_buffer, dest, right, dig->samples_per_buffer, mixop);
}

/* mixclear is mssmix.asm L9d80b: the build buffer cleared */
void
mixclear(HDIGDRIVER dig)
{
	memset(dig->build_buffer, 0, (U32)dig->build_size);
}

/*
 * mixlock is mssmix.asm L9d87d: the mixer's data, and its code from the
 * table at L9a67c to its own end, locked for the interrupt that runs
 * it. In C the tables stand for the code.
 */
void
mixlock(void)
{
	AIL_vmm_lock_range(&mixop, mixend);
	AIL_vmm_lock_range((void*)copies, (void*)&merges[sizeof merges]);
}
