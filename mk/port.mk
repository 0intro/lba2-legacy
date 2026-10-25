# port.mk builds the game on SDL3 with gcc or clang, for the target that
# OS and ARCH name: LBA2.DOS's modules in C but those that drive its
# hardware (PORTMODS) and sys/'s, which stand for DOS, the PC and RAD's
# drivers on SDL3. The new C compiles with every warning an error, the
# old as make c99 checks it. It links as the DOS link did: the game's
# modules and sys/'s whole, the libraries' (LIB386, 3DEXT, MSS and
# Smacker) from archives, a member where another module calls it. On a
# 64-bit Linux the program lies below 2 GB, without PIE, for the old
# code's pointers in 32 bits (sys/mem.c). Each Windows program links
# sys/lba2.manifest, which makes its code page UTF-8, the code page of
# the paths SDL gives: lba2.exe through sys/lba2.rc, with the 1997 icon
# and its version information, the others through sys/manifest.rc.

# The compiler's command. gcc and clang take 386 as a flag on Linux,
# amd64 being their own, and mingw-w64 names the architecture in the
# command, which CROSS= leaves to the shell's own tools on Windows
# itself (MSYS2's UCRT64). clang passes by sys/compat.h's packing.
MINGW_386=i686-w64-mingw32
MINGW_amd64=x86_64-w64-mingw32
CROSS_windows=$(MINGW_$(ARCH))-
CROSS=$(CROSS_$(OS))
M_linux_386=-m32
WARN_clang=-Wno-pragma-pack
SANITIZE_ubsan=-fsanitize=undefined -fno-sanitize-recover=undefined
SANITIZE_asan=-fsanitize=address,undefined -fno-sanitize-recover=undefined -fno-omit-frame-pointer
COMPILE=$(CROSS)$(CC) $(M_$(OS)_$(ARCH)) $(WARN_$(CC)) $(SANITIZE_$(SANITIZE))

# pkg-config finds SDL3: a Linux target the system's, the 32-bit one for
# 386 on a 64-bit Linux, and a Windows target the one make fetch unpacks
# into SDLDIR, whose stamp the objects that read its headers name, and
# SDL3.dll. A Windows program links SDL3's import library copied into
# the build's directory: GNU ld orders a PE's imports by the paths of
# their libraries, and this path, relative to the tree, gives the
# program the same bytes wherever the tree and SDLDIR lie.
PKG_CONFIG_linux_386=PKG_CONFIG_LIBDIR=/usr/lib/pkgconfig:/usr/lib/i386-linux-gnu/pkgconfig:/usr/share/pkgconfig pkg-config
PKG_CONFIG_linux_amd64=pkg-config
PKG_CONFIG_windows_386=PKG_CONFIG_LIBDIR=$(SDLDIR)/$(MINGW_386)/lib/pkgconfig pkg-config
PKG_CONFIG_windows_amd64=PKG_CONFIG_LIBDIR=$(SDLDIR)/$(MINGW_amd64)/lib/pkgconfig pkg-config
PKG_CONFIG=$(PKG_CONFIG_$(OS)_$(ARCH))
SDLDEP_windows=$(SDL_OK)
SDLCFLAGS=$(shell $(PKG_CONFIG) --cflags sdl3)
SDLLIBS_windows=$(O)/libSDL3.dll.a
SDLLIBS=$(or $(SDLLIBS_$(OS)),$(shell $(PKG_CONFIG) --libs sdl3))

# The flags. Every compile writes the headers it read beside its object
# (-MMD), and every one but SoftFloat's names its files in its debug
# tables from the tree's root, and LBA2TMP's, SDL3's for Windows among
# them, as ../lba2-tmp (-ffile-prefix-map), so that a build's bytes are
# the same wherever the two lie. gcc takes the last map whose path
# starts a file's, so the maps go in their paths' order: of two paths
# where one starts the other, the longer last. CFLAGS are every
# module's, OLDFLAGS the 1997 code's, its warnings off, NEWFLAGS the new
# C's, DEFS_linux POSIX's declarations on Linux for the C that reads no
# game header, and LD a program's link: on Windows without the link's
# time in its header, on a 64-bit Linux without PIE, and on 64-bit
# Windows at 0x400000, below 2 GB.
MAPS=$(foreach p,$(sort $(CURDIR) $(LBA2TMP)),\
	-ffile-prefix-map=$(p)=$(if $(filter $(CURDIR),$(p)),.,../lba2-tmp))
