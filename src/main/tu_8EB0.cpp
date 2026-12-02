#include "common.h"
#include "types/game.h"
#include "types/gol_stream.h"
#include "src/main/tu_8EB0.h"
#include "src/main/tu_4C370.h"
#include "src/seg2/tu_932C0.h"
#include "src/seg2/tu_93B60.h"
#include "src/seg2/tu_93D30.h"
#include "src/seg2/tu_94AA0.h"
#include "src/seg2/tu_967F0.h"
#include "src/seg2/tu_97030.h"
#include "src/seg2/tu_9FDA0.h"
#include "src/seg2/tu_A2470.h"
#include "src/seg2/tu_A2C70.h"
#include "src/seg2/tu_A80B0.h"
#include "src/seg2/tu_AC440.h"
#include "src/seg2/tu_B00E0.h"
#include "src/seg2/tu_CA860.h"

GameSubContext::GameSubContext() {
    unk0 = 7;
    unk4 = 7;
    unk8 = 0;
    unkC = 0;
    unk10 = 0;
    unk14 = 0;
    unk1C = 0;
    unk20 = 0;
    unk94 = 0;
    unk98 = NULL;
    unk9C = 0;
    unkA0 = 0;
    unkA4 = 0;
    unkAC = 0;
    unkC4 = 0;
    unkD8 = 0;
    unkDC = 0;
    unkE0 = 0;
    unkE4 = 1;
    unkE8 = 1;
    unkEC = 1;
    unkF0 = 0;
    unkF4 = 0;
    unkF8 = 0;
    unk100 = 0;
    unk11C = 1;
    unk120 = 0;
    unk124 = 0;
    unk128 = 0;
    unk130 = 0;
    unk134 = 1;
    unk138 = 1;
    unk13C = 0;
    unk154 = 1;
    unk5B0 = 1;
    unk5D0 = -1;
    unk5EC = -1;
    D_8006AB10 = this;
    unkFF = 0x64;
    unk158 = 0;
    unk160 = 0;
    unk178 = 0;
    unk5B4 = 0;
    unk5B8 = 0;
    unk5BC = 0;
    unk5C0 = 0;
    unk5C4 = 0;
    unk5C8 = 0;
    unk5CC = 0;
    unk5D4 = 0;
    unk5D8 = 0;
    unk5DC = 0;
    unk5E0 = 0;
    unk5E4 = 0;
    unk5E8 = 0;
    unk5F8 = 0;
    unkFD = 3;
    func_80008EAC();
    func_80008EA0();
    unk188 = 0;
    unk18C.clear();
    unk1A4.clear();
    strcpy(unk1B0, "TITLES");
    strcpy(unk110, "NULL");
    unk140[0] = 0;
}

void GameSubContext::func_8000843C() {
    delete[] unk98;
    unk98 = new Unk_800CAFA0[0x1C];
    u8 j = 0;
    while (1) {
        if (j >= 0x1C)
            break;
        unkA8->unk20[j] = 0;
        j++;
    }
    func_80008B88();
    func_80008938();
    func_800CE944(unkA8->unk90);
    Unk_801274A0* d = D_801274A0;
    func_800CE8AC(d, 0);
    func_800CE410(d);
    func_800CE81C(d, 0);
    func_800CE8E0(d, "PLAYER");
    func_800CEA3C(d, 0, -1);
    d->unk1E = 0x2D;
    d->unk1D = 0x32;
    func_800DA3E8(D_80127950);
}

void GameSubContext::func_800085B8() {
    unk98 = new Unk_800CAFA0[0x1C];
    unk108 = 1;
    unk10C = 0;
    unkA8 = new Unk_800CE964();
    char* filename = "\\GameData\\nothing.txt";
    Unk_80000AE0 sp10;
    if (GolStream::findFile(filename) != 8) {
        sp10.open(filename, 0x8A, 0x20);
        sp10.read(unk140, 0xC);
        sp10.close();
        for (s32 i = 0; i < 0xC; i++) {
            if (unk140[i] == 0)
                break;
            if (unk140[i] == '/') {
                unk140[i] = '-';
            }
        }
    }
    for (u8 j = 0; j < 0x1C; j++) {
        unk24[j] = 0;
    }
    unk24[0] = 1;
    unk24[1] = 1;
    unk24[3] = 1;
}

