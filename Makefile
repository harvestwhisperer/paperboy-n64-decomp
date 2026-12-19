# Paperboy (N64) decompilation
#
#   make split   [VERSION=us|pal]          regenerate asm/ + assets/ with splat
#   make         [VERSION=...]             build and verify against the original ROM
#   make all-versions                      split + build + verify every version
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
ifeq ($(wildcard lib/libmus/src/player.c),)
$(error Missing lib/libmus/src; run tools/setup/setup_libmus.py)
endif

BASENAME  := paperboy.$(VERSION)
BUILD_DIR := build/$(VERSION)
ASM_DIR   := asm/$(VERSION)
ASSET_DIR := assets/$(VERSION)
CONFIG    := config/$(VERSION)
SPLAT_YAML:= $(CONFIG)/splat.$(VERSION).yaml
JAM_DIR   := assets/jam
JAM_LAYOUT:= config/jam/layout.tsv
JAM_FILES  = $(shell find $(JAM_DIR) -type f 2>/dev/null)

ROM := $(BUILD_DIR)/$(BASENAME).z64
ELF := $(BUILD_DIR)/$(BASENAME).elf
LD_SCRIPT := $(BUILD_DIR)/$(BASENAME).ld
LD_MAP := $(BUILD_DIR)/$(BASENAME).map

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

