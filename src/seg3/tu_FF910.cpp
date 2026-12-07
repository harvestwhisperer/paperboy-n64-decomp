#include "common.h"
#include "types/unk_8012AC58.h"
#include "types/game.h"
#include "types/unk_8004a6ac.h"
#include "types/unk_8004b74c.h"
#include "types/unk_800B4860.h"
#include "types/unk_800B6950.h"
#include "types/unk_800BC418.h"
#include "types/unk_800BC580.h"
#include "types/unk_800C6CA0.h"
#include "types/unk_800C87D8.h"
#include "types/unk_800CC5A0.h"
#include "types/unk_800CE964.h"
#include "types/unk_800D991C.h"
#include "types/unk_800DA834.h"
#include "types/unk_800F79A8.h"
#include "types/unk_80001820.h"
#include "types/unk_801158A8.h"
#include "src/main/tu_DD50.h"
#include "src/main/tu_4C370.h"
#include "src/seg2/tu_94390.h"
#include "src/seg2/tu_94AA0.h"
#include "src/seg2/tu_967F0.h"
#include "src/seg2/tu_9FDA0.h"
#include "src/seg2/tu_A2C70.h"
#include "src/seg2/tu_A80B0.h"
#include "src/seg2/tu_CA860.h"
#include "src/seg2/tu_DBE20.h"
#include "src/seg3/tu_FF910.h"

INCLUDE_RODATA("src/seg3/tu_FF910", D_8012AA20);

// func_80139BFC, also inlined into slot 27: the level's name on "OVMM".
static inline void drawName(Unk_8012AC58* self, const char* name) {
    char buf[0x68];
    strcpy(buf, name);
    Unk_801158A8* text = D_80129060;
    text->unkC = 1;
    text->unk14 = 5;
    text->scale = 1.7f;
    if (self->shown || self->turning) {
        ((Unk_800B7570*)D_80127310->func_800CC3B8("OVMM"))->func_800E7730(name, 1.6f);
    }
}

// func_80139B64: places "SBHP" 4 above `pos`.
static inline void placeSBHP(Vec3f* pos) {
    Unk_800B8BC8* e = D_80127310->func_800CC3B8("SBHP");
    Vec3f p = *pos;
    p.y += 4.0;
    p.z = 1.0f;
    e->vfunc32(&p, 1);
}

// func_80139A84, also inlined into slot 26: advances the four arrows.
static inline void updateArrows(s32 dt) {
    Unk_800CC5A0* names = D_80127310;
    Unk_800B8BC8* e = names->func_800CC3B8("LRAR");
    e->vfunc26(dt);
    e = names->func_800CC3B8("LGAR");
    e->vfunc26(dt);
    e = names->func_800CC3B8("RRAR");
    e->vfunc26(dt);
    e = names->func_800CC3B8("RGAR");
    e->vfunc26(dt);
}

// Blends the animated entity into animation `anim`.
static inline void blendTo(Unk_80001820* e, u16 anim) {
    e->blendAnim = anim;
    e->flags &= ~0x4E0000;
    e->flags |= 0x100000;
    e->flags |= 0x400000;
}

// Whether GameSubContext::func_80008F50 of the current level is 3 or more and above the byte at
// 0x15C.
static inline s32 beatenLevel(GameSubContext* sub) {
    s32 r = FALSE;
    if ((s8)sub->func_80008F50((u8)sub->unkE4) >= 3) {
        r = *(u8*)&sub->pad15C < (s8)sub->func_80008F50((u8)sub->unkE4);
    }
    return r;
}

// A UI element by name.
static inline Unk_800B7570* element(const char* name) {
    return (Unk_800B7570*)D_80127310->func_800CC3B8(name);
}

// The level code in a sign's properties.
static inline char* levelCode(Unk_800B7570* e) {
    return ((Unk_800F1B78_Props4*)e->props)->unk6C;
}

