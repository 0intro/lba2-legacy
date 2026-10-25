#include <stdint.h>
#include <string.h>
#include <x87.h>
#include <mmx.h>
#include <system/adeline.h>
#include <system/cpu.h>
#include <system/chooser.h>
#include <svga/logphys.h>
#include <svga/clip.h>
#include <polygon/poly.h>
#include <polygon/filler.h>

static FUNC_FILL_POLY	Fill_PolyInit, InitFillPoly_DOS;
static FUNC_XSLOPE	noxslope, Triangle_ReadNextEdgeFPU;
static FUNC_XSLOPE	Calc_GouraudXSlope, Calc_GouraudXSlopeFPU, Calc_DitherXSlope, Calc_DitherXSlopeFPU;
static FUNC_XSLOPE	Calc_TextureXSlope, Calc_TextureXSlopeFPU;
static FUNC_XSLOPE	Calc_TextureGouraudXSlope, Calc_TextureGouraudXSlopeFPU;
static FUNC_XSLOPE	Calc_TextureDitherXSlope, Calc_TextureDitherXSlopeFPU;
static FUNC_XSLOPE	Calc_TextureZXSlope, Calc_TextureZXSlopeFPU;
static FUNC_XSLOPE	Calc_TextureZGouraudXSlope, Calc_TextureZGouraudXSlopeFPU;
static FUNC_XSLOPE	Calc_TextureZXSlopeZBuf, Calc_TextureZXSlopeZBufFPU;
static FUNC_XSLOPE	Calc_XSlopeZBuffer, Calc_XSlopeZBufferFPU;
static FUNC_XSLOPE	Calc_XSlopeZBufferFlag, Calc_XSlopeZBufferFlagFPU;
static FUNC_LEFTSLOPE	noleftslope, Read_Next_RightFPU;
static FUNC_LEFTSLOPE	Calc_GouraudLeftSlope, Calc_GouraudLeftSlopeFPU;
static FUNC_LEFTSLOPE	Calc_GouraudTableLeftSlope, Calc_GouraudTableLeftSlopeFPU;
static FUNC_LEFTSLOPE	Calc_TextureLeftSlope, Calc_TextureLeftSlopeFPU;
static FUNC_LEFTSLOPE	Calc_TextureGouraudLeftSlope, Calc_TextureGouraudLeftSlopeFPU;
static FUNC_LEFTSLOPE	Calc_TextureZLeftSlope, Calc_TextureZLeftSlopeFPU;
static FUNC_LEFTSLOPE	Calc_TextureZGouraudLeftSlope, Calc_TextureZGouraudLeftSlopeFPU;
static FUNC_LEFTSLOPE	Calc_TextureZLeftSlopeZBuf, Calc_TextureZLeftSlopeZBufFPU;
static FUNC_LEFTSLOPE	Calc_LeftSlopeZBuffer, Calc_LeftSlopeZBufferFPU;
static FUNC_LEFTSLOPE	Calc_LeftSlopeZBufferFlag, Calc_LeftSlopeZBufferFlagFPU;
static FUNC_CLIPPER	Generic_ClipXMin, Generic_ClipXMax, Generic_ClipYMin, Generic_ClipYMax;
static void	Switch_Normal(void), Switch_Fog(void), Switch_ZBuffer(void);
static void	Switch_FogZBuffer(void), Switch_NZW(void), Switch_FogNZW(void);

/* poly.asm's data, in its order */
FUNC_FILL_POLY	*Fill_Poly = Fill_PolyInit;	/* the filler of the CPU, which its first call sets */
PTR_U16	PtrZBuffer;
U32	ScreenPitch;	/* the screen's width in bytes */
U32	*PTR_TabOffLine;	/* the screen's lines' offsets */
PTR_U8	PtrCLUTGouraud;
PTR_U8	PtrCLUTFog;
PTR_U8	PtrTruePal;	/* the palette's line of PtrCLUTFog */
S32	RepMask;	/* the texture's repeat */
PTR_U8	PtrMap;	/* the texture */
S32	Fill_Z_Fog_Near;
S32	Fill_Z_Fog_Far;
U32	Fill_ZBuffer_Factor;	/* Pt_ZO is Z times it, shifted down 16 bits */
U32	Fill_Fog_Factor;
U32	Fill_ScaledFogNear;
U32	IsPolygonHidden;	/* cleared by type 25's polygons where they show */

float	F_65536 = 65536.0f;
float	F_256 = 256.0f;
float	F_1 = 1.0f;
float	FInv_65536 = 0x1.00000cp-16f;	/* MASM's float of 0.0000152588 */
float	FInv_256 = 0x1p-8f;
float	FInv_2 = 0.5f;

FUNC_FILL_CLIP	*Fill_Restart;	/* where clipping goes on with the clipped points */
FUNC_FILLER	*Fill_Filler;	/* the polygon's filler */
U32	Fill_Patch;	/* 1 before a triangle's first filler, which sets its patches */
uintptr_t	Fill_Color;	/* the color, or for the CLUT's types the CLUT's line of it */
U32	Fill_Trame_Parity;
U32	Fill_Type;	/* the polygon's type */

Struc_Point	*Fill_FirstPoint;	/* the list of points, the triangle's at its drawing */
Struc_Point	*Fill_LastPoint;
Struc_Point	*Fill_LeftPoint;	/* the current points of the left and right edges */
Struc_Point	*Fill_RightPoint;

S32	Fill_LeftSlope;	/* each edge's X, 16.16, a line down */
S32	Fill_RightSlope;

S32	Fill_Gouraud_LeftSlope;	/* the left edge's and a line's slopes of the light */
S32	Fill_Gouraud_XSlope;
S32	Fill_CurGouraudMin;	/* the light on the left edge */

S32	Fill_MapU_LeftSlope;
S32	Fill_MapU_XSlope;
S32	Fill_CurMapUMin;

S32	Fill_MapV_LeftSlope;
S32	Fill_MapV_XSlope;
S32	Fill_CurMapVMin;

S32	Fill_W_LeftSlope;
S32	Fill_W_XSlope;
S32	Fill_CurWMin;

S32	Fill_ZBuf_LeftSlope;
S32	Fill_ZBuf_XSlope;
S32	Fill_CurZBufMin;
S32	Fill_CurZBuf;	/* Z in the line */

S32	Fill_CurY;
U32	Fill_CurXMin;	/* the line's ends, 16.16 */
U32	Fill_CurXMax;
U8	*Fill_CurOffLine;	/* the line on the screen */

S32	Fill_Cur_W;	/* the perspective's values for the texture in Z */
S32	Fill_Next_W;
S32	Fill_Cur_MapU;
S32	Fill_Next_MapU;
S32	Fill_Cur_MapV;
S32	Fill_Next_MapV;
S32	Fill_Cur_MapUOverW;
S32	Fill_Next_MapUOverW;
S32	Fill_Cur_MapVOverW;
S32	Fill_Next_MapVOverW;

U32	Fill_ReadFlag;	/* READ_NEXT_L and READ_NEXT_R */
U32	Fill_ClipFlag;	/* CLIP_FLAT and its kin */
U8	Fill_Flag_Fog;
U8	Fill_Flag_ZBuffer;
U8	Fill_Flag_NZW;	/* the Z buffer read and left as it is */
U8	Fill_UseFPU;	/* whether the slopes come from the 387 */

U8	Fill_Logical_Palette[256];	/* PtrTruePal's colors, for the fog */

FUNC_CLIPPER	*Clipper_Jmp[4] = {
	Generic_ClipXMin, Generic_ClipXMax, Generic_ClipYMin, Generic_ClipYMax,
};

Struc_Point	List_Clip_XMin[NB_MAX_EDGES];	/* the points after each side's clipping */
Struc_Point	List_Clip_XMax[NB_MAX_EDGES];
Struc_Point	List_Clip_YMin[NB_MAX_EDGES];
Struc_Point	List_Clip_YMax[NB_MAX_EDGES];

S32	YB_YA;	/* a triangle's Y from its highest point to the two others */
S32	YC_YA;
S32	Denom;	/* twice its area, or that as a float from the 387 */
S32	Clip_Num;	/* the distance to the clipped side */

FUNC_XSLOPE	*Jmp_XSlope[26] = {
	noxslope, noxslope, noxslope, noxslope,
	Calc_GouraudXSlope, Calc_DitherXSlope, Calc_GouraudXSlope, Calc_DitherXSlope,
	Calc_TextureXSlope, Calc_TextureXSlope, Calc_TextureGouraudXSlope, Calc_TextureDitherXSlope,
	Calc_TextureXSlope, Calc_TextureXSlope, Calc_TextureGouraudXSlope, Calc_TextureDitherXSlope,
	Calc_TextureZXSlope, Calc_TextureZXSlope, Calc_TextureZGouraudXSlope, Calc_TextureZGouraudXSlope,
	Calc_TextureZXSlope, Calc_TextureZXSlope, Calc_TextureZGouraudXSlope, Calc_TextureZGouraudXSlope,
	Calc_TextureZXSlopeZBuf, Calc_XSlopeZBufferFlag,
};

FUNC_LEFTSLOPE	*Jmp_LeftSlope[26] = {
	noleftslope, noleftslope, noleftslope, noleftslope,
	Calc_GouraudLeftSlope, Calc_GouraudLeftSlope, Calc_GouraudTableLeftSlope, Calc_GouraudTableLeftSlope,
	Calc_TextureLeftSlope, Calc_TextureLeftSlope, Calc_TextureGouraudLeftSlope, Calc_TextureGouraudLeftSlope,
	Calc_TextureLeftSlope, Calc_TextureLeftSlope, Calc_TextureGouraudLeftSlope, Calc_TextureGouraudLeftSlope,
	Calc_TextureZLeftSlope, Calc_TextureZLeftSlope, Calc_TextureZGouraudLeftSlope, Calc_TextureZGouraudLeftSlope,
	Calc_TextureZLeftSlope, Calc_TextureZLeftSlope, Calc_TextureZGouraudLeftSlope, Calc_TextureZGouraudLeftSlope,
	Calc_TextureZLeftSlopeZBuf, Calc_LeftSlopeZBufferFlag,
};

FUNC_XSLOPE	*Jmp_XSlopeZBuf[26] = {
	Calc_XSlopeZBuffer, Calc_XSlopeZBuffer, Calc_XSlopeZBuffer, Calc_XSlopeZBuffer,
	Calc_XSlopeZBuffer, Calc_XSlopeZBuffer, Calc_XSlopeZBuffer, Calc_XSlopeZBuffer,
	Calc_XSlopeZBuffer, Calc_XSlopeZBuffer, Calc_XSlopeZBuffer, Calc_XSlopeZBuffer,
	Calc_XSlopeZBuffer, Calc_XSlopeZBuffer, Calc_XSlopeZBuffer, Calc_XSlopeZBuffer,
	Calc_XSlopeZBuffer, Calc_XSlopeZBuffer, Calc_XSlopeZBuffer, Calc_XSlopeZBuffer,
	Calc_XSlopeZBuffer, Calc_XSlopeZBuffer, Calc_XSlopeZBuffer, Calc_XSlopeZBuffer,
	Calc_TextureZXSlopeZBuf, Calc_XSlopeZBufferFlag,
};

FUNC_LEFTSLOPE	*Jmp_LeftSlopeZBuf[26] = {
	Calc_LeftSlopeZBuffer, Calc_LeftSlopeZBuffer, Calc_LeftSlopeZBuffer, Calc_LeftSlopeZBuffer,
	Calc_LeftSlopeZBuffer, Calc_LeftSlopeZBuffer, Calc_LeftSlopeZBuffer, Calc_LeftSlopeZBuffer,
	Calc_LeftSlopeZBuffer, Calc_LeftSlopeZBuffer, Calc_LeftSlopeZBuffer, Calc_LeftSlopeZBuffer,
	Calc_LeftSlopeZBuffer, Calc_LeftSlopeZBuffer, Calc_LeftSlopeZBuffer, Calc_LeftSlopeZBuffer,
	Calc_LeftSlopeZBuffer, Calc_LeftSlopeZBuffer, Calc_LeftSlopeZBuffer, Calc_LeftSlopeZBuffer,
	Calc_LeftSlopeZBuffer, Calc_LeftSlopeZBuffer, Calc_LeftSlopeZBuffer, Calc_LeftSlopeZBuffer,
	Calc_TextureZLeftSlopeZBuf, Calc_LeftSlopeZBufferFlag,
};

