#ifndef UNK_8012D950_H
#define UNK_8012D950_H

#include "common.h"

class Unk_80004100_Base;

// Stand-in for worker A's cinema player (tu_F5C80, constructor func_8012D950): only the fields
// the scene elements read.
class Unk_8012D950 {
  public:
    /* 0x000 */ u8 pad0[0x84];
    /* 0x084 */ u32 bankCount;
    /* 0x088 */ Unk_80004100_Base** banks;  // the sound banks tu_FA860's tokens index
};

#endif
