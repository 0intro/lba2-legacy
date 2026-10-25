/*
 * The port's data, shared by sdl.c, which reads SDL's headers alone, and
 * the files that stand for DOS, which read the game's (sys/compat.h
 * first). <stdint.h> before it.
 */

#define USED(x)		((void)(x))
#define nelem(a)	(sizeof(a)/sizeof((a)[0]))

enum
{
	Ahead = 8,	/* the CD's frames handed on before the clock passes them */
	Vgaw = 640,	/* VESA mode 101h's lines and their bytes */
	Vgah = 480,
	Ngame = 8,	/* the game's directories, at most */
	Ncd = 8,	/* the CDs */
	Nrow = 6,	/* an install's binds of its own folders at most (install.c) */
};

typedef struct Vga Vga;

/*
 * the video card as a linear frame buffer shows it: its memory, made
 * for Wide_X by 480 lines (video.c), of which the mode shows Screen_X
 * by 480, its lines Screen_X apart, and its DAC of 6-bit values
 */
struct Vga
{
	uint8_t	*vram;
	uint8_t	dac[256][3];
};

/* The calls files.c's writer makes of its lock, sdl.c's (setwriter) */
enum
{
	Wlock,
	Wunlock,
	Wwait,		/* the lock given up until a wake, then taken back */
	Wwake,		/* every waiter woken */
};

/* sys/lba2.cfg's bytes and a 0, made by the Makefile: the program's own text of lba2.cfg (sdl.c) */
extern uint8_t	lba2cfg[];

/* sys/icon/lba2.bmp's nlba2bmp bytes and a 0, made by the Makefile: the window's icon (sdl.c) */
extern uint8_t	lba2bmp[];
extern uint32_t	nlba2bmp;

/* an MP3 or Ogg Vorbis file's decoder (decode.c) */
typedef struct Decoder Decoder;

/* a CD's image, a cue sheet and its files or an ISO (cdimage.c) */
typedef struct Image Image;

extern Vga	vga;	/* the video card (video.c) */
extern int32_t	Wide_X;	/* the widest screen the run takes, the display's shape (video.c) */
extern int32_t	Screen_X;	/* the screen's width, 640 or Wide_X (video.c) */
extern int32_t	AsciiMode;	/* keyb.c's: the keys passed to the BIOS's buffer too, for GetAscii */
extern int32_t	EnableGamepad;	/* lba2.cfg's GamePad: 1 for the Classic's input (global.c) */
extern int32_t	FullScreen;	/* initmode.c's: the screen on the whole display */
extern int32_t	FlagIntegerScaling;	/* video.c's: lba2.cfg's IntegerScaling, the screen scaled by whole multiples */
extern int32_t	DesiredDisplayNum;	/* video.c's: lba2.cfg's DesiredDisplayNum, the display the window opens on, from 0 */
extern int32_t	DisableAltF4;	/* syskeys.c's: F4 refused while Alt is down */
extern int32_t	DisableWindowsKeys;	/* syskeys.c's: the Windows keys refused on the whole display */
extern volatile uint32_t	TimerSystemHR;	/* timerdos.c's: the game's clock in ms, always running */
extern volatile uint32_t	TimerRefHR;	/* timerdos.c's: the game's clock in ms, but while TimerLock is set */
extern volatile int32_t	TimerLock;	/* timerdos.c's: TimerRefHR held */
extern int32_t	TimerMs;	/* timerdos.c's: DisplaySync on, the two counts left to the port's clock (timer.c) */
