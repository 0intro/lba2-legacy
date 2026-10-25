#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <x87.h>
#include <mmx.h>
#include <system/adeline.h>
#include <system/cpu.h>
#include <system/chooser.h>
#include <svga/screenxy.h>
#include <svga/clip.h>
#include <3d/datamat.h>
#include <3d/camera.h>
#include <3d/proj.h>
#include <3d/mat.h>
#include <3d/copymat.h>
#include <3d/lrot3d.h>
#include <3d/rot3d.h>
#include <3d/rotmat.h>
#include <3d/rotralis.h>
#include <3d/lproj.h>
#include <3d/imattra.h>
#include <polygon/poly.h>
#include <polygon/filler.h>
#include <object/aff_obj.h>
#include <anim/libinit.h>

/*
 * aff_obj.asm draws a body: its points turned by the matrices of its
 * groups and projected, their normals and its faces' lit, then its
 * polygons that face the screen, its lines and its spheres in a list
 * sorted by their farthest Z, each drawn in turn through Fill_Poly,
 * Line_A or Fill_Sphere. A body is aff_obj.h's T_BODY_HEADER and the
 * lists its offsets give.
 */

enum
{
	MAX_NB_POLYS = 550,	/* the entities of the sort list */
	MAX_NB_POINTS = 550,
	MAX_NB_GROUPES = 30,	/* the matrices of TabMat */
	Polytypes = 24,	/* a body's types of polygons, MAX_POLYS_TYPE */
	Quad = 1<<15,	/* a block's polygons have four points */
	Env = 1<<14,	/* and are mapped by their normals */
	Wnorm = 1<<30,	/* a point's W times its depth */
	Mmx = 1<<23,	/* the feature flags' bit */
	Header = 8,	/* the bytes of a block's type, count and offset */
	Poly3light = 12,	/* of a triangle without a texture, with one, mapped by its normals */
	Poly3texture = 24,
	Poly3env = 16,
	Poly4light = 12,	/* of a quadrilateral */
	Poly4texture = 32,
	Poly4env = 16,
	Linebytes = 8,
	Spherebytes = 8,
	Groupbytes = 8,
	Normalbytes = 8,
};

static const U32	Over = 0x80008000;	/* a point projected off the screen's words or clipped */

typedef S32	Func_TestVisible(const U8 *poly);
typedef void	Func_Draw(U32 index, U8 *poly);

/* litlist.c's LightList, as aff_obj.asm calls it */
typedef void	Func_LightList(TYPE_MAT *Mat, S16 *Dst, TYPE_VT16 *Src, S32 NbPt);
extern Func_LightList	*LightList;

Func_TestVisible	Init_TestVisible, TestVisibleI, TestVisibleF;

/* aff_obj.asm's data, in its order */
Func_TestVisible	*TestVisible = Init_TestVisible;	/* set at its first call to the form Chooser picks */
U8	*PtrTextures;	/* the body's textures, a long each: the map's offset in ObjPtrMap, its repeat above */
U8	*ObjPtrMap;	/* the body's page of textures */
U8	*lBody;	/* the body drawn */
U32	*Off_Sort;	/* the sort list's next entry */
U32	Nb_Sort;	/* its entries */
S32	PosXWr, PosYWr, PosZWr;	/* the body's place before the camera */
TYPE_MAT	TabMat[MAX_NB_GROUPES];	/* the matrices of its groups */
T_OBJ_POINT	Obj_ListRotatedPoints[MAX_NB_POINTS];	/* its points turned */
TYPE_PT	Obj_ListProjectedPoints[MAX_NB_POINTS];	/* and projected, as a long Over where clipped */
TYPE_VT16	ListNormEnv[8];	/* the normals of a polygon mapped by them, then the same turned */
S16	ListLights[MAX_NB_POINTS + MAX_NB_POLYS];	/* the points' lights, then the faces' */
U32	ListSort[2*MAX_NB_POLYS];	/* each entity's Z and number, then its type and offset in the body */
Struc_Point	ListFillPoly[4];	/* the polygon Fill_Poly draws */
S32	TransX, TransY, TransZ;	/* a group's origin */
T_GROUP_INFO	*ListGroupAnim;	/* the frame's group */
U8	*PtrPoints;	/* the group's points */
U8	*PtrNormales;	/* their normals */
U8	*PtrNormFaces;	/* its faces' normals */
T_OBJ_POINT	*PtrRotPoints;	/* its points turned */
S16	*PtrListLights;	/* their lights */
S16	*PtrListLightsFaces;	/* its faces' */
S32	NbGroupes;	/* the groups left */
U8	*PtrGroupes;	/* the group */
TYPE_MAT	*Current_Matrix;	/* its matrix */
Func_TransNumPtr	*TransFctBody;	/* a body's number to its address, if set */
TYPE_MAT	*Table_Matrix[MAX_NB_GROUPES] = {
	TabMat, TabMat + 1, TabMat + 2, TabMat + 3, TabMat + 4,
	TabMat + 5, TabMat + 6, TabMat + 7, TabMat + 8, TabMat + 9,
	TabMat + 10, TabMat + 11, TabMat + 12, TabMat + 13, TabMat + 14,
	TabMat + 15, TabMat + 16, TabMat + 17, TabMat + 18, TabMat + 19,
	TabMat + 20, TabMat + 21, TabMat + 22, TabMat + 23, TabMat + 24,
	TabMat + 25, TabMat + 26, TabMat + 27, TabMat + 28, TabMat + 29,
};

/* the long of point i projected, its X the lower word */
static U32
proj(U32 i)
{
	return (U32)(U16)Obj_ListProjectedPoints[i].X | (U32)(U16)Obj_ListProjectedPoints[i].Y << 16;
}

/* the index of point k of the polygon at poly */
static U32
pt(const U8 *poly, int k)
{
	return PeekU16(poly + 2*k);
}

/* the box ScreenXMin to ScreenYMax empty */
static void
emptybox(void)
{
	ScreenXMin = 0x7fffffff;
	ScreenYMin = 0x7fffffff;
	ScreenXMax = INT32_MIN;
	ScreenYMax = INT32_MIN;
}

