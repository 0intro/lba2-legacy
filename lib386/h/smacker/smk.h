/*
 * smk.h: Smacker 3.0h's modules in C, lib386/smacker/sdk's smkc.c,
 * smkcode.c, smkasm.c and smkmss.c, which translate the assembly
 * LBA2.DOS links: the structures as the assembly lays them out, and
 * what each module gives the others. smack.h declares what the game
 * calls. A file includes rad.h first.
 */

typedef struct Smk Smk;
typedef struct Smktrack Smktrack;
typedef struct Smkdesc Smkdesc;
typedef struct Smkcache Smkcache;
typedef struct Smktables Smktables;
typedef struct Smksum Smksum;
typedef struct Smkdec Smkdec;

/* a big tree's cache of its last three values, which its escape codes give */
struct Smkcache
{
	U32	start;		/* what the three hold at each frame's start */
	U32	*slot[3];	/* the escape codes' leaves, the last value first */
};

/*
 * The decoder's tables, which smkcode's La0aa0 reads from a video's
 * trees, the trees' nodes after them: MMap's (the mono blocks' maps),
 * MClr's (their colours), Full's (the full blocks' pixels) and Type's
 * (each run of blocks' type, length and colour). A node is a word: a
 * leaf's value in its high half, which a palette's remapping sets, and
 * its low half the value read, an inner node's distance to its right
 * child shifted up 13 bits and its low half the mark, the left child
 * next. Each lookup takes a tree's first bits to the node they reach,
 * its entries the node's offset from the tables shifted up 8 bits and
 * in the low byte the bits it takes.
 */
struct Smktables
{
	U32	size[4];	/* the nodes' bytes of each tree */
	U32	mmap[0x800];	/* the lookups: of 11 bits */
	U32	mclr[0x400];	/* 10 */
	U32	full[0x1000];	/* 12 */
	U32	type[0x100];	/* 8 */
	U16	mark[2];	/* the inner nodes' low half, a value apart from every leaf's, and 2 bytes */
	Smkcache	cache[4];	/* the trees' caches as read */
	U32	unused[5];
};

/*
 * Where SmackToBuffer has the frames go: SmackToBuffer's part, then
 * La4320's, the state of La4340's rectangles and the map of the blocks
 * a frame changed, a byte for each 16, La3720's.
 */
struct Smkdesc
{
	U8	mode;		/* 1 a buffer, 0 the screen */
	U8	doubled;	/* 1 when each row is written twice */
	U16	unused;
	U8	*dst;		/* the first block's top left pixel */
	U32	bw;		/* the blocks of a row */
	U32	bh;		/* the rows of blocks */
	S32	back;		/* from a block's last row to the next block */
	S32	solidback;	/* from a run's last row to its first */
	S32	pitch;		/* the bytes between two rows, below 0 when the frame is upside down */
	S32	rowstep;	/* from a row of blocks' end to the next row's first block */
	U8	done;		/* La4340's: the map read to its end */
	U8	split;		/* a rectangle goes on into the next row */
	U8	started;
	U8	unused1;
	U32	width;		/* the frame's pixels */
	U32	height;
	U32	x;		/* where La4340 goes on */
	U32	y;
	U8	*at;		/* the map's byte there */
	U8	map[];		/* 1 for the groups of 16 blocks a frame changed */
};