INCLUDE_RODATA("src/main/tu_8EB0", D_80000750);

u32 GameSubContext::func_8000872C(s32 arg1) {
    Unk_80127330* tbl = D_80127330;
    u32 acc = 0;
    u32 i = 0;
    while (1) {
        if (i >= 0x1C)
            break;
        Unk_80127330_Entry* entry = tbl->unk4C[i];
        s32 a = func_800CAF14(&unk98[i]);
        if (a == 0 && unk24[(u8)i] != 0) {
            a = entry->unk20;
        }
        if (i == 0)
            a = 0;
        acc += a;
        s32 vv = unk98[i].unk140;
        if (vv != 1) {
            if (vv >= 2) {
                if (vv != 2) {
                    if (vv == 3) {
                        acc += 3;
                        goto count_done;
                    }
                } else {
                    acc += 2;
                    goto count_done;
                }
            }
        } else {
            acc += 1;
        count_done:;
        }
        i++;
    }
    return acc;
}

INCLUDE_RODATA("src/main/tu_8EB0", D_8000075C);

void GameSubContext::func_8000884C(s32 arg1) {
    s32 skip = 0;
    if (func_80106110(D_80128FD8) != 0 || D_80128620->unk240 != 0) {
        skip = 1;
    }
    if (skip == 0 && D_80128FD8->unk1D8 == 0) {
        s32 cap = unkFF;
        if (cap < 0) {
            cap += 3;
        }
        if ((cap >> 2) >= unkFE) {
            func_8004B878(D_80076D20, 8);
        }
        if (unkFE > 0) {
            unkFE = unkFE - arg1;
            if (unkFE <= 0) {
                unkFE = 0;
                func_80008DB8();
            }
            func_800DBE1C(D_80127AD0, unkFE, unkFF, D_8000075C);
        }
    }
}

void GameSubContext::func_80008938() {
    s32 s5 = D_8006AB10->unk120;
    Unk_80127330* tbl = D_80127330;
    unk94 = 0;
    u8 i = 0;
    while (1) {
        if (i >= 0x1C)
            break;
        Unk_80127330_Entry* entry = tbl->unk4C[i];
        s32 count = 0;
        s32 newState = 1;
        switch (entry->unk24) {
            default: {
                s32 vv = unk98[i].unk140;
                if (vv != 1) {
                    if (vv >= 2) {
                        if (vv != 2) {
                            if (vv == 3) {
                                goto set_count_3;
                            }
                        } else {
                            count = 2;
                            goto count_matched;
                        }
                    }
                } else {
                    count = 1;
                    goto count_matched;
                }
                goto count_unmatched;
            set_count_3:
                count = 3;
            count_matched:
            count_unmatched:
                if (i == 0) {
                    newState = 1;
                } else {
                    u8 prev = i - 1;
                    u8 bits = unk98[prev].unk13C;
                    s32 pop = 0;
                    s32 k = 0;
                    do {
                        if ((bits >> k) & 1)
                            pop++;
                        k++;
                    } while ((u8)k < 8);
                    if ((pop << 24) > 0x02000000) {
                        newState = 1;
                    } else {
                        newState = 0;
                    }
                }
                break;
            }
            case 0:
            case 7:
                if (i == 1 && func_800CAF14(&unk98[1]) == 0) {
                    count = entry->unk20;
                } else if (i == 3 && func_800CAF14(&unk98[3]) == 0) {
                    count = entry->unk20;
                } else {
                    count = func_800CAEE0(&unk98[i]);
                }
                if (count == 0) {
                    if (!(unk94 < func_800CDE24(entry) && !s5)) {
                        count = entry->unk20;
                    } else {
                        newState = 0;
                    }
                }
                break;
        }
        if (unk24[i] != 0)
            newState = 1;
        if (s5 != 0)
            newState = 1;
        unk24[i] = newState;
        unk94 += count;
        i++;
    }
}

void GameSubContext::func_80008B88() {
    s8 i;
    for (i = 0; i < 0x1C; i++) {
        unk24[i] = 0;
    }
    unk24[0] = 1;
    unk24[1] = 1;
    unk24[3] = 1;
}