// Draws the arrow to link 6 and the one to link 7: open ("RRAR") or closed ("RGAR", with the
// points the level needs and, for 3 s after a refused turn, "GET n more").
#ifdef NON_MATCHING
// differs: registers and scheduling: the link 7 element kept in s1
void Unk_8012AC58::func_801375E0() {
    Vec3f pos = {0.0f, 0.0f, 1.0f};
    char text[0x20];
    char code[8];
    GameSubContext* sub = D_8006AB10;
    pos.x = -11.0f;
    if (func_800E7650(6) != NULL) {
        Unk_800B8BC8* e = D_80127310->func_800CC3B8("LRAR");
        e->func_800FA544();
        e->vfunc32(&pos, 1);
        e->vfunc27();
        e->func_800FA530();
    }
    Unk_800B4860* levels = D_80127330;
    Unk_800B7570* next = func_800E7650(7);
    if (next != NULL) {
        s32 show = TRUE;
        func_8000D270(code, levelCode(next));
        Unk_800CDEF0* level = levels->func_800CD808(code);
        u32 index = levels->func_800CD788(code);
        u8 i = index;
        s32 open = sub->unk24[i] != 0;
        s32 known = levels->func_800CDA14(i) != 0;
        if ((i == 12 || i == 19) && D_801274A0->unk20[(u8)(index - 1)] == 0 && sub->unk5EC == -1) {
            open = FALSE;
            show = FALSE;
        }
        pos.x = 11.5f;
        if (!open) {
            if (known) {
                Unk_800B8BC8* e = D_80127310->func_800CC3B8("RGAR");
                e->func_800FA544();
                e->vfunc32(&pos, 1);
                e->vfunc27();
                e->func_800FA530();
                if (show) {
                    u32 need = level->func_800CDE24();
                    sprintf(text, "%d", need);
                    Unk_801158A8* t = D_80129060;
                    t->scale = 1.5f;
                    t->unk14 = 5;
                    t->unkC = 1;
                    t->func_801156B4("NEED", e, 0.5f, 0.8f, 1.5f);
                    t->func_801156B4(text, e, 0.5f, -0.8f, 1.5f);
                    if (D_80127960 != 0) {
                        Vec3f boxPos;
                        Vec3f markPos;
                        e = D_80127310->func_800CC3B8("TBOX");
                        e->func_800FA544();
                        memset(&boxPos, 0, sizeof(boxPos));
                        boxPos.x = 0.0f;
                        boxPos.y = -1.0f;
                        boxPos.z = -5.0f;
                        e->vfunc32(&boxPos, 1);
                        e->vfunc27();
                        e->func_800FA530();
                        t->unkC = 0;
                        t->unk14 = 3;
                        t->scale = 2.5f;
                        t->func_801156B4("GET", this, -2.0f, 1.7f, 8.0f);
                        sprintf(text, "%d", need - sub->unk94);
                        t->unkC = 2;
                        t->scale = 2.7f;
                        t->func_801156B4(text, this, 1.0f, -1.25f, 8.0f);
                        t->unkC = 1;
                        e = D_80127310->func_800CC3B8("MBOX");
                        e->func_800FA544();
                        memset(&markPos, 0, sizeof(markPos));
                        markPos.x = 1.5f;
                        markPos.y = -1.0f;
                        markPos.z = 10.0f;
                        e->vfunc32(&markPos, 1);
                        e->vfunc27();
                        e->func_800FA530();
                    }
                }
            }
        } else {
            Unk_800B8BC8* e = D_80127310->func_800CC3B8("RRAR");
            e->func_800FA544();
            e->vfunc32(&pos, 1);
            e->vfunc27();
            e->func_800FA530();
        }
    }
}
#else
INCLUDE_RODATA("src/seg3/tu_FF910", D_8012AA58);
INCLUDE_RODATA("src/seg3/tu_FF910", D_8012AA64);
INCLUDE_ASM("src/seg3/tu_FF910", func_801375E0);
INCLUDE_RODATA("src/seg3/tu_FF910", D_8012AA70);
INCLUDE_RODATA("src/seg3/tu_FF910", D_8012AA78);
INCLUDE_RODATA("src/seg3/tu_FF910", D_8012AA7C);
INCLUDE_RODATA("src/seg3/tu_FF910", D_8012AA84);
INCLUDE_RODATA("src/seg3/tu_FF910", D_8012AA88);
INCLUDE_RODATA("src/seg3/tu_FF910", D_8012AA8C);
INCLUDE_RODATA("src/seg3/tu_FF910", D_8012AA90);
INCLUDE_RODATA("src/seg3/tu_FF910", D_8012AA94);
INCLUDE_RODATA("src/seg3/tu_FF910", D_8012AA98);
INCLUDE_RODATA("src/seg3/tu_FF910", D_8012AA9C);
INCLUDE_RODATA("src/seg3/tu_FF910", D_8012AAA0);
INCLUDE_RODATA("src/seg3/tu_FF910", D_8012AAA4);
INCLUDE_RODATA("src/seg3/tu_FF910", D_8012AAA8);
INCLUDE_RODATA("src/seg3/tu_FF910", D_8012AAAC);
INCLUDE_RODATA("src/seg3/tu_FF910", D_8012AAB0);
INCLUDE_RODATA("src/seg3/tu_FF910", D_8012AAB4);
INCLUDE_RODATA("src/seg3/tu_FF910", D_8012AAB8);
INCLUDE_RODATA("src/seg3/tu_FF910", D_8012AABC);
INCLUDE_RODATA("src/seg3/tu_FF910", D_8012AAC8);
#endif

