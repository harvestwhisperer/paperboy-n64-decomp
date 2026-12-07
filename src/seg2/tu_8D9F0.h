#ifndef SRC_SEG2_TU_8D9F0_H
#define SRC_SEG2_TU_8D9F0_H

#include "common.h"
#include "types/unk_800B4028.h"

extern "C" {
// The keyword parser's tables: first-letter index, ready flag, the 0x21C keywords.
extern u32 D_80127244[];
extern s32 D_801258F0;
extern Unk_800052E0_Entry D_801258F4[0x21C];
// ".OBB" (asm: it lies after the TU's string tables).
extern char D_800B3ED8[];

void* func_800C6318(void* p);
void* func_800C6320(void* p);
void* func_800C6328(void* p);
void* func_800C6330(void* p);
void* func_800C6338(void* p);
const char* func_800C63B4(s32 value, const char* name);
struct Unk_800EAE7C;
void func_800C6058(Unk_800EAE7C* obj, GolFileParser* parser);
class Unk_800EC440;
void func_800C5610(Unk_800EC440* obj, const char* name);
}

#endif
