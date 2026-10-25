# Makefile builds Little Big Adventure 2 from Adeline's 1997 sources, for
# the target that OS, ARCH and CC name, into build/<target>. Plain make
# lists the goals.

# OS, ARCH and CC name the target: linux or windows, 386 or amd64, and
# gcc or clang, the game on SDL3, or dos or windows, 386, and watcom
# (Watcom C/C++ 10.6 and 11.0, which built them), the CD's LBA2.DOS of
# July 3, 1997 and its LBA2.EXE of June 25. FIXES=1 builds a watcom
# target with the fixes of their faults, which the code holds under
# FIXES and the port takes always. SANITIZE=ubsan or SANITIZE=asan adds
# a sanitizer to a linux-amd64 target.
OS=linux
ARCH=amd64
CC=gcc
FIXES=
SANITIZE=

# LBA2TMP holds the game's files, the records, the downloads and the
# tools, by default ../lba2-tmp beside the tree, and the scripts the
# recipes run read it from the environment. GAMEDIR is the game's
# directory there, the EU CD's LBA2. The recipes' PWD is the tree's path
# as make has it, CURDIR, which gcc records as the build's directory and
# mk/port.mk's map takes out, where a symbolic link leading to the tree
# gave the shell's another path.
LBA2TMP?=../lba2-tmp
override LBA2TMP:=$(abspath $(LBA2TMP))
export LBA2TMP
export PWD:=$(CURDIR)
GAMEDIR=$(LBA2TMP)/cd/eu/files/LBA2

# TARGETS lists the targets, each named as its directory.
TARGETS=\
	linux-386-gcc\
	linux-amd64-gcc\
	linux-386-clang\
	linux-amd64-clang\
	windows-386-gcc\
	windows-amd64-gcc\
	dos-386-watcom\
	windows-386-watcom\

ifneq ($(filter command% environment%,$(origin TARGET)),)
$(error TARGET names the build that OS, ARCH and CC give: make lists them)
endif
ifeq ($(filter $(OS)-$(ARCH)-$(CC),$(TARGETS)),)
$(error no target $(OS)-$(ARCH)-$(CC): the targets are $(strip $(TARGETS)))
endif
ifneq ($(filter-out 1,$(FIXES)),)
$(error FIXES=1 or nothing, where FIXES=$(FIXES))
endif
ifneq ($(FIXES),)
ifneq ($(CC),watcom)
$(error FIXES=1 builds CC=watcom alone: the port takes the fixes always)
endif
endif
ifneq ($(filter-out ubsan asan,$(SANITIZE)),)
$(error SANITIZE=ubsan or SANITIZE=asan, where SANITIZE=$(SANITIZE))
endif
ifneq ($(SANITIZE),)
ifneq ($(OS)-$(ARCH),linux-amd64)
$(error SANITIZE builds a linux-amd64 target alone)
endif
endif

# TARGET names the build, O its directory, D its distribution, the
# folder dist builds, and ARCHIVE that folder's archive: a gzipped tar
# file for Linux, a zip file for Windows and DOS. DATE is the time of
# LBA2.DOS's build in UTC, its version string's 16:37:50 in France: the
# archives' files take it.
TARGET=$(OS)-$(ARCH)-$(CC)$(if $(FIXES),-fixes)$(SANITIZE:%=-%)
O=build/$(TARGET)
D=dist/$(TARGET)
ARCHIVE_linux=.tar.gz
ARCHIVE_windows=.zip
ARCHIVE_dos=.zip
ARCHIVE=dist/lba2-$(TARGET)$(ARCHIVE_$(OS))
DATE=1997-07-03T14:37:50Z

# make keeps the target's variables out of the recipes' environment.
unexport OS ARCH CC FIXES SANITIZE

.DELETE_ON_ERROR:
.PHONY: usage fetch all dist test check c99 replay oracles vectors asan lint clean

