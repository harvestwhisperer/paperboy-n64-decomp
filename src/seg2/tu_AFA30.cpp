#include "common.h"
#include "types/unk_800B7570.h"
#include "types/unk_800B6950.h"
#include "types/unk_800CC5A0.h"
#include "types/unk_80001820.h"
#include "types/unk_80000FA0.h"
#include "types/unk_800BC418.h"
#include "types/unk_800C6CA0.h"
#include "types/unk_800C87D8.h"
#include "src/seg2/tu_94390.h"
#include "src/seg2/tu_A2C70.h"
#include "src/seg2/tu_DBE20.h"

INCLUDE_RODATA("src/seg2/tu_AFA30", D_800B7540);

// The element's own use of Unk_800B8BC8 words the base names otherwise (0x4B..0x55, 0x7C).
#define FIELD(type, obj, off) (*(type*)((u8*)(obj) + (off)))

// Keeps the vtable's atlas name for asm users until the rename.
__asm__(".globl _vt.12Unk_800B7570\n.set _vt.12Unk_800B7570, D_800B7570\n");

// Link `slot`, looked up by its record's name on first use; the "back" link of a kind-3 element
// that ends a list (or whose links[8] is a kind-8 element) is the current screen's.
Unk_800B7570* Unk_800B7570::func_800E7650(s32 slot) {
    Unk_800B7570** link = &links[slot];
    Unk_800B7570_Props* rec;
    if (*link == NULL) {
        Unk_800CC5A0* names = D_80127310;
        rec = (Unk_800B7570_Props*)props;
        if (rec != NULL) {
            *link = (Unk_800B7570*)names->func_800CC3B8(rec->links[slot]);
        }
    }
    if (slot == UI_LINK_BACK && desc->unk64 == 3) {
        s32 last = FALSE;
        rec = (Unk_800B7570_Props*)props;
        if (func_800E79C8()) {
            last = TRUE;
        } else if (strcmp(rec->text, " END") == 0) {
            last = TRUE;
        }
        if (last) {
            return D_80128010->prevScreen;
        }
    }
    return *link;
}

INCLUDE_RODATA("src/seg2/tu_AFA30", D_800B7568);

INCLUDE_RODATA("src/seg2/tu_AFA30", D_800B756C);

INCLUDE_RODATA("src/seg2/tu_AFA30", D_800B7570);

// Writes `text` line by line (lines split at ' ' and '\n'), centred on the element.
#ifdef NON_MATCHING
void Unk_800B7570::func_800E7730(const char* text, f32 lineHeight) {  // differs: matches; its string comes before the vtable and its floats after (asm keeps them there)
    char delims[3] = " \n";
    Unk_801158A8* font = D_80129060;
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
        font->func_801142A0(line, this, 1.0f, y, 1.5f);
        y -= lineHeight;
        line = strtok(NULL, delims);
    }
}
#else
INCLUDE_ASM("src/seg2/tu_AFA30", func_800E7730);
#endif

#ifdef NON_MATCHING
void Unk_800B7570::func_800E787C(const char* name) {  // differs: matches; "EB1" comes before the vtable (asm keeps it there)
    if (name != NULL) {
        if (strcmp(name, "EB1") != 0) {
            strcpy(unk150, name);
        }
    } else {
        unk150[0] = '\0';
    }
}
#else
INCLUDE_ASM("src/seg2/tu_AFA30", func_800E787C);
#endif

// Shows this element and the ones after it.
#ifdef NON_MATCHING
void Unk_800B7570::func_800E78D8() {  // differs: the first call sets $a0 in its delay slot instead of the loop branch's
    Unk_800B7570* e = this;
    do {
        e->func_800FA544();
    } while ((e = e->func_800E7650(UI_LINK_NEXT)) != NULL);
}
#else
INCLUDE_ASM("src/seg2/tu_AFA30", func_800E78D8);
#endif

// Hides this element and the ones after it.
#ifdef NON_MATCHING
void Unk_800B7570::func_800E7918() {  // differs: the first call sets $a0 in its delay slot instead of the loop branch's
    Unk_800B7570* e = this;
    do {
        e->func_800FA530();
    } while ((e = e->func_800E7650(UI_LINK_NEXT)) != NULL);
}
#else
INCLUDE_ASM("src/seg2/tu_AFA30", func_800E7918);
#endif

