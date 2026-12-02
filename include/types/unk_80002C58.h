#ifndef UNK_80002C58_H
#define UNK_80002C58_H

#include "common.h"
#include <PR/mbi.h>
#include <PR/gbi.h>
#include "types/gol_model_base.h"
#include "types/gdb_vertex_array.h"

class N64RenderContext;
struct Unk_8002BD80;

// The N64 model (vtable D_80002C58 in tu_2F750): the fields and draw calls N64RenderContext
// uses. `override` is the entity's override model for the same slot.
struct Unk_80002C58 : GolModelBase {
    /* 0x4C */ GdbVertexArray* unk4C;
    /* 0x50 */ s32 unk50;
    /* 0x54 */ s32 unk54;

    void func_8002EB50(N64RenderContext* ctx, Unk_8002BD80* dl, Mtx* m, GolModelBase* override) asm("func_8002EB50");
    void func_8002EE10(N64RenderContext* ctx, Unk_8002BD80* dl, Mtx* m, GolModelBase* override, f32 f1, f32 f2) asm("func_8002EE10");
    void func_8002F21C(N64RenderContext* ctx, Unk_8002BD80* dl, Mtx* m, Mtx* bones, u32 count, GolModelBase* override) asm("func_8002F21C");
    void func_8002F530(N64RenderContext* ctx, Unk_8002BD80* dl, Mtx* m, Mtx* bones, Mtx* bones2, u32 count, GolModelBase* override) asm("func_8002F530");
    void func_8002F868(N64RenderContext* ctx, Unk_8002BD80* dl, Mtx* m, Mtx* bones, u32 count, GolModelBase* override, f32 f1, f32 f2) asm("func_8002F868");
    void func_8002FCB4(N64RenderContext* ctx, Unk_8002BD80* dl, Mtx* m, GolModelBase* override, void* node) asm("func_8002FCB4");
    void func_8002FF7C(N64RenderContext* ctx, GolModelBase* override) asm("func_8002FF7C");
    void func_800300CC(void* node) asm("func_800300CC");
};

#endif
