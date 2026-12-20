#ifndef CINEMA_FADE_H
#define CINEMA_FADE_H

#include "common.h"
#include "types/cinema_element.h"
#include "types/surface/color.h"

struct GolFileParser;
class GolMaterial;
class GolRenderDevice;
class CinemaScene;
class ScreenFadePool;
class ScreenFade;

// CinemaFade::flags bits.
#define CINEFADE_IN 0x1
#define CINEFADE_OUT 0x2

// A fade scene element (cinema_fade): starting it starts a fade of the cinema player's fade pool
// in `color` with the named material, `duration` ticks long; flag 1 fades in, flag 2 out.
class CinemaFade : public CinemaElement {
  public:
    /* 0x14 */ ScreenFadePool* pool;
    /* 0x18 */ GolMaterial* material;
    /* 0x1C */ ScreenFade* fade;  // the running fade
    /* 0x20 */ ColorRGBA color;     // token 0x66
    /* 0x24 */ u32 duration;        // token 0x61
    /* 0x28 */ u8 flags;            // CINEFADE_*

    CinemaFade();
    virtual void begin();
    virtual void stop();

    void parseFade(GolFileParser* parser, CinemaScene* player, ScreenFadePool* pool, GolRenderDevice* dev);
    void pollFade();
    void resetFade();
    void initFade();
};
SIZE_ASSERT(CinemaFade, 0x2C);

#endif
