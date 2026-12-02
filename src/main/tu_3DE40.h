#ifndef SRC_MAIN_TU_3DE40_H
#define SRC_MAIN_TU_3DE40_H

#include "common.h"
#include "types/audio.h"

extern "C" {
#include <PR/sched.h>
}

extern "C" {
extern char D_80003D9C[];
extern s32 D_800740D0;
extern OSScMsg D_800740D4;
extern OSScMsg D_800740F4;
extern s32 D_80074114;
extern s32 D_80074120;
extern u8 D_800AE130[];
extern OSMesgQueue D_800AE140;
extern OSMesg D_800AE160[];
extern OSMesgQueue D_800AE1A0;
extern OSMesg D_800AE1B8[];
extern OSThread D_800AE1C0;
extern u8 D_800AE370[];

void func_8003D6AC(Unk_80003E38*);
void func_8003D76C(s32);
void func_8003D778(void);
void func_8003DBD4(Unk_80003E38*);
s32 func_8003DCC0(Unk_80003E38*);
s32 func_8003DCCC(Unk_80003E38*);
void func_8003DCD8(Unk_80003E38*, void*);
}

#endif