/* PosXWr to PosZWr: x, y, z turned by MatriceWorld in perspective, less the camera's */
static void
position(S32 x, S32 y, S32 z)
{
	if (TypeProj == TYPE_3D) {
		LongRotatePoint(&MatriceWorld, x, y, z);
		x = X0;
		y = Y0;
		z = Z0;
	}
	PosXWr = (S32)((U32)x - (U32)CameraXr);
	PosYWr = (S32)((U32)y - (U32)CameraYr);
	PosZWr = (S32)((U32)z - (U32)CameraZr);
}

/* the body's points turned, projected from its place before the camera */
static void
project(void)
{
	T_BODY_HEADER *h;

	h = (T_BODY_HEADER*)lBody;
	ProjectList(Obj_ListProjectedPoints, (TYPE_VT16*)Obj_ListRotatedPoints, h->NbPoints,
		(S32)(0 - (U32)PosXWr), (S32)(0 - (U32)PosYWr), (S32)(0 - (U32)PosZWr));
}

/* whether the box ScreenXMin to ScreenYMax meets the clip window */
static int
onscreen(void)
{
	return ScreenXMin <= ClipXMax && ScreenYMin <= ClipYMax && ScreenXMax >= ClipXMin && ScreenYMax >= ClipYMin;
}

/* the entity of info in the sort list, at Z z */
static void
insert(S16 z, U32 info)
{
	Off_Sort[0] = (U32)(U16)z<<16 | Nb_Sort;
	Off_Sort[MAX_NB_POLYS] = info;
	Nb_Sort++;
	Off_Sort++;
}

/* TEST_ZFAR3 and TEST_ZFAR4: the least Z of the n points of the polygon at poly */
static S16
zfar(const U8 *poly, int n)
{
	S16 z;
	int k;

	z = Obj_ListRotatedPoints[pt(poly, 0)].Z;
	for (k = 1; k < n; k++)
		if (z > Obj_ListRotatedPoints[pt(poly, k)].Z)
			z = Obj_ListRotatedPoints[pt(poly, k)].Z;
	return z;
}

/*
 * INSERT_TRIANGLE and INSERT_QUAD: the n polygons of the type from p,
 * of npts points and size bytes each, in the sort list where they face
 * the screen, a fourth point projected, kind their bit 1 mapped by
 * their normals and bit 0 of four points: where they end.
 */
static U8*
polys(U8 *p, U32 n, U32 type, U32 kind, U32 size, int npts)
{
	U32 k;
	S16 z;

	/*
	 * FIXED: LBA2.DOS and LBA2.EXE count a block's polygons down to 0
	 * after each, and from a block of none run through memory. The
	 * assembly and the C test the count first.
	 */
	for (k = 0; k < n; k++, p += size) {
		if (TestVisible(p) != 0)
			continue;
		z = zfar(p, npts);
		if (npts == 4 && proj(pt(p, 3)) == Over)
			continue;
		insert(z, type<<26 | kind<<24 | (U32)(p - lBody));
	}
	return p;
}

/*
 * QuickSort is aff_obj.asm QuickSort: the longs from first to last
 * sorted the least first, as signed, the first taken as the pivot,
 * those not greater put before it.
 */
static void
QuickSort(U32 *first, U32 *last)
{
	U32 *p, *pivot;
	U32 key, v;

	while (last > first) {
		p = first + 1;
		key = *first;
		pivot = first;
		do {
			v = *p++;
			if ((S32)key < (S32)v)
				continue;
			pivot[0] = v;
			p[-1] = pivot[1];
			pivot[1] = key;
			pivot++;
		} while (p <= last);
		QuickSort(first, pivot);
		first = pivot + 1;
	}
}

/* QuickSortInv is aff_obj.asm QuickSortInv: QuickSort's, the greatest first */
static void
QuickSortInv(U32 *first, U32 *last)
{
	U32 *p, *pivot;
	U32 key, v;

	while (last > first) {
		p = first + 1;
		pivot = first;
		key = *first;
		do {
			v = *p++;
			if ((S32)key > (S32)v)
				continue;
			pivot[0] = v;
			p[-1] = pivot[1];
			pivot[1] = key;
			pivot++;
		} while (p <= last);
		QuickSortInv(first, pivot);
		first = pivot + 1;
	}
}

/* GET_ZO3 and GET_ZO4: ListFillPoly's Z for the Z buffer, of the n points of the polygon at poly */
static void
getzo(const U8 *poly, int n)
{
	U32 z;
	int k;

	if (Fill_Flag_ZBuffer != TRUE || TypeProj != TYPE_3D)
		return;
	for (k = 0; k < n; k++) {
		z = (U32)(S32)Obj_ListRotatedPoints[pt(poly, k)].Z;
		ListFillPoly[k].Pt_ZO = (U16)((0 - z - (U32)PosZWr)*Fill_ZBuffer_Factor >> 16);
	}
}

/* ListFillPoly's points on the screen, of the n points of the polygon at poly */
static void
getxy(const U8 *poly, int n)
{
	int k;

	for (k = 0; k < n; k++) {
		ListFillPoly[k].Pt_XE = Obj_ListProjectedPoints[pt(poly, k)].X;
		ListFillPoly[k].Pt_YE = Obj_ListProjectedPoints[pt(poly, k)].Y;
	}
}

/* ListFillPoly's lights, of the n points of the polygon at poly */
static void
getlight(const U8 *poly, int n)
{
	int k;

	for (k = 0; k < n; k++)
		ListFillPoly[k].Pt_Light = (U16)ListLights[pt(poly, k)];
}

/* ListFillPoly's texture coordinates, of the n points, from the polygon's U and V at uv */
static void
getuv(const U8 *uv, int n)
{
	int k;

	for (k = 0; k < n; k++) {
		ListFillPoly[k].Pt_MapU = PeekU16(uv + 4*k);
		ListFillPoly[k].Pt_MapV = PeekU16(uv + 4*k + 2);
	}
}

