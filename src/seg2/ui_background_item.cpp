#include "common.h"
#include "types/ui_background_item.h"
#include "types/world_object.h"
#include "types/track_obj.h"
#include "types/gol_animated_entity.h"
#include "types/track_obj_manager.h"
#include "src/seg2/track_obj_manager.h"

// An unused "NULL" of a header's inline function.
static inline const char* nullName() {
    return "NULL";
}

void UiBackgroundItem::select() {
}

s32 UiBackgroundItem::pressRight() {
    return 1;
}

s32 UiBackgroundItem::pressLeft() {
    return 1;
}

void UiBackgroundItem::releaseRight() {
}

void UiBackgroundItem::releaseLeft() {
}

s32 UiBackgroundItem::pressDown() {
    return 1;
}

void UiBackgroundItem::releaseDown() {
}

s32 UiBackgroundItem::pressUp() {
    return 1;
}

void UiBackgroundItem::releaseUp() {
}

void UiBackgroundItem::pressCLeft() {
}

void UiBackgroundItem::pressCUp() {
}

void UiBackgroundItem::pressCDown() {
}

void UiBackgroundItem::pressCRight() {
}

void UiBackgroundItem::reset() {
    UiElement::reset();
    GolAnimatedEntity* e = obj->obj->animEntity;
    e->flags |= ENTITY_PLAYING;
    obj->obj->animEntity->setAnim(0);
}

// Clears the screen to the colour of its properties, then draws.
s32 UiBackgroundItem::render() {
    TrackObjManager* objs = gTrackObjManager;
    ColorRGBA color = ((ObjectRecord_Props7*)props)->clearColor;
    objs->setClearColor(color);
    UiElement::render();
    return 0;
}

void UiBackgroundItem::advance(s32 steps) {
    obj->update(steps);
}

void UiBackgroundItem::release() {
    UiElement::release();
}

UiBackgroundItem::UiBackgroundItem() {
}

UiBackgroundItem::~UiBackgroundItem() {
}

void UiBackgroundItem::focusIn() {
}

void UiBackgroundItem::focusOut() {
}
