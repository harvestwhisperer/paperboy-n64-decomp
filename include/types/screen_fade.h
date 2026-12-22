#ifndef SCREEN_FADE_H
#define SCREEN_FADE_H

#include "common.h"
#include "types/surface/color.h"

class GolMaterial;
class GolRenderDevice;
struct GolCameraBase;

// ScreenFade::flags bits.
#define SCREENFADE_ACTIVE 0x1
#define SCREENFADE_IN 0x2
#define SCREENFADE_DONE 0x4     // no time left: stops on the next update

// A screen fade (screen_fade; seg3's fade pool ScreenFadePool holds them): a quad over the camera's
// viewport (or the whole screen) in `color` with `material`, whose alpha runs from opaque to
// clear over `duration` ticks (from clear to opaque with flag 2). Flag 1: running; flag 4: done
// (cleared on the next update).
class ScreenFade {
  public:
    /* 0x00 */ GolMaterial* material;
    /* 0x04 */ GolCameraBase* camera;
    /* 0x08 */ ColorRGBA color;
    /* 0x0C */ u32 remaining;
    /* 0x10 */ u32 duration;
    /* 0x14 */ u8 flags;

    ScreenFade();
    ~ScreenFade();

    void draw(GolRenderDevice* dev);
    void update(u32 dt);
    void stop();
    void start(u32 duration, s32 fadeIn, GolMaterial* material, GolCameraBase* camera);
    void init();
    void release();
};
SIZE_ASSERT(ScreenFade, 0x18);

#endif