# usage lists the goals.
usage::
	@echo 'usage: make goal ... [OS=linux|windows|dos] [ARCH=386|amd64]'
	@echo '                     [CC=gcc|clang|watcom] [FIXES=1] [SANITIZE=ubsan|asan]'
	@echo ''
	@echo 'the target that OS, ARCH, and CC name (linux, amd64, gcc unless given):'
	@echo '  fetch        install the tools the target needs into LBA2TMP (mk/fetch.mk)'
	@echo '  all          build the programs and the unit tests into build/<os>-<arch>-<cc>'
	@echo '  dist         build its distribution into dist/<os>-<arch>-<cc>, the programs'
	@echo '               and their licences, and the archive of that folder'
	@echo '  test         run the tests that need the tree alone'
	@echo "  check        run lint and test, then the tests on the game's files in LBA2TMP"
	@echo "  c99          compile the C as C99, by the port's compiler or OpenWatcom's"
	@echo "  replay       build asmreplay, the oracle's tests without LBA2.DOS's image"
	@echo ''
	@echo 'the targets:'
	@echo '  $(wordlist 1,4,$(TARGETS))'
	@echo '  $(wordlist 5,8,$(TARGETS))'
	@echo '  and with FIXES=1 dos-386-watcom-fixes and windows-386-watcom-fixes'
	@echo ''
	@echo 'the tree:'
	@echo '  oracles      build asmoracle into build/oracle'
	@echo "  vectors      record the oracle's digests in tools/oracle/vectors (dos-386-watcom-fixes)"
	@echo '  asan         build asmoracle-asan, asmoracle under AddressSanitizer, into build/oracle'
	@echo "  lint         check the tree's rules a program can"
	@echo '  clean        remove build/ and dist/'

# LIB386's libraries, each one's members in its makefile's order, those
# one program alone links in a list of that program's, _dos for LBA2.DOS
# and _windows for LBA2.EXE. ail's makefile is empty: its members are
# the modules of its directory either build compiles. GAME_dos lists
# LBA2.DOS's game in the order FILE *.obj reads its objects from an NTFS
# directory, by their names in upper case, and GAME_windows LBA2.EXE's
# in lba2.lk1's order, 3DEXT's modules among them. MSS 3.6B and Smacker
# 3.0h are LBA2.DOS's, and EXT 3DEXT's, which no makefile of the release
# builds.
LIBS=\
	system\
	svga\
	pol_work\
	3d\
	object\
	menu\
	anim\
	ail\
	smacker\
	fileio\

LIB_system=\
	fastcpy\
	fastcpyi\
	fastcpyf\
	fastcpym\
	fastset\
	fastseti\
	fastsetf\
	fastsetm\
	files\
	filecopy\
	filebak\
	filename\
	n_malloc\
	s_malloc\
	availmem\
	loadmall\
	loadsave\
	lz\
	hqmem\
	hqfile\
	hqrload\
	hqrmload\
	hqrress\
	hqrmem\
	cpu\
	dispcpu\
	chooser\
	logprint\
	exit\
	deffile\
	itoa\
	initimer\
	initkeyb\
	input\
	cmdline\
	diskdir\
	dispos\

LIB_system_dos=\
	dosmallo\
	a_malloc\
	keybdos\
	timerdos\
	dossys\

LIB_system_windows=\
	winsys\
	patch\
	timerwin\
	keybwin\

LIB_svga=\
	affstr\
	clip\
	font\
	gprintf\
	dirtybox\
	logphys\
	rect\
	plot\
	scalebox\
	scalespt\
	scalespi\
	copybox\
	copyboxi\
	copyboxf\
	copyboxm\
	blitbox\
	blitboxi\
	blitboxf\
	blitboxm\
	clrbox\
	clrboxi\
	clrboxf\
	clrboxm\
	calcmask\
	mask\
	copymask\
	graph\
	cpyblock\
	cpybloci\
	savblock\
	resblock\
	box\
	mousedat\
	inimouse\
	screenxy\
	shade\
	initmode\

LIB_svga_dos=\
	vesa\
	mousedos\
	copybov\
	copybovi\
	copybovf\
	copybovm\
	blitbov\
	blitbovi\
	blitbovf\
	blitbovm\
	cleabov\
	cleabovi\
	cleabovf\
	cleabovm\

LIB_svga_windows=\
	mousewin\
	ddraw\
	pal\

