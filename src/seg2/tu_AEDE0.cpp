#include "common.h"
#include "types/unk_800B72C0.h"
#include "types/unk_800051A0.h"
#include "types/unk_800BC580.h"
#include "types/unk_800B6950.h"
#include "types/game.h"
#include "src/seg2/tu_94390.h"
#include "src/seg2/tu_9FDA0.h"
#include "src/seg2/tu_A2C70.h"
#include "src/seg2/tu_AEDE0.h"
#include "src/seg2/tu_DBE20.h"

INCLUDE_RODATA("src/seg2/tu_AEDE0", D_800B7150);

INCLUDE_RODATA("src/seg2/tu_AEDE0", D_800B7158);

#ifdef NON_MATCHING
// Marks every note "EMPTY".
static inline void clearEntries(Unk_800B72C0* menu) {
    u8 i = 0;
    do {
        strcpy(menu->entries[i].name, "EMPTY");
        menu->entries[i].pages = 0;
        i++;
    } while (i < 16);
}
#endif

#ifdef NON_MATCHING
// differs: the ROM keeps the colour 5 in a register (bnel); frame 8 bytes larger
// Lists the notes (number, name, pages) with the cursor's in colour 5, then the dialogue and
// the title.
s32 Unk_800B72C0::vfunc27() {
    f32 y = 7.0f;
    u8 i = 0;
    Unk_801158A8* text = D_80129060;
    text->scale = 0.8f;
    text->unk14 = 1;
    while (i < 16) {
        char buf[0x200];
        sprintf(buf, "%d.", i + 1);
        text->unkC = 0;
        if (i != cursor) {
            text->unk14 = 1;
        } else {
            text->unk14 = 5;
        }
        text->func_801156B4(buf, this, -5.0f, y, 1.5f);
        text->func_801156B4(entries[i].name, this, -3.5f, y, 1.5f);
        sprintf(buf, "%d", entries[i].pages);
        text->unkC = 1;
        text->func_801156B4(buf, this, 15.0f, y, 1.5f);
        i++;
        y -= 0.8f;
    }
    func_800E6BBC();
    text->unk14 = 3;
    text->unkC = 1;
    text->scale = 1.2f;
    text->func_801156B4("CONTROLLER PAK MENU", this, 5.0f, 9.0f, 1.5f);
    text->scale = 1.0f;
    return 0;
}
#else
INCLUDE_ASM("src/seg2/tu_AEDE0", func_800E6A00);
#endif

// Draws the free pages.
static inline void drawFreePages(Unk_800B72C0* menu, Unk_801158A8* text) {
    char buf[0x20];
    text->scale = 0.8f;
    sprintf(buf, "Free Pages %d", menu->freePages);
    text->unkC = 1;
    text->unk14 = 1;
    text->func_801156B4(buf, menu, 5.0f, -6.0f, 1.5f);
}

// The delete dialogue, or the free pages and the buttons' help.
void Unk_800B72C0::func_800E6BBC() {
    char buf[0x68];
    Unk_801158A8* text = D_80129060;
    text->unkC = 1;
    text->unk14 = 3;
    text->scale = 0.8f;
    switch (state) {
        case 0:
            sprintf(buf, "Delete file?");
            text->func_801156B4(buf, this, 5.0f, -6.0f, 1.5f);
            break;
        case 1:
            sprintf(buf, "File will be lost forever!");
            text->func_801156B4(buf, this, 5.0f, -6.0f, 1.5f);
            sprintf(buf, "Do you really want to delete it?");
            text->func_801156B4(buf, this, 5.0f, -7.0f, 1.5f);
            break;
        case 2:
            sprintf(buf, "Delete Aborted");
            text->func_801156B4(buf, this, 5.0f, -6.0f, 1.5f);
            break;
        case 3:
            sprintf(buf, "File deleted");
            text->func_801156B4(buf, this, 5.0f, -6.0f, 1.5f);
            break;
        default:
            drawFreePages(this, text);
            text->unk14 = 1;
            sprintf(buf, "Paperboy save uses 1 note, 12 pages");
            text->func_801156B4(buf, this, 5.0f, -7.0f, 1.5f);
            text->unk14 = 3;
            text->scale = 1.2f;
            text->func_801156B4("\x02:exit", this, 13.5f, -8.0f, 1.5f);
            text->unk14 = 2;
            text->func_801156B4("\x01:delete note", this, 0.0f, -8.0f, 1.5f);
            break;
    }
}