FUNC_XSLOPE	*Jmp_XSlopeFPU[26] = {
	Triangle_ReadNextEdgeFPU, Triangle_ReadNextEdgeFPU, Triangle_ReadNextEdgeFPU, Triangle_ReadNextEdgeFPU,
	Calc_GouraudXSlopeFPU, Calc_DitherXSlopeFPU, Calc_GouraudXSlopeFPU, Calc_DitherXSlopeFPU,
	Calc_TextureXSlopeFPU, Calc_TextureXSlopeFPU, Calc_TextureGouraudXSlopeFPU, Calc_TextureDitherXSlopeFPU,
	Calc_TextureXSlopeFPU, Calc_TextureXSlopeFPU, Calc_TextureGouraudXSlopeFPU, Calc_TextureDitherXSlopeFPU,
	Calc_TextureZXSlopeFPU, Calc_TextureZXSlopeFPU, Calc_TextureZGouraudXSlopeFPU, Calc_TextureZGouraudXSlopeFPU,
	Calc_TextureZXSlopeFPU, Calc_TextureZXSlopeFPU, Calc_TextureZGouraudXSlopeFPU, Calc_TextureZGouraudXSlopeFPU,
	Calc_TextureZXSlopeZBufFPU, Calc_XSlopeZBufferFlagFPU,
};

FUNC_LEFTSLOPE	*Jmp_LeftSlopeFPU[26] = {
	Read_Next_RightFPU, Read_Next_RightFPU, Read_Next_RightFPU, Read_Next_RightFPU,
	Calc_GouraudLeftSlopeFPU, Calc_GouraudLeftSlopeFPU, Calc_GouraudTableLeftSlopeFPU, Calc_GouraudTableLeftSlopeFPU,
	Calc_TextureLeftSlopeFPU, Calc_TextureLeftSlopeFPU, Calc_TextureGouraudLeftSlopeFPU, Calc_TextureGouraudLeftSlopeFPU,
	Calc_TextureLeftSlopeFPU, Calc_TextureLeftSlopeFPU, Calc_TextureGouraudLeftSlopeFPU, Calc_TextureGouraudLeftSlopeFPU,
	Calc_TextureZLeftSlopeFPU, Calc_TextureZLeftSlopeFPU, Calc_TextureZGouraudLeftSlopeFPU, Calc_TextureZGouraudLeftSlopeFPU,
	Calc_TextureZLeftSlopeFPU, Calc_TextureZLeftSlopeFPU, Calc_TextureZGouraudLeftSlopeFPU, Calc_TextureZGouraudLeftSlopeFPU,
	Calc_TextureZLeftSlopeZBufFPU, Calc_LeftSlopeZBufferFlagFPU,
};

FUNC_XSLOPE	*Jmp_XSlopeZBufFPU[26] = {
	Calc_XSlopeZBufferFPU, Calc_XSlopeZBufferFPU, Calc_XSlopeZBufferFPU, Calc_XSlopeZBufferFPU,
	Calc_XSlopeZBufferFPU, Calc_XSlopeZBufferFPU, Calc_XSlopeZBufferFPU, Calc_XSlopeZBufferFPU,
	Calc_XSlopeZBufferFPU, Calc_XSlopeZBufferFPU, Calc_XSlopeZBufferFPU, Calc_XSlopeZBufferFPU,
	Calc_XSlopeZBufferFPU, Calc_XSlopeZBufferFPU, Calc_XSlopeZBufferFPU, Calc_XSlopeZBufferFPU,
	Calc_XSlopeZBufferFPU, Calc_XSlopeZBufferFPU, Calc_XSlopeZBufferFPU, Calc_XSlopeZBufferFPU,
	Calc_XSlopeZBufferFPU, Calc_XSlopeZBufferFPU, Calc_XSlopeZBufferFPU, Calc_XSlopeZBufferFPU,
	Calc_TextureZXSlopeZBufFPU, Calc_XSlopeZBufferFlagFPU,
};

FUNC_LEFTSLOPE	*Jmp_LeftSlopeZBufFPU[26] = {
	Calc_LeftSlopeZBufferFPU, Calc_LeftSlopeZBufferFPU, Calc_LeftSlopeZBufferFPU, Calc_LeftSlopeZBufferFPU,
	Calc_LeftSlopeZBufferFPU, Calc_LeftSlopeZBufferFPU, Calc_LeftSlopeZBufferFPU, Calc_LeftSlopeZBufferFPU,
	Calc_LeftSlopeZBufferFPU, Calc_LeftSlopeZBufferFPU, Calc_LeftSlopeZBufferFPU, Calc_LeftSlopeZBufferFPU,
	Calc_LeftSlopeZBufferFPU, Calc_LeftSlopeZBufferFPU, Calc_LeftSlopeZBufferFPU, Calc_LeftSlopeZBufferFPU,
	Calc_LeftSlopeZBufferFPU, Calc_LeftSlopeZBufferFPU, Calc_LeftSlopeZBufferFPU, Calc_LeftSlopeZBufferFPU,
	Calc_LeftSlopeZBufferFPU, Calc_LeftSlopeZBufferFPU, Calc_LeftSlopeZBufferFPU, Calc_LeftSlopeZBufferFPU,
	Calc_TextureZLeftSlopeZBufFPU, Calc_LeftSlopeZBufferFlagFPU,
};

VOID_FUNC	*Table_Switch[8] = {
	Switch_Normal, Switch_Normal, Switch_Fog, Switch_Normal,
	Switch_ZBuffer, Switch_FogZBuffer, Switch_NZW, Switch_FogNZW,
};

U16	Status_Int = 0x0f7f;	/* the 387 rounding toward 0 */
U16	Status_Float = 0x037f;	/* to the nearest */

/*
 * The code the assembly patches: the jump to InitFillPoly_DOS over
 * Fill_PolyFast's first bytes until it puts them back, the table of the
 * polygons' types, those of the slopes.
 */
FUNC_FILL_POLY	*patch_Fill_PolyFast = InitFillPoly_DOS;
FUNC_FILL_TYPE	**patch_Fill_Saut_Normal = Fill_N_Table_Jumps;
FUNC_XSLOPE	**patch_Patch_Jmp_XSlopeFPU = Jmp_XSlopeFPU;
FUNC_XSLOPE	**patch_Patch_Jmp_XSlope = Jmp_XSlope;
FUNC_LEFTSLOPE	**patch_Patch_Jmp_LeftSlopeFPU = Jmp_LeftSlopeFPU;
FUNC_LEFTSLOPE	**patch_Patch_Jmp_LeftSlope = Jmp_LeftSlope;

/* a point's first long, as the assembly reads it: X in its low word, Y in its high */
static U32
ptxy(const Struc_Point *p)
{
	return (U32)(U16)p->Pt_XE | (U32)(U16)p->Pt_YE<<16;
}

/* Fill_PolyInit is poly.asm Fill_PolyInit: Fill_Poly set to the filler for the CPU, then called */
static S32
Fill_PolyInit(S32 Type_Poly, S32 Color_Poly, S32 Nb_Points, Struc_Point *Ptr_Points)
{
	Chooser_RtnI = (VOID_FUNC*)Fill_PolyFast;
	Chooser_RtnM = (VOID_FUNC*)Fill_PolyMMX;
	Fill_Poly = (FUNC_FILL_POLY*)Chooser();
	return Fill_Poly(Type_Poly, Color_Poly, Nb_Points, Ptr_Points);
}

/* Fill_PolyMMX is poly.asm Fill_PolyMMX: Fill_PolyFast after the MMX registers emptied */
S32
Fill_PolyMMX(S32 Type_Poly, S32 Color_Poly, S32 Nb_Points, Struc_Point *Ptr_Points)
{
	emms();
	return Fill_PolyFast(Type_Poly, Color_Poly, Nb_Points, Ptr_Points);
}

/*
 * Fill_PolyFast is poly.asm Fill_PolyFast: the polygon of the type, the
 * color and the points, through the table of the types Switch_Fillers
 * set. It returns Fill_LeftSlope, which it sets to 0 first, the last
 * left edge's slope.
 */
S32
Fill_PolyFast(S32 Type_Poly, S32 Color_Poly, S32 Nb_Points, Struc_Point *Ptr_Points)
{
	if (patch_Fill_PolyFast != NULL)
		return patch_Fill_PolyFast(Type_Poly, Color_Poly, Nb_Points, Ptr_Points);
	Fill_LeftSlope = 0;
	Fill_Type = (U32)Type_Poly;
	return patch_Fill_Saut_Normal[Type_Poly]((U32)Color_Poly & 0xff, Nb_Points, Ptr_Points);
}

/*
 * InitFillPoly_DOS is poly.asm InitFillPoly_DOS: at Fill_PolyFast's
 * first call, SetScreenPitch on the screen's lines, Fill_PolyFast's code
 * put back and called.
 */
static S32
InitFillPoly_DOS(S32 Type_Poly, S32 Color_Poly, S32 Nb_Points, Struc_Point *Ptr_Points)
{
	SetScreenPitch(TabOffLine);
	patch_Fill_PolyFast = NULL;
	return Fill_PolyFast(Type_Poly, Color_Poly, Nb_Points, Ptr_Points);
}

/*
 * SetScreenPitch is poly.asm SetScreenPitch: the lines of the screen
 * New_TabOffLine's, in the discs' fillers too, their pitch in the
 * fillers' steps, and whether the slopes come from the 387: on Intel's
 * processors with one.
 */
