#ifndef UI_MODEL_ITEM_H
#define UI_MODEL_ITEM_H

#include "common.h"
#include "types/ui_element.h"

// ui_model_item's menu item:
// a model placed on the skeleton root of its object 9 with a caption; "EOVAL" items write the
// caption one word per line. Its "BY"/"SBBY"/"BYWV" objects play the boy's or the girl's
// animation when shown (playCharacterAnim). Its caption is its properties block's `text`.
class UiModelItem : public UiElement {
  public:
    UiModelItem();
    virtual ~UiModelItem();
    void release();
    void advance(s32 dt);
    s32 render();
    void reset();
    void focusIn();
    void focusOut();
    void select();
    s32 pressRight();
    s32 pressLeft();
    void releaseRight();
    void releaseLeft();
    s32 pressDown();
    void releaseDown();
    s32 pressUp();
    void releaseUp();
    void pressCLeft();
    void pressCUp();
    void pressCDown();
    void pressCRight();

    void playCharacterAnim();
};

#endif
