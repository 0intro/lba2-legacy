#include <stdint.h>
#include <system/adeline.h>
#include <polygon/poly.h>
#include <polygon/filler.h>

/*
 * poly_jmp.asm's entries of the polygons' types: each sets the type's
 * filler, what clipping interpolates and the color as its filler takes
 * it, then goes to Fill_PolyClip with the polygon's points.
 */

static FUNC_FILL_TYPE	Jmp_Solid, Jmp_Transparent, Jmp_Trame, Jmp_SolidFog, Jmp_TrameFog;
static FUNC_FILL_TYPE	Jmp_SolidZBuf, Jmp_TransparentZBuf, Jmp_TrameZBuf, Jmp_SolidFogZBuf, Jmp_TrameFogZBuf;
static FUNC_FILL_TYPE	Jmp_SolidNZW, Jmp_TransparentNZW, Jmp_TrameNZW, Jmp_SolidFogNZW, Jmp_TrameFogNZW;
static FUNC_FILL_TYPE	Jmp_FlagZBuffer;
static FUNC_FILL_TYPE	Jmp_Gouraud, Jmp_Dither, Jmp_GouraudTable, Jmp_DitherTable, Jmp_GouraudFog, Jmp_DitherFog;
static FUNC_FILL_TYPE	Jmp_GouraudZBuf, Jmp_DitherZBuf, Jmp_GouraudTableZBuf, Jmp_DitherTableZBuf;
static FUNC_FILL_TYPE	Jmp_GouraudFogZBuf, Jmp_DitherFogZBuf;
static FUNC_FILL_TYPE	Jmp_GouraudNZW, Jmp_DitherNZW, Jmp_GouraudTableNZW, Jmp_DitherTableNZW;
static FUNC_FILL_TYPE	Jmp_GouraudFogNZW, Jmp_DitherFogNZW;
static FUNC_FILL_TYPE	Jmp_Texture, Jmp_TextureFlat, Jmp_TextureChromaKey, Jmp_TextureFlatChromaKey;
static FUNC_FILL_TYPE	Jmp_TextureFog, Jmp_TextureChromaKeyFog;
static FUNC_FILL_TYPE	Jmp_TextureZBuf, Jmp_TextureChromaKeyZBuf, Jmp_TextureFlatZBuf, Jmp_TextureFlatChromaKeyZBuf;
static FUNC_FILL_TYPE	Jmp_TextureFogZBuf, Jmp_TextureChromaKeyFogZBuf;
static FUNC_FILL_TYPE	Jmp_TextureNZW, Jmp_TextureChromaKeyNZW, Jmp_TextureFlatNZW, Jmp_TextureFlatChromaKeyNZW;
static FUNC_FILL_TYPE	Jmp_TextureFogNZW, Jmp_TextureChromaKeyFogNZW;
static FUNC_FILL_TYPE	Jmp_GouraudTexture, Jmp_DitherTexture, Jmp_GouraudTextureChromaKey, Jmp_DitherTextureChromaKey;
static FUNC_FILL_TYPE	Jmp_GouraudTextureZBuf, Jmp_GouraudTextureChromaKeyZBuf;
static FUNC_FILL_TYPE	Jmp_GouraudTextureNZW, Jmp_GouraudTextureChromaKeyNZW;
static FUNC_FILL_TYPE	Jmp_TextureZ, Jmp_TextureZFlat, Jmp_TextureZChromaKey, Jmp_TextureZFlatChromaKey;
static FUNC_FILL_TYPE	Jmp_TextureZFog, Jmp_TextureZChromaKeyFog;
static FUNC_FILL_TYPE	Jmp_TextureZZBuf, Jmp_TextureZFlatZBuf, Jmp_TextureZChromaKeyZBuf, Jmp_TextureZFlatChromaKeyZBuf;
static FUNC_FILL_TYPE	Jmp_TextureZFogZBuf, Jmp_TextureZChromaKeyFogZBuf;
static FUNC_FILL_TYPE	Jmp_TextureZNZW, Jmp_TextureZFlatNZW, Jmp_TextureZChromaKeyNZW, Jmp_TextureZFlatChromaKeyNZW;
static FUNC_FILL_TYPE	Jmp_TextureZFogNZW, Jmp_TextureZChromaKeyFogNZW;
static FUNC_FILL_TYPE	Jmp_TextureZGouraud, Jmp_TextureZGouraudChromaKey, Jmp_TextureZGouraudZBuf;
static FUNC_FILL_TYPE	Jmp_TextureZGouraudChromaKeyZBuf, Jmp_TextureZGouraudNZW, Jmp_TextureZGouraudChromaKeyNZW;
static FUNC_FILL_TYPE	Jmp_TextureZFogSmooth, Jmp_TextureZFogSmoothZBuf, Jmp_TextureZFogSmoothNZW;

/* the types, POLY_SOLID to POLY_FLAG_ZBUFFER, of the polygons */
FUNC_FILL_TYPE	*Fill_N_Table_Jumps[26] = {
	Jmp_Solid, Jmp_Solid, Jmp_Transparent, Jmp_Trame,
	Jmp_Gouraud, Jmp_Dither, Jmp_GouraudTable, Jmp_DitherTable,
	Jmp_Texture, Jmp_TextureFlat, Jmp_GouraudTexture, Jmp_DitherTexture,
	Jmp_TextureChromaKey, Jmp_TextureFlatChromaKey, Jmp_GouraudTextureChromaKey, Jmp_DitherTextureChromaKey,
	Jmp_TextureZ, Jmp_TextureZFlat, Jmp_TextureZGouraud, Jmp_TextureZGouraud,
	Jmp_TextureZChromaKey, Jmp_TextureZFlatChromaKey, Jmp_TextureZGouraudChromaKey, Jmp_TextureZGouraudChromaKey,
	Jmp_TextureZFogSmooth, Jmp_FlagZBuffer,
};

/* in the fog */
FUNC_FILL_TYPE	*Fill_Fog_Table_Jumps[26] = {
	Jmp_SolidFog, Jmp_SolidFog, Jmp_Transparent, Jmp_TrameFog,
	Jmp_GouraudFog, Jmp_DitherFog, Jmp_GouraudTable, Jmp_DitherTable,
	Jmp_TextureFog, Jmp_TextureFlat, Jmp_GouraudTexture, Jmp_DitherTexture,
	Jmp_TextureChromaKeyFog, Jmp_TextureFlatChromaKey, Jmp_GouraudTextureChromaKey, Jmp_DitherTextureChromaKey,
	Jmp_TextureZFog, Jmp_TextureZFlat, Jmp_TextureZGouraud, Jmp_TextureZGouraud,
	Jmp_TextureZChromaKeyFog, Jmp_TextureZFlatChromaKey, Jmp_TextureZGouraudChromaKey, Jmp_TextureZGouraudChromaKey,
	Jmp_TextureZFogSmooth, Jmp_FlagZBuffer,
};

