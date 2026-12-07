#include "common.h"
#include "src/seg2/tu_9E530.h"
#include "types/unk_80128FD8.h"
#include "types/game.h"
#include "types/app.h"
#include "types/n64_controller_system.h"
#include "types/unk_800CB588.h"
#include "src/main/tu_8660.h"
#include "src/seg2/tu_93480.h"
#include "types/unk_800CFBA0.h"
#include "src/seg2/tu_97030.h"
#include "src/seg2/tu_98F50.h"

INCLUDE_RODATA("src/seg2/tu_9E530", D_800B57F0);

static inline void Buttons_set(Unk_800B5918_Buttons* b, s32 event, s32 isDown, u32 t) {
    u32 i = event / 2;
    if (i < 18) {
        b->down[i] = isDown;
        b->stamp[i] = t;
    }
}

static inline void Buttons_clear(Unk_800B5918_Buttons* b) {
    s32 i;
    b->time = 0;
    for (i = 0; i < 18; i++) {
        b->down[i] = 0;
        b->stamp[i] = 0;
    }
}

static inline void Controls_snapshot(Unk_800B5918* c, u32 t) {
    s32 i;
    c->prev.time = t;
    for (i = 0; i < 18; i++) {
        c->prev.down[i] = c->cur.down[i];
        c->prev.stamp[i] = c->cur.stamp[i];
    }
}

static inline void Controls_replay(Unk_800B5918* c, u32 now) {
    s32 release = 1;
    s32 press = 0;
    u32 dt = now - c->prev.time;
    s32 i;
    for (i = 0; i < 18; release += 2, press += 2, i++) {
        if (c->prev.stamp[i] < c->prev.time) {
            c->prev.stamp[i] += dt;
        } else {
            c->prev.stamp[i] = now;
        }
        if (c->prev.down[i] != c->cur.down[i]) {
            u32 t = c->cur.stamp[i];
            c->cur.stamp[i] = c->prev.stamp[i];
            if (c->cur.down[i] != 0) {
                c->func_800D6150(press, t);
            } else {
                c->func_800D6150(release, t);
            }
        }
    }
}

// Whether button 11 is held and the player allows its combination.
static inline s32 Controls_modifier(Unk_800B5918* c) {
    return c->cur.down[11] && c->player->unk1B4 != 0;
}

