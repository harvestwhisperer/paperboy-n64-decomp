#ifndef TYPES_RENDER_DRAW_STATE_H
#define TYPES_RENDER_DRAW_STATE_H

#include "common.h"
extern "C" {
#include "PR/sched.h"
}
#include "types/gol_surface.h"
#include "types/render/gol_render_device.h"

class GameComponent;
class GameSessionBase;
class GolDirEntry;
class GolFileSource;
class Unk_8000C74C;
class GolApp;
class GolPlatform;
class N64Platform;
class N64App;
class GolDrawState;
class GolCommonDrawState;
class N64FrameBuffer;
class N64DrawState;
class MusSong_Base;
class MusSong;
class MusicBank;
class MusMusicBank;
class AudioDriver;
class MusAudioDriver;
class GameMusic;

// GolDrawState::flags bits.
#define DRAWSTATE_OPEN 0x1
#define DRAWSTATE_SUSPENDED 0x2
#define DRAWSTATE_INTERLACED 0x4
#define DRAWSTATE_ANTI_ALIAS 0x8
#define DRAWSTATE_PAL 0x10
#define DRAWSTATE_GAMMA 0x20
#define DRAWSTATE_GAMMA_DITHER 0x40
#define DRAWSTATE_DITHER_FILTER 0x80
#define DRAWSTATE_DIVOT 0x100
#define DRAWSTATE_200 0x200
#define DRAWSTATE_400 0x400
#define DRAWSTATE_ZBUFFER 0x1000
#define DRAWSTATE_2000 0x2000
#define DRAWSTATE_10000 0x10000
#define DRAWSTATE_40000 0x40000
#define DRAWSTATE_80000 0x80000
#define DRAWSTATE_MPAL 0x100000

class GolDrawState {
  public:
    /* 0x00 */ s32 width;
    /* 0x04 */ s32 height;
    /* 0x08 */ s32 depth;
    /* 0x0C */ s32 flags;
    /* 0x10 */ GolDisplaySurface* surface;
    /* 0x14 */ // vtable

    GolDrawState();
    virtual s32 applyVideoMode() = 0;
    virtual ~GolDrawState();
    virtual void enableDitherFilter();
    virtual void disableDitherFilter();
    virtual s32 resetMode(s32, s32, s32, s32);
    virtual void close();
    virtual void swapBuffers();
    virtual void suspend();
    virtual s32 setMode(s32, s32, s32, s32);

    s32 func_80016AB8() asm("func_80016AB8");
    s32 func_80016AC8() asm("func_80016AC8");
    s32 func_80016AD8() asm("func_80016AD8");
    s32 func_80016AE8() asm("func_80016AE8");
    s32 func_80016AF4() asm("func_80016AF4");
    s32 func_80016B00() asm("func_80016B00");
    s32 isDivotOn();
    s32 isDitherFilter();
    s32 isGammaDither();
    s32 isGammaOn();
    s32 isPal();
    s32 isAntiAliased();
    s32 isInterlaced();
    s32 isSuspended();
    s32 isOpen();
    s32 getDepth();
    s32 getHeight();
    s32 getWidth();
    GolDisplaySurface* getSurface();
};

class GolCommonDrawState : public GolDrawState {
  public:
    /* 0x18 */ GolRenderDevice* devices;
    /* 0x1C */ GolRenderDevice* currentDevice;

    GolCommonDrawState();
    virtual s32 resetMode(s32, s32, s32, s32);
    virtual void close();
    virtual void suspend();
    virtual s32 setMode(s32, s32, s32, s32);
    virtual s32 startRenderContext() = 0;
    virtual s32 vfunc11() asm("func_80010A00");
    virtual s32 vfunc12() asm("func_80010A08");
    virtual s32 vfunc13() asm("func_800109F8");
    virtual s32 vfunc14() asm("func_800109F0");
    virtual s32 vfunc15() asm("func_800109E8");
    virtual s32 vfunc16() asm("func_800109E0");
    virtual s32 vfunc17() asm("func_800109D8");
    virtual s32 vfunc18() asm("func_800109D0");
    virtual s32 vfunc19() asm("func_800109C8");
    virtual s32 vfunc20() asm("func_800109C0");
    virtual s32 vfunc21() asm("func_800109B8");
    virtual s32 vfunc22() asm("func_800109B0");
    virtual s32 vfunc23() asm("func_800109A8");
    virtual s32 vfunc24() asm("func_800109A0");
    virtual s32 vfunc25() asm("func_80010988");
    virtual s32 vfunc26() asm("func_80010970");
    virtual s32 vfunc27() asm("func_80010980");
    virtual s32 vfunc28() asm("func_80010998");
    virtual s32 vfunc29() asm("func_80010990");
    virtual s32 vfunc30() asm("func_80010978");
    virtual s32 vfunc31() asm("func_80010C6C");
    virtual s32 vfunc32() asm("func_80010C64");
    virtual s32 vfunc33() asm("func_80010C5C");

    void removeDevice(GolRenderDevice* node);
    void addDevice(GolRenderDevice* node);
    GolRenderDevice* getCurrentDevice();
};

// The frame buffer: a double-buffered display surface. Its own pixels are the front buffer; lock
// hands out the back one, swapBuffers exchanges them.
class N64FrameBuffer : public GolDisplaySurface {
  public:
    /* 0x38 */ u8* backBuffer;
    /* 0x3C */ s32 pad3C; // garbage / unused tail

    N64FrameBuffer();
    virtual ~N64FrameBuffer();

    virtual void lock(u8** outAddr, s32* outPitch, s32 mode);
    virtual void swapBuffers(s32 arg);
    virtual void copyFrontToBack(void* ctx, s16 w, s16 h, s32 bpp);
    virtual void allocate(GolDrawState* owner, s32 w, s32 h, u32 bpp);
    virtual void release();

    void fillBuffers(u32 color);
};

class N64DrawState : public GolCommonDrawState {
  public:
    /* 0x20 */ OSSched scheduler;
    /* 0x2A8 */ N64FrameBuffer frameBuffer;
    /* 0x2E8 */ N64RenderContext renderContext;
    /* 0xD038 */ s32 schedulerCreated;
    /* 0xD03C */ s32 unblankOnSwap;

    N64DrawState();
    virtual s32 applyVideoMode();
    virtual ~N64DrawState();
    virtual void enableDitherFilter();
    virtual void disableDitherFilter();
    virtual s32 startRenderContext();

    void applyViFeatures();
    void clearUnblankOnSwap();
    s32 isUnblankOnSwap();
    OSSched* getScheduler();
    OSMesgQueue* getSchedulerCmdQueue();
};

#endif
