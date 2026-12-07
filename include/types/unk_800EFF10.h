#ifndef UNK_800EFF10_H
#define UNK_800EFF10_H

#include "common.h"
#include "types/vector.h"
#include "types/gol_bounding_volume.h"

class Unk_800BB018;
class Unk_800B8BC8;

// A vector built zeroed and then filled (tu_B78F0 and tu_B4920 build their ray ends with it;
// tu_A80B0, tu_B1680, tu_CA860, tu_D6FC0 and seg3 call memset the same way).
struct Unk_800EFF10_Vec3 : public Vec3f {
    Unk_800EFF10_Vec3(const f32& ax, const f32& ay, const f32& az) {
        memset(this, 0, sizeof(Unk_800EFF10_Vec3));
        x = ax;
        y = ay;
        z = az;
    }
    Unk_800EFF10_Vec3() {
        memset(this, 0, sizeof(Unk_800EFF10_Vec3));
    }
};

// A point that follows the ground of the world's collision geometry (made by the player and
// the effect objects): where it is and was, the ground point and the triangle under it, the
// ground's normal, whether it stands on that triangle and the triangle's index.
// What a ground query found (Unk_800EFEBC::surface, the material's unk10): a kind word, and a
// word at 0x20 (the player tests both).
struct Unk_800EFEBC_Surface {
    /* 0x00 */ s32 kind;
    /* 0x04 */ u8 pad4[0x20 - 0x4];
    /* 0x20 */ s32 unk20;
};

class Unk_800EFEBC {
  public:
    /* 0x00 */ Vec3f pos;
    /* 0x0C */ Vec3f prev;
    /* 0x18 */ Vec3f ground;
    /* 0x24 */ TriData tri;
    /* 0x58 */ Vec3f normal;
    /* 0x64 */ s32 onGround;
    /* 0x68 */ Unk_800EFEBC_Surface* surface;

    Unk_800EFEBC() asm("func_800EFEBC");
    void func_800EFE30() asm("func_800EFE30");
};
SIZE_ASSERT(Unk_800EFEBC, 0x6C);

// tu_B78F0: ground and ray queries against the collision geometry of the world object set by
// func_800EFCCC (an Unk_800BB018 whose carried object's track object is the geometry); the base of Unk_80111504 (tu_D9810), whose one
// instance is also D_801286B0.
class Unk_800EFF10 {
  public:
    /* 0x0 */ Unk_800BB018* world;

    Unk_800EFF10() asm("func_800EFF10");
    ~Unk_800EFF10();

    s32 func_800EF3F4(Unk_800B8BC8* a, Unk_800B8BC8* b) asm("func_800EF3F4");
    s32 func_800EF510(Unk_800EFEBC* p) asm("func_800EF510");
    void func_800EF828(Vec3f* pos, TriData* tri, Vec3f* out, s32 useTri, s32 far) asm("func_800EF828");
    s32 func_800EFAE0(Vec3f* a, Vec3f* b, TriData* tri, Vec3f* hit, Vec3f* normal, s32* index) asm("func_800EFAE0");
    s32 func_800EFC40(Vec3f* a, Vec3f* b, TriData* tri, Vec3f* hit) asm("func_800EFC40");
    void func_800EFCCC(Unk_800BB018* world) asm("func_800EFCCC");
    void func_800EFCD4() asm("func_800EFCD4");
    void func_800EFCDC() asm("func_800EFCDC");
    s32 func_800EFCE4(Vec3f* pos) asm("func_800EFCE4");
};
SIZE_ASSERT(Unk_800EFF10, 0x4);

#endif