void
SetScreenPitch(U32 *New_TabOffLine)
{
	U32 pitch, sig;

	pitch = New_TabOffLine[1];
	ScreenPitch = pitch;
	PTR_TabOffLine = New_TabOffLine;

	patch_Fill_VLDisc1 = New_TabOffLine;
	patch_Fill_VLDisc2 = New_TabOffLine;
	patch_Fill_VLDisc3 = New_TabOffLine;
	patch_Fill_VLDisc4 = New_TabOffLine;

	patch_Fill_VLFlat1 = pitch;
	patch_Fill_VLFlat2 = pitch;
	patch_Fill_VLFlat3 = pitch;
	patch_Fill_VLFlat4 = pitch;
	patch_Fill_VLFlat5 = pitch;
	patch_Fill_VLFlat6 = pitch;
	patch_Fill_VLFlat7 = pitch;
	patch_Fill_VLFlat8 = pitch;
	patch_Fill_VLFlat9 = pitch;
	patch_Fill_VLFlat10 = pitch;

	patch_Fill_VLGouraud1 = pitch;
	patch_Fill_VLGouraud2 = pitch;
	patch_Fill_VLGouraud3 = pitch;
	patch_Fill_VLGouraud4 = pitch;
	patch_Fill_VLGouraud5 = pitch;
	patch_Fill_VLGouraud6 = pitch;
	patch_Fill_VLGouraud7 = pitch;
	patch_Fill_VLGouraud8 = pitch;
	patch_Fill_VLGouraud9 = pitch;
	patch_Fill_VLGouraud10 = pitch;
	patch_Fill_VLGouraud11 = pitch;
	patch_Fill_VLGouraud12 = pitch;
	patch_Fill_VLGouraud13 = pitch;
	patch_Fill_VLGouraud14 = pitch;
	patch_Fill_VLGouraud15 = pitch;
	patch_Fill_VLGouraud16 = pitch;
	patch_Fill_VLGouraud17 = pitch;
	patch_Fill_VLGouraud18 = pitch;

	patch_Fill_VLTexture1 = pitch;
	patch_Fill_VLTexture2 = pitch;
	patch_Fill_VLTexture3 = pitch;
	patch_Fill_VLTexture4 = pitch;
	patch_Fill_VLTexture5 = pitch;
	patch_Fill_VLTexture6 = pitch;
	patch_Fill_VLTexture7 = pitch;
	patch_Fill_VLTexture8 = pitch;
	patch_Fill_VLTexture9 = pitch;
	patch_Fill_VLTexture10 = pitch;
	patch_Fill_VLTexture11 = pitch;
	patch_Fill_VLTexture12 = pitch;
	patch_Fill_VLTexture13 = pitch;
	patch_Fill_VLTexture14 = pitch;
	patch_Fill_VLTexture15 = pitch;
	patch_Fill_VLTexture16 = pitch;
	patch_Fill_VLTexture17 = pitch;
	patch_Fill_VLTexture18 = pitch;

	patch_Fill_VLGouraudTexture1 = pitch;
	patch_Fill_VLGouraudTexture2 = pitch;
	patch_Fill_VLGouraudTexture3 = pitch;
	patch_Fill_VLGouraudTexture4 = pitch;
	patch_Fill_VLGouraudTexture5 = pitch;
	patch_Fill_VLGouraudTexture6 = pitch;
	patch_Fill_VLGouraudTexture7 = pitch;
	patch_Fill_VLGouraudTexture8 = pitch;

	patch_Fill_VLTextureZ1 = pitch;
	patch_Fill_VLTextureZ2 = pitch;
	patch_Fill_VLTextureZ3 = pitch;
	patch_Fill_VLTextureZ4 = pitch;
	patch_Fill_VLTextureZ5 = pitch;
	patch_Fill_VLTextureZ6 = pitch;
	patch_Fill_VLTextureZ7 = pitch;
	patch_Fill_VLTextureZ8 = pitch;
	patch_Fill_VLTextureZ9 = pitch;
	patch_Fill_VLTextureZ10 = pitch;
	patch_Fill_VLTextureZ11 = pitch;
	patch_Fill_VLTextureZ12 = pitch;
	patch_Fill_VLTextureZ13 = pitch;
	patch_Fill_VLTextureZ14 = pitch;
	patch_Fill_VLTextureZ15 = pitch;
	patch_Fill_VLTextureZ16 = pitch;
	patch_Fill_VLTextureZ17 = pitch;
	patch_Fill_VLTextureZ18 = pitch;

	patch_Fill_VLTextureZGouraud1 = pitch;
	patch_Fill_VLTextureZGouraud2 = pitch;
	patch_Fill_VLTextureZGouraud3 = pitch;
	patch_Fill_VLTextureZGouraud4 = pitch;
	patch_Fill_VLTextureZGouraud5 = pitch;
	patch_Fill_VLTextureZGouraud6 = pitch;

	patch_Fill_VLTextureZFog1 = pitch;
	patch_Fill_VLTextureZFog2 = pitch;
	patch_Fill_VLTextureZFog3 = pitch;

	memcpy(&sig, &ProcessorSignature, sizeof sig);
	sig = sig>>8 & 0xf4f;
	Fill_UseFPU = (sig & 0xff) >= 0x45 && sig>>8 == 1;
}

/*
 * SetFog is poly.asm SetFog: the fog from z_near to z_far, 1 for 0, and
 * the factors of the Z buffer's and the fog's values.
 */
void
SetFog(S32 z_near, S32 z_far)
{
	U32 zfar, factor, scaled, d;

	zfar = (U32)z_far;
	if (zfar == 0)
		zfar = 1;
	Fill_Z_Fog_Near = z_near;
	Fill_Z_Fog_Far = (S32)zfar;
	/*
	 * FIXED: LBA2.DOS and LBA2.EXE divide 2^32 by the far plane, which
	 * faults for 1, and for 0 made 1. The assembly and the C give that
	 * quotient's low 32 bits, 0.
	 */
	factor = (U32)(((uint64_t)1<<32) / zfar);
	Fill_ZBuffer_Factor = factor;
	scaled = factor * (U32)Fill_Z_Fog_Near >> 16;
	Fill_ScaledFogNear = scaled;
	d = 65535 - scaled;
	if (d == 0)
		d = 1;
	Fill_Fog_Factor = (256u*65536) / d;
}

/*
 * SetCLUT is poly.asm SetCLUT: the palette the line defaultline of
 * PtrCLUTFog, copied to Fill_Logical_Palette, and PtrCLUTGouraud the
 * first line of its 16, unless the palette is that line already.
 */
void
SetCLUT(U32 defaultline)
{
	U32 off;
	U8 *pal;

	off = defaultline << 8;
	pal = PtrCLUTFog + off;
	if (pal == PtrTruePal)
		return;
	PtrTruePal = pal;
	PtrCLUTGouraud = PtrCLUTFog + (off & 0xf000);
	memcpy(Fill_Logical_Palette, pal, sizeof Fill_Logical_Palette);
}

/* Switch_Fillers' @@End: the tables of the slopes, the 387's where it computes them */
static void
switchend(FUNC_XSLOPE **x, FUNC_LEFTSLOPE **left, FUNC_XSLOPE **xfpu, FUNC_LEFTSLOPE **leftfpu)
{
	if (Fill_UseFPU == TRUE) {
		patch_Patch_Jmp_XSlopeFPU = xfpu;
		patch_Patch_Jmp_LeftSlopeFPU = leftfpu;
	} else {
		patch_Patch_Jmp_XSlope = x;
		patch_Patch_Jmp_LeftSlope = left;
	}
}

/* Switch_Fillers is poly.asm Switch_Fillers: the fillers of the mode Bank, a FILL_POLY_ */
void
Switch_Fillers(U32 Bank)
{
	Table_Switch[Bank]();
}

/* Switch_Normal is poly.asm Switch_Normal: the plain polygons' fillers and slopes */
static void
Switch_Normal(void)
{
	patch_Fill_Saut_Normal = Fill_N_Table_Jumps;
	Fill_Flag_Fog = FALSE;
	Fill_Flag_ZBuffer = FALSE;
	Fill_Flag_NZW = FALSE;
	switchend(Jmp_XSlope, Jmp_LeftSlope, Jmp_XSlopeFPU, Jmp_LeftSlopeFPU);
}

/* Switch_Fog is poly.asm Switch_Fog: the fogged polygons' */
static void
Switch_Fog(void)
{
	patch_Fill_Saut_Normal = Fill_Fog_Table_Jumps;
	Fill_Flag_ZBuffer = FALSE;
	Fill_Flag_NZW = FALSE;
	Fill_Flag_Fog = TRUE;
	switchend(Jmp_XSlope, Jmp_LeftSlope, Jmp_XSlopeFPU, Jmp_LeftSlopeFPU);
}

/* Switch_ZBuffer is poly.asm Switch_ZBuffer: the polygons' in the Z buffer */
static void
Switch_ZBuffer(void)
{
	patch_Fill_Saut_Normal = Fill_ZBuf_Table_Jumps;
	Fill_Flag_Fog = FALSE;
	Fill_Flag_NZW = FALSE;
	Fill_Flag_ZBuffer = TRUE;
	switchend(Jmp_XSlopeZBuf, Jmp_LeftSlopeZBuf, Jmp_XSlopeZBufFPU, Jmp_LeftSlopeZBufFPU);
}

/* Switch_FogZBuffer is poly.asm Switch_FogZBuffer: the fogged polygons' in the Z buffer */
static void
Switch_FogZBuffer(void)
{
	patch_Fill_Saut_Normal = Fill_FogZBuf_Table_Jumps;
	Fill_Flag_Fog = TRUE;
	Fill_Flag_NZW = FALSE;
	Fill_Flag_ZBuffer = TRUE;
	switchend(Jmp_XSlopeZBuf, Jmp_LeftSlopeZBuf, Jmp_XSlopeZBufFPU, Jmp_LeftSlopeZBufFPU);
}

/* Switch_NZW is poly.asm Switch_NZW: the polygons' in the Z buffer, which they leave as it is */
static void
Switch_NZW(void)
{
	patch_Fill_Saut_Normal = Fill_NZW_Table_Jumps;
	Fill_Flag_Fog = FALSE;
	Fill_Flag_NZW = TRUE;
	Fill_Flag_ZBuffer = TRUE;
	switchend(Jmp_XSlopeZBuf, Jmp_LeftSlopeZBuf, Jmp_XSlopeZBufFPU, Jmp_LeftSlopeZBufFPU);
}

/* Switch_FogNZW is poly.asm Switch_FogNZW: the fogged polygons' in the Z buffer, which they leave as it is */
static void
Switch_FogNZW(void)
{
	patch_Fill_Saut_Normal = Fill_FogNZW_Table_Jumps;
	Fill_Flag_Fog = TRUE;
	Fill_Flag_ZBuffer = TRUE;
	Fill_Flag_NZW = TRUE;
	switchend(Jmp_XSlopeZBuf, Jmp_LeftSlopeZBuf, Jmp_XSlopeZBufFPU, Jmp_LeftSlopeZBufFPU);
}

/* the sides of M_FILL_CLIP */
enum
{
	CLIP_XMIN,
	CLIP_XMAX,
	CLIP_YMIN,
	CLIP_YMAX,
};

/*
 * Whether p lies off the side at axis, its coordinate shifted to the
 * high word: X shifted up, Y masked, as M_FILL_CLIP compares them.
 */
static int
offside(int side, const Struc_Point *p, S32 axis)
{
	switch (side) {
	case CLIP_XMIN:
		return (S32)(ptxy(p) << 16) < axis;
	case CLIP_XMAX:
		return (S32)(ptxy(p) << 16) > axis;
	case CLIP_YMIN:
		return (S32)(ptxy(p) & 0xffff0000) < axis;
	default:
		return (S32)(ptxy(p) & 0xffff0000) > axis;
	}
}

/*
 * M_FILL_CLIP is poly.asm's macro of Fill_ClipXMin and its kin: the
 * points from Fill_FirstPoint to Fill_LastPoint clipped by a side into
 * list, a point made by Clipper_Jmp where an edge crosses it, then
 * Fill_Restart on them.
 */
static S32
M_FILL_CLIP(int side, Struc_Point *list)
{
	Struc_Point *p, *old, *d;
	S32 axis;
	U32 n;
	int off;

	switch (side) {
	case CLIP_XMIN:
		axis = (S32)((U32)ClipXMin << 16);
		break;
	case CLIP_XMAX:
		axis = (S32)(((U32)ClipXMax + 1) << 16);
		break;
	case CLIP_YMIN:
		axis = (S32)((U32)ClipYMin << 16);
		break;
	default:
		axis = (S32)((U32)ClipYMax << 16);
		break;
	}
	d = list;
	n = 0;
	old = Fill_LastPoint;
	off = offside(side, old, axis);
	for (p = Fill_FirstPoint; ; p++) {
		if (offside(side, p, axis)) {
			if (!off) {
				Clipper_Jmp[side](p, old, d);
				d++;
				n++;
				off = 1;
			}
		} else {
			if (off) {
				Clipper_Jmp[side](p, old, d);
				d++;
				n++;
			}
			*d++ = *p;
			n++;
			off = 0;
		}
		if (p == Fill_LastPoint)
			break;
		old = p;
	}
	return Fill_Restart((S32)n, list);
}

/* Fill_ClipXMin is poly.asm Fill_ClipXMin: the polygon clipped by ClipXMin, then on to Fill_Restart */
S32
Fill_ClipXMin(void)
{
	return M_FILL_CLIP(CLIP_XMIN, List_Clip_XMin);
}

/* Fill_ClipXMax is poly.asm Fill_ClipXMax: by ClipXMax+1, the lines' ends being left out */
S32
Fill_ClipXMax(void)
{
	return M_FILL_CLIP(CLIP_XMAX, List_Clip_XMax);
}

/* Fill_ClipYMin is poly.asm Fill_ClipYMin */
S32
Fill_ClipYMin(void)
{
	return M_FILL_CLIP(CLIP_YMIN, List_Clip_YMin);
}

/* Fill_ClipYMax is poly.asm Fill_ClipYMax */
S32
Fill_ClipYMax(void)
{
	return M_FILL_CLIP(CLIP_YMAX, List_Clip_YMax);
}

/*
 * edx:eax / d, as LongIDiv divides. FIXED: LBA2.DOS and LBA2.EXE divide
 * by idiv, which faults where d is 0 or the quotient takes more than 32
 * bits, as a thin triangle's slopes of Z can. The assembly, through
 * LongIDiv, and the C give 0 for the first and the quotient's low 32
 * bits for the second.
 */
