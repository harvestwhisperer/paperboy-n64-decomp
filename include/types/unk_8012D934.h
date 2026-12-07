#ifndef UNK_8012D934_H
#define UNK_8012D934_H

#include "common.h"
#include "types/vector.h"

class Unk_801296E8;
class Unk_8012C960;
struct GolWorldEntity;

// What the dispatchers read of a movie event (tu_108960's Unk_8012C960 subclasses, sent by
// tu_108B60 through the scene, tu_F5C80): the fields after the base's 0x20 bytes.
struct Unk_8012C960_Payload {
    /* 0x00 */ u8 pad0[0x20];
    union {
        struct {
            /* 0x20 */ s32 kind;  // 2: a jointed model; 1, 3: other models
            /* 0x24 */ GolWorldEntity* entity;
        } attach;
        struct {
            /* 0x20 */ Vec3f pos;
            /* 0x2C */ Vec3f a;
            /* 0x38 */ Vec3f b;
        } place;
        /* 0x20 */ Unk_8012C960_Payload* source;  // an attach event
    };
};

// An effect of the scene (tu_F5C80; arrays of them, chained per name through `next`): a switch
// on a scene element. Each dispatcher forwards one kind of event to the element while `on` is
// set, else stops it (vfunc7).
class Unk_8012D934 {
  public:
    /* 0x00 */ s32 on;
    /* 0x04 */ Unk_801296E8* target;
    /* 0x08 */ Unk_8012D934* next;

    Unk_8012D934() asm("func_8012D934");
    void func_8012D630(Unk_8012C960* event) asm("func_8012D630");
    void func_8012D700(Unk_8012C960* event) asm("func_8012D700");
    void func_8012D750(Unk_8012C960* event) asm("func_8012D750");
    void func_8012D7A0(Unk_8012C960* event) asm("func_8012D7A0");
    void func_8012D848(Unk_8012C960* event) asm("func_8012D848");
    void func_8012D8D8() asm("func_8012D8D8");
    void func_8012D928(s32 on, Unk_801296E8* target) asm("func_8012D928");
};
SIZE_ASSERT(Unk_8012D934, 0xC);

#endif
