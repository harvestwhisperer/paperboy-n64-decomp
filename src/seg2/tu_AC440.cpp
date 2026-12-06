#include "common.h"
#include "types/game.h"
#include "types/app.h"
#include "types/unk_800050C0.h"
#include "types/unk_800B7128.h"
#include "types/unk_800B7090.h"
#include "types/unk_800B6950.h"
#include "types/unk_800CC5A0.h"
#include "types/unk_800D5E54.h"
#include "src/main/tu_7FE0.h"
#include "src/main/tu_8660.h"
#include "src/seg2/tu_94390.h"
#include "src/seg2/tu_967F0.h"
#include "src/seg2/tu_9D0B0.h"
#include "src/seg2/tu_9FDA0.h"
#include "src/seg2/tu_A2C70.h"
#include "src/seg2/tu_AC440.h"

#define SAVE_FILE "PBOY.1"
#define SAVE_SIZE 0xC00

INCLUDE_RODATA("src/seg2/tu_AC440", D_800B6F50);

INCLUDE_RODATA("src/seg2/tu_AC440", D_800B6F58);

// The first controller port with a controller, or 0.
static inline u8 firstPort(Unk_800E69AC* self) {
    N64ControllerSystem* sys = self->paks->system;
    s32 i = 0;
    do {
        u8 port = i;
        if (sys->isJoyport(port)) {
            return port;
        }
        i++;
    } while ((u8)i < 4);
    return 0;
}

// Whether the first controller's pak is present and its file system is usable.
static inline s32 pakReady(Unk_800E69AC* self) {
    Unk_800051A0* pak = self->func_800E641C();
    N64ControllerSystem* sys = D_8006AB04->unk48->vfunc13();
    self->func_800E623C();
    ControllerDevice* dev = sys->entries[0];
    s32 ready;
    if (dev == NULL || !dev->pakInit()) {
        ready = FALSE;
    } else {
        ready = pak->state == 0;
    }
    return ready;
}

// Asks to delete the save file (modes 4 and 5) when it is there.
#ifdef NON_MATCHING
// differs: the save-file object's construction and the branch layout
void Unk_800E69AC::func_800E4060() {
    Unk_800B7090 file;
    Unk_800B6950* ui = D_80128010;
    Unk_800051A0* pak = func_800E641C();
    switch (mode) {
        case 4:
            if (pak->vfunc5(SAVE_FILE)) {
                ui->func_800DE878();
                ui->func_800DE8F4(0x37);
            } else {
                func_800E4DF8();
            }
            break;
        case 5:
            if (pak->vfunc5(SAVE_FILE)) {
                ui->func_800DE878();
                ui->func_800DE8F4(0x2B);
            } else {
                func_800E4BD4();
            }
            break;
    }
}
#else
INCLUDE_ASM("src/seg2/tu_AC440", func_800E4060);
#endif

