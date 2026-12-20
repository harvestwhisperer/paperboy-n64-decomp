#ifndef SEGMENT_SYMBOLS_H
#define SEGMENT_SYMBOLS_H

/* Symbols the linker script defines (atlas kind `segsym`): ROM offsets first. */

#ifdef __cplusplus
extern "C" {
#endif

extern char seg2_ROM_START[];
extern char seg3_ROM_START[];
extern char jam_ROM_START[];
extern char romfill_ROM_START[];

/* The end of seg3 in RAM: the heap's start. */
extern char seg3_VRAM_END[];

/* The load addresses of seg2 (= the end of main's .bss) and seg3 (= the end of seg2's). */
extern char seg2_VRAM[];
extern char seg3_VRAM[];

/* seg2's static-constructor list (link/seg2_ctors), up to seg2_DTORS_START; the (empty)
 * static-destructor list ends at addr_800BD7E0 */
extern char D_800BD7D0[];
extern char seg2_DTORS_START[];
extern char addr_800BD7E0[];

#ifdef __cplusplus
}
#endif

#endif
