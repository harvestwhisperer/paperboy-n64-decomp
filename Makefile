# Paperboy (N64) decompilation
#
#   make setup   [VERSION=us|pal]          prepare the first build: tools, libraries, split
#   make split   [VERSION=us|pal]          regenerate asm/ + assets/ with splat
#   make         [VERSION=...]             build the ROM, build/<ver>/shift/ (docs/shiftable.md)
#   make all-versions                      split + build every version
#   make MODERN_GCC=1 [VERSION=...]        build with $(CROSS)gcc/g++, not the SN compilers, into build/<ver>-modern/
#   make shift-check [VERSION=...]         the ROM and moved test ROMs: every address must move
#   make boot-test [VERSION=...]           those ROMs in mupen64plus against the retail one
#   make progress [VERSION=...]           matched/asm/library share of the code (verified build)
#   make assets                            convert the archive's files to assets/extract/ (docs/assets.md)
#   make lint / clean / distclean
#
# One codebase builds every version; VERSION selects config/<ver>/ and the -DVERSION_* macro.
# C++ (game) and C (libraries): src/, lib/<lib>/src/, shared by all versions; INCLUDE_ASM pulls
# asm/<ver>/nonmatchings/<tu>/<func>.s. SN toolchain: tools/setup/setup_sn.sh.

# no built-in rules: splat's .d files -include a .d per object, which `%: %.o` would try to make
MAKEFLAGS += --no-builtin-rules

VERSION ?= us
VERSIONS := us pal

BASEROM_us    := baserom.z64
BASEROM_pal   := baserom.pal.z64
BASEROM := $(BASEROM_$(VERSION))
VERSION_DEFINE_us    := VERSION_US
VERSION_DEFINE_pal   := VERSION_PAL
ifeq ($(BASEROM),)
$(error Unknown VERSION '$(VERSION)'; expected one of: $(VERSIONS))
endif
ifeq ($(filter setup clean distclean,$(MAKECMDGOALS))$(wildcard lib/libmus/src/player.c),)
$(error Missing lib/libmus/src; run 'make setup')
endif

BASENAME  := paperboy.$(VERSION)
# 1: the game and every library, libultra too, with a current GCC (README.md, "Modern GCC")
MODERN_GCC ?= 0
ifeq ($(filter 0 1,$(subst $() ,_,$(MODERN_GCC))),)
$(error Unknown MODERN_GCC '$(MODERN_GCC)'; expected 0 or 1)
endif
BUILD_DIR := build/$(VERSION)$(if $(filter 1,$(MODERN_GCC)),-modern)
ASM_DIR   := asm/$(VERSION)
ASSET_DIR := assets/$(VERSION)
CONFIG    := config/$(VERSION)
SPLAT_YAML:= $(CONFIG)/splat.$(VERSION).yaml
JAM_DIR   := assets/jam
JAM_LAYOUT:= config/jam/layout.tsv
JAM_FILES  = $(shell find $(JAM_DIR) -type f 2>/dev/null)

# SHIFTABLE links the same objects with a layout that follows their content (tools/shift_ld.py):
# 1 = the ROM to play or mod; pad, scatter = test layouts in which everything has moved.
# This branch changes the game, so there is no matching ROM to build: 1 is the default.
SHIFTABLE  ?= 1
SHIFT_PAD  ?= 0x10
SHIFT_SEED ?= 1
SHIFT_ARGS_1       :=
SHIFT_ARGS_pad     := --pad $(SHIFT_PAD)
SHIFT_ARGS_scatter := --pad $(SHIFT_PAD) --scatter $(SHIFT_SEED)
ifneq ($(filter-out 1 pad scatter,$(SHIFTABLE)),)
$(error Unknown SHIFTABLE '$(SHIFTABLE)'; expected 1, pad or scatter)
endif
OUT_DIR := $(BUILD_DIR)$(if $(SHIFTABLE),/shift$(patsubst %,-%,$(filter-out 1,$(SHIFTABLE))))

