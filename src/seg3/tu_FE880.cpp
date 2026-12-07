#include "common.h"
#include "types/unk_8012A510.h"
#include "types/unk_800B6950.h"
#include "types/unk_800BC418.h"
#include "types/unk_800C6CA0.h"
#include "types/unk_800C87D8.h"
#include "types/unk_800CC5A0.h"
#include "types/unk_800CE964.h"
#include "types/unk_800E84B4.h"
#include "types/unk_80001820.h"
#include "types/unk_801158A8.h"
#include "src/seg2/tu_94390.h"
#include "src/seg2/tu_967F0.h"
#include "src/seg2/tu_A2C70.h"
#include "src/seg2/tu_B00E0.h"
#include "src/seg2/tu_DBE20.h"

INCLUDE_RODATA("src/seg3/tu_FE880", D_8012A490);

// Blends the animated entity into animation `anim`.
static inline void blendTo(Unk_80001820* e, u16 anim) {
    e->blendAnim = anim;
    e->flags &= ~0x4E0000;
    e->flags |= 0x100000;
    e->flags |= 0x400000;
}

// Gains the focus: clears the entry, plays animations 0xC2 and 0xC3 and sound 0xEC; a key tells
// the hub (action 7).
void Unk_8012A510::vfunc60() {
    len = 0;
    name[0] = '\0';
    name2[0] = '\0';
    s32 anim = (u8)((Unk_800BC418*)obj)->data->func_800EB424(0xC2);
    if (anim != 0xFF) {
        obj->obj->animEntity->func_8001FEB8(anim);
    }
    anim = (u8)((Unk_800BC418*)obj)->data->func_800EB424(0xC3);
    if (anim != 0xFF) {
        blendTo(obj->obj->animEntity, anim);
    }
    vfunc44(0xEC);
    focused = 1;
    if (func_800E7650(3) != NULL) {
        D_80128010->func_800DD8D8(7);
    }
}

// Draws the item, then a key's caption ("\xNN": the character of code NN) or the field's name.
s32 Unk_8012A510::vfunc27() {
    char buf[0x100];
    f32 y;

    Unk_800B7570::vfunc27();
    Unk_801158A8* text = D_80129060;
    if (func_800E7650(8) != NULL) {
        strcpy(buf, func_80136E44());
        if (buf[0] == '\\' && buf[1] == 'x') {
            char num[4] = "";
            s32 i;
            for (i = 0; i < 4; i++) {
                if (buf[i + 2] == '\0') {
                    break;
                }
                num[i] = buf[i + 2];
            }
            sprintf(buf, "%c", (u8)atoi(num));
        }
        y = 0.0f;
    } else {
        strcpy(buf, name);
        y = 6.0f;
    }
    if (focused) {
        text->unk14 = 5;
    }
    text->unk14 = 1;
    text->scale = 1.0f;
    text->func_801142A0(buf, this, 0.0f, y, 0.5f);
    return 0;
}

// Pressed: plays animations 0xB7 and 0x4D; a key edits its field (link 8) or ends the entry.
void Unk_8012A510::vfunc62() {
    s32 anim = (u8)((Unk_800BC418*)obj)->data->func_800EB424(0xB7);
    if (anim != 0xFF) {
        obj->obj->animEntity->func_8001FEB8(anim);
    }
    anim = (u8)((Unk_800BC418*)obj)->data->func_800EB424(0x4D);
    if (anim != 0xFF) {
        blendTo(obj->obj->animEntity, anim);
    }
    Unk_8012A510* field = (Unk_8012A510*)func_800E7650(8);
    if (field != NULL) {
        if (strcmp(func_80136E44(), " END") == 0) {
            unk19C = 0;
            func_80136910();
        } else if (strcmp(func_80136E44(), "\\x27") == 0) {
            field->func_80136DBC();
        } else if (strcmp(func_80136E44(), "\\x26") == 0) {
            field->func_80136DE4(" ");
        } else {
            field->func_80136DE4(func_80136E44());
        }
    }
    vfunc44(0xED);
}