// Handles a screen's result code; nonzero leaves the menu.
#ifdef NON_MATCHING
// differs: draft; the switch's case blocks are laid out differently (0x498 vs 0x42C)
s32 Unk_800E69AC::func_800E4184(s32 result) {
    Unk_800B6950* ui = D_80128010;
    GameSubContext* sub = D_8006AB10;
    Unk_800051A0* pak = func_800E641C();
    switch (result) {
        case 0x56: {
            s32 ok = FALSE;
            if (!func_800E47AC() && !func_800E46D0()) {
                ok = func_800E6750() != 0;
            }
            if (!ok) {
                ui->func_800DE878();
                ui->func_800DE8F4(9);
                return 0;
            }
            ui->func_800DE878();
            ui->func_800DE8F4(0xB);
            return 0;
        }
        case 0x6D:
            busy = 0;
            break;
        case 0x6B:
            busy = 0;
            sub->func_8000843C();
            ui->func_800DE878();
            ui->func_800DE8F4(0xB);
            return 0;
        case 0x5C:
        case 0x66:
        case 0x67:
        case 0x68:
        case 0x69:
        case 0x6A:
            busy = 0;
        case 0x3D:
            ui->func_800DE878();
            ui->func_800DE8F4(0xD);
            return 0;
        case 0x63:
            mode = 4;
            func_800E4898();
            return 0;
        case 0x64:
            func_800E4DF8();
            return 0;
        case 0x5E:
            if (D_8006AB10->unk8 == 0) {
                func_800E5CE8();
                return 0;
            }
            mode = 1;
            ui->func_800DE878();
            ui->func_800DE8F4(6);
            return 0;
        case 0x61:
            mode = 5;
            func_800E4898();
            return 0;
        case 0x5D:
            mode = 3;
            func_800E4898();
            return 0;
        case 0x59:
            if (D_8006AB10->unk8 == 0) {
                func_800E5CE8();
                return 0;
            }
            mode = 1;
            ui->func_800DE878();
            ui->func_800DE8F4(6);
            return 0;
        case 0x58:
            mode = 2;
            func_800E4898();
            return 0;
        case 0x4E:
            switch (mode) {
                case 4:
                    func_800E4DF8();
                    unkC1C = pak->flag;
                    pak->flag = 0;
                    break;
                case 5:
                    func_800E4BD4();
                    return 0;
                default:
                    busy = 0;
                    D_80128010->result = 0x4D;
                    break;
                case 1:
                    ui->func_800DE878();
                    func_800E5BB8();
                    return 0;
            }
            break;
        case 0x62:
            func_800E4BD4();
            return 0;
        case 0x53:
        case 0x57:
            busy = 0;
            ui->func_800DE878();
            ui->func_800DE8F4(0xB);
            return 0;
        case 0x54:
            if (D_8006AB10->unk8 == 0) {
                ui->func_800DE878();
                func_800E5BB8();
                return 0;
            }
        case 0x55:
            mode = 1;
            ui->func_800DE878();
            ui->func_800DE8F4(6);
            return 0;
        case 0x52:
            mode = 1;
            func_800E4898();
            return 0;
        case 0x4A:
            ui->func_800DE878();
            ui->func_800DE8F4(0x25);
            return 0;
        case 0x43:
            mode = 5;
            func_800E4060();
            return 0;
        case 0x65:
            mode = 4;
            func_800E4060();
            return 0;
        case 0x36:
            unkC1C = pak->flag;
            pak->flag = 0;
            mode = 2;
            strcpy(screen, "MCLG");
            func_800E5CE8();
            return 0;
        case 0x37:
            unkC1C = pak->flag;
            pak->flag = 0;
            mode = 3;
            strcpy(screen, "M2LG");
            func_800E5CE8();
            return 0;
        case 0x5A:
            mode = 2;
            D_80128010->func_800DE878();
            D_80128010->func_800DE8F4(0x16);
            return 0;
        case 0x5B:
            busy = 0;
            mode = 2;
            D_80128010->func_800DE878();
            D_80128010->func_800DCED4(screen);
            break;
        case 0x5F:
            mode = 3;
            D_80128010->func_800DE878();
            D_80128010->func_800DE8F4(0x16);
            return 0;
        case 0x60:
            busy = 0;
            mode = 3;
            D_80128010->func_800DE878();
            D_80128010->func_800DCED4(screen);
            break;
        case 0x3A:
            busy = 0;
            D_80128010->result = 0x35;
            break;
        case 0x3B:
            func_800E5B98();
            return 0;
        case 0x3E:
            return 1;
        case 0x45:
            ui->func_800DE878();
            busy = 0;
            if (unkC0C != 0) {
                sub->func_8000843C();
                ui->func_800DE8F4(0xB);
                unkC0C = 0;
                break;
            }
            ui->func_800DE8F4(0xD);
            return 0;
        case 0x44:
            unkC0C = 1;
            mode = 5;
            ui->func_800DE878();
            ui->func_800DCED4("SGF0");
            break;
        case 0x3C:
            strcpy(screen, "M2LG");
            ui->func_800DE878();
            mode = 4;
            ui->func_800DCED4("SGF0");
            break;
        case 0x4B:
        case 0x4C:
            D_80128010->func_800DE878();
            D_80128010->func_800DCED4(screen);
            break;
    }
    return 0;
}
#else
INCLUDE_ASM("src/seg2/tu_AC440", func_800E4184);
#endif

