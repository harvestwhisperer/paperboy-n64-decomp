#include "common.h"
#include "types/unk_8012AF28.h"
#include "types/unk_800B6950.h"
#include "types/unk_800BC418.h"
#include "types/unk_800C6CA0.h"
#include "types/unk_800C87D8.h"
#include "types/unk_800CC5A0.h"
#include "types/unk_800F1B78.h"
#include "types/unk_800F1F80.h"
#include "types/unk_800F537C.h"
#include "types/unk_80001820.h"
#include "types/unk_801158A8.h"
#include "src/main/tu_DD50.h"
#include "src/seg2/tu_94390.h"
#include "src/seg2/tu_A2C70.h"
#include "src/seg2/tu_BA020.h"
#include "src/seg2/tu_CA860.h"
#include "src/seg2/tu_DBE20.h"
#include "src/seg3/tu_102110.h"

// The compiled constructor stores the vtable, which stays asm under its placeholder name.
asm(".set _vt.12Unk_8012AF28, D_8012AF28\n");

// Clears a link name. Defined first: its "NULL" heads the TU's .rodata.
static inline void clearName(char* name) {
    strcpy(name, "NULL");
}

// Counts the items that have a caption.
static inline void countItems(Unk_8012AF28* list) {
    list->count = 0;
    Unk_800B7570* e = list->func_800E7650(UI_LINK_CHILD);
    while (1) {
        if (e == NULL) break;
        if (e->props != NULL && e->props->text[0] != '\0') {
            list->count++;
        }
        if (e != NULL) {
            e = e->func_800E7650(UI_LINK_NEXT);
        }
    }
}

// Up: moves the selection up, scrolling the list when it leaves the shown rows.
s32 Unk_8012AF28::vfunc67() {
    u8 oldTop = top;
    countItems(this);
    if (selected != 0) {
        selected--;
    }
    if (selected < top) {
        top--;
        bottom--;
    }
    if (oldTop != top) {
        func_8013A0D0(-1);
    }
    func_8013A0D0(0);
    vfunc44(0xD8);
    return 1;
}

// Shows the "SCUA"/"SCDA" arrows moving when there are items above/below the selection.
void Unk_8012AF28::func_80139EC8() {
    Unk_800CC5A0* names = D_80127310;
    Unk_800B8BC8* arrow;
    if (selected != 0) {
        arrow = names->func_800CC3B8("SCUA");
        arrow->obj->obj->animEntity->func_8001FEB8(((Unk_800BC418*)arrow->obj)->data->func_800EB424(0xB7));
    } else {
        arrow = names->func_800CC3B8("SCUA");
        arrow->obj->obj->animEntity->func_8001FEB8(((Unk_800BC418*)arrow->obj)->data->func_800EB424(0xC1));
    }
    if (selected < count - 1) {
        arrow = names->func_800CC3B8("SCDA");
        arrow->obj->obj->animEntity->func_8001FEB8(((Unk_800BC418*)arrow->obj)->data->func_800EB424(0xB7));
    } else {
        arrow = names->func_800CC3B8("SCDA");
        arrow->obj->obj->animEntity->func_8001FEB8(((Unk_800BC418*)arrow->obj)->data->func_800EB424(0xC1));
    }
}

// Down: moves the selection down, scrolling the list when it leaves the shown rows.
s32 Unk_8012AF28::vfunc69() {
    u8 oldTop = top;
    countItems(this);
    if (selected >= count - 1) {
        return 0;
    }
    selected++;
    if (bottom < selected) {
        bottom++;
        top++;
    }
    if (oldTop != top) {
        func_8013A0D0(1);
    }
    func_8013A0D0(0);
    vfunc44(0xD8);
    return 1;
}

// Moves the items by `dir` rows and shows only the rows from top to bottom.
void Unk_8012AF28::func_8013A0D0(s8 dir) {
    Unk_800B7570* e = func_800E7650(UI_LINK_CHILD);
    if (e != NULL) {
        Vec3f pos = e->pos;
        pos.y += dir * spacing;
        e->vfunc32(&pos, 1);
        e->func_800FA544();
        if (!func_8013AAA8(0)) {
            e->func_800FA530();
        }
        u8 i = 1;
        while (1) {
            if (e == NULL) break;
            e = e->func_800E7650(UI_LINK_NEXT);
            if (e == NULL) break;
            pos = e->pos;
            pos.y += dir * spacing;
            e->vfunc32(&pos, 1);
            e->func_800FA544();
            if (!func_8013AAA8(i)) {
                e->func_800FA530();
            }
            i++;
        }
    }
    countItems(this);
    func_80139EC8();
}

