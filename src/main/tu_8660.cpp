#include "common.h"
#include "PR/os.h"
#include "segment_symbols.h"
#include "types/app.h"
#include "types/audio.h"
#include "types/game.h"
#include "types/gol_stream.h"
#include "types/gol_name_table.h"
#include "types/cmb_model_part_track_data.h"
#include "types/gol_model_material_table.h"
#include "types/gol_texture_palette.h"
#include "types/gol_paletted_texture.h"
#include "types/gdb_vertex_array.h"
#include "types/unk_80003978.h"
#include "types/unk_80002CF8.h"
#include "types/unk_800037A8.h"
#include "types/unk_80003A08.h"
#include "types/unk_8002BD80.h"
#include "types/heap.h"
#include "src/main/tu_8260.h"
#include "src/main/tu_8660.h"
#include "src/main/tu_109C0.h"
#include "src/main/tu_11B40.h"
#include "src/main/tu_18120.h"
#include "src/main/tu_23450.h"
#include "src/main/tu_28F80.h"
#include "src/main/tu_2C9A0.h"
#include "src/main/tu_2CD50.h"
#include "src/main/tu_2DC10.h"
#include "src/main/tu_2EBF0.h"
#include "src/main/tu_2F430.h"
#include "src/main/tu_318E0.h"
#include "src/main/tu_38440.h"
#include "src/main/tu_39890.h"
#include "src/main/tu_3A620.h"
#include "src/main/tu_3DE40.h"
#include "src/main/tu_3E8E0.h"
#include "src/main/tu_3EE50.h"
#include "src/main/tu_3F820.h"
#include "src/main/tu_41770.h"
#include "src/main/tu_43DD0.h"
#include "src/main/tu_455F0.h"
#include "src/main/tu_465A0.h"
#include "src/seg2/tu_85BC0.h"
#include "src/seg2/tu_88330.h"
#include "src/seg2/tu_BA020.h"
#include "src/seg2/tu_E5AB0.h"
#include "src/seg2/tu_E7550.h"
#include "src/seg2/tu_EB720.h"
#include "src/seg3/tu_F5430.h"

INCLUDE_RODATA("src/main/tu_8660", D_800005C0);

INCLUDE_RODATA("src/main/tu_8660", D_800005CC);

void GameContext::func_80007A60() {
    s32 size = (s32)(D_80129690 - D_800B1700);
    memset(D_800B1700, 0, size);
    osInvalDCache(D_800B1700, size);
    osInvalICache(D_800B1700, size);
    osPiStartDma(&this->unk30, 0, 0, (u32)seg2_ROM_START, D_800B1700, (s32)(seg3_ROM_START - seg2_ROM_START),
                 &this->unk14);
    osRecvMesg(&this->unk14, NULL, OS_MESG_BLOCK);

    Unk_800037A8::func_8003A340(D_8006AAE8);
    Unk_80002CF8::func_800308D8(D_8006AAE8);
    Unk_800037A8::func_8003A340(D_8006AAE8);
    Unk_80002CF8::func_800308D8(D_8006AAE8);
    func_80038C90(D_8006AAE8);
    GolNameTable::func_80024C10(D_8006AAE8);
    Unk_80003978::func_8003B1B4(D_8006AAE8);
    func_80037C08(D_8006AAE8);
    CmbModelPartTrackData::func_80020DA4(D_8006AAE8);
    func_80011500(D_8006AAE8);
    func_800284D8(D_8006AAE8);
    Unk_80003978::func_8003B1B4(D_8006AAE8);
    func_8011EC68(D_8006AAE8);
    func_8012016C(D_8006AAE8);
    func_80039A94(D_8006AAE8);
    func_8002E874(D_8006AAE8);
    GolModelMaterialTable::func_8002151C(D_8006AAE8);
    func_80124198(D_8006AAE8);
    func_8002DFF0(D_8006AAE8);
    func_8002C2CC(D_8006AAE8);
    func_8002DBBC(D_8006AAE8);
    func_80019080(D_8006AAE8);
    func_8002377C(D_8006AAE8);
    GdbVertexArray::func_80029654(D_8006AAE8);
    func_8003F97C(D_8006AAE4);
    D_80076170 = D_8006AAE8;
    D_80076630 = D_8006AAE8;
    GolTexturePalette::func_80026B50(D_8006AAE8);
    GolPalettedTexture::func_80026F10(D_8006AAE8);
    D_801286D4 = D_8006AAE8;
    func_80007D14();

    GameSubContext* actor = D_8006AB10;
    actor->func_800085B8();
    while (this->unk54.unkB4 != 0) {
        func_800BFF50(&this->unk54);
    }
    actor->func_80008FA8();
    func_80007CB8();
}

