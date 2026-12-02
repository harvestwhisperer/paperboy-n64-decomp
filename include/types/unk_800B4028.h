#ifndef UNK_800B4028_H
#define UNK_800B4028_H

// The vtable stays asm (INCLUDE_RODATA in tu_8D9F0, after the TU's jump tables): this keeps
// the compiler from emitting it, and with it the implicit destructor func_800C6448.
#pragma interface

#include "common.h"
#include "types/gol_file_parser.h"

// tu_8D9F0: the keyword parser of the `.OBB` scripts, an Unk_800052E0 over the 0x21C-keyword
// table D_801258F4 (first-letter index D_80127244, ready flag D_801258F0).
class Unk_800B4028 : public Unk_800052E0 {
  public:
    Unk_800B4028() asm("func_800C6340");
    virtual char* getExtension() asm("func_800C63A8");
};

#endif