CFLAGS=-std=c99 -pedantic -O2 -g -funsigned-char -fno-strict-aliasing\
	-fwrapv $(MAPS) -MMD -MP
OLDFLAGS=-w
DEFS_linux=-D_DEFAULT_SOURCE
NEWFLAGS=-Wall -Wextra -Wno-unknown-pragmas -Werror
LD_linux_amd64=-no-pie
LD_windows_amd64=-Wl,--image-base=0x400000 -Wl,--disable-dynamicbase\
	-Wl,--disable-high-entropy-va
LD_windows=-Wl,--no-insert-timestamp
LD=$(LD_$(OS)) $(LD_$(OS)_$(ARCH))

# A Windows program ends in .exe. lba2.exe links as a windowed program
# (-mwindows) with its resources, the console programs with the manifest
# alone, and SDL3.dll lies beside them.
EXE_windows=.exe
EXE=$(EXE_$(OS))
GUI_windows=-mwindows
RES_windows=$(O)/sys/lba2.res.o
MANIFEST_windows=$(O)/sys/manifest.res.o
MANIFEST=$(MANIFEST_$(OS))
DLL_windows=$(O)/SDL3.dll

# RUN starts a Windows program under Wine, in the project's prefix and
# Xephyr (tools/winerun), and HOSTPATH gives it a path as Wine names it.
RUN_windows=tools/winerun -q
RUN=$(RUN_$(OS))
HOSTPATH_linux=$(1)
HOSTPATH_windows='Z:$(subst /,\,$(abspath $(1)))'
HOSTPATH=$(HOSTPATH_$(OS))

# sys/'s files: PORTGAME those that read the game's headers, sys/compat.h
# first, PORTOWN its own, sdl.c the one that reads SDL's. The MP3 and Ogg
# Vorbis decoders, dr_mp3 (sys/drlibs) and stb_vorbis (sys/stb), build
# as published, their warnings off, dr_mp3.h as its implementation.
# ARRAYS hold sys/lba2.cfg's text, the program's own, and
# sys/icon/lba2.bmp's bytes, the window's icon, made into C at the build.
PORTGAME=\
	sys/cd\
	sys/dig\
	sys/hercule\
	sys/keyb\
	sys/mouse\
	sys/mss\
	sys/video\
	sys/smk\
	sys/sys\
	sys/wide\

PORTOWN=\
	sys/cdimage\
	sys/compat\
	sys/cpu\
	sys/decode\
	sys/files\
	sys/install\
	sys/mem\
	sys/replay\
	sys/sdl\
	sys/syskeys\
	sys/timer\
	sys/watcom\
	sys/x87\
	sys/mmx\

DECODE=\
	sys/drlibs/dr_mp3.o\
	sys/stb/stb_vorbis.o\

ARRAYS=\
	sys/lba2cfg.o\
	sys/lba2bmp.o\

# The program's objects, the game's in LBA2.DOS's link order, and the
# archives of its libraries, each of a library's members the port
# builds.
portobj=$(patsubst %,$(O)/%.o,$(filter $(PORTMODS),$(1)))
OFILES=$(call portobj,$(GAME_dos:%=sources/%))\
	$(patsubst %,$(O)/%.o,$(PRAGMAMODS) $(PORTSRC) $(PORTGAME) $(PORTOWN) $(SOFTFLOAT))\
	$(addprefix $(O)/,$(DECODE) $(ARRAYS))
PORTAR=$(LIBS:%=$(O)/lib%.a) $(O)/libext.a $(O)/libmss.a $(O)/libsmack.a

# TESTS lists the unit tests of every target, TESTS_linux those of Linux
# alone: padtest drives SDL's virtual gamepad.
TESTS=\
	cfgtest\
	filestest\
	syskeystest\
	keybtest\
	widetest\
	clocktest\
	installtest\
	cdimagetest\
	scaletest\

TESTS_linux=\
	padtest\

# The unit tests' objects, each list the test's own first, and those of
# the tool built beside the game.

# cfgtest: lba2.cfg as lib386/system/deffile.c reads and writes it,
# through the port's files, the preferences read first.
CFGTEST=\
	test/cfgtest.o\
	sys/sys.o\
	lib386/system/deffile.o\
	lib386/system/files.o\
	lib386/system/loadsave.o\
	lib386/system/logprint.o\
	lib386/system/n_malloc.o\
	sys/files.o\
	sys/mem.o\
	sys/compat.o\
	sys/cdimage.o\
	sys/decode.o\
	sys/lba2cfg.o\

