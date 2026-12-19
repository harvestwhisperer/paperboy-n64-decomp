#ifndef SEGMENT_SYMBOLS_H
#define SEGMENT_SYMBOLS_H

/* ROM offsets the linker script defines (atlas kind `segsym`). */

#ifdef __cplusplus
extern "C" {
#endif

extern char seg2_ROM_START[];
extern char seg3_ROM_START[];
extern char jam_ROM_START[];
extern char romfill_ROM_START[];

/* The end of seg3 in RAM: the heap's start. */
extern char seg3_VRAM_END[];

/* seg3's load address. */
extern char addr_80129690[];

/* seg2's static-constructor list (link/seg2_ctors), up to runFrame__11GameSession; the (empty)
 * static-destructor list ends at addr_800BD7E0 */
extern char D_800BD7D0[];
extern char addr_800BD7E0[];

#ifdef __cplusplus
}
#endif

#endif