// Handles one controller event (button event / 2, released if odd) at `time`: calls the
// player's action for it, then updates the button state. Returns -1, or the queue's result for
// the events that end the round's input (0, 2, 8).
s32 Unk_800B5918::func_800D6150(s32 event, u32 time) {
    s32 result = -1;
    s32 handled;

    if (player == NULL) {
        return result;
    }
    handled = FALSE;
    if (player->unk1C0 == 0) {
        switch (event) {
            case -1:
                break;
            case 10:
                if (cur.down[10] != 0) {
                    if (cur.down[9] != 0) {
                        player->func_8010717C();
                    }
                } else {
                    player->func_8010723C();
                }
                if (Controls_modifier(this)) {
                    player->func_801064C0();
                }
                break;
            case 11:
                player->func_8010714C();
                player->func_80106460();
                player->func_8010720C();
                break;
            case 12:
                if (cur.down[10] != 0) {
                    if (cur.down[9] != 0) {
                        player->func_801071DC();
                    }
                } else {
                    player->func_8010729C();
                }
                if (Controls_modifier(this)) {
                    player->func_801065BC();
                }
                break;
            case 13:
                player->func_801071AC();
                player->func_8010655C();
                player->func_8010726C();
                break;
            case 14:
                if (cur.down[10] != 0 && cur.down[9] != 0) {
                    player->func_8010712C();
                }
                player->func_8010700C();
                if (Controls_modifier(this)) {
                    player->func_801062C8();
                }
                break;
            case 15:
                player->func_80106FD8();
                player->func_80107124();
                player->func_80106268();
                break;
            case 16:
                if (cur.down[10] != 0 && cur.down[9] != 0) {
                    player->func_80107140();
                }
                player->func_80107074();
                if (Controls_modifier(this)) {
                    player->func_801063C4();
                }
                break;
            case 17:
                player->func_80107040();
                player->func_80106364();
                player->func_80107138();
                break;
            case 18:
                if (cur.down[10] != 0) {
                    if (cur.down[6] != 0) {
                        player->func_801071DC();
                    } else if (cur.down[5] != 0) {
                        player->func_8010717C();
                    }
                    if (cur.down[8] != 0) {
                        player->func_80107140();
                    } else if (cur.down[7] != 0) {
                        player->func_8010712C();
                    }
                }
                player->func_8010735C();
                break;
            case 19:
                player->func_801071AC();
                player->func_8010714C();
                player->func_80107138();
                player->func_80107124();
                player->func_8010732C();
                break;
            case 20:
                if (cur.down[9] != 0) {
                    if (cur.down[6] != 0) {
                        player->func_801071DC();
                    } else if (cur.down[5] != 0) {
                        player->func_8010717C();
                    }
                    if (cur.down[8] != 0) {
                        player->func_80107140();
                    } else if (cur.down[7] != 0) {
                        player->func_8010712C();
                    }
                }
                player->func_801072FC();
                break;
            case 21:
                player->func_801071AC();
                player->func_8010714C();
                player->func_80107138();
                player->func_80107124();
                player->func_801072CC();
                break;
            case 22:
                player->func_80107100();
                player->unk1B4 = 1;
                break;
            case 23:
                if (time - cur.stamp[11] < 175) {
                    player->func_801070D4();
                } else {
                    player->func_801070A8();
                }
                player->func_8010655C();
                player->func_80106460();
                player->func_80106364();
                player->func_80106268();
                break;
            case 24:
                player->func_80106F98();
                break;
            case 25:
                player->func_80106F50();
                break;
            case 26:
                player->func_80106890();
                break;
            case 27:
                if (time - cur.stamp[13] < 300) {
                    player->func_80106808();
                } else {
                    player->func_80106794();
                }
                break;
            case 28:
                player->func_80106750();
                break;
            case 29:
                if (time - cur.stamp[14] < 300) {
                    player->func_801066C8();
                } else {
                    player->func_80106654();
                }
                break;
            case 30:
                if (D_801274D0->func_800CFB3C() == 0) {
                    D_8012765C->func_800D3638();
                }
                break;
            case 31:
                break;
        }
    }

    switch (event) {
        case 32:
            if (D_801274D0->func_800CFB3C() == 0) {
                handled = TRUE;
                player->func_80106098();
                Controls_snapshot(this, time);
                Buttons_set(&cur, event, 1, time);
            }
            break;
        case 33:
            if (player->unk1C0 != 0) {
                player->func_80106040();
                Buttons_set(&cur, event, 0, time);
                handled = TRUE;
                Controls_replay(this, time);
            }
            break;
        case 2:
            handled = TRUE;
            Buttons_set(&cur, event, 1, time);
            queue.func_80040B70();
            result = 2;
            break;
        case 3:
            Buttons_set(&cur, event, 0, time);
            handled = TRUE;
            break;
        case 8:
            queue.func_80040B70();
            result = 8;
            break;
        case 0:
            queue.func_80040B70();
            result = 0;
            break;
        case 35:
            break;
    }

    if (!handled) {
        if (event & 1) {
            Buttons_set(&cur, event, 0, time);
        } else {
            Buttons_set(&cur, event, 1, time);
        }
    }
    return result;
}

// vfunc3: hands the queued events (or, while a recording plays, the recorded ones) to
// func_800D6150 until one ends the input; returns its result, or -1.
s32 Unk_800B5918::vfunc3() {
    Unk_800CB588* rec;
    Unk_800CB710* entry;
    Unk_800CB768* item;
    Unk_800CB588* recorder;
    s32 empty;

    if (player == NULL) {
        return -1;
    }
    rec = NULL;
    entry = NULL;
    item = NULL;
    recorder = NULL;
    if (D_8006AB10->unk168 != 0) {
        rec = D_801272E0;
        entry = rec->func_800CB344();
        if (entry == NULL) {
            return 0;
        }
    }
    if (rec != NULL) {
        item = &entry->items[entry->cursor];
        empty = item == NULL;
        if (queue.count != 0) {
            rec->func_800CB374();
        }
    } else {
        empty = queue.count == 0;
    }
    while (!empty) {
        s32 event;
        s32 time;
        s32 r;
        if (item != NULL) {
            event = item->unk0;
            time = item->unk4;
        } else {
            Unk_80004458_Entry* e = queue.func_80040E20();
            event = func_800D483C(e);
            time = e->unk8;
        }
        if (recorder != NULL) {
            recorder->func_800CB1AC(event, time);
        }
        r = func_800D6150(event, time);
        if (r != -1) {
            return r;
        }
        if (rec != NULL) {
            item = entry->func_800CB664();
            empty = item == NULL;
        } else {
            empty = queue.count == 0;
        }
    }
    return -1;
}