static S32
idiv(int64_t n, S32 d)
{
	if (d == 0)
		return 0;
	return (S32)(U32)(uint64_t)(n / d);
}

/* delta times Clip_Num over den, as EnterClip's imul and idiv */
static S32
clipscale(U32 delta, S32 den)
{
	return idiv((int64_t)(S32)delta * Clip_Num, den);
}

/* bits 8 to 39 of a word times a long, imul's 64 bits shifted down by shr and shl */
static U32
mul8(U32 w, U32 l)
{
	return (U32)((uint64_t)((int64_t)(S32)w * (S32)l) >> 8);
}

/* a value 24.8 over a long, as edx:eax from sar 24 and shl 8 over idiv */
static S32
div8(U32 v, U32 l)
{
	return idiv((int64_t)(S32)v * 256, (S32)l);
}

/*
 * EnterClip is poly.asm EnterClip: at the new point d, what Fill_ClipFlag
 * says interpolated from a to b, Clip_Num over den of the way, the
 * texture and Z through W with the texture in perspective.
 */
static void
EnterClip(Struc_Point *a, Struc_Point *b, Struc_Point *d, S32 den)
{
	U32 la, lb, w;

	if (Fill_ClipFlag & CLIP_LIGHT)
		d->Pt_Light = (U16)(clipscale((U32)b->Pt_Light - a->Pt_Light, den) + (S32)a->Pt_Light);
	if (Fill_ClipFlag & CLIP_TEXTURE) {
		d->Pt_MapU = (U16)(clipscale((U32)b->Pt_MapU - a->Pt_MapU, den) + (S32)a->Pt_MapU);
		d->Pt_MapV = (U16)(clipscale((U32)b->Pt_MapV - a->Pt_MapV, den) + (S32)a->Pt_MapV);
	}
	if (Fill_ClipFlag & CLIP_TEXTUREZ) {
		d->Pt_W = (U32)clipscale(b->Pt_W - a->Pt_W, den) + a->Pt_W;
		la = mul8(a->Pt_MapU, a->Pt_W);
		lb = mul8(b->Pt_MapU, b->Pt_W);
		w = (U32)clipscale(lb - la, den) + la;
		d->Pt_MapU = (U16)div8(w, d->Pt_W);
		la = mul8(a->Pt_MapV, a->Pt_W);
		lb = mul8(b->Pt_MapV, b->Pt_W);
		w = (U32)clipscale(lb - la, den) + la;
		d->Pt_MapV = (U16)div8(w, d->Pt_W);
		if (Fill_ClipFlag & CLIP_ZBUFFER) {
			la = mul8(a->Pt_ZO, a->Pt_W);
			lb = mul8(b->Pt_ZO, b->Pt_W);
			w = (U32)clipscale(lb - la, den) + la;
			d->Pt_ZO = (U16)div8(w, d->Pt_W);
		}
	} else if (Fill_ClipFlag & CLIP_ZBUFFER)
		d->Pt_ZO = (U16)(clipscale((U32)b->Pt_ZO - a->Pt_ZO, den) + (S32)a->Pt_ZO);
}

/*
 * Generic_ClipXMin is poly.asm Generic_ClipXMin: at d, where the edge
 * from a to b crosses ClipXMin, Y = Ya + (XMin-Xa)*(Yb-Ya)/(Xb-Xa) in
 * 16.16, its fraction dropped.
 */
static void
Generic_ClipXMin(Struc_Point *a, Struc_Point *b, Struc_Point *d)
{
	U32 ya, dy, y;
	S32 den;

	ya = ptxy(a) & 0xffff0000;
	dy = (ptxy(b) & 0xffff0000) - ya;
	den = (S32)((U32)b->Pt_XE - (U32)a->Pt_XE);
	Clip_Num = (S32)((U32)ClipXMin - (U32)a->Pt_XE);
	y = (U32)idiv((int64_t)(S32)dy * Clip_Num, den) + ya;
	d->Pt_XE = (S16)ClipXMin;
	d->Pt_YE = (S16)(y >> 16);
	EnterClip(a, b, d, den);
}

/*
 * Generic_ClipXMax is poly.asm Generic_ClipXMax: where it crosses
 * ClipXMax+1, X ClipXMax's low word plus 1, which carries into Y at
 * 0xffff.
 */
static void
Generic_ClipXMax(Struc_Point *a, Struc_Point *b, Struc_Point *d)
{
	U32 ya, dy, xy;
	S32 den;

	ya = ptxy(a) & 0xffff0000;
	dy = (ptxy(b) & 0xffff0000) - ya;
	den = (S32)((U32)b->Pt_XE - (U32)a->Pt_XE);
	Clip_Num = (S32)((U32)ClipXMax + 1 - (U32)a->Pt_XE);
	xy = (((U32)idiv((int64_t)(S32)dy * Clip_Num, den) + ya) & 0xffff0000) | (((U32)ClipXMax & 0xffff) + 1);
	d->Pt_XE = (S16)xy;
	d->Pt_YE = (S16)(xy >> 16);
	EnterClip(a, b, d, den);
}

/*
 * Generic_ClipYMin is poly.asm Generic_ClipYMin: at d, where the edge
 * crosses ClipYMin, X = Xa + (YMin-Ya)*(Xb-Xa)/(Yb-Ya) in 16.16, sar's
 * floor of it.
 */
static void
Generic_ClipYMin(Struc_Point *a, Struc_Point *b, Struc_Point *d)
{
	U32 xa, dx;
	S32 den;

	xa = ptxy(a) << 16;
	dx = (ptxy(b) << 16) - xa;
	den = (S32)((U32)b->Pt_YE - (U32)a->Pt_YE);
	Clip_Num = (S32)((U32)ClipYMin - (U32)a->Pt_YE);
	d->Pt_XE = (S16)((idiv((int64_t)(S32)dx * Clip_Num, den) >> 16) + a->Pt_XE);
	d->Pt_YE = (S16)ClipYMin;
	EnterClip(a, b, d, den);
}

/* Generic_ClipYMax is poly.asm Generic_ClipYMax: where it crosses ClipYMax */
static void
Generic_ClipYMax(Struc_Point *a, Struc_Point *b, Struc_Point *d)
{
	U32 xa, dx;
	S32 den;

	xa = ptxy(a) << 16;
	dx = (ptxy(b) << 16) - xa;
	den = (S32)((U32)b->Pt_YE - (U32)a->Pt_YE);
	Clip_Num = (S32)((U32)ClipYMax - (U32)a->Pt_YE);
	d->Pt_XE = (S16)((idiv((int64_t)(S32)dx * Clip_Num, den) >> 16) + a->Pt_XE);
	d->Pt_YE = (S16)ClipYMax;
	EnterClip(a, b, d, den);
}

static S32	Fill_PolyNoClip(S32, Struc_Point*);
static S32	Draw_Triangle(Struc_Point*);

/*
 * Fill_PolyClip is poly.asm Fill_PolyClip: the polygon of Nb_Points
 * points at Ptr_Points, left when it is flat or off the clipping window,
 * clipped by each side it crosses, then drawn. Fill_Restart is where
 * each clipping comes back, its points as Fill_PolyClip takes them.
 */
S32
Fill_PolyClip(S32 Nb_Points, Struc_Point *Ptr_Points)
{
	Struc_Point *p;
	S32 xmin, ymin, xmax, ymax, x, y;
	U32 i;

	Fill_Restart = Fill_PolyClip;
	i = (U32)Nb_Points - 1;
	Fill_FirstPoint = Ptr_Points;
	xmin = Ptr_Points->Pt_XE;
	ymin = Ptr_Points->Pt_YE;
	xmax = xmin;
	ymax = ymin;
	p = Ptr_Points + 1;
	do {
		x = p->Pt_XE;
		y = p->Pt_YE;
		if (ymin > y)
			ymin = y;
		if (ymax < y)
			ymax = y;
		if (xmin > x)
			xmin = x;
		if (xmax < x)
			xmax = x;
		p++;
	} while (--i != 0);
	if (ymax <= ymin)
		return Fill_LeftSlope;
	if (xmin > (S32)((U32)ClipXMax + 1) || xmax < ClipXMin)
		return Fill_LeftSlope;
	if (ymin > ClipYMax || ymax < ClipYMin)
		return Fill_LeftSlope;
	Fill_LastPoint = p - 1;
	if (xmin < ClipXMin)
		return Fill_ClipXMin();
	if (xmax > (S32)((U32)ClipXMax + 1))
		return Fill_ClipXMax();
	if (ymin < ClipYMin)
		return Fill_ClipYMin();
	if (ymax > ClipYMax)
		return Fill_ClipYMax();
	return Fill_PolyNoClip(Nb_Points, Ptr_Points);
}

/*
 * Fill_PolyNoClip is poly.asm Fill_PolyNoClip: the polygon as a fan of
 * triangles from its first point, which is copied over the next after
 * each.
 */
static S32
Fill_PolyNoClip(S32 Nb_Points, Struc_Point *Ptr_Points)
{
	while (Nb_Points != 3) {
		Draw_Triangle(Ptr_Points);
		Ptr_Points++;
		Ptr_Points[0] = Ptr_Points[-1];
		Nb_Points--;
	}
	return Draw_Triangle(Ptr_Points);
}

/* the long the 387 left in a float, as fst writes it */
static S32
fstlong(void)
{
	float f;
	S32 v;

	fst32(&f);
	memcpy(&v, &f, sizeof v);
	return v;
}

/*
 * Draw_Triangle is poly.asm Draw_Triangle: the triangle of the three
 * points at pts, from its highest down, its slopes across first, from
 * the 387 when Fill_UseFPU says so, which then counts in Status_Int.
 * It returns Fill_LeftSlope.
 */
static S32
Draw_Triangle(Struc_Point *pts)
{
	Struc_Point *top, *a, *b, *c;
	S32 ya, yb, yc, ytop;
	U32 xa, d;

	Fill_FirstPoint = pts;
	Fill_Patch = 1;
	ya = pts[0].Pt_YE;
	top = &pts[0];
	ytop = ya;
	yb = pts[1].Pt_YE;
	if (yb <= ytop) {
		ytop = yb;
		top = &pts[1];
	}
	yc = pts[2].Pt_YE;
	if (yc <= ytop) {
		ytop = yc;
		top = &pts[2];
	}
	Fill_LeftPoint = top;
	Fill_RightPoint = top;
	if (ya == yb && yb == yc)
		goto end;
	Fill_LastPoint = &pts[2];
	Fill_CurY = ytop;
	Fill_ReadFlag = READ_NEXT_L | READ_NEXT_R;
	Fill_CurOffLine = (U8*)Log + PTR_TabOffLine[ytop];
	a = Fill_LeftPoint;
	b = a + 1;
	if (b > Fill_LastPoint)
		b = Fill_FirstPoint;
	c = b + 1;
	if (c > Fill_LastPoint)
		c = Fill_FirstPoint;
	if (Fill_UseFPU) {
		fldcw(&Status_Int);
		fild16(&a->Pt_XE);
		fild16(&a->Pt_YE);
		fild16(&b->Pt_XE);
		fild16(&b->Pt_YE);
		fild16(&c->Pt_XE);
		fild16(&c->Pt_YE);
		fxch(2);
		fsubst(4);
		fxch(2);
		fsubrp(4);
		fsubst(4);
		fxch(2);
		fsubrp(4);
		fldst(0);
		fmulp(2);
		fldst(2);
		fmulp(4);
		fxch(1);
		fsubrp(3);
		fld32(&F_256);
		fxch(3);
		Denom = fstlong();
		if (Denom == 0) {
			faddp(0);
			faddp(0);
			faddp(0);
			faddp(0);
			goto end;
		}
		fdivp(3);
		patch_Patch_Jmp_XSlopeFPU[Fill_Type](a, b, c);
	} else {
		xa = (U16)a->Pt_XE;
		YB_YA = b->Pt_YE - a->Pt_YE;
		YC_YA = c->Pt_YE - a->Pt_YE;
		d = (U32)YB_YA*((U16)c->Pt_XE - xa) - (U32)YC_YA*((U16)b->Pt_XE - xa);
		if (d == 0)
			goto end;
		Denom = (S32)d;
		patch_Patch_Jmp_XSlope[Fill_Type](a, b, c);
	}
	Triangle_ReadNextEdge();
end:
	if (Fill_UseFPU)
		fldcw(&Status_Float);
	return Fill_LeftSlope;
}

