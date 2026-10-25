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

/*
 * FEATURE: readdisplaynum: lba2.cfg's DesiredDisplayNum, the display the
 * window opens on, the nth of SDL's counted from 0, 0 where the key is
 * missing, as the Classic 3.2.4's ReadVideoSettings reads it
 * (TLBA2C.exe 0x49dfb0), read in a block of the deffile's own before
 * the game reads the file, as the window's display gives the wide
 * screen its shape before the game starts. Taken from the Classic
 * 3.2.4.
 */
int32_t
readdisplaynum(void)
{
	if (!DefFileBufferInit("LBA2.CFG", NULL, 0))
		return 0;
	return DefFileBufferReadValueDefault("DesiredDisplayNum", 0);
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
	{"LongSaveNames", 1},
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
	 * FEATURE: the screen scaled bilinearly where SmoothScaling is 1,
	 * the default, as the Classic scales it, and in pixel art with 0.
	 * Taken from the Classic 3.2.4.
	 */
	SetSmoothScaling(DefFileBufferReadValueDefault("SmoothScaling", 1));
	/*
	 * FEATURE: IntegerScaling, the screen scaled by whole multiples of
	 * itself at 1, and to the window's height or width at 0, the
	 * default. The port's own.
	 */
	FlagIntegerScaling = DefFileBufferReadValueDefault("IntegerScaling", 0) != 0;
	/*
	 * FEATURE: where DisplaySync is 1, the default, the game's frames
	 * paced by the display's refresh, n of its frames for each where n
	 * of them last VGA's 59.94 Hz frame within 1%, VGA's frame
	 * otherwise, the presents synchronized with the display, and the
	 * clock moved a millisecond at a time, and with 0 VGA's frame,
	 * presents as they come and the timer's steps of 5 ms. vsync taken
	 * from the Classic 3.2.4, the clock from LBA2.EXE, the pace the
	 * port's own.
	 */
	SetDisplaySync(DefFileBufferReadValueDefault("DisplaySync", 1));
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