ROM := $(OUT_DIR)/$(BASENAME).z64
ELF := $(OUT_DIR)/$(BASENAME).elf
SPLAT_LD := build/$(VERSION)/$(BASENAME).ld
LD_SCRIPT := $(OUT_DIR)/$(BASENAME).ld
LD_MAP := $(OUT_DIR)/$(BASENAME).map

# ---------------------------------------------------------------- toolchain
CROSS   ?= mips-linux-gnu-
AS      := $(CROSS)as
LD      := $(CROSS)ld
OBJCOPY := $(CROSS)objcopy
PYTHON  ?= python3
SPLAT   ?= splat

# --no-pad-sections: objects end where their bytes end (the ROM has 4-aligned object ends)
ASFLAGS := -G0 -EB -march=vr4300 -mabi=32 -mips3 --no-pad-sections -Iinclude -I. \
           --defsym $(VERSION_DEFINE_$(VERSION))=1
LDFLAGS := -T $(LD_SCRIPT) -T config/n64_fixed_syms.ld -T $(CONFIG)/const_syms.ld -T $(CONFIG)/undefined_syms_auto.txt \
           -T $(CONFIG)/undefined_funcs_auto.txt -Map $(LD_MAP) --no-check-sections
ifneq ($(SHIFTABLE),)
# no atlas addresses; the ELF keeps its relocations for tools/shift_check.py
LDFLAGS := -T $(LD_SCRIPT) -T config/n64_fixed_syms.ld -Map $(LD_MAP) --emit-relocs --no-warn-rwx-segments
endif

# C and C++: SN "2.8.1 SN32 BUILD 4.0.0010" cc1n64 (C) / cc1pln64 (C++), -O2 -G0; asn64 syntax via
# modern-asn64 + GNU as (docs/compiler.md). Tools ask for these with `make print-*`.
CPP     := $(CROSS)cpp
SN_DIR  := tools/sn
CC1     := wibo $(SN_DIR)/gcc-2.8.1-sn/cc1n64.exe
CC1PL   := wibo $(SN_DIR)/gcc-2.8.1-sn/cc1pln64.exe
CFLAGS  := -quiet -G0 -O2
# The game's C++ is built -O3 (2.8.1: -O2 plus -finline-functions: small functions are deferred to
# the end of the TU in reverse order, after the static constructor pair); the libraries -O2
O3_SRCS := $(sort $(shell find src -name '*.cpp'))
cflags_for = $(if $(filter $(1),$(O3_SRCS)),$(subst -O2,-O3,$(CFLAGS)),$(CFLAGS))
ASN64   := $(PYTHON) tools/modern-asn64/modern-asn64.py
CPPFLAGS := -nostdinc -undef -D__GNUC__=2 -D__OPTIMIZE__ -Dmips -D__mips__ -D__mips \
            -D_MIPS_SZINT=32 -D_MIPS_SZLONG=32 -D_MIPSEB -D__CHAR_UNSIGNED__ \
            -D$(VERSION_DEFINE_$(VERSION)) -DBUILD_VERSION=VERSION_J -Iinclude -I. -Iultralib/include
# C keeps -P; C++ keeps the line markers, which scope `#pragma interface` to its own header.
# The game's display lists are F3DEX2 (gbi.h's F3DEX_GBI_2 encodings).
C_CPPFLAGS   := -x c -D_LANGUAGE_C -P $(CPPFLAGS)
CXX_CPPFLAGS := -x c++ -D_LANGUAGE_C_PLUS_PLUS -U__cplusplus -D__cplusplus -DF3DEX_GBI_2 $(CPPFLAGS)
C_ASFLAGS := -EB -march=vr4300 -mtune=vr4300 -G0 --no-pad-sections -I. -Iinclude

ifeq ($(MODERN_GCC),1)
ifeq ($(SHIFTABLE),)
$(error MODERN_GCC=1 needs a shiftable layout (SHIFTABLE=1, pad or scatter))
endif
CC  := $(CROSS)gcc
CXX := $(CROSS)g++
# the SN compilers' own macros (-undef, __GNUC__=2) are left out: this GCC defines its own
CPPFLAGS := -nostdinc -D_MIPS_SZINT=32 -D_MIPS_SZLONG=32 -D_MIPSEB -DMODERN_GCC \
            -D$(VERSION_DEFINE_$(VERSION)) -DBUILD_VERSION=VERSION_J -Iinclude -I. -Iultralib/include