/* the 16.16 X of a point, rounded up from half, as the edges start */
static U32
edgex(const Struc_Point *p)
{
	return (ptxy(p) << 16) + 0x8000;
}

/*
 * Triangle_ReadNextEdge is poly.asm Triangle_ReadNextEdge and what
 * follows it: the next edge of each side Fill_ReadFlag names, its slopes
 * from the 387 when Fill_UseFPU says so, then Fill_Filler down to the
 * higher of the edges' ends, until an edge goes up, which ends the
 * triangle. The fillers' assembly jumps back here, ours returns.
 */
void
Triangle_ReadNextEdge(void)
{
	Struc_Point *p, *old, *l, *r;
	U32 dyy, dy, xmin, xmax;
	S32 stk[2], s, yl, yr;

	for (;;) {
		if (Fill_ReadFlag & READ_NEXT_L) {
			p = Fill_LeftPoint;
			Fill_ReadFlag &= ~READ_NEXT_L;
			do {
				old = p;
				p++;
				if (p > Fill_LastPoint)
					p = Fill_FirstPoint;
				dyy = (ptxy(p) & 0xffff0000) - (ptxy(old) & 0xffff0000);
			} while (dyy == 0);
			xmin = edgex(old);
			if ((S32)dyy < 0)
				return;
			dy = dyy >> 16;
			if (Fill_UseFPU) {
				stk[1] = (S32)dy;
				fild32(&stk[1]);
				Fill_CurXMin = xmin;
				fdivr32(&F_1);
				Fill_LeftPoint = p;
				stk[0] = (S32)((ptxy(p) << 16) - (xmin - 0x8000));
				patch_Patch_Jmp_LeftSlopeFPU[Fill_Type](p, old, dy, stk);
			} else {
				Fill_CurXMin = xmin;
				Fill_LeftPoint = p;
				Fill_LeftSlope = (S32)((ptxy(p) << 16) - (xmin - 0x8000)) / (S32)dy | 1;
				patch_Patch_Jmp_LeftSlope[Fill_Type](p, old, dy, stk);
			}
		}
		if (Fill_ReadFlag & READ_NEXT_R) {
			p = Fill_RightPoint;
			Fill_ReadFlag &= ~READ_NEXT_R;
			do {
				old = p;
				p = old > Fill_FirstPoint ? old - 1 : Fill_LastPoint;
				dyy = (ptxy(p) & 0xffff0000) - (ptxy(old) & 0xffff0000);
			} while (dyy == 0);
			xmax = edgex(old);
			if ((S32)dyy < 0)
				return;
			dy = dyy >> 16;
			if (Fill_UseFPU) {
				s = (S32)dy;
				fild32(&s);
				Fill_CurXMax = xmax;
				fdivr32(&F_1);
				Fill_RightPoint = p;
				s = (S32)((ptxy(p) << 16) - (xmax - 0x8000));
				fild32(&s);
				fmulp(1);
				fadd32(&F_1);
				fistp32(&Fill_RightSlope);
			} else {
				Fill_CurXMax = xmax;
				Fill_RightPoint = p;
				Fill_RightSlope = (S32)((ptxy(p) << 16) - (xmax - 0x8000)) / (S32)dy | 1;
			}
		}
		l = Fill_LeftPoint;
		r = Fill_RightPoint;
		yl = l->Pt_YE;
		yr = r->Pt_YE;
		if (yl < yr) {
			Fill_ReadFlag = READ_NEXT_L;
			dy = (U32)yl - (U32)Fill_CurY;
		} else if (yl > yr) {
			Fill_ReadFlag = READ_NEXT_R;
			dy = (U32)yr - (U32)Fill_CurY;
		} else {
			Fill_ReadFlag = READ_NEXT_L | READ_NEXT_R;
			dy = (U32)yl - (U32)Fill_CurY;
		}
		if (dy != 0)
			Fill_Filler(dy, Fill_CurXMin, Fill_CurXMax);
	}
}

/* the flat types' slopes across, Jmp_XSlope's Triangle_ReadNextEdge itself */
static void
noxslope(Struc_Point *a, Struc_Point *b, Struc_Point *c)
{
	(void)a;
	(void)b;
	(void)c;
}

/* Triangle_ReadNextEdgeFPU is poly.asm Triangle_ReadNextEdgeFPU: Draw_Triangle's three values off the 387 */
static void
Triangle_ReadNextEdgeFPU(Struc_Point *a, Struc_Point *b, Struc_Point *c)
{
	(void)a;
	(void)b;
	(void)c;
	faddp(0);
	faddp(0);
	faddp(0);
}

/* the flat types' slopes down an edge, Jmp_LeftSlope's Read_Next_Right itself */
static void
noleftslope(Struc_Point *p, Struc_Point *old, U32 dy, S32 *stk)
{
	(void)p;
	(void)old;
	(void)dy;
	(void)stk;
}

/* Read_Next_RightFPU is poly.asm Read_Next_RightFPU: Fill_LeftSlope dx/dy+1, rounded as Status_Int says */
static void
Read_Next_RightFPU(Struc_Point *p, Struc_Point *old, U32 dy, S32 *stk)
{
	(void)p;
	(void)old;
	(void)dy;
	fild32(&stk[0]);
	fmulp(1);
	fadd32(&F_1);
	fistp32(&Fill_LeftSlope);
}

/* ROUND_CHOP of filler.inc: a quotient one more where it is negative */
static S32
roundchop(S32 x)
{
	return (S32)((U32)x + ((U32)x >> 31));
}

/* the high word of a point's Pt_Light long, its Z */
static U32
ptzo(const Struc_Point *p)
{
	return p->Pt_ZO;
}

/*
 * A value's slope across the triangle, from its differences db and dc
 * from the highest point to the two others, as the slopes from integers
 * compute it: ((Yb-Ya)dc-(Yc-Ya)db)/Denom, ROUND_CHOP's.
 */
static S32
xslopez(U32 db, U32 dc)
{
	int64_t m1, m2;

	m1 = (int64_t)(S32)db * YC_YA;
	m2 = (int64_t)(S32)dc * YB_YA;
	return roundchop(idiv(m2 - m1, Denom));
}

/* a value's slope across the triangle in 8 bits more, as xslopez's */
static S32
xslope(U32 db, U32 dc)
{
	return xslopez(db << 8, dc << 8);
}

/* a value's slope down an edge of dy lines from its difference d, ROUND_CHOP's */
static S32
leftslopez(U32 d, U32 dy)
{
	return roundchop(idiv((S32)d, (S32)dy));
}

/* a value's slope down an edge of dy lines in 8 bits more, from its difference d, ROUND_CHOP's */
static S32
leftslope(U32 d, U32 dy)
{
	return roundchop(idiv((int64_t)(S32)d * 256, (S32)dy));
}

/* U, V or Z m of a point times its W, 8 bits down: the texture or Z over Z */
static U32
mulw(U32 m, const Struc_Point *p)
{
	return (U32)((uint64_t)((int64_t)(S32)m * (S32)p->Pt_W) >> 8);
}

/* the same ROUND_CHOP's, as the slopes in perspective take it */
static U32
overw(U32 m, const Struc_Point *p)
{
	return (U32)roundchop((S32)mulw(m, p));
}

/*
 * Calc_GouraudXSlope is poly.asm Calc_GouraudXSlope: Fill_Gouraud_XSlope,
 * the light's slope across the triangle, 8.16.
 */
static void
Calc_GouraudXSlope(Struc_Point *a, Struc_Point *b, Struc_Point *c)
{
	Fill_Gouraud_XSlope = xslope((U32)b->Pt_Light - a->Pt_Light, (U32)c->Pt_Light - a->Pt_Light);
}

/*
 * Gouraud_XSlopeFPU is poly.asm Gouraud_XSlopeFPU: Fill_Gouraud_XSlope
 * on the 387 from Draw_Triangle's values, the light's differences on
 * the stack, from b first.
 */
static void
Gouraud_XSlopeFPU(S32 *s)
{
	fild32(&s[1]);
	fild32(&s[0]);
	fxch(1);
	fmulp(3);
	fmulp(1);
	fsubrp(1);
	fmulp(1);
	fistp32(&Fill_Gouraud_XSlope);
}

/* Calc_GouraudXSlopeFPU is poly.asm Calc_GouraudXSlopeFPU */
static void
Calc_GouraudXSlopeFPU(Struc_Point *a, Struc_Point *b, Struc_Point *c)
{
	S32 s[2];

	s[1] = (S32)((U32)b->Pt_Light - a->Pt_Light);
	s[0] = (S32)((U32)c->Pt_Light - a->Pt_Light);
	Gouraud_XSlopeFPU(s);
}

/*
 * A point's light saturated as the dithered types take it, the point's
 * changed with it: above top it makes 14*256-1, below 256 it makes 256.
 */
static U32
satlight(Struc_Point *p, U32 top)
{
	U32 l;

	l = p->Pt_Light;
	if (l > top) {
		l = 14*256 - 1;
		p->Pt_Light = (U16)l;
	} else if (l <= 255) {
		l = 256;
		p->Pt_Light = (U16)l;
	}
	return l;
}

/* Calc_DitherXSlope is poly.asm Calc_DitherXSlope: Calc_GouraudXSlope's of the lights saturated, b's, a's, then c's */
static void
Calc_DitherXSlope(Struc_Point *a, Struc_Point *b, Struc_Point *c)
{
	U32 la, lb, lc;

	lb = satlight(b, 14*256 - 1);
	la = satlight(a, 14*256 - 1);
	lc = satlight(c, 14*256 - 1);
	Fill_Gouraud_XSlope = xslope(lb - la, lc - (U32)a->Pt_Light);
}

/* Calc_DitherXSlopeFPU is poly.asm Calc_DitherXSlopeFPU */
static void
Calc_DitherXSlopeFPU(Struc_Point *a, Struc_Point *b, Struc_Point *c)
{
	U32 la, lb, lc;
	S32 s[2];

	lb = satlight(b, 14*256 - 1);
	la = satlight(a, 14*256 - 1);
	s[1] = (S32)(lb - la);
	lc = satlight(c, 14*256 - 1);
	s[0] = (S32)(lc - la);
	Gouraud_XSlopeFPU(s);
}

/*
 * Calc_TextureXSlope is poly.asm Calc_TextureXSlope: Fill_MapU_XSlope
 * and Fill_MapV_XSlope, the texture's slopes across the triangle, 8.16.
 */
static void
Calc_TextureXSlope(Struc_Point *a, Struc_Point *b, Struc_Point *c)
{
	Fill_MapU_XSlope = xslope((U32)b->Pt_MapU - a->Pt_MapU, (U32)c->Pt_MapU - a->Pt_MapU);
	Fill_MapV_XSlope = xslope((U32)b->Pt_MapV - a->Pt_MapV, (U32)c->Pt_MapV - a->Pt_MapV);
}

/* Calc_TextureXSlopeFPU is poly.asm Calc_TextureXSlopeFPU: the same on the 387, from Draw_Triangle's values */
static void
Calc_TextureXSlopeFPU(Struc_Point *a, Struc_Point *b, Struc_Point *c)
{
	S32 dub, duc, dvb, dvc;

	dub = (S32)((U32)b->Pt_MapU - a->Pt_MapU);
	duc = (S32)((U32)c->Pt_MapU - a->Pt_MapU);
	dvb = (S32)((U32)b->Pt_MapV - a->Pt_MapV);
	dvc = (S32)((U32)c->Pt_MapV - a->Pt_MapV);
	fild32(&dub);
	fild32(&duc);
	fmulst(2);
	fild32(&dvb);
	fild32(&dvc);
	fxch(3);
	fmulst(5);
	fxch(1);
	fmulp(5);
	fsubp(1);
	fxch(1);
	fmulp(2);
	fmulst(3);
	fxch(2);
	fsubp(1);
	fmulp(2);
	fistp32(&Fill_MapU_XSlope);
	fistp32(&Fill_MapV_XSlope);
}

