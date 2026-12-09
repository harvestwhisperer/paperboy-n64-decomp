#include "common.h"
#include "types/ui_command_item.h"
#include "types/ui_manager.h"
#include "types/anim_world_object.h"
#include "types/odb_file.h"
#include "types/track_obj.h"
#include "types/gol_animated_entity.h"
#include "src/seg2/ui_commands.h"
#include "src/seg2/ui_manager.h"
#include "src/seg2/text_renderer.h"
#include "ids/sounds.h"

INCLUDE_RODATA("src/seg2/ui_command_item", D_800B5BD0);

// Blends the animated entity into animation `anim`.
static inline void blendTo(GolAnimatedEntity* e, u16 anim) {
    e->blendAnim = anim;
    e->flags &= ~0x4E0000;
    e->flags |= 0x100000;
    e->flags |= 0x400000;
}

#ifdef NON_MATCHING
// differs: this and the text drawer swapped (s3/s2), the two float constants' registers swapped and
// the colour stored after the call's argument setup
// Draws the item's caption (after "Name: " for the item "NGN"), in colour 5 while focused.
s32 UiCommandItem::render() {
    UiElement::render();
    TextRenderer* text = gTextRenderer;
    text->scale = 1.0f;
    ObjectRecord_Props* desc = props;
    if (desc != NULL) {
        char* caption = desc->text;
        if (caption != NULL) {
            char prefix[32];
            char line[256];
            if (strcmp(desc->names[0], "NGN") == 0) {
                strcpy(prefix, "Name: ");
                strcat(prefix, caption);
                sprintf(line, prefix);
            } else {
                sprintf(line, caption);
            }
            text->unk14 = this == gUiManager->focus ? 5 : 1;
            text->drawShadowed(line, this, 0.0f, 0.0f, 0.1f);
        }
    }
    return 0;
}
#else
INCLUDE_ASM("src/seg2/ui_command_item", render__13UiCommandItem);
#endif

// Plays the highlight animations, runs the focus command and plays sound 0xEC.
void UiCommandItem::focusIn() {
    obj->obj->animEntity->setAnim((u8)((AnimWorldObject*)obj)->data->indexOf(0xC2));
    u8 anim = ((AnimWorldObject*)obj)->data->indexOf(0xC3);
    blendTo(obj->obj->animEntity, anim);
    UiCommandRegistry* events = gUiCommandRegistry;
    events->run(getProps()->names[UI_LINK_NAME], UI_EVENT_FOCUS, 0);
    playSound(0xEC);
    focused = 1;
}

// While focused: plays the press animation and, for a button (description kind 2), runs the
// select command.
void UiCommandItem::select() {
    if (focused != 0) {
        obj->obj->animEntity->setAnim((u8)((AnimWorldObject*)obj)->data->indexOf(0xB7));
        u8 anim = ((AnimWorldObject*)obj)->data->indexOf(0xC3);
        blendTo(obj->obj->animEntity, anim);
        if (desc->objectClass == 2) {
            UiCommandRegistry* events = gUiCommandRegistry;
            events->run(getProps()->names[UI_LINK_NAME], UI_EVENT_SELECT, 0);
        }
    }
}

s32 UiCommandItem::pressDown() {
    playSound(S_CURSMOVE);
    return 1;
}

s32 UiCommandItem::pressUp() {
    playSound(S_CURSMOVE);
    return 1;
}

s32 UiCommandItem::pressLeft() {
    UiCommandRegistry* events = gUiCommandRegistry;
    events->run(getProps()->names[UI_LINK_NAME], UI_EVENT_LEFT, 0);
    playSound(S_CURSMOVE);
    return 1;
}

s32 UiCommandItem::pressRight() {
    UiCommandRegistry* events = gUiCommandRegistry;
    events->run(getProps()->names[UI_LINK_NAME], UI_EVENT_RIGHT, 0);
    playSound(S_CURSMOVE);
    return 1;
}

// Plays the release animations and clears the focus flag.
void UiCommandItem::focusOut() {
    obj->obj->animEntity->setAnim((u8)((AnimWorldObject*)obj)->data->indexOf(0xC4));
    u8 anim = ((AnimWorldObject*)obj)->data->indexOf(0xC1);
    blendTo(obj->obj->animEntity, anim);
    focused = 0;
}

INCLUDE_RODATA("src/seg2/ui_command_item", _vt.13UiCommandItem);

UiCommandItem::~UiCommandItem() {
}

UiCommandItem::UiCommandItem() {
    focused = 0;
}

void UiCommandItem::release() {
    UiElement::release();
}

// Animates the model and runs the item's per-frame command.
void UiCommandItem::advance(s32 dt) {
    obj->update(dt);
    UiCommandRegistry* events = gUiCommandRegistry;
    events->run(getProps()->names[UI_LINK_NAME], UI_EVENT_TICK, dt);
}

void UiCommandItem::reset() {
    UiElement::reset();
    GolAnimatedEntity* e = obj->obj->animEntity;
    e->flags |= 0x10000;
    obj->obj->animEntity->setAnim(0);
}

void UiCommandItem::vfunc74() {
}

void UiCommandItem::vfunc73() {
}

void UiCommandItem::vfunc72() {
}

void UiCommandItem::vfunc71() {
}

void UiCommandItem::releaseUp() {
}

void UiCommandItem::releaseDown() {
}

void UiCommandItem::releaseLeft() {
}

void UiCommandItem::releaseRight() {
}