// Ends the entry on the screen that opened it: "SCEC" checks a secret code (shows "SCOK" or
// "SCNO"), "NGN" takes the player's name and, for "PAPERBOY"/"PAPERGIRL", switches the
// character; other screens take the name as their caption.
#ifdef NON_MATCHING
// differs: registers: the properties pointer and the field swap s0/s2
void Unk_8012A510::func_80136910() {
    Unk_800B6950* hub = D_80128010;
    Unk_800B8BC8* e = hub->prevFocus;
    Unk_800F1B78_Props* props = e->func_800FA8C4();
    Unk_8012A510* field = (Unk_8012A510*)hub->screen;
    if (strcmp(props->names[0], "SCEC") == 0) {
        Unk_800E84B4* cheats = D_80128620;
        if (cheats->func_800E888C(field->name)) {
            vfunc44(0x104);
            if (cheats->func_800E7E90(cheats->func_800E8758(field->name)->name, NULL) == 0) {
                return;
            }
            cheats->func_800E86F0(field->name)->apply(1);
            cheats->func_800E801C();
            D_80127310->func_800CC3B8("SCOK")->props->func_800E7990(0);
            D_80127310->func_800CC3B8("SCNO")->props->func_800E7990(1);
        } else {
            vfunc44(0xFB);
            D_80127310->func_800CC3B8("SCNO")->props->func_800E7990(0);
            D_80127310->func_800CC3B8("SCOK")->props->func_800E7990(1);
        }
    } else if (strcmp(props->names[0], "NGN") == 0) {
        Unk_800CE964* game = D_801274A0;
        game->func_800CE8E0(field->name);
        strcpy(props->text, field->name);
        if (strcmp(field->name, "PAPERBOY") == 0) {
            if (game->unk18 == 1) {
                s32 anim;
                e = D_80127310->func_800CC3B8("BY");
                e->obj->obj->animEntity->func_8001FEB8((u8)((Unk_800BC418*)e->obj)->data->func_800EB424(0xC0));
                anim = (u8)((Unk_800BC418*)e->obj)->data->func_800EB424(0xBD);
                blendTo(e->obj->obj->animEntity, anim);
                e = D_80127310->func_800CC3B8("BYWV");
                e->obj->obj->animEntity->func_8001FEB8((u8)((Unk_800BC418*)e->obj)->data->func_800EB424(0xC0));
                anim = (u8)((Unk_800BC418*)e->obj)->data->func_800EB424(0xBD);
                blendTo(e->obj->obj->animEntity, anim);
                vfunc44(0xEB);
                game->func_800CE8AC(0);
                ((Unk_800F1B78_Props2*)D_80127310->func_800CC3B8("NGG")->props)->func_800E7A18();
            }
        } else if (strcmp(field->name, "PAPERGIRL") == 0) {
            if (game->unk18 == 0) {
                s32 anim;
                e = D_80127310->func_800CC3B8("BYWV");
                e->obj->obj->animEntity->func_8001FEB8((u8)((Unk_800BC418*)e->obj)->data->func_800EB424(0xBE));
                anim = (u8)((Unk_800BC418*)e->obj)->data->func_800EB424(0xBF);
                blendTo(e->obj->obj->animEntity, anim);
                e = D_80127310->func_800CC3B8("BY");
                e->obj->obj->animEntity->func_8001FEB8((u8)((Unk_800BC418*)e->obj)->data->func_800EB424(0xBE));
                anim = (u8)((Unk_800BC418*)e->obj)->data->func_800EB424(0xBF);
                blendTo(e->obj->obj->animEntity, anim);
                vfunc44(0xEB);
                game->func_800CE8AC(1);
                ((Unk_800F1B78_Props2*)D_80127310->func_800CC3B8("NGG")->props)->func_800E7A18();
            }
        }
    } else {
        strcpy(props->text, field->name);
    }
}
#else
INCLUDE_ASM("src/seg3/tu_FE880", func_80136910);
INCLUDE_RODATA("src/seg3/tu_FE880", D_8012A4D0);
INCLUDE_RODATA("src/seg3/tu_FE880", D_8012A4D8);
INCLUDE_RODATA("src/seg3/tu_FE880", D_8012A4E0);
INCLUDE_RODATA("src/seg3/tu_FE880", D_8012A4E4);
INCLUDE_RODATA("src/seg3/tu_FE880", D_8012A4F0);
INCLUDE_RODATA("src/seg3/tu_FE880", D_8012A4F4);
INCLUDE_RODATA("src/seg3/tu_FE880", D_8012A4FC);
INCLUDE_RODATA("src/seg3/tu_FE880", D_8012A500);
#endif