/* in the Z buffer */
FUNC_FILL_TYPE	*Fill_ZBuf_Table_Jumps[26] = {
	Jmp_SolidZBuf, Jmp_SolidZBuf, Jmp_TransparentZBuf, Jmp_TrameZBuf,
	Jmp_GouraudZBuf, Jmp_DitherZBuf, Jmp_GouraudTableZBuf, Jmp_DitherTableZBuf,
	Jmp_TextureZBuf, Jmp_TextureFlatZBuf, Jmp_GouraudTextureZBuf, Jmp_GouraudTextureZBuf,
	Jmp_TextureChromaKeyZBuf, Jmp_TextureFlatChromaKeyZBuf, Jmp_GouraudTextureChromaKeyZBuf, Jmp_GouraudTextureChromaKeyZBuf,
	Jmp_TextureZZBuf, Jmp_TextureZFlatZBuf, Jmp_TextureZGouraudZBuf, Jmp_TextureZGouraudZBuf,
	Jmp_TextureZChromaKeyZBuf, Jmp_TextureZFlatChromaKeyZBuf, Jmp_TextureZGouraudChromaKeyZBuf, Jmp_TextureZGouraudChromaKeyZBuf,
	Jmp_TextureZFogSmoothZBuf, Jmp_FlagZBuffer,
};

/* in the Z buffer and the fog */
FUNC_FILL_TYPE	*Fill_FogZBuf_Table_Jumps[26] = {
	Jmp_SolidFogZBuf, Jmp_SolidFogZBuf, Jmp_TransparentZBuf, Jmp_TrameFogZBuf,
	Jmp_GouraudFogZBuf, Jmp_DitherFogZBuf, Jmp_GouraudTableZBuf, Jmp_DitherTableZBuf,
	Jmp_TextureFogZBuf, Jmp_TextureFlatZBuf, Jmp_GouraudTextureZBuf, Jmp_GouraudTextureZBuf,
	Jmp_TextureChromaKeyFogZBuf, Jmp_TextureFlatChromaKeyZBuf, Jmp_GouraudTextureChromaKeyZBuf, Jmp_GouraudTextureChromaKeyZBuf,
	Jmp_TextureZFogZBuf, Jmp_TextureZFlatZBuf, Jmp_TextureZGouraudZBuf, Jmp_TextureZGouraudZBuf,
	Jmp_TextureZChromaKeyFogZBuf, Jmp_TextureZFlatChromaKeyZBuf, Jmp_TextureZGouraudChromaKeyZBuf, Jmp_TextureZGouraudChromaKeyZBuf,
	Jmp_TextureZFogSmoothZBuf, Jmp_FlagZBuffer,
};

/* in the Z buffer, which they leave as it is */
FUNC_FILL_TYPE	*Fill_NZW_Table_Jumps[26] = {
	Jmp_SolidNZW, Jmp_SolidNZW, Jmp_TransparentNZW, Jmp_TrameNZW,
	Jmp_GouraudNZW, Jmp_DitherNZW, Jmp_GouraudTableNZW, Jmp_DitherTableNZW,
	Jmp_TextureNZW, Jmp_TextureFlatNZW, Jmp_GouraudTextureNZW, Jmp_GouraudTextureNZW,
	Jmp_TextureChromaKeyNZW, Jmp_TextureFlatChromaKeyNZW, Jmp_GouraudTextureChromaKeyNZW, Jmp_GouraudTextureChromaKeyNZW,
	Jmp_TextureZNZW, Jmp_TextureZFlatNZW, Jmp_TextureZGouraudNZW, Jmp_TextureZGouraudNZW,
	Jmp_TextureZChromaKeyNZW, Jmp_TextureZFlatChromaKeyNZW, Jmp_TextureZGouraudChromaKeyNZW, Jmp_TextureZGouraudChromaKeyNZW,
	Jmp_TextureZFogSmoothNZW, Jmp_FlagZBuffer,
};

/* and in the fog */
FUNC_FILL_TYPE	*Fill_FogNZW_Table_Jumps[26] = {
	Jmp_SolidFogNZW, Jmp_SolidFogNZW, Jmp_TransparentNZW, Jmp_TrameFogNZW,
	Jmp_GouraudFogNZW, Jmp_DitherFogNZW, Jmp_GouraudTableNZW, Jmp_DitherTableNZW,
	Jmp_TextureFogNZW, Jmp_TextureFlatNZW, Jmp_GouraudTextureNZW, Jmp_GouraudTextureNZW,
	Jmp_TextureChromaKeyFogNZW, Jmp_TextureFlatChromaKeyNZW, Jmp_GouraudTextureChromaKeyNZW, Jmp_GouraudTextureChromaKeyNZW,
	Jmp_TextureZFogNZW, Jmp_TextureZFlatNZW, Jmp_TextureZGouraudNZW, Jmp_TextureZGouraudNZW,
	Jmp_TextureZChromaKeyFogNZW, Jmp_TextureZFlatChromaKeyNZW, Jmp_TextureZGouraudChromaKeyNZW, Jmp_TextureZGouraudChromaKeyNZW,
	Jmp_TextureZFogSmoothNZW, Jmp_FlagZBuffer,
};

/* Jmp_Solid is poly_jmp.asm Jmp_Solid: the color in both bytes of Fill_Color's word */
static S32
Jmp_Solid(U32 color, S32 Nb_Points, Struc_Point *Ptr_Points)
{
	Fill_Filler = Filler_Flat;
	Fill_ClipFlag = CLIP_FLAT;
	Fill_Color = color | color<<8;
	return Fill_PolyClip(Nb_Points, Ptr_Points);
}

/* Jmp_Transparent is poly_jmp.asm Jmp_Transparent: the color's high nibble */
static S32
Jmp_Transparent(U32 color, S32 Nb_Points, Struc_Point *Ptr_Points)
{
	Fill_Filler = Filler_Transparent;
	Fill_ClipFlag = CLIP_FLAT;
	Fill_Color = color & 0xf0;
	return Fill_PolyClip(Nb_Points, Ptr_Points);
}

/* Jmp_Trame is poly_jmp.asm Jmp_Trame */
static S32
Jmp_Trame(U32 color, S32 Nb_Points, Struc_Point *Ptr_Points)
{
	Fill_Color = color;
	Fill_Filler = Filler_Trame;
	Fill_ClipFlag = CLIP_FLAT;
	Fill_Trame_Parity = 0;
	return Fill_PolyClip(Nb_Points, Ptr_Points);
}

/* Jmp_SolidFog is poly_jmp.asm Jmp_SolidFog: Jmp_Solid's, the color through Fill_Logical_Palette */
static S32
Jmp_SolidFog(U32 color, S32 Nb_Points, Struc_Point *Ptr_Points)
{
	color = Fill_Logical_Palette[color];
	Fill_Filler = Filler_Flat;
	Fill_ClipFlag = CLIP_FLAT;
	Fill_Color = color | color<<8;
	return Fill_PolyClip(Nb_Points, Ptr_Points);
}

/* Jmp_TrameFog is poly_jmp.asm Jmp_TrameFog */
static S32
Jmp_TrameFog(U32 color, S32 Nb_Points, Struc_Point *Ptr_Points)
{
	color = Fill_Logical_Palette[color];
	Fill_Color = color;
	Fill_Filler = Filler_Trame;
	Fill_ClipFlag = CLIP_FLAT;
	Fill_Trame_Parity = 0;
	return Fill_PolyClip(Nb_Points, Ptr_Points);
}

/* Jmp_SolidZBuf is poly_jmp.asm Jmp_SolidZBuf */
static S32
Jmp_SolidZBuf(U32 color, S32 Nb_Points, Struc_Point *Ptr_Points)
{
	Fill_Filler = Filler_FlatZBuf;
	Fill_ClipFlag = CLIP_FLAT + CLIP_ZBUFFER;
	Fill_Color = color | color<<8;
	return Fill_PolyClip(Nb_Points, Ptr_Points);
}