/* the light of the face whose normal's number is the high word of the long at poly + 8, over 256 */
static U32
facelight(const U8 *poly)
{
	return (U16)ListLights[PeekU32(poly + 8) >> 16] >> 8;
}

/* the texture of the long v: RepMask its high word, PtrMap ObjPtrMap past its low one */
static void
settexture(U32 v)
{
	RepMask = (S32)(v >> 16);
	PtrMap = ObjPtrMap + (v & 0xffff);
}

/*
 * The depth of point k of the polygon at poly, z plus PosZWr, and in
 * ListFillPoly its W: 2^30 over it, as idiv divides.
 *
 * FIXED: LBA2.DOS and LBA2.EXE divide by idiv, which faults at a depth
 * of 0, which the projection in perspective keeps from the polygons it
 * draws, NearClip above 0. The assembly, through LongIDiv, and the C
 * take W as 0 there.
 */
static S32
pointw(const U8 *poly, int k)
{
	S32 d;

	d = (S32)((U32)(S32)Obj_ListRotatedPoints[pt(poly, k)].Z + (U32)PosZWr);
	ListFillPoly[k].Pt_W = d == 0 ? 0 : (U32)(Wnorm / d);
	return d;
}

/*
 * The normals of the n points of the polygon at poly into ListNormEnv,
 * then each turned by its group's matrix into ListNormEnv[4] on.
 */
static void
envturn(const U8 *poly, int n)
{
	const U8 *nm;
	TYPE_VT16 *v, *r;
	int k;

	nm = lBody + ((T_BODY_HEADER*)lBody)->OffNormales;
	for (k = 0; k < n; k++)
		memcpy(&ListNormEnv[k], nm + Normalbytes*pt(poly, k), Normalbytes);
	for (k = 0; k < n; k++) {
		v = &ListNormEnv[k];
		RotatePointNoMMX(Table_Matrix[(U16)v->Grp], v->X, v->Y, v->Z);
		r = &ListNormEnv[4 + k];
		r->X = (S16)X0;
		r->Y = (S16)Y0;
		r->Z = (S16)Z0;
		r->Grp = 0;
	}
}

/*
 * ListFillPoly's texture coordinates from the n normals turned, each
 * word 2^14 more, X times scale's low byte and Y times its high byte,
 * over 16: the last one's V in its high word, which the assembly
 * leaves in EBX.
 */
static U32
envmap(U32 scale, int n)
{
	U32 lo, hi, v, u, w;
	int k;

	lo = scale & 0xff;
	hi = scale >> 8;
	w = 0;
	for (k = 0; k < n; k++) {
		memcpy(&v, &ListNormEnv[4 + k], sizeof v);
		v += 0x40004000;
		u = (v & 0xffff)*lo >> 4;
		w = (v >> 16)*hi << 12 & 0xffff0000;
		ListFillPoly[k].Pt_MapU = (U16)(u | w);
		ListFillPoly[k].Pt_MapV = (U16)((u | w) >> 16);
	}
	return w;
}

/* ListFillPoly's texture coordinates of point k as a long, U the lower word */
static U32
uvof(int k)
{
	return (U32)ListFillPoly[k].Pt_MapU | (U32)ListFillPoly[k].Pt_MapV << 16;
}

/*
 * The polygons, as the assembly's labels of BodyDisplay draw them: in
 * index the type, its bit 1 the environment's and its bit 0 the fourth
 * point's. Each passes Fill_Poly in its color what the assembly leaves
 * in EBX.
 */

/* @@Triangle_Solid */
static void
Triangle_Solid(U32 index, U8 *poly)
{
	getzo(poly, 3);
	getxy(poly, 3);
	Fill_Poly((S32)(index >> 2), (S32)(PeekU32(poly + 8) & 0xff), 3, ListFillPoly);
}

/* @@Quad_Solid */
static void
Quad_Solid(U32 index, U8 *poly)
{
	getzo(poly, 4);
	getxy(poly, 4);
	Fill_Poly((S32)(index >> 2), (S32)(PeekU32(poly + 8) & 0xff), 4, ListFillPoly);
}

/* @@Triangle_Flat: in the color plus the face's light */
static void
Triangle_Flat(U32 index, U8 *poly)
{
	(void)index;
	getzo(poly, 3);
	getxy(poly, 3);
	Fill_Poly(POLY_FLAT, (S32)((PeekU32(poly + 8) + facelight(poly)) & 0xff), 3, ListFillPoly);
}

/* @@Quad_Flat */
static void
Quad_Flat(U32 index, U8 *poly)
{
	(void)index;
	getzo(poly, 4);
	getxy(poly, 4);
	Fill_Poly(POLY_FLAT, (S32)((PeekU32(poly + 8) + facelight(poly)) & 0xff), 4, ListFillPoly);
}

/* @@Triangle_Gouraud: the color passed whole, the face's normal above it */
static void
Triangle_Gouraud(U32 index, U8 *poly)
{
	getzo(poly, 3);
	getxy(poly, 3);
	getlight(poly, 3);
	Fill_Poly((S32)(index >> 2), (S32)PeekU32(poly + 8), 3, ListFillPoly);
}

/* @@Quad_Gouraud */
static void
Quad_Gouraud(U32 index, U8 *poly)
{
	getzo(poly, 4);
	getxy(poly, 4);
	getlight(poly, 4);
	Fill_Poly((S32)(index >> 2), (S32)(PeekU32(poly + 8) & 0xff), 4, ListFillPoly);
}

/*
 * @@Triangle_Texture_Solid: the texture of the handle above P3, the
 * color the first point's index
 */
static void
Triangle_Texture_Solid(U32 index, U8 *poly)
{
	getzo(poly, 3);
	getxy(poly, 3);
	getuv(poly + 12, 3);
	settexture(PeekU32(PtrTextures + (PeekU32(poly + 4) >> 14 & ~3u)));
	Fill_Poly((S32)(index >> 2), (S32)pt(poly, 0), 3, ListFillPoly);
}

