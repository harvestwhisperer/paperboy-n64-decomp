#ifndef GOL_IMG_FILE_H
#define GOL_IMG_FILE_H

#include "common.h"
#include "types/gol_stream.h"
#include "types/gol_surface_format.h"
#include "types/surface/color.h"

struct GolSurface;
class GolPaletteBase;
struct TiledSurface;

struct GolImgFile {
    /* 0x000 */ u32 unk0;
    /* 0x004 */ u32 unk4;
    /* 0x008 */ u32 unk8;
    /* 0x00C */ ColorRGBA* unkC;
    /* 0x010 */ Unk_80000AE0 file;
    /* 0x040 */ u32 unk40;
    /* 0x044 */ u32 unk44;
    /* 0x048 */ u32 unk48;
    /* 0x04C */ GolSurfaceFormat pixelFormat;
    /* 0x064 */ s32 unk64;
    /* 0x068 */ u32 unk68;
    /* 0x06C */ u32 unk6C;
    /* 0x070 */ s32 unk70;
    /* 0x074 */ s32 unk74;
    /* 0x078 */ s32 unk78;
    /* 0x07C */ s32 unk7C;
    /* 0x080 */ s32 unk80;
    /* 0x084 */ s32 unk84;
    /* 0x088 */ s32 unk88;
    /* 0x08C */ s32 unk8C;
    /* 0x090 */ s32 unk90;
    /* 0x094 */ s32 unk94;
    /* 0x098 */ u8 unk98;
    /* 0x099 */ u8 unk99;
    /* 0x09A */ u8 unk9A;
    /* 0x09B */ u8 unk9B;
    /* 0x09C */ u8 unk9C;
    /* 0x09D */ u8 unk9D;
    /* 0x09E */ u8 unk9E;
    /* 0x09F */ u8 unk9F;
    /* 0x0A0 */ u32 unkA0;
    /* 0x0A4 */ ColorRGBA palette[256];
    /* 0x4A4 */ u8 unk4A4[0x100];
    /* 0x5A4 */ s32 unk5A4;
    /* 0x5A8 */ s32 unk5A8;
    /* 0x5AC */ // vtable

    GolImgFile();
    virtual void vfunc1() asm("func_8001E1B8");
    virtual ~GolImgFile();
    virtual void vfunc3(const char* filename) asm("func_8001E764");
    virtual void vfunc4() asm("func_8001E724");
    virtual const char* vfunc5() asm("func_8001E1D0");
    virtual void vfunc6(GolSurface* dstSurface, s32 flipFlag, u8* transColor) asm("func_8001E1C8");
    virtual void vfunc7(TiledSurface* dstSurface, s32 flipFlag, u8* transColor) asm("func_8001E1C0");
    virtual void vfunc8(u8* dst) asm("func_8001E1B0");
    virtual void vfunc9(u8* srcBuffer, GolSurface* dstSurface, s32 flipFlag, u8* transColor) asm("func_8001E1A8");

    void func_8001B230(GolPaletteBase* palette, u8* transColor) asm("func_8001B230");
    s32 func_8001B5C8(ColorRGBA* color) asm("func_8001B5C8");
    void func_8001B794(GolSurfaceFormat* dstPf, u8* transColor) asm("func_8001B794");
    void func_8001BAE0(u8* src, u8* dst, GolSurfaceFormat* dstPf) asm("func_8001BAE0");
    void func_8001BD54(u8* src, u8* dst) asm("func_8001BD54");
    void func_8001BF54(u8* src, u16* dst) asm("func_8001BF54");
    void func_8001C158(u8* src, u8* dst) asm("func_8001C158");
    void func_8001C3AC(u8* src, u32* dst) asm("func_8001C3AC");
    void func_8001C5B0(u8* src, u8* dst) asm("func_8001C5B0");
    void func_8001C8E4(u8* src, u16* dst) asm("func_8001C8E4");
    void func_8001CC1C(u8* src, u8* dst) asm("func_8001CC1C");
    void func_8001D040(u8* src, u32* dst) asm("func_8001D040");
    void func_8001D378(u8* src, u8* dst) asm("func_8001D378");
    void func_8001D500(u8* buf, s32 scaleX, s32 dstWidth, s32 bitDepth) asm("func_8001D500");
    void func_8001D738(u8* src1, u8* src2, u16* dst) asm("func_8001D738");
    void func_8001DCFC(u8* src1, u8* src2, u8* dst) asm("func_8001DCFC");
    void func_8001DD90(u8* src, u8* dst, u32 dstWidth, u32 dstHeight, s32 dstStride, GolSurfaceFormat* dstPf, s32 unused, u8* transColor) asm("func_8001DD90");
    void func_8001DEC0(u8* src, u8* dst, u32 dstWidth, u32 dstHeight, s32 dstStride, GolSurfaceFormat* dstPf, GolPaletteBase* palette, s32 flipVertical, u8* transColor) asm("func_8001DEC0");
    void func_8001E0BC(GolSurfaceFormat* pf, u32 width, u32 height, u32 arg4, u8* palette, s32 paletteCount) asm("func_8001E0BC");
    void func_8001E1DC(u8* src, u32* dst) asm("func_8001E1DC");
    void func_8001E320(u8* src, u16* dst) asm("func_8001E320");
    void func_8001E464(u8* src, u8* dst) asm("func_8001E464");
    void func_8001E5A4(u8* src, u8* dst) asm("func_8001E5A4");
    void func_8001E5E0(u8* src, u8* dst) asm("func_8001E5E0");
    void func_8001E65C(u8* src, u8* dst) asm("func_8001E65C");
    void func_8001E6C0(u8* src, u8* dst) asm("func_8001E6C0");
    void func_8001E94C() asm("func_8001E94C");
    void func_8001E954() asm("func_8001E954");
    void func_8001E960() asm("func_8001E960");
    void func_8001E968() asm("func_8001E968");
    s32 func_8001E974() asm("func_8001E974");
    void func_8001E98C(u8* src) asm("func_8001E98C");
    void func_8001E9A4(u8* src) asm("func_8001E9A4");
    u8* func_8001EA40() asm("func_8001EA40");
    u16 func_8001EA48() asm("func_8001EA48");
    u32 func_8001EA54() asm("func_8001EA54");
    u32 func_8001EA60() asm("func_8001EA60");
    u32 func_8001EA6C() asm("func_8001EA6C");
    u32 func_8001EA78() asm("func_8001EA78");
    u32 func_8001EA84() asm("func_8001EA84");
    s32 func_8001EA90() asm("func_8001EA90");
    s32 func_8001EAAC() asm("func_8001EAAC");
    s32 func_8001EAC8() asm("func_8001EAC8");
    s32 func_8001EAE4() asm("func_8001EAE4");
    s32 func_8001EB00() asm("func_8001EB00");
    s32 func_8001EB1C() asm("func_8001EB1C");
    s32 func_8001EB38() asm("func_8001EB38");
    s32 func_8001EB44() asm("func_8001EB44");
    s32 func_8001EB50() asm("func_8001EB50");
    u16 func_8001EB5C() asm("func_8001EB5C");
    void func_8001EB68(GolSurfaceFormat* out) asm("func_8001EB68");
    s32 func_8001EBA0() asm("func_8001EBA0");
    s32 func_8001EBAC() asm("func_8001EBAC");
    s32 func_8001EBB8() asm("func_8001EBB8");
    s32 func_8001EBC4() asm("func_8001EBC4");
};

#endif
