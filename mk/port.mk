# port.mk builds, for the target that OS and ARCH name, with gcc or
# clang on Linux and mingw-w64 for Windows, asmreplay: asmoracle's tests
# without LBA2.DOS's image, its translations of the assembly into C and
# the models they run on (make replay), which make test runs, and holds
# LBA2.DOS's modules in C but those that drive its hardware (PORTMODS)
# to C99 in the port's configuration (make c99).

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
COMPILE=$(CROSS)$(CC) $(M_$(OS)_$(ARCH)) $(WARN_$(CC))

# A Windows program ends in .exe.
EXE_windows=.exe
EXE=$(EXE_$(OS))

# RUN starts a Windows program under Wine, in the project's prefix and
# Xephyr (tools/winerun), and HOSTPATH gives it a path as Wine names it.
RUN_windows=tools/winerun -q
RUN=$(RUN_$(OS))
HOSTPATH_linux=$(1)
HOSTPATH_windows='Z:$(subst /,\,$(abspath $(1)))'
HOSTPATH=$(HOSTPATH_$(OS))

# all builds asmreplay, the target's program.
all: replay

# replay builds asmreplay: asmoracle's tests built without LBA2.DOS's
# image (REPLAY) by the target's compiler, ours alone held to the
# vectors, which make test runs. Its objects lie in R.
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
	$(REPLAYCOMPILE) -o $@ $^

# make c99: the C as C99, the target's compiler reading each module a
# port builds, sys/compat.h first, in the configuration of neither 1997
# build, the port's, and with every warning on the new C. A diagnostic
# fails the check, but clang's at the faults the old C keeps as it
# shipped them (C99OLDFLAGS): a char[256] ended at [256], a comparison
# out of its type's range and a loop emptied by its semicolon.
C99FLAGS=-std=c99 -pedantic -Werror -fsyntax-only -funsigned-char\
	-include sys/compat.h -Ilib386/h
C99NEWFLAGS=-Wall -Wextra -Wno-unknown-pragmas -Isys $(SOFTFLOATAPI)
C99OLDFLAGS_clang=-Wno-array-bounds -Wno-empty-body\
	-Wno-tautological-constant-out-of-range-compare

$(O)/c99/%.ok: %.c sys/compat.h sys/dos.h
	@mkdir -p $(@D)
	$(COMPILE) $(C99FLAGS)\
		$(if $(filter $*,$(XLATMODS) $(PRAGMAMODS)),$(C99NEWFLAGS),$(C99OLDFLAGS_$(CC)))\
		-MMD -MP -MF $(@:.ok=.d) -MT $@ $(call c99defs,$<) $<
	touch $@

c99: $(PORTMODS:%=$(O)/c99/%.ok)

# test runs what needs the tree alone: the unit tests (test/unit),
# asmreplay on the vectors.
test: replay
	test/unit $(O)

# check runs lint and test, then the tests on the game's files in
# LBA2TMP, the EU CD's game directory named and failed where missing:
# asmreplay on the vectors of the game's data.
check: lint test
	for d in $(GAMEDIR); do\
		[ -d "$$d" ] || { echo "make: no $$d: check runs on the game's files" >&2; exit 1; };\
	done
	$(RUN) $(O)/asmreplay$(EXE) -d -g $(call HOSTPATH,$(GAMEDIR)) $(call HOSTPATH,$(VECTORS))

-include $(wildcard $(O)/*.d $(O)/*/*.d $(O)/*/*/*.d $(O)/*/*/*/*.d $(O)/*/*/*/*/*.d)
