# fetch.mk installs the tools a target's build needs into $(LBA2TMP)/tools,
# each from its archive in $(LBA2TMP)/downloads, which make fetch
# downloads there when it is missing and holds to its SHA-256. It alone
# names the versions of what make fetches.

# Each tool's version, the URL of its archive and the archive's SHA-256:
# Watcom C/C++ 10.6, which built LBA2.DOS and LBA2.EXE, and 11.0, which
# compiled five of LBA2.DOS's modules and whose headers give LBA2.EXE
# DirectDraw's, MASM 6.11, which assembled LBA2.DOS's cpu.asm, and its
# level d, which assembled the rest: 6.11 patched by ML611D.EXE, which
# WinWorld's archive of the 6.14 update carries. Then OpenWatcom 2 by
# the date of its snapshot, whose C compiler make c99 runs, and SDL3 for
# mingw-w64, which a Windows target of the port links (a Linux target
# takes the system's). WinWorld's mirror serves an archive to a client
# once the site's download link has sent it there: its URLs are those
# links.
W106_VERSION=10.6
W106_URL=https://winworldpc.com/download/0ec3ab5b-c5a1-3fc3-8811-c3a5c290c2a8/from/c39ac2af-c381-c2bf-1b25-11c3a4e284a2
W106_SHA256=74309ccf508f015c46c9ff47a16915c155a3b131037350448ec088ce4ab44742

W110_VERSION=11.0
W110_URL=https://winworldpc.com/download/83c8eaad-588f-11e9-9db4-fa163e9022f0/from/c39ac2af-c381-c2bf-1b25-11c3a4e284a2
W110_SHA256=aefec52f85b0bfc03c1aaa92d30a4932d2c89650f75edfc549fe4b6fae465f0a

ML_VERSION=6.11
ML_URL=https://winworldpc.com/download/c3bcc389-53c3-b2c2-a1c3-ac11c3a4c2ac/from/c39ac2af-c381-c2bf-1b25-11c3a4e284a2
ML_SHA256=8aa662e8f4b4b7cf4c2d5f87ae31484dcce7f23cd89a6d82a93ab9d9f37b4be5
ML_PATCH=d
ML_PATCH_URL=https://winworldpc.com/download/0a37c2b7-46c2-a1c3-ad11-c3a4c2ac5a54/from/c39ac2af-c381-c2bf-1b25-11c3a4e284a2
ML_PATCH_SHA256=5bed3963089b7765d9f438527786c4f40961301e680bfcae727508e91c1fe080

OW2_VERSION=2026-10-01
OW2_URL=https://github.com/open-watcom/open-watcom-v2/releases/download/$(OW2_VERSION)-Build/ow-snapshot.tar.xz
OW2_SHA256=e6aa1b1e40ac8bbf97658d2c70fff8a4242d6ca4a1c60806f2baa5317083d4fe

SDL_VERSION=3.4.20
SDL_URL=https://github.com/libsdl-org/SDL/releases/download/release-$(SDL_VERSION)/SDL3-devel-$(SDL_VERSION)-mingw.tar.gz
SDL_SHA256=d2d3bf3fb97a90b22e908a306d7362631ef1bab229d988fe6669595dc29cd9ed

# DL holds the downloads, each named by its version, and TOOLS the
# tools: Watcom C/C++ 10.6's CD in W106 and its headers in H106, every
# name in lower case, as OpenWatcom reads them, 11.0's CD in W110, MASM
# 6.11 in ML611 and 6.11d beside it, where tools/toolchain installs
# them, OpenWatcom 2 in OW2 and its C compiler OW, SDL3 in SDLDIR.
DL=$(LBA2TMP)/downloads
TOOLS=$(LBA2TMP)/tools
W106_7Z=$(DL)/watcom-$(W106_VERSION).7z
W110_7Z=$(DL)/watcom-$(W110_VERSION).7z
ML_7Z=$(DL)/masm-$(ML_VERSION).7z
ML_PATCH_7Z=$(DL)/masm-$(ML_VERSION)$(ML_PATCH).7z
OW2_TXZ=$(DL)/ow-snapshot-$(OW2_VERSION).tar.xz
SDL_TGZ=$(DL)/sdl3-devel-$(SDL_VERSION)-mingw.tar.gz
W106=$(TOOLS)/watcom/w106/cd
H106=$(TOOLS)/watcom/w106/hl
W110=$(TOOLS)/watcom/w110/cd
ML611=$(TOOLS)/masm/611/bin
OW2=$(TOOLS)/ow2
OW=$(OW2)/binl64/wcc386
SDLDIR=$(TOOLS)/sdl

# Each tool's stamp, named by its version, which make fetch writes once
# the tool is installed. The rules that run a tool name its stamp, so
# that a build stops at a tool that is missing or at another version.
# MASM's is named by its patch's level.
W106_OK=$(TOOLS)/w106-$(W106_VERSION).ok
W110_OK=$(TOOLS)/w110-$(W110_VERSION).ok
ML_OK=$(TOOLS)/masm-$(ML_VERSION)$(ML_PATCH).ok
OW2_OK=$(TOOLS)/ow2-$(OW2_VERSION).ok
SDL_OK=$(TOOLS)/sdl-$(SDL_VERSION).ok

