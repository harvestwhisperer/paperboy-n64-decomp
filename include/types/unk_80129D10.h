#ifndef UNK_80129D10_H
#define UNK_80129D10_H

// The vtable stays asm (INCLUDE_RODATA in tu_FB4B0) while the constructor and destructor wait
// for their names: this keeps the compiler from emitting it.
#pragma interface

#include "common.h"
#include "types/unk_80129AF0.h"
#include "types/gol_string.h"

struct GolFontBase;

// The text scene element (tu_FB4B0, vtable D_80129D10, ": Unable to find font"): draws a text
// with the device's font `name`, either its own (token 0x41) or entry `unk6C` of the cinema
// player's string table `unk50` (token 0x40).
class Unk_80129D10 : public Unk_80129AF0 {
  public:
    /* 0x58 */ GolString string;  // the string-table entry
    /* 0x64 */ char* text;        // token 0x41
    /* 0x68 */ GolFontBase* font;
    /* 0x6C */ s32 unk6C;         // the entry in string table unk50

    Unk_80129D10() asm("func_80133628");
    ~Unk_80129D10();  // func_801335D4
    virtual void vfunc8(s32* width, s32* height) asm("func_80133418");
    virtual void vfunc9(GolRenderDevice* dev, s32 x, s32 y, s32 w, s32 h, f32 scaleX, f32 scaleY)
        asm("func_80133328");

    void func_80133180(GolFileParser* parser, Unk_801299F0* player, GolRenderDevice* dev)
        asm("func_80133180");
    void func_80133464() asm("func_80133464");
    void func_801334D0(Unk_801299F0* player, GolRenderDevice* dev) asm("func_801334D0");
    void func_801335A8() asm("func_801335A8");
};
SIZE_ASSERT(Unk_80129D10, 0x70);

#endif