/* Jmp_TransparentZBuf is poly_jmp.asm Jmp_TransparentZBuf */
static S32
Jmp_TransparentZBuf(U32 color, S32 Nb_Points, Struc_Point *Ptr_Points)
{
	Fill_Filler = Filler_TransparentZBuf;
	Fill_Color = color & 0xf0;
	Fill_ClipFlag = CLIP_FLAT + CLIP_ZBUFFER;
	return Fill_PolyClip(Nb_Points, Ptr_Points);
}

/* Jmp_TrameZBuf is poly_jmp.asm Jmp_TrameZBuf */
static S32
Jmp_TrameZBuf(U32 color, S32 Nb_Points, Struc_Point *Ptr_Points)
{
	Fill_Color = color;
	Fill_Filler = Filler_TrameZBuf;
	Fill_Trame_Parity = 0;
	Fill_ClipFlag = CLIP_FLAT + CLIP_ZBUFFER;
	return Fill_PolyClip(Nb_Points, Ptr_Points);
}

/* Jmp_SolidFogZBuf is poly_jmp.asm Jmp_SolidFogZBuf */
static S32
Jmp_SolidFogZBuf(U32 color, S32 Nb_Points, Struc_Point *Ptr_Points)
{
	color = Fill_Logical_Palette[color];
	Fill_Filler = Filler_FlatZBuf;
	Fill_ClipFlag = CLIP_FLAT + CLIP_ZBUFFER;
	Fill_Color = color | color<<8;
	return Fill_PolyClip(Nb_Points, Ptr_Points);
}

/* Jmp_TrameFogZBuf is poly_jmp.asm Jmp_TrameFogZBuf */
static S32
Jmp_TrameFogZBuf(U32 color, S32 Nb_Points, Struc_Point *Ptr_Points)
{
	/*
	 * FIXED: LBA2.DOS and LBA2.EXE take Fill_Logical_Palette's first
	 * entry, whatever the polygon's color, here and in Jmp_TrameFogNZW.
	 * The assembly and the C take its color's entry, as Jmp_TrameFog
	 * does.
	 */
	color = (color & ~0xffu) | Fill_Logical_Palette[color];
	Fill_Filler = Filler_TrameZBuf;
	Fill_Trame_Parity = 0;
	Fill_Color = color;
	Fill_ClipFlag = CLIP_FLAT + CLIP_ZBUFFER;
	return Fill_PolyClip(Nb_Points, Ptr_Points);
}

/* Jmp_SolidNZW is poly_jmp.asm Jmp_SolidNZW */
static S32
Jmp_SolidNZW(U32 color, S32 Nb_Points, Struc_Point *Ptr_Points)
{
	Fill_Filler = Filler_FlatNZW;
	Fill_ClipFlag = CLIP_FLAT + CLIP_ZBUFFER;
	Fill_Color = color | color<<8;
	return Fill_PolyClip(Nb_Points, Ptr_Points);
}

/* Jmp_TransparentNZW is poly_jmp.asm Jmp_TransparentNZW */
static S32
Jmp_TransparentNZW(U32 color, S32 Nb_Points, Struc_Point *Ptr_Points)
{
	Fill_Filler = Filler_TransparentNZW;
	Fill_Color = color & 0xf0;
	Fill_ClipFlag = CLIP_FLAT + CLIP_ZBUFFER;
	return Fill_PolyClip(Nb_Points, Ptr_Points);
}

/* Jmp_TrameNZW is poly_jmp.asm Jmp_TrameNZW */
static S32
Jmp_TrameNZW(U32 color, S32 Nb_Points, Struc_Point *Ptr_Points)
{
	Fill_Color = color;
	Fill_Filler = Filler_TrameNZW;
	Fill_Trame_Parity = 0;
	Fill_ClipFlag = CLIP_FLAT + CLIP_ZBUFFER;
	return Fill_PolyClip(Nb_Points, Ptr_Points);
}

/* Jmp_SolidFogNZW is poly_jmp.asm Jmp_SolidFogNZW */
static S32
Jmp_SolidFogNZW(U32 color, S32 Nb_Points, Struc_Point *Ptr_Points)
{
	color = Fill_Logical_Palette[color];
	Fill_Filler = Filler_FlatNZW;
	Fill_ClipFlag = CLIP_FLAT + CLIP_ZBUFFER;
	Fill_Color = color | color<<8;
	return Fill_PolyClip(Nb_Points, Ptr_Points);
}

/* Jmp_TrameFogNZW is poly_jmp.asm Jmp_TrameFogNZW */
static S32
Jmp_TrameFogNZW(U32 color, S32 Nb_Points, Struc_Point *Ptr_Points)
{
	color = (color & ~0xffu) | Fill_Logical_Palette[color];
	Fill_Filler = Filler_TrameNZW;
	Fill_Trame_Parity = 0;
	Fill_Color = color;
	Fill_ClipFlag = CLIP_FLAT + CLIP_ZBUFFER;
	return Fill_PolyClip(Nb_Points, Ptr_Points);
}

/* Jmp_Gouraud is poly_jmp.asm Jmp_Gouraud: the color's index in the high word, 8.16 */
static S32
Jmp_Gouraud(U32 color, S32 Nb_Points, Struc_Point *Ptr_Points)
{
	Fill_Filler = Filler_Gouraud;
	Fill_ClipFlag = CLIP_FLAT + CLIP_LIGHT;
	Fill_Color = color << 16;
	return Fill_PolyClip(Nb_Points, Ptr_Points);
}

/* Jmp_Dither is poly_jmp.asm Jmp_Dither: the color's index in the high word, 8.16 */
static S32
Jmp_Dither(U32 color, S32 Nb_Points, Struc_Point *Ptr_Points)
{
	Fill_Filler = Filler_Dither;
	Fill_ClipFlag = CLIP_FLAT + CLIP_LIGHT;
	Fill_Color = color << 16;
	return Fill_PolyClip(Nb_Points, Ptr_Points);
}

/* Jmp_GouraudTable is poly_jmp.asm Jmp_GouraudTable: the CLUT's line of the color */
static S32
Jmp_GouraudTable(U32 color, S32 Nb_Points, Struc_Point *Ptr_Points)
{
	Fill_Filler = Filler_GouraudTable;
	Fill_ClipFlag = CLIP_FLAT + CLIP_LIGHT;
	Fill_Color = (uintptr_t)(PtrCLUTGouraud + color);
	return Fill_PolyClip(Nb_Points, Ptr_Points);
}

/* Jmp_DitherTable is poly_jmp.asm Jmp_DitherTable: the CLUT's line of the color */
static S32
Jmp_DitherTable(U32 color, S32 Nb_Points, Struc_Point *Ptr_Points)
{
	Fill_Filler = Filler_DitherTable;
	Fill_ClipFlag = CLIP_FLAT + CLIP_LIGHT;
	Fill_Color = (uintptr_t)(PtrCLUTGouraud + color);
	return Fill_PolyClip(Nb_Points, Ptr_Points);
}

/* Jmp_GouraudFog is poly_jmp.asm Jmp_GouraudFog: the color's index in the high word, 8.16 */
static S32
Jmp_GouraudFog(U32 color, S32 Nb_Points, Struc_Point *Ptr_Points)
{
	Fill_Filler = Filler_GouraudFog;
	Fill_ClipFlag = CLIP_FLAT + CLIP_LIGHT;
	Fill_Color = color << 16;
	return Fill_PolyClip(Nb_Points, Ptr_Points);
}

