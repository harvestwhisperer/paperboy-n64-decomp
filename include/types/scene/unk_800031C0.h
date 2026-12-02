#ifndef SCENE_UNK_800031C0_H
#define SCENE_UNK_800031C0_H
// The vtable (_vt.12Unk_800031C0) is in tu_39890's .rodata: this keeps the compiler from emitting it.
#pragma interface

#include "common.h"
#include <PR/mbi.h>
#include <PR/gbi.h>
#include "types/scene/gol_billboard.h"

class N64RenderContext;
struct Unk_8002BD80;

// A billboard whose texture is a strip of frames, each `frameSize` texels wide and 32 high, laid
// out left to right and bottom to top; it draws them as `frames` textured quads from a static
// vertex table (one of D_80072C80..D_80073880, by texture width).
struct Unk_800031C0 : GolBillboard {
    /* 0x58 */ f32 frameHeight;
    /* 0x5C */ f32 frameWidth;
    /* 0x60 */ Vtx* verts;
    /* 0x64 */ u16 frameSize;
    /* 0x66 */ u16 frames;

    void vfunc20(GolMaterial* material, f32 width, f32 height, f32 radius) asm("func_80037FD0");

    s32 func_8003816C(Vec3f* look, Vec3f* up, Mat4f* out) asm("func_8003816C");
    void func_800383C0(N64RenderContext* ctx, Unk_8002BD80* dl, Vec3f* look, Vec3f* up, Mtx* m) asm("func_800383C0");
    void func_80038C5C(GolModelMaterialTable* data, s32 index, f32 width, f32 height, f32 radius) asm("func_80038C5C");
};
OFFSET_ASSERT(Unk_800031C0, frameHeight, 0x58);

#endif
