#ifndef UNK_8012C830_H
#define UNK_8012C830_H

// The vtable stays asm (D_8012C830) while the destructor keeps its placeholder.
#pragma interface

#include "common.h"
#include "types/vector.h"
#include "types/unk_8012C960.h"

class GolFileParser;
struct GolModelEntity;
class Unk_80142D84;
class Unk_8012D0D0;
class Unk_80148174;

// A material track a model event plays on its model: track `trackIndex` of `.maf` resource
// `mafIndex` of world `world`, onto material `material` of the model in slot `slot`.
struct Unk_8012C830_Track {
    /* 0x00 */ Unk_8012D0D0* maf;
    /* 0x04 */ Unk_80148174* track;
    /* 0x08 */ u32 world;
    /* 0x0C */ u32 mafIndex;
    /* 0x10 */ u32 trackIndex;
    /* 0x14 */ s32 material;
    /* 0x18 */ s32 slot;
};
SIZE_ASSERT(Unk_8012C830_Track, 0x1C);

// A movie's model event (tu_1077B0; `.cdb` token 0x2E): while it runs, a model of the set's
// worlds (found by name: a model, a jointed model or a bsp model; or a world's billboard by
// index) is placed, oriented, animated and drawn, with material tracks.
class Unk_8012C830 : public Unk_8012C960 {
  public:
    /* 0x20 */ s32 kind;                // 1 model, 2 jointed model, 3 bsp model, 4 billboard
    /* 0x24 */ GolModelEntity* model;
    /* 0x28 */ Unk_80142D84* set;
    union {
        /* 0x2C */ char modelName[8];
        /* 0x2C */ u32 billboard[2];    // kind 4: world, billboard
    };
    /* 0x34 */ Vec3f pos;
    /* 0x40 */ Vec3f vecA;              // the orientation (GolOrientedEntity::vfunc16)
    /* 0x4C */ Vec3f vecB;
    /* 0x58 */ s32 anim;                // jointed models: animation played, -1 none
    /* 0x5C */ u32 trackCount;
    /* 0x60 */ Unk_8012C830_Track* tracks;
    /* 0x64 */ s32 translucent;         // drawn in the second pass

    Unk_8012C830() asm("func_8013FE30");
    virtual ~Unk_8012C830();
    void vfunc2(s32 dt) asm("func_8013FC60");
    void vfunc3(GolRenderDevice* dev) asm("func_8013FC18");
    void vfunc4(GolRenderDevice* dev) asm("func_8013FBD0");
    void vfunc5(Unk_80142D84_Movie* movie, Unk_8013F998* listener) asm("func_8013F998");
    void vfunc6(Unk_80142D84_Movie* movie, Unk_8013F998* listener) asm("func_8013FB30");

    void func_8013F480(Unk_80142D84* set, GolFileParser* p) asm("func_8013F480");
    void func_8013F7AC() asm("func_8013F7AC");
    void func_8013FD00() asm("func_8013FD00");
    void func_8013FD8C() asm("func_8013FD8C");
    Unk_8012C830_Track* func_8013FE6C(s32 i) asm("func_8013FE6C");
    u32 func_8013FE84() asm("func_8013FE84");
    void func_8013FE90(GolModelEntity* m) asm("func_8013FE90");
    GolModelEntity* func_8013FE98() asm("func_8013FE98");
    GolModelEntity* func_8013FEA4() asm("func_8013FEA4");
    GolModelEntity* func_8013FEB0() asm("func_8013FEB0");
    s32 func_8013FEBC() asm("func_8013FEBC");
};
SIZE_ASSERT(Unk_8012C830, 0x68);

#endif
