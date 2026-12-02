#ifndef UNK_800B8BC8_H
#define UNK_800B8BC8_H

#include "common.h"
#include "types/unk_800B4700.h"

class Unk_800BBAA0;

// tu_BFF50's class (vtable D_800B8BC8, constructor func_800FA6E0, destructor func_800FA684): the
// world entity the round's objects derive from (tu_C2F00's Unk_800B9300, the player). Members
// 0x38..0xD4. This definition holds the virtual slots (from the ROM's vtables) and the members
// the player's code (tu_CA860, tu_9E530) uses; tu_BFF50's owner holds the rest.
class Unk_800B8BC8 : public Unk_800B4700 {
  public:
    /* 0x38 */ u8 pad38[0x48 - 0x38];
    /* 0x48 */ s32 unk48;
    /* 0x4C */ s32 unk4C;
    /* 0x50 */ s32 unk50;
    /* 0x54 */ u8 pad54[0x5C - 0x54];
    /* 0x5C */ Unk_800BBAA0* unk5C;
    /* 0x60 */ s32 unk60;
    /* 0x64 */ u8 pad64[0x68 - 0x64];
    /* 0x68 */ s32 unk68;
    /* 0x6C */ void* unk6C; // the description the object was made from (its layout depends on the class)
    /* 0x70 */ void* unk70;
    /* 0x74 */ s32 unk74;
    /* 0x78 */ u8 pad78[0x84 - 0x78];
    /* 0x84 */ s32 unk84;
    /* 0x88 */ u8 pad88[0x8C - 0x88];
    /* 0x8C */ void* unk8C;
    /* 0x90 */ f32 unk90;
    /* 0x94 */ u32 flags;
    /* 0x98 */ u16 unk98;
    /* 0x9A */ u8 pad9A[0xD4 - 0x9A];

    Unk_800B8BC8() asm("func_800FA6E0");
    virtual ~Unk_800B8BC8();
    virtual void vfunc22() asm("func_800F9BF8");
    virtual void vfunc23() asm("func_800FA644");
    virtual void vfunc24() asm("func_800F7B70");
    virtual void vfunc25() asm("func_800FAA60");
    virtual void vfunc26(s32 dt) asm("func_800FA5C0");
    virtual s32 vfunc27() asm("func_800FA554");
    virtual void vfunc28() asm("func_800F9F94");
    virtual void vfunc29() asm("func_800FA014");
    virtual void vfunc30() asm("func_800FA188");
    virtual void vfunc31() asm("func_800FA104");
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
    virtual void vfunc43(s32) asm("func_800F9B7C");
    virtual void vfunc44(s32) asm("func_800F9B50");
    virtual void vfunc45() asm("func_800F9A10");
    virtual void vfunc46() asm("func_800F99E4");
    virtual void vfunc47() asm("func_800F9AF0");
    virtual void vfunc48() asm("func_800F9AC4");
    virtual void vfunc49() asm("func_800F94E0");
    virtual void vfunc50() asm("func_800F94B4");
    virtual void vfunc51() asm("func_800F9A68");
    virtual void vfunc52() asm("func_800F9A3C");
    virtual void vfunc53() asm("func_800F9860");
    virtual void vfunc54(Unk_800B8BC8* other) asm("func_800F88F8");
    virtual void vfunc55() asm("func_800F9594");
    virtual void vfunc56() asm("func_800F958C");

    void func_800FA530() asm("func_800FA530"); // clears flags bit 0
    void func_800FA544() asm("func_800FA544"); // sets flags bit 0
};

#endif