# filestest: the preferences' files, held in memory and put on the disk
# by a writer, the test standing in for its thread.
FILESTEST=\
	test/filestest.o\
	sys/files.o\
	sys/compat.o\
	sys/cdimage.o\
	sys/decode.o\

# syskeystest: sys/syskeys.c's answers to Alt+F4 and the Windows keys,
# the hook's and the game's, held to what each event must give
# (test/syskeystest.c).
SYSKEYSTEST=\
	test/syskeystest.o\
	sys/syskeys.o\

# keybtest: sys/keyb.c's gamepad, each button's key through the table
# that holds, held to what each press and release must give
# (test/keybtest.c).
KEYBTEST=\
	test/keybtest.o\
	sys/keyb.o\
	lib386/system/input.o\

# widetest: sys/wide.c's screenwidth, the wide screen's width held to
# the display's shape (test/widetest.c).
WIDETEST=\
	test/widetest.o\
	sys/wide.o\

# clocktest: sys/timer.c's clock driven as the game drives it, the
# retraces each loop of its calls waits for (test/clocktest.c).
CLOCKTEST=\
	test/clocktest.o\
	sys/timer.o\
	lib386/system/timerdos.o\

# installtest: the install the port finds where it starts, and the
# game's files through its binds.
INSTALLTEST=\
	test/installtest.o\
	sys/install.o\
	sys/files.o\
	sys/compat.o\
	sys/cdimage.o\
	sys/decode.o\
	sys/lba2cfg.o\

# cdimagetest: a CD's image read as the CD.
CDIMAGETEST=\
	test/cdimagetest.o\
	sys/files.o\
	sys/compat.o\
	sys/cdimage.o\
	sys/decode.o\

# scaletest: SDL's renderers' scale modes, which sys/sdl.c gives the
# screen, held to what each must give (test/scaletest.c).
SCALETEST=\
	test/scaletest.o\

# padtest: sys/sdl.c's gamepad held to what each event must give, on
# SDL's virtual gamepad (test/padtest.c).
PADTEST=\
	test/padtest.o\
	sys/sdl.o\
	sys/lba2cfg.o\
	sys/lba2bmp.o\

# pcm: a music file decoded as the port decodes it.
PCM=\
	tools/pcm.o\
	sys/decode.o\

# all builds the game, lba2.cfg beside it, the unit tests and pcm.
all: $(O)/lba2$(EXE) $(O)/lba2.cfg $(DLL_$(OS)) $(TESTS:%=$(O)/%$(EXE))\
	$(TESTS_$(OS):%=$(O)/%$(EXE)) $(O)/pcm$(EXE)

# The game links SDL3, and on Windows its resources.
$(O)/lba2$(EXE): $(OFILES) $(PORTAR) $(RES_$(OS)) $(SDLLIBS_$(OS))
	$(COMPILE) $(GUI_$(OS)) $(LD) -o $@ $(OFILES) $(RES_$(OS))\
		-Wl,--start-group $(PORTAR) -Wl,--end-group $(SDLLIBS) -lm

# sys/lba2.cfg beside the program, which a run reads after the
# preferences and the game's directories.
$(O)/lba2.cfg: sys/lba2.cfg
	@mkdir -p $(@D)
	cp $< $@

# SDL3.dll beside a Windows program, and its import library in the
# build's directory.
$(O)/SDL3.dll: $(SDL_OK)
	@mkdir -p $(@D)
	cp $(SDLDIR)/$(MINGW_$(ARCH))/bin/SDL3.dll $@

$(O)/libSDL3.dll.a: $(SDL_OK)
	@mkdir -p $(@D)
	cp $(SDLDIR)/$(MINGW_$(ARCH))/lib/libSDL3.dll.a $@

