#ifndef BETTONG_H
#define BETTONG_H

#include "types/marsupial.h"

class GolFileParser;

struct Unk_80002B30 : Unk_80003978 {
    Unk_80002B30();
    ~Unk_80002B30(); // TODO: remove — auto-generated, not an override

    void vfunc2(GolFileParser* parser) asm("func_8002E2A0");
    void vfunc3(s32 newCount) asm("func_8002E728");
    void vfunc4(void) asm("func_8002E6F0");
    void vfunc6(s32 index, Vec3f* out) asm("func_8002E6A0");
    void vfunc7(s32 index, Vec3f* out) asm("func_8002E648");
    void vfunc8(s32 index, Vec3f* out) asm("func_8002E638");
    void vfunc9(s32 index, u8* out) asm("func_8002E5F0");
    void vfunc10(s32 index, Vec3f* src) asm("func_8002E5A0");
    void vfunc11(s32 index, Vec3f* src) asm("func_8002E544");
    void vfunc12(s32 index, Vec3f* src) asm("func_8002E53C");
    void vfunc13(s32 index, u8* src) asm("func_8002E4F4");
};

#endif
