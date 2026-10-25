#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <system/adeline.h>
#include <system/deffile.h>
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

typedef struct Gamekey Gamekey;

/* a key of lba2.cfg the game's own code reads, and its default */
struct Gamekey
{
	char	*key;
	int32_t	dflt;
};

/*
 * gamekeys: the keys of lba2.cfg the game's own code reads
 * (sources/perso.c), each with its default, the value sys/lba2.cfg holds
 * (cfgtest holds the two to each other)
 */
static Gamekey	gamekeys[] = {
	{"GamePad", 1},
	{"AutoCameraCenter", 1},
	{"SeamlessCubeChange", 1},
	{"RaiseMagicAddPenguins", 1},
	{"VideoFullScreen", 1},
	{"AdvancedOptions", 1},
};

/* gamekey: the value lba2.cfg gives the key key of gamekeys, its default where the file leaves it out */
int32_t
gamekey(char *key)
{
	Gamekey *k;

	for (k = gamekeys; k < gamekeys + nelem(gamekeys); k++)
		if (strcmp(k->key, key) == 0)
			return DefFileBufferReadValueDefault(key, k->dflt);
	fatal("no game's key %s", key);
	return 0;
}

/* gamekeyname: the key of gamekeys n, NULL past the last */
char*
gamekeyname(int n)
{
	if (n < 0 || n >= (int)nelem(gamekeys))
		return NULL;
	return gamekeys[n].key;
}

/*
 * readplatform: the port's own keys of lba2.cfg, which the game's
 * ReadConfigFile asks for before the window shows, as LBA1's port
 * reads its own in InitAdelineSystem.
 */
void
readplatform(void)
{
	/*
	 * FEATURE: Alt+F4 refused where DisableAltF4 is 1, F4 pressed
	 * while Alt is down kept from the game and SDL's close on it off,
	 * and the Windows keys refused on the whole display where
	 * DisableWindowsKeys is 1, both 1 by default. Taken from LBA1
	 * Legacy, as LbaWin 0.8.1 made them.
	 */
	DisableAltF4 = DefFileBufferReadValueDefault("DisableAltF4", 1);
	DisableWindowsKeys = DefFileBufferReadValueDefault("DisableWindowsKeys", 1);
	/*
	 * FEATURE: the wide screen where WideScreen is 1, the default, 480
	 * lines high and as wide as the display's shape, and 640x480 with
	 * 0. The port's own.
	 */
	WideScreen = DefFileBufferReadValueDefault("WideScreen", 1) != 0;
	SetWideScreen(WideScreen);
	/*
	 * FEATURE: the screen on the whole display where FullScreen is 1,
	 * the Classic's key and the default, and in the port's window with
	 * 0. The window, made hidden, is shown here, as the Classic's
	 * DetectInitVESAMode shows its own. Taken from the Classic 3.2.4.
	 */
	FullScreen = DefFileBufferReadValueDefault("FullScreen", 1);
	SetFullScreen(FullScreen);
}
