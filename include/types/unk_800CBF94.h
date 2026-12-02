#ifndef UNK_800CBF94_H
#define UNK_800CBF94_H

#include "common.h"
#include "types/unk_800B4700.h"
#include "types/unk_800CB950.h"

// A listener: an object that receives the messages with key `key`.
struct Unk_800CBF94_Node {
    /* 0x0 */ Unk_800B4700* obj;
    /* 0x4 */ s32 key;
    /* 0x8 */ Unk_800CBF94_Node* next;
};
SIZE_ASSERT(Unk_800CBF94_Node, 0xC);

// A registered sender: its object, its type and the listeners of that one object.
struct Unk_800CBF94_Slot {
    /* 0x0 */ Unk_800B4700* obj;
    /* 0x4 */ s32 type;
    /* 0x8 */ Unk_800CBF94_Node* listeners;
};
SIZE_ASSERT(Unk_800CBF94_Slot, 0xC);

// tu_93D30: the message dispatcher (its one instance is D_80127304). Objects register in a slot
// (their unk34) with a type; listeners subscribe to one object's slot or to every object of a
// type, for one message key.
class Unk_800CBF94 {
  public:
    /* 0x0 */ s32 typeCount;
    /* 0x4 */ Unk_800CBF94_Node** typeListeners;
    /* 0x8 */ s32 slotCount;
    /* 0xC */ Unk_800CBF94_Slot* slots;

    void func_800CB950(Unk_800CB950 msg, s32 flags) asm("func_800CB950");
    void func_800CBC8C(Unk_800B4700* obj, s32 type, s32 key) asm("func_800CBC8C");
    void func_800CBD00(Unk_800B4700* obj, s32 slot, s32 key) asm("func_800CBD00");
    void func_800CBD7C(Unk_800B4700* obj, s32 type) asm("func_800CBD7C");
    void func_800CBDB8() asm("func_800CBDB8");
    void func_800CBEB0(s32 typeCount, s32 slotCount) asm("func_800CBEB0");
    ~Unk_800CBF94();
    Unk_800CBF94() asm("func_800CBF94");
};
SIZE_ASSERT(Unk_800CBF94, 0x10);

#endif
