#ifndef GOL_FONT_BASE_TU_H
#define GOL_FONT_BASE_TU_H

#include "common.h"
#include "types/gol_font_base.h"
#include "types/gol_img_file.h"
#include "types/gol_paletted_texture.h"

#ifdef __cplusplus
extern "C" {
#endif
extern s32 gFontHeap;
extern GolTexture* gFontTexturePtr;
extern u8* gDefaultCharSet;
void Font_ClipGlyph(void* arg0, GolRect* box, GolRect* src, GolRect* dst, f32 sx, f32 sy);
void Font_SetHeap(s32 heap);
int Font_CompareGlyphs(const void* a, const void* b);
#ifdef __cplusplus
}
#endif

#endif
