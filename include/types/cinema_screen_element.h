#ifndef CINEMA_SCREEN_ELEMENT_H
#define CINEMA_SCREEN_ELEMENT_H

#include "common.h"
#include "types/vector.h"
#include "types/surface/color.h"
#include "types/cinema_element.h"

struct GolFileParser;
class GolRenderDevice;

// CinemaScreenElement::flags bits.
#define SCREENELEM_CENTER_X 0x1
#define SCREENELEM_CENTER_Y 0x2
#define SCREENELEM_HAS_X 0x4        // startPos.x was given
#define SCREENELEM_HAS_Y 0x8
#define SCREENELEM_HAS_WIDTH 0x10   // startSize.x was given
#define SCREENELEM_HAS_HEIGHT 0x20
#define SCREENELEM_RUNNING 0x40
#define SCREENELEM_NEEDS_LAYOUT 0x80
#define SCREENELEM_HAS_COLOR 0x100

// A scene element drawn on the screen (cinema_screen_element, abstract): a rectangle in
// screen fractions that moves and grows while running, centred in the camera's viewport unless
// its position or size was given. Subclasses measure and draw (drawContent) the content.
class CinemaScreenElement : public CinemaElement {
  public:
    /* 0x14 */ Vec2f startPos;   // tokens 0x43, 0x44
    /* 0x1C */ Vec2f pos;
    /* 0x24 */ Vec2f startSize;  // tokens 0x47, 0x48
    /* 0x2C */ Vec2f size;
    /* 0x34 */ Vec2f vel;        // tokens 0x49, 0x4A
    /* 0x3C */ Vec2f grow;       // tokens 0x4B, 0x4C
    /* 0x44 */ s32 flags;        // SCREENELEM_*
    /* 0x48 */ char name[8];     // CinemaText's font
    /* 0x50 */ s32 stringTable;        // CinemaText's string table
    /* 0x54 */ ColorRGBA color;  // token 0x66

    CinemaScreenElement();
    virtual ~CinemaScreenElement();
    virtual void begin();
    virtual void stop();
    virtual void measure(s32* width, s32* height) = 0;
    virtual void drawContent(GolRenderDevice* dev, s32 x, s32 y, s32 w, s32 h, f32 scaleX, f32 scaleY) = 0;

    void parseScreenToken(GolFileParser* parser, u32 token, CinemaScene* player, GolRenderDevice* dev);
    void draw(GolRenderDevice* dev);
    void layout(GolRenderDevice* dev, f32 width, f32 height);
    void update(f32 dt);
    void resetScreen();
    void initScreen();
};
SIZE_ASSERT(CinemaScreenElement, 0x58);

#endif
