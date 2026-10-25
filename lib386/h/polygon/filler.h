/*
 * filler.inc's, and the data and routines the modules of the polygon
 * library share, for the translations of lib386/pol_work and their
 * tests. Read after polygon/poly.h.
 */

enum
{
	NB_MAX_EDGES = 16,	/* the points of a polygon after clipping */
	SIZE_VIDEOLINE = 640,	/* the pitch the fillers' code holds until SetScreenPitch */
	PERSP_SHIFT = 4,	/* log2 of PERSP_VALUE */
	PERSP_VALUE = 1<<PERSP_SHIFT,	/* the pixels between two corrections of the perspective */
	FOG_DECAL = 16+4,	/* the fog's shift: 16 bits of fraction and 4 of integer */
};

/* Fill_ReadFlag: the edges to read next */
enum
{
	READ_NEXT_L = 1,
	READ_NEXT_R = 2,
};

/* Fill_ClipFlag: what clipping interpolates at the new points */
enum
{
	CLIP_FLAT = 1,	/* the screen's coordinates */
	CLIP_LIGHT = 2,
	CLIP_TEXTURE = 4,
	CLIP_TEXTUREZ = 8,	/* the texture and W, the texture in perspective */
	CLIP_ZBUFFER = 16,
	CLIP_ZFOG = 32,
	CLIP_DITHER = 64,
};

/*
 * A filler draws nblines+1 lines of a triangle, from Fill_CurY and
 * Fill_CurOffLine down, between xmin and xmax, 16.16, which
 * Fill_LeftSlope and Fill_RightSlope move before each line: before the
 * first too, unless it is the triangle's first, which Fill_Patch says.
 * Its assembly takes them in ECX, EBX and EDX and goes on to
 * Triangle_ReadNextEdge.
 */
typedef void	FUNC_FILLER(U32 nblines, U32 xmin, U32 xmax);

/* Fill_PolyClip and Fill_Restart: a polygon's points and their number */
typedef S32	FUNC_FILL_CLIP(S32 Nb_Points, Struc_Point *Ptr_Points);

/* poly_jmp.asm's entries of the polygon types: color as Fill_PolyFast passes it */
typedef S32	FUNC_FILL_TYPE(U32 color, S32 Nb_Points, Struc_Point *Ptr_Points);

/*
 * The slopes across a triangle (XSlope) of the points a, b, c, the
 * highest first, with Denom, YB_YA and YC_YA, or the 387's stack from
 * Draw_Triangle. The slopes down an edge (LeftSlope) from the point old
 * to p, dy lines down, Fill_LeftSlope set, or for the 387 the two longs
 * the assembly has on its stack: dx and dy, the 387 holding 1/dy.
 */
typedef void	FUNC_XSLOPE(Struc_Point *a, Struc_Point *b, Struc_Point *c);
typedef void	FUNC_LEFTSLOPE(Struc_Point *p, Struc_Point *old, U32 dy, S32 *stk);

/* the clippers of Fill_ClipXMin and its kin: the point a off the side, b on it, the new point at d */
typedef void	FUNC_CLIPPER(Struc_Point *a, Struc_Point *b, Struc_Point *d);

