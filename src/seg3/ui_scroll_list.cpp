#include "common.h"
#include "types/ui_scroll_list.h"
#include "types/ui_manager.h"
#include "types/anim_world_object.h"
#include "types/odb_file.h"
#include "types/track_obj.h"
#include "types/object_name_table.h"
#include "types/object_record.h"
#include "types/object_record_list.h"
#include "types/object_desc_db.h"
#include "types/gol_animated_entity.h"
#include "types/text_renderer.h"
#include "src/main/name_utils.h"
#include "src/seg2/object_name_table.h"
#include "src/seg2/ui_manager.h"
#include "src/seg2/object_record_list.h"
#include "src/seg2/player.h"
#include "src/seg2/text_renderer.h"
#include "src/seg3/ui_scroll_list.h"
#include "ids/sounds.h"
#include "ids/tokens/obb.h"

// Clears a link name. Defined first: its "NULL" heads the TU's .rodata.
static inline void clearName(char* name) {
    strcpy(name, "NULL");
}

void UiScrollList::select() {
}

void UiScrollList::releaseRight() {
}

void UiScrollList::releaseLeft() {
}

void UiScrollList::releaseDown() {
}

void UiScrollList::releaseUp() {
}

void UiScrollList::pressCLeft() {
}

void UiScrollList::pressCUp() {
}

void UiScrollList::pressCDown() {
}

void UiScrollList::pressCRight() {
}

u8 UiScrollList::getSelected() {
    return selected;
}

void UiScrollList::reset() {
    UiElement::reset();
    count = 0;
    top = 0;
    bottom = getRowsShown() - 1;
    spacing = getRowSpacing();
}

u8 UiScrollList::getItemCount() {
    count = 0;
    UiElement* e = getLink(UI_LINK_CHILD);
    while (1) {
        if (e == NULL) break;
        if (e->props != NULL && e->props->text[0] != '\0') {
            count++;
        }
        if (e != NULL) {
            e = e->getLink(UI_LINK_NEXT);
        }
    }
    return count;
}

// Lays out the list element `e` (a kind-8 element) again.
void UiScrollList_Relayout(UiElement* e) {
    ((UiScrollList*)e)->scrollItems(0);
}

// The type-3 properties block's spacing (`rowSpacing`).
f32 UiScrollList::getRowSpacing() {
    return ((ObjectRecord_Props3*)props)->rowSpacing;
}

// The type-3 properties block's rows shown at a time.
u8 UiScrollList::getRowsShown() {
    return ((ObjectRecord_Props3*)props)->rowsShown;
}

void UiScrollList::advance(s32 steps) {
    obj->update(steps);
}

void UiScrollList::release() {
    UiElement::release();
}

UiScrollList::UiScrollList() {
    selected = 0;
    count = 0;
    top = 0;
    bottom = 2;
    spacing = 0.0f;
}

UiScrollList::~UiScrollList() {
}

// Draws the caption.
s32 UiScrollList::render() {
    UiElement::render();
    TextRenderer* text = gTextRenderer;
    text->scale = 1.0f;
    if (props != NULL) {
        char* caption = props->text;
        if (caption != NULL) {
            text->draw(caption, this, 0.0f, 0.0f, 1.5f);
            text->color = 1;
        }
    }
    return 0;
}

void UiScrollList::focusIn() {
    updateScrollArrows();
    UiElement* items = getLink(UI_LINK_CHILD);
    if (items != NULL) {
        gUiManager->moveFocus(items);
    }
}

void UiScrollList::focusOut() {
}

s32 UiScrollList::pressRight() {
    playSound(S_CURSMOVE);
    return 1;
}

s32 UiScrollList::pressLeft() {
    playSound(S_CURSMOVE);
    return 1;
}

// Up: moves the selection up, scrolling the list when it leaves the shown rows.
s32 UiScrollList::pressUp() {
    u8 oldTop = top;
    getItemCount();
    if (getSelected() != 0) {
        selected--;
    }
    if (getSelected() < top) {
        top--;
        bottom--;
    }
    if (oldTop != top) {
        scrollItems(-1);
    }
    scrollItems(0);
    playSound(S_CURSMOVE);
    return 1;
}