#ifdef NON_MATCHING
// differs: one saved register more (s7); the PBOY.1 test builds a flag
// Reads the pak's notes and free pages; a "PBOY.1" note shows only when it is a good save.
void Unk_800B72C0::func_800E6E74(Unk_800051A0* pak) {
    FileInfo info;
    s32 freeBlocks = 0;
    s32 err;
    u32 i;
    clearEntries(this);
    err = pak->vfunc7(&freeBlocks, NULL);
    freePages = 123;
    Unk_800E69AC* paks = D_80127954;
    if (err == 0) {
        i = 0;
        do {
            err = pak->vfunc9(i, &info);
            if (err == 0) {
                if (strcmp(info.name, "PBOY.1") == 0 && paks->func_800E65C4(&err) == 0) {
                } else {
                    strcpy(entries[i].name, info.name);
                    u32 pages = (u32)info.fileSize >> 8;
                    entries[i].pages = pages;
                    freePages -= pages;
                }
            }
            i++;
        } while (i < 16);
    }
    pak->func_80049B58(0);
}
#else
INCLUDE_ASM("src/seg2/tu_AEDE0", func_800E6E74);
#endif

INCLUDE_RODATA("src/seg2/tu_AEDE0", D_800B72A4);

INCLUDE_RODATA("src/seg2/tu_AEDE0", D_800B72AC);

INCLUDE_RODATA("src/seg2/tu_AEDE0", D_800B72B4);

#ifdef NON_MATCHING
// differs: the ROM keeps D_80128010/D_80127310 in two registers each
// The first time: asks to confirm. The second: deletes the note under the cursor.
// Asks to confirm the delete: the "MCB6" button gets the focus.
static inline void askConfirm(Unk_800B72C0* menu, Unk_800B6950* hub, Unk_800CC5A0* names) {
    menu->state = 1;
    menu->unk3A4 = 0;
    hub->func_800DE81C((Unk_800B7570*)names->func_800CC3B8("MCB6"));
}

void Unk_800B72C0::func_800E6FF8() {
    Unk_800B6950* hub = D_80128010;
    Unk_800CC5A0* names = D_80127310;
    if (unk3A4) {
        askConfirm(this, hub, names);
        return;
    }
    Unk_800E69AC* paks = D_80127954;
    char name[0x18];
    sprintf(name, entries[cursor].name);
    Unk_800051A0* pak = paks->func_800E641C();
    pak->vfunc5(name);
    Unk_800CC5A0* names2 = D_80127310;
    unk3A4 = 1;
    state = 3;
    ((Unk_800B8BC8*)names2->func_800CC3B8("MCB7"))->func_800FA530();
    ((Unk_800B8BC8*)names2->func_800CC3B8("MCB6"))->func_800FA530();
    hub->func_800DE81C((Unk_800B7570*)names->func_800CC3B8("MCB0"));
    func_800E6E74(pak);
}
#else
INCLUDE_ASM("src/seg2/tu_AEDE0", func_800E6FF8);
#endif

void Unk_800B72C0::vfunc60() {
    unk398 = 1;
    D_80127954->func_800E6830();
}

#ifdef NON_MATCHING
// differs: matches; kept asm: shares MCB7/MCB6 with func_800E6FF8
// Shows the delete buttons when the note under the cursor exists.
void Unk_800B72C0::func_800E716C() {
    Unk_800CC5A0* names = D_80127310;
    Unk_800051A0* pak = D_80127954->func_800E641C();
    FileInfo info;
    if (pak->vfunc9(cursor, &info) == 0) {
        ((Unk_800B8BC8*)names->func_800CC3B8("MCB7"))->func_800FA544();
        Unk_800B8BC8* no = (Unk_800B8BC8*)names->func_800CC3B8("MCB6");
        no->func_800FA544();
        D_80128010->func_800DE81C((Unk_800B7570*)no);
        state = 0;
    }
}
#else
INCLUDE_ASM("src/seg2/tu_AEDE0", func_800E716C);
#endif

