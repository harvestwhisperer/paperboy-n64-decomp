#ifndef UNK_800EB370_H
#define UNK_800EB370_H

#include "common.h"
#include "types/unk_800EAEE4.h"

// One named entry of Unk_800EB370: two script arrays, made once per name and shared by every
// `.OBB` holder (Unk_800EC440) of that name.
struct Unk_800EB370_Node {
    /* 0x00 */ Unk_800EB370_Node* next;
    /* 0x04 */ char name[8];
    /* 0x0C */ Unk_800EAEE4* scriptsA;
    /* 0x10 */ Unk_800EAEE4* scriptsB;
    /* 0x14 */ u16 countA;
    /* 0x16 */ u16 countB;
};
SIZE_ASSERT(Unk_800EB370_Node, 0x18);

// tu_B31D0: the script cache, a list of named nodes; its one instance is D_80128690 (made by
// the game session, Unk_800B1938::vfunc16).
class Unk_800EB370 {
  public:
    /* 0x0 */ Unk_800EB370_Node* head;

    Unk_800EB370() asm("__12Unk_800EB370");
    ~Unk_800EB370();

    void func_800EAF40() asm("func_800EAF40");
    Unk_800EAEE4* func_800EB098(const char* name, u32 count) asm("func_800EB098");
    Unk_800EAEE4* func_800EB19C(const char* name, u32 count) asm("func_800EB19C");
    Unk_800EB370_Node* func_800EB2A0(const char* name) asm("func_800EB2A0");
    void func_800EB33C() asm("func_800EB33C");
};

#endif