C_CPPFLAGS   := -D_LANGUAGE_C $(CPPFLAGS)
CXX_CPPFLAGS := -nostdinc++ -D_LANGUAGE_C_PLUS_PLUS -DF3DEX_GBI_2 $(CPPFLAGS)
MODERN_FLAGS := -O2 -G0 -EB -march=vr4300 -mtune=vr4300 -mfix4300 -mabi=32 -mgp32 -mfp32 \
                -mno-abicalls -fno-PIC -mno-shared -ffreestanding -fno-builtin -funsigned-char
# The code was written for a 1998 compiler and depends on what later ones treat as undefined.
MODERN_FLAGS += -fno-strict-aliasing -fwrapv -fno-aggressive-loop-optimizations -fno-delete-null-pointer-checks
# Keep variables and functions in source order, as the SN compiler does
MODERN_FLAGS += -fno-toplevel-reorder
# Don't merge neighbouring 8/16-bit accesses into 32-bit ones: a cast to a stricter type can
# make the merged address misaligned, which the console doesn't tolerate (emulators do)
MODERN_FLAGS += -fno-store-merging
# Don't turn the loops in memcpy/memset-style functions into calls to themselves
MODERN_FLAGS += -fno-tree-loop-distribute-patterns
# Give uninitialized locals a fixed value: the SN build relies on what registers happen to hold.
# Falling off the end of a non-void function is the same problem.
MODERN_FLAGS += -ftrivial-auto-var-init=zero -Werror=return-type
# Same division by zero check as the SN compiler (break instead of teq)
MODERN_FLAGS += -mdivide-breaks
# Keep strings in .rodata, which tools/shift_check.py compares section by section
MODERN_FLAGS += -fno-merge-constants
MODERN_FLAGS += -Wall -Wno-unused-variable -Wno-unused-but-set-variable -Wno-parentheses -Wno-missing-braces \
                -Wno-sign-compare
MODERN_CFLAGS   := -std=gnu89 $(MODERN_FLAGS) -Werror=implicit-function-declaration
# No C++ runtime: constructors and destructors run from the lists tools/shift_ld.py builds; an
# allocation can return NULL (-fcheck-new)
MODERN_CXXFLAGS := -std=gnu++98 $(MODERN_FLAGS) -fno-exceptions -fno-rtti -fno-threadsafe-statics \
                   -fno-use-cxa-atexit -fcheck-new -Wno-write-strings -Wno-delete-non-virtual-dtor
# the SDK's n_loadParam ends without its return value, which no caller reads
$(BUILD_DIR)/lib/n_audio/src/n_load.o: MODERN_CFLAGS += -Wno-error=return-type
endif

# ---------------------------------------------------------------- sources
# Every object the splat-generated linker script links (asm, bins in any subdirectory).
O_FILES := $(patsubst build/$(VERSION)/%,$(BUILD_DIR)/%,$(sort $(shell grep -oE 'build/$(VERSION)/[^ ()]+\.o' $(SPLAT_LD) 2>/dev/null)))
ifneq ($(SHIFTABLE),)
O_FILES := $(filter-out $(BUILD_DIR)/$(ASM_DIR)/data/pad/% $(BUILD_DIR)/$(ASM_DIR)/data/link/% \
             $(BUILD_DIR)/$(ASSET_DIR)/romfill.o,$(O_FILES))
endif

.PHONY: all setup assets assets-check split verify progress clean distclean all-versions atlas lint shift-check boot-test FORCE check-nm print-cpp print-cxxcpp print-cflags print-c-asflags
.DEFAULT_GOAL := all

ifeq ($(SHIFTABLE),)
all: verify
endif

