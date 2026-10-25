#include <stddef.h>
#include <stdint.h>
#include "dat.h"
#include "fns.h"

/*
 * FEATURE: the wide screen, lba2.cfg's WideScreen: the screen 480 lines
 * high and as wide as the display's shape, the scene filling it and the
 * interface keeping 640x480 in its middle. The port's own.
 */

enum
{
	Minw = 640,	/* the game's screen */
	Maxw = MAX_SCREEN_X,	/* the widest the 1997 code's tables take */
	Height = 480,	/* the screen's lines */
};

/*
 * screenwidth: the width of a screen 480 lines high of the shape of a
 * display dw by dh, at most Maxw, rounded down to a multiple of 8, as
 * Adeline's library asks of a screen's width (its boxes align to 8
 * pixels), and at least 640: 848 on 16:9, 768 on 16:10, 1144 on 21:9,
 * 1704 on 32:9, 640 for a display of 4:3 or narrower, or of 0 by 0.
 */
int32_t
screenwidth(int dw, int dh)
{
	int64_t w;

	if (dw <= 0 || dh <= 0)
		return Minw;
	w = (int64_t)Height*dw / dh;
	if (w > Maxw)
		w = Maxw;
	w &= ~(int64_t)7;
	if (w < Minw)
		w = Minw;
	return (int32_t)w;
}
