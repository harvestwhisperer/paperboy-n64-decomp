#ifndef N64_Z_BUFFER_H
#define N64_Z_BUFFER_H

#include "common.h"
#include "types/surface/gol_attached_surface.h"

class N64ZBuffer : public GolAttachedSurface {
  public:
    N64ZBuffer();
    virtual ~N64ZBuffer();

    void free();
    void allocate(s32 unused, GolSurface* src);
    static void setHeapId(s32 val);
};

#endif
