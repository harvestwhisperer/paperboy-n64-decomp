#ifndef UNK_80003A08_H
#define UNK_80003A08_H

#include "common.h"
#include "types/surface/gol_attached_surface.h"

class Unk_80003A08 : public GolAttachedSurface {
  public:
    Unk_80003A08();
    virtual ~Unk_80003A08();

    void func_8003B2B0() asm("func_8003B2B0");
    void func_8003B2FC(s32 unused, GolSurface* src) asm("func_8003B2FC");
    static void func_8003B3A0(s32 val) asm("func_8003B3A0");
};

#endif
