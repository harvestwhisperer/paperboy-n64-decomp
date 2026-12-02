#ifndef UNK_800B8BC8_H
#define UNK_800B8BC8_H

#include "common.h"
#include "types/unk_800B4700.h"
#include "types/sfx.h"

struct Unk_80001820;
struct Unk_800CEAC0;
class Unk_80000FA0;
class Unk_800BC580;

// A list of byte ids (tu_B3770): func_800EB424 returns an id's index, or 0xFF.
struct Unk_800EB424 {
    /* 0x0 */ u8 count;
    /* 0x4 */ u8* ids;

    u8 func_800EB424(s32 id) asm("func_800EB424");
};

// What Unk_800B8BC8_Model draws: an animated model and its animation set.
struct Unk_800B8BC8_ModelData {
    /* 0x00 */ u8 pad0[0x18];
    /* 0x18 */ Unk_80001820* model;
    /* 0x1C */ u8 pad1C[0x4];
    /* 0x20 */ Unk_80000FA0* anims;
};

// The object at Unk_800B8BC8 0x5C (its vptr is at 4): the model and the ids of its animations.
struct Unk_800B8BC8_Model {
    /* 0x00 */ Unk_800B8BC8_ModelData* data;
    /* 0x04 */ u8 pad4[0x18 - 0x4];
    /* 0x18 */ Unk_800EB424* animIds;
};

// An object's record from the level data (Unk_800B8BC8 0x6C): the names of up to eleven linked
// objects, then the object's text.
struct Unk_800B8BC8_Record {
    /* 0x00 */ char links[11][5];
    /* 0x37 */ char text[0x50 - 0x37];
    /* 0x50 */ s32 hidden;
    /* 0x54 */ s32 unk54;
    /* 0x58 */ u8 pad58[0x6C - 0x58];
    /* 0x6C */ char unk6C[1];
};

// An object's definition (Unk_800B8BC8 0x70, Unk_800CEAC0 0x4): its kind and its children's
// descriptions (0x30 bytes each).
struct Unk_800B8BC8_Def {
    /* 0x00 */ u8 pad0[0x64];
    /* 0x64 */ s32 kind;
    /* 0x68 */ u8 pad68[0x97 - 0x68];
    /* 0x97 */ u8 childCount;
    /* 0x98 */ u8 pad98[0xB8 - 0x98];
    /* 0xB8 */ u8* children;
};

// tu_BFF50's world object (constructor func_800FA6E0, destructor func_800FA684): the base of
// the round's objects (through tu_C2F00's Unk_800B9300) and of the UI's elements. tu_BFF50
// owns it; this is only what the UI hub (tu_A2C70, tu_AC440, tu_AFA30) uses, with every slot of
// the vtable.
class Unk_800B8BC8 : public Unk_800B4700 {
  public:
    /* 0x38 */ u8 pad38[0x4B - 0x38]; // 0x38: an object of tu_D9670 (constructor func_801113AC)
    /* 0x4B */ u8 unk4B[4];
    /* 0x4F */ u8 pad4F;
    /* 0x50 */ s32 unk50;
    /* 0x54 */ u8 unk54;
    /* 0x55 */ u8 unk55;
    /* 0x56 */ u8 pad56[0x5C - 0x56];
    /* 0x5C */ Unk_800B8BC8_Model* unk5C;
    /* 0x60 */ void* unk60;
    /* 0x64 */ u8 pad64[0x6C - 0x64];
    /* 0x6C */ Unk_800B8BC8_Record* record;
    /* 0x70 */ Unk_800B8BC8_Def* def;
    /* 0x74 */ u8 pad74[0x7C - 0x74];
    /* 0x7C */ Vec3f unk7C;
    /* 0x88 */ u8 pad88[0x94 - 0x88];
    /* 0x94 */ u32 flags;
    /* 0x98 */ Unk_8004D5DC sound;
    /* 0xA4 */ u8 padA4[0xC8 - 0xA4];
    /* 0xC8 */ s32 unkC8;
    /* 0xCC */ u8 padCC[0xD0 - 0xCC];
    /* 0xD0 */ s32 unkD0;

    Unk_800B8BC8() asm("func_800FA6E0");
    virtual ~Unk_800B8BC8();
    virtual void vfunc22() asm("func_800F9BF8");
    virtual void vfunc23(Unk_800BC580* model) asm("func_800FA644");
    virtual void vfunc24() asm("func_800F7B70");
    virtual void vfunc25() asm("func_800FAA60");
    virtual void vfunc26(u32 dt) asm("func_800FA5C0");
    virtual s32 vfunc27() asm("func_800FA554");
    virtual void vfunc28() asm("func_800F9F94");
    virtual void vfunc29() asm("func_800FA014");
    virtual void vfunc30() asm("func_800FA188");
    virtual void vfunc31(Vec3f* a, Vec3f* b) asm("func_800FA104");
    virtual void vfunc32(Vec3f* pos, s32 a) asm("func_800FA040");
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
    virtual void vfunc44(s32 id) asm("func_800F9B50");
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

    void func_800F8484(Unk_800CEAC0* desc) asm("func_800F8484");
    void func_800F9EE4(Unk_800CEAC0* desc) asm("func_800F9EE4");
    void func_800F9FCC(f32 scale) asm("func_800F9FCC");
    f32 func_800F9FEC() asm("func_800F9FEC");
    void func_800FA530() asm("func_800FA530");
    void func_800FA544() asm("func_800FA544");
    void func_800FA5F4(u32 index, Unk_800B8BC8* child) asm("func_800FA5F4");
    void func_800FA608(u8 count) asm("func_800FA608");
    void func_800FAFEC() asm("func_800FAFEC");
};
SIZE_ASSERT(Unk_800B8BC8, 0xD4);

#endif
