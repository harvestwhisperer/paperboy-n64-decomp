#ifndef UNK_800B8BC8_H
#define UNK_800B8BC8_H

#include "common.h"
#include "types/unk_800B4700.h"

// tu_BFF50's world entity (constructor func_800FA6E0, destructor func_800FA684): the base of the
// round's objects (tu_C2F00's Unk_800B9300, the player, tu_984C0's vehicles). Owned by tu_BFF50's
// worker; defined here (worker P, pass 4) only as far as the vehicles need: its slots 22..56
// (signatures known where tu_984C0..tu_9D0B0 call them) and the fields they read.
class Unk_800B8BC8 : public Unk_800B4700 {
  public:
    /* 0x38 */ u8 pad38[0x5C - 0x38];
    /* 0x5C */ void* unk5C;
    /* 0x60 */ u8 pad60[0x70 - 0x60];
    /* 0x70 */ void* unk70;
    /* 0x74 */ u8 pad74[0x94 - 0x74];
    /* 0x94 */ u32 unk94;
    /* 0x98 */ u8 pad98[0xD8 - 0x98];

    Unk_800B8BC8() asm("func_800FA6E0");
    virtual ~Unk_800B8BC8();
    virtual void vfunc22() asm("func_800F9BF8");
    virtual void vfunc23() asm("func_800FA644");
    virtual void vfunc24() asm("func_800F7B70");
    virtual void vfunc25() asm("func_800FAA60");
    virtual void vfunc26() asm("func_800FA5C0");
    virtual s32 vfunc27() asm("func_800FA554");
    virtual void vfunc28() asm("func_800F9F94");
    virtual void vfunc29() asm("func_800FA014");
    virtual void vfunc30(Vec3f* a, Vec3f* b) asm("func_800FA188");
    virtual void vfunc31(Vec3f* a, Vec3f* b) asm("func_800FA104");
    virtual void vfunc32(Vec3f* pos, s32 b) asm("func_800FA040");
    virtual void vfunc33() asm("func_800FA02C");
    virtual void vfunc34() asm("func_800FA024");
    virtual void vfunc35() asm("func_800F8064");
    virtual void vfunc36() asm("func_800FA880");
    virtual void vfunc37() asm("func_800FA878");
    virtual void vfunc38() asm("func_800FA504");
    virtual void vfunc39() asm("func_800FA484");
    virtual void vfunc40() asm("func_800F9580");
    virtual void vfunc41() asm("func_800FA7BC");
    virtual void vfunc42() asm("func_800FA7A8");
    virtual void vfunc43() asm("func_800F9B7C");
    virtual void vfunc44() asm("func_800F9B50");
    virtual void vfunc45() asm("func_800F9A10");
    virtual void vfunc46() asm("func_800F99E4");
    virtual void vfunc47() asm("func_800F9AF0");
    virtual void vfunc48() asm("func_800F9AC4");
    virtual void vfunc49() asm("func_800F94E0");
    virtual void vfunc50() asm("func_800F94B4");
    virtual void vfunc51() asm("func_800F9A68");
    virtual void vfunc52() asm("func_800F9A3C");
    virtual void vfunc53() asm("func_800F9860");
    virtual void vfunc54() asm("func_800F88F8");
    virtual void vfunc55() asm("func_800F9594");
    virtual void vfunc56() asm("func_800F958C");

    f32 func_800FA2E8() asm("func_800FA2E8");
    void func_800FA30C(Vec3f* out) asm("func_800FA30C");
};
SIZE_ASSERT(Unk_800B8BC8, 0xD8);

#endif