/* poly.asm's data, in its order */
extern U32	ScreenPitch;
extern U32	*PTR_TabOffLine;
extern PTR_U8	PtrTruePal;
extern U32	Fill_Fog_Factor;
extern U32	Fill_ScaledFogNear;
extern float	F_65536, F_256, F_1, FInv_65536, FInv_256, FInv_2;
extern FUNC_FILL_CLIP	*Fill_Restart;
extern FUNC_FILLER	*Fill_Filler;
extern U32	Fill_Patch;
extern uintptr_t	Fill_Color;	/* the color, or for the CLUT's types the CLUT's line of it */
extern U32	Fill_Trame_Parity;
extern U32	Fill_Type;
extern Struc_Point	*Fill_FirstPoint, *Fill_LastPoint, *Fill_LeftPoint, *Fill_RightPoint;
extern S32	Fill_LeftSlope, Fill_RightSlope;
extern S32	Fill_Gouraud_LeftSlope, Fill_Gouraud_XSlope, Fill_CurGouraudMin;
extern S32	Fill_MapU_LeftSlope, Fill_MapU_XSlope, Fill_CurMapUMin;
extern S32	Fill_MapV_LeftSlope, Fill_MapV_XSlope, Fill_CurMapVMin;
extern S32	Fill_W_LeftSlope, Fill_W_XSlope, Fill_CurWMin;
extern S32	Fill_ZBuf_LeftSlope, Fill_ZBuf_XSlope, Fill_CurZBufMin, Fill_CurZBuf;
extern S32	Fill_CurY;
extern U32	Fill_CurXMin, Fill_CurXMax;
extern U8	*Fill_CurOffLine;
extern S32	Fill_Cur_W, Fill_Next_W;
extern S32	Fill_Cur_MapU, Fill_Next_MapU, Fill_Cur_MapV, Fill_Next_MapV;
extern S32	Fill_Cur_MapUOverW, Fill_Next_MapUOverW, Fill_Cur_MapVOverW, Fill_Next_MapVOverW;
extern U32	Fill_ReadFlag;
extern U32	Fill_ClipFlag;
extern U8	Fill_Flag_Fog, Fill_Flag_ZBuffer, Fill_Flag_NZW, Fill_UseFPU;
extern U8	Fill_Logical_Palette[256];
extern FUNC_CLIPPER	*Clipper_Jmp[4];
extern Struc_Point	List_Clip_XMin[NB_MAX_EDGES], List_Clip_XMax[NB_MAX_EDGES];
extern Struc_Point	List_Clip_YMin[NB_MAX_EDGES], List_Clip_YMax[NB_MAX_EDGES];
extern S32	YB_YA, YC_YA, Denom, Clip_Num;
extern FUNC_XSLOPE	*Jmp_XSlope[26], *Jmp_XSlopeZBuf[26], *Jmp_XSlopeFPU[26], *Jmp_XSlopeZBufFPU[26];
extern FUNC_LEFTSLOPE	*Jmp_LeftSlope[26], *Jmp_LeftSlopeZBuf[26], *Jmp_LeftSlopeFPU[26], *Jmp_LeftSlopeZBufFPU[26];
extern VOID_FUNC	*Table_Switch[8];
extern U16	Status_Int, Status_Float;

/* poly.asm's patched code */
extern FUNC_FILL_POLY	*patch_Fill_PolyFast;
extern FUNC_FILL_TYPE	**patch_Fill_Saut_Normal;
extern FUNC_XSLOPE	**patch_Patch_Jmp_XSlope, **patch_Patch_Jmp_XSlopeFPU;
extern FUNC_LEFTSLOPE	**patch_Patch_Jmp_LeftSlope, **patch_Patch_Jmp_LeftSlopeFPU;

/* poly.asm's routines */
FUNC_FILL_POLY	Fill_PolyMMX;
FUNC_FILL_CLIP	Fill_PolyClip;
S32	Fill_ClipXMin(void);
S32	Fill_ClipXMax(void);
S32	Fill_ClipYMin(void);
S32	Fill_ClipYMax(void);
void	Triangle_ReadNextEdge(void);

/* poly_jmp.asm's tables of the polygon types, for each mode of Switch_Fillers */
extern FUNC_FILL_TYPE	*Fill_N_Table_Jumps[26];
extern FUNC_FILL_TYPE	*Fill_Fog_Table_Jumps[26];
extern FUNC_FILL_TYPE	*Fill_ZBuf_Table_Jumps[26];
extern FUNC_FILL_TYPE	*Fill_FogZBuf_Table_Jumps[26];
extern FUNC_FILL_TYPE	*Fill_NZW_Table_Jumps[26];
extern FUNC_FILL_TYPE	*Fill_FogNZW_Table_Jumps[26];

/* polyflat.asm's fillers, and its lines' steps SetScreenPitch patches */
FUNC_FILLER	Filler_Flat, Filler_Transparent, Filler_Trame;
FUNC_FILLER	Filler_FlatZBuf, Filler_TransparentZBuf, Filler_TrameZBuf;
FUNC_FILLER	Filler_FlatNZW, Filler_TransparentNZW, Filler_TrameNZW;
FUNC_FILLER	Filler_FlagZBuffer;
extern U32	*patch_Fill_VLDisc1, *patch_Fill_VLDisc2, *patch_Fill_VLDisc3, *patch_Fill_VLDisc4;	/* polydisc.c's lines' table */
extern U32	patch_Fill_VLFlat1, patch_Fill_VLFlat2, patch_Fill_VLFlat3, patch_Fill_VLFlat4;
extern U32	patch_Fill_VLFlat5, patch_Fill_VLFlat6, patch_Fill_VLFlat7, patch_Fill_VLFlat8;
extern U32	patch_Fill_VLFlat9, patch_Fill_VLFlat10;

