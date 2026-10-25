# port.mk holds, for the target that OS and ARCH name, with gcc or clang
# on Linux and mingw-w64 for Windows, LBA2.DOS's modules in C but those
# that drive its hardware (PORTMODS) to C99 in the port's configuration
# (make c99).

# The compiler's command. gcc and clang take the architecture as a flag
# on Linux, and mingw-w64 names it in the command, which CROSS= leaves
# to the shell's own tools on Windows itself (MSYS2's UCRT64). clang
# passes by sys/compat.h's packing.
MINGW_386=i686-w64-mingw32
CROSS_windows=$(MINGW_$(ARCH))-
CROSS=$(CROSS_$(OS))
M_linux_386=-m32
WARN_clang=-Wno-pragma-pack
COMPILE=$(CROSS)$(CC) $(M_$(OS)_$(ARCH)) $(WARN_$(CC))

# make c99: the C as C99, the target's compiler reading each module a
# port builds, sys/compat.h first, in the configuration of neither 1997
# build, the port's. A diagnostic fails the check, but clang's at the
# faults the old C keeps as it shipped them (C99OLD): a char[256] ended
# at [256], a comparison out of its type's range and a loop emptied by
# its semicolon.
C99FLAGS=-std=c99 -pedantic -Werror -fsyntax-only -funsigned-char\
	-include sys/compat.h -Ilib386/h
C99OLD_clang=-Wno-array-bounds -Wno-empty-body\
	-Wno-tautological-constant-out-of-range-compare

$(O)/c99/%.ok: %.c sys/compat.h sys/dos.h
	@mkdir -p $(@D)
	$(COMPILE) $(C99FLAGS) $(C99OLD_$(CC))\
		-MMD -MP -MF $(@:.ok=.d) -MT $@ $(call c99defs,$<) $<
	touch $@

c99: $(PORTMODS:%=$(O)/c99/%.ok)

-include $(wildcard $(O)/*.d $(O)/*/*.d $(O)/*/*/*.d $(O)/*/*/*/*.d $(O)/*/*/*/*/*.d)
