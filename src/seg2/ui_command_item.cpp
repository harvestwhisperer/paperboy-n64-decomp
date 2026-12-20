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
#include "ids/objects.h"
#include "ids/sounds.h"
#include "ids/tokens/obb.h"

// An unused "NULL" of a header's inline function.
static inline const char* nullName() {
    return "NULL";
}

// Blends the animated entity into animation `anim`.
static inline void blendTo(GolAnimatedEntity* e, u16 anim) {
    e->blendAnim = anim;
    e->flags &= ~(ENTITY_BLENDING | ENTITY_LOOPING | ENTITY_FINISHED | ENTITY_NEXT_LOOPING);
    e->flags |= ENTITY_QUEUED;
    e->flags |= ENTITY_NEXT_LOOPING;
}

void UiCommandItem::releaseRight() {
}

void UiCommandItem::releaseLeft() {
}

void UiCommandItem::releaseDown() {
}

void UiCommandItem::releaseUp() {
}

void UiCommandItem::pressCLeft() {
}

void UiCommandItem::pressCUp() {
}

void UiCommandItem::pressCDown() {
}

void UiCommandItem::pressCRight() {
}

void UiCommandItem::reset() {
    UiElement::reset();
    GolAnimatedEntity* e = obj->obj->animEntity;
    e->flags |= ENTITY_PLAYING;
    obj->obj->animEntity->setAnim(0);
}

// Animates the model and runs the item's per-frame command.
void UiCommandItem::advance(s32 dt) {
    obj->update(dt);
    UiCommandRegistry* events = gUiCommandRegistry;
    events->run(getProps()->names[UI_LINK_NAME], UI_EVENT_TICK, dt);
}

void UiCommandItem::release() {
    UiElement::release();
}

UiCommandItem::UiCommandItem() {
    focused = 0;
}

UiCommandItem::~UiCommandItem() {
}

// Plays the release animations and clears the focus flag.
void UiCommandItem::focusOut() {
    obj->obj->animEntity->setAnim((u8)((AnimWorldObject*)obj)->data->indexOf(OBB_AS_UNFOCUS));
    u8 anim = ((AnimWorldObject*)obj)->data->indexOf(OBB_AS_NORMAL);
    blendTo(obj->obj->animEntity, anim);
    focused = 0;
}

s32 UiCommandItem::pressRight() {
    UiCommandRegistry* events = gUiCommandRegistry;
    events->run(getProps()->names[UI_LINK_NAME], UI_EVENT_RIGHT, 0);
    playSound(S_CURSMOVE);
    return 1;
}

s32 UiCommandItem::pressLeft() {
    UiCommandRegistry* events = gUiCommandRegistry;
    events->run(getProps()->names[UI_LINK_NAME], UI_EVENT_LEFT, 0);
    playSound(S_CURSMOVE);
    return 1;
}

s32 UiCommandItem::pressUp() {
    playSound(S_CURSMOVE);
    return 1;
}

s32 UiCommandItem::pressDown() {
    playSound(S_CURSMOVE);
    return 1;
}

// While focused: plays the press animation and, for a button (description kind 2), runs the
// select command.
void UiCommandItem::select() {
    if (focused != 0) {
        obj->obj->animEntity->setAnim((u8)((AnimWorldObject*)obj)->data->indexOf(OBB_AS_PRESS));
        u8 anim = ((AnimWorldObject*)obj)->data->indexOf(OBB_AS_INFOCUS);
        blendTo(obj->obj->animEntity, anim);
        if (desc->objectClass == OBJCLASS_UI_COMMAND) {
            UiCommandRegistry* events = gUiCommandRegistry;
            events->run(getProps()->names[UI_LINK_NAME], UI_EVENT_SELECT, 0);
        }
    }
}

// Plays the highlight animations, runs the focus command and plays sound 0xEC.
void UiCommandItem::focusIn() {
    obj->obj->animEntity->setAnim((u8)((AnimWorldObject*)obj)->data->indexOf(OBB_AS_GETFOCUS));
    u8 anim = ((AnimWorldObject*)obj)->data->indexOf(OBB_AS_INFOCUS);
    blendTo(obj->obj->animEntity, anim);
    UiCommandRegistry* events = gUiCommandRegistry;
    events->run(getProps()->names[UI_LINK_NAME], UI_EVENT_FOCUS, 0);
    playSound(0xEC);
    focused = 1;
}

// The accessors keep render above -O3's limit for inlining, in its place in the ROM.
static inline TextRenderer* textRenderer() {
    return gTextRenderer;
}

static inline UiManager* uiManager() {
    return gUiManager;
}

static inline ObjectRecord_Props* propsOf(UiElement* e) {
    return e->props;
}

static inline char* nameOf(ObjectRecord_Props* props) {
    return props->names[0];
}

static inline void setTextScale(TextRenderer* text, f32 scale) {
    text->scale = scale;
}

static inline void setTextColour(TextRenderer* text, s32 colour) {
    text->color = colour;
}

// Draws the item's caption (after "Name: " for the item "NGN"), in colour 5 while focused.
s32 UiCommandItem::render() {
    UiElement::render();
    TextRenderer* text = textRenderer();
    setTextScale(text, 1.0f);
    ObjectRecord_Props* desc = propsOf(this);
    if (desc != NULL) {
        char* caption = desc->text;
        if (caption != NULL) {
            char prefix[32];
            char line[256];
            if (strcmp(nameOf(desc), "NGN") == 0) {
                strcpy(prefix, "Name: ");
                strcat(prefix, caption);
                sprintf(line, prefix);
            } else {
                sprintf(line, caption);
            }
            if (this == uiManager()->focus) {
                setTextColour(text, 5);
            } else {
                setTextColour(text, 1);
            }
            text->drawShadowed(line, this, 0.0f, 0.0f, 0.1f);
        }
    }
    return 0;
}
