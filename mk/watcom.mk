# watcom.mk builds the CD's programs of 1997, LBA2.DOS of July 3 for
# dos-386-watcom and LBA2.EXE of June 25 for windows-386-watcom, and with
# FIXES=1 the fixes of their faults, which the code holds under #ifdef
# FIXES (IFDEF FIXES in the assembly). Each is built with the tools and
# the flags that built the CD's. The game compiles as sources/makefile
# and sources/win/lba2.mk1 compile it, with LBA2BUILD at 970703 or
# 970625, and 3DEXT as the game, followed for DOS by -d2 -of. LIB386's
# libraries take the members and flags of their makefiles, MSS 3.6B and
# Smacker 3.0h build from lib386/ail/mss and lib386/smacker/sdk, and the
# link runs as sources/makefile runs it for DOS and the IDE for Windows.
# Watcom C/C++ 10.6 compiles, its C++ compiler wpp386 as in 1997, but
# 11.0 five DOS modules of LIB386. ML 6.11d assembles, but 6.11
# LBA2.DOS's lib386/system/cpu.asm, and tools/mlfix.py makes its objects
# linkable. make fetch installs them (mk/fetch.mk), and tools/wtool runs
# them under Wine. The steps that write the time run in DOSBox
# (tools/dosrun), behind a clock tools/dosclock.py stops at the CD's
# stamps: version.c's compile, and for Windows the link and the
# resources, the build's directory on DOSBox's O:. make test compares the
# program's SHA-256 with dos/lba2.sums or win/lba2.sums, the CD's, or
# with FIXES=1 with dos/lba2-fixes.sums or win/lba2-fixes.sums, and make
# c99 compiles the C as C99 (below).

W=tools/wtool
DOSRUN=tools/dosrun -n -q
MLFIX=python3 -I tools/mlfix.py
# a path as DOS names it
dospath=$(subst /,\,$(1))

# the fixes' define for Watcom's compilers and wasm, and for ML
FIXESC=$(if $(FIXES),-dFIXES)
FIXESA=$(if $(FIXES),-DFIXES)

# LIB386's flags, its C's and its assembly's, and each library's own
LIBC=-d_BUILDING_LIB -d1 -oaxt -zq -s -w3 -mf -dLIB_LOCAL $(FIXESC)
LIBA=-nologo -Cx -Zm -c -W0 -Sa -Zd $(FIXESA)
system_C=-4r
system_A=-DREG_CALL -Cp
svga_C=-4r -ew -zp8
svga_A=-DREG_CALL -Cp
pol_work_C=-4r
pol_work_A=-DREG_CALL -Cp
3d_C=-5r
3d_A=-DREG_CALL -Cp
object_C=
object_A=-Cp
menu_C=-4r
menu_A=-DREG_CALL
anim_C=-4r -zp8
anim_A=-DREG_CALL
ail_C=-4r
ail_A=-DREG_CALL
smacker_C=-4r
smacker_A=-DREG_CALL
fileio_C=-4r -zp8
fileio_A=-DREG_CALL -Cp

# MSS's and Smacker's modules, each in the assembler that its source
# says made it
RADWASM=$(addprefix lib386/ail/mss/,mssfile mssapi mssstart mssimpl)\
	$(addprefix lib386/smacker/sdk/,smkc smkmss)
RADML=$(addprefix lib386/ail/mss/,mssasm mssmix)\
	$(addprefix lib386/smacker/sdk/,smkasm smkcode)

# Each program's own flags, by OS: the game's in C and in assembly, its
# headers' paths (for LBA2.EXE ddraw.h of DirectX 3, which the build
# machine added to Watcom's H\NT, as 11.0 carries it), 3DEXT's, the
# stamp of version.c's compile, LIB386's target flags in C and in
# assembly, and the program.
GAMEC_dos=-hw -oneatxz -zp2 -5r -zq -s -w3 -bt=DOS -dDOS4GW\
	-dONE_GAME_DIRECTORY -d1 -dCDROM -dLBA2BUILD=970703 $(FIXESC)
GAMEC_windows=-w4 -e25 -d_WIN32 -dONE_GAME_DIRECTORY -dLBA_GAME -dCDROM -zq\
	-otexan -d1 -zld -5r -bt=nt -mf -dLBA2BUILD=970625 $(FIXESC)
