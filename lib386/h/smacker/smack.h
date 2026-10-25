/*
 * smack.h: the interface of Smacker 3.0h (SMACK.LIB for DOS,
 * SMACKW32.DLL for Windows) that LBA2 calls, written from LBA2.DOS and
 * LBA2.EXE. rad.h gives the calling conventions.
 */
#ifndef SMACK_H
#define SMACK_H

#include "rad.h"

#ifdef __cplusplus
extern "C" {
#endif

/* a video opened: its header as the file gives it, then the state */
typedef struct SmackTag {
	U32	Version;
	U32	Width;
	U32	Height;
	U32	Frames;
	U32	MSPerFrame;
	U32	SmackerType;
	U32	LargestInTrack[7];
	U32	tablesize;
	U32	codesize;
	U32	absize;
	U32	detailsize;
	U32	typesize;
	U32	TrackType[7];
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
	U32	LargestFrameSize;
	U32	Highest1SecRate;
	U32	Highest1SecFrame;
	U32	ReadError;
	U32	addr32;
} Smack;

/* SmackOpen's flags */
#define SMACKNEEDPAN		0x00020L
#define SMACKNEEDVOLUME		0x00040L
#define SMACKFRAMERATE		0x00080L
#define SMACKLOADEXTRA		0x00100L
#define SMACKPRELOADALL		0x00200L
#define SMACKNOSKIP		0x00400L
#define SMACKSIMULATE		0x00800L
#define SMACKFILEHANDLE		0x01000L
#define SMACKTRACK1		0x02000L
#define SMACKTRACK2		0x04000L
#define SMACKTRACK3		0x08000L
#define SMACKTRACK4		0x10000L
#define SMACKTRACK5		0x20000L
#define SMACKTRACK6		0x40000L
#define SMACKTRACK7		0x80000L
#define SMACKTRACKS		(SMACKTRACK1|SMACKTRACK2|SMACKTRACK3|SMACKTRACK4|SMACKTRACK5|SMACKTRACK6|SMACKTRACK7)
#define SMACKAUTOEXTRA		0xffffffffL

RADEXPFUNC Smack PTR4 * RADEXPLINK SmackOpen(const char PTR4 *name, U32 flags, U32 extrabuf);
RADEXPFUNC void RADEXPLINK SmackClose(Smack PTR4 *smk);
RADEXPFUNC U32 RADEXPLINK SmackDoFrame(Smack PTR4 *smk);
RADEXPFUNC void RADEXPLINK SmackNextFrame(Smack PTR4 *smk);
RADEXPFUNC U32 RADEXPLINK SmackWait(Smack PTR4 *smk);
RADEXPFUNC void RADEXPLINK SmackToBuffer(Smack PTR4 *smk, U32 left, U32 top, U32 Pitch, U32 destheight, void PTR4 *buf, U32 Flags);
RADEXPFUNC void RADEXPLINK SmackVolumePan(Smack PTR4 *smk, U32 trackflag, U32 volume, U32 pan);
RADEXPFUNC U8 RADEXPLINK SmackSoundUseMSS(void PTR4 *dd);

#ifdef __cplusplus
}
#endif

#endif