/* Jmp_DitherFog is poly_jmp.asm Jmp_DitherFog: the color's index in the high word, 8.16 */
static S32
Jmp_DitherFog(U32 color, S32 Nb_Points, Struc_Point *Ptr_Points)
{
	Fill_Filler = Filler_DitherFog;
	Fill_ClipFlag = CLIP_FLAT + CLIP_LIGHT;
	Fill_Color = color << 16;
	return Fill_PolyClip(Nb_Points, Ptr_Points);
}

/* Jmp_GouraudZBuf is poly_jmp.asm Jmp_GouraudZBuf: the color's index in the high word, 8.16 */
static S32
Jmp_GouraudZBuf(U32 color, S32 Nb_Points, Struc_Point *Ptr_Points)
{
	Fill_Filler = Filler_GouraudZBuf;
	Fill_ClipFlag = CLIP_FLAT + CLIP_LIGHT + CLIP_ZBUFFER;
	Fill_Color = color << 16;
	return Fill_PolyClip(Nb_Points, Ptr_Points);
}

/* Jmp_DitherZBuf is poly_jmp.asm Jmp_DitherZBuf: the color's index in the high word, 8.16 */
static S32
Jmp_DitherZBuf(U32 color, S32 Nb_Points, Struc_Point *Ptr_Points)
{
	Fill_Filler = Filler_DitherZBuf;
	Fill_ClipFlag = CLIP_FLAT + CLIP_LIGHT + CLIP_ZBUFFER;
	Fill_Color = color << 16;
	return Fill_PolyClip(Nb_Points, Ptr_Points);
}

/* Jmp_GouraudTableZBuf is poly_jmp.asm Jmp_GouraudTableZBuf: the CLUT's line of the color */
static S32
Jmp_GouraudTableZBuf(U32 color, S32 Nb_Points, Struc_Point *Ptr_Points)
{
	Fill_Filler = Filler_GouraudTableZBuf;
	Fill_ClipFlag = CLIP_FLAT + CLIP_LIGHT + CLIP_ZBUFFER;
	Fill_Color = (uintptr_t)(PtrCLUTGouraud + color);
	return Fill_PolyClip(Nb_Points, Ptr_Points);
}

/* Jmp_DitherTableZBuf is poly_jmp.asm Jmp_DitherTableZBuf: the CLUT's line of the color */
static S32
Jmp_DitherTableZBuf(U32 color, S32 Nb_Points, Struc_Point *Ptr_Points)
{
	Fill_Filler = Filler_DitherTableZBuf;
	Fill_ClipFlag = CLIP_FLAT + CLIP_LIGHT + CLIP_ZBUFFER;
	Fill_Color = (uintptr_t)(PtrCLUTGouraud + color);
	return Fill_PolyClip(Nb_Points, Ptr_Points);
}

/* Jmp_GouraudFogZBuf is poly_jmp.asm Jmp_GouraudFogZBuf: the color's index in the high word, 8.16 */
static S32
Jmp_GouraudFogZBuf(U32 color, S32 Nb_Points, Struc_Point *Ptr_Points)
{
	Fill_Filler = Filler_GouraudFogZBuf;
	Fill_ClipFlag = CLIP_FLAT + CLIP_LIGHT + CLIP_ZBUFFER;
	Fill_Color = color << 16;
	return Fill_PolyClip(Nb_Points, Ptr_Points);
}

/* Jmp_DitherFogZBuf is poly_jmp.asm Jmp_DitherFogZBuf: the color's index in the high word, 8.16 */
static S32
Jmp_DitherFogZBuf(U32 color, S32 Nb_Points, Struc_Point *Ptr_Points)
{
	Fill_Filler = Filler_DitherFogZBuf;
	Fill_ClipFlag = CLIP_FLAT + CLIP_LIGHT + CLIP_ZBUFFER;
	Fill_Color = color << 16;
	return Fill_PolyClip(Nb_Points, Ptr_Points);
}

/* Jmp_GouraudNZW is poly_jmp.asm Jmp_GouraudNZW: the color's index in the high word, 8.16 */
static S32
Jmp_GouraudNZW(U32 color, S32 Nb_Points, Struc_Point *Ptr_Points)
{
	Fill_Filler = Filler_GouraudNZW;
	Fill_ClipFlag = CLIP_FLAT + CLIP_LIGHT + CLIP_ZBUFFER;
	Fill_Color = color << 16;
	return Fill_PolyClip(Nb_Points, Ptr_Points);
}

/* Jmp_DitherNZW is poly_jmp.asm Jmp_DitherNZW: the color's index in the high word, 8.16 */
static S32
Jmp_DitherNZW(U32 color, S32 Nb_Points, Struc_Point *Ptr_Points)
{
	Fill_Filler = Filler_DitherNZW;
	Fill_ClipFlag = CLIP_FLAT + CLIP_LIGHT + CLIP_ZBUFFER;
	Fill_Color = color << 16;
	return Fill_PolyClip(Nb_Points, Ptr_Points);
}

/* Jmp_GouraudTableNZW is poly_jmp.asm Jmp_GouraudTableNZW: the CLUT's line of the color */
static S32
Jmp_GouraudTableNZW(U32 color, S32 Nb_Points, Struc_Point *Ptr_Points)
{
	Fill_Filler = Filler_GouraudTableNZW;
	Fill_ClipFlag = CLIP_FLAT + CLIP_LIGHT + CLIP_ZBUFFER;
	Fill_Color = (uintptr_t)(PtrCLUTGouraud + color);
	return Fill_PolyClip(Nb_Points, Ptr_Points);
}

/* Jmp_DitherTableNZW is poly_jmp.asm Jmp_DitherTableNZW: the CLUT's line of the color */
static S32
Jmp_DitherTableNZW(U32 color, S32 Nb_Points, Struc_Point *Ptr_Points)
{
	Fill_Filler = Filler_DitherTableNZW;
	Fill_ClipFlag = CLIP_FLAT + CLIP_LIGHT + CLIP_ZBUFFER;
	Fill_Color = (uintptr_t)(PtrCLUTGouraud + color);
	return Fill_PolyClip(Nb_Points, Ptr_Points);
}

/* Jmp_GouraudFogNZW is poly_jmp.asm Jmp_GouraudFogNZW: the color's index in the high word, 8.16 */
static S32
Jmp_GouraudFogNZW(U32 color, S32 Nb_Points, Struc_Point *Ptr_Points)
{
	Fill_Filler = Filler_GouraudFogNZW;
	Fill_ClipFlag = CLIP_FLAT + CLIP_LIGHT + CLIP_ZBUFFER;
	Fill_Color = color << 16;
	return Fill_PolyClip(Nb_Points, Ptr_Points);
}

/* Jmp_DitherFogNZW is poly_jmp.asm Jmp_DitherFogNZW: the color's index in the high word, 8.16 */
static S32
Jmp_DitherFogNZW(U32 color, S32 Nb_Points, Struc_Point *Ptr_Points)
{
	Fill_Filler = Filler_DitherFogNZW;
	Fill_ClipFlag = CLIP_FLAT + CLIP_LIGHT + CLIP_ZBUFFER;
	Fill_Color = color << 16;
	return Fill_PolyClip(Nb_Points, Ptr_Points);
}

/* Jmp_Texture is poly_jmp.asm Jmp_Texture: the texture alone */
static S32
Jmp_Texture(U32 color, S32 Nb_Points, Struc_Point *Ptr_Points)
{
	(void)color;
	Fill_Filler = Filler_Texture;
	Fill_ClipFlag = CLIP_FLAT + CLIP_TEXTURE;
	return Fill_PolyClip(Nb_Points, Ptr_Points);
}

