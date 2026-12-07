#ifndef UNK_8012D950_H
#define UNK_8012D950_H

#include "common.h"

class GolStringTable;

// STAND-IN (pass 6, worker B): the cinema player of tu_F5C80 (worker A's class), only the
// fields tu_FB4B0 reads; the merge keeps A's definition.
class Unk_8012D950 {
  public:
    /* 0x00 */ u8 pad0[0x78];
    /* 0x78 */ u32 stringTableCount;
    /* 0x7C */ GolStringTable* stringTables;  // func_80130858 returns one
};

#endif