INCLUDE_RODATA("src/seg2/tu_AC440", D_800B6F68);

INCLUDE_RODATA("src/seg2/tu_AC440", D_800B6F70);

INCLUDE_RODATA("src/seg2/tu_AC440", jtbl_800B6F78);

// Whether the pak holds no save file but has files: nonzero when it can't be read.
#ifdef NON_MATCHING
// differs: the pak check's branches and the result's register
s32 Unk_800E69AC::func_800E45B0() {
    s32 files = 0;
    if (pakReady(this)) {
        Unk_800051A0* pak = func_800E641C();
        s32 err = pak->vfunc7(&files, NULL);
        if (files == 0) {
            return err == 0;
        }
        if (err != 0) {
            return FALSE;
        }
        return pak->vfunc4(SAVE_FILE) != 0;
    }
    return FALSE;
}
#else
INCLUDE_ASM("src/seg2/tu_AC440", func_800E45B0);
#endif

// Whether the pak is too full for the save file (fewer than 12 free pages, or 16 files).
#ifdef NON_MATCHING
// differs: loop and branch layout of the page count
s32 Unk_800E69AC::func_800E46D0() {
    FileInfo info;
    s32 files = 0;
    Unk_800051A0* pak = func_800E641C();
    if (!pak->vfunc4(SAVE_FILE)) {
        return FALSE;
    }
    u32 pages = 123;
    if (pak->vfunc7(&files, NULL) != 0) {
        return pages < 12;
    }
    for (u32 i = 0; i < 16; i++) {
        if (pak->vfunc9(i, &info) == 0) {
            pages -= (u32)info.fileSize >> 8;
        }
    }
    if ((u32)files >= 16) {
        return TRUE;
    }
    return pages < 12;
}
#else
INCLUDE_ASM("src/seg2/tu_AC440", func_800E46D0);
#endif

// Whether the pak was swapped (status 10 after a change): remembers it in unkC20.
#ifdef NON_MATCHING
// differs: the status tests' branch order
s32 Unk_800E69AC::func_800E47AC() {
    s32 buf[2];
    Unk_800051A0* pak = func_800E641C();
    u8 port = func_800E64A8();
    pak->vfunc8(buf);
    s32 state = pak->state;
    s32 status = paks->system->tryInitAccessory(&pak->pfs, port);
    if (state != 0x13 || unkC20 != 0) {
        if (unkC20 == 0) {
            goto check;
        }
        if (status == 10) {
            unkC20 = 1;
            return 1;
        }
        if (status == 1) {
            goto check;
        }
    }
    unkC20 = 0;
    if (D_80127700->func_800D5D3C()) {
        unkC1C = 0;
    } else {
        unkC1C = 1;
    }
check:
    if (status == 10) {
        unkC20 = 1;
        return 1;
    }
    if (status != 1) {
        unkC20 = 0;
    }
    return 0;
}
#else
INCLUDE_ASM("src/seg2/tu_AC440", func_800E47AC);
#endif

