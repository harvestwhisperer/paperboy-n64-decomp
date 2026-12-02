#ifndef UNK_80002C58_H
#define UNK_80002C58_H

#include "common.h"
#include <PR/mbi.h>
#include <PR/gbi.h>
#include "types/gol_model_base.h"
#include "types/unk_80003978.h"

class GolFileParser;
class GolRenderDevice;
class N64RenderContext;
struct Unk_8002BD80;
struct Unk_8011DC28_Node;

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
    /* 0x4C */ Unk_80003978* vertices;
    /* 0x50 */ u32 dlSize;     // display-list commands the command list needs
    /* 0x54 */ u32 maxDlSize;

    Unk_80002C58() asm("__12Unk_80002C58");
    void vfunc4(GolFileParser* file) asm("func_800303E8");  // reads an Unk_80003460
    void vfunc5(GolFileParser* file) asm("func_80030334");  // reads an Unk_80002B30
    void vfunc6(GolFileParser* file) asm("func_80030280");  // reads an Unk_80003840
    ~Unk_80002C58();
    void vfunc8(GolRenderDevice* ctx, const char* path, s32 useBinaryParser) asm("func_80030690");
    // type 1 Unk_80003460, 2 Unk_80003840, 3 Unk_800038F0
    void vfunc9(GolRenderDevice* ctx, u16 type, s32 vertexCount, s32 faceCount, u32 commandCount, u32 materialCount) asm("func_80030510");
    void vfunc10() asm("func_8003049C");                    // releases the vertex array

    void func_800300CC(Unk_800300CC* set) asm("func_800300CC");
    u32 func_800301C4(s32 unused, u32 count) asm("func_800301C4");
    Unk_80003978* func_800307C8() asm("func_800307C8");
    u32 func_800307D4() asm("func_800307D4");
    u32 func_800307E0() asm("func_800307E0");

    // Draw calls N64RenderContext makes (`override` is the entity's override model for the slot).
    void func_8002EB50(N64RenderContext* ctx, Unk_8002BD80* dl, Mtx* m, GolModelBase* override) asm("func_8002EB50");
    void func_8002EE10(N64RenderContext* ctx, Unk_8002BD80* dl, Mtx* m, GolModelBase* override, f32 s, f32 t) asm("func_8002EE10");
    void func_8002F21C(N64RenderContext* ctx, Unk_8002BD80* dl, Mtx* m, Mtx* bones, u32 count, GolModelBase* override) asm("func_8002F21C");
    void func_8002F530(N64RenderContext* ctx, Unk_8002BD80* dl, Mtx* m, Mtx* bones, Mtx* bones2, u32 count, GolModelBase* override) asm("func_8002F530");
    void func_8002F868(N64RenderContext* ctx, Unk_8002BD80* dl, Mtx* m, Mtx* bones, u32 count, GolModelBase* override, f32 s, f32 t) asm("func_8002F868");
    void func_8002FCB4(N64RenderContext* ctx, Unk_8002BD80* dl, Mtx* m, GolModelBase* override, Unk_8011DC28_Node* node) asm("func_8002FCB4");
    void func_8002FF7C(N64RenderContext* ctx, GolModelBase* override) asm("func_8002FF7C");
};
SIZE_ASSERT(Unk_80002C58, 0x58);

#endif
