#include "common.h"
#include "types/unk_8012C2B0.h"
#include "types/app.h"
#include "types/game.h"
#include "types/unk_800B6950.h"
#include "types/unk_800D991C.h"
#include "types/render/gol_render_device.h"
#include "src/main/tu_8660.h"
#include "src/seg2/tu_94390.h"
#include "src/seg2/tu_9FDA0.h"
#include "src/seg2/tu_A2C70.h"
#include "src/seg2/tu_A80B0.h"
#include "src/seg3/tu_1049B0.h"

// The compiled constructor stores the vtable, which stays asm under its placeholder name.
asm(".set _vt.12Unk_8012C2B0, D_8012C2B0\n");

// Counts the houses delivered to; the map's blinking stops.
static inline void countHouses(Unk_8012C2B0* r) {
    r->houses = 0;
    for (s32 i = 0; i < D_801282B0->count; i++) {
        s32 delivered = r->map->unk70[i];
        if (delivered != 0) {
            r->houses++;
        }
    }
    r->map->unk44 = 0;
    r->map->unk48 = 0;
}

// Whether a subscriber's house (slot flag 0x40000000 of the level's record).
static inline u32 isSubscriber(Unk_8004A6AC_Slot* slot) {
    return *(u32*)slot & 0x40000000;
}

// Counts the subscribers' houses hit.
static inline void countHits(Unk_8012C2B0* r) {
    s32 i;
    r->hits = 0;
    Unk_8004A6AC_Slot* slot = r->stats->slots.slots;
    for (i = 0; i < D_801282B0->count; i++) {
        if (isSubscriber(slot) && (u32)r->map->unk480[i] < 2) {
            r->hits++;
        }
        slot++;
    }
}

// Counts the subscribers' houses and plays the result sound (0x101 with a delivery streak,
// else 0x102).
static inline void countSubscribers(Unk_8012C2B0* r) {
    r->subscribers = 0;
    Unk_8004A6AC_Slot* slot = r->stats->slots.slots;
    for (s32 i = 0; i < D_801282B0->count; i++) {
        if (isSubscriber(slot)) {
            r->subscribers++;
        }
        slot++;
    }
    r->unk1C0 = 1;
    if ((s8)r->sub->unkF4 > 0) {
        r->vfunc44(0x101);
    } else {
        r->vfunc44(0x102);
    }
}


INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012BBB0);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012BBB8);

INCLUDE_ASM("src/seg3/tu_1049B0", func_8013C680);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012BBD0);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012BBDC);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012BBE4);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012BBF0);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012BBF8);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012BC04);

INCLUDE_ASM("src/seg3/tu_1049B0", func_8013C87C);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012BC2C);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012BC30);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012BC38);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012BC44);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012BC48);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012BC4C);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012BC50);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012BC54);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012BC58);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012BC5C);

INCLUDE_ASM("src/seg3/tu_1049B0", func_8013CAC8);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012BD04);

INCLUDE_ASM("src/seg3/tu_1049B0", func_8013CC74);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012BD2C);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012BD38);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012BD3C);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012BD50);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012BD5C);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012BD68);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012BD84);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012BD9C);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012BDA0);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012BDA4);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012BDA8);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012BDAC);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012BDB0);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012BDB4);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012BDB8);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012BDBC);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012BDC0);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012BDC4);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012BDC8);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012BDCC);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012BDD0);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012BDD4);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012BDD8);

INCLUDE_ASM("src/seg3/tu_1049B0", func_8013D074);

INCLUDE_ASM("src/seg3/tu_1049B0", func_8013D1A4);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012BE78);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012BE7C);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012BE80);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012BE84);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012BE88);

INCLUDE_ASM("src/seg3/tu_1049B0", func_8013D368);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012BEE0);

INCLUDE_ASM("src/seg3/tu_1049B0", func_8013D550);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012BF8C);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012BF98);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012BFA8);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012BFB4);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012BFC0);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012BFD4);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012BFE4);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012BFF4);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012C000);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012C010);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012C020);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012C02C);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012C038);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012C03C);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012C040);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012C044);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012C048);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012C04C);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012C050);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012C054);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012C058);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012C05C);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012C060);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012C064);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012C068);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012C06C);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012C070);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012C074);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012C078);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012C07C);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012C080);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012C084);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012C088);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012C08C);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012C090);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012C094);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012C098);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012C09C);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012C0A0);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012C0A4);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012C0A8);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012C0AC);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012C0B0);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012C0B4);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012C0B8);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012C0BC);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012C0C0);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012C0C4);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012C0C8);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012C0CC);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012C0D0);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012C0D4);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012C0D8);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012C0DC);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012C0E4);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012C0EC);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012C0F4);

