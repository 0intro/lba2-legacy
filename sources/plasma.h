/*
 * plasma.asm's Struc_Plasma, laid out as animtex.c's T_PLASMA: the
 * plasma Do_Plasma draws (plasma.c).
 */
typedef struct Plasma Plasma;

struct Plasma
{
	S16	*TabVirgule;	/* the heights, 8.8, the control points among them */
	S16	*TabSpeed;
	S32	*TabAcc;
	U8	*TabColors;	/* the color of each height's integer part */
	U8	*TexOffset;	/* the plasma's first pixel in its texture */
	U8	Interleave;	/* the log2 of the points from a control point to the next */
	U8	NbActivePoints;	/* the control points a line, and the lines */
	U8	NbColors;
	U8	Speed;
};
