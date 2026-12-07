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
    void readHeader();
    void open(const char* filename);
    const char* getExtension();
    void readToSurface(GolSurface* dstSurface, s32 flipFlag, u8* transColor);
    void readToTiledSurface(TiledSurface* dstSurface, s32 flipFlag, u8* transColor);
    void readToBuffer(u8* dst);
    void decodeToSurface(u8* srcBuffer, GolSurface* dstSurface, s32 flipFlag, u8* transColor);

    void decompressTgaRle(u8* src, u8* dst);
};

#endif