// Draws the level's medal (record unk140: 0 none, 1 bronze, 2 silver, 3 gold) and "+n".
#ifdef NON_MATCHING
// differs: registers and scheduling of the prologue; 4 instructions short
void Unk_8012AC58::func_80137AD0() {
    Unk_800B8BC8* medal = NULL;
    Vec3f pos = {0.0f, -8.0f, 1.0f};
    char code[8];
    s32 points = 0;
    GameSubContext* sub = D_8006AB10;
    Unk_801158A8* t = D_80129060;
    func_8000D270(code, levelCode(this));
    Unk_800CAFA0* rec = &sub->unk98[(u8)D_80127330->func_800CD788(code)];
    t->unk14 = 1;
    t->scale = 1.3f;
    Unk_800B8BC8* box = D_80127310->func_800CC3B8("DUMY");
    switch (rec->unk140) {
        case 0:
            points = 0;
            medal = D_80127310->func_800CC3B8("UABL");
            break;
        case 1:
            points = 1;
            t->unk14 = 6;
            medal = D_80127310->func_800CC3B8("UABZ");
            t->func_801156B4("BRONZE", box, 0.5f, -8.5f, 1.5f);
            break;
        case 2:
            points = 2;
            t->unk14 = 1;
            medal = D_80127310->func_800CC3B8("UASR");
            t->func_801156B4("SILVER", box, 0.5f, -8.2f, 1.5f);
            break;
        case 3:
            points = 3;
            t->unk14 = 5;
            medal = D_80127310->func_800CC3B8("UAGD");
            t->func_801156B4("GOLD", box, 0.5f, -8.2f, 1.5f);
            break;
    }
    if (points != 0) {
        Vec3f markPos = {-10.0f, -6.6f, 0.0f};
        char text[8];
        Unk_800B8BC8* e = D_80127310->func_800CC3B8("MBOX");
        e->vfunc32(&markPos, 1);
        sprintf(text, "+%d", points);
        t->scale = 1.6f;
        t->func_801156B4(text, e, -1.2f, 0.1f, 1.5f);
        e->func_800FA544();
        e->vfunc27();
        e->func_800FA530();
    }
    medal->vfunc32(&pos, 1);
    medal->func_800FA544();
    medal->vfunc27();
    medal->func_800FA530();
}
#else
INCLUDE_ASM("src/seg3/tu_FF910", func_80137AD0);
INCLUDE_RODATA("src/seg3/tu_FF910", D_8012AB08);
INCLUDE_RODATA("src/seg3/tu_FF910", D_8012AB14);
INCLUDE_RODATA("src/seg3/tu_FF910", D_8012AB18);
INCLUDE_RODATA("src/seg3/tu_FF910", D_8012AB1C);
INCLUDE_RODATA("src/seg3/tu_FF910", D_8012AB20);
INCLUDE_RODATA("src/seg3/tu_FF910", D_8012AB24);
INCLUDE_RODATA("src/seg3/tu_FF910", D_8012AB28);
INCLUDE_RODATA("src/seg3/tu_FF910", D_8012AB2C);
INCLUDE_RODATA("src/seg3/tu_FF910", D_8012AB30);
INCLUDE_RODATA("src/seg3/tu_FF910", D_8012AB34);
#endif

// Draws the level's counts ("TOTAL", the points, "n of m") and "LEVEL COMPLETE!".
#ifdef NON_MATCHING
// differs: matches; shares its literals ("%d", "TOTAL", "DUMY", "MBOX") with parked functions
void Unk_8012AC58::func_80137DD4(Unk_8004A6AC* save, Unk_800CAFA0* rec, Unk_800CDEF0* level, s32 index) {
    char buf[0x20];
    s32 got;
    Unk_801158A8* t = D_80129060;
    GameSubContext* sub = D_8006AB10;
    Unk_800B8BC8* box = D_80127310->func_800CC3B8("DUMY");
    D_80128720->func_800F74A4(save, index);
    if (save->unk0 == 0) {
        got = D_80127330->levels[index]->unk20;
    } else {
        got = save->func_8004A620();
    }
    s32 total = D_80127330->levels[index]->unk2C;
    t->unkC = 1;
    t->scale = 1.3f;
    t->unk14 = 1;
    sprintf(buf, "TOTAL");
    t->func_801142A0(buf, box, 9.2f, 7.75f, 5.0f);
    sprintf(buf, "%d", sub->unk94);
    t->unk14 = 3;
    t->func_801142A0(buf, box, 10.5f, 5.95f, 5.0f);
    t->unkC = 1;
    if (total == 0) {
        got = 0;
    }
    t->unkC = 2;
    t->unk14 = 3;
    t->scale = 1.5f;
    sprintf(buf, "%d", got);
    t->func_801142A0(buf, box, -8.0f, -5.5f, 5.0f);
    t->unkC = 0;
    t->scale = 1.3f;
    sprintf(buf, "of %d", total);
    t->func_801142A0(buf, box, -10.0f, -7.5f, 5.0f);
    if (got >= total && D_80127960 == 0 && D_80127964 == 0 && D_801481F4 == 0 && D_801481F8 == 0) {
        t->unkC = 1;
        t->func_801142A0("LEVEL", box, 0.0f, 1.0f, 1.5f);
        t->func_801142A0("COMPLETE!", box, 0.0f, -1.0f, 1.5f);
    }
    Vec3f a = {-8.0f, -6.6f, 0.0f};
    Vec3f b = {8.0f, 7.0f, 0.0f};
    box = D_80127310->func_800CC3B8("MBOX");
    box->func_800FA544();
    box->vfunc32(&a, 1);
    box->vfunc27();
    box->vfunc32(&b, 1);
    box->vfunc27();
    box->func_800FA530();
}
#else
INCLUDE_ASM("src/seg3/tu_FF910", func_80137DD4);
INCLUDE_RODATA("src/seg3/tu_FF910", D_8012AB58);
INCLUDE_RODATA("src/seg3/tu_FF910", D_8012AB64);
INCLUDE_RODATA("src/seg3/tu_FF910", D_8012AB70);
INCLUDE_RODATA("src/seg3/tu_FF910", D_8012AB74);
INCLUDE_RODATA("src/seg3/tu_FF910", D_8012AB78);
INCLUDE_RODATA("src/seg3/tu_FF910", D_8012AB7C);
INCLUDE_RODATA("src/seg3/tu_FF910", D_8012AB80);
INCLUDE_RODATA("src/seg3/tu_FF910", D_8012AB84);
INCLUDE_RODATA("src/seg3/tu_FF910", D_8012AB88);
INCLUDE_RODATA("src/seg3/tu_FF910", D_8012AB8C);
INCLUDE_RODATA("src/seg3/tu_FF910", D_8012AB90);
#endif

