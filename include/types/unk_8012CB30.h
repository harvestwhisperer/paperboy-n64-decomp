#ifndef UNK_8012CB30_H
#define UNK_8012CB30_H

// The vtable stays asm (D_8012CB30) while the destructor keeps its placeholder.
#pragma interface

#include "common.h"
#include "types/vector.h"
#include "types/unk_8012C960.h"

class GolFileParser;

// A movie event (tu_10B1B0; `.cdb` token 0x37) that carries a position (token 0x33) and two
// vectors (token 0x34; by default (1, 0, 0) and (0, 0, 1)). The movie only starts and stops
// it; its listener reads the vectors.
class Unk_8012CB30 : public Unk_8012C960 {
  public:
    /* 0x20 */ Vec3f pos;
    /* 0x2C */ Vec3f vecA;
    /* 0x38 */ Vec3f vecB;

    Unk_8012CB30() asm("func_8014315C");
    virtual ~Unk_8012CB30();
    void vfunc5(Unk_80142D84_Movie* movie, Unk_8013F998* listener) asm("func_80143054");
    void vfunc6(Unk_80142D84_Movie* movie, Unk_8013F998* listener) asm("func_80142FF4");

    void func_80142E80(GolFileParser* p) asm("func_80142E80");
    void func_801430B4() asm("func_801430B4");
    void func_801430E4() asm("func_801430E4");
    void func_80143198(Vec3f* a, Vec3f* b) asm("func_80143198");
    void func_801431D0(Vec3f* out) asm("func_801431D0");
};
SIZE_ASSERT(Unk_8012CB30, 0x44);

#endif
