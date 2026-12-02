#ifndef WALLABY_H
#define WALLABY_H

#include "types/marsupial.h"

class GolFileParser;

struct Unk_80003840 : Unk_80003978 {
    Unk_80003840();
    ~Unk_80003840(); // TODO: remove — auto-generated, not an override

    void vfunc2(GolFileParser* parser) asm("func_8003A530");
    void vfunc3(s32 newCount) asm("func_8003AA18");
    void vfunc4(void) asm("func_8003A9E0");
    void vfunc6(s32 index, Vec3f* out) asm("func_8003A990");
    void vfunc7(s32 index, Vec3f* out) asm("func_8003A938");
    void vfunc8(s32 index, Vec3f* out) asm("func_8003A8D4");
    void vfunc9(s32 index, u8* out) asm("func_8003A8CC");
    void vfunc10(s32 index, Vec3f* src) asm("func_8003A87C");
    void vfunc11(s32 index, Vec3f* src) asm("func_8003A820");
    void vfunc12(s32 index, Vec3f* src) asm("func_8003A7AC");
    void vfunc13(s32 index, u8* src) asm("func_8003A7A4");
};

#endif