// Inserts a new item (a "UI Static" for kind 0x11, else a "UI BUTTON") of description
// `desc`, named `name`, at `index`, linking it to its neighbours.
void Unk_8012AF28::func_8013A284(u8 index, s32 kind, const char* desc, const char* name, const char* link8) {
    Vec3f pos;
    char descName[8];
    Unk_800F1B78_Props* nextProps = NULL;
    Unk_800F537C* db = D_80128710;
    Unk_800F1B78* rec = D_801286D0->func_800F1C40(NULL);
    func_8000D270(descName, desc);
    rec->desc = db->func_800F5120(descName);
    if (kind == 0x11) {
        rec->func_800F1AF0("UI Static");
    } else {
        rec->func_800F1AF0("UI BUTTON");
    }
    rec->func_800F0EBC(1);
    rec->func_800F1AC0(0);
    Vec3f dir = { 1.0f, 0.0f, 0.0f };
    Vec3f up = { 0.0f, 0.0f, 1.0f };
    rec->func_800F14C0(&dir, &up);
    Unk_800B7570* first = func_8013A938(0);
    pos = first->pos;
    Unk_800B7570* next = func_8013A938(index);
    if (next != NULL) {
        nextProps = next->props;
    }
    Unk_800F1B78_Props* props = rec->props;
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
    Unk_800B7570* prev;
    Unk_800F1B78_Props* prevProps;
    if (index == 0) {
        strcpy(props->names[5], nextProps->names[0]);
        strcpy(nextProps->names[4], props->names[0]);
        strcpy(props->names[1], nextProps->names[0]);
        first = func_8013A938(0);
        prev = first->func_800E7650(8);
        prevProps = prev->props;
        strcpy(prevProps->names[UI_LINK_CHILD], props->names[0]);
    } else {
        prev = func_8013A938(index - 1);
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
    prev->func_800E7A40();
    if (next != NULL) {
        next->func_800E7A40();
    }
    first->func_800E7A40();
    Vec3f at;
    rec->func_800F1390(&at);
    at.x = pos.x;
    at.z = pos.z;
    rec->func_800F13B0(&at);
    D_80128010->func_800DCA68(rec, 0);
    func_8013A9B0(pos.y);
    count++;
}

// The item at `index`.
static inline Unk_800B7570* itemAt(Unk_8012AF28* list, s8 index) {
    Unk_800B7570* e = list->func_800E7650(UI_LINK_CHILD);
    if (e != NULL) {
        if (index == 0) {
            return e;
        }
        u8 i = 1;
        do {
            e = e->func_800E7650(UI_LINK_NEXT);
            if (i == index) {
                return e;
            }
            i++;
        } while (e != NULL);
    }
    return NULL;
}

// Places the items `spacing` apart downwards from height `y`.
static inline void placeItems(Unk_8012AF28* list, f32 y) {
    Unk_800B7570* e = list->func_800E7650(UI_LINK_CHILD);
    if (e != NULL) {
        u8 i = 0;
        Vec3f pos = e->pos;
        pos.y = y - i * list->spacing;
        e->vfunc32(&pos, 1);
        i = 1;
        while (1) {
            if (e == NULL) break;
            e = e->func_800E7650(UI_LINK_NEXT);
            if (e == NULL) break;
            pos = e->pos;
            pos.y = y - i * list->spacing;
            e->vfunc32(&pos, 1);
            i++;
        }
    }
}

// Removes the item at `index`, linking its neighbours to each other.
#ifdef NON_MATCHING
void Unk_8012AF28::func_8013A5B8(s8 index) {  // differs: s2/s3 swapped (the next item's properties, an index)
    Unk_800F1B78_Props* nextProps = NULL;
    Vec3f pos = itemAt(this, 0)->pos;
    Unk_800B7570* prev = itemAt(this, index - 1);
    Unk_800F1B78_Props* props;
    Unk_800B7570* next;
    if (prev != NULL) {
        props = prev->props;
        next = itemAt(this, index + 1);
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
        next = itemAt(this, index + 1);
        if (next != NULL) {
            nextProps = next->props;
            strcpy(nextProps->names[4], "NULL");
        }
        strcpy(props->names[UI_LINK_CHILD], nextProps->names[0]);
    }
    if (prev != NULL) {
        prev->func_800E7A40();
    }
    if (next != NULL) {
        next->func_800E7A40();
    }
    placeItems(this, pos.y);
    itemAt(this, index)->func_800FA530();
    count--;
}
#else
INCLUDE_ASM("src/seg3/tu_102110", func_8013A5B8);
#endif

Unk_800B7570* Unk_8012AF28::func_8013A938(s8 index) {
    return itemAt(this, index);
}

void Unk_8012AF28::func_8013A9B0(f32 y) {
    placeItems(this, y);
}

// Whether item `index` is in the shown rows.
s32 Unk_8012AF28::func_8013AAA8(u8 index) {
    return index >= top && index <= bottom;
}

s32 Unk_8012AF28::vfunc65() {
    vfunc44(0xD8);
    return 1;
}

s32 Unk_8012AF28::vfunc63() {
    vfunc44(0xD8);
    return 1;
}

void Unk_8012AF28::vfunc61() {
}

void Unk_8012AF28::vfunc60() {
    func_80139EC8();
    Unk_800B7570* items = func_800E7650(UI_LINK_CHILD);
    if (items != NULL) {
        D_80128010->func_800DE81C(items);
    }
}

INCLUDE_RODATA("src/seg3/tu_102110", D_8012AF28);

// Draws the caption.
s32 Unk_8012AF28::vfunc27() {
    Unk_800B7570::vfunc27();
    Unk_801158A8* text = D_80129060;
    text->scale = 1.0f;
    if (props != NULL) {
        char* caption = props->text;
        if (caption != NULL) {
            text->func_801156B4(caption, this, 0.0f, 0.0f, 1.5f);
            text->unk14 = 1;
        }
    }
    return 0;
}

#ifdef NON_MATCHING
Unk_8012AF28::~Unk_8012AF28() {  // differs: matches; needs its atlas name (_._12Unk_8012AF28)
}
#else
INCLUDE_ASM("src/seg3/tu_102110", func_8013AC00);
#endif

Unk_8012AF28::Unk_8012AF28() {
    selected = 0;
    count = 0;
    top = 0;
    bottom = 2;
    spacing = 0.0f;
}

void Unk_8012AF28::vfunc24() {
    Unk_800B7570::vfunc24();
}

void Unk_8012AF28::vfunc26(s32 steps) {
    obj->vfunc3(steps);
}

// The type-3 properties block's rows shown at a time.
u8 Unk_8012AF28::func_8013ACBC() {
    return ((Unk_800F1B78_Props3*)props)->unk58;
}

// The type-3 properties block's spacing (its unk54 word holds a float here).
f32 Unk_8012AF28::func_8013ACCC() {
    return *(f32*)&((Unk_800F1B78_Props3*)props)->unk54;
}

// Lays out the list element `e` (a kind-8 element) again.
void func_8013ACDC(Unk_800B7570* e) {
    ((Unk_8012AF28*)e)->func_8013A0D0(0);
}

u8 Unk_8012AF28::func_8013ACF8() {
    countItems(this);
    return count;
}

void Unk_8012AF28::vfunc57() {
    Unk_800B7570::vfunc57();
    count = 0;
    top = 0;
    bottom = func_8013ACBC() - 1;
    spacing = func_8013ACCC();
}

u8 Unk_8012AF28::func_8013ADAC() {
    return selected;
}

void Unk_8012AF28::vfunc74() {
}

void Unk_8012AF28::vfunc73() {
}

void Unk_8012AF28::vfunc72() {
}

void Unk_8012AF28::vfunc71() {
}

void Unk_8012AF28::vfunc68() {
}

void Unk_8012AF28::vfunc70() {
}

void Unk_8012AF28::vfunc66() {
}

void Unk_8012AF28::vfunc64() {
}

void Unk_8012AF28::vfunc62() {
}
