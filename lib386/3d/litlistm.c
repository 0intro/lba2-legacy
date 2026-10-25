#include <stdint.h>
#include <mmx.h>
#include <system/adeline.h>
#include <3d/datamat.h>
#include <3d/camera.h>
#include <3d/light.h>
#include <3d/irot3d.h>

/* the word v at p, its first byte the lowest */
static void
put16(U8 *p, U32 v)
{
	p[0] = (U8)v;
	p[1] = (U8)(v >> 8);
}

/*
 * LightListM is litlistm.asm LightListM: Dst the light in 8.8 on each of
 * the NbPt normals of Src on MMX, the dot product of the normal and the
 * light's vector turned back by Mat in words, 0 where it is below 0,
 * four normals at a time, then the rest one by one. The four take their
 * products' upper words by a shift and a mask, mask the eight bytes the
 * assembly keeps on its stack. The one by one take them by psrad. s and
 * d are the lists' places the assembly counts from by c, in bytes.
 */
void
LightListM(TYPE_MAT *Mat, S16 *Dst, TYPE_VT16 *Src, S32 NbPt)
{
	static const U8 mask[8] = { 0, 0, 0xff, 0xff, 0, 0, 0, 0 };
	U8 *s, *d;
	S32 c, rest;

	if (NbPt == 0)
		return;
	/*
	 * FIXED: the assembly takes its count by fours and the rest, and
	 * from a count below 0 runs through memory. The C returns at once.
	 */
	if (NbPt < 0)
		return;
	InverseRotatePointM(Mat, CameraXLight, CameraYLight, CameraZLight);
	rest = NbPt;
	c = NbPt & ~3;
	movdt(7, ((U32)X0 & 0xffff) | (U32)Y0<<16);
	d = (U8*)Dst + 2*c;
	c += c;
	movdt(6, (U32)Z0 & 0xffff);
	s = (U8*)Src + 4*c;
	movdt(2, 0x80008000);
	punpckldq(7, 6);
	punpckldq(2, 2);
	c = -c;
	if (c == 0)
		goto one;
	movqld(6, s+4*c);
	movqld(5, s+4*c+8);
	pmaddwd(6, 7);
	movqld(4, s+4*c+16);
	pmaddwd(5, 7);
	movqld(3, s+4*c+24);
	pmaddwd(4, 7);
	goto enter;
four:
	movqld(6, s+4*c);
	paddd(3, 5);
	pandm(3, mask);
	psrld(4, 16);
	por(0, 1);
	por(4, 3);
	movqld(5, s+4*c+8);
	punpckldq(0, 4);
	movqld(4, s+4*c+16);
	paddw(0, 2);
	psubusw(0, 2);
	pmaddwd(6, 7);
	movqld(3, s+4*c+24);
	pmaddwd(5, 7);
	movqst(d+c-8, 0);
	pmaddwd(4, 7);
enter:
	movq(0, 6);
	pmaddwd(3, 7);
	psrlq(0, 32);
	movq(1, 5);
	paddd(0, 6);
	psrlq(1, 32);
	psrld(0, 16);
	paddd(1, 5);
	pandm(1, mask);
	movq(6, 4);
	psrlq(4, 32);
	movq(5, 3);
	paddd(4, 6);
	psrlq(3, 32);
	c += 8;
	if (c != 0)
		goto four;
	paddd(3, 5);
	por(0, 1);
	pandm(3, mask);
	psrld(4, 16);
	por(4, 3);
	punpckldq(0, 4);
	paddw(0, 2);
	psubusw(0, 2);
	movqst(d-8, 0);
	rest &= 3;
	if (rest == 0)
		return;
one:
	do {
		movqld(0, s);
		pmaddwd(0, 7);
		s += 8;
		movq(6, 0);
		d += 2;
		psrlq(0, 32);
		rest--;
		paddd(0, 6);
		psrad(0, 16);
		paddw(0, 2);
		psubusw(0, 2);
		put16(d-2, movdf(0));
	} while (rest != 0);
}
