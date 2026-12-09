#ifndef UNK_800B5968_H
#define UNK_800B5968_H

// The vtable stays asm (INCLUDE_RODATA D_800B5968 in ui_background_item): this keeps the compiler
// from emitting it, so every body is ordinary, in ROM order.
#pragma interface

#include "common.h"
#include "types/ui_element.h"

// ui_background_item's UI element (vtable D_800B5968, constructor func_800D7214, made by ui_manager's
// func_800DF504): a screen's backdrop model. Drawing it sets the clear colour from its properties
// (type 7, ObjectRecord_Props7::color2); it takes no focus and ignores the pad (empty actions,
// the presses return 1).
class Unk_800B5968 : public UiElement {
  public:
    Unk_800B5968() asm("func_800D7214");
    virtual ~Unk_800B5968();
    void release() asm("func_800D7248");
    void advance(s32 steps) asm("func_800D7264");
    s32 render() asm("func_800D7294");
    void reset() asm("func_800D7318");
    void focusIn() asm("func_800D71E8");
    void focusOut() asm("func_800D71E0");
    void select() asm("func_800D73CC");
    s32 pressRight() asm("func_800D73C4");
    void releaseRight() asm("func_800D73B4");
    s32 pressLeft() asm("func_800D73BC");
    void releaseLeft() asm("func_800D73AC");
    s32 pressUp() asm("func_800D7394");
    void releaseUp() asm("func_800D738C");
    s32 pressDown() asm("func_800D73A4");
    void releaseDown() asm("func_800D739C");
    void vfunc71() asm("func_800D7384");
    void vfunc72() asm("func_800D737C");
    void vfunc73() asm("func_800D7374");
    void vfunc74() asm("func_800D736C");
};
SIZE_ASSERT(Unk_800B5968, 0x184);

#endif
