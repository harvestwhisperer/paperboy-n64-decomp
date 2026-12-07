#ifndef UNK_800B8730_H
#define UNK_800B8730_H

#include "common.h"
#include "types/unk_800B85A8.h"

class Unk_800B9300;
class Unk_800C6CA0;
class Unk_800F1B78;
class Unk_800EC440;

#define UNK_800B8730_MAX_NAMES 200

// tu_BA380: the round's object manager (one instance, D_801286E0; the game session's unk34).
// It makes the game objects of the track objects (func_800F252C), keeps them in its list
// (Unk_800B85A8) and runs them each frame, and shares the `.OBB` holders (Unk_800EC440) and
// `.ODB` databases (Unk_800C6CA0) they use by name, counting references.
class Unk_800B8730 : public Unk_800B85A8 {
  public:
    /* 0x020 */ u32 used; // names in use
    /* 0x024 */ u16 refs[UNK_800B8730_MAX_NAMES];
    /* 0x1B4 */ void* shared[UNK_800B8730_MAX_NAMES]; // Unk_800EC440* or Unk_800C6CA0*
    /* 0x4D4 */ s32 unk4D4;                           // set by func_800F252C's third argument
    /* 0x4D8 */ s32 unk4D8;
    /* 0x4DC */ Unk_800B8BC8* unk4DC;
    /* 0x4E0 */ Unk_800B8BC8* unk4E0; // the object of the kind-9 track object

    Unk_800B8730() asm("__12Unk_800B8730");
    virtual ~Unk_800B8730();
    virtual void vfunc4(s32 steps) asm("func_800F1FA0");
    virtual void vfunc5() asm("func_800F21C0");
    virtual void vfunc6() asm("func_800F2F98");

    inline s32 index(const char* key);

    Unk_800B9300* func_800F252C(Unk_800F1B78* rec, s32 arg) asm("func_800F252C");
    s32 func_800F30DC(Unk_800B8BC8* obj) asm("func_800F30DC");
    void func_800F31FC(Unk_800B8BC8* obj) asm("func_800F31FC");
    void func_800F3378(s32 flags) asm("func_800F3378");
    u32 func_800F33E4() asm("func_800F33E4");
    void func_800F3484() asm("func_800F3484");
    void func_800F362C(s32 arg) asm("func_800F362C");
    void func_800F36A4() asm("func_800F36A4");
    void func_800F3C08(Unk_800C6CA0* odb) asm("func_800F3C08");
    Unk_800C6CA0* func_800F3CE8(const char* name) asm("func_800F3CE8");
    void func_800F3DFC(Unk_800EC440* obb) asm("func_800F3DFC");
    Unk_800EC440* func_800F3EE4(const char* name) asm("func_800F3EE4");
    s32 func_800F3FF0(const char* name) asm("func_800F3FF0");
    void func_800F4078(Unk_800B8BC8* obj) asm("func_800F4078");
    void func_800F40D4(s32 value) asm("func_800F40D4");
    void func_800F40DC() asm("func_800F40DC");
    void func_800F4400() asm("func_800F4400");
    s32 func_800F4484() asm("func_800F4484");
    void func_800F4524(s32 steps) asm("func_800F4524");
    void func_800F4558() asm("func_800F4558");
    void func_800F45E8() asm("func_800F45E8");
    Unk_800B8BC8* func_800F469C() asm("func_800F469C");
};
SIZE_ASSERT(Unk_800B8730, 0x4E4);

#endif
