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

INCLUDE_RODATA("src/seg2/ui_model_item", D_800B7B20);

#ifdef NON_MATCHING
// differs: s0/s1 swapped (the text drawer, the description)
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
    ObjectRecord_Props* desc;
    TextRenderer* text = gTextRenderer;
    desc = props;
    text->unkC = 1;
    if (desc != NULL) {
        char shape[8];
        Name8_ToString(shape, this->desc);
        if (strcmp(shape, "EOVAL") == 0) {
            text->unk14 = 5;
            text->scale = 1.6f;
            drawTextLines(desc->text, 1.6f);
            text->font = 0;
        } else {
            char* caption = desc->text;
            if (caption != NULL) {
                text->unk14 = 1;
                text->draw(caption, this, 0.0f, 0.0f, 1.5f);
            }
            text->font = 0;
        }
    }
    return 0;
}
#else
INCLUDE_ASM("src/seg2/ui_model_item", render__11UiModelItem);
#endif

// Blends the animated entity into animation `anim`.
static inline void blendTo(GolAnimatedEntity* e, u16 anim) {
    e->blendAnim = anim;
    e->flags &= ~0x4E0000;
    e->flags |= 0x100000;
    e->flags |= 0x400000;
}

#ifdef NON_MATCHING
// differs: s0/s1 swapped (this, the flag)
// The boy's or the girl's animation for the "BY", "SBBY" and "BYWV" items.
void UiModelItem::playCharacterAnim() {
    s32 character = FALSE;
    if (strcmp("BY", getProps()->names[UI_LINK_NAME]) == 0) {
        character = TRUE;
    } else if (strcmp("SBBY", getProps()->names[UI_LINK_NAME]) == 0) {
        character = TRUE;
    } else if (strcmp("BYWV", getProps()->names[UI_LINK_NAME]) == 0) {
        character = TRUE;
    }
    if (character) {
        AnimWorldObject* model = (AnimWorldObject*)obj;
        if (gGameSettings->unk18 == 0) {
            obj->obj->animEntity->setAnim((u8)model->data->indexOf(0xBD));
            u8 anim = ((AnimWorldObject*)obj)->data->indexOf(0xBD);
            blendTo(obj->obj->animEntity, anim);
        } else {
            obj->obj->animEntity->setAnim((u8)model->data->indexOf(0xBF));
            u8 anim = ((AnimWorldObject*)obj)->data->indexOf(0xBF);
            blendTo(obj->obj->animEntity, anim);
        }
    }
}
#else
INCLUDE_ASM("src/seg2/ui_model_item", playCharacterAnim__11UiModelItem);
#endif

void UiModelItem::select() {
    s32 anim = (u8)((AnimWorldObject*)obj)->data->indexOf(0xB7);
    if (anim != 0xFF) {
        obj->obj->animEntity->setAnim(anim);
    }
    anim = (u8)((AnimWorldObject*)obj)->data->indexOf(0x4D);
    if (anim != 0xFF) {
        blendTo(obj->obj->animEntity, anim);
    }
    UiCommandRegistry* events = gUiCommandRegistry;
    events->run(getProps()->names[UI_LINK_NAME], UI_EVENT_SELECT, 0);
}

void UiModelItem::focusOut() {
    UiCommandRegistry* events = gUiCommandRegistry;
    events->run(getProps()->names[UI_LINK_NAME], UI_EVENT_UNFOCUS, 0);
}

void UiModelItem::focusIn() {
    UiCommandRegistry* events = gUiCommandRegistry;
    events->run(getProps()->names[UI_LINK_NAME], UI_EVENT_FOCUS, 0);
}

UiModelItem::~UiModelItem() {
}

UiModelItem::UiModelItem() {
    appear();
}

void UiModelItem::release() {
    UiElement::release();
}

void UiModelItem::advance(s32 dt) {
    obj->update(dt);
}

void UiModelItem::reset() {
    UiElement::reset();
    GolAnimatedEntity* e = obj->obj->animEntity;
    e->flags |= 0x10000;
    obj->obj->animEntity->setAnim(0);
    playCharacterAnim();
}

void UiModelItem::vfunc74() {
}

void UiModelItem::vfunc73() {
}

void UiModelItem::vfunc72() {
}

void UiModelItem::vfunc71() {
}

void UiModelItem::releaseUp() {
}

s32 UiModelItem::pressUp() {
    return 1;
}

void UiModelItem::releaseDown() {
}

s32 UiModelItem::pressDown() {
    return 1;
}

void UiModelItem::releaseLeft() {
}

void UiModelItem::releaseRight() {
}

s32 UiModelItem::pressLeft() {
    return 1;
}

s32 UiModelItem::pressRight() {
    return 1;
}
