#ifndef GOL_FONT_BASE_H
#define GOL_FONT_BASE_H

#include "common.h"
#include "types/gol_surface.h"
#include "types/surface/color.h"

class GolString;
class GolRenderDevice;

// The pen position at 0x2C: read as two aligned words, or copied as 8 unaligned bytes.
struct GolFontBase_Coords {
    /* 0x0 */ s32 x;
    /* 0x4 */ s32 y;
};

struct GolFontBase_Bytes8 {
    u8 b[8];
};

union GolFontBase_Pos {
    GolFontBase_Coords coords;
    GolFontBase_Bytes8 raw;
};

// One glyph of the font's table (sorted by character code).
struct GolFontBase_Glyph {
    /* 0x0 */ u16 unk0; // character code
    /* 0x2 */ u16 unk2; // x in the font image
    /* 0x4 */ u16 unk4; // source surface index (vfunc3)
    /* 0x6 */ u16 unk6;
    /* 0x8 */ u16 unk8;
    /* 0xA */ u16 unkA; // glyph width
};
SIZE_ASSERT(GolFontBase_Glyph, 0xC);

struct GolFontBase_DrawPos {
    /* 0x0 */ GolFontBase_Coords xy;
    /* 0x8 */ s8 flag;
};

struct GolFontBase {
    /* 0x00 */ s32 unk00;
    /* 0x04 */ u32 unk04;
    /* 0x08 */ u32 unk08;
    /* 0x0C */ u32 unk0C;
    /* 0x10 */ u32 unk10;
    /* 0x14 */ s32 unk14;
    /* 0x18 */ s32 unk18;
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ u32 unk20;
    /* 0x24 */ GolFontBase_Glyph* unk24;
    /* 0x28 */ u32 unk28;
    /* 0x2C */ GolFontBase_Pos unk2C;
    /* 0x34 */ ColorRGBA unk34;
    /* 0x38 */ ColorRGBA unk38;
    /* 0x3C */ // vptr

    GolFontBase();
    // Builds the font from the image file `name`.
    virtual void vfunc1(const char* name, GolRenderDevice* device) asm("func_80017520");
    // Creates the glyph surfaces in the device's format.
    virtual void vfunc2(GolRenderDevice* device, GolSurfaceFormat* format) = 0;
    virtual GolSurface* vfunc3(s32 idx) = 0;
    // Drawing: begin a string of numChars glyphs, select surface idx, draw a glyph, end.
    virtual void vfunc4(GolRenderDevice* device, u32 numChars) = 0;
    virtual void vfunc5(s32 idx) = 0;
    virtual void vfunc6(Rect16970* src, Rect16970* dst) = 0;
    virtual void vfunc7() = 0;
    virtual ~GolFontBase();
    virtual void vfunc9() asm("func_800198C4");

    void func_800176EC(const char* name) asm("func_800176EC");
    s32 func_800178D0(s32* ref, u8* addr, s32 pitch, s32 lowNibble) asm("func_800178D0");
    void func_800179CC(GolRenderDevice* device, GolSurfaceFormat* format) asm("func_800179CC");
    void func_80017DA8() asm("func_80017DA8");
    void func_80017F80(GolString* str, s32 maxWidth, s32 lineGap, f32 sx, f32 sy, u32* outWidth, s32* outHeight) asm("func_80017F80");
    void func_800183AC(GolString* str, GolRenderDevice* device, s32 x, s32 y, s32 maxWidth, s32 lineGap, f32 sx, f32 sy,
                       Rect16970* clip, s32 arg10, s32 align) asm("func_800183AC");
    void func_800187B0(GolString* str, GolRenderDevice* device, s32 x, s32 y, f32 width, f32 height, Rect16970* clip,
                       s32 arg8) asm("func_800187B0");
    s32 func_80018A1C(GolRenderDevice* device, Rect16970* clip, Rect16970* out) asm("func_80018A1C");
    s32 func_80018B94(u32 count, GolRenderDevice* device, s32 x, s32 y, f32 sx, f32 sy, Rect16970* clip, s32 arg8) asm("func_80018B94");
    void func_800190B8(GolString* str, GolRenderDevice* device, s32 x, s32 y, f32 sx, f32 sy, Rect16970* clip,
                       s32 arg8) asm("func_800190B8");
    void func_80019250(u8* str, GolRenderDevice* device, s32 x, s32 y, f32 sx, f32 sy, Rect16970* clip,
                       s32 arg8) asm("func_80019250");
    s32 func_80019398(u16 ch) asm("func_80019398");
    void func_80019408(u8* str, s32* width, s32* height) asm("func_80019408");
    void func_80019520(GolString* str, s32* width, s32* height) asm("func_80019520");
    s32 func_80019648(s32* ref, u8* addr, s32 pitch, s32 x) asm("func_80019648");
    s32 func_80019724(s32* ref, u8* addr, s32 pitch, s32 x) asm("func_80019724");
    void func_80019800(s32* buf, u8* addr, s32 pitch) asm("func_80019800");
    void func_80019924(s32 arg1) asm("func_80019924");
    void func_80019990(const char* name, GolRenderDevice* device, u8* color, GolString* str, s32 count) asm("func_80019990");
    void func_80019ABC(const char* name, GolRenderDevice* device, u8* color, u8* str, s32 count) asm("func_80019ABC");
    void func_80019BE8(GolRenderDevice* device, GolString* str, s32 count) asm("func_80019BE8");
    void func_80019CDC() asm("func_80019CDC");
    void func_80019D98(ColorRGBA* arg1) asm("func_80019D98");
    void func_80019DB0(ColorRGBA* arg1) asm("func_80019DB0");
    s32 func_80019DC8() asm("func_80019DC8");
    void func_80019DD4(s32 arg1) asm("func_80019DD4");
    s32 func_80019DDC() asm("func_80019DDC");
    s32 func_80019DE8() asm("func_80019DE8");
    s32 func_80019DF4() asm("func_80019DF4");
    void func_80019E00(GolFontBase_Bytes8* arg1) asm("func_80019E00");
    void func_80019E28(ColorRGBA* arg1) asm("func_80019E28");
    void func_80019E48(u16 arg1) asm("func_80019E48");
};
SIZE_ASSERT(GolFontBase, 0x40);

#endif