# The distribution holds the game and lba2.cfg, the tree's README.md,
# USAGE.md and licence and those of the code it carries, and on Windows
# SDL3.dll and its licence. The game comes last, its file the folder's.
SDLLICENCE_windows=$(SDLDIR)/$(MINGW_$(ARCH))/share/licenses/SDL3/LICENSE.txt
$(D)/lba2$(EXE): $(O)/lba2$(EXE) $(O)/lba2.cfg $(DLL_$(OS)) $(SDLDEP_$(OS)) README.md USAGE.md LICENSE\
	sys/softfloat/COPYING.txt sys/drlibs/LICENSE sys/stb/LICENSE
	rm -rf $(D) && mkdir -p $(D)
	cp $(O)/lba2.cfg $(DLL_$(OS)) README.md USAGE.md LICENSE $(D)/
	cp sys/softfloat/COPYING.txt $(D)/LICENSE.softfloat
	cp sys/drlibs/LICENSE $(D)/LICENSE.drlibs
	cp sys/stb/LICENSE $(D)/LICENSE.stb
	$(if $(SDLLICENCE_$(OS)),cp $(SDLLICENCE_$(OS)) $(D)/LICENSE.SDL3)
	cp $(O)/lba2$(EXE) $@

# tools/pack.py writes the folder as an archive whose files take DATE,
# so that the same folder gives the same bytes.
$(ARCHIVE): $(D)/lba2$(EXE) tools/pack.py
	python3 -I tools/pack.py -t $(DATE) $(D) $@

# dist builds the distribution and its archive.
dist: $(D)/lba2$(EXE) $(ARCHIVE)

# The archives, each of its library's members the port builds.
MKAR=rm -f $@ && $(CROSS)ar rcs $@ $^
$(O)/libsystem.a: $(call portobj,$(call libmods,system,dos))
	$(MKAR)
$(O)/libsvga.a: $(call portobj,$(call libmods,svga,dos))
	$(MKAR)
$(O)/libpol_work.a: $(call portobj,$(call libmods,pol_work,dos))
	$(MKAR)
$(O)/lib3d.a: $(call portobj,$(call libmods,3d,dos))
	$(MKAR)
$(O)/libobject.a: $(call portobj,$(call libmods,object,dos))
	$(MKAR)
$(O)/libmenu.a: $(call portobj,$(call libmods,menu,dos))
	$(MKAR)
$(O)/libanim.a: $(call portobj,$(call libmods,anim,dos))
	$(MKAR)
$(O)/libail.a: $(call portobj,$(call libmods,ail,dos))
	$(MKAR)
$(O)/libsmacker.a: $(call portobj,$(call libmods,smacker,dos))
	$(MKAR)
$(O)/libfileio.a: $(call portobj,$(call libmods,fileio,dos))
	$(MKAR)
$(O)/libext.a: $(call portobj,$(EXT:%=sources/3dext/%))
	$(MKAR)
$(O)/libmss.a: $(call portobj,$(MSS:%=lib386/ail/mss/%))
	$(MKAR)
$(O)/libsmack.a: $(call portobj,$(SMACK:%=lib386/smacker/sdk/%))
	$(MKAR)

# The console programs: the unit tests and pcm.
LINK=$(COMPILE) $(LD) -o $@ $^

$(O)/cfgtest$(EXE): $(addprefix $(O)/,$(CFGTEST) $(DECODE)) $(MANIFEST)
	$(LINK) -lm

$(O)/filestest$(EXE): $(addprefix $(O)/,$(FILESTEST) $(DECODE)) $(MANIFEST)
	$(LINK) -lm

$(O)/syskeystest$(EXE): $(addprefix $(O)/,$(SYSKEYSTEST)) $(MANIFEST)
	$(LINK)

$(O)/keybtest$(EXE): $(addprefix $(O)/,$(KEYBTEST)) $(MANIFEST)
	$(LINK)

$(O)/widetest$(EXE): $(addprefix $(O)/,$(WIDETEST)) $(MANIFEST)
	$(LINK)

$(O)/clocktest$(EXE): $(addprefix $(O)/,$(CLOCKTEST)) $(MANIFEST)
	$(LINK)

$(O)/installtest$(EXE): $(addprefix $(O)/,$(INSTALLTEST) $(DECODE)) $(MANIFEST)
	$(LINK) -lm

$(O)/cdimagetest$(EXE): $(addprefix $(O)/,$(CDIMAGETEST) $(DECODE)) $(MANIFEST)
	$(LINK) -lm

$(O)/padtest$(EXE): $(addprefix $(O)/,$(PADTEST)) $(MANIFEST)
	$(LINK) $(SDLLIBS)

