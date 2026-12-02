#ifndef UNK_800B8BC8_H
#define UNK_800B8BC8_H

// Owned by tu_BFF50 (R1, phase 7 pass 4). R2 defines what tu_C2F00 and the classes built on it
// need, so the merge shows both definitions.
#pragma interface

#include "common.h"
#include "types/vector.h"
#include "types/unk_800B4700.h"
#include "types/sfx.h"
#include "types/unk_800C87D8.h"

class Unk_800BC580;
class Unk_800BBAA0;
class Unk_80113994;

// A group of object descriptions (their indices in the database D_80128710), whose objects
// the iterator Unk_800F0B74 walks (tu_B8300).
struct Unk_800B8BC8_Group {
    /* 0x00 */ s32* descs;
    /* 0x04 */ void* unk4;
    /* 0x08 */ u32 count;
    /* 0x0C */ s32 unkC;
};
SIZE_ASSERT(Unk_800B8BC8_Group, 0x10);

// The round's world object (tu_BFF50): a GolWorldEntity with a message slot (Unk_800B4700),
// the world object it drives (`obj`), spheres, children and a sound handle. Most of seg2's
// game objects derive from it.
class Unk_800B8BC8 : public Unk_800B4700 {
  public:
    /* 0x38 */ u8 unk38[0x24];
    /* 0x5C */ Unk_800BC580* obj;
    /* 0x60 */ Unk_800BBAA0* unk60; // a list linked through 0x8
    /* 0x64 */ u8 unk64;
    /* 0x65 */ u8 pad65;
    /* 0x66 */ u8 unk66;            // count of unk74
    /* 0x67 */ u8 sphereCount;      // count of spheres
    /* 0x68 */ u8 unk68;            // count of unk7C
    /* 0x69 */ u8 pad69[3];
    /* 0x6C */ void* unk6C;
    /* 0x70 */ Unk_800C79C0* desc;
    /* 0x74 */ void* unk74;         // 0x30 each, func_80112BE0 (tu_D9920)
    /* 0x78 */ Unk_80113994* spheres;
    /* 0x7C */ void* unk7C;         // 0x14 each
    /* 0x80 */ s32* unk80;
    /* 0x84 */ Unk_800B8BC8** children;
    /* 0x88 */ Unk_800B8BC8* next; // in desc's list
    /* 0x8C */ s32 unk8C;
    /* 0x90 */ u32 childCount;
    /* 0x94 */ u32 flags;
    /* 0x98 */ Unk_8004D5DC sound;
    /* 0xA4 */ u8 padA4[0x24];
    /* 0xC8 */ s32 unkC8;
    /* 0xCC */ s32 unkCC;
    /* 0xD0 */ s32 unkD0;

    Unk_800B8BC8() asm("func_800FA6E0");
    virtual void vfunc20(Unk_800CB950 msg) asm("func_800D00C4");
    virtual ~Unk_800B8BC8();
    virtual void vfunc22() asm("func_800F9BF8");
    virtual void vfunc23(Unk_800BC580* obj) asm("func_800FA644");
    virtual void vfunc24() asm("func_800F7B70"); // releases what the object loaded
    virtual void vfunc25() asm("func_800FAA60");
    virtual void vfunc26(u32 steps) asm("func_800FA5C0"); // advances by `steps` frames
    virtual s32 vfunc27() asm("func_800FA554");           // draws
    virtual void vfunc28() asm("func_800F9F94");
    virtual s32 vfunc29() asm("func_800FA014");
    virtual void vfunc30(Vec3f* dir, Vec3f* up) asm("func_800FA188");
    virtual void vfunc31(Vec3f* dir, Vec3f* up) asm("func_800FA104");
    virtual void vfunc32(Vec3f* pos, s32 arg) asm("func_800FA040");
    virtual void vfunc33(Vec3f* out, f32* speed) asm("func_800FA02C");
    virtual void vfunc34(Vec3f* dir, f32 speed) asm("func_800FA024");
    virtual void vfunc35(Vec3f* offset, s32 part, const char* name) asm("func_800F8064");
    virtual void vfunc36() asm("func_800FA880");
    virtual void vfunc37() asm("func_800FA878");
    virtual void vfunc38() asm("func_800FA504");
    virtual void vfunc39() asm("func_800FA484");
    virtual void vfunc40() asm("func_800F9580");
    virtual void vfunc41(s32 frames, f32 rate) asm("func_800FA7BC");
    virtual void vfunc42() asm("func_800FA7A8");
    virtual void vfunc43(s32 id) asm("func_800F9B7C");
    virtual void vfunc44(s32 id) asm("func_800F9B50");
    virtual void vfunc45() asm("func_800F9A10");
    virtual void vfunc46() asm("func_800F99E4");
    virtual s32 vfunc47(s32 id) asm("func_800F9AF0");
    virtual s32 vfunc48(s32 id) asm("func_800F9AC4");
    virtual s32 vfunc49(s32 id) asm("func_800F94E0");
    virtual s32 vfunc50(s32 id) asm("func_800F94B4");
    virtual void vfunc51(s32 id, f32 volume) asm("func_800F9A68");
    virtual void vfunc52(s32 id, f32 volume) asm("func_800F9A3C");
    virtual void vfunc53() asm("func_800F9860");
    virtual void vfunc54(Unk_800B8BC8* other) asm("func_800F88F8");
    virtual void vfunc55(s32 kind) asm("func_800F9594");
    virtual void vfunc56(f32 scale) asm("func_800F958C");

    s32 func_800F7DC0(Unk_800B8BC8* other, void* a, void* b, void* c) asm("func_800F7DC0");
    void func_800F7F70(Unk_800B8BC8* parent) asm("func_800F7F70");
    void func_800F97B8() asm("func_800F97B8");
    void func_800F9810(Unk_800BBAA0* o) asm("func_800F9810");
    u8 func_800F9EC0() asm("func_800F9EC0");
    u8 func_800F9ECC() asm("func_800F9ECC");
    u8 func_800F9ED8() asm("func_800F9ED8");
    void func_800FA2E8() asm("func_800FA2E8");
    void func_800FA30C(Vec3f* out) asm("func_800FA30C");
    void func_800FA37C() asm("func_800FA37C");
    void func_800FA3DC() asm("func_800FA3DC");
    void func_800FA4B8() asm("func_800FA4B8");
    void func_800FA530() asm("func_800FA530");
    void func_800FA544() asm("func_800FA544");
};
SIZE_ASSERT(Unk_800B8BC8, 0xD4);

#endif
