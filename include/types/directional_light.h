#ifndef DIRECTIONAL_LIGHT_H
#define DIRECTIONAL_LIGHT_H

#include "common.h"
#include "types/vector.h"
#include "types/surface/color.h"

// A directional light: a colour and a unit direction, (0, 0, -1) by default. The movie's light events
// (MovieLightEvent) and the world (World) hold them; GolRenderDevice::addLight adds them to a frame.
class DirectionalLight {
  public:
    /* 0x0 */ PackedColor color;
    /* 0x4 */ Vec3f dir;

    void setDirection(Vec3f* v);
    DirectionalLight();
};
SIZE_ASSERT(DirectionalLight, 0x10);

#endif
