#ifndef SRC_SEG2_TU_A2C70_H
#define SRC_SEG2_TU_A2C70_H

#include "common.h"
#include "types/unk_800B6950.h"
#include "types/unk_800DC554.h"
#include "types/unk_800CC5A0.h"

extern "C" {
extern Unk_800DC554* D_80127AD0;
extern Unk_800B6950* D_80128010;
extern char D_80128030[];      // the name of the screen shown last
extern s32 D_801295F0;         // GameSubContext::unk178 when it was shown
extern const char D_800B6590[]; // "LV1", the first of the level screens' names
// The screen manager's action tables (Unk_800B6950::actionCounts[0..5]).
extern Unk_800B6950_Action* D_80128014;
extern Unk_800B6950_Action* D_80128018;
extern Unk_800B6950_Action* D_80128020;
extern Unk_800B6950_Action* D_8012801C;
extern Unk_800B6950_Action* D_80128024;
extern Unk_800B6950_Action* D_80128028;
}

#endif
