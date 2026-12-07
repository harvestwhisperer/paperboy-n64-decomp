#ifndef UNK_800F0CF8_H
#define UNK_800F0CF8_H

#include "common.h"

class Unk_800B8BC8;
class Unk_80113994;
struct Unk_800CB950;

// tu_B8300: a group of game objects: `objects` named one by one, then every instance of the
// descriptions `descs` (indices into the object database D_80128710; an instance count at
// 0x95 and a list of instances through Unk_800B8BC8::next at 0xA8 of each description).
// func_800EFF20 builds the groups from named data blocks.
class Unk_800F0CF8 {
  public:
    /* 0x0 */ s32* descs;
    /* 0x4 */ Unk_800B8BC8** objects;
    /* 0x8 */ u32 numDescs;
    /* 0xC */ u32 numObjects;

    s32 func_800F01B0(Unk_80113994* sphere) asm("func_800F01B0");
    void func_800F02FC(s32 arg, Unk_800B8BC8* parent) asm("func_800F02FC");
    void func_800F0458(Unk_800CB950 msg, Unk_800B8BC8* parent) asm("func_800F0458");
    s32 func_800F09E0(Unk_800B8BC8* obj) asm("func_800F09E0");
    void func_800F0C34() asm("func_800F0C34");
    void func_800F0C80(u32 numObjects, u32 numDescs) asm("func_800F0C80");
    // In-class: inlined where groups are made and freed (func_800EFF20, func_800F0B7C); the
    // ROM's out-of-line copies are __12Unk_800F0CF8 and func_800F0CD4.
    Unk_800F0CF8() : descs(NULL), objects(NULL), numDescs(0), numObjects(0) {
    }
    ~Unk_800F0CF8() {
    }
};
SIZE_ASSERT(Unk_800F0CF8, 0x10);

#endif