/* a sound track, smkc's and smkmss's */
struct Smktrack
{
	U8	*ring;		/* the sound, a ring */
	U8	*end;		/* its end */
	U8	*out;		/* smkmss's: what goes next to the sound card */
	U8	*in;		/* where the next frame's sound goes */
	U32	bytes;		/* the bytes in the ring */
	U32	persec;		/* the bytes of a second */
	U32	size;		/* the ring's bytes */
	U32	perframe;	/* the bytes of a frame, shifted up 10 bits */
	U32	played;		/* the bytes the frames since base took, shifted up 10 bits */
	U32	base;		/* the position frames are timed from */
	U32	due;		/* the bytes the frames so far took, shifted up 10 bits */
	U32	total;		/* the bytes the ring took in */
	U32	overflows;	/* the frames whose sound overflowed the ring */
	U32	skips;		/* the frames whose sound came late */
	U32	largest;	/* the largest frame's sound */
	Smktrack	*next;	/* smkmss's: the tracks playing */
	void	*sample;	/* smkmss's: MSS's sample */
	U32	half;		/* smkmss's: a buffer's bytes */
	U32	rate;		/* the samples of a second */
	U32	none;		/* the frame's sound was 0 bytes */
	U32	bits16;		/* the samples are 16 bits */
	U32	stereo;
	U32	behind;
	U32	waited;
	U32	sent;		/* smkmss's: the bytes played before the buffers */
	U8	*buf[2];	/* smkmss's: the buffers */
	U32	unused[2];
	U32	minbuf;		/* smkmss's: MSS's smallest buffer */
	U32	queued;		/* smkmss's: the bytes in the buffers */
	U32	since;		/* smkmss's: when they began */
	U32	unused1;
};

/* SmackSummary's */
struct Smksum
{
	U32	TotalTime;
	U32	MS100PerFrame;
	U32	TotalOpenTime;
	U32	TotalFrames;
	U32	SkippedFrames;
	U32	SoundSkips;
	U32	TotalBlitTime;
	U32	TotalReadTime;
	U32	TotalDecompTime;
	U32	TotalBackReadTime;
	U32	TotalReadSpeed;
	U32	SlowestFrameTime;
	U32	Slowest2FrameTime;
	U32	SlowestFrameNum;
	U32	Slowest2FrameNum;
	U32	AverageFrameSize;
	U32	Highest1SecRate;
	U32	Highest1SecFrame;
	U32	HighestMemAmount;
	U32	TotalExtraMemory;
	U32	HighestExtraUsed;
};

/*
 * A video, as SmackOpen makes it: the file's header, the frame's state
 * and Smacker's own. The first part is smack.h's Smack up to TopOfs.
 */