void GameSubContext::func_80008BCC() {
    if (unkE4 == 0x1B && func_800CCD18(D_80127330) != 0 && unk5B4 == 0) {
        unk4 = 6;
        unk5B0 = 1;
        const char* name = "GAMEEND";
        strcpy(unk1B0, name);
        unk178 = 4;
    } else {
        unk4 = 1;
    }
    unk100 = 1;
}

void GameSubContext::func_80008C58() {
    s32 tmp = unk4;
    unk4 = 0;
    unk0 = tmp;
}

s32 GameSubContext::func_80008C68() {
    return unk4;
}

s32 GameSubContext::func_80008C74() {
    return unk0;
}

void GameSubContext::func_80008C80(s32 val) {
    unk4 = val;
}

void GameSubContext::func_80008C88() {
    unk20 = 1;
}

void GameSubContext::func_80008C94() {
    unk10 = unk14;
}

void GameSubContext::func_80008CA0() {
    unk14 = 1;
    unk10 = 1;
    func_80008C88();
}

void GameSubContext::func_80008CC4() {
    unk10 = 1;
    func_80008C88();
}

void GameSubContext::func_80008CE4(s8 bit) {
    if (unk168 == 0 || unk164 == 0) {
        unk98[unkE4].unk13C |= (1 << bit);
    }
}

s32 GameSubContext::func_80008D3C(s8 bit) {
    return unk98[unkE4].unk13C & (1 << bit);
}

s32 GameSubContext::func_80008D78(s8 bit, s8 idx) {
    return unk98[idx].unk13C & (1 << bit);
}

void GameSubContext::func_80008DB8() {
    Unk_80128FD8* obj = D_80128FD8;
    obj->vfunc44(0xCD);
    obj->vfunc54(obj);
    Unk_800CB950 p(obj, obj, 0x2E);
    s32 arg1 = D_80127304;
    func_800CB950(arg1, p, 1);
    if (unk104 != 0) {
        func_800CED50(D_801274D0);
    }
}

void GameSubContext::func_80008E80(s32 delta) {
    unkFC = unkFC + delta;
}

void GameSubContext::func_80008E90() {
    unkFC = unkFC + 1;
}

void GameSubContext::func_80008EA0() {
    unkFC = unkFD;
}

void GameSubContext::func_80008EAC() {
    unkFE = unkFF;
}

void GameSubContext::func_80008EB8(s32 delta) {
    s32 cap = unkFF;
    unkFE = unkFE + delta;
    if (cap < 0) {
        cap += 3;
    }
    if (unkFE > (cap >> 2)) {
        func_8004B848(D_80076D20, 8);
    }
    if (unkFE > unkFF) {
        unkFE = unkFF;
    }
    func_800DBE1C(D_80127AD0, unkFE, unkFF, D_8000075C);
}

void GameSubContext::func_80008F48(s32 val) {
    unk158 = val;
}

u8 GameSubContext::func_80008F50(u8 idx) {
    u8 bits = unk98[idx].unk13C;
    u8 count = 0;
    for (u8 i = 0; i < 8; i++) {
        if ((bits >> i) & 1) {
            count++;
        }
    }
    return count;
}

void GameSubContext::func_80008FA8() {
    delete[] unk98;
    func_800E8438(unk9C);
    delete unk9C;
    func_800E686C(unkA0);
    delete unkA0;
    func_800DA6A8(unkA4);
    delete unkA4;
    delete unkA8;
    func_800E38A0(unkAC);
    delete unkAC;
}

void GameSubContext::func_800090BC() {
    if (unk9C == NULL) {
        unk9C = new Unk_800E84B4();
        func_800E8440(unk9C);
    }
    if (unkA0 == NULL) {
        unkA0 = new Unk_800E69AC();
        func_800E68C4(unkA0);
    }
    Unk_800CB930* tmp = new Unk_800CB930();
    func_800CB8D8(tmp, D_80000750);
    if (unkA4 == NULL) {
        unkA4 = new Unk_800DA834();
        func_800DA720(unkA4);
    }
    func_800CB8BC(tmp);
    delete tmp;
    if (unkAC == NULL) {
        unkAC = new Unk_800E3F40();
        func_800E1A08(unkAC);
    }
}

GameSubContext::~GameSubContext() {
    D_8006AB10 = NULL;
}
