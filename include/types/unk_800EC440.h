#ifndef UNK_800EC440_H
#define UNK_800EC440_H

// Owned by tu_B38C0 (G, phase 7 pass 4). R2 defines what tu_C2F00 uses, so the merge shows both
// definitions.

#include "common.h"

struct Unk_800B9300_Cmd;

// A round object's script (0x60 bytes): its states, its message handlers (commands), its
// variables' initial values, its timers and its effects.
struct Unk_800EC440 {
    /* 0x00 */ u8 pad0[0x1C];
    /* 0x1C */ s32* vars;        // initial values
    /* 0x20 */ u8 pad20[4];
    /* 0x24 */ u32 timerCount;
    /* 0x28 */ void* timers;     // 0x1C each
    /* 0x2C */ u8 pad2C[4];
    /* 0x30 */ u32 cmdCount;
    /* 0x34 */ u8 pad34[4];
    /* 0x38 */ u32 stateCount;
    /* 0x3C */ u32 varCount;
    /* 0x40 */ u8 pad40[0x10];
    /* 0x50 */ u32 effectCount;
    /* 0x54 */ char (*effects)[8]; // effect names
    /* 0x58 */ u8 pad58[8];

    Unk_800EC440() asm("func_800EC440");
    ~Unk_800EC440(); // func_800EC41C
    s32 func_800EC328(u8 state) asm("func_800EC328");
    s32 func_800EC354(s32 key) asm("func_800EC354");
    u8 func_800EC374(s32 key) asm("func_800EC374");
    u8 func_800EC398(u8 state) asm("func_800EC398");
    Unk_800B9300_Cmd* func_800EC3E0(s32 key) asm("func_800EC3E0");
    Unk_800B9300_Cmd* func_800EC4A0(u32 i) asm("func_800EC4A0");
};
SIZE_ASSERT(Unk_800EC440, 0x60);

#endif