struct Smk
{
	U32	Version;	/* 'SMK2' */
	U32	Width;
	U32	Height;
	U32	Frames;
	S32	MSPerFrame;	/* milliseconds, or below 0 hundredths of them */
	U32	SmackerType;	/* bit 0 a ring frame, 1 interlaced, 2 doubled */
	U32	LargestInTrack[7];
	U32	tablesize;	/* the trees' bytes in the file */
	U32	codesize;	/* their nodes': MMap's */
	U32	absize;		/* MClr's */
	U32	detailsize;	/* Full's */
	U32	typesize;	/* Type's */
	U32	TrackType[7];	/* bit 31 compressed, 30 present, 29 16 bits, 28 stereo, the rate below */
	U32	extra;
	U32	NewPalette;
	U8	Palette[772];
	U32	PalType;
	U32	FrameNum;
	U32	FrameSize;
	U32	SndSize;
	S32	LastRectx;
	S32	LastRecty;
	S32	LastRectw;
	S32	LastRecth;
	U32	OpenFlags;
	U32	LeftOfs;
	U32	TopOfs;
	U32	ReadError;
	U32	unused;
	S32	file;		/* the handle read, -1 none */
	U32	bufsize;	/* buf's bytes */
	Smktables	*tables;	/* the decoder's */
	Smkdesc	*desc;		/* where the frames go */
	U32	descsize;
	U32	first;		/* the first frame's offset in the file */
	U8	*buf;		/* the frames read */
	U8	*frame;		/* this frame in buf */
	U32	palframe;	/* the frame whose palette shows, -1 none */
	U8	*sizes;		/* each frame's bytes, a word each, bit 0 a key frame */
	U8	*types;		/* each frame's parts: bit 0 a palette, 1 to 7 a track's sound */
	U8	*data;		/* the frame's data */
	U8	*sound[7];	/* each track's in it */
	U8	*video;		/* the video's in it */
	U32	rectstate;	/* SmackToBufferRect's: 0, 1 the first, 2 the rest, 3 the end */
	S32	rect[4];	/* La4340's rectangle: x, y, w, h */
	U32	late;		/* SmackWait saw the frame late */
	U32	due;		/* when the next frame is due, in hundredths of milliseconds, -1 none */
	U32	frametime;	/* a frame's, in hundredths of milliseconds */
	Smktrack	*tracks[7];
	U32	timer;		/* the track the frames follow, -1 none */
	U32	syncing;	/* the frames wait for the sound */
	U32	soundoff;	/* SmackSoundOnOff's */
	U8	*ahead;		/* the bytes read ahead, a ring */
	U8	*aheadend;	/* its end */
	U8	*aheadout;	/* where the reads take the next */
	U8	*aheadin;	/* where the next read ahead goes */
	U32	aheadbytes;	/* the bytes in it */
	U32	aheadsize;	/* its size, 0 none */
	U32	pos;		/* the file's position */
	U32	bytesread;
	U32	readtime;
	U32	aheadread;	/* the bytes read ahead */
	U32	aheadtime;
	U32	aheadmost;	/* the most bytes ahead */
	U32	mem;		/* the bytes allocated */
	U32	framestart;	/* when DoFrame began, 0 none */
	U32	decompstart;	/* when DoFrame decoded, 0 none */
	U32	blitstart;	/* when SmackToBufferRect began, 0 none */
	U32	started;	/* when the first frame began, 0 before */
	U32	opentime;
	U32	openread;	/* readtime when SmackOpen ended */
	U32	done;		/* the frames decoded */
	U32	skipped;
	U32	blittime;
	U32	decomptime;
	U32	slowest;	/* the two slowest frames' times */
	U32	slowest2;
	U32	slowestnum;	/* and their numbers */
	U32	slowest2num;
	U32	average;	/* a frame's bytes */
	U32	memmost;	/* the most bytes allocated */
	U32	simulate;	/* the rate SmackSimulate sets, bytes a second, 0 none */
	U32	highrate;	/* the most bytes of a second */
	U32	highframe;	/* where it begins */
};

/* smkc.c's, smkc.asm's data */
extern U32	Lcf904;
extern U8	*Lcf908;
extern U32	Lcf90c;
extern S32	Lcf910;
extern U8	(*Lcf914)(Smktrack*, U32);
extern void	(*Lcf918)(Smktrack*);
extern U8	(*Lcf91c)(Smktrack*);
extern void	(*Lcf920)(Smktrack*, U32, U32);
extern char	Lcf924[];
extern U8	Lcf941[67];
extern void	(*L11f910)(Smktrack*);
extern void	(*L11f914)(void);
extern U32	(*L11f918)(Smktrack*);
extern void	(*L11f91c)(Smktrack*);

/* and the routines Smacker alone calls */
U8*	L6c3b0(U8*, U8*, U8*, U8*, U32);
void	L6c560(void);
U32	L6c610(Smk*, U32);
U32	L6c680(Smk*, U32);
void	L6c930(Smk*, U32);
U32	L6c970(Smk*, U8*, U32);
void	L6caa0(Smk*, U8*, U32, U32);
void	L6cd30(Smk*, U8*);
void	L6d600(Smk*, Smksum*);
U8	L6d930(Smk*);
void	L6d9b0(Smk*);
U32	L6df10(Smk*, U32);
void	L6e150(S32);
void	L6e170(U32);
U8	L6e9f0(Smk*, U32);
U32	L6ec70(U32*);
void	L6eca0(Smk*);
U32	L6f030(Smk*);
U32	L6f2b0(Smk*);
U32	L6f300(Smk*, U8*, U32);
U32	L6f5f0(Smk*);

