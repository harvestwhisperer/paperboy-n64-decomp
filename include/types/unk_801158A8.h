#ifndef UNK_801158A8_H
#define UNK_801158A8_H

#include "common.h"

// One glyph entry of a font table (D_80129080, D_801291F4, D_80129368): the glyph's index in
// the font's images (-1: none), its width in tenths of the scale, and a third byte.
struct Unk_801158A8_Glyph {
    /* 0x0 */ s8 index;
    /* 0x1 */ u8 width;
    /* 0x2 */ u8 unk2;
};

// tu_DBE20's text drawer (every game state makes one; D_80129060 while it lives): three fonts
// (`font` 0..2, each with a glyph table and 64 images), a scale (`scale`, the width of 10
// units of a glyph's width) and the "FU*" colour tags its text may carry ("%C" starts a line).
class Unk_801158A8 {
  public:
    /* 0x000 */ void** unk0;
    /* 0x004 */ u8 pad4[0x8 - 0x4];
    /* 0x008 */ f32 scale;
    /* 0x00C */ s32 unkC;
    /* 0x010 */ s32 font;
    /* 0x014 */ s32 unk14; // colour of the next text
    /* 0x018 */ s32 unk18;
    /* 0x01C */ s32 unk1C;
    /* 0x020 */ s32 unk20;
    /* 0x024 */ s32 unk24;
    /* 0x028 */ s32 unk28;
    /* 0x02C */ s32 unk2C;
    /* 0x030 */ s32 unk30;
    /* 0x034 */ void* images0[64];
    /* 0x134 */ void* images2[64];
    /* 0x234 */ void* images1[64];

    s8 func_801141E8(s8 ch) asm("func_801141E8");                     // the glyph's index
    void func_801142A0(const char* str, void* dev, f32 x, f32 y, f32 size) asm("func_801142A0");
    void func_8011450C(u8 ch, void* dev, s16 i, f32 width, f32 x, f32 y, f32 offset, f32 extra)
        asm("func_8011450C");
    void func_801148F4(u8 ch, void* dev, s16 i, f32 len, s32 arg) asm("func_801148F4");
    void func_80114BB0(const char* str, void* dev, f32 x, f32 y, f32 size, s32 a6) asm("func_80114BB0");
    s32 func_80115248(const char* str) asm("func_80115248");          // number of lines
    s32 func_801152B8() asm("func_801152B8");
    f32 func_801152C4(const char* str) asm("func_801152C4");          // the width of a string
    void* func_801153F4(s8 ch) asm("func_801153F4");                  // the glyph's image
    void func_8011549C(const char* str, void* dev, f32 x, f32 y, f32 lo, f32 hi) asm("func_8011549C");
    f32 func_801155A8(s8 ch) asm("func_801155A8");
    f32 func_8011562C(s8 ch) asm("func_8011562C");                    // the advance of a glyph
    void func_801156B4(const char* str, void* dev, f32 x, f32 y, f32 extra) asm("func_801156B4");
    void func_801157BC(const char* str, void* dev, s32 arg) asm("func_801157BC");
    ~Unk_801158A8();
    Unk_801158A8() asm("__12Unk_801158A8");
};
SIZE_ASSERT(Unk_801158A8, 0x334);

#endif