/* Jmp_TextureFlat is poly_jmp.asm Jmp_TextureFlat: the color's line of the CLUT */
static S32
Jmp_TextureFlat(U32 color, S32 Nb_Points, Struc_Point *Ptr_Points)
{
	Fill_Color = color << 8;
	Fill_Filler = Filler_TextureFlat;
	Fill_ClipFlag = CLIP_FLAT + CLIP_TEXTURE;
	return Fill_PolyClip(Nb_Points, Ptr_Points);
}

/* Jmp_TextureChromaKey is poly_jmp.asm Jmp_TextureChromaKey: the texture alone */
static S32
Jmp_TextureChromaKey(U32 color, S32 Nb_Points, Struc_Point *Ptr_Points)
{
	(void)color;
	Fill_Filler = Filler_TextureChromaKey;
	Fill_ClipFlag = CLIP_FLAT + CLIP_TEXTURE;
	return Fill_PolyClip(Nb_Points, Ptr_Points);
}

/* Jmp_TextureFlatChromaKey is poly_jmp.asm Jmp_TextureFlatChromaKey: the color's line of the CLUT */
static S32
Jmp_TextureFlatChromaKey(U32 color, S32 Nb_Points, Struc_Point *Ptr_Points)
{
	Fill_Color = color << 8;
	Fill_Filler = Filler_TextureFlatChromaKey;
	Fill_ClipFlag = CLIP_FLAT + CLIP_TEXTURE;
	return Fill_PolyClip(Nb_Points, Ptr_Points);
}

/* Jmp_TextureFog is poly_jmp.asm Jmp_TextureFog: the texture alone */
static S32
Jmp_TextureFog(U32 color, S32 Nb_Points, Struc_Point *Ptr_Points)
{
	(void)color;
	Fill_Filler = Filler_TextureFog;
	Fill_ClipFlag = CLIP_FLAT + CLIP_TEXTURE;
	return Fill_PolyClip(Nb_Points, Ptr_Points);
}

/* Jmp_TextureChromaKeyFog is poly_jmp.asm Jmp_TextureChromaKeyFog: the texture alone */
static S32
Jmp_TextureChromaKeyFog(U32 color, S32 Nb_Points, Struc_Point *Ptr_Points)
{
	(void)color;
	Fill_Filler = Filler_TextureChromaKeyFog;
	Fill_ClipFlag = CLIP_FLAT + CLIP_TEXTURE;
	return Fill_PolyClip(Nb_Points, Ptr_Points);
}

/* Jmp_TextureZBuf is poly_jmp.asm Jmp_TextureZBuf: the texture alone */
static S32
Jmp_TextureZBuf(U32 color, S32 Nb_Points, Struc_Point *Ptr_Points)
{
	(void)color;
	Fill_Filler = Filler_TextureZBuf;
	Fill_ClipFlag = CLIP_FLAT + CLIP_TEXTURE + CLIP_ZBUFFER;
	return Fill_PolyClip(Nb_Points, Ptr_Points);
}

/* Jmp_TextureChromaKeyZBuf is poly_jmp.asm Jmp_TextureChromaKeyZBuf: the texture alone */
static S32
Jmp_TextureChromaKeyZBuf(U32 color, S32 Nb_Points, Struc_Point *Ptr_Points)
{
	(void)color;
	Fill_Filler = Filler_TextureChromaKeyZBuf;
	Fill_ClipFlag = CLIP_FLAT + CLIP_TEXTURE + CLIP_ZBUFFER;
	return Fill_PolyClip(Nb_Points, Ptr_Points);
}

/* Jmp_TextureFlatZBuf is poly_jmp.asm Jmp_TextureFlatZBuf: the color's line of PtrCLUTGouraud */
static S32
Jmp_TextureFlatZBuf(U32 color, S32 Nb_Points, Struc_Point *Ptr_Points)
{
	Fill_Filler = Filler_TextureFlatZBuf;
	Fill_Color = (uintptr_t)(PtrCLUTGouraud + (color << 8));
	Fill_ClipFlag = CLIP_FLAT + CLIP_TEXTURE + CLIP_ZBUFFER;
	return Fill_PolyClip(Nb_Points, Ptr_Points);
}

/* Jmp_TextureFlatChromaKeyZBuf is poly_jmp.asm Jmp_TextureFlatChromaKeyZBuf: the color's line of PtrCLUTGouraud */
static S32
Jmp_TextureFlatChromaKeyZBuf(U32 color, S32 Nb_Points, Struc_Point *Ptr_Points)
{
	Fill_Filler = Filler_TextureFlatChromaKeyZBuf;
	Fill_Color = (uintptr_t)(PtrCLUTGouraud + (color << 8));
	Fill_ClipFlag = CLIP_FLAT + CLIP_TEXTURE + CLIP_ZBUFFER;
	return Fill_PolyClip(Nb_Points, Ptr_Points);
}

/* Jmp_TextureFogZBuf is poly_jmp.asm Jmp_TextureFogZBuf: the texture alone */
static S32
Jmp_TextureFogZBuf(U32 color, S32 Nb_Points, Struc_Point *Ptr_Points)
{
	(void)color;
	Fill_Filler = Filler_TextureFogZBuf;
	Fill_ClipFlag = CLIP_FLAT + CLIP_TEXTURE + CLIP_ZBUFFER;
	return Fill_PolyClip(Nb_Points, Ptr_Points);
}

/* Jmp_TextureChromaKeyFogZBuf is poly_jmp.asm Jmp_TextureChromaKeyFogZBuf: the texture alone */
static S32
Jmp_TextureChromaKeyFogZBuf(U32 color, S32 Nb_Points, Struc_Point *Ptr_Points)
{
	(void)color;
	Fill_Filler = Filler_TextureChromaKeyFogZBuf;
	Fill_ClipFlag = CLIP_FLAT + CLIP_TEXTURE + CLIP_ZBUFFER;
	return Fill_PolyClip(Nb_Points, Ptr_Points);
}

/* Jmp_TextureNZW is poly_jmp.asm Jmp_TextureNZW: the texture alone */
static S32
Jmp_TextureNZW(U32 color, S32 Nb_Points, Struc_Point *Ptr_Points)
{
	(void)color;
	Fill_Filler = Filler_TextureNZW;
	Fill_ClipFlag = CLIP_FLAT + CLIP_TEXTURE + CLIP_ZBUFFER;
	return Fill_PolyClip(Nb_Points, Ptr_Points);
}

/* Jmp_TextureChromaKeyNZW is poly_jmp.asm Jmp_TextureChromaKeyNZW: the texture alone */
static S32
Jmp_TextureChromaKeyNZW(U32 color, S32 Nb_Points, Struc_Point *Ptr_Points)
{
	(void)color;
	Fill_Filler = Filler_TextureChromaKeyNZW;
	Fill_ClipFlag = CLIP_FLAT + CLIP_TEXTURE + CLIP_ZBUFFER;
	return Fill_PolyClip(Nb_Points, Ptr_Points);
}

/* Jmp_TextureFlatNZW is poly_jmp.asm Jmp_TextureFlatNZW: the color's line of PtrCLUTGouraud */
static S32
Jmp_TextureFlatNZW(U32 color, S32 Nb_Points, Struc_Point *Ptr_Points)
{
	Fill_Filler = Filler_TextureFlatNZW;
	Fill_Color = (uintptr_t)(PtrCLUTGouraud + (color << 8));
	Fill_ClipFlag = CLIP_FLAT + CLIP_TEXTURE + CLIP_ZBUFFER;
	return Fill_PolyClip(Nb_Points, Ptr_Points);
}

