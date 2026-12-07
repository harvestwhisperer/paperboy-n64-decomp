#ifndef UNK_80129AF0_H
#define UNK_80129AF0_H

// The vtable stays asm (INCLUDE_RODATA in tu_F9800) while the constructor and destructor wait
// for their names: this keeps the compiler from emitting it.
#pragma interface

#include "common.h"
#include "types/vector.h"
#include "types/surface/color.h"
#include "types/unk_801296E8.h"

class GolFileParser;
class GolRenderDevice;

// A scene element drawn on the screen (tu_F9800, vtable D_80129AF0, abstract): a rectangle in
// screen fractions that moves and grows while running, centred in the camera's viewport unless
// its position or size was given. Subclasses measure (vfunc8) and draw (vfunc9) the content.
class Unk_80129AF0 : public Unk_801296E8 {
  public:
    /* 0x14 */ Vec2f startPos;   // tokens 0x43, 0x44
    /* 0x1C */ Vec2f pos;
    /* 0x24 */ Vec2f startSize;  // tokens 0x47, 0x48
    /* 0x2C */ Vec2f size;
    /* 0x34 */ Vec2f vel;        // tokens 0x49, 0x4A
    /* 0x3C */ Vec2f grow;       // tokens 0x4B, 0x4C
    /* 0x44 */ s32 flags;        // 1, 2, 4, 8: placement; 0x10, 0x20: size given; 0x40 running;
                                 // 0x80 to be laid out; 0x100 tinted
    /* 0x48 */ char name[8];     // Unk_80129D10's font
    /* 0x50 */ s32 unk50;        // Unk_80129D10's string table
    /* 0x54 */ ColorRGBA color;  // token 0x66

    Unk_80129AF0();                                                     // func_80131B84
    virtual ~Unk_80129AF0();                                            // func_80131B3C
    virtual void vfunc2() asm("func_80131A54");
    virtual void vfunc7() asm("func_80131A40");
    virtual void vfunc8(s32* width, s32* height) = 0;
    virtual void vfunc9(GolRenderDevice* dev, s32 x, s32 y, s32 w, s32 h, f32 scaleX, f32 scaleY) = 0;

    void func_801314D0(GolFileParser* parser, u32 token, Unk_8012D950* player, GolRenderDevice* dev)
        asm("func_801314D0");
    void func_80131648(GolRenderDevice* dev) asm("func_80131648");
    void func_80131828(GolRenderDevice* dev, f32 width, f32 height) asm("func_80131828");
    void func_801319CC(f32 dt) asm("func_801319CC");
    void func_80131AA4() asm("func_80131AA4");
    void func_80131AF0() asm("func_80131AF0");
};
SIZE_ASSERT(Unk_80129AF0, 0x58);

#endif