# C and C++: SN "2.8.1 SN32 BUILD 4.0.0010" cc1n64 (C) / cc1pln64 (C++), -O2 -G0; asn64 syntax via
# modern-asn64 + GNU as (docs/compiler.md). Tools ask for these with `make print-*`.
CPP     := $(CROSS)cpp
SN_DIR  := tools/sn
CC1     := wibo $(SN_DIR)/gcc-2.8.1-sn/cc1n64.exe
CC1PL   := wibo $(SN_DIR)/gcc-2.8.1-sn/cc1pln64.exe
CFLAGS  := -quiet -G0 -O2
# TUs the original built with -O3 (2.8.1: -O2 plus -finline-functions: small functions are
# deferred to the end of the TU in reverse order, after the static constructor pair)
O3_SRCS := \
    src/main/cmb_model_part_data.cpp \
    src/main/controller_device.cpp \
    src/main/direction_pad.cpp \
    src/main/game_component.cpp \
    src/main/game_context.cpp \
    src/main/game_main.cpp \
    src/main/game_music.cpp \
    src/main/game_session_base.cpp \
    src/main/game_sub_context.cpp \
    src/main/gdb_model_index_array.cpp \
    src/main/gdb_model_index_array_base.cpp \
    src/main/gol_animated_entity.cpp \
    src/main/gol_animation_table.cpp \
    src/main/gol_app.cpp \
    src/main/gol_bin_parser.cpp \
    src/main/gol_bmp_file.cpp \
    src/main/gol_camera_base.cpp \
    src/main/gol_common_draw_state.cpp \
    src/main/gol_display_surface.cpp \
    src/main/gol_draw_state.cpp \
    src/main/gol_file_parser.cpp \
    src/main/gol_file_source.cpp \
    src/main/gol_font_base.cpp \
    src/main/gol_font_table.cpp \
    src/main/gol_img_file.cpp \
    src/main/gol_keyword_parser.cpp \
    src/main/gol_material.cpp \
    src/main/gol_model_base.cpp \
    src/main/gol_model_entity.cpp \
    src/main/gol_model_material_table.cpp \
    src/main/gol_name_table.cpp \
    src/main/gol_paletted_texture.cpp \
    src/main/gol_string.cpp \
    src/main/gol_string_table.cpp \
    src/main/gol_surface.cpp \
    src/main/gol_surface_format.cpp \
    src/main/gol_text_parser.cpp \
    src/main/gol_texture.cpp \
    src/main/gol_texture_palette.cpp \
    src/main/gol_texture_set.cpp \
    src/main/gol_tga_file.cpp \
    src/main/gol_transform.cpp \
    src/main/gol_transform_base.cpp \
    src/main/heap.cpp \
    src/main/heap_pool.cpp \
    src/main/input_device.cpp \
    src/main/input_event_queue.cpp \
    src/main/input_manager.cpp \
    src/main/level_slot_flags.cpp \
    src/main/math.cpp \
    src/main/mus_audio_driver.cpp \
    src/main/mus_music_bank.cpp \
    src/main/mus_song.cpp \
    src/main/mus_sound_bank.cpp \
    src/main/mus_sound_source.cpp \
    src/main/mus_sound_voice.cpp \
    src/main/music_bank.cpp \
    src/main/music_player.cpp \
    src/main/n64_app.cpp \
    src/main/n64_camera.cpp \
    src/main/n64_color_normal_vertex_array.cpp \
    src/main/n64_controller_system.cpp \
    src/main/n64_display_list.cpp \
    src/main/n64_draw_state.cpp \
    src/main/n64_font.cpp \
    src/main/n64_frame_buffer.cpp \
    src/main/n64_material.cpp \
    src/main/n64_material_set.cpp \
    src/main/n64_model.cpp \
    src/main/n64_offscreen_device.cpp \
    src/main/n64_palette.cpp \
    src/main/n64_platform.cpp \
    src/main/n64_render_context.cpp \
    src/main/n64_scene.cpp \
    src/main/n64_skeleton.cpp \
    src/main/n64_texture.cpp \
    src/main/n64_texture_set.cpp \
    src/main/n64_tiled_surface.cpp \
    src/main/n64_tiled_surface_set.cpp \
    src/main/n64_vertex_array.cpp \
    src/main/n64_zbuffer.cpp \
    src/main/name_utils.cpp \
    src/main/null_sound_voice.cpp \
    src/main/operator_new.cpp \
    src/main/pak_manager.cpp \
    src/main/pak_save_file.cpp \
    src/main/rom_file.cpp \
    src/main/save_file_system.cpp \
    src/main/save_game_file.cpp \
    src/main/sfx_bank_list.cpp \
    src/main/sfx_player.cpp \
    src/main/sfx_registry.cpp \
    src/main/sfx_set_table.cpp \
    src/main/sfx_voice.cpp \
    src/main/sound_front_end.cpp \
    src/main/sound_source.cpp \
    src/main/sound_system_base.cpp \
    src/main/string_hash_table.cpp \
    src/main/tiled_surface.cpp \
    src/seg2/aiming_motion.cpp \
    src/seg2/anim_world_object.cpp \
    src/seg2/animation_motion.cpp \
    src/seg2/attached_motion.cpp \
    src/seg2/behavior_state.cpp \
    src/seg2/billboard_object.cpp \
    src/seg2/billboard_world_object.cpp \
    src/seg2/bsp_tree.cpp \
    src/seg2/bsp_world_object.cpp \
    src/seg2/byte_set.cpp \
    src/seg2/camera_driver.cpp \
    src/seg2/camera_input.cpp \
    src/seg2/camera_rig.cpp \
    src/seg2/chase_camera.cpp \
    src/seg2/chase_motion.cpp \
    src/seg2/cheat_codes.cpp \
    src/seg2/cinema_state.cpp \
    src/seg2/collectable.cpp \
    src/seg2/collide_object.cpp \
    src/seg2/collision_grid.cpp \
    src/seg2/collision_grid_link.cpp \
    src/seg2/collision_manager.cpp \
    src/seg2/collision_world_object.cpp \
    src/seg2/compiled_script.cpp \
    src/seg2/controller_pak_menu.cpp \
    src/seg2/debug_text.cpp \
    src/seg2/demo_recording.cpp \
    src/seg2/dispatch_entity.cpp \
    src/seg2/driving_motion.cpp \
    src/seg2/effect.cpp \
    src/seg2/effect_database.cpp \
    src/seg2/effect_master.cpp \
    src/seg2/effect_record.cpp \
    src/seg2/effect_resource_list.cpp \
    src/seg2/effect_resources.cpp \
    src/seg2/effect_type1.cpp \
    src/seg2/effect_type2.cpp \
    src/seg2/effect_type4.cpp \
    src/seg2/effect_type4_record.cpp \
    src/seg2/effect_type_records.cpp \
    src/seg2/empty_virtuals.cpp \
    src/seg2/falling_motion.cpp \
    src/seg2/flag_mask.cpp \
    src/seg2/flee_motion.cpp \
    src/seg2/flying_motion.cpp \
    src/seg2/forward_motion.cpp \
    src/seg2/free_camera.cpp \
    src/seg2/front_end_state.cpp \
    src/seg2/game_object.cpp \
    src/seg2/game_object_manager.cpp \
    src/seg2/game_session.cpp \
    src/seg2/game_session_frame.cpp \
    src/seg2/game_settings.cpp \
    src/seg2/game_state.cpp \
    src/seg2/gol_billboard.cpp \
    src/seg2/gol_bounded_entity.cpp \
    src/seg2/gol_bsp_model_entity.cpp \
    src/seg2/gol_entity_group.cpp \
    src/seg2/gol_img_file_writer.cpp \
    src/seg2/gol_material_database.cpp \
    src/seg2/gol_surface_device.cpp \
    src/seg2/gol_world_entity.cpp \
    src/seg2/goto_motion.cpp \
    src/seg2/ground_table.cpp \
    src/seg2/headline_db.cpp \
    src/seg2/headline_list.cpp \
    src/seg2/hidden_world_object.cpp \
    src/seg2/homing_motion.cpp \
    src/seg2/house.cpp \
    src/seg2/id_list.cpp \
    src/seg2/input_handler.cpp \
    src/seg2/input_router.cpp \
    src/seg2/ldb_reader.cpp \
    src/seg2/level_db.cpp \
    src/seg2/level_info.cpp \
    src/seg2/level_record.cpp \
    src/seg2/level_state.cpp \
    src/seg2/level_table.cpp \
    src/seg2/material_key.cpp \
    src/seg2/memcard_state.cpp \
    src/seg2/menu_input.cpp \
    src/seg2/message_dispatcher.cpp \
    src/seg2/message_entity.cpp \
    src/seg2/model_effect.cpp \
    src/seg2/model_effect_record.cpp \
    src/seg2/motion_state.cpp \
    src/seg2/motion_state_factory.cpp \
    src/seg2/newspaper.cpp \
    src/seg2/obb_loader.cpp \
    src/seg2/object_desc.cpp \
    src/seg2/object_desc_db.cpp \
    src/seg2/object_group.cpp \
    src/seg2/object_record.cpp \
    src/seg2/object_record_list.cpp \
    src/seg2/palette_cycle_effect.cpp \
    src/seg2/palette_cycle_record.cpp \
    src/seg2/paper_state.cpp \
    src/seg2/particle.cpp \
    src/seg2/particle_effect.cpp \
    src/seg2/particle_effect_record.cpp \
    src/seg2/particle_system.cpp \
    src/seg2/path.cpp \
    src/seg2/player.cpp \
    src/seg2/player_input.cpp \
    src/seg2/player_world_object.cpp \
    src/seg2/pregame_state.cpp \
    src/seg2/pulsing_object.cpp \
    src/seg2/region.cpp \
    src/seg2/return_home_motion.cpp \
    src/seg2/rising_motion.cpp \
    src/seg2/rotating_motion.cpp \
    src/seg2/round_clock.cpp \
    src/seg2/round_hud.cpp \
    src/seg2/route.cpp \
    src/seg2/route_map.cpp \
    src/seg2/screen_table.cpp \
    src/seg2/script_cache.cpp \
    src/seg2/scripted_object.cpp \
    src/seg2/session_runner.cpp \
    src/seg2/slide_motion.cpp \
    src/seg2/smashing_motion.cpp \
    src/seg2/static_world_object.cpp \
    src/seg2/stationary_motion.cpp \
    src/seg2/strict_path_motion.cpp \
    src/seg2/text_renderer.cpp \
    src/seg2/token_list.cpp \
    src/seg2/track_obj.cpp \
    src/seg2/track_obj_manager.cpp \
    src/seg2/trail.cpp \
    src/seg2/trail_effect.cpp \
    src/seg2/trail_effect_record.cpp \
    src/seg2/tu_C2E50.cpp \
    src/seg2/tu_CA5E0.cpp \
    src/seg2/tu_CA700.cpp \
    src/seg2/tu_CA7B0.cpp \
    src/seg2/tu_D01A0.cpp \
    src/seg2/tu_D03F0.cpp \
    src/seg2/tutorial.cpp \
    src/seg2/ui_background_item.cpp \
    src/seg2/ui_caption.cpp \
    src/seg2/ui_command_item.cpp \
    src/seg2/ui_commands.cpp \
    src/seg2/ui_element.cpp \
    src/seg2/ui_level_db.cpp \
    src/seg2/ui_manager.cpp \
    src/seg2/ui_model_item.cpp \
    src/seg2/ui_option_item.cpp \
    src/seg2/visual.cpp \
    src/seg2/wander_motion.cpp \
    src/seg2/world_collision.cpp \
    src/seg2/world_level_db.cpp \
    src/seg2/world_object.cpp \
    src/seg2/world_object_factory.cpp \
    src/seg3/cinema_color_ramp.cpp \
    src/seg3/cinema_element.cpp \
    src/seg3/cinema_fade.cpp \
    src/seg3/cinema_image.cpp \
    src/seg3/cinema_particles.cpp \
    src/seg3/cinema_screen_element.cpp \
    src/seg3/cinema_sound.cpp \
    src/seg3/cinema_text.cpp \
    src/seg3/directional_light.cpp \
    src/seg3/emitter_desc.cpp \
    src/seg3/level_sign.cpp \
    src/seg3/material_anim.cpp \
    src/seg3/material_anim_track.cpp \
    src/seg3/menu_name_entry.cpp \
    src/seg3/menu_slider.cpp \
    src/seg3/menu_text_scroller.cpp \
    src/seg3/movie.cpp \
    src/seg3/movie_ambient_event.cpp \
    src/seg3/movie_camera_event.cpp \
    src/seg3/movie_event.cpp \
    src/seg3/movie_light_event.cpp \
    src/seg3/movie_model_event.cpp \
    src/seg3/movie_placement_event.cpp \
    src/seg3/movie_set.cpp \
    src/seg3/particle_effect_set.cpp \
    src/seg3/particle_emitter.cpp \
    src/seg3/screen_fade.cpp \
    src/seg3/screen_fade_pool.cpp \
    src/seg3/sound_menu_slider.cpp \
    src/seg3/ui_level_intro.cpp \
    src/seg3/ui_scroll_list.cpp \
    src/seg3/ui_title_screen.cpp \
    src/seg3/ui_vertical_slider.cpp \
    src/seg3/world.cpp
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