// Opens the screen that starts mode `mode` (whether the pak is present picks which).
#ifdef NON_MATCHING
// differs: cross-jumped calls and the mode tests' layout
void Unk_800E69AC::func_800E4898() {
    Unk_800B6950* ui = D_80128010;
    s32 ok = func_800E641C()->vfunc3();
    if (ok == 0) {
        busy = 0;
        unkC20 = 0;
    }
    if (mode == 1) {
        if (D_8006AB10->unk8 != 0) {
            D_8006AB10->unkC = mode;
        }
        if (ok == 0) {
            ui->func_800DE878();
            ui->func_800DE8F4(8);
        } else {
            ui->func_800DE878();
            ui->func_800DE8F4(5);
        }
    } else if (mode == 2) {
        if (ok == 0) {
            ui->func_800DE878();
            ui->func_800DE8F4(0x17);
        } else {
            ui->func_800DE878();
            ui->func_800DE8F4(0x14);
        }
    } else if (mode == 3) {
        if (ok == 0) {
            ui->func_800DE878();
            ui->func_800DE8F4(0x21);
        } else {
            ui->func_800DE878();
            ui->func_800DE8F4(0x1E);
        }
    } else if (mode == 5) {
        if (ok == 0) {
            ui->func_800DE878();
            ui->func_800DE8F4(0x26);
        } else {
            ui->func_800DE878();
            ui->func_800DE8F4(0x27);
        }
    } else if (mode == 4) {
        if (ok == 0) {
            ui->func_800DE878();
            ui->func_800DE8F4(0x34);
        } else {
            ui->func_800DE878();
            ui->func_800DE8F4(0x35);
        }
    }
}
#else
INCLUDE_ASM("src/seg2/tu_AC440", func_800E4898);
#endif

// Loads the game from the pak and goes to the level select ("LV1").
#ifdef NON_MATCHING
// differs: branch layout and the file object's frame
void Unk_800E69AC::func_800E4A34() {
    Unk_800B7090 file;
    Unk_800B6950* ui = D_80128010;
    s32 err = file.vfunc18(func_800E641C(), SAVE_FILE, 2, 0, SAVE_SIZE);
    if (!func_800E65C4(&err)) {
        err = 1;
    }
    if (err == 0) {
        GameSubContext* sub = D_8006AB10;
        sub->func_8000843C();
        func_800E5684();
        busy = 0;
        ui->func_800DE878();
        // Unk_801274A0 has no fields at 0xA4/0xA8 yet (reported).
        *(s32*)((u8*)D_801274A0 + 0xA8) = 0;
        *(s32*)((u8*)D_801274A0 + 0xA4) = 1;
        func_800CE410(D_801274A0);
        ui->func_800DCED4("LV1");
        ui->func_800DE81C((Unk_800B7570*)D_80127310->func_800CC3B8(sub->unk110));
        err = file.close();
    } else if (mode == 2) {
        ui->func_800DE878();
        ui->func_800DE8F4(0x15);
    } else if (mode == 3) {
        ui->func_800DE878();
        ui->func_800DE8F4(0x1F);
    } else {
        ui->func_800DE878();
        ui->func_800DCED4("LGF1");
    }
}
#else
INCLUDE_ASM("src/seg2/tu_AC440", func_800E4A34);
#endif

// Saves the game to the pak (mode 5).
#ifdef NON_MATCHING
// differs: branch layout of the checks
void Unk_800E69AC::func_800E4BD4() {
    Unk_800B7090 file;
    Unk_800B6950* ui = D_80128010;
    Unk_800051A0* pak = func_800E641C();
    if (func_800E47AC()) {
        ui->func_800DE878();
        ui->func_800DE8F4(0x2D);
    } else if (func_800E46D0()) {
        ui->func_800DE878();
        ui->func_800DE8F4(0x2C);
    } else if (!pakReady(this)) {
        busy = 0;
        unkC1C = 0;
        ui->func_800DE878();
        ui->func_800DE8F4(0x29);
    } else if (!pak->vfunc4(SAVE_FILE)) {
        ui->func_800DE878();
        ui->func_800DE8F4(0x2A);
    } else {
        if (file.vfunc18(pak, SAVE_FILE, 1, 0, SAVE_SIZE) == 0
            && (func_800E5044(), file.writeAt(0, save, SAVE_SIZE) == 0)) {
            busy = 0;
            ui->func_800DE878();
            ui->func_800DE8F4(0x28);
        } else {
            ui->func_800DE878();
            ui->func_800DE8F4(0x2B);
        }
        file.close();
    }
}
#else
INCLUDE_ASM("src/seg2/tu_AC440", func_800E4BD4);
#endif