// Shows the "SCUA"/"SCDA" arrows moving when there are items above/below the selection.
void UiScrollList::updateScrollArrows() {
    ObjectNameTable* names = gObjectNameTable;
    GameObject* arrow;
    if (selected != 0) {
        arrow = names->find("SCUA");
        arrow->obj->obj->animEntity->setAnim(((AnimWorldObject*)arrow->obj)->data->indexOf(OBB_AS_PRESS));
    } else {
        arrow = names->find("SCUA");
        arrow->obj->obj->animEntity->setAnim(((AnimWorldObject*)arrow->obj)->data->indexOf(OBB_AS_NORMAL));
    }
    if (selected < count - 1) {
        arrow = names->find("SCDA");
        arrow->obj->obj->animEntity->setAnim(((AnimWorldObject*)arrow->obj)->data->indexOf(OBB_AS_PRESS));
    } else {
        arrow = names->find("SCDA");
        arrow->obj->obj->animEntity->setAnim(((AnimWorldObject*)arrow->obj)->data->indexOf(OBB_AS_NORMAL));
    }
}

// Down: moves the selection down, scrolling the list when it leaves the shown rows.
s32 UiScrollList::pressDown() {
    u8 oldTop = top;
    getItemCount();
    if (selected >= count - 1) {
        return 0;
    }
    selected++;
    if (bottom < selected) {
        bottom++;
        top++;
    }
    if (oldTop != top) {
        scrollItems(1);
    }
    scrollItems(0);
    playSound(S_CURSMOVE);
    return 1;
}

// Moves the items by `dir` rows and shows only the rows from top to bottom.
void UiScrollList::scrollItems(s8 dir) {
    UiElement* e = getLink(UI_LINK_CHILD);
    if (e != NULL) {
        Vec3f pos = e->pos;
        pos.y += dir * spacing;
        e->moveTo(&pos, 1);
        e->appear();
        if (!isItemShown(0)) {
            e->disappear();
        }
        u8 i = 1;
        while (1) {
            if (e == NULL) break;
            e = e->getLink(UI_LINK_NEXT);
            if (e == NULL) break;
            pos = e->pos;
            pos.y += dir * spacing;
            e->moveTo(&pos, 1);
            e->appear();
            if (!isItemShown(i)) {
                e->disappear();
            }
            i++;
        }
    }
    getItemCount();
    updateScrollArrows();
}

// Whether item `index` is in the shown rows.
s32 UiScrollList::isItemShown(u8 index) {
    return index >= top && index <= bottom;
}

