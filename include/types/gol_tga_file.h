#ifndef GOL_TGA_FILE_H
#define GOL_TGA_FILE_H

#include "types/gol_img_file.h"

struct GolSurface;
struct TiledSurface;

struct GolTgaFile : public GolImgFile {
    /* 0x5B0 */ s32 idLength;
    /* 0x5B4 */ s32 colorMapType;
    /* 0x5B8 */ s32 imageType;
    /* 0x5BC */ s32 colorMapStart;
    /* 0x5C0 */ s32 colorMapLength;
    /* 0x5C4 */ s32 colorMapBitDepth;
    /* 0x5C8 */ s32 xOrigin;
    /* 0x5CC */ s32 yOrigin;
    /* 0x5D0 */ s32 imageDescriptor;
    /* 0x5D4 */ s32 dataOffset;
    /* 0x5D8 */ s32 dataSize;

    GolTgaFile();
    void vfunc1() asm("func_80027110");
    void vfunc3(const char* filename) asm("func_8002820C");
    const char* vfunc5() asm("func_80028308");
    void vfunc6(GolSurface* dstSurface, s32 flipFlag, u8* transColor) asm("func_800275FC");
    void vfunc7(TiledSurface* dstSurface, s32 flipFlag, u8* transColor) asm("func_80027AF8");
    void vfunc8(u8* dst) asm("func_8002835C");
    void vfunc9(u8* srcBuffer, GolSurface* dstSurface, s32 flipFlag, u8* transColor) asm("func_80028354");

    void decompressTgaRle(u8* src, u8* dst);
};

#endif
