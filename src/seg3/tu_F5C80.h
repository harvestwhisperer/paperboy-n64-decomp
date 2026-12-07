#ifndef SRC_SEG3_TU_F5C80_H
#define SRC_SEG3_TU_F5C80_H

#include "common.h"

class Unk_8012D950;
struct GolWorldEntity;
struct GolModelEntity;
class GolStringTable;

extern "C" {
void func_8013084C(s32 heap);
void func_801308E8(Unk_8012D950*, s32);
void func_801309D4(Unk_8012D950*, s32);
void func_80130A4C(Unk_8012D950*, s32);
GolWorldEntity* func_80130888(Unk_8012D950* player, const char* name);
GolModelEntity* func_801308A8(Unk_8012D950* player, const char* name);
GolWorldEntity* func_801308C8(Unk_8012D950* player, const char* name);
GolStringTable* func_80130858(Unk_8012D950* player, u16 index);
}

#endif