/* smkcode.c's, smkcode.asm's data */
extern U32	*Ld0900[4];
extern Smkcache	Ld0910[4];
extern int	(*Ld0950[4])(Smkdec*, U32);
extern S32	Ld0960;
extern U32	Ld0964;
extern U32	Ld0968;
extern S32	Ld096c;
extern U32	Ld0970;
extern U32	Ld0974;
extern U32	Ld0978;
extern U32	Ld0980;
extern S32	Ld0984;
extern S32	Ld0988;
extern U32	*Ld098c;
extern U32	*Ld0990;
extern U32	*Ld0994;
extern U32	*Ld0998;
extern void	(*Ld099c)(void);
extern U8	*Ld09a0;
extern U8	*Ld09a4;
extern U32	Ld09a8;
extern U32	Ld09ac;
extern U32	Ld09b0;
extern U32	Ld09b4;
extern U8	Ld09c0;
extern U16	Ld09d0;
extern U32	Ld09e0[64];
extern U16	Ld0ae0[3];
extern U32	Ld0af0;
extern U32	Ld0af4;
extern U8	*Ld0af8;
extern U8	*Ld0afc;
extern U8	*Ld0f00;
extern Smktables	*Ld0f04;
extern U32	Ld0f08;
extern U32	Ld0f0c;
extern U32	Ld0f10;
extern U32	Ld0f14;
extern U32	Ld0f20;
extern U8	*Ld0f24;
extern U8	*Ld0f28;
extern U8	*Ld0f2c;
extern U8	*Ld0f30;
extern char	La452f[];

/* smkcode.c's alone: the times the C departed from the assembly, at each FIXED: */
extern U32	smkfixed;

/* and its routines smkc calls */
U32	La0a90(void);
void	La0aa0(U8*, Smktables*, U32, U32, U32, U32);
void	La3720(U8*, Smktables*, Smkdesc*);
void	La3af0(U8*, U32, U8*, U8*, U8*, U8*);
U32	La4320(U32, U32);
U32	La4340(Smkdesc*, S32*);
void	La4460(Smktables*, U8*);
void	monorows(U32, U32, U32*, U32*);

/* smkasm.c's, smkasm.asm's data and routine */
extern U32	Ld08f4;
extern U32	Ld08f8;
extern void	(*Ld08fc)(void);
extern U16	L11fc36;
extern U16	L11fc38;
extern U16	L11fc3a;
void	L8bf90(void);

/*
 * smkasm.asm's routines on DOS's files and the timer, which stay in
 * assembly and the port gives: the timer's start, which sets Ld08f0 and
 * L11fc30, and the files', each as DOS's call of its number, the
 * buffers' segments left out: 3dh open, -1 on error, 3fh read, which
 * also gives the bytes read in its last argument, 42h seek from the
 * start or from the position, the position after, and 3eh close.
 */
void	L8bee0(void);
S32	L8c000(const char*, U32);
U32	L8c059(S32, void*, U32, U32*);
U32	L8c0f1(S32, U32);
U32	L8c115(S32, U32);
void	L8c121(S32);

/*
 * smkmss.c's, smkmss.asm's data, the clock in milliseconds and the
 * sound's end among them, which smkc reads, and the sound's hooks
 * SmackSoundUseMSS sets
 */
extern Smktrack	*Ld08e0;
extern void	*Ld08e4;
extern U32	Ld08e8;
extern void	*Ld08ec;
extern U32	(*Ld08f0)(void);
extern void	*L11fc10;
extern void	*L11fc14;
extern S32	L11fc18;
extern S32	L11fc1c;
extern S32	L11fc20;
extern void	(*L11fc30)(void);
void	L8b720(Smktrack*, U32, U32);
void	L8b790(void);
U32	L8b7a0(void);
void	L8b7b0(Smktrack*);
void	L8b830(Smktrack*);
U8	L8b860(Smktrack*, U32);
U32	L8bad0(Smktrack*);
void	L8bb20(void);
