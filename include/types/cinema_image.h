#ifndef CINEMA_IMAGE_H
#define CINEMA_IMAGE_H

// The vtable stays asm (INCLUDE_RODATA in cinema_screen_element) while the constructor and destructor wait
// for their names: this keeps the compiler from emitting it.
#pragma interface

#include "common.h"
#include "types/cinema_screen_element.h"

class TiledSurface;

// The image scene element (cinema_screen_element, vtable D_80129B60, ": Unable to find image"): draws the
// device's tiled texture `imageName`.
class CinemaImage : public CinemaScreenElement {
  public:
    /* 0x58 */ TiledSurface* image;
    /* 0x5C */ char imageName[8];  // token 0x4D

    CinemaImage();
    ~CinemaImage();  // func_80131E64
    virtual void measure(s32* width, s32* height);
    virtual void drawContent(GolRenderDevice* dev, s32 x, s32 y, s32 w, s32 h, f32 scaleX, f32 scaleY);

    void resetImage();
    void bindImage(GolRenderDevice* dev);
    void parseImage(GolFileParser* parser, CinemaScene* player, GolRenderDevice* dev);
    void initImage();
};
SIZE_ASSERT(CinemaImage, 0x64);

#endif
