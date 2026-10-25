/* compat.c */
int	watcomstricmp(const char*, const char*);
int	watcomstrnicmp(const char*, const char*, size_t);
char*	watcomstrupr(char*);

/* cdimage.c */
Image*	imageopen(char*, char*, int);
void	imageclose(Image*);
int	imagefile(Image*, char*, uint32_t*, uint32_t*);
int	imagedir(Image*, char*);
uint32_t	imageread(Image*, uint32_t, uint32_t, uint8_t*, uint32_t);
int	imagelist(Image*, char*, void(*)(void*, char*, int, uint32_t, uint16_t, uint16_t), void*);
char*	imagelabel(Image*);
uint32_t	imageaudio(Image*, int32_t);
int	imagecoded(Image*, int32_t);
int32_t	tracknum(const char*);
uint32_t	imagetrackread(Image*, int32_t, uint64_t, uint8_t*, uint32_t);

/* decode.c */
Decoder*	decopen(const char*);
void	decinfo(Decoder*, uint32_t*, uint32_t*, uint64_t*);
uint64_t	decread(Decoder*, int16_t*, uint64_t);
int	decseek(Decoder*, uint64_t);
void	decclose(Decoder*);

/* files.c */
void	setpref(char*);
void	setdirs(char*, char**, int, char**, int);
void	bindcds(char**, int);
int	bindpath(int, char*, char*, char*, int);
int	bindimage(int, char*, char*, char*, char*, int);
int	bindfile(int, char*, char*, int, char*, int);
int	bindtext(int, char*, const char*, char*, int);
int	setprogdir(const char*);
void	bindconfig(char*, const char*);
int	findhost(const char*, const char*, char*, int);
int32_t	FileReadOnly(char*);
int	portcoded(int);
int	codedplaces(char*, int);
void	setwriter(void(*)(int));
void	writer(void);
int	stepwrite(void);
void	warmgame(void);
void	endwrites(void);

/* install.c */
char*	startin(char*, const char*, char**, int, const char*);
void	setdrives(int);
#ifndef _WIN32
int	cdmount(char*, char*, int);
#endif

/* mem.c */
void	meminit(void);

/* video.c */
void	wideinit(int, int);
int32_t	SetFullScreen(int32_t);
int32_t	SetSmoothScaling(int32_t);
int32_t	SetWideScreen(int32_t);

/* sys.c */
int32_t	readdisplaynum(void);
int32_t	gamekey(char*);
char*	gamekeyname(int);

/* sdl.c */
void	fatal(char*, ...);
#ifdef __GNUC__
__attribute__((noreturn))
#endif
void	portexit(int);
uint64_t	sdlnanos(void);
void	sdlsleep(uint64_t);
void	sdlshow(void);
void	sdldesktop(int*, int*);
void	sdldisplay(void);
void	setdisplay(int, int);
uint64_t	sdlwindowframe(void);
uint64_t	sdlrefresh(void);
void	setrefresh(uint64_t);
void	sdlvsync(int);
void	sdlscreen(void);
void	sdlfilter(int);
void	sdlsize(void);
void	sdlfullscreen(int);
void	sdlgamepad(void);
void	sdlpadclear(void);
void	sdlpoll(void);
void	sdlwave(const uint32_t*, int, int);
void	sdlcd(const void*, int);
void	sdlcdstop(void);
void	sdlcdgain(float);
void	sdllate(void);

/* wide.c */
int32_t	screenwidth(int, int);

/* timer.c */
void	LockVMMTimer(void);
void	clockinit(void);
void	setpit(uint32_t);
uint32_t	pitcount(void);
uint64_t	clocknow(void);
void	pump(void);
void	idle(void);
uint64_t	pumps(void);
uint32_t	shown(void);
void	vsync(void);
void	framesync(void);
uint64_t	framepace(uint64_t, uint64_t);
int	vsyncframes(uint64_t, uint64_t);
void	displayvsync(void);
int32_t	SetDisplaySync(int32_t);

/* mss.c: MSS's timer service, at each of the PIT's interrupts */
void	pitirq(void);

/* cd.c */
void	cdtick(uint64_t);

/* dig.c */
const void*	digimage(uint32_t*);
uint64_t	dignext(void);
void	digturn(void);

/* replay.c */
void	recordinput(char*);
void	recorddisplay(int, int);
void	playinput(char*);
int	playing(void);
void	keyin(int);
void	wordin(int);
void	padin(int, int);
void	replay(uint64_t);
void	sumto(char*);
uint32_t	crc(uint32_t, const uint8_t*, size_t);
void	shotat(uint32_t, uint32_t, uint32_t);
void	summed(uint32_t, uint64_t);
void	summedwave(uint64_t, const uint32_t*, int, const uint8_t*, int);
void	summedcd(uint64_t, const uint8_t*, int);
void	waveto(char*);

/* keyb.c */
void	xtcode(int);
void	biosword(int);
void	PadButton(int, int);
void	padrepeat(void);

/* syskeys.c */
int	refusealtf4(void);
int	refusewinkeys(void);
int	hookkey(uint32_t, uint32_t);
int	altf4(int);
int	altf4word(int);
void	hookkeys(int);

/* mouse.c */
void	mousemoved(int, int, int, int);
void	mousebutton(int, int);

/* the game's main, which sys/compat.h renames */
int	lbamain(int, char**);

/* lib386/system/n_malloc.c */
void*	NormMalloc(uint32_t);
