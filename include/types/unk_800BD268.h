#ifndef TYPES_UNK_800BD268_H
#define TYPES_UNK_800BD268_H

#include "common.h"
#include "types/gol_world_entity.h"

// A group of world entities that moves as one: its position is the children's centre and its
// radius encloses theirs (vfunc1); moves, draws and per-frame updates go to every child, queries
// to the first. The child array (capacity unk34) comes from the heap D_801295C0 selects.
class Unk_800BD268 : public GolWorldEntity {
  public:
    /* 0x34 */ u32 capacity;
    /* 0x38 */ f32 invCount; // 1 / count
    /* 0x3C */ s32 count;
    /* 0x40 */ GolWorldEntity** children;

    void vfunc1() asm("func_80122970");
    void vfunc4(s32 steps) asm("func_80122BAC");
    void vfunc11() asm("func_80122CF4");
    void vfunc10(void* arg) asm("func_80122D60");
    void vfunc18(Mat3f* out) asm("func_80122DDC");
    void vfunc19(Mat3f* mat) asm("func_80122E10");
    void vfunc17(Vec3f* scale, Vec3f* translation) asm("func_80122E8C");
    void vfunc16(Vec3f* dir, Vec3f* up) asm("func_80122EC0");
    void vfunc2(Vec3f* out) asm("func_80122F4C");
    void vfunc3(Vec3f* v) asm("func_80122F80");
    void vfunc15(Vec3f* src, Vec3f* dst) asm("func_80123008");
    void vfunc14(Vec3f* src, Vec3f* dst) asm("func_8012303C");
    void vfunc13(Vec3f* a, Vec3f* out) asm("func_80123070");
    void vfunc12(Vec3f* a, Vec3f* out) asm("func_801230A4");
    void vfunc8(GolRenderDevice* dev) asm("func_801230D8");
    virtual ~Unk_800BD268();
    Unk_800BD268();

    void func_80123154(GolWorldEntity* child) asm("func_80123154");   // adds a child
    void func_8012318C() asm("func_8012318C");                        // frees the array
    void func_801231D0(u32 capacity) asm("func_801231D0");            // allocates it
    GolWorldEntity* func_80123304(u32 index) asm("func_80123304");
    s32 func_8012331C() asm("func_8012331C");
    u32 func_80123328() asm("func_80123328");
    s32 func_80123334() asm("func_80123334");
};
SIZE_ASSERT(Unk_800BD268, 0x44);

#endif