/* @@Quad_Texture_Solid: the color the texture's repeat */
static void
Quad_Texture_Solid(U32 index, U8 *poly)
{
	U32 t;

	getzo(poly, 4);
	getxy(poly, 4);
	t = PeekU32(PtrTextures + 4*(PeekU32(poly + 28) & 0xffff));
	getuv(poly + 12, 4);
	settexture(t);
	Fill_Poly((S32)(index >> 2), (S32)(t >> 16), 4, ListFillPoly);
}

/* @@Triangle_Texture_Flat */
static void
Triangle_Texture_Flat(U32 index, U8 *poly)
{
	getzo(poly, 3);
	getxy(poly, 3);
	getuv(poly + 12, 3);
	settexture(PeekU32(PtrTextures + (PeekU32(poly + 4) >> 14 & ~3u)));
	Fill_Poly((S32)(index >> 2), (S32)facelight(poly), 3, ListFillPoly);
}

/*
 * @@Quad_Texture_Flat. FIXED: LBA2.DOS and LBA2.EXE take the handle with
 * the word after it, into bits 18 to 31 of the texture's offset. The
 * assembly and the C take the handle alone.
 */
static void
Quad_Texture_Flat(U32 index, U8 *poly)
{
	getzo(poly, 4);
	getxy(poly, 4);
	getuv(poly + 12, 4);
	settexture(PeekU32(PtrTextures + 4*(PeekU32(poly + 28) & 0xffff)));
	Fill_Poly((S32)(index >> 2), (S32)facelight(poly), 4, ListFillPoly);
}

/* @@Triangle_Texture_Gouraud: the color the third point's light */
static void
Triangle_Texture_Gouraud(U32 index, U8 *poly)
{
	getzo(poly, 3);
	getxy(poly, 3);
	getuv(poly + 12, 3);
	getlight(poly, 3);
	settexture(PeekU32(PtrTextures + (PeekU32(poly + 4) >> 14 & ~3u)));
	Fill_Poly((S32)(index >> 2), (S32)ListFillPoly[2].Pt_Light, 3, ListFillPoly);
}

/* @@Quad_Texture_Gouraud */
static void
Quad_Texture_Gouraud(U32 index, U8 *poly)
{
	U32 t;

	getzo(poly, 4);
	getxy(poly, 4);
	getlight(poly, 4);
	t = PeekU32(PtrTextures + 4*(PeekU32(poly + 28) & 0xffff));
	getuv(poly + 12, 4);
	settexture(t);
	Fill_Poly((S32)(index >> 2), (S32)(t >> 16), 4, ListFillPoly);
}

/* @@Triangle_TextureZ_Solid: each point's W, the color the first point's depth */
static void
Triangle_TextureZ_Solid(U32 index, U8 *poly)
{
	S32 d;

	getzo(poly, 3);
	getxy(poly, 3);
	getuv(poly + 12, 3);
	settexture(PeekU32(PtrTextures + (PeekU32(poly + 4) >> 14 & ~3u)));
	d = pointw(poly, 0);
	pointw(poly, 1);
	pointw(poly, 2);
	Fill_Poly((S32)(index >> 2), d, 3, ListFillPoly);
}

/* @@Quad_TextureZ_Solid: the color the fourth point's depth */
static void
Quad_TextureZ_Solid(U32 index, U8 *poly)
{
	S32 d;

	getzo(poly, 4);
	getxy(poly, 4);
	getuv(poly + 12, 4);
	settexture(PeekU32(PtrTextures + 4*(PeekU32(poly + 28) & 0xffff)));
	pointw(poly, 0);
	pointw(poly, 1);
	pointw(poly, 2);
	d = pointw(poly, 3);
	Fill_Poly((S32)(index >> 2), d, 4, ListFillPoly);
}

/* @@Triangle_TextureZ_Flat */
static void
Triangle_TextureZ_Flat(U32 index, U8 *poly)
{
	U32 c;

	c = facelight(poly);
	getzo(poly, 3);
	getxy(poly, 3);
	getuv(poly + 12, 3);
	settexture(PeekU32(PtrTextures + (PeekU32(poly + 4) >> 14 & ~3u)));
	pointw(poly, 0);
	pointw(poly, 1);
	pointw(poly, 2);
	Fill_Poly((S32)(index >> 2), (S32)c, 3, ListFillPoly);
}

/* @@Quad_TextureZ_Flat */
static void
Quad_TextureZ_Flat(U32 index, U8 *poly)
{
	U32 c;

	c = facelight(poly);
	getzo(poly, 4);
	getxy(poly, 4);
	getuv(poly + 12, 4);
	settexture(PeekU32(PtrTextures + 4*(PeekU32(poly + 28) & 0xffff)));
	pointw(poly, 0);
	pointw(poly, 1);
	pointw(poly, 2);
	pointw(poly, 3);
	Fill_Poly((S32)(index >> 2), (S32)c, 4, ListFillPoly);
}

/* @@Triangle_TextureZ_Gouraud */
static void
Triangle_TextureZ_Gouraud(U32 index, U8 *poly)
{
	S32 d;

	getzo(poly, 3);
	getlight(poly, 3);
	getxy(poly, 3);
	getuv(poly + 12, 3);
	settexture(PeekU32(PtrTextures + (PeekU32(poly + 4) >> 14 & ~3u)));
	d = pointw(poly, 0);
	pointw(poly, 1);
	pointw(poly, 2);
	Fill_Poly((S32)(index >> 2), d, 3, ListFillPoly);
}

/* @@Quad_TextureZ_Gouraud */
static void
Quad_TextureZ_Gouraud(U32 index, U8 *poly)
{
	S32 d;

	getzo(poly, 4);
	getlight(poly, 4);
	getxy(poly, 4);
	getuv(poly + 12, 4);
	settexture(PeekU32(PtrTextures + 4*(PeekU32(poly + 28) & 0xffff)));
	pointw(poly, 0);
	pointw(poly, 1);
	pointw(poly, 2);
	d = pointw(poly, 3);
	Fill_Poly((S32)(index >> 2), d, 4, ListFillPoly);
}

