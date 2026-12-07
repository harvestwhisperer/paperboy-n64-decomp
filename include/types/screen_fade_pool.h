#ifndef SCREEN_FADE_POOL_H
#define SCREEN_FADE_POOL_H

#include "common.h"

class ScreenFade;
class GolMaterial;
class GolRenderDevice;
struct GolCameraBase;

// seg3's fade pool (screen_fade_pool): the cinema player (cinema_scene) owns one, sizes it, updates and draws
// it; CinemaFade elements start and stop its fades (ScreenFade).
class ScreenFadePool {
  public:
    /* 0x00 */ ScreenFade* fades;  // new[]
    /* 0x04 */ u32 count;

    ScreenFadePool();
    ~ScreenFadePool();  // func_80134678

    void init(s32 count);
    void stopAll();
    void draw(GolRenderDevice* dev);
    void update(s32 dt);
    s32 isRunning();
    void stopFade(ScreenFade* fade);
    ScreenFade* startFade(u32 duration, s32 fadeIn, GolMaterial* material, GolCameraBase* camera);
    void release();
};
SIZE_ASSERT(ScreenFadePool, 0x8);

#endif