void Unk_8012A510::func_80136D6C() {
    if (len != 0) {
        len--;
    }
}

void Unk_8012A510::func_80136D84(const char* text) {
    strcpy(name2, text);
}

void Unk_8012A510::func_80136DA0(const char* text) {
    strcpy(name, text);
}

void Unk_8012A510::func_80136DBC() {
    if (len != 0) {
        name[len - 1] = '\0';
        func_80136D6C();
    }
}

void Unk_8012A510::func_80136DE4(const char* text) {
    if (strlen(name) < 10) {
        strcat(name, text);
        len++;
    }
}

char* Unk_8012A510::func_80136E44() {
    return props->text;
}

// Loses the focus: plays animations 0xC4 and 0x4D.
void Unk_8012A510::vfunc61() {
    s32 anim = (u8)((Unk_800BC418*)obj)->data->func_800EB424(0xC4);
    if (anim != 0xFF) {
        obj->obj->animEntity->func_8001FEB8(anim);
    }
    anim = (u8)((Unk_800BC418*)obj)->data->func_800EB424(0x4D);
    if (anim != 0xFF) {
        blendTo(obj->obj->animEntity, anim);
    }
    focused = 0;
}

INCLUDE_RODATA("src/seg3/tu_FE880", D_8012A510);

#ifdef NON_MATCHING
// differs: matches; needs its atlas name (_._12Unk_8012A510)
Unk_8012A510::~Unk_8012A510() {
}
#else
INCLUDE_ASM("src/seg3/tu_FE880", func_80136EFC);
#endif

#ifdef NON_MATCHING
// differs: matches; needs the vtable's atlas name (_vt.12Unk_8012A510)
Unk_8012A510::Unk_8012A510() {
    unk19C = 0;
    len = 0;
    name[0] = '\0';
    name2[0] = '\0';
    focused = 0;
}
#else
INCLUDE_ASM("src/seg3/tu_FE880", func_80136F20);
#endif

s32 Unk_8012A510::vfunc63() {
    return 1;
}

s32 Unk_8012A510::vfunc65() {
    return 1;
}

s32 Unk_8012A510::vfunc67() {
    return 1;
}

s32 Unk_8012A510::vfunc69() {
    if (D_80128010->func_800DE7A0(this) != NULL) {
        unk19C = 1;
    }
    return 1;
}

void Unk_8012A510::vfunc24() {
    Unk_800B7570::vfunc24();
}

void Unk_8012A510::vfunc26(s32 dt) {
    obj->vfunc3(dt);
}

void Unk_8012A510::vfunc57() {
    Unk_800B7570::vfunc57();
    obj->obj->animEntity->flags |= 0x10000;
    s32 anim = (u8)((Unk_800BC418*)obj)->data->func_800EB424(0x4D);
    if (anim != 0xFF) {
        obj->obj->animEntity->func_8001FEB8(anim);
    }
}

void Unk_8012A510::func_80137080() {
    unk19C = 0;
}

void Unk_8012A510::func_80137088() {
    unk19C = 1;
}

u8 Unk_8012A510::func_80137094() {
    return len;
}

char* Unk_8012A510::func_801370A0() {
    return name;
}

void Unk_8012A510::func_801370A8() {
    len++;
}

void Unk_8012A510::vfunc74() {
}

void Unk_8012A510::vfunc73() {
}

void Unk_8012A510::vfunc72() {
}

void Unk_8012A510::vfunc71() {
}

void Unk_8012A510::vfunc68() {
}

void Unk_8012A510::vfunc70() {
}

void Unk_8012A510::vfunc66() {
}

void Unk_8012A510::vfunc64() {
}
