#ifndef UNK_800DA834_H
#define UNK_800DA834_H

#include "common.h"
#include "types/unk_800da074.h"

#define UNK_800DA834_LISTS 0x1C

// tu_A2470: the headlines (its one instance is D_80127950, GameSubContext::unkA4): the named
// lists of headline.hdb, one per level, and the files that hold the headline pages
// ("GENERAL.HLB", "HEADLINE.HLB").
class Unk_800DA834 {
  public:
    /* 0x000 */ s32 loaded; // headline.hdb has been read
    /* 0x004 */ u8 pad4[0xC];
    /* 0x010 */ Unk_800DA074* lists[UNK_800DA834_LISTS];
    /* 0x080 */ u8 count;
    /* 0x084 */ s32 unk84; // a kind-0x102 headline to show next (0: none)
    /* 0x088 */ char unk88[0x3C];
    /* 0x0C4 */ char unkC4[0x3C]; // a level name
    /* 0x100 */ u32 unk100;

    s32 func_800DA090(char* name, s32* general) asm("func_800DA090");
    void func_800DA210() asm("func_800DA210");
    void func_800DA3E8() asm("func_800DA3E8");
    void func_800DA468(s32 value) asm("func_800DA468");
    void func_800DA580() asm("func_800DA580");
    void func_800DA588(const char* name) asm("func_800DA588");
    void func_800DA5A4(const char* name) asm("func_800DA5A4");
    s32 func_800DA5C0() asm("func_800DA5C0");
    Unk_800DA074* func_800DA618(char* name) asm("func_800DA618");
    void func_800DA6A8() asm("func_800DA6A8");
    void func_800DA720() asm("func_800DA720");
    Unk_800DA074* func_800DA770(const char* name, u8 count) asm("func_800DA770");
    ~Unk_800DA834();
    Unk_800DA834();
};
SIZE_ASSERT(Unk_800DA834, 0x104);

#endif
