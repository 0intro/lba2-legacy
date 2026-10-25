#include <stdint.h>
#include <smacker/rad.h>
#include <smacker/smk.h>

/*
 * Smacker 3.0h's routines on DOS, smkasm.asm. Its timer (L8bee0, which
 * programs the PIT or asks VMM's VxD, L8bfa0 and L8bfc0, which read
 * them) and its files (L8c000 to L8c121, DOS's calls through int 21h)
 * drive the hardware: they stay in assembly, and the port gives those
 * smkc calls, which smk.h declares.
 */

/* Ld08f4 is smkasm.asm Ld08f4: what the timer adds to the BIOS's ticks, 1 when VMM's VxD keeps the time, 0 before it starts */
U32	Ld08f4;

/* Ld08f8 is smkasm.asm Ld08f8: the time last read, the BIOS's ticks or VMM's milliseconds */
U32	Ld08f8;

/* Ld08fc is smkasm.asm Ld08fc: what starts the timer, which SmackOpen calls */
void	(*Ld08fc)(void) = L8bee0;

/* L11fc36 is smkasm.asm L11fc36 to L11fc3a: VMM's VxD's entry, offset and segment */
U16	L11fc36;
U16	L11fc38;
U16	L11fc3a;

/* L8bf90 is smkasm.asm L8bf90, which returns at once: the sound's end when the timer is DOS's */
void
L8bf90(void)
{
}