// Whether the controller input mapped to `code` is held: a button of the layout (D_80127938) or
// a stick direction (D_8012793C, beyond a quarter of its range).
#ifdef NON_MATCHING
s32 func_800D6B40(s32 code) {  // differs: the 0x30000000 constant and the table pointer copy swap
    ControllerDevice* dev = D_8006AB04->unk48->vfunc13()->entries[0];
    s32 held;
    s32 i;
    u16* p;

    if (dev == NULL) {
        return 0;
    }
    held = 0;
    if (D_80127938 == NULL) {
        return held;
    }
    for (i = 0, p = D_80127938; i < 16; i++, p++) {
        if (*p == code) {
            held = dev->getButtonState(i | 0x30000000) != 0;
            if (held) {
                return held;
            }
        }
    }
    if (held) {
        return held;
    }
    if (D_8012793C == NULL) {
        return 0;
    }
    for (i = 0, p = D_8012793C; i < 4; i++, p++) {
        if (*p == code) {
            if (i & 1) {
                held = dev->getAxisRaw(i >> 1) <= -0.25f;
            } else {
                held = dev->getAxisRaw(i >> 1) >= 0.25f;
            }
            if (held) {
                return held;
            }
        }
    }
    return held;
}
#else
INCLUDE_ASM("src/seg2/tu_9E530", func_800D6B40);
#endif

// The slot of `code` in the current button layout, or 0.
u32 Unk_800B5918::func_800D6CC0(u16 code) {
    u32 layout = D_8006AB10->unk130;
    u32 i;
    for (i = 0; i < 16; i++) {
        switch (layout) {
            case 0:
                if (D_80127870[i] == code) {
                    return i;
                }
                break;
            case 1:
                if (D_80127890[i] == code) {
                    return i;
                }
                break;
            case 2:
                if (D_801278B0[i] == code) {
                    return i;
                }
                break;
            case 3:
                if (D_801278D0[i] == code) {
                    return i;
                }
                break;
        }
    }
    return 0;
}

// Selects the button layout of the game context's setting.
// The button layout setting of the game context.
static inline s32 Controls_layout() {
    return D_8006AB10->unk130;
}

void Unk_800B5918::func_800D6D84() {
    switch (Controls_layout()) {
        case 0:
            D_80127938 = D_80127870;
            break;
        case 1:
            D_80127938 = D_80127890;
            break;
        case 2:
            D_80127938 = D_801278B0;
            break;
        case 3:
            D_80127938 = D_801278D0;
            break;
    }
}

Unk_800B5918_Button* Unk_800B5918::func_800D6E18(u16 i) {
    return &D_80127810[i];
}

u16 Unk_800B5918::func_800D6E30(s32 i) {
    return D_80127810[i].code;
}

// The name of the action `id`, or NULL.
char* Unk_800B5918::func_800D6E4C(u16 id) {
    u32 i;
    for (i = 0; i < 9; i++) {
        if (D_80127790[i].id == id) {
            return D_80127790[i].name;
        }
    }
    return NULL;
}

u8 Unk_800B5918::func_800D6E90(u16 i) {
    return D_80127860[i];
}

// vfunc4: passes the stick (or the recording's) to the player.
void Unk_800B5918::vfunc4(s32 a1) {
    if (player != NULL) {
        if (D_8006AB10->unk168 != 0) {
            axes[0] = D_801272E0->func_800CB344()->unk10[0];
            axes[1] = D_801272E0->func_800CB344()->unk10[1];
        }
        player->vfunc60(a1, axes[0], axes[1]);
    }
}

void Unk_800B5918::vfunc5() {
}

// vfunc2: clears both button states.
void Unk_800B5918::vfunc2() {
    Buttons_clear(&cur);
    Buttons_clear(&prev);
}

// vfunc1: forgets the player and resets.
void Unk_800B5918::vfunc1() {
    s32 i;
    player = NULL;
    for (i = 5; i >= 0; i--) {
        ((s32*)maps)[i] = 0;
    }
    for (i = 1; i >= 0; i--) {
        axes[i] = 0.0f;
    }
    vfunc2();
    Controls_snapshot(this, 0);
}

// Replays the changes between the last snapshot and the current state up to `now`.
void Unk_800B5918::func_800D7030(u32 now) {
    Controls_replay(this, now);
}

// Copies the current state into the snapshot, at time `t`.
void Unk_800B5918::func_800D7110(u32 t) {
    Controls_snapshot(this, t);
}

u32 Unk_800B5918_Buttons::getStamp(s32 event) {
    return stamp[event / 2];
}

s32 Unk_800B5918_Buttons::getDown(s32 event) {
    return down[event / 2];
}

void Unk_800B5918_Buttons::set(s32 event, s32 isDown, u32 t) {
    Buttons_set(this, event, isDown, t);
}

void Unk_800B5918_Buttons::clear() {
    Buttons_clear(this);
}

// The vtable's atlas name until the rename to _vt.12Unk_800B5918.
asm(".globl D_800B5918\n.set D_800B5918, _vt.12Unk_800B5918\n");
