#ifndef GOL_SURFACE_H
#define GOL_SURFACE_H

#include "common.h"
#include "types/gol_surface_format.h"
#include "types/surface/color.h"

class GolSurface;
class GolDrawState;

class GolPaletteBase {
  public:
    virtual void getEntries(u8* dst, s32 start, u32 num) = 0;
    virtual void setEntries(ColorRGBA* colors, s32 start, u32 num) = 0;
    virtual void getEntry(u8* dst, s32 index) = 0;
    virtual void copyFrom(GolPaletteBase* src) = 0;
    virtual s32 findColor(u8* color) = 0;
    virtual s32 getFirstFree() = 0;
    virtual u32 getFreeCount() = 0;
    virtual u32 getCount() = 0;
};

struct GolRect {
    /* 0x00 */ s32 left;
    /* 0x04 */ s32 top;
    /* 0x08 */ s32 right;
    /* 0x0C */ s32 bottom;
};

// GolSurface::surfaceFlags and backFlags bits.
#define SURFACE_ALLOCATED 0x1
#define SURFACE_LOCKED 0x2
#define SURFACE_4 0x4
#define SURFACE_LOCKED_READ 0x8
#define SURFACE_LOCKED_WRITE 0x10

// GolSurface::lock modes.
#define LOCK_READ 0x1
#define LOCK_WRITE 0x2

class GolSurface {
  public:
    /* 0x00 */ GolSurfaceFormat hdr;
    /* 0x18 */ u8* pixels;
    /* 0x1C */ u8* backPixels;
    /* 0x20 */ u16 pitch;
    /* 0x22 */ u16 surfaceFlags;
    /* 0x24 */ u16 backFlags;
    /* 0x26 */ u16 width;
    /* 0x28 */ u16 height;
    /* 0x2A */ u8 pad2A[2];
    /* 0x2C */ // vptr (SN places it after data)

    GolSurface();

    // slot 1 = dtor
    virtual ~GolSurface();
    // slot 2 — lock pixels
    virtual void lock(u8** outAddr, s32* outPitch, s32 mode);
    // slot 3 — unlock
    virtual void unlock();
    // slot 4 — lock the back pixels
    virtual void lockBack(u8** outAddr, s32* outPitch, s32 mode);
    // slot 5 — unlock the back pixels
    virtual void unlockBack();
    // slot 6 — empty stub (a display surface swaps its buffers)
    virtual void swapBuffers(s32 arg);
    // slot 7 — empty stub
    virtual void vfunc7() asm("func_80016468");
    // slot 8 — palette getter, base returns NULL
    virtual GolPaletteBase* getPalette();
    // slot 9 — fill
    virtual void fill(u32 fillVal);
    // slot 10 — blit-with-rect
    virtual void blit(s32 a, s32 b, GolSurface* src, GolRect* clip);
    // slot 11 — raw blit with addr/pitch
    virtual void blitRaw(s32 a, s32 b, u8* addr, s32 pitch, GolRect* clip);
    // slot 12 — empty stub
    virtual void vfunc12() asm("func_80016458");
    // slot 13 — empty stub; signature from the subclass's buffer-init override
    virtual void copyFrontToBack(void* ctx, s16 w, s16 h, s32 bpp);

    u16 getNumColumns();
    u16 getWidth();
    u16 getNumRows();
    u16 getHeight();
    u16 getBitDepth();
    void copyFormat(GolSurface* dst);
    s32 func_8001679C() asm("func_8001679C");
    s32 isAllocated();
    s32 isLocked();
    s32 isBackLocked();
    s32 isPaletted();
    s32 hasAlpha();
    s32 hasIntensity();
    s32 getRedBits();
    s32 getGreenBits();
    s32 getBlueBits();
    s32 getAlphaBits();
    s32 getIntensityBits();
    s32 getPaletteBits();
    s32 getRedShift();
    s32 getGreenShift();
    s32 getBlueShift();
    s32 getAlphaShift();
    s32 getIntensityShift();
    s32 getPaletteShift();
    s32 getRedMask();
    s32 getGreenMask();
    s32 getBlueMask();
    s32 getAlphaMask();
    s32 getIntensityMask();
    u16 getPaletteMask();
    s32 packColor(const u8* rgba);
};

// The surface a GolDrawState shows (GolDrawState::surface): allocate opens it at that draw
// state's size and depth, release closes it.
class GolDisplaySurface : public GolSurface {
  public:
    /* 0x30 */ GolDrawState* drawState;
    /* 0x34 */ s32 unk34;

    GolDisplaySurface();
    virtual ~GolDisplaySurface();
    virtual void allocate(GolDrawState* owner, s32 w, s32 h, u32 bpp);
    virtual void release();

    s32 func_80016C58() asm("func_80016C58");
    s32 func_80016C64() asm("func_80016C64");
    GolDrawState* getDrawState();
};

#endif // GOL_SURFACE_H
