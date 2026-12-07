#ifndef UNK_80129D60_H
#define UNK_80129D60_H

// The vtable stays asm (INCLUDE_RODATA in tu_FB9B0) while the destructor waits for its name: this keeps the compiler from emitting it.
#pragma interface

#include "common.h"
#include "types/unk_801296E8.h"
#include "types/surface/color.h"

struct GolFileParser;
class GolMaterial;
class GolRenderDevice;
class Unk_801299F0;
class Unk_801346BC;
class Unk_8013419C;

// A fade scene element (tu_FB9B0): starting it starts a fade of the cinema player's fade pool
// in `color` with the named material, `duration` ticks long; flag 1 fades in, flag 2 out.
class Unk_80129D60 : public Unk_801296E8 {
  public:
    /* 0x14 */ Unk_801346BC* pool;
    /* 0x18 */ GolMaterial* material;
    /* 0x1C */ Unk_8013419C* fade;  // the running fade
    /* 0x20 */ ColorRGBA color;     // token 0x66
    /* 0x24 */ u32 duration;        // token 0x61
    /* 0x28 */ u8 flags;            // token 0x62: 0x63 sets 1, 0x64 sets 2

    Unk_80129D60() asm("func_80133980");
    virtual ~Unk_80129D60();  // func_801339BC: the compiler's implicit body (only the base destructor)
    virtual void vfunc2() asm("func_80133890");
    virtual void vfunc7() asm("func_80133854");

    void func_80133680(GolFileParser* parser, Unk_801299F0* player, Unk_801346BC* pool, GolRenderDevice* dev) asm("func_80133680");
    void func_80133830() asm("func_80133830");
    void func_8013391C() asm("func_8013391C");
    void func_80133958() asm("func_80133958");
};
SIZE_ASSERT(Unk_80129D60, 0x2C);

#endif
