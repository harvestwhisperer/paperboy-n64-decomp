#ifndef UNK_80119048_H
#define UNK_80119048_H

#include "common.h"
#include "types/gol_model_entity.h"
#include "types/gdb_vertex_array.h"
#include "types/gdb_model_index_array.h"
#include "types/surface/color.h"

class Unk_80003278;
struct Unk_80002C58;
class GolRenderDevice;
class GolMaterial;

// What Unk_80119048::func_80117E60 builds a trail from.
struct Unk_80119048_Params {
    /* 0x00 */ Unk_80003278* platform;
    /* 0x04 */ GolRenderDevice* device;
    /* 0x08 */ GolMaterial* material;
    /* 0x0C */ s32 sections;
    /* 0x10 */ u32 width;         // points across the trail
    /* 0x14 */ u32 steps;         // points along a curved segment (0: 1)
    /* 0x18 */ f32 scale;
    /* 0x1C */ f32 offsets[6][2]; // y/z offsets of the points across
    /* 0x4C */ f32 unk4C;
    /* 0x50 */ f32 unk50;
};

// tu_E0240: a trail (a ribbon of strips) drawn with a model built at run time: its points are
// written into the model's vertex array and its strips into the command list as the owner
// moves (Unk_800CAA20::unk3C of the type-0x70000 effects; built by tu_90C10).
struct Unk_80119048 {
    /* 0x000 */ Unk_80003278* platform;
    /* 0x004 */ Unk_80002C58* model;
    /* 0x008 */ GdbVertexArray* vertices;
    /* 0x00C */ GdbModelIndexArray::Indices* indices;
    /* 0x010 */ GolModelEntity entity;
    /* 0x094 */ u32 indexCount;
    /* 0x098 */ u32 vertexCount;
    /* 0x09C */ u32 unk9C;         // first vertex of the current section
    /* 0x0A0 */ u32 unkA0;         // first vertex of the previous section
    /* 0x0A4 */ u32 written;       // vertices written
    /* 0x0A8 */ u32 unkA8;         // vertices left in the batch
    /* 0x0AC */ u32 unkAC;
    /* 0x0B0 */ s32 unkB0;
    /* 0x0B4 */ s32 unkB4;         // indices written
    /* 0x0B8 */ s32 command;       // next command-list word
    /* 0x0BC */ s32 sections;
    /* 0x0C0 */ u32 width;
    /* 0x0C4 */ u32 steps;
    /* 0x0C8 */ f32 stepSize;      // 1 / steps
    /* 0x0CC */ f32 scale;
    /* 0x0D0 */ f32 offsets[6][2];
    /* 0x100 */ Vec3f origin;
    /* 0x10C */ Vec3f last;        // the last point, in the entity's space
    /* 0x118 */ ColorRGBA colors[3];
    /* 0x124 */ s32 flags;         // 1: started; 2: `jitter` applies
    /* 0x128 */ Vec3f* jitter;
    /* 0x12C */ f32 unk12C;
    /* 0x130 */ f32 unk130;
    /* 0x134 */ s32 unk134;

    void func_80117E60(Unk_80119048_Params* params) asm("func_80117E60");
    void func_80118058(Vec3f* pos, Vec3f* dir) asm("func_80118058");
    void func_801181C4(Vec3f* p, ColorRGBA* color, u32 row) asm("func_801181C4");
    void func_80118458() asm("func_80118458");
    void func_801185F4(Vec3f* p, s32 side) asm("func_801185F4");
    void func_80118A94() asm("func_80118A94");
    void func_80118AAC(Vec3f* jitter) asm("func_80118AAC");
    void func_80118AC0(Vec3f* a, Vec3f* b, ColorRGBA* ca, ColorRGBA* cb, f32 t, Vec3f* out, ColorRGBA* cout) asm("func_80118AC0");
    void func_80118BFC(GolRenderDevice* dev) asm("func_80118BFC");
    void func_80118C3C(const ColorRGBA* a, const ColorRGBA* b, const ColorRGBA* c) asm("func_80118C3C");
    void func_80118C74() asm("func_80118C74");
    void func_80118D38() asm("func_80118D38");
    void func_80118DD8(Vec3f* p) asm("func_80118DD8");
    void func_80118E6C() asm("func_80118E6C");
    void func_80118F60() asm("func_80118F60");
    ~Unk_80119048();
    Unk_80119048() asm("__12Unk_80119048");
};
SIZE_ASSERT(Unk_80119048, 0x138);

#endif