$(O)/scaletest$(EXE): $(addprefix $(O)/,$(SCALETEST)) $(MANIFEST) $(SDLLIBS_$(OS))
	$(COMPILE) $(LD) -o $@ $(addprefix $(O)/,$(SCALETEST)) $(MANIFEST) $(SDLLIBS)

$(O)/pcm$(EXE): $(addprefix $(O)/,$(PCM) $(DECODE)) $(MANIFEST)
	$(LINK) -lm

# sys/'s files, each with the headers it reads.
$(PORTGAME:%=$(O)/%.o): $(O)/%.o: %.c
	@mkdir -p $(@D)
	$(COMPILE) $(CFLAGS) $(NEWFLAGS) -include sys/compat.h -Ilib386/h -Isources\
		-Isys -D_BUILDING_LIB -DLIB_LOCAL -DONE_GAME_DIRECTORY -DCDROM\
		-c -o $@ $<

$(PORTOWN:%=$(O)/%.o): $(O)/%.o: %.c
	@mkdir -p $(@D)
	$(COMPILE) $(CFLAGS) $(NEWFLAGS) $(DEFS_$(OS)) $(SOFTFLOATAPI) -Isys\
		$(if $(filter sys/sdl,$*),$(SDLCFLAGS))\
		-c -o $@ $<

# sdl.c reads SDL's headers.
$(O)/sys/sdl.o: $(SDLDEP_$(OS))

# dr_mp3 as published, dr_mp3.h compiled as its implementation.
$(O)/sys/drlibs/dr_mp3.o: sys/drlibs/dr_mp3.h
	@mkdir -p $(@D)
	$(COMPILE) $(CFLAGS) -w -x c -DDR_MP3_IMPLEMENTATION -c -o $@ $<

# stb_vorbis as published.
$(O)/sys/stb/stb_vorbis.o: sys/stb/stb_vorbis.c
	@mkdir -p $(@D)
	$(COMPILE) $(CFLAGS) -w -c -o $@ $<

# sys/lba2.cfg's and sys/icon/lba2.bmp's bytes as C arrays, lba2cfg and
# lba2bmp (sys/dat.h), a 0 after their bytes.
$(O)/sys/lba2cfg.c: sys/lba2.cfg
$(O)/sys/lba2bmp.c: sys/icon/lba2.bmp
$(O)/sys/lba2cfg.c $(O)/sys/lba2bmp.c:
	@mkdir -p $(@D)
	od -An -v -tx1 $< >$@.od
	{ echo '#include <stdint.h>' &&\
		echo 'uint8_t $(basename $(@F))[] = {' &&\
		sed 's/[0-9a-f][0-9a-f]/0x&,/g' $@.od &&\
		echo '0x00};' &&\
		echo 'uint32_t n$(basename $(@F)) = sizeof $(basename $(@F)) - 1;'; } >$@
	rm -f $@.od

$(addprefix $(O)/,$(ARRAYS)): $(O)/%.o: $(O)/%.c
	$(COMPILE) $(CFLAGS) $(NEWFLAGS) -c -o $@ $<

$(SOFTFLOAT:%=$(O)/%.o): $(O)/%.o: %.c
	@mkdir -p $(@D)
	$(COMPILE) -O2 $(SOFTFLOATFLAGS) -MMD -MP -c -o $@ $<

# version.c's stamp, the July snapshot's, LBA2.DOS's "Jul 03 1997 /
# 16:37:50" as gcc and clang write __DATE__ and __TIME__ for it, so that
# a build of the port is the same bytes whenever it runs.
$(O)/sources/version.o: export SOURCE_DATE_EPOCH=867947870

# n_malloc.c and MSS's hooks, which alone call the C library's allocator,
# on the arena, MSS's blocks, which hold pointers, in the pool of those.
$(O)/lib386/system/n_malloc.o: PORTDEFS=-Dmalloc=arenamalloc -Dfree=arenafree
$(O)/lib386/ail/mss/mssstart.o: PORTDEFS=-Dmalloc=hostmalloc -Dfree=arenafree

# menufunc.c's Message, which the DOS link took by its C name, apart from
# perso.c's, which it took by its C++ name: terrain.c and the menu
# library call the first.
$(O)/lib386/menu/menufunc.o $(O)/lib386/menu/selector.o\
$(O)/sources/3dext/terrain.o: PORTDEFS=-DMessage=MenuMessage

