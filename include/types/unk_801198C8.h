#ifndef UNK_801198C8_H
#define UNK_801198C8_H

#include "common.h"

class Unk_800BC6D0;
class Unk_800BC6D0_Owner;
class Unk_8011CB30;
struct Unk_8011C070;

// tu_E1810: the effect master, the one instance D_80129570. Loads Master.EDB (directory "OBF")
// into its record database (`records`), keeps the six resource lists (`lists`), makes an effect
// from a record by name (func_80119430) and destroys it (func_801195E8).
class Unk_801198C8 {
  public:
    /* 0x00 */ Unk_8011CB30* lists;
    /* 0x04 */ Unk_8011C070* records;

    Unk_801198C8() asm("__12Unk_801198C8");
    ~Unk_801198C8();

    Unk_800BC6D0* func_80119430(const char* name, Unk_800BC6D0_Owner* owner) asm("func_80119430");
    void func_801195D8(Unk_800BC6D0* effect) asm("func_801195D8");
    void func_801195E0(Unk_800BC6D0* effect) asm("func_801195E0");
    void func_801195E8(Unk_800BC6D0* effect) asm("func_801195E8");
    Unk_800BC6D0* func_80119638() asm("func_80119638");
    Unk_800BC6D0* func_8011965C() asm("func_8011965C");
    Unk_800BC6D0* func_80119680() asm("func_80119680");
    Unk_800BC6D0* func_801196A4() asm("func_801196A4");
    Unk_800BC6D0* func_801196C8() asm("func_801196C8");
    Unk_800BC6D0* func_801196EC() asm("func_801196EC");
    Unk_800BC6D0* func_80119710() asm("func_80119710");
    void func_80119734(void* arg) asm("func_80119734");
    void func_80119754() asm("func_80119754");
    void func_801197B8__12Unk_801198C8() asm("func_801197B8__12Unk_801198C8");
    void func_80119818__12Unk_801198C8() asm("func_80119818__12Unk_801198C8");
};
SIZE_ASSERT(Unk_801198C8, 0x8);

#endif