/*
 * @@Triangle_EnvTexture_Solid: the texture of the handle above P3, the
 * coordinates from the points' normals turned, the scale at poly + 12,
 * the color the third point's coordinates
 */
static void
Triangle_EnvTexture_Solid(U32 index, U8 *poly)
{
	getzo(poly, 3);
	getxy(poly, 3);
	settexture(PeekU32(PtrTextures + (PeekU32(poly + 4) >> 14 & ~3u)));
	envturn(poly, 3);
	envmap(PeekU32(poly + 12) & 0xffff, 3);
	Fill_Poly((S32)(index >> 2), (S32)uvof(2), 3, ListFillPoly);
}

/*
 * @@Quad_EnvTexture_Solid: the texture of the handle above the scale,
 * the color the fourth point's V
 */
static void
Quad_EnvTexture_Solid(U32 index, U8 *poly)
{
	U32 v;

	getzo(poly, 4);
	getxy(poly, 4);
	envturn(poly, 4);
	settexture(PeekU32(PtrTextures + (PeekU32(poly + 12) >> 14 & ~3u)));
	v = envmap(PeekU32(poly + 12) & 0xffff, 4);
	Fill_Poly((S32)(index >> 2), (S32)v, 4, ListFillPoly);
}

/* @@Triangle_EnvTexture_Flat */
static void
Triangle_EnvTexture_Flat(U32 index, U8 *poly)
{
	U32 c;

	c = facelight(poly);
	getzo(poly, 3);
	getxy(poly, 3);
	settexture(PeekU32(PtrTextures + (PeekU32(poly + 4) >> 14 & ~3u)));
	envturn(poly, 3);
	envmap(PeekU32(poly + 12) & 0xffff, 3);
	Fill_Poly((S32)(index >> 2), (S32)c, 3, ListFillPoly);
}

/* @@Quad_EnvTexture_Flat */
static void
Quad_EnvTexture_Flat(U32 index, U8 *poly)
{
	U32 c;

	c = facelight(poly);
	getzo(poly, 4);
	getxy(poly, 4);
	envturn(poly, 4);
	settexture(PeekU32(PtrTextures + (PeekU32(poly + 12) >> 14 & ~3u)));
	envmap(PeekU32(poly + 12) & 0xffff, 4);
	Fill_Poly((S32)(index >> 2), (S32)c, 4, ListFillPoly);
}

/* @@Triangle_EnvTexture_Gouraud */
static void
Triangle_EnvTexture_Gouraud(U32 index, U8 *poly)
{
	getzo(poly, 3);
	getxy(poly, 3);
	getlight(poly, 3);
	settexture(PeekU32(PtrTextures + (PeekU32(poly + 4) >> 14 & ~3u)));
	envturn(poly, 3);
	envmap(PeekU32(poly + 12) & 0xffff, 3);
	Fill_Poly((S32)(index >> 2), (S32)uvof(2), 3, ListFillPoly);
}

/* @@Quad_EnvTexture_Gouraud */
static void
Quad_EnvTexture_Gouraud(U32 index, U8 *poly)
{
	U32 v;

	getzo(poly, 4);
	getxy(poly, 4);
	getlight(poly, 4);
	envturn(poly, 4);
	settexture(PeekU32(PtrTextures + (PeekU32(poly + 12) >> 14 & ~3u)));
	v = envmap(PeekU32(poly + 12) & 0xffff, 4);
	Fill_Poly((S32)(index >> 2), (S32)v, 4, ListFillPoly);
}

/*
 * The Z for the Z buffer of the point i turned, the assembly's sum of
 * its Z negated and PosZWr times Fill_ZBuffer_Factor, shifted
 * arithmetically
 */
static S32
zbufz(U32 i)
{
	return (S32)((0 - (U32)(S32)Obj_ListRotatedPoints[i].Z - (U32)PosZWr)*Fill_ZBuffer_Factor) >> 16;
}

/*
 * @@Line: the line from P1 to P2 in its color, but where an end is
 * clipped.
 *
 * FIXED: LBA2.DOS and LBA2.EXE pass P1's Z for the Z buffer in ESI and
 * P2's in EDI, which Line_A takes for its z1 and z0, and compute the Z
 * in perspective alone, and otherwise leave in ESI the sort list's next
 * entry and in EDI what the entity before left there. The assembly and
 * the C pass P1's Z for z0 and P2's for z1, and 0 out of perspective.
 */
static void
Line(U32 index, U8 *poly)
{
	U32 a, b;
	S32 za, zb;

	(void)index;
	za = 0;
	zb = 0;
	if (Fill_Flag_ZBuffer == TRUE && TypeProj == TYPE_3D) {
		za = zbufz(pt(poly, 2));
		zb = zbufz(pt(poly, 3));
	}
	a = proj(pt(poly, 2));
	b = proj(pt(poly, 3));
	if (a == Over || b == Over)
		return;
	Line_A((S16)a, (S16)(a >> 16), za, (S16)b, (S16)(b >> 16), zb, (S32)(PeekU32(poly) >> 16));
}

/*
 * @@DispSph: the disc of the sphere at poly about its point projected,
 * its radius the sphere's projected at the point's depth in
 * perspective, 34/512 of it in isometry, the box ScreenXMin to
 * ScreenYMax grown to take it in, of type 0, flat, or 2, transparent,
 * its Z in the Z buffer the point's in perspective, its index
 * otherwise. A point at depth 0 in perspective draws nothing.
 *
 * FIXED: LBA2.DOS and LBA2.EXE divide by idiv, which faults where the
 * radius times LFactorX over the depth leaves the longs. The assembly,
 * through LongIDiv, and the C keep the quotient's low 32 bits.
 */