void Unk_800B7570::func_800E7958(Vec3f* v) {
    FIELD(Vec3f, this, 0x7C).x = v->x;
    FIELD(Vec3f, this, 0x7C).y = v->y;
    FIELD(Vec3f, this, 0x7C).z = v->z;
}

void Unk_800B7570::func_800E7974(Vec3f* out) {
    out->x = FIELD(Vec3f, this, 0x7C).x;
    out->y = FIELD(Vec3f, this, 0x7C).y;
    out->z = FIELD(Vec3f, this, 0x7C).z;
}

void Unk_800B7570::func_800E7990(s32 value) {
    FIELD(s32, this, 0x50) = value;
}

void Unk_800B7570::func_800E7998(u8* rgba) {
    FIELD(u8, this, 0x4B) = rgba[0];
    FIELD(u8, this, 0x4C) = rgba[1];
    FIELD(u8, this, 0x4D) = rgba[2];
    FIELD(u8, this, 0x4E) = rgba[3];
}

Unk_800B7570_Props* Unk_800B7570::func_800E79BC() {
    return (Unk_800B7570_Props*)props;
}

// Whether links[8] is a kind-8 element.
#ifdef NON_MATCHING
s32 Unk_800B7570::func_800E79C8() {  // differs: kind == 8 is li/beq, not xori/beqz
    Unk_800B7570* e = func_800E7650(8);
    if (e != NULL && e->desc->unk64 == 8) {
        return TRUE;
    }
    return FALSE;
}
#else
INCLUDE_ASM("src/seg2/tu_AFA30", func_800E79C8);
#endif

s32 Unk_800B7570::func_800E7A04() {
    return desc->unk64 == 8;
}

void Unk_800B7570::func_800E7A18() {
    FIELD(u8, this, 0x55)++;
    if (FIELD(u8, this, 0x55) >= FIELD(u8, this, 0x54)) {
        FIELD(u8, this, 0x55) = 0;
    }
}

void Unk_800B7570::func_800E7A40() {
    s32 i;
    for (i = UI_LINK_COUNT - 1; i >= 0; i--) {
        links[i] = NULL;
    }
}

#ifdef NON_MATCHING
// differs: matches; needs its atlas name (_._12Unk_800B7570) and its base's (_._12Unk_800B9300)
Unk_800B7570::~Unk_800B7570() {
}
#else
INCLUDE_ASM("src/seg2/tu_AFA30", func_800E7A60);
#endif

Unk_800B7570::Unk_800B7570() {
    s32 i;
    for (i = UI_LINK_COUNT - 1; i >= 0; i--) {
        links[i] = NULL;
    }
    unk150[0] = '\0';
    flags |= 8;
}

s32 Unk_800B7570::vfunc27() {
    return Unk_800B8BC8::vfunc27();
}

// Plays the model's animation with id `id`, if it has one.
static inline void playAnim(Unk_800B7570* e, s32 id) {
    Unk_800BC580* m = e->obj;
    s32 count = m->obj->anims->numParts;
    s32 first = 0;
    u8 anim = ((Unk_800EB46C*)((Unk_800BC418*)m)->data)->func_800EB424(id);
    if (anim >= first && anim < count) {
        e->obj->obj->animEntity->flags |= 0x10000;
        e->obj->obj->animEntity->func_8001FEB8(anim);
    }
}

void Unk_800B7570::func_800E7AFC(s32 id) {
    playAnim(this, id);
}

void Unk_800B7570::vfunc76() {
    playAnim(this, 0x4D);
}

void Unk_800B7570::vfunc75() {
    playAnim(this, 0xB8);
}

void Unk_800B7570::vfunc24() {
    Unk_800B9300::vfunc24();
}

void Unk_800B7570::vfunc26(s32 steps) {
    Unk_800B9300::vfunc26(steps);
}

void Unk_800B7570::vfunc57() {
    Unk_800B9300::vfunc57();
    unk14C = 0;
}