/*
 * Calc_TextureGouraudXSlope is poly.asm Calc_TextureGouraudXSlope:
 * Calc_GouraudXSlope's slope, then Calc_TextureXSlope's.
 */
static void
Calc_TextureGouraudXSlope(Struc_Point *a, Struc_Point *b, Struc_Point *c)
{
	Calc_GouraudXSlope(a, b, c);
	Calc_TextureXSlope(a, b, c);
}

/*
 * CalcGouraudTextureXFPU is poly.asm CalcGouraudTextureXFPU:
 * Fill_MapU_XSlope, Fill_MapV_XSlope and Fill_Gouraud_XSlope on the 387
 * from Draw_Triangle's values, s the differences from a to b and c as
 * the stack holds them: U's at s[5] and s[4], V's, the light's at s[1]
 * and s[0].
 */
static void
CalcGouraudTextureXFPU(S32 *s)
{
	fild32(&s[5]);
	fild32(&s[4]);
	fxch(1);
	fmulst(3);
	fild32(&s[3]);
	fild32(&s[2]);
	fxch(3);
	fmulst(4);
	fxch(1);
	fmulst(5);
	fxch(1);
	fsubrp(2);
	fxch(2);
	fmulst(3);
	fild32(&s[1]);
	fild32(&s[0]);
	fxch(1);
	fmulp(6);
	fxch(1);
	fsubrp(3);
	fmulp(3);
	fmulst(4);
	fxch(2);
	fsubrp(3);
	fmulst(3);
	fxch(2);
	fmulp(3);
	fistp32(&Fill_MapU_XSlope);
	fistp32(&Fill_MapV_XSlope);
	fistp32(&Fill_Gouraud_XSlope);
}

/* the differences of U and V from a to b and c, for CalcGouraudTextureXFPU's s */
static void
texturediffs(S32 *s, const Struc_Point *a, const Struc_Point *b, const Struc_Point *c)
{
	s[5] = (S32)((U32)b->Pt_MapU - a->Pt_MapU);
	s[4] = (S32)((U32)c->Pt_MapU - a->Pt_MapU);
	s[3] = (S32)((U32)b->Pt_MapV - a->Pt_MapV);
	s[2] = (S32)((U32)c->Pt_MapV - a->Pt_MapV);
}

/* Calc_TextureGouraudXSlopeFPU is poly.asm Calc_TextureGouraudXSlopeFPU */
static void
Calc_TextureGouraudXSlopeFPU(Struc_Point *a, Struc_Point *b, Struc_Point *c)
{
	S32 s[6];

	texturediffs(s, a, b, c);
	s[1] = (S32)((U32)b->Pt_Light - a->Pt_Light);
	s[0] = (S32)((U32)c->Pt_Light - a->Pt_Light);
	CalcGouraudTextureXFPU(s);
}

/*
 * Calc_TextureDitherXSlope is poly.asm Calc_TextureDitherXSlope:
 * Calc_DitherXSlope's slope, then Calc_TextureXSlope's.
 */
static void
Calc_TextureDitherXSlope(Struc_Point *a, Struc_Point *b, Struc_Point *c)
{
	U32 la, lb, lc;

	/*
	 * FIXED: LBA2.DOS and LBA2.EXE saturate b's light above 14*256,
	 * where a's and c's saturate from 14*256, here and in the 387's
	 * form. The assembly and the C saturate it from 14*256 too.
	 */
	lb = satlight(b, 14*256 - 1);
	la = satlight(a, 14*256 - 1);
	lc = satlight(c, 14*256 - 1);
	Fill_Gouraud_XSlope = xslope(lb - la, lc - (U32)a->Pt_Light);
	Calc_TextureXSlope(a, b, c);
}

/* Calc_TextureDitherXSlopeFPU is poly.asm Calc_TextureDitherXSlopeFPU: the same on the 387 */
static void
Calc_TextureDitherXSlopeFPU(Struc_Point *a, Struc_Point *b, Struc_Point *c)
{
	U32 la, lb, lc;
	S32 s[6];

	texturediffs(s, a, b, c);
	lb = satlight(b, 14*256 - 1);
	la = satlight(a, 14*256 - 1);
	lc = satlight(c, 14*256 - 1);
	s[1] = (S32)(lb - la);
	s[0] = (S32)(lc - la);
	CalcGouraudTextureXFPU(s);
}

/*
 * Calc_TextureZXSlope is poly.asm Calc_TextureZXSlope: the slopes across
 * the triangle of U and V over Z, U and V times W, and of W, or 0 for a
 * triangle whose Denom lies within 16 of 0.
 */
static void
Calc_TextureZXSlope(Struc_Point *a, Struc_Point *b, Struc_Point *c)
{
	U32 ua, va;

	if (Denom < 16 && Denom > -16) {
		Fill_MapU_XSlope = 0;
		Fill_MapV_XSlope = 0;
		Fill_W_XSlope = 0;
		return;
	}
	ua = overw(a->Pt_MapU, a);
	Fill_MapU_XSlope = xslopez(overw(b->Pt_MapU, b) - ua, overw(c->Pt_MapU, c) - ua);
	va = overw(a->Pt_MapV, a);
	Fill_MapV_XSlope = xslopez(overw(b->Pt_MapV, b) - va, overw(c->Pt_MapV, c) - va);
	Fill_W_XSlope = xslopez(b->Pt_W - a->Pt_W, c->Pt_W - a->Pt_W);
}

/*
 * Calc_TextureZXSlopeFPU is poly.asm Calc_TextureZXSlopeFPU: the same on
 * the 387, from Draw_Triangle's values, its 1/Denom over 65536 and W's
 * slope 256 times, U and V of the three points on the stack.
 */
static void
Calc_TextureZXSlopeFPU(Struc_Point *a, Struc_Point *b, Struc_Point *c)
{
	S32 s[6], wa, wb, wc;

	s[5] = a->Pt_MapV;
	s[4] = b->Pt_MapV;
	s[3] = c->Pt_MapV;
	s[2] = a->Pt_MapU;
	s[1] = b->Pt_MapU;
	s[0] = c->Pt_MapU;
	wa = (S32)a->Pt_W;
	wb = (S32)b->Pt_W;
	wc = (S32)c->Pt_W;
	fild32(&s[2]);
	fild32(&wa);
	fild32(&s[1]);
	fild32(&wb);
	fxch(2);
	fmulp(3);
	fild32(&s[0]);
	fild32(&wc);
	fxch(2);
	fmulp(3);
	fmulp(1);
	fxch(1);
	fsubst(2);
	fxch(1);
	fsubrp(2);
	fxch(1);
	fmulst(2);
	fxch(1);
	fmulst(3);
	fxch(4);
	fmul32(&FInv_65536);
	fxch(4);
	fsubp(1);
	fild32(&s[5]);
	fild32(&wa);
	fild32(&s[4]);
	fild32(&wb);
	fxch(2);
	fmulp(3);
	fxch(3);
	fmulst(6);
	fxch(1);
	fmulp(3);
	fild32(&s[3]);
	fild32(&wc);
	fxch(2);
	fistp32(&Fill_MapU_XSlope);
	fmulp(1);
	fxch(2);
	fsubst(1);
	fxch(2);
	fsubrp(1);
	fxch(1);
	fmulst(3);
	fxch(1);
	fmulst(2);
	fxch(1);
	fild32(&wa);
	fild32(&wb);
	fild32(&wc);
	fxch(3);
	fsubp(4);
	fsubst(1);
	fxch(1);
	fsubp(2);
	fxch(2);
	fmulst(5);
	fxch(2);
	fmulp(4);
	fmulp(2);
	fistp32(&Fill_MapV_XSlope);
	fsubrp(1);
	fmulp(1);
	fmul32(&F_256);
	fistp32(&Fill_W_XSlope);
}

/*
 * Calc_TextureZGouraudXSlope is poly.asm Calc_TextureZGouraudXSlope:
 * Calc_GouraudXSlope's slope, then Calc_TextureZXSlope's, or 0 for a
 * triangle whose Denom lies within 16 of 0.
 */
static void
Calc_TextureZGouraudXSlope(Struc_Point *a, Struc_Point *b, Struc_Point *c)
{
	if (Denom < 16 && Denom > -16) {
		Fill_MapU_XSlope = 0;
		Fill_MapV_XSlope = 0;
		Fill_W_XSlope = 0;
		Fill_Gouraud_XSlope = 0;
		return;
	}
	Calc_GouraudXSlope(a, b, c);
	Calc_TextureZXSlope(a, b, c);
}

/*
 * Calc_TextureZGouraudXSlopeFPU is poly.asm
 * Calc_TextureZGouraudXSlopeFPU: Calc_TextureZXSlopeFPU's slopes and the
 * light's, on the 387 together, the light's differences on the stack
 * where U's of b and c lay.
 */
static void
Calc_TextureZGouraudXSlopeFPU(Struc_Point *a, Struc_Point *b, Struc_Point *c)
{
	S32 s[6], wa, wb, wc;
	U32 lb, lc;

	s[5] = a->Pt_MapV;
	s[4] = b->Pt_MapV;
	s[3] = c->Pt_MapV;
	s[2] = a->Pt_MapU;
	s[1] = b->Pt_MapU;
	s[0] = c->Pt_MapU;
	lb = (U32)b->Pt_Light - a->Pt_Light;
	lc = (U32)c->Pt_Light - a->Pt_Light;
	wa = (S32)a->Pt_W;
	wb = (S32)b->Pt_W;
	wc = (S32)c->Pt_W;
	fild32(&s[2]);
	fild32(&wa);
	fild32(&s[1]);
	fild32(&wb);
	fxch(2);
	fmulp(3);
	fild32(&s[0]);
	fild32(&wc);
	fxch(2);
	fmulp(3);
	fmulp(1);
	fxch(1);
	fsubst(2);
	fxch(1);
	fsubrp(2);
	fxch(1);
	fmulst(2);
	fxch(1);
	fmulst(3);
	fxch(4);
	fmul32(&FInv_65536);
	fxch(4);
	fsubp(1);
	fild32(&s[5]);
	fild32(&wa);
	fild32(&s[4]);
	fild32(&wb);
	fxch(2);
	fmulp(3);
	fxch(3);
	fmulst(6);
	fxch(1);
	fmulp(3);
	fild32(&s[3]);
	fild32(&wc);
	fxch(2);
	fistp32(&Fill_MapU_XSlope);
	fmulp(1);
	fxch(2);
	fsubst(1);
	fxch(2);
	fsubrp(1);
	fxch(1);
	s[0] = (S32)lb;
	s[1] = (S32)lc;
	fmulst(3);
	fxch(1);
	fmulst(2);
	fxch(1);
	fild32(&wa);
	fild32(&wb);
	fild32(&wc);
	fxch(3);
	fsubp(4);
	fsubst(1);
	fxch(1);
	fsubp(2);
	fxch(2);
	fmulst(5);
	fxch(2);
	fild32(&s[0]);
	fild32(&s[1]);
	fxch(2);
	fmulst(6);
	fxch(4);
	fistp32(&Fill_MapV_XSlope);
	fmulp(5);
	fmulst(3);
	fxch(1);
	fmulp(3);
	fsubrp(3);
	fxch(3);
	fmul32(&F_65536);
	fxch(3);
	fsubp(1);
	fxch(1);
	fmulst(2);
	fxch(2);
	fmulp(1);
	fxch(1);
	fistp32(&Fill_Gouraud_XSlope);
	fmul32(&FInv_256);
	fistp32(&Fill_W_XSlope);
}

/*
 * Calc_TextureZXSlopeZBuf is poly.asm Calc_TextureZXSlopeZBuf:
 * Calc_TextureZXSlope's slopes and Z's over Z, or 0 for a triangle whose
 * Denom lies within 16 of 0, each over Z ROUND_CHOP's.
 */
