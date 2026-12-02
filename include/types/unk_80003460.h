#ifndef WOMBAT_H
#define WOMBAT_H

#include "types/marsupial.h"

class GolFileParser;

struct Unk_80003460 : Unk_80003978 {
    Unk_80003460();
    ~Unk_80003460(); // TODO: remove — auto-generated, not an override

    void vfunc2(GolFileParser* parser) asm("func_800394B0");
    void vfunc3(s32 newCount) asm("func_800398EC");
    void vfunc4(void) asm("func_8003998C");
    void vfunc6(s32 index, Vec3f* out) asm("func_8003989C");
    void vfunc7(s32 index, Vec3f* out) asm("func_80039844");
    void vfunc8(s32 index, Vec3f* out) asm("func_80039834");
    void vfunc9(s32 index, u8* out) asm("func_800397EC");
    void vfunc10(s32 index, Vec3f* src) asm("func_8003979C");
    void vfunc11(s32 index, Vec3f* src) asm("func_80039740");
    void vfunc12(s32 index, Vec3f* src) asm("func_80039738");
    void vfunc13(s32 index, u8* src) asm("func_800396F0");
};

#endif
