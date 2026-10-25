#include <system/adeline.h>
#include <3d/sqrroot.h>

/* the index of x's highest bit set, x not 0, as bsr finds it */
static U32
bsr(U32 x)
{
	U32 i;

	i = 31;
	while ((x & 1u<<i) == 0)
		i--;
	return i;
}

/* QSqr is sqrroot.asm QSqr: the square root of the 64 bits xHigh:xLow, rounded down */
U32
QSqr(U32 xLow, U32 xHigh)
{
	U32 eax, ebx, ecx, edx, esi, edi, c, d;

	eax = xLow;
	edx = xHigh;
	if (edx == 0)
		return Sqr(eax);
	if (edx <= 3)
		goto easy;
	ebx = eax;
	eax = bsr(edx);
	ecx = (33 - eax) & ~1u;	/* the shift that brings the highest pair set into edi */
	edi = edx >> (32 - ecx);
	edx = edx<<ecx | ebx>>(32 - ecx);
	ebx <<= ecx;
	eax += 32;
	ecx = eax >> 1;		/* the pairs left */
	eax = 1;
	edi--;
	goto Sqr_loop;
Sqr_1:
	if (--ecx == 0)
		goto exit;
Sqr_loop:
	c = ebx >> 31;
	ebx <<= 1;
	esi = eax*4 + 1;
	d = edx >> 31;
	edx = edx*2 + c;
	eax = eax*2 + 1;
	edi = edi*2 + d;
	c = ebx >> 31;
	ebx <<= 1;
	d = edx >> 31;
	edx = edx*2 + c;
	edi = edi*2 + d;
	if (edi >= esi) {
		edi -= esi;
		goto Sqr_1;
	}
	eax--;
	if (--ecx != 0)
		goto Sqr_loop;
exit:
	return eax;
easy:
	edi = edx - 1;
	edx = eax;
	ebx = 0;
	ecx = 16;
	eax = 1;
	goto Sqr_loop;
}

/* Sqr is sqrroot.asm Sqr: the square root of x, rounded down, a pair of bits at a time */
U32
Sqr(U32 x)
{
	U32 eax, ebx, ecx, edx, esi, c;

	eax = x;
	if (eax <= 3)
		goto Sqr_0_1;
	ebx = eax;
	eax = bsr(eax);
	ecx = (33 - eax) & ~1u;	/* the shift that brings the highest pair set into edx */
	edx = ebx >> (32 - ecx);
	ebx <<= ecx;
	ecx = eax >> 1;		/* the pairs left */
	eax = 1;
	edx--;
	goto Sqr_loop;
Sqr_1:
	if (--ecx == 0)
		goto exit;
Sqr_loop:
	c = ebx >> 31;
	ebx <<= 1;
	esi = eax*4 + 1;
	edx = edx*2 + c;
	c = ebx >> 31;
	ebx <<= 1;
	edx = edx*2 + c;
	eax = eax*2 + 1;
	if (edx >= esi) {
		edx -= esi;
		goto Sqr_1;
	}
	eax--;
	if (--ecx != 0)
		goto Sqr_loop;
exit:
	return eax;
Sqr_0_1:
	if (eax != 0)
		eax = 1;
	return eax;
}
