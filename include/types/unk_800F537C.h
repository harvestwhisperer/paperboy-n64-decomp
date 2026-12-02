#ifndef UNK_800F537C_H
#define UNK_800F537C_H

#include "common.h"

struct Unk_800C79C0;
class Unk_800B8BC8;

// The object descriptions of the game (the `.OCB` files, read by func_800C6470 in tu_8E850),
// by name; its one instance is D_80128710 (Unk_800B1938::unk3C). tu_BCFA0.
class Unk_800F537C {
  public:
    /* 0x0 */ u32 count;
    /* 0x4 */ u32 capacity;      // grows by 20
    /* 0x8 */ Unk_800C79C0** descs;

    Unk_800C79C0* func_800F4BC0() asm("func_800F4BC0");
    void func_800F4D48() asm("func_800F4D48");
    void func_800F4D54(Unk_800C79C0* desc) asm("func_800F4D54");
    Unk_800B8BC8* func_800F4DB8(const char* name, s8 key) asm("func_800F4DB8");
    Unk_800B8BC8* func_800F4E70(const char* name, s32 n) asm("func_800F4E70");
    s32 func_800F4F24(const char* name) asm("func_800F4F24");
    s32 func_800F4FB4(const char* name) asm("func_800F4FB4");
    u32 func_800F5034(const char* name) asm("func_800F5034");
    Unk_800C79C0* func_800F50B4(s32 n) asm("func_800F50B4");
    Unk_800C79C0* func_800F5108(s32 i) asm("func_800F5108");
    Unk_800C79C0* func_800F5120(const char* name) asm("func_800F5120");
    Unk_800C79C0* func_800F51C4(s32 unk64) asm("func_800F51C4");
    void func_800F5254() asm("func_800F5254");
    void func_800F52D8(const char* name, s32 arg) asm("func_800F52D8");
    void func_800F52F8(const char* dir, const char* name, s32 arg) asm("func_800F52F8");
    ~Unk_800F537C();
    Unk_800F537C() asm("func_800F537C");
};
SIZE_ASSERT(Unk_800F537C, 0xC);

#endif
