#ifndef UNK_80129D60_H
#define UNK_80129D60_H

#include "common.h"
#include "types/unk_801296E8.h"

struct GolFileParser;
class GolRenderDevice;
class Unk_801299F0;
class Unk_801346BC;

// Stand-in by pass 6's worker A (tu_F5C80) for tu_FB9B0's scene element (vtable D_80129D60),
// which worker B owns: only what tu_F5C80 needs (0x2C bytes; read for token 0x60).
class Unk_80129D60 : public Unk_801296E8 {
  public:
    /* 0x14 */ u8 pad14[0x2C - 0x14];

    Unk_80129D60() asm("func_80133980");
    virtual ~Unk_80129D60();
    void func_80133680(GolFileParser* parser, Unk_801299F0* scene, Unk_801346BC* unk,
                       GolRenderDevice* device) asm("func_80133680");
};
SIZE_ASSERT(Unk_80129D60, 0x2C);

#endif