// Inserts a new item (a "UI Static" for kind 0x11, else a "UI BUTTON") of description
// `desc`, named `name`, at `index`, linking it to its neighbours.
void UiScrollList::insertItem(u8 index, s32 kind, const char* desc, const char* name, const char* link8) {
    Vec3f pos;
    char descName[8];
    ObjectRecord_Props* nextProps = NULL;
    ObjectDescDb* db = gObjectDescDb;
    ObjectRecord* rec = gObjectRecordList->add(NULL);
    Name8_Copy(descName, desc);
    rec->desc = db->find(descName);
    if (kind == 0x11) {
        rec->setName("UI Static");
    } else {
        rec->setName("UI BUTTON");
    }
    rec->makeProps(1);
    rec->setId(0);
    Vec3f dir = { 1.0f, 0.0f, 0.0f };
    Vec3f up = { 0.0f, 0.0f, 1.0f };
    rec->setOrientation(&dir, &up);
    UiElement* first = getItem(0);
    pos = first->pos;
    UiElement* next = getItem(index);
    if (next != NULL) {
        nextProps = next->props;
    }
    ObjectRecord_Props* props = rec->props;
    s32 i = 0;
    do {
        strcpy(props->names[i], "NULL");
        i++;
    } while (i < UI_LINK_COUNT);
    props->text[0] = '\0';
    props->color[0] = 0xFF;
    props->color[1] = 0xFF;
    props->color[2] = 0xFF;
    props->color[3] = 0xFF;
    props->hidden = 0;
    strcpy(props->names[0], name);
    strcpy(props->names[8], link8);
    UiElement* prev;
    ObjectRecord_Props* prevProps;
    if (index == 0) {
        strcpy(props->names[5], nextProps->names[0]);
        strcpy(nextProps->names[4], props->names[0]);
        strcpy(props->names[1], nextProps->names[0]);
        first = getItem(0);
        prev = first->getLink(UI_LINK_LIST);
        prevProps = prev->props;
        strcpy(prevProps->names[UI_LINK_CHILD], props->names[0]);
    } else {
        prev = getItem(index - 1);
        prevProps = prev->props;
        strcpy(props->names[4], prevProps->names[0]);
        if (next != NULL) {
            strcpy(props->names[5], nextProps->names[0]);
        }
        strcpy(prevProps->names[1], props->names[0]);
        strcpy(prevProps->names[5], props->names[0]);
        if (next != NULL) {
            strcpy(nextProps->names[4], props->names[0]);
            strcpy(props->names[1], nextProps->names[0]);
        }
    }
    prev->clearLinks();
    if (next != NULL) {
        next->clearLinks();
    }
    first->clearLinks();
    Vec3f at;
    rec->getPos(&at);
    at.x = pos.x;
    at.z = pos.z;
    rec->setPos(&at);
    gUiManager->buildElements(rec, 0);
    placeItems(pos.y);
    count++;
}

// Places the items `spacing` apart downwards from height `y`.
void UiScrollList::placeItems(f32 y) {
    UiElement* e = getLink(UI_LINK_CHILD);
    if (e != NULL) {
        u8 i = 0;
        Vec3f pos = e->pos;
        pos.y = y - i * spacing;
        e->moveTo(&pos, 1);
        i = 1;
        while (1) {
            if (e == NULL) break;
            e = e->getLink(UI_LINK_NEXT);
            if (e == NULL) break;
            pos = e->pos;
            pos.y = y - i * spacing;
            e->moveTo(&pos, 1);
            i++;
        }
    }
}

// The item at `index`.
UiElement* UiScrollList::getItem(s8 index) {
    UiElement* e = getLink(UI_LINK_CHILD);
    if (e != NULL) {
        if (index == 0) {
            return e;
        }
        u8 i = 1;
        do {
            e = e->getLink(UI_LINK_NEXT);
            if (i == index) {
                return e;
            }
            i++;
        } while (e != NULL);
    }
    return NULL;
}

// Removes the item at `index`, linking its neighbours to each other.
void UiScrollList::removeItem(s8 index) {
    ObjectRecord_Props* nextProps = NULL;
    Vec3f pos = getItem(0)->pos;
    UiElement* prev = getItem(index - 1);
    ObjectRecord_Props* props;
    UiElement* next;
    if (prev != NULL) {
        props = prev->props;
        next = getItem(index + 1);
        if (next != NULL) {
            nextProps = next->props;
            strcpy(nextProps->names[4], props->names[0]);
            strcpy(props->names[1], nextProps->names[0]);
            strcpy(props->names[5], nextProps->names[0]);
        } else {
            clearName(props->names[1]);
            clearName(props->names[5]);
        }
    } else {
        prev = this;
        props = this->props;
        next = getItem(index + 1);
        if (next != NULL) {
            nextProps = next->props;
            strcpy(nextProps->names[4], "NULL");
        }
        do { strcpy(props->names[UI_LINK_CHILD], nextProps->names[0]); } while (0);
    }
    if (prev != NULL) {
        prev->clearLinks();
    }
    if (next != NULL) {
        next->clearLinks();
    }
    placeItems(pos.y);
    getItem(index)->disappear();
    count--;
}
