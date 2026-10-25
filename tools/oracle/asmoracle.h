/* asmoracle.c's, for the tests of a*.c */

typedef struct Test Test;

/*
 * a test: what it is called on the command line, what runs it, and the
 * game's files it reads, NULL for none. Its fields are pointers alone,
 * laid out alike in the tests, which sys/compat.h packs, and in
 * asmoracle.c, which it does not.
 */
struct Test
{
	char	*name;
	void	(*run)(void);
	char	*data;
};

#define nelem(a)	(sizeof (a) / sizeof (a)[0])

extern int	exhaustive;	/* -x: as many inputs as there are, where a test can */
extern char	*gamedir;	/* -g: the game's directory, for the tests on its data */
extern int	replaying;	/* ours alone, held to the digests of a run on the image */

uintptr_t	sym(char*);
void	digest(const void*, size_t);
int	same(const void*, const void*, size_t);
uint32_t	rnd(void);
int32_t	rndin(int32_t, int32_t);
void	regsinit(Regs*);
void	fpuenter(void);
void	fpuleave(void);
extern uint16_t	fpucw;	/* the control word fpuenter loads */
extern int	fpummx;	/* whether fpuenter and x87reset leave the 387 in MMX's state, its registers fpuregs */
extern uint8_t	fpuregs[8][10];
extern uint8_t	fpusaved[108];	/* the 387 as fpuleave found it */
void	x87reset(void);
void	fpuclean(void);
void	cpuwords(uint32_t, uint32_t);
int	fpusame(char*);
int	regsame(char*, Regs*, Regs*, uint32_t);
void	*hqr(char*, int, uint32_t*);	/* hqr.c's: an entry of the game's file, malloc'd */
void	*hqrpacked(char*, int, uint32_t*, uint32_t*, int*);
int	hqrentries(char*);
void	*lowalloc(size_t);	/* low.c's: memory below 2 GB, for pointers kept in 32 bits */

/*
 * a3d.c's and apoly.c's, for aobj.c's tests of aff_obj.asm, which calls
 * lib386/3d and draws through lib386/pol_work
 */
void	a3dstart(void);
void	a3dback(void);
void	a3dset(char*, const void*, size_t);
int	a3dsame(char*);
void	a3dours(int);
void	polyenter(void);
void	polyleave(void);
void	polyscreen(uint32_t);
void	polybufs(uint8_t**, uint16_t**, uint8_t**, uint8_t**);
void	polyregion(char*, uintptr_t, const void*, uint32_t, uint32_t);
void	polysetraw(void*, uint32_t);
void	polysetptr(void*, void*);
void	polysetrnd(void*);
void	polycolor(int32_t, int32_t);
int	polysafe(const void*, int, int32_t);
void	polyours(int);
int	polyboth(void (*)(int, void*), void*, char*);

/*
 * amss.c's, for asmk.c's tests of smkmss.asm, which plays Smacker's
 * sound through MSS: MSS started on both sides, the test's digital
 * driver installed or its image given, the drivers the sides installed
 * themselves taken, the image called with the test's PC, the driver
 * served, blocks named alike, both sides compared, MSS shut down
 */
int	mssdigup(int, uint32_t*, void**);
void	*mssdigimage(uint32_t*);
void	mssdigset(uint32_t, void*);
void	mssimage(int);
void	mssdigserve(int, int, int);
void	mssblock(int, void*, uint32_t);
int	mssdigsame(char*);
void	mssdigdown(void);

/*
 * fault.c: the image's port I/O, CLI, STI and INT, which fault in a
 * process, done for a test through out, in and intr
 */
void	faulton(void (*out)(uint32_t port, uint32_t v), uint32_t (*in)(uint32_t port), void (*intr)(int n, Regs *r, uint32_t *flags));
void	faultoff(void);

/* the registers of Regs, as bits for regsame's mask */
enum
{
	REAX = 1<<0,
	REBX = 1<<1,
	RECX = 1<<2,
	REDX = 1<<3,
	RESI = 1<<4,
	REDI = 1<<5,
	REBP = 1<<6,
};

/* the tests of each file */
extern Test	fputests[];
extern int	nfputests;
extern Test	a3dtests[];
extern int	na3dtests;
extern Test	apragmatests[];
extern int	napragmatests;
extern Test	awatcomtests[];
extern int	nawatcomtests;
extern Test	atimertests[];
extern int	natimertests;
extern Test	apolytests[];
extern int	napolytests;
extern Test	asvgatests[];
extern int	nasvgatests;
extern Test	asystests[];
extern int	nasystests;
extern Test	aanimtests[];
extern int	naanimtests;
extern Test	asrctests[];
extern int	nasrctests;
extern Test	aobjtests[];
extern int	naobjtests;
extern Test	amsstests[];
extern int	namsstests;
extern Test	asmktests[];
extern int	nasmktests;