/* Jmp_TextureFlatChromaKeyNZW is poly_jmp.asm Jmp_TextureFlatChromaKeyNZW: the color's line of PtrCLUTGouraud */
static S32
Jmp_TextureFlatChromaKeyNZW(U32 color, S32 Nb_Points, Struc_Point *Ptr_Points)
{
	Fill_Filler = Filler_TextureFlatChromaKeyNZW;
	Fill_Color = (uintptr_t)(PtrCLUTGouraud + (color << 8));
	Fill_ClipFlag = CLIP_FLAT + CLIP_TEXTURE + CLIP_ZBUFFER;
	return Fill_PolyClip(Nb_Points, Ptr_Points);
}

/* Jmp_TextureFogNZW is poly_jmp.asm Jmp_TextureFogNZW: the texture alone */
static S32
Jmp_TextureFogNZW(U32 color, S32 Nb_Points, Struc_Point *Ptr_Points)
{
	(void)color;
	Fill_Filler = Filler_TextureFogNZW;
	Fill_ClipFlag = CLIP_FLAT + CLIP_TEXTURE + CLIP_ZBUFFER;
	return Fill_PolyClip(Nb_Points, Ptr_Points);
}

/* Jmp_TextureChromaKeyFogNZW is poly_jmp.asm Jmp_TextureChromaKeyFogNZW: the texture alone */
static S32
Jmp_TextureChromaKeyFogNZW(U32 color, S32 Nb_Points, Struc_Point *Ptr_Points)
{
	(void)color;
	Fill_Filler = Filler_TextureChromaKeyFogNZW;
	Fill_ClipFlag = CLIP_FLAT + CLIP_TEXTURE + CLIP_ZBUFFER;
	return Fill_PolyClip(Nb_Points, Ptr_Points);
}

/* Jmp_GouraudTexture is poly_jmp.asm Jmp_GouraudTexture: the texture in the light */
static S32
Jmp_GouraudTexture(U32 color, S32 Nb_Points, Struc_Point *Ptr_Points)
{
	(void)color;
	Fill_Filler = Filler_TextureGouraud;
	Fill_ClipFlag = CLIP_FLAT + CLIP_TEXTURE + CLIP_LIGHT;
	return Fill_PolyClip(Nb_Points, Ptr_Points);
}

/* Jmp_DitherTexture is poly_jmp.asm Jmp_DitherTexture: the texture in the light dithered */
static S32
Jmp_DitherTexture(U32 color, S32 Nb_Points, Struc_Point *Ptr_Points)
{
	(void)color;
	Fill_Filler = Filler_TextureDither;
	Fill_ClipFlag = CLIP_FLAT + CLIP_TEXTURE + CLIP_LIGHT;
	return Fill_PolyClip(Nb_Points, Ptr_Points);
}

/* Jmp_GouraudTextureChromaKey is poly_jmp.asm Jmp_GouraudTextureChromaKey: the texture in the light */
static S32
Jmp_GouraudTextureChromaKey(U32 color, S32 Nb_Points, Struc_Point *Ptr_Points)
{
	(void)color;
	Fill_Filler = Filler_TextureGouraudChromaKey;
	Fill_ClipFlag = CLIP_FLAT + CLIP_TEXTURE + CLIP_LIGHT;
	return Fill_PolyClip(Nb_Points, Ptr_Points);
}

/* Jmp_DitherTextureChromaKey is poly_jmp.asm Jmp_DitherTextureChromaKey: the texture in the light dithered */
static S32
Jmp_DitherTextureChromaKey(U32 color, S32 Nb_Points, Struc_Point *Ptr_Points)
{
	(void)color;
	Fill_Filler = Filler_TextureDitherChromaKey;
	Fill_ClipFlag = CLIP_FLAT + CLIP_TEXTURE + CLIP_LIGHT;
	return Fill_PolyClip(Nb_Points, Ptr_Points);
}

/* Jmp_GouraudTextureZBuf is poly_jmp.asm Jmp_GouraudTextureZBuf: the texture in the light */
static S32
Jmp_GouraudTextureZBuf(U32 color, S32 Nb_Points, Struc_Point *Ptr_Points)
{
	(void)color;
	Fill_Filler = Filler_TextureGouraudZBuf;
	Fill_ClipFlag = CLIP_FLAT + CLIP_TEXTURE + CLIP_LIGHT + CLIP_ZBUFFER;
	return Fill_PolyClip(Nb_Points, Ptr_Points);
}

/* Jmp_GouraudTextureChromaKeyZBuf is poly_jmp.asm Jmp_GouraudTextureChromaKeyZBuf: the texture in the light */
static S32
Jmp_GouraudTextureChromaKeyZBuf(U32 color, S32 Nb_Points, Struc_Point *Ptr_Points)
{
	(void)color;
	Fill_Filler = Filler_TextureGouraudChromaKeyZBuf;
	Fill_ClipFlag = CLIP_FLAT + CLIP_TEXTURE + CLIP_LIGHT + CLIP_ZBUFFER;
	return Fill_PolyClip(Nb_Points, Ptr_Points);
}

/* Jmp_GouraudTextureNZW is poly_jmp.asm Jmp_GouraudTextureNZW: the texture in the light */
static S32
Jmp_GouraudTextureNZW(U32 color, S32 Nb_Points, Struc_Point *Ptr_Points)
{
	(void)color;
	Fill_Filler = Filler_TextureGouraudNZW;
	Fill_ClipFlag = CLIP_FLAT + CLIP_TEXTURE + CLIP_LIGHT + CLIP_ZBUFFER;
	return Fill_PolyClip(Nb_Points, Ptr_Points);
}

/* Jmp_GouraudTextureChromaKeyNZW is poly_jmp.asm Jmp_GouraudTextureChromaKeyNZW: the texture in the light */
static S32
Jmp_GouraudTextureChromaKeyNZW(U32 color, S32 Nb_Points, Struc_Point *Ptr_Points)
{
	(void)color;
	Fill_Filler = Filler_TextureGouraudChromaKeyNZW;
	Fill_ClipFlag = CLIP_FLAT + CLIP_TEXTURE + CLIP_LIGHT + CLIP_ZBUFFER;
	return Fill_PolyClip(Nb_Points, Ptr_Points);
}

/* Jmp_TextureZ is poly_jmp.asm Jmp_TextureZ: the texture in perspective */
static S32
Jmp_TextureZ(U32 color, S32 Nb_Points, Struc_Point *Ptr_Points)
{
	(void)color;
	Fill_Filler = Filler_TextureZ;
	Fill_ClipFlag = CLIP_FLAT + CLIP_TEXTUREZ;
	return Fill_PolyClip(Nb_Points, Ptr_Points);
}

/* Jmp_TextureZFlat is poly_jmp.asm Jmp_TextureZFlat: the color's line of PtrCLUTGouraud */
static S32
Jmp_TextureZFlat(U32 color, S32 Nb_Points, Struc_Point *Ptr_Points)
{
	Fill_Filler = Filler_TextureZFlat;
	Fill_ClipFlag = CLIP_FLAT + CLIP_TEXTUREZ;
	Fill_Color = (uintptr_t)(PtrCLUTGouraud + (color << 8));
	return Fill_PolyClip(Nb_Points, Ptr_Points);
}