// Draws "SCORE" and "TOTAL" with the record's score and the level table's total.
#ifdef NON_MATCHING
// differs: matches; shares its literals ("%d", "TOTAL", "DUMY") with parked functions
void Unk_8012AC58::func_80138170(Unk_800CAFA0* rec) {
    char buf[0x20];
    Unk_801158A8* t = D_80129060;
    s32 score = rec->entries[0].unk0;
    s32 total = D_80127330->func_800CD6E8();
    Unk_800B8BC8* box = D_80127310->func_800CC3B8("DUMY");
    t->unkC = 1;
    t->unk14 = 1;
    t->scale = 1.3f;
    strcpy(buf, "SCORE");
    t->func_801142A0(buf, box, -11.0f, -8.5f, 1.5f);
    strcpy(buf, "TOTAL");
    t->func_801142A0(buf, box, -11.0f, -10.0f, 1.5f);
    t->unkC = 0;
    t->unk14 = 2;
    sprintf(buf, "%d", score);
    t->func_801142A0(buf, box, -7.0f, -8.5f, 1.5f);
    sprintf(buf, "%d", total);
    t->func_801142A0(buf, box, -7.0f, -10.0f, 1.5f);
}
#else
INCLUDE_ASM("src/seg3/tu_FF910", func_80138170);
#endif

// Draws the sign while it is shown or turning: the arrows, the name, the info panel, the counts
// or the medal, and the button prompts.
#ifdef NON_MATCHING
// differs: registers and scheduling; 2 instructions short
s32 Unk_8012AC58::vfunc27() {
    Vec3f pos;
    char code[8];
    Unk_800B4860* levels = D_80127330;
    s32 visible = FALSE;
    if ((shown && D_801481F4 == 0) || turning) {
        visible = TRUE;
    }
    if (visible) {
        pos.x = 0.0f;
        pos.y = -0.7f;
        pos.z = -9.0f;
        vfunc32(&pos, 1);
        if (unk18C) {
            f32 scale = func_800F9FEC();
            func_800F9FCC(scale * 1.5714285f);
            Unk_800B7570::vfunc27();
            func_800F9FCC(scale);
        }
        func_801375E0();
        Unk_801158A8* t = D_80129060;
        t->scale = 1.0f;
        func_8000D270(code, levelCode(this));
        Unk_800CDEF0* level = levels->func_800CD808(code);
        drawName(this, level->unk0);
        GameSubContext* sub = D_8006AB10;
        u32 index = levels->func_800CD788(code);
        Unk_800CAFA0* rec = &sub->unk98[index];
        Unk_8004A6AC* save = &rec->slots;
        if (shown) {
            D_80127310->func_800CC3B8("INFO");
            t->unk14 = 1;
            t->scale = 0.6f;
            Unk_800B7570* info = func_800E7650(5);
            if (info != NULL) {
                func_801386F4(info, index);
            }
        }
        t->scale = 0.8f;
        if (sub->unk24[(u8)index] != 0 && (shown == 1 || turning)) {
            if (level->unk24 == 0) {
                func_80137DD4(save, rec, level, index);
            } else if (level->unk24 != 7) {
                D_80129060->scale = 1.3f;
                if (index != 0) {
                    func_80137AD0();
                }
            }
        }
        Unk_800B8BC8* box = D_80127310->func_800CC3B8("DUMY");
        Vec3f zero;
        memset(&zero, 0, sizeof(zero));
        box->vfunc32(&zero, 1);
        t->scale = 1.7f;
        t->unk14 = 1;
        char button[7] = "\x02:MENU";
        t->func_801142A0(button, box, 8.7f, -8.5f, 1.5f);
        button[2] = 'G';
        button[3] = 'O';
        button[4] = '\0';
        button[0] = 1;
        t->func_801142A0(button, box, 10.0f, -6.5f, 1.5f);
    }
    return 0;
}
#else
INCLUDE_ASM("src/seg3/tu_FF910", func_80138320);
INCLUDE_RODATA("src/seg3/tu_FF910", D_8012ABBC);
INCLUDE_RODATA("src/seg3/tu_FF910", D_8012ABC4);
INCLUDE_RODATA("src/seg3/tu_FF910", D_8012ABC8);
INCLUDE_RODATA("src/seg3/tu_FF910", D_8012ABCC);
INCLUDE_RODATA("src/seg3/tu_FF910", D_8012ABD0);
INCLUDE_RODATA("src/seg3/tu_FF910", D_8012ABD4);
INCLUDE_RODATA("src/seg3/tu_FF910", D_8012ABD8);
INCLUDE_RODATA("src/seg3/tu_FF910", D_8012ABDC);
INCLUDE_RODATA("src/seg3/tu_FF910", D_8012ABE0);
INCLUDE_RODATA("src/seg3/tu_FF910", D_8012ABE4);
INCLUDE_RODATA("src/seg3/tu_FF910", D_8012ABE8);
INCLUDE_RODATA("src/seg3/tu_FF910", D_8012ABEC);
INCLUDE_RODATA("src/seg3/tu_FF910", D_8012ABF0);
#endif

