#ifndef UNK_8010D8D4_H
#define UNK_8010D8D4_H

#include "common.h"
#include "types/unk_800BB328.h"

// tu_D5C90's Unk_800BB328 of kind 0x31: steers away from its target (no virtuals of its own: it
// stores its base's vtable).
class Unk_8010D8D4 : public Unk_800BB328 {
  public:
    ~Unk_8010D8D4();
    Unk_8010D8D4() asm("__12Unk_8010D8D4");
};

#endif
