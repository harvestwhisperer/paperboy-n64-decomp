#ifndef CINEMA_COLOR_RAMP_H
#define CINEMA_COLOR_RAMP_H

#include "common.h"
#include "types/cinema_element.h"

struct GolFileParser;
class CinemaScene;

// A scene element (cinema_color_ramp) that ramps three values from `start` by `rate` per second and
// adds them, after three shifts, to its object's (`model`) colours while running.
class CinemaColorRamp : public CinemaElement {
  public:
    /* 0x14 */ s32 running;
    /* 0x18 */ s32 shift[3];  // token 0x2C
    /* 0x24 */ s32 start[3];  // token 0x2D
    /* 0x30 */ Vec3f value;
    /* 0x3C */ Vec3f rate;    // token 0x2E

    CinemaColorRamp();
    virtual void begin();
    virtual void attachModel(GolWorldEntity* entity);
    virtual void stop();

    void apply();
    void update(f32 dt);
    void resetRamp();
    void parseRamp(GolFileParser* parser, CinemaScene* player);
    void initRamp();
};
SIZE_ASSERT(CinemaColorRamp, 0x48);

#endif
