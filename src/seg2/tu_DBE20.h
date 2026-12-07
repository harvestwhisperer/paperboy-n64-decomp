#ifndef SRC_SEG2_TU_DBE20_H
#define SRC_SEG2_TU_DBE20_H

#include "common.h"
#include "types/unk_801158A8.h"

struct Unk_801158A8_Glyph;

extern "C" {
extern Unk_801158A8* D_80129060;            // the text drawer, while it lives
extern Unk_801158A8_Glyph D_80129080[124];  // font 0's glyphs, by character
extern Unk_801158A8_Glyph D_801291F4[124];  // font 1's
extern Unk_801158A8_Glyph D_80129368[124];  // font 2's
void func_80113A40(Unk_801158A8*, s32, s32);
void func_80113FE0(Unk_801158A8*);
void func_8011587C(Unk_801158A8*, s32);
extern Unk_801158A8* D_80129060;
}

#endif
