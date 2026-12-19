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
    /* 0x000 */ u32 headColorCount;
    /* 0x004 */ u32 tailColorCount;
    /* 0x008 */ u32 dstColorCount;
    /* 0x00C */ ColorRGBA* dstColors;
    /* 0x010 */ GolFile file;
    /* 0x040 */ u32 width;
    /* 0x044 */ u32 height;
    /* 0x048 */ u32 stride;
    /* 0x04C */ GolSurfaceFormat pixelFormat;
    /* 0x064 */ s32 unk64;
    /* 0x068 */ u32 paletteCount;
    /* 0x06C */ u32 byteSteps;
    /* 0x070 */ s32 opaqueAlpha;
    /* 0x074 */ s32 srcRedShift;
    /* 0x078 */ s32 srcGreenShift;
    /* 0x07C */ s32 srcBlueShift;
    /* 0x080 */ s32 srcAlphaShift;
    /* 0x084 */ s32 dstRedShift;
    /* 0x088 */ s32 dstGreenShift;
    /* 0x08C */ s32 dstBlueShift;
    /* 0x090 */ s32 dstAlphaShift;
    /* 0x094 */ s32 hasColorKey;
    /* 0x098 */ ColorRGBA keyColor; // the transparent colour, at the source's depth
    /* 0x09C */ ColorRGBA keyReplaceColor;
    /* 0x0A0 */ u32 keyReplacePixel;
    /* 0x0A4 */ ColorRGBA palette[256];
    /* 0x4A4 */ u8 indexMap[0x100];
    /* 0x5A4 */ s32 unk5A4;
    /* 0x5A8 */ s32 remapBlack;
    /* 0x5AC */ // vtable

    GolImgFile();
    virtual void readHeader();
    virtual ~GolImgFile();
    virtual void open(const char* filename);
    virtual void close();
    virtual const char* getExtension();
    virtual void readToSurface(GolSurface* dstSurface, s32 flipFlag, u8* transColor);
    virtual void readToTiledSurface(TiledSurface* dstSurface, s32 flipFlag, u8* transColor);
    virtual void readToBuffer(u8* dst);
    virtual void decodeToSurface(u8* srcBuffer, GolSurface* dstSurface, s32 flipFlag, u8* transColor);

    void mapPalette(GolPaletteBase* palette, u8* transColor);
    s32 findOrAddColor(ColorRGBA* color);
    void setupConversion(GolSurfaceFormat* dstPf, u8* transColor);
    void convertRow(u8* src, u8* dst, GolSurfaceFormat* dstPf);
    void convertRowRgbTo8(u8* src, u8* dst);
    void convertRowRgbTo16(u8* src, u16* dst);
    void convertRowRgbTo24(u8* src, u8* dst);
    void convertRowRgbTo32(u8* src, u32* dst);
    void convertRowIdx4To8(u8* src, u8* dst);
    void convertRowIdx4To16(u8* src, u16* dst);
    void convertRowIdx4To24(u8* src, u8* dst);
    void convertRowIdx4To32(u8* src, u32* dst);
    void convertRowIdx8To24(u8* src, u8* dst);
    void scaleRow(u8* buf, s32 scaleX, s32 dstWidth, s32 bitDepth);
    void downsampleRows16(u8* src1, u8* src2, u16* dst);
    void downsampleRows8(u8* src1, u8* src2, u8* dst);
    void convertImageHalf(u8* src, u8* dst, u32 dstWidth, u32 dstHeight, s32 dstStride, GolSurfaceFormat* dstPf, s32 unused, u8* transColor);
    void convertImage(u8* src, u8* dst, u32 dstWidth, u32 dstHeight, s32 dstStride, GolSurfaceFormat* dstPf, GolPaletteBase* palette, s32 flipVertical, u8* transColor);
    void setImage(GolSurfaceFormat* pf, u32 width, u32 height, u32 arg4, u8* palette, s32 paletteCount);
    void convertRowIdx8To32(u8* src, u32* dst);
    void convertRowIdx8To16(u8* src, u16* dst);
    void convertRowIdx8To8(u8* src, u8* dst);
    void remapRowIdx8(u8* src, u8* dst);
    void expandRowIdx4To8(u8* src, u8* dst);
    void remapRowIdx4(u8* src, u8* dst);
    void remapRowIdx4Alt(u8* src, u8* dst);
    void disableBlackRemap();
    void enableBlackRemap();
    void func_8001E960() asm("func_8001E960");
    void func_8001E968() asm("func_8001E968");
    s32 getImageSize();
    void setColorKey(u8* src);
    void setPalette(u8* src);
    u8* getPalette();
    u16 getPaletteMask();
    u32 getIntensityMask();
    u32 getAlphaMask();
    u32 getBlueMask();
    u32 getGreenMask();
    u32 getRedMask();
    s32 getPaletteBits();
    s32 getIntensityBits();
    s32 getAlphaBits();
    s32 getBlueBits();
    s32 getGreenBits();
    s32 getRedBits();
    s32 hasIntensity();
    s32 hasAlpha();
    s32 isPaletted();
    u16 getBitDepth();
    void getFormat(GolSurfaceFormat* out);
    s32 getHeight();
    s32 getStride();
    s32 getWidth();
    s32 isOpen();
};

#endif