GAMEA_dos=-nologo -Cx -Zm -Zi -c -W0 -Sa $(FIXESA)
GAMEA_windows=-Zd -W3 -nologo -D_WIN32 -c -Cx -Zm -Sa -DNoLanguage=SYSCALL\
	'-Djumps=;' $(FIXESA)
GAMEINC_dos=lib386/h
GAMEINC_windows=lib386/h:$(O)/dx
EXTC_dos=-hw -oneatxz -zp2 -5r -zq -s -w3 -bt=DOS -dDOS4GW\
	-dONE_GAME_DIRECTORY -dCDROM -dLBA_GAME -d2 -of $(FIXESC)
EXTC_windows=$(GAMEC_windows)
STAMP_dos=07/03/1997 16:37:50
STAMP_windows=06/19/1997 12:08:55
TC_dos=-d_DOS4GW -hw -bt=DOS
TC_windows=-d_WIN32 -hc -bt=NT
TA_dos=-D_DOS4GW
TA_windows=-D_WIN32
PROGRAM_dos=$(O)/lba2.dos
PROGRAM_windows=$(O)/lba2.exe
GAMEC=$(GAMEC_$(OS))
GAMEA=$(GAMEA_$(OS))
GAMEINC=$(GAMEINC_$(OS))
LIBINC=$(GAMEINC)
EXTC=$(EXTC_$(OS))
STAMP=$(STAMP_$(OS))
TC=$(TC_$(OS))
TA=$(TA_$(OS))
PROGRAM=$(PROGRAM_$(OS))

# the program's objects: the game's in its link's order, 3DEXT's, and
# libobj l's, library l's
GAMEOBJ=$(GAME_$(OS):%=$(O)/sources/%.obj)
EXTOBJ=$(EXT:%=$(O)/sources/3dext/%.obj)
libobj=$(patsubst %,$(O)/%.obj,$(call libmods,$(1),$(OS)))
LIBOBJ=$(foreach l,$(LIBS),$(call libobj,$(l)))
MSSOBJ=$(MSS:%=$(O)/lib386/ail/mss/%.obj)
SMACKOBJ=$(SMACK:%=$(O)/lib386/smacker/sdk/%.obj)

# all builds the program.
all: $(PROGRAM)

# The distribution holds the program, which takes the place of the CD's
# in an install, and the tree's README.md, USAGE.md and licence. The
# program comes last, its file the folder's.
$(D)/$(notdir $(PROGRAM)): $(PROGRAM) README.md USAGE.md LICENSE
	rm -rf $(D) && mkdir -p $(D)
	cp README.md USAGE.md LICENSE $(D)/
	cp $(PROGRAM) $@

# tools/pack.py writes the folder as an archive whose files take DATE,
# so that the same folder gives the same bytes.
$(ARCHIVE): $(D)/$(notdir $(PROGRAM)) tools/pack.py
	python3 -I tools/pack.py -t $(DATE) $(D) $@

# dist builds the distribution and its archive.
dist: $(D)/$(notdir $(PROGRAM)) $(ARCHIVE)