// The info panel: the medal of a finished level, else "DAMT", the coins found ("CN1".."CN3")
// and, for 3 s after a refused turn, "GET n" more coins.
#ifdef NON_MATCHING
// differs: registers and scheduling; 4 instructions short
void Unk_8012AC58::func_801386F4(Unk_800B7570* info, s8 index) {
    Unk_800B8BC8* medal = NULL;
    char code[8];
    Vec3f pos;
    GameSubContext* sub = D_8006AB10;
    func_8000D270(code, levelCode(info));
    s32 done = 0;
    u32 i = D_80127330->func_800CD788(code);
    Unk_800CAFA0* rec = &sub->unk98[i];
    pos.x = 0.0f;
    pos.z = 1.0f;
    pos.y = -9.0f;
    if (sub->unk24[(u8)index] != 0) {
        done = sub->unk24[(u8)i] != 0;
    }
    if (done) {
        switch (rec->unk140) {
            case 0:
                medal = D_80127310->func_800CC3B8("DABL");
                break;
            case 1:
                medal = D_80127310->func_800CC3B8("DABZ");
                break;
            case 2:
                medal = D_80127310->func_800CC3B8("DASR");
                break;
            case 3:
                medal = D_80127310->func_800CC3B8("DAGD");
                break;
        }
        medal->vfunc32(&pos, 1);
        medal->func_800FA544();
        medal->vfunc27();
        medal->func_800FA530();
    } else {
        Unk_800B8BC8* e = D_80127310->func_800CC3B8("DAMT");
        e->vfunc32(&pos, 1);
        e->func_800FA544();
        e->vfunc27();
        e->func_800FA530();
        Unk_801158A8* t = D_80129060;
        char coin[2];
        t->unk14 = 1;
        t->scale = 1.0f;
        coin[0] = 7;
        coin[1] = '\0';
        if (sub->func_80008D78(0, index)) {
            e = D_80127310->func_800CC3B8("CN1");
            e->vfunc32(&pos, 1);
            e->func_800FA544();
            e->vfunc27();
            e->func_800FA530();
        }
        if (sub->func_80008D78(1, index)) {
            e = D_80127310->func_800CC3B8("CN2");
            e->vfunc32(&pos, 1);
            e->func_800FA544();
            e->vfunc27();
            e->func_800FA530();
        }
        if (sub->func_80008D78(2, index)) {
            e = D_80127310->func_800CC3B8("CN3");
            e->vfunc32(&pos, 1);
            e->func_800FA544();
            e->vfunc27();
            e->func_800FA530();
        }
        if (D_80127964 != 0) {
            Vec3f boxPos;
            char text[0x20];
            e = D_80127310->func_800CC3B8("TBOX");
            e->func_800FA544();
            memset(&boxPos, 0, sizeof(boxPos));
            boxPos.x = 0.0f;
            boxPos.y = -1.0f;
            boxPos.z = -5.0f;
            e->vfunc32(&boxPos, 1);
            e->vfunc27();
            e->func_800FA530();
            t->unkC = 0;
            t->unk14 = 3;
            t->scale = 2.5f;
            t->func_801156B4("GET", this, -2.0f, 1.7f, 8.0f);
            sprintf(text, "%d", 3 - (s8)sub->func_80008F50((u8)index));
            t->func_801156B4(text, this, -2.0f, -1.0f, 8.0f);
            sprintf(text, "%c", 7);
            t->unk14 = 1;
            t->func_801156B4(text, this, 1.0f, -1.0f, 8.0f);
        }
    }
}
#else
INCLUDE_ASM("src/seg3/tu_FF910", func_801386F4);
#endif

