#include <stddef.h>
#include <stdint.h>
#include <system/adeline.h>
#include <svga/dirtybox.h>
#include <svga/vesa.h>
#include <svga/blitbov.h>
#include <svga/copybov.h>
#include <svga/cleabov.h>

/*
 * What lib386/svga's translations take of the routines that drive the
 * VESA window, which the port replaces: vesa.asm's VESAMode, which the
 * tests set, and the forms of blitbovi.asm, copybovi.asm, cleabovi.asm
 * and their kin, which write through the window and the bank its faults
 * switch. Here each form stands in by setting vesacalled to its number,
 * 1 to 9, for the tests to tell which one their dispatcher called.
 */
U32	VESAMode;
int	vesacalled;

/*
 * sys/video.c's widths of the screen, 1997's 640 here, which the
 * translations read through sys/compat.h's CENTRE_ECRAN_X (grille_a.c's
 * Map2Screen).
 */
int32_t	Wide_X = 640;
int32_t	Screen_X = 640;

void
BlitBoxVESAI(void *dst, void *src)
{
	(void)dst;
	(void)src;
	vesacalled = 1;
}

void
BlitBoxVESAF(void *dst, void *src)
{
	(void)dst;
	(void)src;
	vesacalled = 2;
}

void
BlitBoxVESAM(void *dst, void *src)
{
	(void)dst;
	(void)src;
	vesacalled = 3;
}

void
CopyBoxVESAI(void *dst, void *src, U32 *TabOffDst, T_BOX *box)
{
	(void)dst;
	(void)src;
	(void)TabOffDst;
	(void)box;
	vesacalled = 4;
}

void
CopyBoxVESAF(void *dst, void *src, U32 *TabOffDst, T_BOX *box)
{
	(void)dst;
	(void)src;
	(void)TabOffDst;
	(void)box;
	vesacalled = 5;
}

void
CopyBoxVESAM(void *dst, void *src, U32 *TabOffDst, T_BOX *box)
{
	(void)dst;
	(void)src;
	(void)TabOffDst;
	(void)box;
	vesacalled = 6;
}

void
ClearBoxVESAI(void *dst, U32 *TabOffDst, T_BOX *box)
{
	(void)dst;
	(void)TabOffDst;
	(void)box;
	vesacalled = 7;
}

void
ClearBoxVESAF(void *dst, U32 *TabOffDst, T_BOX *box)
{
	(void)dst;
	(void)TabOffDst;
	(void)box;
	vesacalled = 8;
}

void
ClearBoxVESAM(void *dst, U32 *TabOffDst, T_BOX *box)
{
	(void)dst;
	(void)TabOffDst;
	(void)box;
	vesacalled = 9;
}