INCLUDE_ASM("src/seg3/tu_1049B0", func_8013DB3C);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012C178);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012C184);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012C1A4);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012C1B8);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012C1D8);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012C1F8);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012C20C);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012C210);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012C214);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012C218);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012C21C);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012C220);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012C224);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012C228);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012C22C);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012C230);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012C234);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012C238);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012C23C);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012C244);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012C24C);

INCLUDE_ASM("src/seg3/tu_1049B0", func_8013DFEC);

INCLUDE_ASM("src/seg3/tu_1049B0", func_8013E298);

// Step timer: after five seconds the next step; at step 4 a new record or a bonus level plays
// sound 0x104, else step 3 again.
#ifdef NON_MATCHING
void Unk_8012C2B0::func_8013E478(s32 steps) {  // differs: registers: this/the flags in s1-s3 permuted; D_80127958 read twice
    if (timer > 5000) {
        D_801482A0++;
        if (D_801482A0 != 4) {
            timer = 0;
            return;
        }
        s8 bonus = D_80127958;
        s32 newBonus = bonus != -1;
        if (D_8006AB10->unk24[(u8)bonus] == 0) {
            newBonus = FALSE;
        }
        s32 record = FALSE;
        s32 better = FALSE;
        if ((s8)sub->func_80008F50((u8)sub->unkE4) >= 3) {
            better = *(u8*)&sub->pad15C < (s8)sub->func_80008F50((u8)sub->unkE4);
        }
        if (better) {
            record = TRUE;
        }
        if (newBonus || record) {
            vfunc44(0x104);
        }
        if (newBonus) {
            timer = 0;
        } else if (record) {
            timer = 0;
        } else {
            D_801482A0 = 3;
            timer = 0;
        }
        return;
    }
    timer += steps;
}
#else
INCLUDE_ASM("src/seg3/tu_1049B0", func_8013E478);
#endif

// Runs the step: 3 counts the houses once, then waits; 4 marks the results shown; 5 returns
// to the screen manager.
#ifdef NON_MATCHING
void Unk_8012C2B0::func_8013E5B0(s32 steps) {  // differs: a0/a1/v1 permuted in the inlined hit count
    switch ((u32)D_801482A0) {
        case 3:
            if (!counted) {
                unk1B0 = 1;
                countHouses(this);
                map->func_800DFCD0(0);
                unk1B4 = 1;
                countHits(this);
                func_8013ECE0();
                map->func_800DFCD0(0);
                map->func_800E3E6C();
                counted = 1;
                countSubscribers(this);
            } else {
                func_8013E478(steps);
            }
            break;
        case 4:
            if (!unk1C0) {
                unk1C0 = 1;
            }
            break;
        case 5:
            D_80128010->func_800DDF90();
            break;
    }
}
#else
INCLUDE_ASM("src/seg3/tu_1049B0", func_8013E5B0);
#endif

INCLUDE_ASM("src/seg3/tu_1049B0", func_8013E7DC);

// Gains the focus: takes the round's state and the level's record, starts at step 3.
#ifdef NON_MATCHING
void Unk_8012C2B0::vfunc60() {  // differs: the globals are loaded in another order
    Unk_800E3F40* m = D_801282B0;
    GameSubContext* s = D_8006AB10;
    map = m;
    focused = 1;
    sub = s;
    events = D_80127970;
    names = D_80127310;
    stats = &s->unk98[s->unkE4];
    m->func_800E3620();
    map->func_800E35A4();
    D_801482A0 = 3;
    unk18C = 1;
    unk190 = 0;
    unk194 = 0;
    unk198 = 0;
    countHouses(this);
    events->func_800D8A64(func_800E79BC()->names[0], 0x7A, 0);
    map->unk44 = 0;
}
#else
INCLUDE_ASM("src/seg3/tu_1049B0", func_8013E958);
#endif

// Leaves step 3 for step 4 with a new record or a bonus level (sound 0x104), else for 5.
#ifdef NON_MATCHING
void Unk_8012C2B0::func_8013EA88() {  // differs: registers and the D_80127958 test laid out differently
    switch (D_801482A0) {
        case 3: {
            s32 record = FALSE;
            s32 better = FALSE;
            if ((s8)sub->func_80008F50((u8)sub->unkE4) >= 3) {
                better = *(u8*)&sub->pad15C < (s8)sub->func_80008F50((u8)sub->unkE4);
            }
            if (better) {
                record = TRUE;
            }
            s32 newBonus = TRUE;
            s8 bonus = D_80127958;
            if (bonus == -1) {
                newBonus = FALSE;
                record = FALSE;
            }
            if (D_8006AB10->unk24[(u8)bonus] == 0) {
                newBonus = FALSE;
            }
            if (newBonus || record) {
                vfunc44(0x104);
                D_801482A0 = 4;
                break;
            }
        }
        case 4:
            D_801482A0 = 5;
            break;
    }
}
#else
INCLUDE_ASM("src/seg3/tu_1049B0", func_8013EA88);
#endif