// Advances the model and the arrows, the prompt timers and the turn animations.
#ifdef NON_MATCHING
// differs: the byte at 0x15C loads into s0, not v1
void Unk_8012AC58::vfunc26(s32 dt) {
    obj->vfunc3(dt);
    if (shown) {
        D_8006B5E0 = (D_8006B5E0 + 1) & 0x3FF;
        GameSubContext* sub = D_8006AB10;
        updateArrows(dt);
        if (strcmp(sub->unk110, func_800E79BC()->names[0]) == 0) {
            if (D_801481FC != 0) {
                if (beatenLevel(sub)) {
                    D_80148204 += dt;
                    if (D_80148204 > 500) {
                        D_80148204 = 0;
                        D_80148200 = D_80148200 == 0;
                    }
                }
            }
        }
        if (D_80127960 != 0) {
            D_80127960 -= dt;
            if (D_80127960 < 0) {
                D_80127960 = 0;
            }
        }
        if (D_80127964 != 0) {
            D_80127964 -= dt;
            if (D_80127964 < 0) {
                D_80127964 = 0;
            }
        }
    }
    if (turning && obj->obj->animEntity->func_8001FBD4()) {
        D_801481F4 = 0;
        turning = 0;
        D_801481F8 = 1;
    }
    if (shown && D_801481F8) {
        s32 kind = D_801481F0;
        if (kind == 0) {
            obj->obj->animEntity->func_8001FEB8((u8)((Unk_800BC418*)obj)->data->func_800EB424(0xC8));
            u8 anim = ((Unk_800BC418*)obj)->data->func_800EB424(0x4D);
            blendTo(obj->obj->animEntity, anim);
            unk18C = 1;
        } else if (kind == 1) {
            obj->obj->animEntity->func_8001FEB8((u8)((Unk_800BC418*)obj)->data->func_800EB424(0xC6));
            u8 anim = ((Unk_800BC418*)obj)->data->func_800EB424(0x4D);
            blendTo(obj->obj->animEntity, anim);
            unk18C = 1;
        } else if (kind == 2) {
            obj->obj->animEntity->func_8001FEB8((u8)((Unk_800BC418*)obj)->data->func_800EB424(0xCC));
            u8 anim = ((Unk_800BC418*)obj)->data->func_800EB424(0x4D);
            blendTo(obj->obj->animEntity, anim);
            unk18C = 1;
        } else if (kind == 3) {
            obj->obj->animEntity->func_8001FEB8((u8)((Unk_800BC418*)obj)->data->func_800EB424(0xCA));
            u8 anim = ((Unk_800BC418*)obj)->data->func_800EB424(0x4D);
            blendTo(obj->obj->animEntity, anim);
            unk18C = 1;
        }
        D_801481F8 = 0;
    }
}
#else
INCLUDE_ASM("src/seg3/tu_FF910", func_80138C08);
#endif

// Gains the focus: becomes the hub's shown sign, starts the idle animation, event 0x7A.
#ifdef NON_MATCHING
// differs: the byte at 0x15C loads into s0, not v1
void Unk_8012AC58::vfunc60() {
    D_80127960 = 0;
    D_80127964 = 0;
    D_80128010->unk5C = this;
    GameSubContext* sub = D_8006AB10;
    shown = 1;
    if (D_801481F8 == 0 && D_801481F4 == 0) {
        unk18C = 1;
        Unk_80001820* e = obj->obj->animEntity;
        e->func_8001FEB8((u8)((Unk_800BC418*)obj)->data->func_800EB424(0x4D));
    }
    Unk_800D991C* events = D_80127970;
    events->func_800D8A64(func_800E79BC()->names[0], 0x7A, 0);
    if (strcmp(sub->unk110, func_800E79BC()->names[0]) == 0) {
        if (D_801481FC == 0) {
            if (beatenLevel(sub)) {
                D_801481FC = 1;
            }
        }
    }
}
#else
INCLUDE_ASM("src/seg3/tu_FF910", func_80138F98);
#endif

