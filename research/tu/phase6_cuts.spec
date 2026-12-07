# cuts found in phase 6, one block per TU cut
# tu_D260: the 12 stub methods func_8000C660…C6B8 have their vtable (0x800009F0, after
# n_synthesizer's .rodata) and linker junk ("\n#endif\r" us, "6;\r\n\r\nty" pal) before 0x80000A60,
# the .rodata of the code from func_8000C6C0 on
src/main/game_component func_8000C660 split junk
src/main/gol_app func_8000C6C0 split junk
