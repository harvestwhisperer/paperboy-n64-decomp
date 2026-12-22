#include "common.h"
#include "types/ui_model_item.h"
#include "types/anim_world_object.h"
#include "types/odb_file.h"
#include "types/track_obj.h"
#include "types/gol_animated_entity.h"
#include "types/n64_model.h"
#include "types/gol_model_entity.h"
#include "types/game.h"
#include "src/main/name_utils.h"
#include "src/seg2/game_settings.h"
#include "src/seg2/ui_commands.h"
#include "src/seg2/text_renderer.h"
#include "ids/tokens/obb.h"

// An unused "NULL" of a header's inline function.
static inline const char* nullName() {
    return "NULL";
}

s32 UiModelItem::pressRight() {
    return 1;
}

s32 UiModelItem::pressLeft() {
    return 1;
}

void UiModelItem::releaseRight() {
}

void UiModelItem::releaseLeft() {
}

s32 UiModelItem::pressDown() {
    return 1;
}

void UiModelItem::releaseDown() {
}

s32 UiModelItem::pressUp() {
    return 1;
}

void UiModelItem::releaseUp() {
}

void UiModelItem::pressCLeft() {
}

void UiModelItem::pressCUp() {
}

void UiModelItem::pressCDown() {
}

void UiModelItem::pressCRight() {
}

void UiModelItem::reset() {
    UiElement::reset();
    GolAnimatedEntity* e = obj->obj->animEntity;
    e->flags |= ENTITY_PLAYING;
    obj->obj->animEntity->setAnim(0);
    playCharacterAnim();
}

void UiModelItem::advance(s32 dt) {
    obj->update(dt);
}

void UiModelItem::release() {
    UiElement::release();
}

UiModelItem::UiModelItem() {
    appear();
}

UiModelItem::~UiModelItem() {
}

void UiModelItem::focusIn() {
    UiCommandRegistry* events = gUiCommandRegistry;
    events->run(getProps()->names[UI_LINK_NAME], UI_EVENT_FOCUS, 0);
}

void UiModelItem::focusOut() {
    UiCommandRegistry* events = gUiCommandRegistry;
    events->run(getProps()->names[UI_LINK_NAME], UI_EVENT_UNFOCUS, 0);
}

// Blends the animated entity into animation `anim`.
static inline void blendTo(GolAnimatedEntity* e, u16 anim) {
    e->blendAnim = anim;
    e->flags &= ~(ENTITY_BLENDING | ENTITY_LOOPING | ENTITY_FINISHED | ENTITY_NEXT_LOOPING);
    e->flags |= ENTITY_QUEUED;
    e->flags |= ENTITY_NEXT_LOOPING;
}

void UiModelItem::select() {
    s32 anim = (u8)((AnimWorldObject*)obj)->data->indexOf(OBB_AS_PRESS);
    if (anim != 0xFF) {
        obj->obj->animEntity->setAnim(anim);
    }
    anim = (u8)((AnimWorldObject*)obj)->data->indexOf(OBB_AS_IDLE);
    if (anim != 0xFF) {
        blendTo(obj->obj->animEntity, anim);
    }
    UiCommandRegistry* events = gUiCommandRegistry;
    events->run(getProps()->names[UI_LINK_NAME], UI_EVENT_SELECT, 0);
}

// Places the item on the skeleton root of its object 9, draws it, then its caption.
s32 UiModelItem::render() {
    UiElement* anchor = getLink(9);
    if (anchor != NULL) {
        Vec3f pos;
        Mat3f rot;
        Vec3f offset;
        Vec3f root;
        f32 scale;

        memset(&pos, 0, sizeof(pos));
        memset(&offset, 0, sizeof(offset));
        anchor->obj->obj->getSkeletonPos(&root);
        anchor->obj->obj->getRotation(&rot);
        pos.x = offset.x * rot.m[0][0];
        pos.y = offset.x * rot.m[0][1];
        pos.z = offset.x * rot.m[0][2];
        pos.x += offset.y * rot.m[1][0];
        pos.y += offset.y * rot.m[1][1];
        pos.z += offset.y * rot.m[1][2];
        pos.x += offset.z * rot.m[2][0];
        pos.y += offset.z * rot.m[2][1];
        pos.z += offset.z * rot.m[2][2];
        scale = anchor->obj->obj->model->scale;
        pos.x += root.x * scale;
        pos.y += root.y * scale;
        pos.z = pos.z + root.z * scale + 0.1f;
        moveTo(&pos, 0);
        obj->obj->entity->setRotation(&rot);
    }
    UiElement::render();
    TextRenderer* text = gTextRenderer;
    ObjectRecord_Props* desc = props;
    text->align = 1;
    if (desc != NULL) {
        char shape[8];
        Name8_ToString(shape, this->desc);
        if (strcmp(shape, "EOVAL") == 0) {
            text->color = 5;
            text->scale = 1.6f;
            drawTextLines(desc->text, 1.6f);
        } else {
            char* caption = desc->text;
            if (caption != NULL) {
                text->color = 1;
                text->draw(caption, this, 0.0f, 0.0f, 1.5f);
            }
        }
        text->font = 0;
    }
    return 0;
}

// True for the items "BY", "SBBY" and "BYWV".
static inline s32 isCharacterItem(UiModelItem* e) {
    return strcmp("BY", e->getProps()->names[UI_LINK_NAME]) == 0 || strcmp("SBBY", e->getProps()->names[UI_LINK_NAME]) == 0
        || strcmp("BYWV", e->getProps()->names[UI_LINK_NAME]) == 0;
}

// The boy's or the girl's animation for the "BY", "SBBY" and "BYWV" items.
void UiModelItem::playCharacterAnim() {
    if (isCharacterItem(this)) {
        AnimWorldObject* model = (AnimWorldObject*)obj;
        if (gGameSettings->girl == 0) {
            obj->obj->animEntity->setAnim((u8)model->data->indexOf(OBB_AS_BOYIDLE));
            u8 anim = ((AnimWorldObject*)obj)->data->indexOf(OBB_AS_BOYIDLE);
            blendTo(obj->obj->animEntity, anim);
        } else {
            obj->obj->animEntity->setAnim((u8)model->data->indexOf(OBB_AS_GIRLIDLE));
            u8 anim = ((AnimWorldObject*)obj)->data->indexOf(OBB_AS_GIRLIDLE);
            blendTo(obj->obj->animEntity, anim);
        }
    }
}
