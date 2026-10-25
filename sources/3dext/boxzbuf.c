#include <system/adeline.h>
#include <svga/logphys.h>
#include <polygon/poly.h>
#include "boxzbuf.h"

/* poly.asm's ScreenPitch: the bytes of a line of Log and Screen */
extern U32	ScreenPitch;

/* boxzbuf.asm's IncZ: the Z of a line of the box less the line's before */
static S32	IncZ;

/*
 * ZBufBoxOverWrite2 is boxzbuf.asm ZBufBoxOverWrite2: the box from
 * xmin, ymin to xmax, ymax copied from Screen to Log where the Z
 * buffer's word is below the box's Z, which goes from z1 on the first
 * line toward z0 on the last, each scaled by Fill_ZBuffer_Factor and
 * taken in its high 16 bits: 1 where every pixel was copied, 0 else.
 * The first line starts at TabOffLine[ymin], the next ones ScreenPitch
 * bytes on, the Z buffer's twice as many. A box whose xmax comes before
 * its xmin has one column, at xmin.
 *
 * FIXED: LBA2.DOS and LBA2.EXE divide by the box's lines and count them
 * down to 0, so that a box of no line faults in the division and one of
 * fewer runs 2^32 lines, and run a column more than the box, 2^31 + 1
 * of them where xmax - xmin + 1 is 2^31. The assembly and the C return
 * 1 for the first two, run the box's columns, and one column for the
 * last, as for a box whose xmax comes before its xmin.
 */
S32
ZBufBoxOverWrite2(S32 z0, S32 z1, S32 xmin, S32 ymin, S32 xmax, S32 ymax)
{
	U8 *log, *scr;
	U16 *zbuf;
	U32 dx, n, k, z, top, rows, off;
	S32 dy, visible;

	dx = (U32)xmax - (U32)xmin + 1;
	dy = (S32)((U32)ymax - (U32)ymin + 1);
	if (dy <= 0)
		return 1;
	z = (U32)z1*Fill_ZBuffer_Factor;
	IncZ = (S32)((U32)z0*Fill_ZBuffer_Factor - z) / dy;
	n = (S32)dx >= 1 ? dx : 1;
	off = TabOffLine[ymin] + (U32)xmin;
	log = (U8*)Log + off;
	scr = (U8*)Screen + off;
	zbuf = PtrZBuffer + off;
	visible = 1;
	rows = dy;
	do {
		top = z >> 16;
		for (k = 0; k < n; k++) {
			if (((rows & 0xffff0000) | zbuf[k]) >= top)
				visible = 0;
			else
				log[k] = scr[k];
		}
		log += ScreenPitch;
		scr += ScreenPitch;
		zbuf += ScreenPitch;
		z += IncZ;
	} while (--rows != 0);
	return visible;
}
