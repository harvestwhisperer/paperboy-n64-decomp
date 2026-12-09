#include "common.h"
#include "types/ui_element.h"
#include "types/ui_manager.h"
#include "types/object_name_table.h"
#include "types/gol_animated_entity.h"
#include "types/gol_animation_table.h"
#include "types/anim_world_object.h"
#include "types/odb_file.h"
#include "types/track_obj.h"
#include "src/seg2/object_name_table.h"
#include "src/seg2/ui_manager.h"
#include "src/seg2/text_renderer.h"

INCLUDE_RODATA("src/seg2/ui_element", D_800B7540);

// Link `slot`, looked up by its record's name on first use; the "back" link of a kind-3 element
// that ends a list (or whose links[8] is a kind-8 element) is the current screen's.
UiElement* UiElement::getLink(s32 slot) {
    UiElement** link = &links[slot];
    ObjectRecord_Props* rec;
    if (*link == NULL) {
        ObjectNameTable* names = gObjectNameTable;
        rec = props;
        if (rec != NULL) {
            *link = (UiElement*)names->find(rec->names[slot]);
        }
    }
    if (slot == UI_LINK_SELECT && desc->objectClass == 3) {
        s32 last = FALSE;
        rec = props;
        if (isListItem()) {
            last = TRUE;
        } else if (strcmp(rec->text, " END") == 0) {
            last = TRUE;
        }
        if (last) {
            return gUiManager->prevScreen;
        }
    }
    return *link;
}

INCLUDE_RODATA("src/seg2/ui_element", D_800B7568);

INCLUDE_RODATA("src/seg2/ui_element", D_800B756C);

INCLUDE_RODATA("src/seg2/ui_element", _vt.9UiElement);

// Writes `text` line by line (lines split at ' ' and '\n'), centred on the element.
#ifdef NON_MATCHING
void UiElement::drawTextLines(const char* text, f32 lineHeight) {  // differs: matches; its string comes before the vtable and its floats after (asm keeps them there)
    char delims[3] = " \n";
    TextRenderer* font = gTextRenderer;
    char buf[0x68];
    char* line;
    s32 lines;
    f32 y;

    strcpy(buf, text);
    line = strtok(buf, delims);
    lines = 0;
    while (line != NULL) {
        line = strtok(NULL, delims);
        lines++;
    }
    strcpy(buf, text);
    line = strtok(buf, delims);
    if ((u8)lines == 1) {
        y = 0.0f;
    } else if ((u8)lines == 2) {
        y = lineHeight * 0.5f;
    } else {
        y = lineHeight;
    }
    while (line != NULL) {
        font->drawShadowed(line, this, 1.0f, y, 1.5f);
        y -= lineHeight;
        line = strtok(NULL, delims);
    }
}
#else
INCLUDE_ASM("src/seg2/ui_element", drawTextLines__9UiElementPCcf);
#endif

#ifdef NON_MATCHING
void UiElement::setCallerName(const char* name) {  // differs: matches; "EB1" comes before the vtable (asm keeps it there)
    if (name != NULL) {
        if (strcmp(name, "EB1") != 0) {
            strcpy(unk150, name);
        }
    } else {
        unk150[0] = '\0';
    }
}
#else
INCLUDE_ASM("src/seg2/ui_element", setCallerName__9UiElementPCc);
#endif

// Shows this element and the ones after it.
#ifdef NON_MATCHING
void UiElement::showAll() {  // differs: the first call sets $a0 in its delay slot instead of the loop branch's
    UiElement* e = this;
    do {
        e->appear();
    } while ((e = e->getLink(UI_LINK_NEXT)) != NULL);
}
#else
INCLUDE_ASM("src/seg2/ui_element", showAll__9UiElement);
#endif

// Hides this element and the ones after it.
#ifdef NON_MATCHING
void UiElement::hideAll() {  // differs: the first call sets $a0 in its delay slot instead of the loop branch's
    UiElement* e = this;
    do {
        e->disappear();
    } while ((e = e->getLink(UI_LINK_NEXT)) != NULL);
}
#else
INCLUDE_ASM("src/seg2/ui_element", hideAll__9UiElement);
#endif

void ObjectRecord_Props4::setStartPos(Vec3f* v) {
    mapEye.x = v->x;
    mapEye.y = v->y;
    mapEye.z = v->z;
}

void ObjectRecord_Props4::getStartPos(Vec3f* out) {
    out->x = mapEye.x;
    out->y = mapEye.y;
    out->z = mapEye.z;
}

void ObjectRecord_Props::setHidden(s32 value) {
    hidden = value;
}

void ObjectRecord_Props::setColor(u8* rgba) {
    color[0] = rgba[0];
    color[1] = rgba[1];
    color[2] = rgba[2];
    color[3] = rgba[3];
}

ObjectRecord_Props* UiElement::getProps() {
    return props;
}

// Whether links[8] is a kind-8 element.
#ifdef NON_MATCHING
s32 UiElement::isListItem() {  // differs: kind == 8 is li/beq, not xori/beqz
    UiElement* e = getLink(UI_LINK_LIST);
    if (e != NULL && e->desc->objectClass == 8) {
        return TRUE;
    }
    return FALSE;
}
#else
INCLUDE_ASM("src/seg2/ui_element", isListItem__9UiElement);
#endif

s32 UiElement::isList() {
    return desc->objectClass == 8;
}

void ObjectRecord_Props2::nextOption() {
    index++;
    if (index >= count) {
        index = 0;
    }
}

void UiElement::clearLinks() {
    s32 i;
    for (i = UI_LINK_COUNT - 1; i >= 0; i--) {
        links[i] = NULL;
    }
}

UiElement::~UiElement() {
}

UiElement::UiElement() {
    s32 i;
    for (i = UI_LINK_COUNT - 1; i >= 0; i--) {
        links[i] = NULL;
    }
    unk150[0] = '\0';
    flags |= 8;
}

s32 UiElement::render() {
    return GameObject::render();
}

// Plays the model's animation with id `id`, if it has one.
static inline void playAnim(UiElement* e, s32 id) {
    WorldObject* m = e->obj;
    s32 count = m->obj->anims->numParts;
    s32 first = 0;
    u8 anim = ((AnimWorldObject*)m)->data->indexOf(id);
    if (anim >= first && anim < count) {
        e->obj->obj->animEntity->flags |= 0x10000;
        e->obj->obj->animEntity->setAnim(anim);
    }
}

void UiElement::playAnim(s32 id) {
    ::playAnim(this, id);
}

void UiElement::playIdleAnim() {
    ::playAnim(this, 0x4D);
}

void UiElement::vfunc75() {
    ::playAnim(this, 0xB8);
}

void UiElement::release() {
    ScriptedObject::release();
}

void UiElement::advance(s32 steps) {
    ScriptedObject::advance(steps);
}

void UiElement::reset() {
    ScriptedObject::reset();
    unk14C = 0;
}