typedef void (*InitFunc)(void);

void func_80007CB8(void) {
    InitFunc* p = (InitFunc*)func_800BD7E0;
    InitFunc* end = (InitFunc*)addr_800BD7E0;
    if (p < end) {
        do {
            if (*p != NULL) {
                (*p)();
            }
            p += 4;
        } while (p < end);
    }
}

void func_80007D14(void) {
    InitFunc* p = (InitFunc*)D_800BD7D0;
    InitFunc* end = (InitFunc*)func_800BD7E0;
    if (p < end) {
        do {
            if (*p != NULL) {
                (*p)();
            }
            p += 4;
        } while (p < end);
    }
}

void GameContext::func_80007D70() {
    if (this->unk4C != NULL) {
        this->unk4C->func_800092F8();
        delete this->unk4C;
        this->unk4C = NULL;
    }
    this->unk48->vfunc10();
}

void GameContext::func_80007DE0() {
    this->unk48->vfunc9(this->unk4, this->unk8, this->unkC, this->unk50);
#if defined(VERSION_PAL)
    osViBlack(1);
#endif
    GolStream::setCurrentDir("GAMEDATA\\AUDIO");
    this->unk4C = new Unk_80000830();
    this->unk4C->sched = &this->unk48->unk70->scheduler;
    this->unk4C->func_80009350(0x14);
    GolStream::setCurrentDir("GAMEDATA");
}

void GameContext::func_80007EC4() {
    if (this->unk48->unk0 & 1) {
        this->func_80007DE0();
        this->func_80007A60();
        this->func_80007D70();
    }
}

void GameContext::func_80007F10() {
    delete this->unk48;
    this->unk48 = NULL;
}

s32 GameContext::func_80007F54(s32, u8**) {
    this->unk48 = new Unk_80000B78();
    if (this->unk48->unk0 & 1) {
        this->func_80007F10();
    }
    this->unk48->vfunc2(D_800005CC, D_8006AAFC);
    osCreateMesgQueue(&this->unk14, &this->unk2C, 1);
    return 1;
}

GameContext::~GameContext() {
    D_8006AB04 = NULL;
}

inline s32 GameContext::func_80008194() {
    return this->unk10;
}

inline GameContext* GameContext::func_80008184() {
    return D_8006AB04;
}

inline s32 GameContext::func_80008174() {
    return D_8006AB04 != 0;
}

inline s32 GameContext::func_80008164() {
    return this->unk48->unk0 & 1;
}

inline Unk_80000B78* GameContext::func_80008158() {
    return this->unk48;
}

inline Unk_80003278* GameContext::func_80008148() {
    return this->unk48->unk6C;
}

inline s32 GameContext::func_80008138() {
    return this->unk48->unk78;
}

inline Unk_80000B78* GameContext::func_8000812C() {
    return this->unk48;
}

inline void GameContext::func_80008100() {
    this->unk48->vfunc13();
}

inline GameSubContext* GameContext::func_800080F8() {
    return &this->unk54;
}

inline GameContext::GameContext() : unk4C(NULL) {
    D_8006AB04 = this;
    unk4 = D_8006AAF0;
    unk8 = D_8006AAF4;
    unkC = D_8006AAF8;
    unk48 = 0;
    this->unk54.unkB0 = 1;
    unk50 = 0x58;
    this->unk54.unkB4 = 1;
    this->unk54.unkC8 = 1;
    this->unk54.unkCC = 0;
    this->unk54.unkD0 = 0;
    this->unk54.unkD4 = 1;
    unk10 = 1;
    this->unk54.unkB8 = 80.0f;
    this->unk54.unkBC = 4.0f;
    this->unk54.unkC0 = D_8006AB00;
}
