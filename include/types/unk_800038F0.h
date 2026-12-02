#ifndef CURRAWONG_H
#define CURRAWONG_H

#include "types/unk_80002B30.h"

class GolFileParser;

struct Unk_800038F0 : Unk_80002B30 {
    /* 0x18 */ Vec3f* unk18;

    Unk_800038F0();
    ~Unk_800038F0(); // TODO: remove — auto-generated, not an override

    void vfunc2(GolFileParser* parser) asm("func_8003AB20");
    void vfunc3(s32 newCount) asm("func_8003AE64");
    void vfunc4(void) asm("func_8003AE0C");
    void vfunc5(void) asm("func_8003AD6C");
    void vfunc8(s32 index, Vec3f* out) asm("func_8003ADDC");
    void vfunc12(s32 index, Vec3f* src) asm("func_8003ADAC");
};

#endif
