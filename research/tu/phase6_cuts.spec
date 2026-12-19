# cuts found in phase 6, one block per TU cut
# tu_D260: the 12 stub methods func_8000C660…C6B8 have their vtable (0x800009F0, after
# n_synthesizer's .rodata) and linker junk ("\n#endif\r" us, "6;\r\n\r\nty" pal) before 0x80000A60,
# the .rodata of the code from func_8000C6C0 on
src/main/game_component func_8000C660 split junk
src/main/gol_app func_8000C6C0 split junk
# the HUD class and the screen manager: "NULL", "DUMY", "SCOR" and "TIME" are in .rodata twice, the
# second set from 0x800B6530 on (one object has each string once); draw__9UiManager (0x800DC5C0),
# 0x800B6530 and the .data at 0x80127B30 are all 16-aligned, in pal too
src/seg2/round_hud draw__8RoundHud split strings
src/seg2/ui_manager draw__9UiManager split strings
