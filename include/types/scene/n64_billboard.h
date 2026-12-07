#ifndef SCENE_UNK_800031C0_H
#define SCENE_UNK_800031C0_H
// The vtable (_vt.12N64Billboard) is in n64_platform's .rodata: this keeps the compiler from emitting it.
#pragma interface

#include "common.h"
#include <PR/mbi.h>
#include <PR/gbi.h>
#include "types/scene/gol_billboard.h"

class N64RenderContext;
struct N64DisplayList;

// A billboard whose texture is a strip of frames, each `frameSize` texels wide and 32 high, laid
// out left to right and bottom to top; it draws them as `frames` textured quads from a static
// vertex table (one of D_80072C80..D_80073880, by texture width).
struct N64Billboard : GolBillboard {
    /* 0x58 */ f32 frameHeight;
    /* 0x5C */ f32 frameWidth;
    /* 0x60 */ Vtx* verts;
    /* 0x64 */ u16 frameSize;
    /* 0x66 */ u16 frames;

    void setImage(GolMaterial* material, f32 width, f32 height, f32 radius);

    s32 buildMatrix(Vec3f* look, Vec3f* up, Mat4f* out);
    void drawQuad(N64RenderContext* ctx, N64DisplayList* dl, Vec3f* look, Vec3f* up, Mtx* m);
    void setAnimEntry(GolModelMaterialTable* data, s32 index, f32 width, f32 height, f32 radius);
};
OFFSET_ASSERT(N64Billboard, frameHeight, 0x58);

#endif