# The game's modules, the libraries' and the new C among them.
$(O)/%.o: %.c
	@mkdir -p $(@D)
	$(COMPILE) $(CFLAGS) $(if $(filter $*,$(XLATMODS) $(PRAGMAMODS) $(PORTSRC)),$(NEWFLAGS),$(OLDFLAGS))\
		-include sys/compat.h -Ilib386/h -Isys $(SOFTFLOATAPI) $(PORTDEFS)\
		$(call c99defs,$<) -c -o $@ $<

# The unit tests and pcm, with POSIX's declarations on Linux: keybtest
# reads the game's headers, padtest and scaletest SDL's.
$(patsubst %,$(O)/test/%.o,$(filter-out keybtest scaletest,$(TESTS))) $(O)/tools/pcm.o:\
		$(O)/%.o: %.c
	@mkdir -p $(@D)
	$(COMPILE) $(CFLAGS) $(NEWFLAGS) $(DEFS_$(OS)) -c -o $@ $<

$(O)/test/keybtest.o: test/keybtest.c
	@mkdir -p $(@D)
	$(COMPILE) $(CFLAGS) $(NEWFLAGS) -include sys/compat.h -Ilib386/h -c -o $@ $<

# padtest and scaletest read SDL's headers.
$(O)/test/padtest.o $(O)/test/scaletest.o: $(O)/test/%.o: test/%.c $(SDLDEP_$(OS))
	@mkdir -p $(@D)
	$(COMPILE) $(CFLAGS) $(NEWFLAGS) $(SDLCFLAGS) -c -o $@ $<

# The Windows programs' resources: lba2.exe's (sys/lba2.rc) the
# manifest, the icon and the version information, the others'
# (sys/manifest.rc) the manifest alone.
$(O)/sys/lba2.res.o: sys/icon/lba2.ico
$(O)/sys/%.res.o: sys/%.rc sys/lba2.manifest
	@mkdir -p $(@D)
	$(CROSS)windres -O coff -o $@ $<

# replay builds asmreplay: asmoracle's tests built without LBA2.DOS's
# image (REPLAY) by the target's compiler, ours alone held to the
# vectors, which make test runs. Its objects lie in R, apart from the
# port's for their flags, and take no sanitizer: the oracle's tables,
# packed by sys/compat.h as the DOS game's structures, hold pointers
# that a 64-bit host reads at 4-byte boundaries, which UBSan reports
# (tools/oracle/asvga.c's forms).
R=$(O)/replay
REPLAYCOMPILE=$(CROSS)$(CC) $(M_$(OS)_$(ARCH)) $(WARN_$(CC))
REPLAYFLAGS=-std=c99 -pedantic -Wall -Wextra -Wno-unknown-pragmas -Werror -O2\
	-funsigned-char -fno-strict-aliasing -fwrapv -DREPLAY -MMD -MP
REPLAYH=tools/oracle/abi.h tools/oracle/asmoracle.h tools/oracle/arena.h\
	$(R)/thunks.h

replay: $(O)/asmreplay$(EXE)

$(R)/thunks.c $(R)/thunks.h &: tools/oracle/thunks.py $(HEADERS)
	@mkdir -p $(@D)
	python3 -I tools/oracle/thunks.py -r $(R)/thunks.c $(R)/thunks.h\
		$(HEADERS)

$(R)/thunks.o: $(R)/thunks.c $(REPLAYH) sys/compat.h
	@mkdir -p $(@D)
	$(REPLAYCOMPILE) $(REPLAYFLAGS) -include sys/compat.h -Ilib386/h -Itools/oracle -I$(R)\
		-c -o $@ $<

$(ORACLEMAIN:%=$(R)/%.o) $(MODELS:%=$(R)/%.o): $(R)/%.o: %.c $(REPLAYH) sys/x87.h\
		sys/x87reg.h sys/mmx.h
	@mkdir -p $(@D)
	$(REPLAYCOMPILE) $(REPLAYFLAGS) $(SOFTFLOATAPI) -Isys -c -o $@ $<

$(SOFTFLOAT:%=$(R)/%.o): $(R)/%.o: %.c
	@mkdir -p $(@D)
	$(REPLAYCOMPILE) -O2 $(SOFTFLOATFLAGS) -MMD -MP -c -o $@ $<

