#ifndef CINEMA_COLOR_RAMP_H
#define CINEMA_COLOR_RAMP_H

// The vtable stays asm (INCLUDE_RODATA in cinema_color_ramp) while the destructor waits for its name: this keeps the compiler from emitting it.
#pragma interface

#include "common.h"
#include "types/cinema_element.h"

struct GolFileParser;
class CinemaScene;

// What CinemaColorRamp hands its object (GolWorldEntity::adjustColors).
struct CinemaColorRamp_Arg {
    /* 0x00 */ s32 unk0[3];
    /* 0x0C */ s32 unkC;
    /* 0x10 */ s32 unk10[3];
    /* 0x1C */ s32 unk1C;
};

// A scene element (cinema_color_ramp) that ramps three values from `start` by `rate` per second and
// hands them, with three constants, to its object (unk4) while running.
class CinemaColorRamp : public CinemaElement {
  public:
    /* 0x14 */ s32 running;
    /* 0x18 */ s32 unk18[3];  // token 0x2C
    /* 0x24 */ s32 start[3];  // token 0x2D
    /* 0x30 */ Vec3f value;
    /* 0x3C */ Vec3f rate;    // token 0x2E

    CinemaColorRamp();
    virtual ~CinemaColorRamp();  // func_80133DC0: the compiler's implicit body (only the base destructor)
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