# everything the first build needs: tools, library sources, libultra (whatever is missing), then the split
setup:
	@PYTHON="$(PYTHON)" tools/setup/setup.sh $(BASEROM)
	@$(MAKE) --no-print-directory split VERSION=$(VERSION)

split:
	$(PYTHON) tools/atlas/atlas.py gen
	@$(MAKE) --no-print-directory splat-$(VERSION)
	$(PYTHON) tools/assets/ljam.py extract $(ASSET_DIR)/jam.bin $(JAM_DIR)

# one version's splat run and build: `make -j all-versions` runs the versions side by side (the atlas
# and assets/jam/, which they share, stay outside). Files splat writes again unchanged keep their
# times, so the build after a split compiles only what changed.
splat-%:
	@rm -rf build/$*/old build/$*/paperboy.$*.ld
	@mkdir -p research/splat build/$*/old asm/$* assets/$*
	@mv asm/$* build/$*/old/asm; mv assets/$* build/$*/old/assets
	$(SPLAT) split config/$*/splat.$*.yaml 2>&1 | tee research/splat/$*.log | grep -iE 'error|warn' || true
	@test -f build/$*/paperboy.$*.ld
	@$(PYTHON) tools/keep_mtimes.py build/$*/old/asm asm/$* build/$*/old/assets assets/$*
	@rm -rf build/$*/old

build-%:
	@$(MAKE) --no-print-directory VERSION=$*

$(SPLAT_LD):
	@echo "Missing $(SPLAT_LD); run 'make split VERSION=$(VERSION)' first" && false

.SECONDEXPANSION:
# C/C++ file -> preprocessed -> cc1 asm -> object; also rebuilt when its INCLUDE_ASM'd asm changes.
# per-library flags (lib/<lib>/README.md)
# libmus 3.14 (three dated changes reverted), built for the n_audio synthesizer; <libaudio.h> from PR/
$(BUILD_DIR)/lib/libmus/src/%.o: C_CPPFLAGS += -Ilib/libmus/src -Iultralib/include/PR -DSUPPORT_NAUDIO
# n_audio: the n_gaudio_sc source (its makefile says -O3; -O2 is what matches)
$(BUILD_DIR)/lib/n_audio/src/%.o: C_CPPFLAGS += -Ilib/n_audio/src -Iultralib/include/PR \
                                               -Iultralib/include/compiler/$(if $(filter 1,$(MODERN_GCC)),modern_gcc,gcc) -DN_MICRO

ifeq ($(MODERN_GCC),1)
$(BUILD_DIR)/%.o: %.c Makefile
	@mkdir -p $(dir $@)
	$(CC) $(C_CPPFLAGS) $(MODERN_CFLAGS) -MMD -MP -MT $@ -MF $(@:.o=.d) -c -o $@ $<

$(BUILD_DIR)/%.o: %.cpp Makefile
	@mkdir -p $(dir $@)
	$(CXX) $(CXX_CPPFLAGS) $(MODERN_CXXFLAGS) -MMD -MP -MT $@ -MF $(@:.o=.d) -c -o $@ $<
else
$(BUILD_DIR)/%.o: %.c $$(wildcard $(ASM_DIR)/nonmatchings/$$*/*.s) Makefile
	@mkdir -p $(dir $@)
	$(CPP) $(C_CPPFLAGS) -MMD -MP -MT $@ -MF $(@:.o=.d) -o $(@:.o=.i) $<
	$(CC1) $(call cflags_for,$<) $(@:.o=.i) -o $(@:.o=.cc.s)
	$(ASN64) $(AS) $(@:.o=.cc.s) $(C_ASFLAGS) -o $@

# cc1pln64 accepts a call to an undeclared function (an implicit `int f(...)`) with a warning:
# that changes the code, so it fails the build.
$(BUILD_DIR)/%.o: %.cpp $$(wildcard $(ASM_DIR)/nonmatchings/$$*/*.s) Makefile
	@mkdir -p $(dir $@)
	$(CPP) $(CXX_CPPFLAGS) -MMD -MP -MT $@ -MF $(@:.o=.d) -o $(@:.o=.ii) $<
	$(CC1PL) $(call cflags_for,$<) $(@:.o=.ii) -o $(@:.o=.cc.s) 2> $(@:.o=.err); s=$$?; cat $(@:.o=.err) >&2; \
	    if grep -q "implicit declaration" $(@:.o=.err); then echo "$<: call to an undeclared function" >&2; exit 1; fi; exit $$s
	$(ASN64) $(AS) $(@:.o=.cc.s) $(C_ASFLAGS) -o $@