static void
DispSph(U8 *poly, S32 type)
{
	U32 i, v;
	S32 r, d, x, y, s;

	i = pt(poly, 2);
	r = (S16)pt(poly, 3);
	if (TypeProj == TYPE_3D) {
		d = (S32)((U32)(S32)Obj_ListRotatedPoints[i].Z + (U32)PosZWr);
		if (d == 0)
			return;
		r = (S32)(U32)(uint64_t)((int64_t)r*LFactorX / d);
	} else
		r = (S32)(0 - (U32)((S32)(2*(U32)r + ((U32)r << 5)) >> 9));
	r = (S32)(0 - (U32)r);
	v = proj(i);
	x = (S16)v;
	y = (S16)(v >> 16);
	s = (S32)((U32)y - (U32)r);
	if (s < ScreenYMin)
		ScreenYMin = s;
	s = (S32)((U32)s + 2*(U32)r);
	if (s > ScreenYMax)
		ScreenYMax = s;
	s = (S32)((U32)x - (U32)r);
	if (s < ScreenXMin)
		ScreenXMin = s;
	s = (S32)((U32)s + 2*(U32)r);
	if (s > ScreenXMax)
		ScreenXMax = s;
	Fill_Sphere_Z = (S32)i;
	if (Fill_Flag_ZBuffer == TRUE && TypeProj == TYPE_3D)
		Fill_Sphere_Z = zbufz(i);
	Fill_Sphere(type, (S32)(PeekU32(poly) >> 16), x, y, r);
}

/* @@Sphere */
static void
Sphere(U32 index, U8 *poly)
{
	(void)index;
	DispSph(poly, 0);
}

/* @@Sphere_Transp */
static void
Sphere_Transp(U32 index, U8 *poly)
{
	(void)index;
	DispSph(poly, 2);
}

/* BodyDisplay's @@Poly_Jump: each polygon's label by its index */
static Func_Draw	*const Poly_Jump[] = {
	Triangle_Solid, Quad_Solid, Triangle_Solid, Quad_Solid,
	Triangle_Flat, Quad_Flat, Triangle_Flat, Quad_Flat,
	Triangle_Solid, Quad_Solid, Triangle_Solid, Quad_Solid,
	Triangle_Solid, Quad_Solid, Triangle_Solid, Quad_Solid,
	Triangle_Gouraud, Quad_Gouraud, Triangle_Gouraud, Quad_Gouraud,
	Triangle_Gouraud, Quad_Gouraud, Triangle_Gouraud, Quad_Gouraud,
	Triangle_Gouraud, Quad_Gouraud, Triangle_Gouraud, Quad_Gouraud,
	Triangle_Gouraud, Quad_Gouraud, Triangle_Gouraud, Quad_Gouraud,
	Triangle_Texture_Solid, Quad_Texture_Solid, Triangle_EnvTexture_Solid, Quad_EnvTexture_Solid,
	Triangle_Texture_Flat, Quad_Texture_Flat, Triangle_EnvTexture_Flat, Quad_EnvTexture_Flat,
	Triangle_Texture_Gouraud, Quad_Texture_Gouraud, Triangle_EnvTexture_Gouraud, Quad_EnvTexture_Gouraud,
	Triangle_Texture_Gouraud, Quad_Texture_Gouraud, Triangle_EnvTexture_Gouraud, Quad_EnvTexture_Gouraud,
	Triangle_Texture_Solid, Quad_Texture_Solid, Triangle_EnvTexture_Solid, Quad_EnvTexture_Solid,
	Triangle_Texture_Flat, Quad_Texture_Flat, Triangle_EnvTexture_Flat, Quad_EnvTexture_Flat,
	Triangle_Texture_Gouraud, Quad_Texture_Gouraud, Triangle_EnvTexture_Gouraud, Quad_EnvTexture_Gouraud,
	Triangle_Texture_Gouraud, Quad_Texture_Gouraud, Triangle_EnvTexture_Gouraud, Quad_EnvTexture_Gouraud,
	Triangle_TextureZ_Solid, Quad_TextureZ_Solid, Triangle_EnvTexture_Solid, Quad_EnvTexture_Solid,
	Triangle_TextureZ_Flat, Quad_TextureZ_Flat, Triangle_EnvTexture_Flat, Quad_EnvTexture_Flat,
	Triangle_TextureZ_Gouraud, Quad_TextureZ_Gouraud, Triangle_EnvTexture_Gouraud, Quad_EnvTexture_Gouraud,
	Triangle_TextureZ_Gouraud, Quad_TextureZ_Gouraud, Triangle_EnvTexture_Gouraud, Quad_EnvTexture_Gouraud,
	Triangle_TextureZ_Solid, Quad_TextureZ_Solid, Triangle_EnvTexture_Solid, Quad_EnvTexture_Solid,
	Triangle_TextureZ_Flat, Quad_TextureZ_Flat, Triangle_EnvTexture_Flat, Quad_EnvTexture_Flat,
	Triangle_TextureZ_Gouraud, Quad_TextureZ_Gouraud, Triangle_EnvTexture_Gouraud, Quad_EnvTexture_Gouraud,
	Triangle_TextureZ_Gouraud, Quad_TextureZ_Gouraud, Triangle_EnvTexture_Gouraud, Quad_EnvTexture_Gouraud,
	Line, Sphere, Sphere_Transp,
};

/*
 * EntityCreation is aff_obj.asm's EntityCreation: the body's polygons
 * that face the screen, its lines and its spheres in the sort list,
 * sorted by their Z where the body's Info leaves MASK_OBJECT_NO_SORT
 * clear, far to near but in the Z buffer, which takes them near to far
 * where the body is opaque and writes it, then each drawn by its label:
 * 1, or 0 for an empty list.
 */