static void
Calc_TextureZXSlopeZBuf(Struc_Point *a, Struc_Point *b, Struc_Point *c)
{
	U32 ua, va, za;

	if (Denom < 16 && Denom > -16) {
		Fill_MapU_XSlope = 0;
		Fill_MapV_XSlope = 0;
		Fill_W_XSlope = 0;
		Fill_ZBuf_XSlope = 0;
		return;
	}
	ua = overw(a->Pt_MapU, a);
	Fill_MapU_XSlope = xslopez(overw(b->Pt_MapU, b) - ua, overw(c->Pt_MapU, c) - ua);
	/*
	 * FIXED: LBA2.DOS and LBA2.EXE leave a's V, and b's Z below, over Z
	 * as the product gives them, where they round the others by
	 * ROUND_CHOP. The assembly and the C round them too.
	 */
	va = overw(a->Pt_MapV, a);
	Fill_MapV_XSlope = xslopez(overw(b->Pt_MapV, b) - va, overw(c->Pt_MapV, c) - va);
	za = overw(a->Pt_ZO, a);
	Fill_ZBuf_XSlope = xslopez(overw(b->Pt_ZO, b) - za, overw(c->Pt_ZO, c) - za);
	Fill_W_XSlope = xslopez(b->Pt_W - a->Pt_W, c->Pt_W - a->Pt_W);
}

/*
 * Calc_TextureZXSlopeZBufFPU is poly.asm Calc_TextureZXSlopeZBufFPU: the
 * same on the 387, Z's first, as Calc_TextureZXSlopeFPU's.
 */
static void
Calc_TextureZXSlopeZBufFPU(Struc_Point *a, Struc_Point *b, Struc_Point *c)
{
	S32 s[9], wa, wb, wc;

	s[8] = a->Pt_ZO;
	s[7] = b->Pt_ZO;
	s[6] = c->Pt_ZO;
	s[5] = a->Pt_MapV;
	s[4] = b->Pt_MapV;
	s[3] = c->Pt_MapV;
	s[2] = a->Pt_MapU;
	s[1] = b->Pt_MapU;
	s[0] = c->Pt_MapU;
	wa = (S32)a->Pt_W;
	wb = (S32)b->Pt_W;
	wc = (S32)c->Pt_W;
	fild32(&s[8]);
	fild32(&wa);
	fild32(&s[7]);
	fild32(&wb);
	fxch(2);
	fmulp(3);
	fild32(&s[6]);
	fild32(&wc);
	fxch(2);
	fmulp(3);
	fmulp(1);
	fxch(1);
	fsubst(2);
	fxch(2);
	fsubp(1);
	fxch(1);
	fmulst(3);
	fxch(1);
	fmulst(2);
	fxch(4);
	fmul32(&FInv_65536);
	fxch(4);
	fsubp(1);
	fmulst(3);
	fistp32(&Fill_ZBuf_XSlope);
	fild32(&s[2]);
	fild32(&wa);
	fild32(&s[1]);
	fild32(&wb);
	fxch(2);
	fmulp(3);
	fild32(&s[0]);
	fild32(&wc);
	fxch(2);
	fmulp(3);
	fmulp(1);
	fxch(1);
	fsubst(2);
	fxch(1);
	fsubrp(2);
	fxch(1);
	fmulst(2);
	fxch(1);
	fmulst(3);
	fsubp(1);
	fild32(&s[5]);
	fild32(&wa);
	fild32(&s[4]);
	fild32(&wb);
	fxch(2);
	fmulp(3);
	fxch(3);
	fmulst(6);
	fxch(1);
	fmulp(3);
	fild32(&s[3]);
	fild32(&wc);
	fxch(2);
	fistp32(&Fill_MapU_XSlope);
	fmulp(1);
	fxch(2);
	fsubst(1);
	fxch(2);
	fsubrp(1);
	fxch(1);
	fmulst(3);
	fxch(1);
	fmulst(2);
	fxch(1);
	fild32(&wa);
	fild32(&wb);
	fild32(&wc);
	fxch(3);
	fsubp(4);
	fsubst(1);
	fxch(1);
	fsubp(2);
	fxch(2);
	fmulst(5);
	fxch(2);
	fmulp(4);
	fmulp(2);
	fistp32(&Fill_MapV_XSlope);
	fsubrp(1);
	fmulp(1);
	fmul32(&F_256);
	fistp32(&Fill_W_XSlope);
}

/*
 * Calc_ZBufXSlope is poly.asm Calc_ZBufXSlope: Fill_ZBuf_XSlope, Z's
 * slope across the triangle, 24.8.
 */
static void
Calc_ZBufXSlope(Struc_Point *a, Struc_Point *b, Struc_Point *c)
{
	Fill_ZBuf_XSlope = xslope(ptzo(b) - ptzo(a), ptzo(c) - ptzo(a));
}

/* Calc_ZBufXSlopeFPU is poly.asm Calc_ZBufXSlopeFPU: the same on the 387, from Draw_Triangle's values */
static void
Calc_ZBufXSlopeFPU(Struc_Point *a, Struc_Point *b, Struc_Point *c)
{
	S32 s[2];

	s[1] = (S32)(ptzo(b) - ptzo(a));
	s[0] = (S32)(ptzo(c) - ptzo(a));
	fild32(&s[1]);
	fild32(&s[0]);
	fxch(1);
	fmulst(3);
	fxch(1);
	fmulst(2);
	fsubrp(1);
	fmulst(3);
	fistp32(&Fill_ZBuf_XSlope);
}

/* Calc_XSlopeZBuffer is poly.asm Calc_XSlopeZBuffer: Z's slope, then the type's */
static void
Calc_XSlopeZBuffer(Struc_Point *a, Struc_Point *b, Struc_Point *c)
{
	Calc_ZBufXSlope(a, b, c);
	Jmp_XSlope[Fill_Type](a, b, c);
}

/* Calc_XSlopeZBufferFPU is poly.asm Calc_XSlopeZBufferFPU */
static void
Calc_XSlopeZBufferFPU(Struc_Point *a, Struc_Point *b, Struc_Point *c)
{
	Calc_ZBufXSlopeFPU(a, b, c);
	Jmp_XSlopeFPU[Fill_Type](a, b, c);
}

/* Calc_XSlopeZBufferFlag is poly.asm Calc_XSlopeZBufferFlag: Z's slope, then the flat types' */
static void
Calc_XSlopeZBufferFlag(Struc_Point *a, Struc_Point *b, Struc_Point *c)
{
	Calc_ZBufXSlope(a, b, c);
	Jmp_XSlope[0](a, b, c);
}

/* Calc_XSlopeZBufferFlagFPU is poly.asm Calc_XSlopeZBufferFlagFPU */
static void
Calc_XSlopeZBufferFlagFPU(Struc_Point *a, Struc_Point *b, Struc_Point *c)
{
	Calc_ZBufXSlopeFPU(a, b, c);
	Jmp_XSlopeFPU[0](a, b, c);
}

/*
 * Calc_GouraudLeftSlope is poly.asm Calc_GouraudLeftSlope: the light on
 * the left edge from old, 8.16, Fill_Color's index added, and its slope
 * down to p.
 */
static void
Calc_GouraudLeftSlope(Struc_Point *p, Struc_Point *old, U32 dy, S32 *stk)
{
	U32 lp, lo;

	(void)stk;
	lp = (U32)p->Pt_Light + 0x80;
	lo = (U32)old->Pt_Light + 0x80;
	Fill_Gouraud_LeftSlope = leftslope(lp - lo, dy);
	Fill_CurGouraudMin = (S32)((lo << 8) + (U32)Fill_Color);
}

/*
 * CalcGouraudTableFPU is poly.asm CalcGouraudTableFPU:
 * Fill_Gouraud_LeftSlope and Fill_LeftSlope on the 387 from the
 * stack's dx and light over dy, Fill_LeftSlope 1 more.
 */
static void
CalcGouraudTableFPU(S32 *stk)
{
	fild32(&stk[0]);
	fild32(&stk[1]);
	fxch(1);
	fmulst(2);
	fxch(1);
	fmulp(2);
	fadd32(&F_1);
	fxch(1);
	fistp32(&Fill_Gouraud_LeftSlope);
	fistp32(&Fill_LeftSlope);
}

/* Calc_GouraudLeftSlopeFPU is poly.asm Calc_GouraudLeftSlopeFPU, the light's difference over dy's long */
static void
Calc_GouraudLeftSlopeFPU(Struc_Point *p, Struc_Point *old, U32 dy, S32 *stk)
{
	U32 lo;

	(void)dy;
	lo = ((U32)old->Pt_Light << 8) + 0x8000;
	stk[1] = (S32)((((U32)p->Pt_Light + 0x80) << 8) - lo);
	Fill_CurGouraudMin = (S32)(lo + (U32)Fill_Color);
	CalcGouraudTableFPU(stk);
}

/* Calc_GouraudTableLeftSlope is poly.asm Calc_GouraudTableLeftSlope: Calc_GouraudLeftSlope's, Fill_Color left out */
static void
Calc_GouraudTableLeftSlope(Struc_Point *p, Struc_Point *old, U32 dy, S32 *stk)
{
	U32 lp, lo;

	(void)stk;
	lp = (U32)p->Pt_Light + 0x80;
	lo = (U32)old->Pt_Light + 0x80;
	Fill_CurGouraudMin = (S32)(lo << 8);
	Fill_Gouraud_LeftSlope = leftslope(lp - lo, dy);
}

/* Calc_GouraudTableLeftSlopeFPU is poly.asm Calc_GouraudTableLeftSlopeFPU */
static void
Calc_GouraudTableLeftSlopeFPU(Struc_Point *p, Struc_Point *old, U32 dy, S32 *stk)
{
	U32 lo;

	(void)dy;
	lo = ((U32)old->Pt_Light << 8) + 0x8000;
	Fill_CurGouraudMin = (S32)lo;
	stk[1] = (S32)((((U32)p->Pt_Light + 0x80) << 8) - lo);
	CalcGouraudTableFPU(stk);
}

/*
 * Calc_TextureLeftSlope is poly.asm Calc_TextureLeftSlope: U and V on
 * the left edge from old, 8.16, and their slopes down to p.
 */
static void
Calc_TextureLeftSlope(Struc_Point *p, Struc_Point *old, U32 dy, S32 *stk)
{
	(void)stk;
	Fill_MapU_LeftSlope = leftslope((U32)p->Pt_MapU - old->Pt_MapU, dy);
	Fill_CurMapUMin = (S32)((U32)old->Pt_MapU << 8);
	Fill_MapV_LeftSlope = leftslope((U32)p->Pt_MapV - old->Pt_MapV, dy);
	Fill_CurMapVMin = (S32)((U32)old->Pt_MapV << 8);
}

/*
 * Calc_TextureLeftSlopeFPU is poly.asm Calc_TextureLeftSlopeFPU: the
 * same and Fill_LeftSlope on the 387, U's and V's differences on the
 * stack, V's over dx's after its load.
 */
static void
Calc_TextureLeftSlopeFPU(Struc_Point *p, Struc_Point *old, U32 dy, S32 *stk)
{
	U32 vp, vo;

	(void)dy;
	stk[1] = (S32)(((U32)p->Pt_MapU - old->Pt_MapU) << 8);
	vp = (U32)p->Pt_MapV << 8;
	vo = (U32)old->Pt_MapV << 8;
	Fill_CurMapUMin = (S32)((U32)old->Pt_MapU << 8);
	fild32(&stk[0]);
	fild32(&stk[1]);
	fxch(1);
	fmulst(2);
	fxch(1);
	stk[0] = (S32)(vp - vo);
	fmulst(2);
	fxch(1);
	fadd32(&F_1);
	fild32(&stk[0]);
	Fill_CurMapVMin = (S32)vo;
	fxch(1);
	fistp32(&Fill_LeftSlope);
	fmulp(2);
	fistp32(&Fill_MapU_LeftSlope);
	fistp32(&Fill_MapV_LeftSlope);
}

/*
 * Calc_TextureGouraudLeftSlope is poly.asm Calc_TextureGouraudLeftSlope:
 * Calc_GouraudTableLeftSlope's light, then Calc_TextureLeftSlope's U
 * and V.
 */
static void
Calc_TextureGouraudLeftSlope(Struc_Point *p, Struc_Point *old, U32 dy, S32 *stk)
{
	Calc_GouraudTableLeftSlope(p, old, dy, stk);
	Calc_TextureLeftSlope(p, old, dy, stk);
}