endif

# libultra (splat segment type `ultralib`): the members of ultralib's 2.0J libgultra_rom archive
ifeq ($(MODERN_GCC),1)
ULTRALIB_A := ultralib/build/modern/J/libgultra_rom/libgultra_rom.a
$(ULTRALIB_A): tools/setup/setup_ultralib.sh
	@env -u VERSION -u MAKEFLAGS -u MFLAGS -u MAKELEVEL CROSS=$(CROSS) tools/setup/setup_ultralib.sh modern
	@touch $@
$(BUILD_DIR)/lib/libultra/src/%.o: $(ULTRALIB_A)
	@mkdir -p $(dir $@)
	$(CROSS)ar p $(ULTRALIB_A) $(notdir $*).o > $@
else
ULTRALIB_A := ultralib/build/J/libgultra_rom/libgultra_rom.a
$(ULTRALIB_A):
	@echo "Missing $(ULTRALIB_A); run tools/setup/setup_ultralib.sh" && false
$(BUILD_DIR)/lib/libultra/src/%.o: $(ULTRALIB_A) tools/lib_member.py
	@mkdir -p $(dir $@)
	$(PYTHON) tools/lib_member.py $(ULTRALIB_A) $(notdir $*).o $@
endif

$(BUILD_DIR)/%.o: %.s
	@mkdir -p $(dir $@)
	$(AS) $(ASFLAGS) -o $@ $<

# The LJAM archive is rebuilt from its files (assets/jam/, the same in every version) and
# config/jam/layout.tsv; tools/assets/ljam.py, docs/formats/ljam.md.
$(BUILD_DIR)/game.jam: $(JAM_LAYOUT) tools/assets/ljam.py $(JAM_FILES)
	@mkdir -p $(dir $@)
	$(PYTHON) tools/assets/ljam.py pack $(JAM_DIR) $@ --layout $(JAM_LAYOUT)
$(BUILD_DIR)/$(ASSET_DIR)/jam.o: $(BUILD_DIR)/game.jam
	@mkdir -p $(dir $@)
	$(OBJCOPY) -I binary -O elf32-tradbigmips -B mips $< $@

$(BUILD_DIR)/%.o: %.bin
	@mkdir -p $(dir $@)
	$(OBJCOPY) -I binary -O elf32-tradbigmips -B mips $< $@

ifeq ($(SHIFTABLE),)
$(ELF): $(O_FILES) $(LD_SCRIPT)
	$(LD) $(LDFLAGS) -o $@

$(ROM): $(ELF)
	$(OBJCOPY) -O binary $< $@

verify: $(ROM)
	@$(PYTHON) tools/verify_rom.py $(ROM) $(BASEROM)
else
all: $(ROM)

# written again only when it changes
$(LD_SCRIPT): $(SPLAT_LD) $(O_FILES) FORCE
	$(PYTHON) tools/shift_ld.py $(VERSION) $(OUT_DIR) $(SHIFT_ARGS_$(SHIFTABLE)) $(if $(filter 1,$(MODERN_GCC)),--build $(BUILD_DIR))
$(OUT_DIR)/link_lists.s: $(LD_SCRIPT)
$(OUT_DIR)/link_lists.o: $(OUT_DIR)/link_lists.s
	$(AS) $(ASFLAGS) -o $@ $<

$(ELF): $(O_FILES) $(LD_SCRIPT) $(OUT_DIR)/link_lists.o config/n64_fixed_syms.ld
	$(LD) $(LDFLAGS) -o $@

$(ROM): $(ELF)
	$(OBJCOPY) -O binary $< $@
	$(PYTHON) tools/romfix.py $@
endif

