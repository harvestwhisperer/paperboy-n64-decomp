#ifndef TU_18120_H
#define TU_18120_H

#include "common.h"
#include "types/gol_font_base.h"
#include "types/gol_img_file.h"
#include "types/gol_paletted_texture.h"
// Until their users include it directly: the TU cut from this one.
#include "src/main/gol_font_base_inline.h"

#ifdef __cplusplus
extern "C" {
#endif
extern const char D_80001530[];
extern s32 gFontHeap;
extern GolTexture* gFontTexturePtr;
extern u8* gDefaultCharSet;
extern GolImgFile gBmpReader;
extern GolImgFile gTgaReader;
extern GolPalettedTexture gFontTexture;
extern u8 gGlyphIndexBuf[];
#ifdef __cplusplus
}
#endif

#endif
