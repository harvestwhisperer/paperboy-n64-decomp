#include "common.h"
#include "types/menu_slider.h"
#include "types/anim_world_object.h"
#include "types/odb_file.h"
#include "types/track_obj.h"
#include "types/gol_animated_entity.h"
#include "types/text_renderer.h"
#include "src/seg2/text_renderer.h"
#include "ids/tokens/obb.h"

// An unused "NULL" of a header's inline function.
static inline const char* nullName() {
    return "NULL";
}

// Steps the value; when it moved (or `changed` is set) poses the model at that share of its
// animation 0x4D.
void MenuSlider::stepAndPose() {
    if (step != 0 || changed) {
        applyStep();
        GolAnimationTable* anims = obj->obj->anims;
        s32 anim = ((AnimWorldObject*)obj)->data->indexOf(OBB_AS_IDLE);
        s32 first = 0;
        if (anim >= first && anim < anims->getAnimCount()) {
            u32 frames = anims->getFrameCount(anim);
            u32 frame = getSliderValue() / 100.0f * (frames - 1) * 33.0f;
            obj->obj->animEntity->flags |= ENTITY_PLAYING;
            obj->obj->animEntity->setAnimAt(anim, frame);
            obj->obj->animEntity->poseSkeleton(0);
            obj->obj->animEntity->flags &= ~ENTITY_PLAYING;
        }
        changed = 0;
    }
}

void MenuSlider::setStep(s8 s) {
    step = s;
}

s32 MenuSlider::pressRight() {
    return 1;
}

s32 MenuSlider::pressLeft() {
    return 1;
}

void MenuSlider::releaseRight() {
}

void MenuSlider::releaseLeft() {
}

s32 MenuSlider::pressDown() {
    return 1;
}

void MenuSlider::releaseDown() {
}

s32 MenuSlider::pressUp() {
    return 1;
}

void MenuSlider::releaseUp() {
}

void MenuSlider::pressCLeft() {
}

void MenuSlider::pressCUp() {
}

void MenuSlider::pressCDown() {
}

void MenuSlider::pressCRight() {
}

s8 MenuSlider::getStep() {
    return step;
}

// Draws the item, then its caption: colour 5 and larger while focused.
s32 MenuSlider::render() {
    UiElement::render();
    ObjectRecord_Props* desc = props;
    TextRenderer* text = gTextRenderer;
    if (desc != NULL) {
        if (focused) {
            text->align = 1;
            text->color = 5;
            text->scale = 1.1f;
        } else {
            text->align = 1;
            text->color = 1;
            text->scale = 1.0f;
        }
        text->draw(desc->text, this, 3.0f, 1.5f, 1.5f);
    }
    return 0;
}

void MenuSlider::reset() {
    UiElement::reset();
    obj->obj->animEntity->flags &= ~ENTITY_PLAYING;
}

void MenuSlider::advance(s32 dt) {
    stepAndPose();
    obj->update(dt);
}

void MenuSlider::release() {
    UiElement::release();
}

MenuSlider::MenuSlider() {
    value = 50;
    step = 0;
    focused = 0;
}

MenuSlider::~MenuSlider() {
}

void MenuSlider::focusIn() {
    focused = 1;
    changed = 0;
    playSound(0xEC);
}

void MenuSlider::focusOut() {
    focused = 0;
}

void MenuSlider::select() {
}

void MenuSlider::applyStep() {
    value += step;
    if (value < 0) {
        value = 0;
    }
    if (value > 100) {
        value = 100;
    }
}

void MenuSlider::setSliderValue(u8 v) {
    value = v;
    changed = 1;
}

u8 MenuSlider::getSliderValue() {
    return value;
}
