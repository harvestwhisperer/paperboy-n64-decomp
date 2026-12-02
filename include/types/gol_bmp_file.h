#ifndef GOL_BMP_FILE_H
#define GOL_BMP_FILE_H

#include "types/gol_img_file.h"

struct GolSurface;
class GolPaletteBase;
struct TiledSurface;

#pragma pack(push, 1)

// A .bmp file header ('BM' signature) that GolBmpFile::vfunc1 reads into a stack buffer.
struct BmpHeader {
    /* 0x00 */ u16 sig;
    /* 0x02 */ u16 pad;
    /* 0x04 */ u32 fileSize;
    /* 0x08 */ u16 reserved1;
    /* 0x0A */ u16 reserved2;
    /* 0x0C */ u32 dataOffset;
    /* 0x10 */ u8 fileHdr[16];
    /* 0x20 */ u8 dibHdr[0x40];
};

#pragma pack(pop)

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