void Unk_8012C2B0::vfunc61() {
    focused = 0;
}

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012C2B0);

#ifdef NON_MATCHING
Unk_8012C2B0::~Unk_8012C2B0() {  // differs: matches; needs its atlas name (_._12Unk_8012C2B0)
}
#else
INCLUDE_ASM("src/seg3/tu_1049B0", func_8013EBBC);
#endif

Unk_8012C2B0::Unk_8012C2B0() {
}

void Unk_8012C2B0::vfunc24() {
    Unk_800B7570::vfunc24();
}

INCLUDE_ASM("src/seg3/tu_1049B0", func_8013EC30);

// Counts the houses marked but not delivered to; the map blinks them.
void Unk_8012C2B0::func_8013ECE0() {
    Unk_800E3F40* m = map;
    unk198 = 0;
    u32 n = m->count;
    for (u32 i = 0; i < n; i++) {
        if (m->unkE8[i] != 0 && m->unk70[i] == 0) {
            unk198++;
        }
    }
    if (unk198 != 0) {
        map->unk48 = 1;
    }
}

#ifdef NON_MATCHING
void Unk_8012C2B0::func_8013ED44() {  // differs: a0/a1/v1 permuted in the hit count
    map->func_800DFCD0(0);
    unk1B4 = 1;
    countHits(this);
    func_8013ECE0();
}
#else
INCLUDE_ASM("src/seg3/tu_1049B0", func_8013ED44);
#endif

void Unk_8012C2B0::func_8013EDEC() {
    unk1B0 = 1;
    countHouses(this);
}

void Unk_8012C2B0::func_8013EE4C() {
    countHouses(this);
}

// Draws the route map.
void Unk_8012C2B0::func_8013EEA4() {
    GolRenderDevice* dev = (GolRenderDevice*)D_8006AB04->unk48->unk78;
    dev->vfunc58(0);
    map->func_800E39A4();
    dev->vfunc57();
}

INCLUDE_ASM("src/seg3/tu_1049B0", func_8013EF14);

INCLUDE_RODATA("src/seg3/tu_1049B0", D_8012C520);

void Unk_8012C2B0::func_8013EFB4() {
}

// Draws the map and the step's results.
void Unk_8012C2B0::func_8013EFBC() {
    func_8013EEA4();
    switch (D_801482A0) {
        case 3:
            if (counted) {
                func_8013C680(1);
                func_8013C87C();
            }
            break;
        case 4:
            if (unk1C0) {
                map->unk48 = 0;
                map->unk44 = 0;
                func_8013CC74();
            }
            break;
    }
}

void Unk_8012C2B0::func_8013F048() {
    countHits(this);
}

void Unk_8012C2B0::func_8013F0BC() {
    countSubscribers(this);
}

void Unk_8012C2B0::vfunc57() {
    Unk_800B7570::vfunc57();
    focused = 0;
    D_801482A0 = 3;
    timer = 0;
    unk19C = 0;
    houses = 0;
    hits = 0;
    unk1AC = 0;
    unk1B0 = 0;
    unk1B4 = 0;
    unk1B8 = 0;
    counted = 0;
    unk1C0 = 0;
    map = NULL;
    events = NULL;
    stats = NULL;
    sub = NULL;
    names = NULL;
}

void Unk_8012C2B0::vfunc74() {
}

void Unk_8012C2B0::vfunc73() {
}

void Unk_8012C2B0::vfunc72() {
}

void Unk_8012C2B0::vfunc71() {
}

void Unk_8012C2B0::vfunc68() {
}

s32 Unk_8012C2B0::vfunc67() {
    return 1;
}

void Unk_8012C2B0::vfunc70() {
}

s32 Unk_8012C2B0::vfunc69() {
    return 1;
}

void Unk_8012C2B0::vfunc66() {
}

void Unk_8012C2B0::vfunc64() {
}

s32 Unk_8012C2B0::vfunc65() {
    return 1;
}

s32 Unk_8012C2B0::vfunc63() {
    return 1;
}

void Unk_8012C2B0::vfunc62() {
}