$(R)/%.o: %.c $(REPLAYH) sys/compat.h sys/dos.h
	@mkdir -p $(@D)
	$(REPLAYCOMPILE) $(REPLAYFLAGS) -include sys/compat.h -Ilib386/h -Isys -I$(R)\
		$(SOFTFLOATAPI) $(call c99defs,$<) -c -o $@ $<

$(O)/asmreplay$(EXE): $(patsubst %,$(R)/%.o,$(ORACLEMAIN) $(ORACLETESTS) $(XLATMODS)\
		$(PRAGMAMODS) $(MODELS) $(SOFTFLOAT)) $(R)/thunks.o
	$(REPLAYCOMPILE) $(LD_$(OS)) -o $@ $^

# make c99: the C as C99, the target's compiler reading each module the
# port builds, sys/compat.h first, in the configuration of neither 1997
# build, the port's, and with every warning on the new C. A diagnostic
# fails the check.
C99FLAGS=-std=c99 -pedantic -Werror -fsyntax-only -funsigned-char\
	-include sys/compat.h -Ilib386/h
C99NEWFLAGS=-Wall -Wextra -Wno-unknown-pragmas -Isys $(SOFTFLOATAPI)

$(O)/c99/%.ok: %.c sys/compat.h sys/dos.h
	@mkdir -p $(@D)
	$(COMPILE) $(C99FLAGS) $(if $(filter $*,$(XLATMODS) $(PRAGMAMODS) $(PORTSRC)),$(C99NEWFLAGS))\
		-MMD -MP -MF $(@:.ok=.d) -MT $@ $(call c99defs,$<) $<
	touch $@

c99: $(PORTMODS:%=$(O)/c99/%.ok) $(PORTSRC:%=$(O)/c99/%.ok)

# test runs what needs the tree alone: the unit tests (test/unit),
# asmreplay on the vectors among them, and the game's start without its
# files (test/nodata).
test: all replay
	test/unit $(O)
	test/nodata -x $(O)/lba2$(EXE)

# check runs lint and test, then the tests on the game's files in
# LBA2TMP, the EU CD's game directory and GOG's Common named and failed
# where missing: cfgtest on the first, filestest on the second, asmreplay
# on the vectors of the game's data, on Linux cdimagetest on the CDs'
# images that LBA2TMP holds, whose names hold blanks, each against its
# files as tools/isocat.py copies them and its tracks as
# tools/cdtracks.py cuts them, and the records (test/e2e check), each
# test of the tree's in a directory of its own in C.
CDIMAGES=\
	'cd/eu/Little Big Adventure 2.cue|cd/eu/rip|cd/eu'\
	"cd/us/image/Twinsen's Odyssey (USA).cue|cd/us/files|cd/us"\
	'gog/lba2/Speedrun/Windows/LBA2.DAT|gog/lba2-cd/files|gog/lba2-cd'
C=$(O)/run/check
CDIMAGETEST_linux=set --; for i in $(CDIMAGES); do\
	image=$(LBA2TMP)/$${i%%|*}; rest=$${i\#*|};\
	[ -f "$$image" ] && set -- "$$@" "$$image" $(LBA2TMP)/$${rest%%|*}\
		$(LBA2TMP)/$${rest\#*|};\
	done; $(O)/cdimagetest $(C)/cdimagetest "$$@"

check: lint test
	for d in $(GAMEDIR) $(LBA2TMP)/gog/lba2/Common; do\
		[ -d "$$d" ] || { echo "make: no $$d: check runs on the game's files" >&2; exit 1; };\
	done
	rm -rf $(C) && mkdir -p $(C)/cfgtest $(C)/filestest $(C)/cdimagetest
	$(RUN) $(O)/cfgtest$(EXE) $(call HOSTPATH,$(C)/cfgtest) $(call HOSTPATH,$(GAMEDIR))
	$(RUN) $(O)/filestest$(EXE) $(call HOSTPATH,$(C)/filestest)\
		$(call HOSTPATH,$(LBA2TMP)/gog/lba2/Common)
	$(RUN) $(O)/asmreplay$(EXE) -d -g $(call HOSTPATH,$(GAMEDIR)) $(call HOSTPATH,$(VECTORS))
	$(CDIMAGETEST_$(OS))
	test/e2e check -x $(O)/lba2$(EXE)

-include $(wildcard $(O)/*.d $(O)/*/*.d $(O)/*/*/*.d $(O)/*/*/*/*.d $(O)/*/*/*/*/*.d)
