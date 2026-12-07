#ifndef SRC_SEG2_TU_CA860_H
#define SRC_SEG2_TU_CA860_H

#include "common.h"
#include "types/game.h"
#include "types/unk_800BA688.h"

struct Unk_800F79A8;
class Unk_800B8730;
class Unk_800F537C;
struct Unk_80001820;

#ifdef __cplusplus
extern "C" {
#endif
extern Unk_800BA688* D_80128FD8;
extern Unk_800F537C* D_80128710;
extern Unk_800B8730* D_801286E0;
extern Unk_800F79A8* D_80128720;
extern Unk_800BA688_Trick D_80128740[];
extern s32 D_80128FD0;
extern s32 D_80128FD4;
void func_80106194(Unk_80001820* model, s32 anim, s32 blend);
#ifdef __cplusplus
}
#endif

#endif
