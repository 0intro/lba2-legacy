# Makefile builds Little Big Adventure 2 from Adeline's 1997 sources, for
# the target that OS, ARCH and CC name, into build/<target>. Plain make
# lists the goals.

# OS, ARCH and CC name the target: dos or windows, 386, and watcom
# (Watcom C/C++ 10.6 and 11.0, which built them), the CD's LBA2.DOS of
# July 3, 1997 and its LBA2.EXE of June 25.
OS=dos
ARCH=386
CC=watcom

# LBA2TMP holds the downloads and the tools, by default ../lba2-tmp
# beside the tree, and the scripts the recipes run read it from the
# environment.
LBA2TMP?=../lba2-tmp
override LBA2TMP:=$(abspath $(LBA2TMP))
export LBA2TMP

# TARGETS lists the targets, each named as its directory.
TARGETS=\
	dos-386-watcom\
	windows-386-watcom\

ifneq ($(filter command% environment%,$(origin TARGET)),)
$(error TARGET names the build that OS, ARCH and CC give: make lists them)
endif
ifeq ($(filter $(OS)-$(ARCH)-$(CC),$(TARGETS)),)
$(error no target $(OS)-$(ARCH)-$(CC): the targets are $(strip $(TARGETS)))
endif

# TARGET names the build, O its directory, D its distribution, the
# folder dist builds, and ARCHIVE that folder's archive, a zip file.
# DATE is the time of LBA2.DOS's build in UTC, its version string's
# 16:37:50 in France: the archives' files take it.
TARGET=$(OS)-$(ARCH)-$(CC)
O=build/$(TARGET)
D=dist/$(TARGET)
ARCHIVE_windows=.zip
ARCHIVE_dos=.zip
ARCHIVE=dist/lba2-$(TARGET)$(ARCHIVE_$(OS))
DATE=1997-07-03T14:37:50Z

# make keeps the target's variables out of the recipes' environment.
unexport OS ARCH CC

.DELETE_ON_ERROR:
.PHONY: usage fetch all dist test lint clean

# usage lists the goals.
usage::
	@echo 'usage: make goal ... [OS=dos|windows] [ARCH=386] [CC=watcom]'
	@echo ''
	@echo 'the target that OS, ARCH, and CC name (dos, 386, watcom unless given):'
	@echo '  fetch        install the tools the target needs into LBA2TMP (mk/fetch.mk)'
	@echo '  all          build the program into build/<os>-<arch>-<cc>'
	@echo '  dist         build its distribution into dist/<os>-<arch>-<cc>, the program'
	@echo '               and its licence, and the archive of that folder'
	@echo '  test         run the tests that need the tree alone'
	@echo ''
	@echo 'the targets:'
	@echo '  $(strip $(TARGETS))'
	@echo ''
	@echo 'the tree:'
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

# libmods l p gives library l's modules in program p's (dos, windows).
libmods=$(addprefix lib386/$(1)/,$(LIB_$(1)) $(LIB_$(1)_$(2)))

# The rules: the tools make fetches and the CD's programs by the 1997
# compilers.
include mk/fetch.mk
include mk/watcom.mk

# lint holds the tree's text in UTF-8, its literals in code page 437
# (tools/encoding.py), and tools/lint.py's rules: the tools opening on
# their manuals and importing the standard library alone, LBA2BUILD
# around whole functions and declarations, and each file free of dashes
# and of names of the docs directory's files, but a list of commits'
# subjects (placed). Its shell scripts are clean under shellcheck.
lint:
	python3 -I tools/encoding.py check
	python3 -I tools/lint.py\
		-p $$(git ls-files -co --exclude-standard '*.py')\
		-b $$(git ls-files -co --exclude-standard '*.c' '*.cpp' '*.h')\
		-- $$(git ls-files -co --exclude-standard ':!*/placed')
	shellcheck -S warning $$(git grep -l --untracked '^#!/usr/bin/env bash')

# clean removes what make built.
clean:
	rm -rf build dist