LIB_pol_work=\
	poly\
	polyclip\
	polydisc\
	polyflat\
	polygour\
	polygtex\
	polyline\
	polytext\
	polytexz\
	polytzf\
	polytzg\
	poly_hdr\
	poly_jmp\
	testvue\
	testvuef\
	testvuei\
	testvuem\

LIB_3d=\
	tantab\
	sintab\
	sintabf\
	sqrroot\
	distance\
	realval\
	arcsin\
	getang2d\
	getang3d\
	light\
	rotvect\
	camera\
	datamat\
	imat\
	imatstd\
	imatstdi\
	imatstdm\
	imatstdf\
	imat3ds\
	imat3dsi\
	imat3dsm\
	imat3dsf\
	imattra\
	imattrai\
	imattram\
	imattraf\
	gmattra\
	gmattrai\
	gmattram\
	gmattraf\
	mulmat\
	mulmati\
	mulmatm\
	mulmatf\
	rotmat\
	rotmati\
	rotmatu\
	copymat\
	copymati\
	copymatm\
	copymatf\
	flipmat\
	flipmati\
	flipmatm\
	irot3d\
	irot3di\
	irot3dm\
	lrot3d\
	lrot3di\
	lrot3df\
	lrot3dm\
	rot3d\
	rot3di\
	rot3dm\
	lirot3d\
	lirot3di\
	lirot3dm\
	lirot3df\
	rot2d\
	rot2di\
	rot2dm\
	lrot2d\
	lrot2di\
	lrot2dm\
	lrot2df\
	rotlist\
	rotlisti\
	rotlistm\
	rotlistf\
	rotrali\
	rotralii\
	rotralim\
	rotralif\
	lrotlis\
	lrotlisi\
	lrotlism\
	lrotlisf\
	lrotrli\
	lrotrlii\
	lrotrlim\
	lrotrlif\
	prli\
	prliiso\
	prli3d\
	prli3di\
	prli3df\
	lprli\
	lprliiso\
	lprli3d\
	lprli3di\
	lprli3df\
	lproj\
	lprojiso\
	proj\
	lproj3d\
	lproj3di\
	lproj3df\
	lrpro3d\
	lrpro3di\
	lrpro3dm\
	lrpro3df\
	lrprois\
	lrproisi\
	lrproism\
	lrproisf\
	lrpro\
	lwrpro\
	lwrpro3d\
	rpro3d\
	rpro3di\
	rpro3dm\
	rprois\
	rproisi\
	rproism\
	rpro\
	wrpro\
	wrpro3d\
	litlist\
	litlisti\
	litlistf\
	litlistm\
	move\
	regle3\

LIB_object=\
	aff_obj\

LIB_menu=\
	sort\
	menulib\
	menufunc\
	selector\

LIB_anim=\
	anim\
	body\
	clear\
	frame\
	intanim\
	interdep\
	intframe\
	libinit\
	stoframe\
	texture\

LIB_ail=\
	cd\
	common\

LIB_ail_dos=\
	middig\
	midi\
	sample\
	stream\
	timer\

LIB_ail_windows=\
	mixer\
	sample\
	stream\
	timer\

LIB_smacker=\
	smacker\

LIB_fileio=\
	pcx\
	loadpcx\
	savepcx\

GAME_dos=\
	ambiance\
	animtex\
	bezier\
	buggy\
	cheatcod\
	comporte\
	compress\
	config\
	copy\
	credits\
	critical\
	dart\
	dec_xcf\
	diskfunc\
	extfunc\
	extra\
	fiche\
	fire\
	flow\
	flow_a\
	func\
	gamemenu\
	gerelife\
	geretrak\
	global\
	grille\
	grille_a\
	hercule\
	hercul_a\
	holobody\
	hologlob\
	holoplan\
	impact\
	incrust\
	input\
	intext\
	invent\
	keyb\
	lzss\
	mem\
	message\
	music\
	object\
	patch\
	perso\
	plasma\
	playacf\
	pof\
	rain\
	savegame\
	scan\
	sort\
	validpos\
	version\
	wagon\
	zv\