/*
 * Calc_TextureGouraudLeftSlopeFPU is poly.asm
 * Calc_TextureGouraudLeftSlopeFPU: Calc_TextureLeftSlopeFPU's slopes and
 * Calc_GouraudTableLeftSlopeFPU's, together on the 387.
 */
static void
Calc_TextureGouraudLeftSlopeFPU(Struc_Point *p, Struc_Point *old, U32 dy, S32 *stk)
{
	U32 vo, lo;
	S32 dv, dg;

	(void)dy;
	stk[1] = (S32)(((U32)p->Pt_MapU - old->Pt_MapU) << 8);
	vo = (U32)old->Pt_MapV << 8;
	dv = (S32)(((U32)p->Pt_MapV << 8) - vo);
	Fill_CurMapUMin = (S32)((U32)old->Pt_MapU << 8);
	Fill_CurMapVMin = (S32)vo;
	lo = ((U32)old->Pt_Light << 8) + 0x8000;
	dg = (S32)((((U32)p->Pt_Light + 0x80) << 8) - lo);
	Fill_CurGouraudMin = (S32)lo;
	fild32(&stk[0]);
	fild32(&stk[1]);
	fxch(1);
	fmulst(2);
	fild32(&dv);
	fild32(&dg);
	fxch(3);
	fmulst(4);
	fxch(2);
	fadd32(&F_1);
	fxch(1);
	fmulst(4);
	fxch(3);
	fmulp(4);
	fistp32(&Fill_LeftSlope);
	fistp32(&Fill_MapU_LeftSlope);
	fistp32(&Fill_MapV_LeftSlope);
	fistp32(&Fill_Gouraud_LeftSlope);
}

/*
 * Calc_TextureZLeftSlope is poly.asm Calc_TextureZLeftSlope: U and V
 * over Z and W on the left edge from old, and their slopes down to p.
 */
static void
Calc_TextureZLeftSlope(Struc_Point *p, Struc_Point *old, U32 dy, S32 *stk)
{
	U32 uo, vo;

	(void)stk;
	uo = overw(old->Pt_MapU, old);
	Fill_MapU_LeftSlope = leftslopez(overw(p->Pt_MapU, p) - uo, dy);
	Fill_CurMapUMin = (S32)uo;
	vo = overw(old->Pt_MapV, old);
	Fill_MapV_LeftSlope = leftslopez(overw(p->Pt_MapV, p) - vo, dy);
	Fill_CurMapVMin = (S32)vo;
	Fill_W_LeftSlope = leftslopez(p->Pt_W - old->Pt_W, dy);
	Fill_CurWMin = (S32)old->Pt_W;
}

/*
 * The tail of Calc_TextureZLeftSlopeFPU, Calc_TextureZGouraudLeftSlopeFPU
 * and Calc_TextureZLeftSlopeZBufFPU: Fill_LeftSlope, and the slopes and
 * the starts of U and V over Z and of W, on the 387, which holds old's
 * W and U, dx and 1/dy, p's U up, old's V vo, p's V vp and W wp.
 */
static void
tzleftfpu(S32 up, S32 vo, S32 vp, S32 wp)
{
	fxch(2);
	fmulst(3);
	fxch(1);
	fmulst(2);
	fxch(1);
	fadd32(&F_1);
	fild32(&up);
	fild32(&wp);
	fxch(2);
	fistp32(&Fill_LeftSlope);
	fmulst(1);
	fild32(&vo);
	fild32(&vp);
	fxch(1);
	fmulst(5);
	fxch(1);
	fmulst(3);
	fxch(4);
	fsubsti(2);
	fxch(6);
	fmul32(&FInv_256);
	fxch(3);
	fsubrp(5);
	fxch(1);
	fmulst(2);
	fxch(1);
	fsubsti(3);
	fmul32(&FInv_256);
	fxch(3);
	fmulst(2);
	fxch(5);
	fmul32(&FInv_256);
	fxch(3);
	fistp32(&Fill_CurMapVMin);
	fistp32(&Fill_MapU_LeftSlope);
	fmulp(2);
	fistp32(&Fill_CurMapUMin);
	fmul32(&F_256);
	fxch(1);
	fistp32(&Fill_MapV_LeftSlope);
	fistp32(&Fill_W_LeftSlope);
}

/*
 * Calc_TextureZLeftSlopeFPU is poly.asm Calc_TextureZLeftSlopeFPU: the
 * same and Fill_LeftSlope on the 387, U and V over Z 256 times smaller,
 * W's slope 256 times, old's U on the stack.
 */
static void
Calc_TextureZLeftSlopeFPU(Struc_Point *p, Struc_Point *old, U32 dy, S32 *stk)
{
	S32 up, vo, vp, wo, wp;

	(void)dy;
	stk[1] = old->Pt_MapU;
	up = p->Pt_MapU;
	vo = old->Pt_MapV;
	vp = p->Pt_MapV;
	Fill_CurWMin = (S32)old->Pt_W;
	wo = (S32)old->Pt_W;
	wp = (S32)p->Pt_W;
	fild32(&stk[0]);
	fild32(&stk[1]);
	fild32(&wo);
	tzleftfpu(up, vo, vp, wp);
}

/*
 * Calc_TextureZGouraudLeftSlope is poly.asm Calc_TextureZGouraudLeftSlope:
 * Calc_GouraudTableLeftSlope's light, then Calc_TextureZLeftSlope's U, V
 * and W.
 */
static void
Calc_TextureZGouraudLeftSlope(Struc_Point *p, Struc_Point *old, U32 dy, S32 *stk)
{
	Calc_GouraudTableLeftSlope(p, old, dy, stk);
	Calc_TextureZLeftSlope(p, old, dy, stk);
}

/*
 * Calc_TextureZGouraudLeftSlopeFPU is poly.asm
 * Calc_TextureZGouraudLeftSlopeFPU: the light's slope as
 * Calc_GouraudTableLeftSlopeFPU's, then Calc_TextureZLeftSlopeFPU's, on
 * the 387 together.
 */
static void
Calc_TextureZGouraudLeftSlopeFPU(Struc_Point *p, Struc_Point *old, U32 dy, S32 *stk)
{
	S32 up, vo, vp, wo, wp, dl;
	U32 lo;

	(void)dy;
	stk[1] = old->Pt_MapU;
	up = p->Pt_MapU;
	vo = old->Pt_MapV;
	vp = p->Pt_MapV;
	Fill_CurWMin = (S32)old->Pt_W;
	lo = ((U32)old->Pt_Light << 8) + 0x8000;
	dl = (S32)((((U32)p->Pt_Light + 0x80) << 8) - lo);
	Fill_CurGouraudMin = (S32)lo;
	wo = (S32)old->Pt_W;
	wp = (S32)p->Pt_W;
	fild32(&dl);
	fild32(&stk[1]);
	fild32(&stk[0]);
	fxch(2);
	fmulst(3);
	fild32(&wo);
	fxch(1);
	fistp32(&Fill_Gouraud_LeftSlope);
	tzleftfpu(up, vo, vp, wp);
}

/*
 * Calc_TextureZLeftSlopeZBuf is poly.asm Calc_TextureZLeftSlopeZBuf:
 * Calc_TextureZLeftSlope's U and V, Z over Z and its slope as theirs,
 * then W.
 */
static void
Calc_TextureZLeftSlopeZBuf(Struc_Point *p, Struc_Point *old, U32 dy, S32 *stk)
{
	U32 uo, vo, zo;

	(void)stk;
	uo = overw(old->Pt_MapU, old);
	Fill_MapU_LeftSlope = leftslopez(overw(p->Pt_MapU, p) - uo, dy);
	Fill_CurMapUMin = (S32)uo;
	vo = overw(old->Pt_MapV, old);
	Fill_MapV_LeftSlope = leftslopez(overw(p->Pt_MapV, p) - vo, dy);
	Fill_CurMapVMin = (S32)vo;
	zo = overw(old->Pt_ZO, old);
	Fill_ZBuf_LeftSlope = leftslopez(overw(p->Pt_ZO, p) - zo, dy);
	Fill_CurZBufMin = (S32)zo;
	Fill_W_LeftSlope = leftslopez(p->Pt_W - old->Pt_W, dy);
	Fill_CurWMin = (S32)old->Pt_W;
}

/*
 * Calc_TextureZLeftSlopeZBufFPU is poly.asm
 * Calc_TextureZLeftSlopeZBufFPU: Z over Z and its slope on the 387, Z
 * times W 256 times smaller, then Calc_TextureZLeftSlopeFPU's.
 */
static void
Calc_TextureZLeftSlopeZBufFPU(Struc_Point *p, Struc_Point *old, U32 dy, S32 *stk)
{
	S32 up, vo, vp, zo, zp, wo, wp;

	(void)dy;
	stk[1] = old->Pt_MapU;
	up = p->Pt_MapU;
	vo = old->Pt_MapV;
	vp = p->Pt_MapV;
	Fill_CurWMin = (S32)old->Pt_W;
	zo = old->Pt_ZO;
	zp = p->Pt_ZO;
	wo = (S32)old->Pt_W;
	wp = (S32)p->Pt_W;
	fild32(&zo);
	fild32(&zp);
	fild32(&wo);
	fild32(&wp);
	fxch(1);
	fmulp(3);
	fmulp(1);
	fmul32(&FInv_256);
	fxch(1);
	fmul32(&FInv_256);
	fist32(&Fill_CurZBufMin);
	fsubp(1);
	fmulst(1);
	fistp32(&Fill_ZBuf_LeftSlope);
	fild32(&stk[0]);
	fild32(&stk[1]);
	fild32(&wo);
	tzleftfpu(up, vo, vp, wp);
}

/*
 * Calc_ZBufLeftSlope is poly.asm Calc_ZBufLeftSlope: Z on the left edge
 * from old, 24.8, and its slope down to p.
 */
static void
Calc_ZBufLeftSlope(Struc_Point *p, Struc_Point *old, U32 dy)
{
	Fill_ZBuf_LeftSlope = leftslope(ptzo(p) - ptzo(old), dy);
	Fill_CurZBufMin = (S32)(ptzo(old) << 8);
}

/* Calc_ZBufLeftSlopeFPU is poly.asm Calc_ZBufLeftSlopeFPU: the same on the 387, dy's long on the stack now Z's */
static void
Calc_ZBufLeftSlopeFPU(Struc_Point *p, Struc_Point *old, S32 *stk)
{
	Fill_CurZBufMin = (S32)(ptzo(old) << 8);
	stk[1] = (S32)((ptzo(p) << 8) - (ptzo(old) << 8));
	fild32(&stk[1]);
	fmulst(1);
	fistp32(&Fill_ZBuf_LeftSlope);
}

/* Calc_LeftSlopeZBuffer is poly.asm Calc_LeftSlopeZBuffer: Z's slope, then the type's */
static void
Calc_LeftSlopeZBuffer(Struc_Point *p, Struc_Point *old, U32 dy, S32 *stk)
{
	Calc_ZBufLeftSlope(p, old, dy);
	Jmp_LeftSlope[Fill_Type](p, old, dy, stk);
}

/* Calc_LeftSlopeZBufferFPU is poly.asm Calc_LeftSlopeZBufferFPU */
static void
Calc_LeftSlopeZBufferFPU(Struc_Point *p, Struc_Point *old, U32 dy, S32 *stk)
{
	Calc_ZBufLeftSlopeFPU(p, old, stk);
	Jmp_LeftSlopeFPU[Fill_Type](p, old, dy, stk);
}

/* Calc_LeftSlopeZBufferFlag is poly.asm Calc_LeftSlopeZBufferFlag: Z's slope, then the flat types' */
static void
Calc_LeftSlopeZBufferFlag(Struc_Point *p, Struc_Point *old, U32 dy, S32 *stk)
{
	Calc_ZBufLeftSlope(p, old, dy);
	Jmp_LeftSlope[0](p, old, dy, stk);
}

/* Calc_LeftSlopeZBufferFlagFPU is poly.asm Calc_LeftSlopeZBufferFlagFPU */
static void
Calc_LeftSlopeZBufferFlagFPU(Struc_Point *p, Struc_Point *old, U32 dy, S32 *stk)
{
	Calc_ZBufLeftSlopeFPU(p, old, stk);
	Jmp_LeftSlopeFPU[0](p, old, dy, stk);
}