/* Jmp_TextureZChromaKey is poly_jmp.asm Jmp_TextureZChromaKey: the texture in perspective */
static S32
Jmp_TextureZChromaKey(U32 color, S32 Nb_Points, Struc_Point *Ptr_Points)
{
	(void)color;
	Fill_Filler = Filler_TextureZChromaKey;
	Fill_ClipFlag = CLIP_FLAT + CLIP_TEXTUREZ;
	return Fill_PolyClip(Nb_Points, Ptr_Points);
}

/* Jmp_TextureZFlatChromaKey is poly_jmp.asm Jmp_TextureZFlatChromaKey: the color's line of PtrCLUTGouraud */
static S32
Jmp_TextureZFlatChromaKey(U32 color, S32 Nb_Points, Struc_Point *Ptr_Points)
{
	Fill_Filler = Filler_TextureZFlatChromaKey;
	Fill_ClipFlag = CLIP_FLAT + CLIP_TEXTUREZ;
	Fill_Color = (uintptr_t)(PtrCLUTGouraud + (color << 8));
	return Fill_PolyClip(Nb_Points, Ptr_Points);
}

/* Jmp_TextureZFog is poly_jmp.asm Jmp_TextureZFog: the texture in perspective */
static S32
Jmp_TextureZFog(U32 color, S32 Nb_Points, Struc_Point *Ptr_Points)
{
	(void)color;
	Fill_Filler = Filler_TextureZFog;
	Fill_ClipFlag = CLIP_FLAT + CLIP_TEXTUREZ;
	return Fill_PolyClip(Nb_Points, Ptr_Points);
}

/* Jmp_TextureZChromaKeyFog is poly_jmp.asm Jmp_TextureZChromaKeyFog: the texture in perspective */
static S32
Jmp_TextureZChromaKeyFog(U32 color, S32 Nb_Points, Struc_Point *Ptr_Points)
{
	(void)color;
	Fill_Filler = Filler_TextureZChromaKeyFog;
	Fill_ClipFlag = CLIP_FLAT + CLIP_TEXTUREZ;
	return Fill_PolyClip(Nb_Points, Ptr_Points);
}

/* Jmp_TextureZZBuf is poly_jmp.asm Jmp_TextureZZBuf: the texture in perspective */
static S32
Jmp_TextureZZBuf(U32 color, S32 Nb_Points, Struc_Point *Ptr_Points)
{
	(void)color;
	Fill_Filler = Filler_TextureZZBuf;
	Fill_ClipFlag = CLIP_FLAT + CLIP_TEXTUREZ + CLIP_ZBUFFER;
	return Fill_PolyClip(Nb_Points, Ptr_Points);
}

/* Jmp_TextureZFlatZBuf is poly_jmp.asm Jmp_TextureZFlatZBuf: the color's line of PtrCLUTGouraud */
static S32
Jmp_TextureZFlatZBuf(U32 color, S32 Nb_Points, Struc_Point *Ptr_Points)
{
	Fill_Filler = Filler_TextureZFlatZBuf;
	Fill_ClipFlag = CLIP_FLAT + CLIP_TEXTUREZ + CLIP_ZBUFFER;
	Fill_Color = (uintptr_t)(PtrCLUTGouraud + (color << 8));
	return Fill_PolyClip(Nb_Points, Ptr_Points);
}

/* Jmp_TextureZChromaKeyZBuf is poly_jmp.asm Jmp_TextureZChromaKeyZBuf: the texture in perspective */
static S32
Jmp_TextureZChromaKeyZBuf(U32 color, S32 Nb_Points, Struc_Point *Ptr_Points)
{
	(void)color;
	Fill_Filler = Filler_TextureZChromaKeyZBuf;
	Fill_ClipFlag = CLIP_FLAT + CLIP_TEXTUREZ + CLIP_ZBUFFER;
	return Fill_PolyClip(Nb_Points, Ptr_Points);
}

/* Jmp_TextureZFlatChromaKeyZBuf is poly_jmp.asm Jmp_TextureZFlatChromaKeyZBuf: the color's line of PtrCLUTGouraud */
static S32
Jmp_TextureZFlatChromaKeyZBuf(U32 color, S32 Nb_Points, Struc_Point *Ptr_Points)
{
	Fill_Filler = Filler_TextureZFlatChromaKeyZBuf;
	Fill_ClipFlag = CLIP_FLAT + CLIP_TEXTUREZ + CLIP_ZBUFFER;
	Fill_Color = (uintptr_t)(PtrCLUTGouraud + (color << 8));
	return Fill_PolyClip(Nb_Points, Ptr_Points);
}

/* Jmp_TextureZFogZBuf is poly_jmp.asm Jmp_TextureZFogZBuf: the texture in perspective */
static S32
Jmp_TextureZFogZBuf(U32 color, S32 Nb_Points, Struc_Point *Ptr_Points)
{
	(void)color;
	Fill_Filler = Filler_TextureZFogZBuf;
	Fill_ClipFlag = CLIP_FLAT + CLIP_TEXTUREZ + CLIP_ZBUFFER;
	return Fill_PolyClip(Nb_Points, Ptr_Points);
}

/* Jmp_TextureZChromaKeyFogZBuf is poly_jmp.asm Jmp_TextureZChromaKeyFogZBuf: the texture in perspective */
static S32
Jmp_TextureZChromaKeyFogZBuf(U32 color, S32 Nb_Points, Struc_Point *Ptr_Points)
{
	(void)color;
	Fill_Filler = Filler_TextureZChromaKeyFogZBuf;
	Fill_ClipFlag = CLIP_FLAT + CLIP_TEXTUREZ + CLIP_ZBUFFER;
	return Fill_PolyClip(Nb_Points, Ptr_Points);
}

/* Jmp_TextureZNZW is poly_jmp.asm Jmp_TextureZNZW: the texture in perspective */
static S32
Jmp_TextureZNZW(U32 color, S32 Nb_Points, Struc_Point *Ptr_Points)
{
	(void)color;
	Fill_Filler = Filler_TextureZNZW;
	Fill_ClipFlag = CLIP_FLAT + CLIP_TEXTUREZ + CLIP_ZBUFFER;
	return Fill_PolyClip(Nb_Points, Ptr_Points);
}

/* Jmp_TextureZFlatNZW is poly_jmp.asm Jmp_TextureZFlatNZW: the color's line of PtrCLUTGouraud */
static S32
Jmp_TextureZFlatNZW(U32 color, S32 Nb_Points, Struc_Point *Ptr_Points)
{
	Fill_Filler = Filler_TextureZFlatNZW;
	Fill_ClipFlag = CLIP_FLAT + CLIP_TEXTUREZ + CLIP_ZBUFFER;
	Fill_Color = (uintptr_t)(PtrCLUTGouraud + (color << 8));
	return Fill_PolyClip(Nb_Points, Ptr_Points);
}

/* Jmp_TextureZChromaKeyNZW is poly_jmp.asm Jmp_TextureZChromaKeyNZW: the texture in perspective */
static S32
Jmp_TextureZChromaKeyNZW(U32 color, S32 Nb_Points, Struc_Point *Ptr_Points)
{
	(void)color;
	Fill_Filler = Filler_TextureZChromaKeyNZW;
	Fill_ClipFlag = CLIP_FLAT + CLIP_TEXTUREZ + CLIP_ZBUFFER;
	return Fill_PolyClip(Nb_Points, Ptr_Points);
}