GAME_windows=\
	3dext/boxzbuf\
	3dext/linerain\
	compress\
	copy\
	fire\
	flow_a\
	func\
	grille_a\
	plasma\
	3dext/decors\
	3dext/globext\
	3dext/loadisle\
	3dext/maptools\
	3dext/terrain\
	ambiance\
	animtex\
	bezier\
	buggy\
	cheatcod\
	comporte\
	config\
	credits\
	dart\
	diskfunc\
	extfunc\
	extra\
	fiche\
	flow\
	gamemenu\
	gerelife\
	geretrak\
	global\
	grille\
	holobody\
	hologlob\
	holoplan\
	impact\
	incrust\
	input\
	intext\
	invent\
	joystick\
	lzss\
	mem\
	message\
	music\
	object\
	patch\
	perso\
	playacf\
	pof\
	rain\
	savegame\
	scan\
	sort\
	validpos\
	version\
	wagon\
	zv\

MSS=\
	mssfile\
	mssapi\
	mssstart\
	mssasm\
	mssimpl\
	mssmix\

SMACK=\
	smkc\
	smkmss\
	smkasm\
	smkcode\

EXT=\
	boxzbuf\
	decors\
	globext\
	linerain\
	loadisle\
	maptools\
	terrain\

# The modules of a program's build: libmods l p gives library l's in
# program p's (dos, windows), MODS_p every module of p's, the game's,
# 3DEXT's, the libraries' and LBA2.DOS's MSS and Smacker, and of them
# C99MODS_p those in C. XLATMODS are LBA2.DOS's modules in assembly with
# their translation into C beside.
libmods=$(addprefix lib386/$(1)/,$(LIB_$(1)) $(LIB_$(1)_$(2)))
MODS_dos=$(sort $(GAME_dos:%=sources/%) $(EXT:%=sources/3dext/%)\
	$(foreach l,$(LIBS),$(call libmods,$(l),dos))\
	$(MSS:%=lib386/ail/mss/%) $(SMACK:%=lib386/smacker/sdk/%))
MODS_windows=$(sort $(GAME_windows:%=sources/%) $(EXT:%=sources/3dext/%)\
	$(foreach l,$(LIBS),$(call libmods,$(l),windows)))
c99mods=$(foreach m,$(1),$(if $(wildcard $(m).asm),,$(if $(wildcard $(m).c),$(m))))
C99MODS_dos=$(call c99mods,$(MODS_dos))
C99MODS_windows=$(call c99mods,$(MODS_windows))
XLATMODS=$(foreach m,$(MODS_dos),$(if $(wildcard $(m).asm),$(if $(wildcard $(m).c),$(m))))

# PRAGMAMODS hold the code of the pragmas Watcom put in place of each
# call, as C, and PORTSRC the game's new C the port alone builds, the
# texts its features take from the Classic. DOSHW are LBA2.DOS's modules
# that drive DOS's hardware or wait as DOS waited, which sys/ stands for
# on SDL3, and PORTMODS the modules the port builds: LBA2.DOS's others,
# the assembly's in their C, and the pragmas' code.
PRAGMAMODS=\
	lib386/3d/pragma\
	lib386/pol_work/pragma\
	lib386/system/pragma\
	sources/3dext/pragma\

PORTSRC=\
	sources/porttext\

DOSHW=\
	lib386/svga/inimouse\
	lib386/svga/mousedos\
	lib386/system/dossys\
	lib386/system/initimer\
	lib386/system/initkeyb\

PORTMODS=$(filter-out $(DOSHW),$(C99MODS_dos)) $(XLATMODS) $(PRAGMAMODS)

# a module's defines in the port, LBA2.DOS's less DOS4GW
c99defs=$(if $(filter sources/3dext/%,$(1)),-DONE_GAME_DIRECTORY -DCDROM\
	-DLBA_GAME,$(if $(filter sources/%,$(1)),-DONE_GAME_DIRECTORY\
	-DCDROM,-D_BUILDING_LIB -DLIB_LOCAL))

