#ifndef UNK_800034F8_H
#define UNK_800034F8_H

#include "common.h"
#include "types/unk_800023D0.h"
#include "types/unk_800037A8.h"

// The texture table with its own textures (Unk_800037A8: a GolTexture with a palette). tu_3A620.
class Unk_800034F8 : public Unk_800023D0 {
  public:
    /* 0x1C */ Unk_800037A8* textures;

    Unk_800034F8();
    virtual ~Unk_800034F8();
    virtual void vfunc3() asm("func_80039AA0");
    virtual void vfunc4() asm("func_80039B50");
    virtual void vfunc5() asm("func_80039B34");
    virtual void vfunc6() asm("func_80039BD8");
    virtual void vfunc7(s32 idx, GolSurfaceFormat* format, s32 width, s32 height) asm("func_80039A20");
    virtual GolTexture* vfunc11(s32 idx) asm("func_80039A74");
};
SIZE_ASSERT(Unk_800034F8, 0x20);

#endif