/* polygour.asm's fillers, and its lines' steps */
FUNC_FILLER	Filler_Gouraud, Filler_Dither, Filler_GouraudTable, Filler_DitherTable;
FUNC_FILLER	Filler_GouraudFog, Filler_DitherFog;
FUNC_FILLER	Filler_GouraudZBuf, Filler_DitherZBuf, Filler_GouraudTableZBuf, Filler_DitherTableZBuf;
FUNC_FILLER	Filler_GouraudFogZBuf, Filler_DitherFogZBuf;
FUNC_FILLER	Filler_GouraudNZW, Filler_DitherNZW, Filler_GouraudTableNZW, Filler_DitherTableNZW;
FUNC_FILLER	Filler_GouraudFogNZW, Filler_DitherFogNZW;
extern U32	patch_Fill_VLGouraud1, patch_Fill_VLGouraud2, patch_Fill_VLGouraud3, patch_Fill_VLGouraud4;
extern U32	patch_Fill_VLGouraud5, patch_Fill_VLGouraud6, patch_Fill_VLGouraud7, patch_Fill_VLGouraud8;
extern U32	patch_Fill_VLGouraud9, patch_Fill_VLGouraud10, patch_Fill_VLGouraud11, patch_Fill_VLGouraud12;
extern U32	patch_Fill_VLGouraud13, patch_Fill_VLGouraud14, patch_Fill_VLGouraud15, patch_Fill_VLGouraud16;
extern U32	patch_Fill_VLGouraud17, patch_Fill_VLGouraud18;

/* polytext.asm's fillers, and its lines' steps */
FUNC_FILLER	Filler_Texture, Filler_TextureFlat, Filler_TextureChromaKey, Filler_TextureFlatChromaKey;
FUNC_FILLER	Filler_TextureFog, Filler_TextureChromaKeyFog;
FUNC_FILLER	Filler_TextureZBuf, Filler_TextureChromaKeyZBuf, Filler_TextureFlatZBuf, Filler_TextureFlatChromaKeyZBuf;
FUNC_FILLER	Filler_TextureFogZBuf, Filler_TextureChromaKeyFogZBuf;
FUNC_FILLER	Filler_TextureNZW, Filler_TextureChromaKeyNZW, Filler_TextureFlatNZW, Filler_TextureFlatChromaKeyNZW;
FUNC_FILLER	Filler_TextureFogNZW, Filler_TextureChromaKeyFogNZW;
extern U32	Precalc_Inc;
extern U32	patch_Fill_VLTexture1, patch_Fill_VLTexture2, patch_Fill_VLTexture3, patch_Fill_VLTexture4;
extern U32	patch_Fill_VLTexture5, patch_Fill_VLTexture6, patch_Fill_VLTexture7, patch_Fill_VLTexture8;
extern U32	patch_Fill_VLTexture9, patch_Fill_VLTexture10, patch_Fill_VLTexture11, patch_Fill_VLTexture12;
extern U32	patch_Fill_VLTexture13, patch_Fill_VLTexture14, patch_Fill_VLTexture15, patch_Fill_VLTexture16;
extern U32	patch_Fill_VLTexture17, patch_Fill_VLTexture18;

/*
 * polytexz.asm's perspective, which its fillers and polytzg.asm's and
 * polytzf.asm's call: Fill_Init_Perspective sets Fill_Cur_MapU and
 * Fill_Cur_MapV at a line's first pixel from U/W and V/W (uw, vw) and
 * Fill_Cur_W, Fill_Loop_Perspective the next section's at each section
 * of PERSP_VALUE pixels, n the line's pixels left. Their 387's forms
 * keep 256/W on its stack from a section to the next, and the Ws of the
 * line's sections in a Wstack, where the assembly keeps them on its
 * stack.
 */
typedef struct Wstack Wstack;
struct Wstack
{
	S32	w[4096];	/* a section's W, for lines of up to 65535 pixels */
	U32	i;	/* the next one's index */
};
typedef void	FUNC_PERSP_INIT(U32 uw, U32 vw, U32 n, Wstack *ws);
typedef void	FUNC_PERSP_LOOP(U32 n, Wstack *ws);
extern FUNC_PERSP_INIT	*Fill_Init_Perspective;
extern FUNC_PERSP_LOOP	*Fill_Loop_Perspective;
FUNC_PERSP_INIT	Choose_Init, Init_PerspINT, Init_PerspFPU;
FUNC_PERSP_LOOP	Choose_Loop, Loop_PerspINT, Loop_PerspFPU;