# ---------------------------------------------------------------- sources
# Every object the splat-generated linker script links (asm, bins in any subdirectory).
O_FILES := $(sort $(shell grep -oE '$(BUILD_DIR)/[^ ()]+\.o' $(LD_SCRIPT) 2>/dev/null))

.PHONY: all assets assets-check split verify progress clean distclean all-versions atlas lint check-nm print-cpp print-cxxcpp print-cflags print-c-asflags
.DEFAULT_GOAL := all

all: verify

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

$(LD_SCRIPT):
	@echo "Missing $(LD_SCRIPT); run 'make split VERSION=$(VERSION)' first" && false

.SECONDEXPANSION:
# C/C++ file -> preprocessed -> cc1 asm -> object; also rebuilt when its INCLUDE_ASM'd asm changes.
# per-library flags (lib/<lib>/README.md)
# libmus 3.14 (three dated changes reverted), built for the n_audio synthesizer; <libaudio.h> from PR/
$(BUILD_DIR)/lib/libmus/src/%.o: C_CPPFLAGS += -Ilib/libmus/src -Iultralib/include/PR -DSUPPORT_NAUDIO
# n_audio: the n_gaudio_sc source (its makefile says -O3; -O2 is what matches)
$(BUILD_DIR)/lib/n_audio/src/%.o: C_CPPFLAGS += -Ilib/n_audio/src -Iultralib/include/PR \
                                               -Iultralib/include/compiler/gcc -DN_MICRO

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

# libultra (splat segment type `ultralib`): the members of ultralib's 2.0J libgultra_rom archive
ULTRALIB_A := ultralib/build/J/libgultra_rom/libgultra_rom.a
$(ULTRALIB_A):
	@echo "Missing $(ULTRALIB_A); run tools/setup/setup_ultralib.sh" && false
$(BUILD_DIR)/lib/libultra/src/%.o: $(ULTRALIB_A) tools/lib_member.py
	@mkdir -p $(dir $@)
	$(PYTHON) tools/lib_member.py $(ULTRALIB_A) $(notdir $*).o $@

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

$(ELF): $(O_FILES) $(LD_SCRIPT)
	$(LD) $(LDFLAGS) -o $@

$(ROM): $(ELF)
	$(OBJCOPY) -O binary $< $@

verify: $(ROM)
	@$(PYTHON) tools/verify_rom.py $(ROM) $(BASEROM)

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
	@set -e; l=$$(grep -rlE '^#if(def[[:space:]]+|[[:space:]]+defined[[:space:]]*\(?)NON_MATCHING' src lib --include='*.c' --include='*.cpp'); \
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
