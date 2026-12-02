#ifndef UNK_80113994_H
#define UNK_80113994_H

#include "common.h"
#include "types/vector.h"

class Unk_800BBAA0;

// What an Unk_80113994 is attached to: a position, and at 0x5C the world object whose
// entity's orientation turns the attached offset.
struct Unk_80113994_Parent {
    /* 0x00 */ Vec3f pos;
    /* 0x0C */ u8 padC[0x50];
    /* 0x5C */ Unk_800BBAA0* obj;
};

// A sphere (centre `pos`, `radius`); attached (flags bit 0) to a parent, `pos` is an offset
// in the parent entity's frame.
class Unk_80113994 {
  public:
    /* 0x00 */ Vec3f pos;
    /* 0x0C */ f32 radius;
    /* 0x10 */ Unk_80113994_Parent* parent;
    /* 0x14 */ u8 flags;

    Unk_80113994();
    ~Unk_80113994();
    void func_80113400(Unk_80113994_Parent* parent) asm("func_80113400"); // keeps the world place
    s32 func_801135A4(Vec3f* point) asm("func_801135A4");                // point inside
    void func_801136E0(Vec3f* world) asm("func_801136E0");               // sets the world centre
    void func_801137C0(Vec3f* out) asm("func_801137C0");                 // the world centre
    void func_80113894(s32 attached) asm("func_80113894");
    void func_801138F4(Unk_80113994* other) asm("func_801138F4");
    void func_80113940(Unk_80113994* other) asm("func_80113940");
    void func_80113960() asm("func_80113960");
    void func_80113968() asm("func_80113968");

    inline void toWorld(Vec3f* out);
    inline void fromWorld(Vec3f* world);
};
SIZE_ASSERT(Unk_80113994, 0x18);

#endif
