#ifndef TU_19B90_H
#define TU_19B90_H

#include "common.h"
#include "types/gol_font_base.h"

#ifdef __cplusplus
extern "C" {
#endif
void Font_ClipGlyph(void* arg0, GolRect* a1, GolRect* a2, GolRect* a3, f32 sx, f32 sy);
void Font_SetHeap(s32 heap);
int Font_CompareGlyphs(const void* a, const void* b);
#ifdef __cplusplus
}
#endif

#endif