// Saves the game to the pak (mode 4).
#ifdef NON_MATCHING
// differs: register allocation and branch layout of the checks
void Unk_800E69AC::func_800E4DF8() {
    Unk_800B7090 file;
    mode = 4;
    Unk_800B6950* ui = D_80128010;
    Unk_800051A0* pak = func_800E641C();
    busy = 1;
    if (func_800E47AC()) {
        ui->func_800DE878();
        ui->func_800DE8F4(0x30);
        func_800E6330();
    } else if (func_800E46D0()) {
        ui->func_800DE878();
        ui->func_800DE8F4(0x33);
    } else if (!pakReady(this)) {
        busy = 0;
        unkC1C = 0;
        ui->func_800DE878();
        ui->func_800DE8F4(0x32);
    } else if (!pak->vfunc4(SAVE_FILE)) {
        ui->func_800DE878();
        ui->func_800DE8F4(0x2E);
    } else {
        if (file.vfunc18(pak, SAVE_FILE, 1, 0, SAVE_SIZE) == 0
            && (func_800E5044(), file.writeAt(0, save, SAVE_SIZE) == 0)) {
            busy = 0;
            ui->func_800DE878();
            ui->func_800DE8F4(0x38);
        } else {
            ui->func_800DE878();
            ui->func_800DE8F4(0x37);
        }
        file.close();
    }
    func_800E6330();
}
#else
INCLUDE_ASM("src/seg2/tu_AC440", func_800E4DF8);
#endif

INCLUDE_ASM("src/seg2/tu_AC440", func_800E5044);

INCLUDE_ASM("src/seg2/tu_AC440", func_800E5684);

#ifdef NON_MATCHING
// differs: the return value is set before the frame is restored
s32 Unk_800E69AC::func_800E5B98() {
    FileInfo info;
    s32 r = 1;
    func_800E641C();
    return r;
}
#else
INCLUDE_ASM("src/seg2/tu_AC440", func_800E5B98);
#endif

// Checks the pak before the save/load menu (mode 1).
#ifdef NON_MATCHING
// differs: the pak check's branches
void Unk_800E69AC::func_800E5BB8() {
    s32 next;
    mode = 1;
    D_8006AB04->unk48->vfunc13();
    Unk_800B6950* ui = D_80128010;
    busy = 1;
    if (func_800E47AC()) {
        next = 1;
    } else if (func_800E46D0()) {
        next = 4;
    } else {
        next = 0xB;
        if (pakReady(this)) {
            busy = 0;
        } else {
            unkC1C = 0;
            next = 3;
        }
    }
    ui->func_800DE8F4(next);
    func_800E6330();
}
#else
INCLUDE_ASM("src/seg2/tu_AC440", func_800E5BB8);
#endif

// Checks the pak before loading (modes 2 and 3).
#ifdef NON_MATCHING
// differs: the pak checks' branches (0x214 vs 0x234)
void Unk_800E69AC::func_800E5CE8() {
    s32 next;
    busy = 1;
    Unk_800B6950* ui = D_80128010;
    if (mode == 2) {
        if (func_800E47AC()) {
            ui->func_800DE878();
            next = 0x10;
        } else if (func_800E45B0()) {
            ui->func_800DE878();
            next = 0x12;
        } else if (!pakReady(this)) {
            busy = 0;
            unkC1C = 0;
            ui->func_800DE878();
            next = 0x13;
        } else {
            ui->func_800DE878();
            next = 0x19;
        }
        ui->func_800DE8F4(next);
    } else if (mode == 3) {
        if (func_800E47AC()) {
            ui->func_800DE878();
            next = 0x1A;
        } else if (func_800E45B0()) {
            ui->func_800DE878();
            next = 0x1C;
        } else if (!pakReady(this)) {
            busy = 0;
            unkC1C = 0;
            ui->func_800DE878();
            next = 0x1D;
        } else {
            ui->func_800DE878();
            next = 0x23;
        }
        ui->func_800DE8F4(next);
    }
    func_800E6330();
}
#else
INCLUDE_ASM("src/seg2/tu_AC440", func_800E5CE8);
#endif

