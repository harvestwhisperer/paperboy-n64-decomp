#ifndef UNK_800BFDA4_H
#define UNK_800BFDA4_H

#include "common.h"

class Unk_80003278;
class Unk_800029A8;
class GolRenderDevice;
struct GolFontBase;

// The game session's debug text (tu_87F60): lines drawn with the first font of "game.fdb", one
// below the other. Its one instance is D_801258B0.
class Unk_800BFDA4 {
  public:
    /* 0x00 */ Unk_80003278* platform;
    /* 0x04 */ GolRenderDevice* device;
    /* 0x08 */ Unk_800029A8* fonts;
    /* 0x0C */ GolFontBase* font;
    /* 0x10 */ s32 y;  // the next line's

    Unk_800BFDA4() asm("__12Unk_800BFDA4");
    ~Unk_800BFDA4();

    void func_800BFB80() asm("func_800BFB80");
    void func_800BFB8C(const char* text) asm("func_800BFB8C");
    void func_800BFC0C(const char* text, s32 x, s32 y) asm("func_800BFC0C");
    void func_800BFC8C() asm("func_800BFC8C");
    void func_800BFCCC() asm("func_800BFCCC");
};
SIZE_ASSERT(Unk_800BFDA4, 0x14);

#endif