# The ROM and the two moved ones, then every word of the moved ones against the first.
shift-check:
	@$(MAKE) --no-print-directory VERSION=$(VERSION) SHIFTABLE=1
	@$(MAKE) --no-print-directory -j2 $(foreach l,pad scatter,shiftable-$(VERSION)-$(l))
	$(PYTHON) tools/shift_check.py $(VERSION) --base shift --build $(BUILD_DIR)
shiftable-$(VERSION)-%:
	@$(MAKE) --no-print-directory VERSION=$(VERSION) SHIFTABLE=$*

# the retail ROM and the shiftable ones play the same inputs (needs mupen64plus and Pillow)
boot-test: shift-check
	$(PYTHON) tools/emu/boot_test.py -v $(VERSION) --build $(BUILD_DIR)
	$(PYTHON) tools/emu/boot_test.py -v $(VERSION) --build $(BUILD_DIR) --no-pak shift

all-versions:
	$(PYTHON) tools/atlas/atlas.py gen
	@$(MAKE) --no-print-directory $(VERSIONS:%=splat-%)
	@set -e; for v in $(VERSIONS); do $(PYTHON) tools/assets/ljam.py extract assets/$$v/jam.bin $(JAM_DIR); done
	@$(MAKE) --no-print-directory $(VERSIONS:%=build-%)

# the C/C++ pipeline of this VERSION, for tools (tools/compare_func.py)
assets:
	$(PYTHON) tools/assets/extract.py all

assets-check:
	$(PYTHON) tools/assets/rebuild.py all --check --fresh

print-cpp:
	@echo $(CPP) $(C_CPPFLAGS)
print-cxxcpp:
	@echo $(CPP) $(CXX_CPPFLAGS)
print-cflags:
	@echo $(CFLAGS)
print-o3-srcs:
	@echo $(O3_SRCS)
print-c-asflags:
	@echo $(C_ASFLAGS)

# matched-code report for VERSION (tools/progress.py builds and verifies it first)
progress:
	@$(PYTHON) tools/progress.py $(VERSION)

# NON_MATCHING drafts: compile every source that has them with -DNON_MATCHING (objects are not
# linked; the ROM check covers the matching build)
check-nm:
	@set -e; l=$$(grep -rlE '^#if(def[[:space:]]+|[[:space:]]+defined[[:space:]]*\(?)NON_MATCHING' src lib --include='*.c' --include='*.cpp' || true); \
	    if [ -z "$$l" ]; then echo "check-nm: no NON_MATCHING drafts"; exit 0; fi; \
	    $(MAKE) --no-print-directory $$(printf 'nm/%s ' $$l); \
	    echo "check-nm: $$(echo $$l | wc -w) file(s) with NON_MATCHING drafts compile and assemble ($(VERSION))"

nm/%:
	@f=$*; case $$f in *.cpp) pp="$(CXX_CPPFLAGS)"; cc="$(CC1PL)";; *) pp="$(C_CPPFLAGS)"; cc="$(CC1)";; esac; \
	    o=build/$(VERSION)-nm/$${f%.*}; mkdir -p $$(dirname $$o); \
	    $(CPP) $$pp -DNON_MATCHING -o $$o.i $$f || exit 1; \
	    $$cc $(call cflags_for,$*) $$o.i -o $$o.s 2> $$o.err || { cat $$o.err; exit 1; }; \
	    if grep "implicit declaration" $$o.err; then echo "$$f: call to an undeclared function"; exit 1; fi; \
	    $(ASN64) $(AS) $$o.s $(C_ASFLAGS) -o $$o.o

atlas:
	$(PYTHON) tools/atlas/atlas.py gen

lint:
	$(PYTHON) tools/atlas/atlas.py lint
	$(PYTHON) tools/gen_c.py --check
	$(PYTHON) tools/sect_split.py --check
	$(PYTHON) tools/assets/keyword_headers.py --check

clean:
	rm -rf $(BUILD_DIR)

distclean:
	rm -rf build asm assets config/*/undefined_*_auto.txt

-include $(O_FILES:.o=.d)
