#ifndef GOL_BMP_FILE_H
#define GOL_BMP_FILE_H

#include "types/gol_img_file.h"

struct GolSurface;
class GolPaletteBase;
struct TiledSurface;

#pragma pack(push, 1)

// A .bmp file header ('BM' signature) that GolBmpFile::readHeader reads into a stack buffer.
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
    /* 0x5F0 */ u8 paletteBuf[0x300];
    /* 0x8F0 */ u8 blockBuffer[0x5DC];
    /* 0xECC */ s32 dataOffset;
    /* 0xED0 */ s32 imageSize;
    /* 0xED4 */ s32 compression;

    GolBmpFile();
    void readHeader();
    void open(const char* filename);
    const char* getExtension();
    void readToSurface(GolSurface* dstSurface, s32 flipFlag, u8* transColor);
    void readToTiledSurface(TiledSurface* dstSurface, s32 flipFlag, u8* transColor);
    void readToBuffer(u8* dst);
    void decodeToSurface(u8* srcBuffer, GolSurface* dstSurface, s32 flipFlag, u8* transColor);
};

#endif