# SoftFloat 3e (sys/softfloat), on which the translations' 387 and MMX
# run, builds as published, its warnings off. SOFTFLOATAPI gives its
# softfloat.h's declarations as its platform.h builds them:
# extFloat80_t's fields in little-endian order, the 64-bit functions.
SOFTFLOAT=$(patsubst %.c,%,$(sort $(wildcard sys/softfloat/*.c)))
SOFTFLOATFLAGS=-w -DSOFTFLOAT_FAST_INT64 -DSOFTFLOAT_ROUND_ODD -DINLINE_LEVEL=5\
	-DSOFTFLOAT_FAST_DIV32TO16 -DSOFTFLOAT_FAST_DIV64TO32 -Isys/softfloat
SOFTFLOATAPI=-DLITTLEENDIAN -DSOFTFLOAT_FAST_INT64

# The oracle (tools/oracle): its own modules, its tests, and the models
# of the 387, MMX and Watcom's library as the game runs it, which the
# translations call. HEADERS are the headers whose pragmas the calls
# into the assembly are made from (tools/oracle/thunks.py), and the C
# files whose code a pragma holds.
ORACLEMAIN=\
	tools/oracle/asmoracle\
	tools/oracle/abi\
	tools/oracle/fault\
	tools/oracle/fpu\
	tools/oracle/awatcom\
	tools/oracle/low\
	tools/oracle/arena\

ORACLETESTS=\
	tools/oracle/a3d\
	tools/oracle/aanim\
	tools/oracle/amss\
	tools/oracle/aobj\
	tools/oracle/apoly\
	tools/oracle/apragma\
	tools/oracle/asmk\
	tools/oracle/asrc\
	tools/oracle/asvga\
	tools/oracle/asys\
	tools/oracle/atimer\
	tools/oracle/cpu\
	tools/oracle/hqr\
	tools/oracle/initmode\
	tools/oracle/vesa\

MODELS=\
	sys/x87\
	sys/mmx\
	sys/watcom\

HEADERS=$(sort $(wildcard lib386/h/*.h lib386/h/*/*.h sources/*.h sources/3dext/*.h))\
	lib386/system/hqrress.c sources/3dext/terrain.c

# ORACLE holds asmoracle. VECTORS is its record: each test's digest from
# the seeds 1 to 3 on LBA2.DOS's image, with the fixes, and those on the
# game's data where LBA2TMP holds the EU CD's files, GAMEDIR. make
# vectors writes it from dos-386-watcom-fixes alone.
ORACLE=build/oracle
VECTORS=tools/oracle/vectors
GAMEFLAG=$(if $(wildcard $(GAMEDIR)),-g $(GAMEDIR))
ifneq ($(filter vectors,$(MAKECMDGOALS)),)
ifneq ($(OS)-$(CC)-$(FIXES),dos-watcom-1)
$(error make vectors reads LBA2.DOS with the fixes: give OS=dos ARCH=386 CC=watcom FIXES=1)
endif
endif

# The rules: the tools make fetches, the CD's programs by the 1997
# compilers or the game on SDL3, then the oracle.
include mk/fetch.mk
ifeq ($(CC),watcom)
include mk/watcom.mk
else
include mk/port.mk
endif
include mk/oracle.mk

# lint holds the tree's text in UTF-8, its literals in code page 437
# (tools/encoding.py), and tools/lint.py's rules: the new C, the port's,
# the tests', the oracle's, the pragmas' and the translations of the
# assembly, in The Practice of Programming's layout, the tools opening
# on their manuals and importing the standard library alone, LBA2BUILD
# around whole functions and declarations, and each file free of dashes
# and of names of the docs directory's files, but a list of commits'
# subjects (placed). Its shell scripts are clean under shellcheck, and
# where LBA1's tree lies beside it, the two ports' twin files are held
# to each other (tools/twins.py).
lint:
	python3 -I tools/encoding.py check
	python3 -I tools/lint.py\
		-c $(wildcard sys/*.c sys/*.h test/*.c tools/oracle/*.c tools/oracle/*.h)\
			tools/pcm.c $(XLATMODS:=.c) $(PRAGMAMODS:=.c) $(PORTSRC:=.c)\
		-p $$(git ls-files -co --exclude-standard '*.py')\
		-b $$(git ls-files -co --exclude-standard '*.c' '*.h')\
		-- $$(git ls-files -co --exclude-standard ':!*/placed')
	shellcheck -S warning $$(git grep -l --untracked '^#!/usr/bin/env bash')
	if [ -d ../lba1 ]; then python3 -I tools/twins.py ../lba1; fi

# clean removes what make built.
clean:
	rm -rf build dist