// Checks the pak before saving (mode 5).
#ifdef NON_MATCHING
// differs: the pak check's branches
void Unk_800E69AC::func_800E5F1C() {
    s32 next;
    busy = 1;
    mode = 5;
    Unk_800B6950* ui = D_80128010;
    if (func_800E47AC()) {
        ui->func_800DE878();
        next = 0x2D;
    } else if (func_800E46D0()) {
        ui->func_800DE878();
        next = 0x2C;
    } else if (!pakReady(this)) {
        busy = 0;
        unkC1C = 0;
        ui->func_800DE878();
        next = 0x29;
    } else {
        ui->func_800DE878();
        next = 0x24;
    }
    ui->func_800DE8F4(next);
    func_800E6330();
}
#else
INCLUDE_ASM("src/seg2/tu_AC440", func_800E5F1C);
#endif

// While busy, polls the pak every half second and restarts the menu when its status changes.
#ifdef NON_MATCHING
// differs: the timer test and the switch's layout
void Unk_800E69AC::func_800E605C(s32 dt) {
    if (busy == 0) {
        return;
    }
    Unk_800051A0* pak = func_800E641C();
    if (D_80128490 <= 500) {
        D_80128490 += dt;
        return;
    }
    func_800E623C();
    s32 changed = FALSE;
    if (pak->state == 0x13 || pak->state == 1) {
        changed = TRUE;
    }
    if (changed) {
        if (pakReady(this) && pak->state == 0) {
            if (D_80127700->func_800D5D3C()) {
                unkC1C = 0;
            } else {
                unkC1C = 1;
            }
        }
    }
    if (pak->state != lastStatus && D_8006AB10->unkC == 0) {
        func_800E6330();
        switch (mode) {
            case 1:
                D_80128010->func_800DE878();
                func_800E5BB8();
                break;
            case 2:
            case 3:
                func_800E5CE8();
                break;
            case 4:
                func_800E4DF8();
                break;
            case 5:
                func_800E5F1C();
                break;
        }
    }
    D_80128490 = 0;
}
#else
INCLUDE_ASM("src/seg2/tu_AC440", func_800E605C);
#endif

// Re-reads the first controller's pak.
void Unk_800E69AC::func_800E623C() {
    u8 port = firstPort(this);
    Unk_800051A0* pak = paks->func_80049150(firstPort(this));
    pak->func_80049B58(paks->system->tryInitAccessory(&pak->pfs, port));
}

// Re-reads the pak and remembers its status.
#ifdef NON_MATCHING
// differs: the port loop's exit and the status test
void Unk_800E69AC::func_800E6330() {
    N64ControllerSystem* sys = paks->system;
    s32 i = 0;
    u8 port;
    do {
        port = i;
        i++;
        if (sys->isJoyport(port)) {
            goto found;
        }
    } while ((u8)i < 4);
    port = 0;
found:
    Unk_800051A0* pak = paks->func_80049150(port);
    func_800E623C();
    s32 changed = FALSE;
    if (pak->state == 0x13 || pak->state == 1) {
        changed = TRUE;
    }
    if (changed) {
        if (D_80127700->func_800D5D3C()) {
            unkC1C = 0;
        } else {
            unkC1C = 1;
        }
    }
    lastStatus = pak->state;
}
#else
INCLUDE_ASM("src/seg2/tu_AC440", func_800E6330);
#endif

