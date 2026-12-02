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
#include "src/main/tu_7FE0.h"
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
#include "src/main/tu_4BF70.h"
#include "src/seg2/tu_85BC0.h"
#include "src/seg2/tu_88330.h"
#include "src/seg2/tu_BA020.h"
#include "src/seg2/tu_E5AB0.h"
#include "src/seg2/tu_E7550.h"
#include "src/seg2/tu_EB720.h"
#include "src/seg3/tu_F5430.h"

INCLUDE_RODATA("src/main/tu_7FE0", D_800004A0);

INCLUDE_RODATA("src/main/tu_7FE0", D_800004B0);

void func_800073E0(u8* src, s8* dest, s32 len) {
    u8* buf;
    u8* end;
    u8 c;

    for (buf = src, end = src + len; buf < end; buf++) {
        c = *buf;
        if (c == '\0') {
            if (buf != src) {
                *(dest++) = '\0';
                return;
            } else {
                *(dest++) = ' ';
                continue;
            }
        } else if ((u8)(c - 0x1A) < 0x1A) {
            *(dest++) = c + 0x27;
        } else if ((u8)(c - 0x10) < 0xA) {
            *(dest++) = c + 0x20;
        } else if (c == 0xF) {
            *(dest++) = ' ';
        } else if ((u8)(c - 0x38) < 6) {
            *(dest++) = c + 0xF2;
        } else if ((u8)(c - 0x34) < 3) {
            *(dest++) = c + 0xED;
        } else if (c == 0x37) {
            *(dest++) = '\'';
        } else if (c == 0x3E) {
            *(dest++) = ':';
        } else if (c == 0x3F) {
            *(dest++) = '=';
        } else if (c == 0x40) {
            *(dest++) = '?';
        } else if (c == 0x41) {
            *(dest++) = '@';
        } else {
            *(dest++) = '*';
        }
    }
}

void func_8000752C(u8* src, s8* dest, s32 len) {
    u8* end;
    u8 c;

    for (end = src + len; src < end; src++) {
        if (*src == '\0') {
            *dest = '\0';
            return;
        }
        c = toupper(*src);
        if ((u8)(c - 0x41) < 0x1A) {
            *(dest++) = c + 0xD9;
        } else if ((u8)(c - 0x30) < 0xA) {
            *(dest++) = c + 0xE0;
        } else if (c == 0x20) {
            *(dest++) = 0xF;
        } else if ((u8)(c - 0x2A) < 6) {
            *(dest++) = c + 0xE;
        } else if ((u8)(c - 0x21) < 3) {
            *(dest++) = c + 0x13;
        } else if (c == 0x27) {
            *(dest++) = 0x37;
        } else if (c == 0x3A) {
            *(dest++) = 0x3E;
        } else if (c == 0x3D) {
            *(dest++) = 0x3F;
        } else if (c == 0x3F) {
            *(dest++) = 0x40;
        } else if (c == 0x40) {
            *(dest++) = 0x41;
        } else {
            *(dest++) = 0x38;
        }
    }
}

#ifdef NON_MATCHING
void func_80007660(void) {  // differs: unverified draft (paperboy-n64)
    s32 total_size = ((D_8006AAF0 * D_8006AAF4 * D_8006AAF8) >> 2) + 0x100;
    D_8006AAD0 = D_800768F0.alloc(total_size, 6);

    total_size += 0x3C800;
    D_8006AAD4 = D_800768F0.alloc(0x3C800, 6);

    total_size += 0x28000;
    D_8006AAD8 = D_800768F0.alloc(0x28000, 4);

    total_size += 0x38000;
    D_8006AADC = D_800768F0.alloc(0x38000, 6);

    total_size += 0x8800;
    D_8006AAE0 = D_800768F0.alloc(0x8800, 3);

    total_size += 0x1C000;
    D_8006AAE4 = D_800768F0.alloc(0x1C000, 3);

    s32 temp_s0 = ((D_8006AAF0 * D_8006AAF4 << 4) >> 3) + 0x100;
    total_size += temp_s0;

    D_8006AAE8 = D_800768F0.alloc((D_8006D5F0 - total_size) - 0x80, 3);
    D_8006AAEC = D_800768F0.alloc(temp_s0, 6);

    func_8002BECC(D_8006AAD0);
    Unk_8002BD80::func_8002BD30(D_8006AAD4);
    func_80036BF4(D_8006AAD4);
    GolStream::setSectorSize(D_8006AAD8);
    func_8004527C(D_8006AAD8);
    func_8003D76C(D_8006AADC);
    Unk_80003A08::func_8003B3A0(D_8006AAEC);
    func_8003DE3C(D_8006AAE0);
    func_8003E42C(D_8006AAE0);
    func_8004B3BC(D_8006AAE8);
}
#else
INCLUDE_ASM("src/main/tu_7FE0", func_80007660);
#endif

// The compiler's static constructor and destructor of D_8006A480 (GameContext). The compiler
// writes them after a TU's ordinary functions, so the TU ends here (research/decomp/main_tu_7FE0.md).
INCLUDE_ASM("src/main/tu_7FE0", func_80007898);

INCLUDE_ASM("src/main/tu_7FE0", func_800078B8);

#ifdef NON_MATCHING
// differs: the code matches; the ROM has 8 bytes of linker padding after its jump table (a TU
// boundary before func_80007A60) that this TU cannot emit
void func_800078DC(s32 errCode, const char* file, s32 line, const char* prettyMsg) {
    const char* msg;
    const char* p = prettyMsg;

    switch (errCode) {
        case 0:
            msg = "Invalid error condition";
            break;
        case -1:
            msg = "General error occurred";
            break;
        case -2:
            msg = "Invalid parameter detected";
            break;
        case -3:
            msg = "Invalid value detected";
            break;
        case -4:
            msg = "Out of memory error occured";
            break;
        case -5:
            msg = "Critical resource busy";
            break;
        case -7:
            msg = "Assertion Failed";
            break;
        default:
            msg = "Unknown error condition occured";
            break;
    }
    if (p == NULL) {
        p = D_800004A0;
    }
    sprintf(D_80079360, D_800004B0, msg, file, line, p);
    __asm__("break 1, 7");
    while (1) {
    }
}
#else
INCLUDE_ASM("src/main/tu_7FE0", func_800078DC);
#endif

void __assert(const char* msg, const char* file, s32 line, const char* prettyMsg) {
    const char* p = prettyMsg;
    if (p == NULL) {
        p = D_800004A0;
    }
    sprintf(D_80079360, D_800004B0, msg, file, line, p);
    __asm__("break 1, 7");
    while (1) {
    }
}

s32 func_800079F4(s32 argc, u8** argv) {
    func_80007660();
    if (D_8006A480.func_80007F54(argc, argv) != 0) {
        D_8006A480.func_80007EC4();
        D_8006A480.func_80007F10();
    }
    return 0;
}

INCLUDE_RODATA("src/main/tu_7FE0", D_800005C0);

INCLUDE_RODATA("src/main/tu_7FE0", D_800005CC);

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
    this->unk4C->sched = (u8*)this->unk48->unk70 + 0x20;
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