/* polytexz.asm's fillers, and its lines' steps */
FUNC_FILLER	Filler_TextureZ, Filler_TextureZFlat, Filler_TextureZChromaKey, Filler_TextureZFlatChromaKey;
FUNC_FILLER	Filler_TextureZFog, Filler_TextureZChromaKeyFog;
FUNC_FILLER	Filler_TextureZZBuf, Filler_TextureZChromaKeyZBuf, Filler_TextureZFlatZBuf;
FUNC_FILLER	Filler_TextureZFlatChromaKeyZBuf, Filler_TextureZFogZBuf, Filler_TextureZChromaKeyFogZBuf;
FUNC_FILLER	Filler_TextureZNZW, Filler_TextureZChromaKeyNZW, Filler_TextureZFlatNZW;
FUNC_FILLER	Filler_TextureZFlatChromaKeyNZW, Filler_TextureZFogNZW, Filler_TextureZChromaKeyFogNZW;
extern U32	patch_Fill_VLTextureZ1, patch_Fill_VLTextureZ2, patch_Fill_VLTextureZ3, patch_Fill_VLTextureZ4;
extern U32	patch_Fill_VLTextureZ5, patch_Fill_VLTextureZ6, patch_Fill_VLTextureZ7, patch_Fill_VLTextureZ8;
extern U32	patch_Fill_VLTextureZ9, patch_Fill_VLTextureZ10, patch_Fill_VLTextureZ11, patch_Fill_VLTextureZ12;
extern U32	patch_Fill_VLTextureZ13, patch_Fill_VLTextureZ14, patch_Fill_VLTextureZ15, patch_Fill_VLTextureZ16;
extern U32	patch_Fill_VLTextureZ17, patch_Fill_VLTextureZ18;

/* polytzg.asm's fillers, its lines' steps and its light at a section's start */
FUNC_FILLER	Filler_TextureZGouraud, Filler_TextureZGouraudChromaKey, Filler_TextureZGouraudZBuf;
FUNC_FILLER	Filler_TextureZGouraudChromaKeyZBuf, Filler_TextureZGouraudNZW, Filler_TextureZGouraudChromaKeyNZW;
extern U32	patch_Fill_VLTextureZGouraud1, patch_Fill_VLTextureZGouraud2, patch_Fill_VLTextureZGouraud3;
extern U32	patch_Fill_VLTextureZGouraud4, patch_Fill_VLTextureZGouraud5, patch_Fill_VLTextureZGouraud6;
extern U32	Cur_Gouraud;

/*
 * polytzf.asm's fillers, its lines' steps, its Z over Z at a section's
 * start and next, its own perspective's routines and their pointers, of
 * sections of 32 pixels, Z's too, polytzf.asm's Fill_Init_Perspective
 * and Fill_Loop_Perspective, which C names apart from polytexz.asm's.
 */
FUNC_FILLER	Filler_TextureZFogSmooth, Filler_TextureZFogSmoothZBuf, Filler_TextureZFogSmoothNZW;
extern U32	patch_Fill_VLTextureZFog1, patch_Fill_VLTextureZFog2, patch_Fill_VLTextureZFog3;
extern S32	Fill_Cur_ZBufOverW, Fill_Next_ZBufOverW, Fill_Next_ZBuf;
extern FUNC_PERSP_INIT	*Fill_Init_PerspectiveFog;
extern FUNC_PERSP_LOOP	*Fill_Loop_PerspectiveFog;
FUNC_PERSP_INIT	Choose_InitFog, Init_PerspINTFog, Init_PerspFPUFog;
FUNC_PERSP_LOOP	Choose_LoopFog, Loop_PerspINTFog, Loop_PerspFPUFog;

/* polygtex.asm's fillers, and its lines' steps */
FUNC_FILLER	Filler_TextureGouraud, Filler_TextureDither, Filler_TextureGouraudChromaKey, Filler_TextureDitherChromaKey;
FUNC_FILLER	Filler_TextureGouraudZBuf, Filler_TextureGouraudChromaKeyZBuf;
FUNC_FILLER	Filler_TextureGouraudNZW, Filler_TextureGouraudChromaKeyNZW;
extern U32	patch_Fill_VLGouraudTexture1, patch_Fill_VLGouraudTexture2, patch_Fill_VLGouraudTexture3;
extern U32	patch_Fill_VLGouraudTexture4, patch_Fill_VLGouraudTexture5, patch_Fill_VLGouraudTexture6;
extern U32	patch_Fill_VLGouraudTexture7, patch_Fill_VLGouraudTexture8;

/*
 * polyline.asm's Line_A, which takes z0 in EDI and z1 in ESI, and the Z
 * polydisc.asm's Fill_Sphere takes in EDI, which its callers set
 */
void	Line_A(S32 x0, S32 y0, S32 z0, S32 x1, S32 y1, S32 z1, S32 coul);
extern S32	Fill_Sphere_Z;