# fetch installs what the target needs: for the 1997 programs Watcom
# C/C++ 10.6 and 11.0, MASM 6.11 and 6.11d and OpenWatcom 2, and for the
# port on Windows SDL3.
FETCH_watcom=\
	$(W106_OK)\
	$(W110_OK)\
	$(ML_OK)\
	$(OW2_OK)\

FETCH_windows_gcc=\
	$(SDL_OK)\

fetch: $(FETCH_$(OS)) $(FETCH_$(CC)) $(FETCH_$(OS)_$(CC))

ifeq ($(filter fetch,$(MAKECMDGOALS)),)
# Outside make fetch a stamp that is missing stops the build.
$(W106_OK) $(W110_OK) $(ML_OK) $(OW2_OK) $(SDL_OK):
	@echo "no $@: run make fetch OS=$(OS) ARCH=$(ARCH) CC=$(CC)" >&2; exit 1
else
# CURL downloads a URL, and tries again when the network or the server
# fails.
CURL=curl -fsSL --retry 5 --retry-all-errors

# FETCH gives $@ the file of the SHA-256 $(2): the one there where it
# holds that sum, as one restored from an older cache may not, else the
# first the URLs $(1), tried in turn, serve with it into DL/tmp. Each
# archive's rule runs at every make fetch (FORCE).
define FETCH
if [ -f $@ ] && echo '$(2)  $@' | sha256sum --quiet -c > /dev/null 2>&1; then :; else\
	mkdir -p $(DL)/tmp && for u in $(foreach u,$(1),'$(u)'); do\
		$(CURL) -o $(DL)/tmp/$(@F) "$$u" &&\
		echo '$(2)  $(DL)/tmp/$(@F)' | sha256sum --quiet -c && break; done &&\
	echo '$(2)  $(DL)/tmp/$(@F)' | sha256sum --quiet -c && mv $(DL)/tmp/$(@F) $@; fi
endef
.PHONY: FORCE
FORCE:

# CHECK holds the archive $< to the SHA-256 $(1), as one found in DL
# may come from elsewhere. An install removes its tool's stamps first
# and makes its own last, so that one cut short leaves none.
CHECK=echo '$(1)  $<' | sha256sum --quiet -c

$(W106_7Z): FORCE
	$(call FETCH,$(W106_URL),$(W106_SHA256))
$(W110_7Z): FORCE
	$(call FETCH,$(W110_URL),$(W110_SHA256))
$(ML_7Z): FORCE
	$(call FETCH,$(ML_URL),$(ML_SHA256))
$(ML_PATCH_7Z): FORCE
	$(call FETCH,$(ML_PATCH_URL),$(ML_PATCH_SHA256))
$(OW2_TXZ): FORCE
	$(call FETCH,$(OW2_URL),$(OW2_SHA256))
$(SDL_TGZ): FORCE
	$(call FETCH,$(SDL_URL),$(SDL_SHA256))

# Watcom C/C++ 10.6 and 11.0 copied from their CDs' images, and MASM
# 6.11's ML expanded from its first floppy by its own DECOMP.EXE, then
# patched to 6.11d by ML611D.EXE, both in DOSBox, by tools/toolchain.
$(W106_OK): $(W106_7Z)
	rm -f $(TOOLS)/w106-*.ok
	$(call CHECK,$(W106_SHA256))
	tools/toolchain w106 $<
	touch $@
$(W110_OK): $(W110_7Z)
	rm -f $(TOOLS)/w110-*.ok
	$(call CHECK,$(W110_SHA256))
	tools/toolchain w110 $<
	touch $@
$(ML_OK): $(ML_7Z) $(ML_PATCH_7Z)
	rm -f $(TOOLS)/masm-*.ok
	$(call CHECK,$(ML_SHA256))
	echo '$(ML_PATCH_SHA256)  $(ML_PATCH_7Z)' | sha256sum --quiet -c
	tools/toolchain masm $(ML_7Z) $(ML_PATCH_7Z)
	touch $@

# OpenWatcom 2's C compiler for Linux.
$(OW2_OK): $(OW2_TXZ)
	rm -f $(TOOLS)/ow2-*.ok
	$(call CHECK,$(OW2_SHA256))
	rm -rf $(OW2) && mkdir -p $(OW2)
	tar -xJf $< -C $(OW2) ./binl64/wcc386
	touch $@

# SDL3 for mingw-w64, each architecture under mingw-w64's name for it.
$(SDL_OK): $(SDL_TGZ)
	rm -f $(TOOLS)/sdl-*.ok
	$(call CHECK,$(SDL_SHA256))
	rm -rf $(SDLDIR) && mkdir -p $(SDLDIR) && tar -xzf $< -C $(SDLDIR) --strip-components=1
	touch $@
endif
