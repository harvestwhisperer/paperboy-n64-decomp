#ifndef SURFACE_GOL_ATTACHED_SURFACE_H
#define SURFACE_GOL_ATTACHED_SURFACE_H

#include "common.h"
#include "types/gol_surface.h"

class GolAttachedSurface : public GolSurface {
  public:
    /* 0x30 */ GolSurface* attachedTo;

    GolAttachedSurface();
};

#endif