#ifdef NON_MATCHING
// differs: matches; kept asm: shares MCB7/MCB6/MCB0 with func_800E6FF8
void Unk_800B72C0::func_800E7214() {
    Unk_800CC5A0* names = D_80127310;
    state = 2;
    ((Unk_800B8BC8*)names->func_800CC3B8("MCB7"))->func_800FA530();
    ((Unk_800B8BC8*)names->func_800CC3B8("MCB6"))->func_800FA530();
    Unk_800B6950* hub = D_80128010;
    hub->func_800DE81C((Unk_800B7570*)names->func_800CC3B8("MCB0"));
    unk3A4 = 1;
}
#else
INCLUDE_ASM("src/seg2/tu_AEDE0", func_800E7214);
#endif

#ifdef NON_MATCHING
// differs: matches; kept asm: shares MCB7/MCB6 with func_800E6FF8
void Unk_800B72C0::func_800E72A8() {
    Unk_800CC5A0* names = D_80127310;
    ((Unk_800B8BC8*)names->func_800CC3B8("MCB7"))->func_800FA530();
    ((Unk_800B8BC8*)names->func_800CC3B8("MCB6"))->func_800FA530();
}
#else
INCLUDE_ASM("src/seg2/tu_AEDE0", func_800E72A8);
#endif

s32 Unk_800B72C0::vfunc69() {
    if (cursor < 15) {
        cursor++;
    }
    return 1;
}

s32 Unk_800B72C0::vfunc67() {
    if (cursor != 0) {
        cursor--;
    }
    return 1;
}

void Unk_800B72C0::vfunc62() {
    Unk_800D991C* events = D_80127970;
    events->func_800D8A64((const char*)func_800E79BC(), 0x58, 0);
}

INCLUDE_RODATA("src/seg2/tu_AEDE0", D_800B72C0);

INCLUDE_RODATA("src/seg2/tu_AEDE0", D_800B731C);

#ifdef NON_MATCHING
// differs: matches; needs its atlas name (__12Unk_800B72C0, _vt.12Unk_800B72C0)
Unk_800B72C0::Unk_800B72C0() {
    cursor = 0;
    freePages = 0;
    unk398 = 0;
    refresh = 1;
    state = -1;
    unk3A4 = 1;
}
#else
INCLUDE_ASM("src/seg2/tu_AEDE0", func_800E7370);
#endif

void Unk_800B72C0::vfunc24() {
    Unk_800B7570::vfunc24();
}

// Re-reads the notes when asked to or when a pak is put in; times the delete result out.
void Unk_800B72C0::vfunc26(s32 dt) {
    obj->vfunc3(dt);
    Unk_800E69AC* paks = D_80127954;
    Unk_800051A0* pak = paks->func_800E641C();
    if (pak->state == 0 && refresh) {
        func_800E6E74(pak);
        refresh = 0;
    }
    if (pak->state == 0x13) {
        paks->func_800E67E4(1);
        func_800E6E74(pak);
    }
    if (state == 2 || state == 3) {
        D_801284A0 -= dt;
        if (D_801284A0 <= 0) {
            D_801284A0 = 2000;
            state = -1;
        }
    }
}

void Unk_800B72C0::func_800E74C4(Unk_801158A8* text) {
    drawFreePages(this, text);
}

#ifdef NON_MATCHING
// differs: matches; kept asm: shares EMPTY with func_800E6E74
void Unk_800B72C0::vfunc57() {
    Unk_800B7570::vfunc57();
    clearEntries(this);
}
#else
INCLUDE_ASM("src/seg2/tu_AEDE0", func_800E7548);
#endif

void Unk_800B72C0::func_800E75C0(s32 state) {
    this->state = state;
}

void Unk_800B72C0::vfunc74() {
}

void Unk_800B72C0::vfunc73() {
}

void Unk_800B72C0::vfunc72() {
}

void Unk_800B72C0::vfunc71() {
}

void Unk_800B72C0::vfunc68() {
}

void Unk_800B72C0::vfunc70() {
}

void Unk_800B72C0::vfunc66() {
}

void Unk_800B72C0::vfunc64() {
}

s32 Unk_800B72C0::vfunc65() {
    return 1;
}

s32 Unk_800B72C0::vfunc63() {
    return 1;
}

void Unk_800B72C0::vfunc61() {
    unk398 = 0;
}

#ifdef NON_MATCHING
// differs: matches; needs its atlas name (_._12Unk_800B72C0)
Unk_800B72C0::~Unk_800B72C0() {
}
#else
INCLUDE_ASM("src/seg2/tu_AEDE0", func_800E7620);
#endif
