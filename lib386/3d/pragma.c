#include <stdint.h>
#include <system/adeline.h>
#include <3d/regle3.h>
#include <3d/move.h>

/*
 * The code of regle3.h's and move.h's pragmas, which Watcom put in place
 * of each call, as functions for the port.
 */

/* BoundRegleTrois is regle3.h's BoundRegleTrois: RegleTrois held to Val1 and Val2 */
S32
BoundRegleTrois(S32 Val1, S32 Val2, S32 NbSteps, S32 CurrentStep)
{
	int64_t q;

	if (CurrentStep <= 0)
		return Val1;
	if (CurrentStep >= NbSteps)
		return Val2;
	q = (int64_t)(S32)((U32)Val2 - (U32)Val1) * CurrentStep / NbSteps;
	return (S32)((U32)q + (U32)Val1);
}

/* GetDeltaAccMove is move.h's GetDeltaAccMove: the thousands of *acc taken out of it, 0 below a thousand */
S32
GetDeltaAccMove(S32 *acc)
{
	S32 a;

	a = PeekS32(acc);
	if (a < 1000 && a > -1000)
		return 0;
	PokeS32(acc, a % 1000);
	return a / 1000;
}

/*
 * AdjustSpeedAngle is move.h's AdjustSpeedAngle: speed turned the way
 * that goes the short way round from start to end, 0 where they meet.
 */
S32
AdjustSpeedAngle(S32 speed, S32 start, S32 end)
{
	S32 d;
	U32 v;

	d = (end & 4095) - (start & 4095);
	if (d == 0)
		return 0;
	v = (U32)speed;
	if (d < 0) {
		d = -d;
		v = 0 - v;
	}
	if (d >= 2048)
		v = 0 - v;
	return (S32)v;
}
