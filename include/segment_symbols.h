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

#ifdef __cplusplus
}
#endif

#endif