/* Jmp_TextureZFlatChromaKeyNZW is poly_jmp.asm Jmp_TextureZFlatChromaKeyNZW: the color's line of PtrCLUTGouraud */
static S32
Jmp_TextureZFlatChromaKeyNZW(U32 color, S32 Nb_Points, Struc_Point *Ptr_Points)
{
	Fill_Filler = Filler_TextureZFlatChromaKeyNZW;
	Fill_ClipFlag = CLIP_FLAT + CLIP_TEXTUREZ + CLIP_ZBUFFER;
	Fill_Color = (uintptr_t)(PtrCLUTGouraud + (color << 8));
	return Fill_PolyClip(Nb_Points, Ptr_Points);
}

/* Jmp_TextureZFogNZW is poly_jmp.asm Jmp_TextureZFogNZW: the texture in perspective */
static S32
Jmp_TextureZFogNZW(U32 color, S32 Nb_Points, Struc_Point *Ptr_Points)
{
	(void)color;
	Fill_Filler = Filler_TextureZFogNZW;
	Fill_ClipFlag = CLIP_FLAT + CLIP_TEXTUREZ + CLIP_ZBUFFER;
	return Fill_PolyClip(Nb_Points, Ptr_Points);
}

/* Jmp_TextureZChromaKeyFogNZW is poly_jmp.asm Jmp_TextureZChromaKeyFogNZW: the texture in perspective */
static S32
Jmp_TextureZChromaKeyFogNZW(U32 color, S32 Nb_Points, Struc_Point *Ptr_Points)
{
	(void)color;
	Fill_Filler = Filler_TextureZChromaKeyFogNZW;
	Fill_ClipFlag = CLIP_FLAT + CLIP_TEXTUREZ + CLIP_ZBUFFER;
	return Fill_PolyClip(Nb_Points, Ptr_Points);
}

/* Jmp_TextureZGouraud is poly_jmp.asm Jmp_TextureZGouraud: the texture in perspective and in the light */
static S32
Jmp_TextureZGouraud(U32 color, S32 Nb_Points, Struc_Point *Ptr_Points)
{
	(void)color;
	Fill_Filler = Filler_TextureZGouraud;
	Fill_ClipFlag = CLIP_FLAT + CLIP_TEXTUREZ + CLIP_LIGHT;
	return Fill_PolyClip(Nb_Points, Ptr_Points);
}

/* Jmp_TextureZGouraudChromaKey is poly_jmp.asm Jmp_TextureZGouraudChromaKey: the texture in perspective and in the light */
static S32
Jmp_TextureZGouraudChromaKey(U32 color, S32 Nb_Points, Struc_Point *Ptr_Points)
{
	(void)color;
	Fill_Filler = Filler_TextureZGouraudChromaKey;
	Fill_ClipFlag = CLIP_FLAT + CLIP_TEXTUREZ + CLIP_LIGHT;
	return Fill_PolyClip(Nb_Points, Ptr_Points);
}

/* Jmp_TextureZGouraudZBuf is poly_jmp.asm Jmp_TextureZGouraudZBuf: the texture in perspective and in the light */
static S32
Jmp_TextureZGouraudZBuf(U32 color, S32 Nb_Points, Struc_Point *Ptr_Points)
{
	(void)color;
	Fill_Filler = Filler_TextureZGouraudZBuf;
	Fill_ClipFlag = CLIP_FLAT + CLIP_TEXTUREZ + CLIP_LIGHT + CLIP_ZBUFFER;
	return Fill_PolyClip(Nb_Points, Ptr_Points);
}

/* Jmp_TextureZGouraudChromaKeyZBuf is poly_jmp.asm Jmp_TextureZGouraudChromaKeyZBuf: the texture in perspective and in the light */
static S32
Jmp_TextureZGouraudChromaKeyZBuf(U32 color, S32 Nb_Points, Struc_Point *Ptr_Points)
{
	(void)color;
	Fill_Filler = Filler_TextureZGouraudChromaKeyZBuf;
	Fill_ClipFlag = CLIP_FLAT + CLIP_TEXTUREZ + CLIP_LIGHT + CLIP_ZBUFFER;
	return Fill_PolyClip(Nb_Points, Ptr_Points);
}

/* Jmp_TextureZGouraudNZW is poly_jmp.asm Jmp_TextureZGouraudNZW: the texture in perspective and in the light */
static S32
Jmp_TextureZGouraudNZW(U32 color, S32 Nb_Points, Struc_Point *Ptr_Points)
{
	(void)color;
	Fill_Filler = Filler_TextureZGouraudNZW;
	Fill_ClipFlag = CLIP_FLAT + CLIP_TEXTUREZ + CLIP_LIGHT + CLIP_ZBUFFER;
	return Fill_PolyClip(Nb_Points, Ptr_Points);
}

/* Jmp_TextureZGouraudChromaKeyNZW is poly_jmp.asm Jmp_TextureZGouraudChromaKeyNZW: the texture in perspective and in the light */
static S32
Jmp_TextureZGouraudChromaKeyNZW(U32 color, S32 Nb_Points, Struc_Point *Ptr_Points)
{
	(void)color;
	Fill_Filler = Filler_TextureZGouraudChromaKeyNZW;
	Fill_ClipFlag = CLIP_FLAT + CLIP_TEXTUREZ + CLIP_LIGHT + CLIP_ZBUFFER;
	return Fill_PolyClip(Nb_Points, Ptr_Points);
}

/* Jmp_TextureZFogSmooth is poly_jmp.asm Jmp_TextureZFogSmooth: the texture in perspective and in the fog */
static S32
Jmp_TextureZFogSmooth(U32 color, S32 Nb_Points, Struc_Point *Ptr_Points)
{
	(void)color;
	Fill_Filler = Filler_TextureZFogSmooth;
	Fill_ClipFlag = CLIP_FLAT + CLIP_TEXTUREZ + CLIP_ZBUFFER;
	return Fill_PolyClip(Nb_Points, Ptr_Points);
}

/* Jmp_TextureZFogSmoothZBuf is poly_jmp.asm Jmp_TextureZFogSmoothZBuf: the texture in perspective and in the fog */
static S32
Jmp_TextureZFogSmoothZBuf(U32 color, S32 Nb_Points, Struc_Point *Ptr_Points)
{
	(void)color;
	Fill_Filler = Filler_TextureZFogSmoothZBuf;
	Fill_ClipFlag = CLIP_FLAT + CLIP_TEXTUREZ + CLIP_ZBUFFER;
	return Fill_PolyClip(Nb_Points, Ptr_Points);
}

/* Jmp_TextureZFogSmoothNZW is poly_jmp.asm Jmp_TextureZFogSmoothNZW: the texture in perspective and in the fog */
static S32
Jmp_TextureZFogSmoothNZW(U32 color, S32 Nb_Points, Struc_Point *Ptr_Points)
{
	(void)color;
	Fill_Filler = Filler_TextureZFogSmoothNZW;
	Fill_ClipFlag = CLIP_FLAT + CLIP_TEXTUREZ + CLIP_ZBUFFER;
	return Fill_PolyClip(Nb_Points, Ptr_Points);
}

/* Jmp_FlagZBuffer is poly_jmp.asm Jmp_FlagZBuffer: IsPolygonHidden set, for Filler_FlagZBuffer to clear */
static S32
Jmp_FlagZBuffer(U32 color, S32 Nb_Points, Struc_Point *Ptr_Points)
{
	(void)color;
	Fill_Filler = Filler_FlagZBuffer;
	Fill_ClipFlag = CLIP_FLAT + CLIP_ZBUFFER;
	IsPolygonHidden = 1;
	return Fill_PolyClip(Nb_Points, Ptr_Points);
}
