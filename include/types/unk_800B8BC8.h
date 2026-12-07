#ifndef UNK_800B8BC8_H
#define UNK_800B8BC8_H

#include "common.h"
#include "types/vector.h"
#include "types/unk_800B4700.h"
#include "types/unk_801113AC.h"
#include "types/sfx.h"
#include "types/unk_800BC580.h"

class Unk_800B9300;
class Unk_80113180;
class Unk_80113994;

// What 0x70 of Unk_800B8BC8 points to: a name at 0x2C, a count at 0x90 (tu_D04A0), flags at 0x98.
struct Unk_800B8BC8_Sub {
    /* 0x00 */ u8 pad0[0x2C];
    /* 0x2C */ char name[8];
    /* 0x34 */ u8 pad34[0x8C - 0x34];
    /* 0x8C */ s32 unk8C; // tu_D71A0's default for its 0x1C
    /* 0x90 */ s32 unk90;
    /* 0x94 */ u8 pad94[0x98 - 0x94];
    /* 0x98 */ u16 unk98; // 0x2000: tu_D5D70's objects never stand on the ground's normal
};

// tu_BFF50's class (the "common class" worker R1 owns), defined here only as far as tu_CFE20 ..
// tu_D9020's effect classes need it: every virtual slot (their vtables copy all 59), the
// constructor and destructor, and the fields they read. Signatures are from those callers.
class Unk_800B8BC8 : public Unk_800B4700 {
  public:
    /* 0x38 */ Unk_801113AC unk38;
    /* 0x5C */ Unk_800BC580* world; // the world object it drives
    /* 0x60 */ u8 pad60[0x70 - 0x60];
    /* 0x70 */ Unk_800B8BC8_Sub* unk70;
    /* 0x74 */ Unk_80113180* paths; // tu_D71A0's behaviour follows paths[unk10D]
    /* 0x78 */ u8 pad78[0x8C - 0x78];
    /* 0x8C */ Unk_800B9300* leader; // the object it follows (tu_D0A00)
    /* 0x90 */ u8 pad90[0x94 - 0x90];
    union {
        /* 0x94 */ u32 flags; // bit 0: active
        /* 0x94 */ u16 flagsHi; // tu_D6FC0 tests bit 0 (0x10000) through it
    };
    /* 0x98 */ Unk_8004D5DC sound;
    /* 0xA4 */ Vec3f homePos; // where tu_D6590's behaviour puts it back
    /* 0xB0 */ Vec3f homeDir;
    /* 0xBC */ Vec3f homeUp;
    /* 0xC8 */ u8 padC8[0xD4 - 0xC8];

    Unk_800B8BC8() asm("func_800FA6E0");
    virtual ~Unk_800B8BC8();
    virtual void vfunc22() asm("func_800F9BF8");
    virtual void vfunc23(void* arg) asm("func_800FA644");
    virtual void vfunc24() asm("func_800F7B70");
    virtual void vfunc25() asm("func_800FAA60");
    virtual void vfunc26(u32 dt) asm("func_800FA5C0");
    virtual void vfunc27() asm("func_800FA554");
    virtual void vfunc28() asm("func_800F9F94");
    virtual void vfunc29() asm("func_800FA014");
    virtual void vfunc30(Vec3f* dir, Vec3f* up) asm("func_800FA188");      // orientation
    virtual void vfunc31(Vec3f* dir, Vec3f* up) asm("func_800FA104");      // orientation
    virtual void vfunc32(Vec3f* pos, s32 arg) asm("func_800FA040");        // moves to `pos`
    virtual void vfunc33(Vec3f* vel, f32* speed) asm("func_800FA02C");     // velocity
    virtual void vfunc34(Vec3f* vel, f32 speed) asm("func_800FA024");      // sets the velocity
    virtual void vfunc35() asm("func_800F8064");
    virtual void vfunc36() asm("func_800FA880");
    virtual void vfunc37() asm("func_800FA878");
    virtual void vfunc38() asm("func_800FA504");
    virtual void vfunc39() asm("func_800FA484");
    virtual void vfunc40() asm("func_800F9580");
    virtual void vfunc41() asm("func_800FA7BC");
    virtual void vfunc42() asm("func_800FA7A8");
    virtual void vfunc43(s32 arg) asm("func_800F9B7C");
    virtual void vfunc44(s32 arg) asm("func_800F9B50");
    virtual void vfunc45() asm("func_800F9A10");
    virtual void vfunc46() asm("func_800F99E4");
    virtual void vfunc47() asm("func_800F9AF0");
    virtual void vfunc48() asm("func_800F9AC4");
    virtual void vfunc49() asm("func_800F94E0");
    virtual void vfunc50() asm("func_800F94B4");
    virtual s32 vfunc51(s32 arg) asm("func_800F9A68");
    virtual void vfunc52() asm("func_800F9A3C");
    virtual void vfunc53() asm("func_800F9860");
    virtual void vfunc54(s32 arg) asm("func_800F88F8");
    virtual void vfunc55() asm("func_800F9594");
    virtual void vfunc56() asm("func_800F958C");

    void func_800FA30C(Vec3f* out) asm("func_800FA30C"); // the world object's position
    void func_800FA530() asm("func_800FA530");               // clears flags bit 0
    f32 func_800FA2E8() asm("func_800FA2E8");                // the world object's radius
    s32 func_800F9820() asm("func_800F9820");
    u8 func_800F9ECC() asm("func_800F9ECC");                       // whether it has spheres (0x67)
    Unk_80113994* func_800F9550(s32 index) asm("func_800F9550");  // its sphere `index` (0x78)
    Unk_80113180* func_800F9568(s32 index) asm("func_800F9568"); // &paths[index]
    s32 func_800F9850() asm("func_800F9850");
    s32 func_800F7DC0(Unk_800B8BC8* other, f32* depth, Vec3f* normal, Vec3f* point) asm("func_800F7DC0");
};
SIZE_ASSERT(Unk_800B8BC8, 0xD4);

#endif
