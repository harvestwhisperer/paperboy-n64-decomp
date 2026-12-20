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
#include "ids/objects.h"
#include "ids/tokens/obb.h"

// Unused strings of headers' inline functions.
static inline const char* nullName() {
    return "NULL";
}

static inline s32 isMenuName(const char* name) {
    return strcmp(name, "OPMM") == 0 || strcmp(name, "SCD") == 0 || strcmp(name, "CCD") == 0 ||
           strcmp(name, "SND") == 0 || strcmp(name, "END") == 0;
}

// The element's kind (its object description's class).
static inline s32 kindOf(UiElement* e) {
    return e->getDesc()->objectClass;
}

static inline UiManager* uiManager() {
    return gUiManager;
}

static inline UiElement* prevScreenOf(UiManager* ui) {
    return ui->prevScreen;
}

static inline ObjectNameTable* objectNames() {
    return gObjectNameTable;
}

// The name link `slot` is looked up by.
static inline char* linkName(ObjectRecord_Props* props, s32 slot) {
    return props->names[slot];
}

static inline char* textOf(ObjectRecord_Props* props) {
    return props->text;
}

// Whether the record's text marks the end of a list.
static inline s32 isEndMark(ObjectRecord_Props* props) {
    return strcmp(textOf(props), " END") == 0;
}

// Link `slot`, looked up by its record's name on first use; the "back" link of a kind-3 element
// that ends a list (or whose links[8] is a kind-8 element) is the current screen's.
UiElement* UiElement::getLink(s32 slot) {
    UiElement** link = &links[slot];
    ObjectRecord_Props* rec;
    if (*link == NULL) {
        ObjectNameTable* names = objectNames();
        rec = GameObject::getProps();
        if (rec != NULL) {
            *link = (UiElement*)names->find(linkName(rec, slot));
        }
    }
    if (slot == UI_LINK_SELECT && kindOf(this) == 3) {
        s32 last = FALSE;
        rec = GameObject::getProps();
        if (isListItem()) {
            last = TRUE;
        } else if (isEndMark(rec)) {
            last = TRUE;
        }
        if (last) {
            return prevScreenOf(uiManager());
        }
    }
    return *link;
}

void UiElement::reset() {
    ScriptedObject::reset();
    unk14C = 0;
}

void UiElement::advance(s32 steps) {
    ScriptedObject::advance(steps);
}

void UiElement::release() {
    ScriptedObject::release();
}

// Plays the model's animation with id `id`, if it has one.
static inline void playAnim(UiElement* e, s32 id) {
    WorldObject* m = e->obj;
    s32 count = m->obj->anims->numParts;
    s32 first = 0;
    u8 anim = ((AnimWorldObject*)m)->data->indexOf(id);
    if (anim >= first && anim < count) {
        e->obj->obj->animEntity->flags |= ENTITY_PLAYING;
        e->obj->obj->animEntity->setAnim(anim);
    }
}

void UiElement::playSelectAnim() {
    ::playAnim(this, OBB_AS_DISABLED);
}

void UiElement::playIdleAnim() {
    ::playAnim(this, OBB_AS_IDLE);
}

void UiElement::playAnim(s32 id) {
    ::playAnim(this, id);
}

s32 UiElement::render() {
    return GameObject::render();
}

UiElement::UiElement() {
    s32 i;
    for (i = UI_LINK_COUNT - 1; i >= 0; i--) {
        links[i] = NULL;
    }
    callerName[0] = '\0';
    flags |= GAMEOBJ_ALWAYS_ACTIVE;
}

UiElement::~UiElement() {
}

void UiElement::clearLinks() {
    s32 i;
    for (i = UI_LINK_COUNT - 1; i >= 0; i--) {
        links[i] = NULL;
    }
}

void ObjectRecord_Props2::nextOption() {
    index++;
    if (index >= count) {
        index = 0;
    }
}

s32 UiElement::isList() {
    return desc->objectClass == OBJCLASS_UI_CAPTION_LIST;
}

// Whether links[8] is a kind-8 element.
s32 UiElement::isListItem() {
    UiElement* e = getLink(UI_LINK_LIST);
    if (e != NULL && e->isList()) {
        return TRUE;
    }
    return FALSE;
}

ObjectRecord_Props* UiElement::getProps() {
    return props;
}

void ObjectRecord_Props::setColor(u8* rgba) {
    color[0] = rgba[0];
    color[1] = rgba[1];
    color[2] = rgba[2];
    color[3] = rgba[3];
}

void ObjectRecord_Props::setHidden(s32 value) {
    hidden = value;
}

void ObjectRecord_Props4::getStartPos(Vec3f* out) {
    out->x = mapEye.x;
    out->y = mapEye.y;
    out->z = mapEye.z;
}

void ObjectRecord_Props4::setStartPos(Vec3f* v) {
    mapEye.x = v->x;
    mapEye.y = v->y;
    mapEye.z = v->z;
}

// Hides this element and the ones after it.
void UiElement::hideAll() {
    UiElement* e = this;
    e->disappear();
    while ((e = e->getLink(UI_LINK_NEXT)) != NULL) {
        e->disappear();
    }
}

// Shows this element and the ones after it.
void UiElement::showAll() {
    UiElement* e = this;
    e->appear();
    while ((e = e->getLink(UI_LINK_NEXT)) != NULL) {
        e->appear();
    }
}

void UiElement::setCallerName(const char* name) {
    if (name != NULL) {
        if (strcmp(name, "EB1") != 0) {
            strcpy(callerName, name);
        }
    } else {
        callerName[0] = '\0';
    }
}

// Writes `text` line by line (lines split at ' ' and '\n'), centred on the element.
void UiElement::drawTextLines(const char* text, f32 lineHeight) {
    char delims[3] = " \n";
    TextRenderer* font = gTextRenderer;
    char buf[104];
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
