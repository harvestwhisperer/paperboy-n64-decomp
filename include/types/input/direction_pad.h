#ifndef DIRECTION_PAD_H
#define DIRECTION_PAD_H

#include "common.h"
#include "types/input/controller_device.h"

// Places DirectionPad's vptr before its data: an InputDevice listener's button events.
class DirectionPad_Base {
  public:
    /* 0x00 */ // vtable

    virtual s32 onPressed(InputDevice* dev, s32 code, s32 userData) = 0;
    virtual s32 onReleased(InputDevice* dev, s32 code, s32 userData) = 0;
    virtual s32 onRepeat(InputDevice* dev, s32 code, s32 userData) = 0;
};

// An InputDevice listener that turns four direction buttons (up/right/down/left in `codes`)
// into one of eight directions (1 = codes[0], odd = one button, even = two adjacent), and
// reports direction changes to the device's handler as 0x5<id><dir> codes. Releases settle
// after 50 time units (DirectionPad_Tick).
class DirectionPad : public DirectionPad_Base {
  public:
    /* 0x04 */ s32 active;
    /* 0x08 */ s32 codes[4];
    /* 0x18 */ s32 direction;
    /* 0x1C */ s32 id;
    /* 0x20 */ u32 settleTime;

    s32 onPressed(InputDevice* dev, s32 code, s32 userData);
    s32 onReleased(InputDevice* dev, s32 code, s32 userData);
    s32 onRepeat(InputDevice* dev, s32 code, s32 userData);
    virtual ~DirectionPad();
#if defined(VERSION_PAL)
#else
    virtual void vfunc5() CXX_LABEL("drawImageRegion__18N64OffscreenDevicePvfllllllll",
                                     "_ZN18N64OffscreenDevice15drawImageRegionEPvfllllllll");
#endif

    DirectionPad();
    s32 getHeldDirection(InputDevice* dev);
    s32 getCodeDirection(InputDevice* dev, s32 code);
    s32 wrapIndex(s32 index);
    s32 shutdown();
    void bind(s32 id, s32 code0, s32 code1, s32 code2, s32 code3);
    void init();
    s32 getDirection();
    s32 isActive();

    s32 tick(s32 timestamp, InputDevice* dev);
    s32 onKeyRepeat(s32 timestamp, InputDevice* dev);
};
SIZE_ASSERT(DirectionPad, 0x24);

#endif
