#ifndef TU_18120_H
#define TU_18120_H

#include "common.h"
#include "types/gol_font_base.h"
#include "types/gol_img_file.h"
#include "types/gol_paletted_texture.h"

#ifdef __cplusplus
extern "C" {
#endif
s32 func_800178D0(GolFontBase* self, u32* a1, u8* a2, s32 stride, s32 arg4);
void func_800179CC(GolFontBase* self, void* arg2, GolSurfaceFormat* fmt);
void func_80018F90(void* arg0, Rect16970* a1, Rect16970* a2, Rect16970* a3, f32 sx, f32 sy);
void func_80019080(s32 heap);
int func_8001908C(const void* a, const void* b);
s32 func_80019648(GolFontBase* self, s32* buf, u8* addr, s32 pitch, s32 x);
s32 func_80019724(GolFontBase* self, s32* buf, u8* addr, s32 pitch, s32 x);
extern const char D_80001530[];
extern s32 D_8006F620;
extern GolTexture* D_8006F624;
extern u8* D_8006F628;
extern GolImgFile D_8006F630;
extern GolImgFile D_80070508;
extern GolPalettedTexture D_8008CA40;
void func_800187B0(GolFontBase* self, void* a1, class GolRenderDevice* dev, UNK a3, UNK a4, f32 a5, f32 a6, UNK a7, UNK a8);
void func_800190B8(GolFontBase* self, void* a1, class GolRenderDevice* dev, UNK a3, UNK a4, f32 a5, f32 a6, UNK a7, UNK a8);
void func_80019250(GolFontBase* self, void* a1, class GolRenderDevice* dev, UNK a3, UNK a4, f32 a5, f32 a6, UNK a7, UNK a8);
#ifdef __cplusplus
}
#endif

#endif