static S32
EntityCreation(void)
{
	T_BODY_HEADER *h;
	U8 *p, *end;
	U32 *e, flags, w, n, type, info;
	S32 k, nb;
	S16 z;

	memcpy(&flags, &ProcessorFeatureFlags, sizeof flags);
	if (flags & Mmx)
		emms();
	Off_Sort = ListSort;
	Nb_Sort = 0;
	h = (T_BODY_HEADER*)lBody;
	p = lBody + h->OffPolys;
	end = lBody + h->OffLines;
	while (p != end) {
		w = PeekU32(p);
		p += Header;
		n = w >> 16;
		type = w & 0xff;
		if (w & Quad) {
			if (w & Env)
				p = polys(p, n, type, 3, Poly4env, 4);
			else if (type <= POLY_DITHER_TABLE)
				p = polys(p, n, type, 1, Poly4light, 4);
			else
				p = polys(p, n, type, 1, Poly4texture, 4);
		} else if (w & Env)
			p = polys(p, n, type, 2, Poly3env, 3);
		else if (type <= POLY_DITHER_TABLE)
			p = polys(p, n, type, 0, Poly3light, 3);
		else
			p = polys(p, n, type, 0, Poly3texture, 3);
	}
	nb = h->NbLines;
	/*
	 * FIXED: LBA2.DOS and LBA2.EXE count the lines, then the spheres,
	 * down to 0 after each, and from a count below 0 run through memory.
	 * The assembly and the C skip a count of 0 or less.
	 */
	for (k = 0; k < nb; k++, p += Linebytes) {
		z = Obj_ListRotatedPoints[pt(p, 2)].Z;
		if (z > Obj_ListRotatedPoints[pt(p, 3)].Z)
			z = Obj_ListRotatedPoints[pt(p, 3)].Z;
		insert(z, (PeekU32(p) + Polytypes*4)<<24 | (U32)(p - lBody));
	}
	nb = h->NbSpheres;
	for (k = 0; k < nb; k++, p += Spherebytes)
		insert(Obj_ListRotatedPoints[pt(p, 2)].Z, (PeekU32(p) + Polytypes*4 + 1)<<24 | (U32)(p - lBody));
	if (Off_Sort == ListSort)
		return 0;
	if ((h->Info & MASK_OBJECT_NO_SORT) == 0) {
		if (Fill_Flag_ZBuffer == TRUE && (h->Info & MASK_OBJECT_TRANSPARENT) == 0 && Fill_Flag_NZW != TRUE)
			QuickSortInv(ListSort, Off_Sort - 1);
		else
			QuickSort(ListSort, Off_Sort - 1);
	}
	PtrTextures = lBody + h->OffTextures;
	e = ListSort;
	n = Nb_Sort;
	do {
		info = ListSort[MAX_NB_POLYS + (*e & 0xffff)];
		e++;
		/*
		 * FIXED: LBA2.DOS and LBA2.EXE jump through Poly_Jump at any
		 * index, past its 99 entries through the code after it. The
		 * assembly and the C draw nothing there.
		 */
		if (info>>24 < sizeof Poly_Jump / sizeof Poly_Jump[0])
			Poly_Jump[info>>24](info>>24, lBody + (info & 0xffffff));
	} while (--n != 0);
	return 1;
}

/*
 * Return_BodyDisplay is aff_obj.asm's Return_BodyDisplay: TabMat the
 * matrix src turned by alpha, beta, gamma, the body's points turned by
 * it and projected, then where they meet the clip window its normals
 * and its faces' lit and its entities drawn.
 */
static S32
Return_BodyDisplay(TYPE_MAT *src, S32 alpha, S32 beta, S32 gamma)
{
	T_BODY_HEADER *h;

	RotateMatrix(TabMat, src, alpha, beta, gamma);
	h = (T_BODY_HEADER*)lBody;
	RotTransList(TabMat, (TYPE_VT16*)Obj_ListRotatedPoints, (TYPE_VT16*)(lBody + h->OffPoints), h->NbPoints);
	project();
	if (!onscreen())
		return 0;
	LightList(TabMat, ListLights, (TYPE_VT16*)(lBody + h->OffNormales), h->NbNormales);
	LightList(TabMat, ListLights + h->NbNormales, (TYPE_VT16*)(lBody + h->OffNormFaces), h->NbNormFaces);
	return EntityCreation();
}

/*
 * BodyDisplay is aff_obj.asm BodyDisplay: the body obj at x, y, z
 * turned by alpha, beta and gamma, drawn: 1 where some of it meets the
 * clip window, 0 else, its box on the screen in ScreenXMin to
 * ScreenYMax.
 */
S32
BodyDisplay(S32 x, S32 y, S32 z, S32 alpha, S32 beta, S32 gamma, void *obj)
{
	lBody = obj;
	emptybox();
	position(x, y, z);
	return Return_BodyDisplay(&MatriceWorld, alpha, beta, gamma);
}

/*
 * BodyDisplay_AlphaBeta is aff_obj.asm BodyDisplay_AlphaBeta: as
 * BodyDisplay, the body turned by beta and gamma first, then by alpha.
 */
S32
BodyDisplay_AlphaBeta(S32 x, S32 y, S32 z, S32 alpha, S32 beta, S32 gamma, void *obj)
{
	lBody = obj;
	emptybox();
	position(x, y, z);
	RotateMatrix(TabMat + 1, &MatriceWorld, 0, beta, gamma);
	return Return_BodyDisplay(TabMat + 1, alpha, 0, 0);
}

/*
 * @@Transform: the group's points turned by Current_Matrix, their
 * normals and its faces' lit, the pointers past them.
 */
static void
transform(void)
{
	U32 w, n;

	w = PeekU32(PtrGroupes + 4);
	n = w & 0xffff;
	RotTransList(Current_Matrix, (TYPE_VT16*)PtrRotPoints, (TYPE_VT16*)PtrPoints, (S32)n);
	PtrRotPoints += n;
	PtrPoints += Normalbytes*n;
	LightList(Current_Matrix, PtrListLights, (TYPE_VT16*)PtrNormales, (S32)n);
	PtrNormales += Normalbytes*n;
	PtrListLights += n;
	n = w >> 16;
	if (n == 0)
		return;
	LightList(Current_Matrix, PtrListLightsFaces, (TYPE_VT16*)PtrNormFaces, (S32)n);
	PtrListLightsFaces += n;
	PtrNormFaces += Normalbytes*n;
}

/*
 * @@Next_Group: the next group, n left, its matrix its father's turned
 * by the frame's angles, or moved by them turned by it, on the
 * father's point, then transformed.
 */