// Pressed: starts the level if it is open (or the cheat unk120 is set).
#ifdef NON_MATCHING
// differs: the level index is masked once, not at each call; registers
void Unk_8012AC58::vfunc62() {
    char code[8];
    s32 go = TRUE;
    Unk_800F1B78_Props4* p = (Unk_800F1B78_Props4*)props;
    GameSubContext* sub = D_8006AB10;
    Unk_800B4860* levels = D_80127330;
    func_8000D270(code, p->unk6C);
    u32 i = levels->func_800CD788(code);
    strcpy(sub->unk17C, p->unk6C);
    s32 locked = FALSE;
    if (sub->unk24[(u8)i] == 0 || levels->func_800CDA14((u8)i) == 0) {
        locked = TRUE;
    }
    if (locked) {
        go = FALSE;
    }
    if (levels->func_800CCAAC((u8)i) == 0) {
        go = FALSE;
    }
    if (sub->unk120) {
        go = TRUE;
    }
    if (go) {
        vfunc44(0x106);
        strcpy(sub->unk110, func_800E7650(0)->func_800E79BC()->names[0]);
        sub->unk128 = 0;
        if (strcmp(p->unk6C, "STTutor") == 0) {
            D_8006AB10->unk128 = 1;
        }
        D_801282B0->func_800E29B8();
        D_80127950->func_800DA210();
        sub->unkF0 = 0x25;
        D_80076D20->func_8004B928(0x25, 0);
        func_80139264();
    }
}
#else
INCLUDE_ASM("src/seg3/tu_FF910", func_801390CC);
#endif

// Finds the first level along links 7 (else 4) that is not open yet.
void Unk_8012AC58::func_80139264() {
    char code[8];
    D_80127958 = -1;
    D_8012795C = 0;
    Unk_800B7570* e = func_800E7650(7);
    if (e == NULL) {
        e = func_800E7650(4);
    }
    s32 searching = TRUE;
    while (e != NULL && searching) {
        Unk_800F1B78_Props4* p = (Unk_800F1B78_Props4*)e->props;
        func_8000D270(code, p->unk6C);
        u32 i = D_80127330->func_800CD788(code);
        if (D_8006AB10->unk24[(u8)i] == 0) {
            D_80127958 = i;
            strcpy(D_80127968, p->names[0]);
            searching = FALSE;
            D_8012795C = 0;
        }
        e = e->func_800E7650(7);
    }
}

// Action 3: turns to link 7 if that level can be entered, else flashes "RGAR" and shows the
// points still needed for 3 s.
#ifdef NON_MATCHING
// differs: registers and scheduling; 2 instructions short
s32 Unk_8012AC58::vfunc63() {
    char code[8];
    GameSubContext* sub = D_8006AB10;
    D_80127964 = 0;
    Unk_800B7570* next = func_800E7650(7);
    if (next != NULL) {
        if (D_801481F4 != 0 || D_801481F8 != 0) {
            return 0;
        }
        s32 go = TRUE;
        s32 hidden = FALSE;
        func_8000D270(code, levelCode(next));
        Unk_800B4860* levels = D_80127330;
        u32 index = levels->func_800CD788(code);
        u8 i = index;
        if (levels->func_800CDA14(i) == 0) {
            hidden = D_8006AB10->unk120 < 1;
        }
        if (hidden) {
            go = FALSE;
        }
        if (sub->unk24[(u8)index] == 0) {
            go = FALSE;
        }
        if (levels->func_800CCAAC(i) == 0) {
            go = FALSE;
        }
        if (sub->unk120) {
            go = TRUE;
        }
        if (!go) {
            element("RGAR")->vfunc62();
            vfunc44(0xFB);
            D_80127960 = 3000;
            return 0;
        }
        turning = 1;
        D_801481F4 = 1;
        D_801481F0 = 1;
        obj->obj->animEntity->func_8001FEB8((u8)((Unk_800BC418*)obj)->data->func_800EB424(0xC5));
        obj->obj->animEntity->flags &= ~0x40000;
        element("RRAR")->vfunc62();
        vfunc44(0xFD);
        return 1;
    }
    vfunc44(0xFB);
    return 0;
}
#else
INCLUDE_ASM("src/seg3/tu_FF910", func_8013937C);
#endif

// Action 1: turns to link 6.
#ifdef NON_MATCHING
// differs: registers: the found element's copy; delay-slot use
s32 Unk_8012AC58::vfunc65() {
    D_80127960 = 0;
    D_80127964 = 0;
    if (func_800E7650(6) != NULL) {
        if (D_801481F4 != 0 || D_801481F8 != 0) {
            element("LGAR")->vfunc62();
            return 0;
        }
        turning = 1;
        D_801481F4 = 1;
        D_801481F0 = 0;
        obj->obj->animEntity->func_8001FEB8((u8)((Unk_800BC418*)obj)->data->func_800EB424(0xC7));
        obj->obj->animEntity->flags &= ~0x40000;
        element("LRAR")->vfunc62();
        vfunc44(0xFD);
        return 1;
    }
    vfunc44(0xFB);
    return 0;
}
#else
INCLUDE_ASM("src/seg3/tu_FF910", func_801395CC);
#endif

