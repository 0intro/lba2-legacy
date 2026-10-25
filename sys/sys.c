#include <stddef.h>
#include <stdint.h>
#include <system/adeline.h>
#include <system/dossys.h>
#include "dat.h"
#include "fns.h"

/*
 * lib386/system/dossys.c's ManageEvents, which the game calls through
 * ManageSystem and ManageKeyboard where it waits on the keys and as it
 * loads, and which calls ManageProc, the stream's (lib386/ail/stream.c).
 * Here the waits take SDL's events and give the time back.
 */

PTR_VOID_FUNC	ManageProc;

/* ManageEvents is dossys.c's ManageEvents, after an idle. */
void
ManageEvents(void)
{
	idle();
	if (ManageProc != NULL)
		ManageProc();
}