static void
nextgroup(S32 n)
{
	TYPE_MAT *src;
	T_OBJ_POINT *p;
	U32 w;

	NbGroupes = n;
	PtrGroupes += Groupbytes;
	ListGroupAnim++;
	w = PeekU32(PtrGroupes);
	src = Table_Matrix[w & 0xffff];
	Current_Matrix++;
	p = &Obj_ListRotatedPoints[w >> 16];
	TransX = p->X;
	TransY = p->Y;
	TransZ = p->Z;
	if (ListGroupAnim->Type & TYPE_TRANSLATE) {
		RotatePoint(src, ListGroupAnim->Alpha, ListGroupAnim->Beta, ListGroupAnim->Gamma);
		CopyMatrix(Current_Matrix, src);
		InitMatrixTrans(Current_Matrix, (S32)((U32)X0 + (U32)TransX), (S32)((U32)Y0 + (U32)TransY),
			(S32)((U32)Z0 + (U32)TransZ));
	} else {
		RotateMatrix(Current_Matrix, src, ListGroupAnim->Alpha, ListGroupAnim->Beta, ListGroupAnim->Gamma);
		InitMatrixTrans(Current_Matrix, TransX, TransY, TransZ);
	}
	transform();
}

/*
 * ObjectDisplay is aff_obj.asm ObjectDisplay: the animated object obj
 * drawn as BodyDisplay draws a body, each group of its body by its
 * frame, its texture taken where set and not -1.
 */
S32
ObjectDisplay(T_OBJ_3D *obj)
{
	T_BODY_HEADER *h;
	U8 *body;

	if (obj->Texture != NULL && obj->Texture != (void*)-1)
		ObjPtrMap = obj->Texture;
	emptybox();
	position(obj->X, obj->Y, obj->Z);
	body = obj->Body.Ptr;
	if (TransFctBody != NULL)
		body = TransFctBody(obj->Body.Num);
	lBody = body;
	h = (T_BODY_HEADER*)body;
	ListGroupAnim = (T_GROUP_INFO*)((U8*)obj + offsetof(T_OBJ_3D, CurrentFrame) - sizeof (T_GROUP_INFO));
	PtrPoints = body + h->OffPoints;
	PtrNormales = body + h->OffNormales;
	PtrNormFaces = body + h->OffNormFaces;
	PtrRotPoints = Obj_ListRotatedPoints;
	PtrListLights = ListLights;
	PtrListLightsFaces = ListLights + h->NbPoints;
	NbGroupes = h->NbGroupes;
	PtrGroupes = body + h->OffGroupes;
	Current_Matrix = TabMat;
	TransX = 0;
	TransY = 0;
	TransZ = 0;
	RotateMatrix(Current_Matrix, &MatriceWorld, obj->Alpha, obj->Beta, obj->Gamma);
	InitMatrixTrans(Current_Matrix, TransX, TransY, TransZ);
	transform();
	/*
	 * FIXED: LBA2.DOS and LBA2.EXE count the groups down to 0 after
	 * each, and from a count of 0 or less run through memory. The
	 * assembly and the C go on while more than one is left.
	 */
	while (NbGroupes > 1)
		nextgroup(NbGroupes - 1);
	project();
	if (!onscreen())
		return 0;
	return EntityCreation();
}

/* Init_TestVisible is aff_obj.asm Init_TestVisible: TestVisible set to its form for the CPU, then called */
S32
Init_TestVisible(const U8 *poly)
{
	Chooser_RtnI = (VOID_FUNC*)TestVisibleI;
	Chooser_RtnF = (VOID_FUNC*)TestVisibleF;
	TestVisible = (Func_TestVisible*)Chooser();
	return TestVisible(poly);
}

/*
 * TestVisibleI is aff_obj.asm TestVisibleI: 1, the carry, where a point
 * of the triangle of the polygon at poly is clipped or the sign of
 * (x2-x1)*(y1-y3) - (y2-y1)*(x1-x3) in 32 bits says it faces away, 0
 * where it faces the screen.
 */
S32
TestVisibleI(const U8 *poly)
{
	TYPE_PT *a, *b, *c;
	U32 r;

	if (proj(pt(poly, 2)) == Over || proj(pt(poly, 1)) == Over || proj(pt(poly, 0)) == Over)
		return 1;
	a = &Obj_ListProjectedPoints[pt(poly, 0)];
	b = &Obj_ListProjectedPoints[pt(poly, 1)];
	c = &Obj_ListProjectedPoints[pt(poly, 2)];
	r = (U32)(b->X - a->X)*(U32)(a->Y - c->Y) - (U32)(b->Y - a->Y)*(U32)(a->X - c->X);
	return (S32)(r >> 31);
}

/* TestVisibleF is aff_obj.asm TestVisibleF: TestVisibleI's on the 387, the sign of the float it stores */
S32
TestVisibleF(const U8 *poly)
{
	int16_t x1, y1, x2, y2, x3, y3;
	float f;
	U32 r;

	if (proj(pt(poly, 2)) == Over || proj(pt(poly, 0)) == Over || proj(pt(poly, 1)) == Over)
		return 1;
	x1 = Obj_ListProjectedPoints[pt(poly, 0)].X;
	y1 = Obj_ListProjectedPoints[pt(poly, 0)].Y;
	x2 = Obj_ListProjectedPoints[pt(poly, 1)].X;
	y2 = Obj_ListProjectedPoints[pt(poly, 1)].Y;
	x3 = Obj_ListProjectedPoints[pt(poly, 2)].X;
	y3 = Obj_ListProjectedPoints[pt(poly, 2)].Y;
	fild16(&x1);
	fild16(&y1);
	fild16(&x2);
	fild16(&y3);
	fild16(&y2);
	fild16(&x3);
	fldst(5);
	fsubp(4);
	fldst(4);
	fsubrp(3);
	fsubp(5);
	fsubrp(3);
	fmulp(1);
	fxch(1);
	fmulp(2);
	fsubrp(1);
	fstp32(&f);
	memcpy(&r, &f, sizeof r);
	return (S32)(r >> 31);
}
