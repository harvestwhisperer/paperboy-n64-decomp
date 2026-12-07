#ifndef UNK_800B5308_H
#define UNK_800B5308_H

#include "common.h"
#include "types/unk_800B4B20.h"

// tu_9BBD0's Unk_800B4B20 (one instance D_80127660, constructor __12Unk_800B5308): a free-flying
// camera driver: slot 60 integrates the steering values (0x19C..0x1BC) into the camera's
// position and orientation, slots 63..78 set the four rates to 0 or ±unk1BC.
class Unk_800B5308 : public Unk_800B4B20 {
  public:
    Unk_800B5308() asm("__12Unk_800B5308");
    virtual ~Unk_800B5308();
    void vfunc60(s32 dt, s32 selected) asm("func_800D37F0");
    void vfunc61(s32 a, f32 b, f32 c, s32 d) asm("func_800D3F48");
    void vfunc63() asm("func_800D4070");
    void vfunc64() asm("func_800D4068");
    void vfunc65() asm("func_800D4058");
    void vfunc66() asm("func_800D4050");
    void vfunc67() asm("func_800D4044");
    void vfunc68() asm("func_800D403C");
    void vfunc69() asm("func_800D402C");
    void vfunc70() asm("func_800D4024");
    void vfunc71() asm("func_800D4018");
    void vfunc72() asm("func_800D4010");
    void vfunc73() asm("func_800D4000");
    void vfunc74() asm("func_800D3FF8");
    void vfunc75() asm("func_800D3FEC");
    void vfunc76() asm("func_800D3FE4");
    void vfunc77() asm("func_800D3FD4");
    void vfunc78() asm("func_800D3FCC");
};
SIZE_ASSERT(Unk_800B5308, 0x1E0);

#endif
