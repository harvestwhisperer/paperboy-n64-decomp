#ifndef GOL_BMP_FILE_H
#define GOL_BMP_FILE_H

#include "types/gol_img_file.h"

struct GolSurface;
class GolPaletteBase;
struct TiledSurface;

struct GolBmpFile : public GolImgFile {
    /* 0x5B0 */ char pathBuf[0x40];
    /* 0x5F0 */ u8 unk5F0[0x300];
    /* 0x8F0 */ u8 unk8F0[0x5DC];
    /* 0xECC */ s32 unkECC;
    /* 0xED0 */ s32 unkED0;
    /* 0xED4 */ s32 unkED4;

    GolBmpFile();
    void vfunc1() asm("func_80011880");
    void vfunc3(const char* filename) asm("func_8001393C");
    const char* vfunc5() asm("func_80013A60");
    void vfunc6(GolSurface* dstSurface, s32 flipFlag, u8* transColor) asm("func_80012384");
    void vfunc7(TiledSurface* dstSurface, s32 flipFlag, u8* transColor) asm("func_80012F8C");
    void vfunc8(u8* dst) asm("func_80012CE8");
    void vfunc9(u8* srcBuffer, GolSurface* dstSurface, s32 flipFlag, u8* transColor) asm("func_80012954");
};

#endif
