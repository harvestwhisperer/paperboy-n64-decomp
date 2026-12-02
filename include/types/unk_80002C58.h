#ifndef UNK_80002C58_H
#define UNK_80002C58_H

#include "common.h"
#include "types/gol_model_base.h"

class GolFileParser;
class GolRenderDevice;

// What func_800300CC sizes display lists for: `count` entries of 0x20 bytes.
struct Unk_800300CC_Item {
    /* 0x00 */ u16 unk0;
    /* 0x02 */ u8 pad2[0x1E];
};
struct Unk_800300CC {
    /* 0x00 */ u32 count;
    /* 0x04 */ Unk_800300CC_Item* items;
};

// A GolModelBase drawn from one vertex array (`vertices`: Unk_80003460, Unk_80003840,
// Unk_800038F0 or Unk_80002B30, also kept in GolModelBase::unkC) and the base's command list
// (unk20: words whose bits 28-30 select draw triangles 0, 1; material 4; 5; end 6).
struct Unk_80002C58 : GolModelBase {
    /* 0x4C */ GdbVertexArray* vertices;
    /* 0x50 */ u32 dlSize;     // display-list commands the command list needs
    /* 0x54 */ u32 maxDlSize;

    Unk_80002C58() asm("func_80030788");
    void vfunc4(GolFileParser* file) asm("func_800303E8");  // reads an Unk_80003460
    void vfunc5(GolFileParser* file) asm("func_80030334");  // reads an Unk_80002B30
    void vfunc6(GolFileParser* file) asm("func_80030280");  // reads an Unk_80003840
    ~Unk_80002C58();
    void vfunc8(GolRenderDevice* ctx, const char* path, GolFileParser* file) asm("func_80030690");
    // Slot 9 takes arguments GolModelBase's declaration lacks: func_80030510 (tu_2F750.h).
    void vfunc9() asm("func_80030510");
    void vfunc10() asm("func_8003049C");                    // releases the vertex array

    void func_800300CC(Unk_800300CC* set) asm("func_800300CC");
    u32 func_800301C4(s32 unused, u32 count) asm("func_800301C4");
    GdbVertexArray* func_800307C8() asm("func_800307C8");
    u32 func_800307D4() asm("func_800307D4");
    u32 func_800307E0() asm("func_800307E0");
};
SIZE_ASSERT(Unk_80002C58, 0x58);

#endif