# the game, 3DEXT, LIB386, each object assembled from its .asm where the
# tree has one, as the CD's programs link the assembly beside its
# translation into C, and compiled from its .c otherwise, where make runs,
# the tools reading its paths on Wine's Z:, each after every header,
# assembly include and C file another includes, OLDH, as the 1997 tools
# write no dependencies
OLDH=$(wildcard lib386/h/*.h lib386/h/*/*.h lib386/h/*.inc lib386/ail/*.h\
	lib386/fileio/*.h sources/*.h sources/3dext/*.h) lib386/h/initadel.c\
	sources/3dext/drawsky.c sources/3dext/var_ext.c
$(O)/sources/%.obj: sources/%.asm $(ML_OK) $(OLDH)
	@mkdir -p $(@D)
	WTOOL_INCLUDE=lib386/h $(W) ml $(GAMEA) -Fo$@ $<
	$(MLFIX) $@

$(O)/sources/%.obj: sources/%.c $(W106_OK) $(OLDH)
	@mkdir -p $(@D)
	WTOOL_INCLUDE=$(GAMEINC) $(W) wpp386 $< -fo=$@ -fr=$(@:.obj=.err) $(GAMEC)

$(O)/sources/3dext/%.obj: sources/3dext/%.asm $(ML_OK) $(OLDH)
	@mkdir -p $(@D)
	WTOOL_INCLUDE=lib386/h $(W) ml $(GAMEA) -Fo$@ $<
	$(MLFIX) $@

$(O)/sources/3dext/%.obj: sources/3dext/%.c $(W106_OK) $(OLDH)
	@mkdir -p $(@D)
	WTOOL_INCLUDE=$(GAMEINC) $(W) wpp386 $< -fo=$@ -fr=$(@:.obj=.err) $(EXTC)

# a library's flags from its directory, object's without the target's
libof=$(word 1,$(subst /, ,$(1)))
$(O)/lib386/%.obj: lib386/%.asm $(ML_OK) $(OLDH)
	@mkdir -p $(@D)
	WTOOL_INCLUDE=lib386/h $(W) ml $(LIBA) $(TA) $($(call libof,$*)_A)\
		-Fo$@ $<
	$(MLFIX) $@

$(O)/lib386/%.obj: lib386/%.c $(W106_OK) $(OLDH)
	@mkdir -p $(@D)
	WTOOL_INCLUDE=$(LIBINC) $(W) wpp386 $< -fo=$@ -fr=$(@:.obj=.err)\
		$(if $(filter object,$(call libof,$*)),,$(TC))\
		$($(call libof,$*)_C) $(LIBC)

$(RADWASM:%=$(O)/%.obj): $(O)/%.obj: %.asm $(W106_OK)
	@mkdir -p $(@D)
	$(W) wasm -q $(FIXESC) -fo=$@ $<

$(RADML:%=$(O)/%.obj): $(O)/%.obj: %.asm $(ML_OK)
	@mkdir -p $(@D)
	$(W) ml -nologo -c -Cx $(FIXESA) -Fo$@ $<
	$(MLFIX) $@

# version.c, compiled behind the clock stopped at its stamp, its
# options in WPP386: DOS cuts a command line at 126 bytes. DOSBox dates
# the files it writes a few seconds ahead of the host's clock: each
# takes the host's time, so that make sees an object newer than it
$(O)/sources/version.obj: sources/version.c tools/dosclock.py $(W106_OK)
	@mkdir -p $(@D)
	python3 -I tools/dosclock.py $(STAMP) $(O)/clock.com
	rm -f $(O)/sources/VERSION.OBJ $@
	$(DOSRUN) -d . -c 'mount w $(W106)' -c 'mount o $(abspath $(O))'\
		-c 'set watcom=w:\' -c 'set path=w:\binw;z:\' -c 'set wpp386=$(GAMEC)'\
		-c 'o:\clock.com' -c 'wpp386 sources\version.c -fo=o:\sources\version.obj'\
		> $(O)/version.log 2>&1
	mv $(O)/sources/VERSION.OBJ $@
	touch $@

ifeq ($(OS),dos)
# the five modules Watcom 11.0 compiled, and cpu.obj, which ML 6.11
# assembled
W110OBJ=$(addprefix $(O)/lib386/,3d/move.obj svga/gprintf.obj\
	svga/inimouse.obj svga/mousedos.obj svga/plot.obj)
$(W110OBJ): $(W110_OK)
$(W110OBJ): export WTOOL_WATCOM=$(W110)
$(O)/lib386/system/cpu.obj: export WTOOL_MASM=$(ML611)
else
$(GAMEOBJ) $(EXTOBJ) $(LIBOBJ): | $(O)/dx/ddraw.h

$(O)/dx/ddraw.h: $(W110_OK)
	@mkdir -p $(@D)
	cp $(W110)/H/NT/DDRAW.H $@
endif

# The libraries, each made by wlib from its members, and each after the
# one before it: two wlibs in one directory clash over their work file.
# wlib runs in the build's directory, on paths below it, as it reads the
# hyphen of a path as its command. regle3 (LongIDiv and RegleTrois,
# which the fixes call) lies in 3d's with FIXES=1 alone. Their names
# begin with DOS_ for LBA2.DOS and with NT_ for LBA2.EXE, which links
# the import libraries of MSS, Smacker and DirectDraw.
LP_dos=DOS
LP_windows=NT
LP=$(LP_$(OS))
WLIB=cd $(O) && rm -f $(@F) && ../../$(W) wlib -c -q -b -n $(@F)
MKLIB=$(WLIB) $(addprefix +,$(^:$(O)/%=%))
LIBOUT=$(if $(FIXES),,$(O)/lib386/3d/regle3.obj)

$(O)/$(LP)_SYSR.LIB: $(call libobj,system)
	$(MKLIB)
$(O)/$(LP)_SVGR.LIB: $(call libobj,svga) | $(O)/$(LP)_SYSR.LIB
	$(MKLIB)
$(O)/$(LP)_POLY.LIB: $(call libobj,pol_work) | $(O)/$(LP)_SVGR.LIB
	$(MKLIB)
$(O)/$(LP)_3D.LIB: $(filter-out $(LIBOUT),$(call libobj,3d)) | $(O)/$(LP)_POLY.LIB
	$(MKLIB)
$(O)/$(LP)_OBJ.LIB: $(call libobj,object) | $(O)/$(LP)_3D.LIB
	$(MKLIB)
$(O)/$(LP)_MENR.LIB: $(call libobj,menu) | $(O)/$(LP)_OBJ.LIB
	$(MKLIB)
$(O)/$(LP)_ANIR.LIB: $(call libobj,anim) | $(O)/$(LP)_MENR.LIB
	$(MKLIB)
$(O)/$(LP)_AILR.LIB: $(call libobj,ail) | $(O)/$(LP)_ANIR.LIB
	$(MKLIB)
$(O)/$(LP)_SMKR.LIB: $(call libobj,smacker) | $(O)/$(LP)_AILR.LIB
	$(MKLIB)
$(O)/$(LP)_FIOR.LIB: $(call libobj,fileio) | $(O)/$(LP)_SMKR.LIB
	$(MKLIB)
LIBFILES=$(addprefix $(O)/$(LP)_,SYSR.LIB SVGR.LIB POLY.LIB 3D.LIB OBJ.LIB MENR.LIB ANIR.LIB\
	AILR.LIB SMKR.LIB FIOR.LIB)

ifeq ($(OS),dos)
$(O)/MSS.LIB: $(MSSOBJ) | $(O)/$(LP)_FIOR.LIB
	$(MKLIB)
$(O)/SMACK.LIB: $(SMACKOBJ) | $(O)/MSS.LIB
	$(MKLIB)
$(O)/3DEXTG.LIB: $(EXTOBJ) | $(O)/SMACK.LIB
	$(MKLIB)
LIBORDER=$(LIBFILES) $(O)/MSS.LIB $(O)/SMACK.LIB $(O)/3DEXTG.LIB

# LBA2.DOS, linked as sources/makefile links LBA0.EXE: the game's objects
# and 3dextg.lib, the libraries found through the objects' default
# library records, the 69-byte MINISTUB.EXE
$(O)/lba0.lnk: Makefile mk/watcom.mk
	@mkdir -p $(@D)
	printf '%s\r\n' '@W:\BINW\WLSYSTEM.LNK'\
		'system dos4g'\
		'option caseexact, quiet, stack=7000, dosseg, symf, map'\
		'debug all'\
		'option stub=..\..\sources\ministub.exe'\
		'name LBA0.EXE'\
		'library 3DEXTG.LIB'\
		'libpath .'\
		'libpath W:\LIB386'\
		'libpath W:\LIB386\DOS'\
		$(foreach o,$(GAMEOBJ:$(O)/%=%),'file $(call dospath,$(o))')\
		> $@.tmp
	mv $@.tmp $@

$(O)/lba2.dos: $(O)/lba0.lnk $(GAMEOBJ) sources/ministub.exe $(LIBORDER) $(W106_OK)
	rm -f $(O)/LBA0.EXE
	cd $(O) && WTOOL_INCLUDE= ../../$(W) wlink @lba0.lnk > link.out 2>&1 ||\
		{ cat link.out; exit 1; }
	mv $(O)/LBA0.EXE $@
else
$(O)/MSS32.LIB: lib386/ail/mss/mss32.lbc $(W106_OK) | $(O)/$(LP)_FIOR.LIB
	$(WLIB) @../../$<
$(O)/SMACKW32.LIB: lib386/smacker/sdk/smackw32.lbc $(W106_OK) | $(O)/MSS32.LIB
	$(WLIB) @../../$<
$(O)/DDRAW.LIB: lib386/svga/ddraw.lbc $(W106_OK) | $(O)/SMACKW32.LIB
	$(WLIB) @../../$<
LIBORDER=$(LIBFILES) $(O)/MSS32.LIB $(O)/SMACKW32.LIB $(O)/DDRAW.LIB

# LBA2.EXE, linked as the IDE links lba2.lk1 and its resources bound by
# wrc, in DOSBox (the tree on C:, Watcom on W:, the build's directory on
# O:) behind the clock stopped at each stamp, TZ=GMT0 taking it as UTC,
# then dated by the host's clock as version.obj is, and given the run
# bit, which DOSBox leaves off where wlink gives it a program on the host
$(O)/lba2.lnk: Makefile mk/watcom.mk
	@mkdir -p $(@D)
	printf '%s\r\n' 'system nt_win'\
		'name LBA2.EXE'\
		'debug all'\
		'option stub=c:\sources\win\winstub.exe, map, maxerrors=25, quiet, symf'\
		'libpath o:\'\
		'libpath W:\LIB386'\
		'libpath W:\LIB386\NT'\
		$(foreach o,$(GAMEOBJ:$(O)/%=%),'file o:\$(call dospath,$(o))') > $@.tmp
	mv $@.tmp $@

$(O)/lba2.exe: $(O)/lba2.lnk $(GAMEOBJ) sources/win/winstub.exe\
		sources/win/lba2.res tools/dosclock.py $(LIBORDER) $(W106_OK)
	python3 -I tools/dosclock.py 06/25/1997 08:56:38 $(O)/linkclk.com
	python3 -I tools/dosclock.py 06/25/1997 14:56:46 $(O)/resclk.com
	rm -f $(O)/LBA2.EXE $@
	$(DOSRUN) -d . -c 'mount w $(W106)' -c 'mount o $(abspath $(O))'\
		-c 'set watcom=w:\' -c 'set path=w:\binw;z:\' -c 'set tz=GMT0'\
		-c 'o:' -c 'linkclk.com' -c 'wlink @lba2.lnk > link.out'\
		> $(O)/link.log 2>&1
	test -f $(O)/LBA2.EXE || { cat $(O)/LINK.OUT; exit 1; }
	$(DOSRUN) -d . -c 'mount w $(W106)' -c 'mount o $(abspath $(O))'\
		-c 'set watcom=w:\' -c 'set path=w:\binw;z:\' -c 'set tz=GMT0'\
		-c 'o:' -c 'resclk.com' -c 'wrc -q -ad c:\sources\win\lba2.res LBA2.EXE > wrc.out'\
		> $(O)/wrc.log 2>&1
	mv $(O)/LBA2.EXE $@
	touch $@
	chmod 755 $@
endif

# make c99: the C as C99. OpenWatcom's C compiler (wcc386 -za99)
# compiles each C module of the program's build with its 1997 flags and
# Watcom 10.6's headers, the code in its Watcom forms. A diagnostic
# fails the check, but those of the faults the 1997 code keeps as it
# shipped them: labels left unused (W118) and comparisons that always or
# never hold (W124, W136). wcc386 takes wpp386's flags but -ew, C++'s
# error format.
OWC99=-za99 -w1 -we -wcd=118 -wcd=124 -wcd=136
owinc=-i=$(H106) -i=$(H106)/nt $(addprefix -i=,$(subst :, ,$(1)))
C99O=$(O)/c99

$(C99O)/ow/sources/%.ok: sources/%.c $(OW2_OK) $(W106_OK)
	@mkdir -p $(@D)
	$(OW) $< -fo=$(@:.ok=.obj) -fr=$(@:.ok=.err)\
		-ad=$(@:.ok=.d) -adt=$@ -add=$< -adfs $(GAMEC) $(OWC99)\
		$(call owinc,$(GAMEINC))
	touch $@

$(C99O)/ow/sources/3dext/%.ok: sources/3dext/%.c $(OW2_OK) $(W106_OK)
	@mkdir -p $(@D)
	$(OW) $< -fo=$(@:.ok=.obj) -fr=$(@:.ok=.err)\
		-ad=$(@:.ok=.d) -adt=$@ -add=$< -adfs $(EXTC) $(OWC99)\
		$(call owinc,$(GAMEINC))
	touch $@

$(C99O)/ow/lib386/%.ok: lib386/%.c $(OW2_OK) $(W106_OK)
	@mkdir -p $(@D)
	$(OW) $< -fo=$(@:.ok=.obj) -fr=$(@:.ok=.err)\
		-ad=$(@:.ok=.d) -adt=$@ -add=$< -adfs\
		$(if $(filter object,$(call libof,$*)),,$(TC))\
		$(filter-out -ew,$($(call libof,$*)_C)) $(LIBC) $(OWC99)\
		$(call owinc,$(LIBINC))
	touch $@

C99OK=$(C99MODS_$(OS):%=$(C99O)/ow/%.ok)
ifeq ($(OS),windows)
$(C99OK): | $(O)/dx/ddraw.h
endif

c99: $(C99OK)

-include $(wildcard $(C99O)/ow/*/*.d $(C99O)/ow/*/*/*.d $(C99O)/ow/*/*/*/*.d)

# SUMS holds the CD's SHA-256 of the program, or with FIXES=1 the
# fixes'. With FIXES=1 LBA2.DOS also comes with its map's symbols and
# its image as tools/le2elf.py lays it out, on which the oracle runs:
# oraclerun flags holds each test's digest from seed 1 to the vectors,
# with flags given to asmoracle, those on the game's data where flags
# give it.
SUMS_dos=dos/lba2$(if $(FIXES),-fixes).sums
SUMS_windows=win/lba2$(if $(FIXES),-fixes).sums

ifeq ($(OS)$(FIXES),dos1)
$(O)/lba0.sym: $(PROGRAM) tools/wmap2sym.py
	python3 -I tools/wmap2sym.py $(O)/LBA0.map $(PROGRAM) > $@.tmp
	mv $@.tmp $@

$(O)/lba0.elf: $(PROGRAM) $(O)/lba0.sym tools/le2elf.py
	python3 -I tools/le2elf.py -s $(O)/lba0.sym -f $(O)/lba0.fix -o $@\
		$(PROGRAM)

ORACLEDEPS=$(ORACLE)/asmoracle $(O)/lba0.elf $(O)/lba0.sym
oraclerun=rm -f $(O)/vectors.1 && $(ORACLE)/asmoracle $(1)\
	-w $(O)/vectors.1 $(O)/lba0.elf $(O)/lba0.sym &&\
	awk -v g=$(if $(1),1,0) '$$2 == 1 && (g || $$4 != "d")'\
	$(VECTORS) | diff - $(O)/vectors.1

# vectors records the oracle's digests, seeds 1 to 3, with the game's
# data where LBA2TMP holds it.
vectors: $(ORACLEDEPS)
	rm -f $(VECTORS).tmp
	for s in 1 2 3; do $(ORACLE)/asmoracle -s $$s $(GAMEFLAG)\
		-w $(VECTORS).tmp $(O)/lba0.elf $(O)/lba0.sym || exit 1; done
	mv $(VECTORS).tmp $(VECTORS)
endif

# test holds the program to its sums, and LBA2.DOS with the fixes to the
# vectors of seed 1 on its image alone.
test: all $(ORACLEDEPS)
	cd $(O) && sha256sum $(notdir $(PROGRAM)) | diff ../../$(SUMS_$(OS)) -
	$(call oraclerun,)

# check adds lint, and the vectors on the game's data, which it needs.
check: lint test
	$(if $(ORACLEDEPS),[ -d $(GAMEDIR) ] ||\
		{ echo "make: no $(GAMEDIR): check runs on the game's files" >&2; exit 1; })
	$(if $(ORACLEDEPS),$(call oraclerun,-g $(GAMEDIR)))