// The first controller's pak file system.
Unk_800051A0* Unk_800E69AC::func_800E641C() {
    return paks->func_80049150(firstPort(this));
}

u8 Unk_800E69AC::func_800E64A8() {
    return firstPort(this);
}

s32 Unk_800E69AC::func_800E6510() {
    return osTvType == OS_TV_PAL;
}

// Whether `pak` has room for the save file (13 free pages).
#ifdef NON_MATCHING
// differs: the prologue's scheduling of the first call's arguments
s32 Unk_800E69AC::func_800E6520(Unk_800051A0* pak) {
    FileInfo info;
    s32 files;
    u32 pages = 123;
    files = 0;
    if (pak->vfunc7(&files, NULL) == 0) {
        for (u32 i = 0; i < 16; i++) {
            if (pak->vfunc9(i, &info) == 0) {
                pages -= (u32)info.fileSize >> 8;
            }
        }
    }
    return !(pages < 13);
}
#else
INCLUDE_ASM("src/seg2/tu_AC440", func_800E6520);
#endif

INCLUDE_RODATA("src/seg2/tu_AC440", D_800B7090);

// Reads the save file into `save`; whether it holds a valid save.
#ifdef NON_MATCHING
// differs: the save image copy is a word loop in the ROM
s32 Unk_800E69AC::func_800E65C4(s32* status) {
    Unk_800B7090 file;
    file.vfunc18(func_800E641C(), SAVE_FILE, 2, 0, SAVE_SIZE);
    s32 read;
    *status = file.readAt(0, save, SAVE_SIZE, &read);
    Unk_800E69AC_Save image = *(Unk_800E69AC_Save*)save;
    if (image.magic != 12345) {
        return 0;
    }
    return 1;
}
#else
INCLUDE_ASM("src/seg2/tu_AC440", func_800E65C4);
#endif

#ifdef NON_MATCHING
// differs: the pak check's return paths
s32 Unk_800E69AC::func_800E6750() {
    return pakReady(this);
}
#else
INCLUDE_ASM("src/seg2/tu_AC440", func_800E6750);
#endif

void Unk_800E69AC::func_800E67E4(s32 a) {
    if (a != 0 && !D_80127700->func_800D5D3C()) {
        unkC1C = 1;
        return;
    }
    unkC1C = 0;
}

void Unk_800E69AC::func_800E6830() {
    if (unkC1C != 0) {
        func_800E641C()->flag = 0;
        unkC1C = 0;
    }
}

void Unk_800E69AC::func_800E686C() {
    paks->func_80049170();
    delete paks;
}

INCLUDE_RODATA("src/seg2/tu_AC440", D_800B7128);

#ifdef NON_MATCHING
// differs: matches; constructs Unk_800B7128, whose local vtable copy waits for the TU's others
void Unk_800E69AC::func_800E68C4() {
    paks = new Unk_800B7128;
    screen[0] = '\0';
#if defined(VERSION_PAL)
    paks->func_80049208(D_8006AB04->unk48->vfunc13(), 0x3544, 0x4E595050); // "NYPP"
#else
    paks->func_80049208(D_8006AB04->unk48->vfunc13(), 0x3544, 0x4E595045); // "NYPE"
#endif
    unkC0C = 0;
    mode = 0;
    lastStatus = 0;
    busy = 0;
    unkC1C = 0;
    unkC20 = 0;
}
#else
INCLUDE_ASM("src/seg2/tu_AC440", func_800E68C4);
#endif

void Unk_800E69AC::func_800E6964(const char* name) {
    strcpy(screen, name);
}

Unk_800E69AC::~Unk_800E69AC() {
    D_80127954 = NULL;
}

Unk_800E69AC::Unk_800E69AC() {
    D_80127954 = this;
}

INCLUDE_ASM("src/seg2/tu_AC440", func_800E69BC);

INCLUDE_ASM("src/seg2/tu_AC440", func_800E69D8);
