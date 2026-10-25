# oracle.mk builds asmoracle, LBA2.DOS's assembly against its
# translations into C (tools/oracle/asmoracle.c), on the program's image
# as tools/le2elf.py lays it out, its symbols read from the link's map by
# tools/wmap2sym.py, into build/oracle, 32-bit, its objects in
# build/oracle/asm, and asmoracle-asan, the same under AddressSanitizer,
# its objects in build/oracle/asan: a translation that reads or writes
# past its arrays where no test reads it back fails it there
# (tools/mutate.py's second test). make test on dos-386-watcom-fixes
# runs asmoracle after the program's SHA-256.

# -Werror lies in ORACLECC: a build that gives a compiler of its own
# takes a warning and goes on.
ORACLECC=gcc -Werror
ORACLECFLAGS=-m32 -std=c99 -pedantic -Wall -Wextra -Wno-unknown-pragmas -O2 -g
ORACLELDFLAGS=-m32 -no-pie
ORACLEPORTFLAGS=-funsigned-char -fno-strict-aliasing -fwrapv
ASANFLAGS=-fsanitize=address -fno-omit-frame-pointer

# the calls into the assembly, made from the headers' pragmas
$(ORACLE)/thunks.c $(ORACLE)/thunks.h &: tools/oracle/thunks.py $(HEADERS)
	@mkdir -p $(@D)
	python3 -I tools/oracle/thunks.py $(ORACLE)/thunks.c $(ORACLE)/thunks.h\
		$(HEADERS)

# oraclebuild dir prog flags: asmoracle's objects in dir, each compiled
# with flags after ORACLECFLAGS and ORACLEPORTFLAGS, the headers it read
# written beside it (-MMD), and prog linked from them with flags after
# ORACLELDFLAGS. SoftFloat compiles as published in both.
define oraclebuild
$(1)/thunks.o: $(ORACLE)/thunks.c $(ORACLE)/thunks.h
	@mkdir -p $$(@D)
	$$(ORACLECC) $$(ORACLECFLAGS) $$(ORACLEPORTFLAGS) -MMD -MP $(3)\
		-include sys/compat.h -Ilib386/h -Itools/oracle -c -o $$@ $$<

$$(ORACLEMAIN:%=$(1)/%.o): $(1)/%.o: %.c $(ORACLE)/thunks.h
	@mkdir -p $$(@D)
	$$(ORACLECC) $$(ORACLECFLAGS) $$(ORACLEPORTFLAGS) -MMD -MP $(3)\
		$$(SOFTFLOATAPI) -Isys -c -o $$@ $$<

$$(MODELS:%=$(1)/%.o): $(1)/%.o: %.c
	@mkdir -p $$(@D)
	$$(ORACLECC) $$(ORACLECFLAGS) $$(ORACLEPORTFLAGS) -MMD -MP $(3)\
		$$(SOFTFLOATAPI) -Isys -c -o $$@ $$<

$$(SOFTFLOAT:%=$(1)/%.o): $(1)/%.o: %.c
	@mkdir -p $$(@D)
	$$(ORACLECC) -m32 -O2 $$(SOFTFLOATFLAGS) -MMD -MP -c -o $$@ $$<

$(1)/%.o: %.c $(ORACLE)/thunks.h
	@mkdir -p $$(@D)
	$$(ORACLECC) $$(ORACLECFLAGS) $$(ORACLEPORTFLAGS) -MMD -MP $(3)\
		-include sys/compat.h -Ilib386/h -Isys -I$(ORACLE) $$(SOFTFLOATAPI)\
		$$(call c99defs,$$<) -c -o $$@ $$<

$(2): $$(patsubst %,$(1)/%.o,$$(ORACLEMAIN) $$(ORACLETESTS) $$(XLATMODS)\
		$$(PRAGMAMODS) $$(MODELS) $$(SOFTFLOAT)) $(1)/thunks.o
	$$(ORACLECC) $$(ORACLELDFLAGS) $(3) -o $$@ $$^

-include $$(patsubst %,$(1)/%.d,thunks $$(ORACLEMAIN) $$(ORACLETESTS)\
	$$(XLATMODS) $$(PRAGMAMODS) $$(MODELS) $$(SOFTFLOAT))
endef
$(eval $(call oraclebuild,$(ORACLE)/asm,$(ORACLE)/asmoracle,))
$(eval $(call oraclebuild,$(ORACLE)/asan,$(ORACLE)/asmoracle-asan,$(ASANFLAGS)))

# oracles builds asmoracle, asan asmoracle-asan.
oracles: $(ORACLE)/asmoracle
asan: $(ORACLE)/asmoracle-asan
