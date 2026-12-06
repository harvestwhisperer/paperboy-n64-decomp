#ifndef UNK_800EF238_H
#define UNK_800EF238_H

#include "common.h"
#include "types/vector.h"
#include "types/unk_800B8BC8.h"


// One band of the collision grid: the game objects whose x range starts or ends in it, a
// list sorted by their low x through link.nodes[parity] (Unk_801113AC). The out-of-line
// copies of the inline members are the last functions of tu_B4920.
class Unk_800EF4EC {
  public:
    /* 0x00 */ s32 index;
    /* 0x04 */ s32 parity;   // index & 1: the link node this band uses
    /* 0x08 */ u32 mask;     // 0x8 (even) or 0x10 (odd): the link flag of an object starting here
    /* 0x0C */ s32 depth;    // nesting of func_800EC540
    /* 0x10 */ Unk_800B8BC8* head;
    /* 0x14 */ Unk_800B8BC8* tail;

    Unk_800EF4EC() {
        index = 0;
        parity = 0;
        depth = 0;
        head = NULL;
        tail = NULL;
    }
    ~Unk_800EF4EC() {
    }
    void set(s32 i) {
        index = i;
        parity = i & 1;
        if (parity) {
            mask = 0x10;
        } else {
            mask = 8;
        }
        depth = 0;
    }
    void func_800EF498() {
    }
    void func_800EF490() {
    }
    Unk_8011141C* node(Unk_800B8BC8* obj);

    s32 func_800EC540(Unk_800B8BC8* obj) asm("func_800EC540");
    Unk_800B8BC8* func_800EC77C(Vec3f* pos, f32 radius, Unk_800B8BC8* skip) asm("func_800EC77C");
    void func_800EC9D4(Unk_800B8BC8* obj, s32 moved) asm("func_800EC9D4");
    void func_800ECC60(Unk_800B8BC8* obj) asm("func_800ECC60");
    void func_800ECE04(Unk_800B8BC8* obj) asm("func_800ECE04");
    Unk_800B8BC8* func_800ECE90(Unk_800B8BC8* obj, s32 (*accept)(Unk_800B8BC8*), f32 range) asm("func_800ECE90");
    void func_800EF344(Unk_800B8BC8* obj, s32 moved) asm("func_800EF344");
    s32 func_800EF360(Unk_800B8BC8* a, Unk_800B8BC8* b, f32* depth, Vec3f* normal, Vec3f* point) asm("func_800EF360");
    void func_800EF3C0(Unk_800B8BC8* a, Unk_800B8BC8* b, f32* depth, Vec3f* normal, Vec3f* point) asm("func_800EF3C0");
};
SIZE_ASSERT(Unk_800EF4EC, 0x18);

// obj's link node of this band's parity.
inline Unk_8011141C* Unk_800EF4EC::node(Unk_800B8BC8* obj) {
    Unk_801113AC* link = &obj->link;
    return &link->nodes[parity];
}

// A stand-in for one game object's position and extents, which the grid's getters return
// instead of the object's own.
struct Unk_800EF238_Entry {
    /* 0x00 */ Unk_800B8BC8* obj;
    /* 0x04 */ Vec3f pos;
    /* 0x10 */ Vec3f unk10;
    /* 0x1C */ Vec3f unk1C;
    /* 0x28 */ f32 unk28;
    /* 0x2C */ Vec3f unk2C;

    Unk_800EF238_Entry() {
        obj = (Unk_800B8BC8*)-1;
    }
    ~Unk_800EF238_Entry() {
    }
};
SIZE_ASSERT(Unk_800EF238_Entry, 0x38);

// tu_B4920: the collision grid of the game objects (the member at 4 of Unk_80111504, one
// instance at D_80129040): 32 bands of 64 units along y over -1024..1024, each sorted by x.
class Unk_800EF238 {
  public:
    /* 0x000 */ s32 unk0;
    /* 0x004 */ s32 unk4;
    /* 0x008 */ Unk_800EF4EC bands[32];
    /* 0x308 */ Unk_800EF238_Entry entries[2];

    Unk_800EF238() asm("func_800EF238");
    ~Unk_800EF238();

    void func_800ED9B8(Unk_800B8BC8* a, Unk_800B8BC8* b, f32* depth, Vec3f* normal, Vec3f* point) asm("func_800ED9B8");
    void func_800EE6E8(Unk_800B8BC8* obj, s32 moved) asm("func_800EE6E8");
    Unk_800B8BC8* func_800EE994(Unk_800B8BC8* obj, s32 (*accept)(Unk_800B8BC8*), f32 range) asm("func_800EE994");
    Unk_800B8BC8* func_800EEBC4(Vec3f* pos, f32 radius, Unk_800B8BC8* skip) asm("func_800EEBC4");
    void func_800EEDC0(Unk_800B8BC8* obj, Vec3f* v, f32* f) asm("func_800EEDC0");
    void func_800EEE38(Unk_800B8BC8* obj, Vec3f* a, Vec3f* b) asm("func_800EEE38");
    void func_800EEEC4(Unk_800B8BC8* obj, Vec3f* out) asm("func_800EEEC4");
    Unk_800EF238_Entry* func_800EEF24(Unk_800B8BC8* obj) asm("func_800EEF24");
    void func_800EEF4C(Unk_800B8BC8* obj) asm("func_800EEF4C");
    void func_800EF01C(Unk_800B8BC8* obj) asm("func_800EF01C");
    void func_800EF134() asm("func_800EF134");
    void func_800EF14C(s32 dt) asm("func_800EF14C");
    void func_800EF170() asm("func_800EF170");
};
SIZE_ASSERT(Unk_800EF238, 0x378);

#endif