// Action 5: turns to link 4.
s32 Unk_8012AC58::vfunc67() {
    vfunc44(0xD8);
    if (func_800E7650(4) != NULL) {
        if (D_801481F4 == 0 && D_801481F8 == 0) {
            turning = 1;
            D_801481F4 = 1;
            obj->obj->animEntity->func_8001FEB8((u8)((Unk_800BC418*)obj)->data->func_800EB424(0xCB));
            obj->obj->animEntity->flags &= ~0x40000;
            D_801481F0 = 2;
            vfunc44(0xFD);
            return 1;
        }
    }
    return 0;
}

// Action 7: turns to link 5 if that level can be entered, else shows the coins still needed.
#ifdef NON_MATCHING
// differs: registers and scheduling; 1 instruction short
s32 Unk_8012AC58::vfunc69() {
    char code[8];
    s32 go = TRUE;
    GameSubContext* sub = D_8006AB10;
    D_80127960 = 0;
    D_80127964 = 0;
    vfunc44(0xD8);
    Unk_800B7570* next = func_800E7650(5);
    if (next != NULL) {
        if (D_801481F4 != 0 || D_801481F8 != 0) {
            return 0;
        }
        s32 hidden = FALSE;
        func_8000D270(code, levelCode(next));
        Unk_800B4860* levels = D_80127330;
        u32 index = levels->func_800CD788(code);
        if (levels->func_800CDA14((u8)index) == 0) {
            hidden = D_8006AB10->unk120 == 0;
        }
        if (hidden) {
            go = FALSE;
        }
        s32 closed = FALSE;
        if (sub->unk24[(u8)index] == 0) {
            closed = sub->unk120 == 0;
        }
        if (closed) {
            go = FALSE;
        }
        if (!go) {
            vfunc44(0xFB);
            D_80127964 = 3000;
            return 0;
        }
        turning = 1;
        D_801481F4 = 1;
        obj->obj->animEntity->func_8001FEB8((u8)((Unk_800BC418*)obj)->data->func_800EB424(0xC9));
        obj->obj->animEntity->flags &= ~0x40000;
        D_801481F0 = 3;
        vfunc44(0xFD);
        return 1;
    }
    return 0;
}
#else
INCLUDE_ASM("src/seg3/tu_FF910", func_80139800);
#endif

void Unk_8012AC58::vfunc61() {
    shown = 0;
}

INCLUDE_RODATA("src/seg3/tu_FF910", D_8012AC58);

#ifdef NON_MATCHING
// differs: matches; needs its atlas name (_._12Unk_8012AC58)
Unk_8012AC58::~Unk_8012AC58() {
}
#else
INCLUDE_ASM("src/seg3/tu_FF910", func_801399F0);
#endif

#ifdef NON_MATCHING
// differs: matches; needs the vtable's atlas name (_vt.12Unk_8012AC58)
Unk_8012AC58::Unk_8012AC58() {
}
#else
INCLUDE_ASM("src/seg3/tu_FF910", func_80139A14);
#endif

void Unk_8012AC58::vfunc24() {
    Unk_800B7570::vfunc24();
}

void Unk_8012AC58::func_80139A64() {
    D_80129060->scale = 1.3f;
}

void Unk_8012AC58::func_80139A7C() {
}

void Unk_8012AC58::func_80139A84(s32 dt) {
    updateArrows(dt);
}

void Unk_8012AC58::func_80139B64(Vec3f* pos) {
    placeSBHP(pos);
}

void Unk_8012AC58::func_80139BF4() {
}

void Unk_8012AC58::func_80139BFC(const char* text) {
    drawName(this, text);
}

void Unk_8012AC58::func_80139C90() {
}

// Hidden: everything back to rest, the model on animation 0x4D.
void Unk_8012AC58::vfunc57() {
    Unk_800B7570::vfunc57();
    shown = 0;
    turning = 0;
    D_801481F4 = 0;
    unk18C = 0;
    Unk_80001820* e = obj->obj->animEntity;
    D_801481F8 = 0;
    D_801481FC = 0;
    e->flags |= 0x10000;
    D_80127960 = 0;
    D_80127964 = 0;
    e->func_8001FEB8((u8)((Unk_800BC418*)obj)->data->func_800EB424(0x4D));
}

void Unk_8012AC58::func_80139D30() {
    D_80127960 = 0;
    D_80127964 = 0;
}

char* Unk_8012AC58::func_80139D44() {
    return D_80127968;
}

void Unk_8012AC58::func_80139D50(const char* name) {
    strcpy(D_80127968, name);
}

s32 Unk_8012AC58::func_80139D74() {
    return D_8012795C;
}

s8 Unk_8012AC58::func_80139D84() {
    return D_80127958;
}

void Unk_8012AC58::vfunc74() {
}

void Unk_8012AC58::vfunc73() {
}

void Unk_8012AC58::vfunc72() {
}

void Unk_8012AC58::vfunc71() {
}

void Unk_8012AC58::vfunc68() {
}

void Unk_8012AC58::vfunc70() {
}

void Unk_8012AC58::vfunc66() {
}

void Unk_8012AC58::vfunc64() {
}
