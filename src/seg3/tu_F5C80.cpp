#include "common.h"
#include "types/unk_801299F0.h"
#include "types/app.h"
#include "types/audio.h"
#include "types/gol_bin_parser.h"
#include "types/gol_camera_base.h"
#include "types/gol_file_parser.h"
#include "types/gol_string_table.h"
#include "types/gol_transform_base.h"
#include "types/render/gol_render_device.h"
#include "types/unk_800029A8.h"
#include "types/unk_80002AC8.h"
#include "types/unk_80129B60.h"
#include "types/unk_80129BC8.h"
#include "types/unk_80129C98.h"
#include "types/unk_80129D10.h"
#include "types/unk_80129D60.h"
#include "types/unk_80129DA0.h"
#include "types/unk_80129ED0.h"
#include "types/unk_8012D0D0.h"
#include "types/unk_8012D934.h"
#include "types/unk_801346BC.h"
#include "src/main/tu_4BF90.h"
#include "src/main/tu_8260.h"
#include "src/main/tu_E2C0.h"
#include "types/unk_80142D84.h"
#include "types/unk_8012C830.h"
#include "types/unk_8012C898.h"
#include "types/unk_8012C920.h"
#include "types/unk_8012C9A8.h"
#include "types/unk_8012CB30.h"
#include "src/seg3/tu_10A650.h"
#include "src/seg3/tu_F5C80.h"

// Emitted after the text parser's local destructor, in reverse order of definition.
inline s32 Unk_801299F0::func_801314BC() {
    return platform != NULL;
}

inline u32 Unk_801299F0::func_801314B0() {
    return soundBankCount;
}

inline Unk_80004100* Unk_801299F0::func_80131498(u32 i) {
    return soundBanks[i];
}

inline u32 Unk_801299F0::func_8013148C() {
    return stringTableCount;
}

inline u32 Unk_801299F0::func_80131480() {
    return embCount;
}

inline Unk_80129ED0* Unk_801299F0::func_80131458(u32 i) {
    return &embs[i];
}

inline Unk_80129D10* Unk_801299F0::func_8013143C(const char* name) {
    return (Unk_80129D10*)names3F.findByName(name);
}

inline GolStringTable* Unk_801299F0::func_80131430() {
    return stringTable0;
}

inline void Unk_801299F0::func_80131428(GolStringTable* table) {
    stringTable0 = table;
}

inline u32 Unk_801299F0::func_8013141C() {
    return count3F;
}

#include "types/unk_800400C0.h"

// The heap the scene's arrays come from (-1: the default; func_8013084C).
s32 D_801481A0 = -1;

Unk_801299F0::Unk_801299F0() {
    func_8012DB5C();
}

Unk_801299F0::~Unk_801299F0() {
    func_8012E22C();
}

void Unk_801299F0::func_8012DB5C() {
    platform = NULL;
    device = NULL;
    sound = NULL;
    movies = NULL;
    unk64 = NULL;
    embCount = 0;
    embs = NULL;
    mafs = NULL;
    embNames = NULL;
    stringTableCount = 0;
    stringTables = NULL;
    stringTableNames = NULL;
    soundBankCount = 0;
    soundBanks = NULL;
    soundBankNames = NULL;
    fontCount = 0;
    fonts = NULL;
    fontNames = NULL;
    imageCount = 0;
    images = NULL;
    imageNames = NULL;
    count2B = 0;
    elems2B = NULL;
    count2F = 0;
    elems2F = NULL;
    count36 = 0;
    elems36 = NULL;
    count3C = 0;
    elems3C = NULL;
    count60 = 0;
    elems60 = NULL;
    count3F = 0;
    elems3F = NULL;
    count4D = 0;
    elems4D = NULL;
    effectCount50 = 0;
    effects50 = NULL;
    effectCount51 = 0;
    effects51 = NULL;
    effectCount52 = 0;
    effects52 = NULL;
    effectCount53 = 0;
    effects53 = NULL;
    effectCount54 = 0;
    effects54 = NULL;
    effectCount55 = 0;
    effects55 = NULL;
    effectCount56 = 0;
    effects56 = NULL;
    effectCount57 = 0;
    effects57 = NULL;
    effectCount58 = 0;
    effects58 = NULL;
    effectCount59 = 0;
    effects59 = NULL;
    effectCount5A = 0;
    effects5A = NULL;
    effectCount5B = 0;
    effects5B = NULL;
    stringTable0 = NULL;
}

// Whether `name` + `ext` is a file (func_80131354).
static inline s32 fileExists(const char* name, const char* ext) {
    char* path = new char[strlen(name) + strlen(ext) + 1];
    s32 err;

    if (path == NULL) {
        __assert("", 0, 0, 0);
    }
    strcpy(path, name);
    strcat(path, ext);
    err = GolStream::findFile(path);
    delete[] path;
    return err == 0;
}

// Loads the scene `name` (".ceb" when binary): frees the one loaded, reads the elements, then
// loads their files.
void Unk_801299F0::func_8012DC50(Unk_80003278* platform, GolRenderDevice* device,
                                 Unk_80003BF8* sound, Unk_80142D84* movies, const char* name,
                                 s32 binary) {
    GolFileParser* parser;
    s32 token;

    if (this->platform != NULL) {
        func_8012E22C();
    }
    if (binary) {
        if (!fileExists(name, ".ceb")) {
            return;
        }
        parser = new GolBinParser();
        if (parser == NULL) {
            __assert("", 0, 0, 0);
        }
        parser->setExtension(".ceb");
    } else {
        parser = new Unk_80001910();
        if (parser == NULL) {
            __assert("", 0, 0, 0);
        }
        if (!fileExists(name, parser->getExtension())) {
            delete parser;
            return;
        }
    }
    this->platform = platform;
    this->device = device;
    this->movies = movies;
    this->sound = sound;
    sound->vfunc11(&listener);
    parser->selectDriver(name);
    while ((token = parser->nextToken()) != 0) {
        switch (token) {
            case 0x27:
                func_8012E984(parser);
                break;
            case 0x28:
                func_8012EBA4(parser);
                break;
            case 0x5C:
                func_8012EEAC(parser);
                break;
            case 0x29:
                func_8012F050(parser);
                break;
            case 0x2A:
                func_8012F1B8(parser);
                break;
            case 0x2B:
                func_8012F320(parser);
                break;
            case 0x2F:
                func_8012F4E8(parser);
                break;
            case 0x36:
                func_8012F6B0(parser);
                break;
            case 0x3C:
                func_8012F878(parser);
                break;
            case 0x60:
                func_8012FA40(parser);
                break;
            case 0x3F:
                func_8012FC5C(parser);
                break;
            case 0x4D:
                func_8012FE28(parser);
                break;
            case 0x50:
                func_8012FFFC(parser, 0x50, &effectCount50, &effects50, &effectNames50);
                break;
            case 0x51:
                func_8012FFFC(parser, 0x51, &effectCount51, &effects51, &effectNames51);
                break;
            case 0x52:
                func_8012FFFC(parser, 0x52, &effectCount52, &effects52, &effectNames52);
                break;
            case 0x53:
                func_8012FFFC(parser, 0x53, &effectCount53, &effects53, &effectNames53);
                break;
            case 0x54:
                func_8012FFFC(parser, 0x54, &effectCount54, &effects54, &effectNames54);
                break;
            case 0x55:
                func_8012FFFC(parser, 0x55, &effectCount55, &effects55, &effectNames55);
                break;
            case 0x56:
                func_8012FFFC(parser, 0x56, &effectCount56, &effects56, &effectNames56);
                break;
            case 0x57:
                func_8012FFFC(parser, 0x57, &effectCount57, &effects57, &effectNames57);
                break;
            case 0x58:
                func_8012FFFC(parser, 0x58, &effectCount58, &effects58, &effectNames58);
                break;
            case 0x59:
                func_8012FFFC(parser, 0x59, &effectCount59, &effects59, &effectNames59);
                break;
            case 0x5A:
                func_8012FFFC(parser, 0x5A, &effectCount5A, &effects5A, &effectNames5A);
                break;
            case 0x5B:
                func_8012FFFC(parser, 0x5B, &effectCount5B, &effects5B, &effectNames5B);
                break;
            default:
                parser->parseError(0);
                break;
        }
    }
    parser->close();
    delete parser;
    func_80131254(binary);
    func_8012ED88();
    func_801311B0();
    func_801310D8(binary);
    func_80131000(binary);
    func_80130F98();
    func_80130F34();
}

void Unk_801299F0::func_8012E22C() {
    u32 i;

    if (sound != NULL) {
        sound->vfunc12(&listener);
    }
    if (soundBanks != NULL) {
        for (i = 0; i < soundBankCount; i++) {
            if (soundBanks[i] != NULL) {
                sound->vfunc8(soundBanks[i]);
            }
        }
        delete[] soundBanks;
    }
    delete[] soundBankNames;
    if (fonts != NULL) {
        for (i = 0; i < fontCount; i++) {
            if (fonts[i] != NULL) {
                platform->vfunc27(fonts[i]);
            }
        }
        delete[] fonts;
    }
    delete[] fontNames;
    if (images != NULL) {
        for (i = 0; i < imageCount; i++) {
            if (images[i] != NULL) {
                platform->vfunc26(images[i]);
            }
        }
        delete[] images;
    }
    delete[] imageNames;
    delete[] embs;
    delete[] embNames;
    delete[] mafs;
    delete[] stringTables;
    delete[] stringTableNames;
    delete[] elems2B;
    delete[] elems2F;
    delete[] elems36;
    delete[] elems3C;
    delete unk64;
    delete[] elems60;
    delete[] elems3F;
    delete[] elems4D;
    delete[] effects50;
    delete[] effects51;
    delete[] effects52;
    delete[] effects53;
    delete[] effects54;
    delete[] effects55;
    delete[] effects56;
    delete[] effects57;
    delete[] effects58;
    delete[] effects59;
    delete[] effects5A;
    delete[] effects5B;
    names2B.GolNameTable::vfunc3();
    names2F.GolNameTable::vfunc3();
    names36.GolNameTable::vfunc3();
    names3C.GolNameTable::vfunc3();
    names60.GolNameTable::vfunc3();
    names3F.GolNameTable::vfunc3();
    names4D.GolNameTable::vfunc3();
    effectNames50.GolNameTable::vfunc3();
    effectNames51.GolNameTable::vfunc3();
    effectNames52.GolNameTable::vfunc3();
    effectNames53.GolNameTable::vfunc3();
    effectNames54.GolNameTable::vfunc3();
    effectNames55.GolNameTable::vfunc3();
    effectNames56.GolNameTable::vfunc3();
    effectNames57.GolNameTable::vfunc3();
    effectNames58.GolNameTable::vfunc3();
    effectNames59.GolNameTable::vfunc3();
    effectNames5A.GolNameTable::vfunc3();
    effectNames5B.GolNameTable::vfunc3();
    func_8012DB5C();
}

// Token 0x27: the `.emb` sets.
void Unk_801299F0::func_8012E984(GolFileParser* parser) {
    u32 i;

    if (embs != NULL) {
        parser->parseError(0x12);
    }
    parser->expectToken(7);
    if ((embCount = parser->readInt()) == 0) {
        parser->parseError(4);
    }
    parser->expectToken(8);
    parser->expectToken(5);
    func_8004B3BC(D_801481A0);
    embs = new Unk_80129ED0[embCount];
    mafs = new Unk_8012D0D0[embCount];
    func_8004B390();
    embNames = new char[embCount][9];
    if (embs == NULL || mafs == NULL || embNames == NULL) {
        __assert("", 0, 0, 0);
    }
    i = 0;
    while (1) {
        if (i >= embCount) {
            break;
        }
        parser->nextToken();
        strncpy(embNames[i], (char*)parser->stringValue, 8);
        embNames[i][8] = '\0';
        i++;
    }
    parser->expectToken(6);
}

// Token 0x28: the string tables (".srf").
void Unk_801299F0::func_8012EBA4(GolFileParser* parser) {
    u32 i;

    if (stringTables != NULL) {
        parser->parseError(0x12);
    }
    parser->expectToken(7);
    if ((stringTableCount = parser->readInt()) == 0) {
        parser->parseError(4);
    }
    parser->expectToken(8);
    parser->expectToken(5);
    func_8004B3BC(D_801481A0);
    stringTables = new GolStringTable[stringTableCount];
    func_8004B390();
    stringTableNames = new char[stringTableCount][13];
    if (stringTables == NULL || stringTableNames == NULL) {
        __assert("", 0, 0, 0);
    }
    i = 0;
    while (1) {
        if (i >= stringTableCount) {
            break;
        }
        parser->nextToken();
        strncpy(stringTableNames[i], (char*)parser->stringValue, 8);
        stringTableNames[i][8] = '\0';
        strcat(stringTableNames[i], ".srf");
        stringTables[i].init();
        i++;
    }
    parser->expectToken(6);
}

// Loads the string tables.
void Unk_801299F0::func_8012ED88() {
    u32 i;

    if (stringTableNames != NULL) {
        for (i = 0; i < stringTableCount; i++) {
            char msg[0x30];

            stringTables[i].init();
            if (!stringTables[i].load(stringTableNames[i])) {
                strcpy(msg, "Unable to open: ");
                strcat(msg, stringTableNames[i]);
                __assert("", 0, 0, 0);
            }
        }
        delete[] stringTableNames;
        stringTableNames = NULL;
    }
}

// Token 0x5C: the sound banks.
void Unk_801299F0::func_8012EEAC(GolFileParser* parser) {
    u32 i;

    if (soundBanks != NULL) {
        parser->parseError(0x12);
    }
    parser->expectToken(7);
    if ((soundBankCount = parser->readInt()) == 0) {
        parser->parseError(4);
    }
    parser->expectToken(8);
    parser->expectToken(5);
    func_8004B3BC(D_801481A0);
    soundBanks = new Unk_80004100*[soundBankCount];
    func_8004B390();
    if (soundBanks == NULL) {
        __assert("", 0, 0, 0);
    }
    soundBankNames = new char[soundBankCount][9];
    if (soundBankNames == NULL) {
        __assert("", 0, 0, 0);
    }
    i = 0;
    while (1) {
        if (i >= soundBankCount) {
            break;
        }
        parser->nextToken();
        strncpy(soundBankNames[i], (char*)parser->stringValue, 8);
        soundBankNames[i][8] = '\0';
        soundBanks[i] = sound->vfunc7();
        i++;
    }
    parser->expectToken(6);
}

// Token 0x29: the fonts.
void Unk_801299F0::func_8012F050(GolFileParser* parser) {
    u32 i;

    if (fonts != NULL) {
        parser->parseError(0x12);
    }
    parser->expectToken(7);
    if ((fontCount = parser->readInt()) == 0) {
        parser->parseError(4);
    }
    parser->expectToken(8);
    parser->expectToken(5);
    func_8004B3BC(D_801481A0);
    fonts = new Unk_800029A8*[fontCount];
    func_8004B390();
    fontNames = new char[fontCount][9];
    if (fonts == NULL || fontNames == NULL) {
        __assert("", 0, 0, 0);
    }
    i = 0;
    while (1) {
        if (i >= fontCount) {
            break;
        }
        parser->nextToken();
        strncpy(fontNames[i], (char*)parser->stringValue, 8);
        fontNames[i][8] = '\0';
        i++;
    }
    parser->expectToken(6);
}

// Token 0x2A: the image sets.
void Unk_801299F0::func_8012F1B8(GolFileParser* parser) {
    u32 i;

    if (images != NULL) {
        parser->parseError(0x12);
    }
    parser->expectToken(7);
    if ((imageCount = parser->readInt()) == 0) {
        parser->parseError(4);
    }
    parser->expectToken(8);
    parser->expectToken(5);
    func_8004B3BC(D_801481A0);
    images = new Unk_80002AC8*[imageCount];
    func_8004B390();
    imageNames = new char[imageCount][9];
    if (images == NULL || imageNames == NULL) {
        __assert("", 0, 0, 0);
    }
    i = 0;
    while (1) {
        if (i >= imageCount) {
            break;
        }
        parser->nextToken();
        strncpy(imageNames[i], (char*)parser->stringValue, 8);
        imageNames[i][8] = '\0';
        i++;
    }
    parser->expectToken(6);
}

// Token 0x2B: tu_FBD10's elements.
void Unk_801299F0::func_8012F320(GolFileParser* parser) {
    u32 i;

    if (elems2B != NULL) {
        parser->parseError(0x12);
    }
    parser->expectToken(7);
    if ((count2B = parser->readInt()) == 0) {
        parser->parseError(4);
    }
    parser->expectToken(8);
    parser->expectToken(5);
    names2B.GolNameTable::vfunc2(count2B);
    func_8004B3BC(D_801481A0);
    elems2B = new Unk_80129DA0[count2B];
    func_8004B390();
    if (elems2B == NULL) {
        __assert("", 0, 0, 0);
    }
    for (i = 0; i < count2B; i++) {
        char name[8];

        parser->expectToken(0x2B);
        parser->nextToken();
        strncpy(name, (char*)parser->stringValue, 8);
        names2B.addName(name, &elems2B[i]);
        elems2B[i].func_80133C20(parser, this);
    }
    parser->expectToken(6);
}

// Token 0x2F: tu_FA860's elements.
void Unk_801299F0::func_8012F4E8(GolFileParser* parser) {
    u32 i;

    if (elems2F != NULL) {
        parser->parseError(0x12);
    }
    parser->expectToken(7);
    if ((count2F = parser->readInt()) == 0) {
        parser->parseError(4);
    }
    parser->expectToken(8);
    parser->expectToken(5);
    names2F.GolNameTable::vfunc2(count2F);
    func_8004B3BC(D_801481A0);
    elems2F = new Unk_80129C10[count2F];
    func_8004B390();
    if (elems2F == NULL) {
        __assert("", 0, 0, 0);
    }
    for (i = 0; i < count2F; i++) {
        char name[8];

        parser->expectToken(0x2F);
        parser->nextToken();
        strncpy(name, (char*)parser->stringValue, 8);
        names2F.addName(name, &elems2F[i]);
        elems2F[i].func_80132800(parser, this);
    }
    parser->expectToken(6);
}

// Token 0x36: tu_FAC90's elements.
void Unk_801299F0::func_8012F6B0(GolFileParser* parser) {
    u32 i;

    if (elems36 != NULL) {
        parser->parseError(0x12);
    }
    parser->expectToken(7);
    if ((count36 = parser->readInt()) == 0) {
        parser->parseError(4);
    }
    parser->expectToken(8);
    parser->expectToken(5);
    names36.GolNameTable::vfunc2(count36);
    func_8004B3BC(D_801481A0);
    elems36 = new Unk_80129C98[count36];
    func_8004B390();
    if (elems36 == NULL) {
        __assert("", 0, 0, 0);
    }
    for (i = 0; i < count36; i++) {
        char name[8];

        parser->expectToken(0x36);
        parser->nextToken();
        strncpy(name, (char*)parser->stringValue, 8);
        names36.addName(name, &elems36[i]);
        elems36[i].func_80132960(parser, this);
    }
    parser->expectToken(6);
}

// Token 0x3C: tu_FA220's elements.
void Unk_801299F0::func_8012F878(GolFileParser* parser) {
    u32 i;

    if (elems3C != NULL) {
        parser->parseError(0x12);
    }
    parser->expectToken(7);
    if ((count3C = parser->readInt()) == 0) {
        parser->parseError(4);
    }
    parser->expectToken(8);
    parser->expectToken(5);
    names3C.GolNameTable::vfunc2(count3C);
    func_8004B3BC(D_801481A0);
    elems3C = new Unk_80129BC8[count3C];
    func_8004B390();
    if (elems3C == NULL) {
        __assert("", 0, 0, 0);
    }
    for (i = 0; i < count3C; i++) {
        char name[8];

        parser->expectToken(0x3C);
        parser->nextToken();
        strncpy(name, (char*)parser->stringValue, 8);
        names3C.addName(name, &elems3C[i]);
        elems3C[i].func_80131EF0(parser, this);
    }
    parser->expectToken(6);
}

// Token 0x60: tu_FB9B0's elements, with tu_FC500's object for them.
void Unk_801299F0::func_8012FA40(GolFileParser* parser) {
    u32 i;

    if (elems60 != NULL) {
        parser->parseError(0x12);
    }
    parser->expectToken(7);
    if ((count60 = parser->readInt()) == 0) {
        parser->parseError(4);
    }
    parser->expectToken(8);
    parser->expectToken(5);
    names60.GolNameTable::vfunc2(count60);
    func_8004B3BC(D_801481A0);
    elems60 = new Unk_80129D60[count60];
    unk64 = new Unk_801346BC();
    func_8004B390();
    if (elems60 == NULL) {
        __assert("", 0, 0, 0);
    }
    if (unk64 == NULL) {
        __assert("", 0, 0, 0);
    }
    unk64->func_801341D0(2);
    for (i = 0; i < count60; i++) {
        char name[8];

        parser->expectToken(0x60);
        parser->nextToken();
        strncpy(name, (char*)parser->stringValue, 8);
        names60.addName(name, &elems60[i]);
        elems60[i].func_80133680(parser, this, unk64, device);
    }
    parser->expectToken(6);
}

// Token 0x3F: tu_FB4B0's elements.
void Unk_801299F0::func_8012FC5C(GolFileParser* parser) {
    u32 i;

    if (elems3F != NULL) {
        parser->parseError(0x12);
    }
    parser->expectToken(7);
    if ((count3F = parser->readInt()) == 0) {
        parser->parseError(4);
    }
    parser->expectToken(8);
    parser->expectToken(5);
    names3F.GolNameTable::vfunc2(count3F);
    func_8004B3BC(D_801481A0);
    elems3F = new Unk_80129D10[count3F];
    func_8004B390();
    if (elems3F == NULL) {
        __assert("", 0, 0, 0);
    }
    for (i = 0; i < count3F; i++) {
        char name[8];

        parser->expectToken(0x3F);
        parser->nextToken();
        strncpy(name, (char*)parser->stringValue, 8);
        names3F.addName(name, &elems3F[i]);
        elems3F[i].func_80133180(parser, this, device);
    }
    parser->expectToken(6);
}

// Token 0x4D: tu_F9800's elements.
void Unk_801299F0::func_8012FE28(GolFileParser* parser) {
    u32 i;

    if (elems4D != NULL) {
        parser->parseError(0x12);
    }
    parser->expectToken(7);
    if ((count4D = parser->readInt()) == 0) {
        parser->parseError(4);
    }
    parser->expectToken(8);
    parser->expectToken(5);
    names4D.GolNameTable::vfunc2(count4D);
    func_8004B3BC(D_801481A0);
    elems4D = new Unk_80129B60[count4D];
    func_8004B390();
    if (elems4D == NULL) {
        __assert("", 0, 0, 0);
    }
    for (i = 0; i < count4D; i++) {
        char name[8];

        parser->expectToken(0x4D);
        parser->nextToken();
        strncpy(name, (char*)parser->stringValue, 8);
        names4D.addName(name, &elems4D[i]);
        elems4D[i].func_80131D48(parser, this, device);
    }
    parser->expectToken(6);
}

// Tokens 0x50..0x5B: effects, each `token { name { kind on|off element } }`: effects of one
// name are linked from the first; each switches an element of `kind` found by name.
void Unk_801299F0::func_8012FFFC(GolFileParser* parser, s32 token, u32* count,
                                 Unk_8012D934** effects, GolNameTable* names) {
    s32 on = 0;
    Unk_801296E8* target = NULL;
    u32 n;
    Unk_8012D934* arr;
    Unk_8012D934* e;
    Unk_8012D934* end;

    if (*effects != NULL) {
        parser->parseError(0x12);
    }
    parser->expectToken(7);
    if ((n = parser->readInt()) == 0) {
        parser->parseError(4);
    }
    parser->expectToken(8);
    parser->expectToken(5);
    *count = n;
    names->vfunc2(n);
    func_8004B3BC(D_801481A0);
    arr = new Unk_8012D934[n];
    func_8004B390();
    if (arr == NULL) {
        __assert("", 0, 0, 0);
    }
    *effects = arr;
    e = arr;
    for (end = e + n; e < end; e++) {
        char name[8];
        char targetName[8];
        char msg[0x40];
        Unk_8012D934* first;
        s32 kind;
        s32 state;

        parser->expectToken(token);
        parser->nextToken();
        strncpy(name, (char*)parser->stringValue, 8);
        first = (Unk_8012D934*)names->findByName(name);
        if (first != NULL) {
            e->next = first->next;
            first->next = e;
        } else {
            names->addName(name, e);
        }
        parser->expectToken(5);
        kind = parser->nextToken();
        state = parser->nextToken();
        if (state == 0x4E) {
            on = 1;
        } else if (state == 0x4F) {
            on = 0;
        } else {
            parser->parseError(0x13);
        }
        parser->nextToken();
        strncpy(targetName, (char*)parser->stringValue, 8);
        switch (kind) {
            case 0x2B:
                target = (Unk_801296E8*)names2B.findByName(targetName);
                break;
            case 0x2F:
                target = (Unk_801296E8*)names2F.findByName(targetName);
                break;
            case 0x36:
                target = (Unk_801296E8*)names36.findByName(targetName);
                break;
            case 0x3C:
                target = (Unk_801296E8*)names3C.findByName(targetName);
                break;
            case 0x60:
                target = (Unk_801296E8*)names60.findByName(targetName);
                break;
            case 0x3F:
                target = (Unk_801296E8*)names3F.findByName(targetName);
                break;
            case 0x4D:
                target = (Unk_801296E8*)names4D.findByName(targetName);
                break;
            default:
                parser->parseError(0);
                break;
        }
        if (target == NULL) {
            strncpy(msg, targetName, 8);
            msg[8] = '\0';
            strcat(msg, ": Unable to find effect");
            __assert("", 0, 0, 0);
        }
        e->func_8012D928(on, target);
        parser->expectToken(6);
    }
    parser->expectToken(6);
}

// Advances the elements by `dt` milliseconds.
void Unk_801299F0::func_8013038C(s32 dt) {
    u32 i;

    if (platform != NULL) {
        f32 t = dt * 0.001f;

        for (i = 0; i < count2B; i++) {
            elems2B[i].func_80133A54(t);
        }
        for (i = 0; i < count2F; i++) {
            elems2F[i].func_80132604();
        }
        for (i = 0; i < count36; i++) {
            elems36[i].func_80132C30();
        }
        for (i = 0; i < embCount; i++) {
            embs[i].func_8013540C(dt);
        }
        for (i = 0; i < count3F; i++) {
            elems3F[i].func_801319CC(t);
        }
        for (i = 0; i < count4D; i++) {
            elems4D[i].func_801319CC(t);
        }
        for (i = 0; i < count3C; i++) {
            elems3C[i].func_801320E4(dt);
        }
        if (unk64 != NULL) {
            unk64->func_80134428(dt);
        }
    }
}

static inline void vec3_cross(Vec3f* a, Vec3f* b, Vec3f* out) {
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

// Puts the listener at the camera, facing along it.
void Unk_801299F0::func_80130564(GolCameraBase* camera) {
    Vec3f pos;
    Vec3f up;
    Vec3f dir;
    Unk_8003C700* l;

    camera->node->vfunc17(&pos.x);
    camera->node->vfunc15(&up.x);
    camera->node->vfunc14(&dir.x);
    l = &listener;
    dir.x = -dir.x;
    dir.y = -dir.y;
    dir.z = -dir.z;
    listener.pos = pos;
    l->unk44 = 1;
    listener.unk18 = up;
    listener.unk24 = dir;
    vec3_cross(&listener.unk24, &listener.unk18, &listener.unk30);
    vec3_normalize(&listener.unk30, &listener.unk30);
    l->unk44 = 1;
}

// Puts every element back in its start state.
void Unk_801299F0::func_801306DC() {
    u32 i;

    for (i = 0; i < count2B; i++) {
        elems2B[i].vfunc7();
    }
    for (i = 0; i < count2F; i++) {
        elems2F[i].vfunc7();
    }
    for (i = 0; i < count36; i++) {
        elems36[i].vfunc7();
    }
    for (i = 0; i < count3F; i++) {
        elems3F[i].vfunc7();
    }
    for (i = 0; i < count4D; i++) {
        elems4D[i].vfunc7();
    }
}

void func_8013084C(s32 heap) {
    D_801481A0 = heap;
}

// String table `i`; table 0 can be replaced (func_80131428).
GolStringTable* Unk_801299F0::func_80130858(u32 i) {
    if (i == 0 && stringTable0 != NULL) {
        return stringTable0;
    }
    return &stringTables[i];
}

void* Unk_801299F0::func_80130888(const char* name) {
    return movies->func_80142928(name);
}

void* Unk_801299F0::func_801308A8(const char* name) {
    return movies->func_801429AC(name);
}

void* Unk_801299F0::func_801308C8(const char* name) {
    return movies->func_80142A30(name);
}

// Draws the image and text elements.
void Unk_801299F0::func_801308E8(GolRenderDevice* device) {
    u32 i;

    if (platform != NULL) {
        device->vfunc58(0);
        for (i = 0; i < count4D; i++) {
            elems4D[i].func_80131648(device);
        }
        for (i = 0; i < count3F; i++) {
            elems3F[i].func_80131648(device);
        }
        if (unk64 != NULL) {
            unk64->func_801343A8(device);
        }
        device->vfunc57();
    }
}

void Unk_801299F0::func_801309D4(GolRenderDevice* device) {
    u32 i;

    if (platform != NULL) {
        for (i = 0; i < embCount; i++) {
            embs[i].func_8013530C(device);
        }
    }
}

void Unk_801299F0::func_80130A4C(GolRenderDevice* device) {
    u32 i;

    if (platform != NULL) {
        func_80130564(device->unk8);
        for (i = 0; i < embCount; i++) {
            embs[i].func_8013538C(device);
        }
    }
}

// The effect slots: run every effect of `name` of one kind.
void Unk_801299F0::vfunc12(Unk_80142D84_Movie* movie, Unk_8012C960* ev, Unk_8012C920* self) {
    GolNameTable* names = &effectNames5B;

    if (names->entries != NULL) {
        Unk_8012D934* e = (Unk_8012D934*)names->findByName(ev->name);

        while (1) {
            if (e == NULL) {
                break;
            }
            e->func_8012D700(self);
            e = e->next;
        }
    }
}

void Unk_801299F0::vfunc11(Unk_80142D84_Movie* movie, Unk_8012C960* ev, Unk_8012C920* self) {
    GolNameTable* names = &effectNames5A;

    if (names->entries != NULL) {
        Unk_8012D934* e = (Unk_8012D934*)names->findByName(ev->name);

        while (1) {
            if (e == NULL) {
                break;
            }
            e->func_8012D700(self);
            e = e->next;
        }
    }
}

void Unk_801299F0::vfunc10(Unk_80142D84_Movie* movie, Unk_8012C960* ev, Unk_8012C9A8* self) {
    GolNameTable* names = &effectNames59;

    if (names->entries != NULL) {
        Unk_8012D934* e = (Unk_8012D934*)names->findByName(ev->name);

        while (1) {
            if (e == NULL) {
                break;
            }
            e->func_8012D750(self);
            e = e->next;
        }
    }
}

void Unk_801299F0::vfunc9(Unk_80142D84_Movie* movie, Unk_8012C960* ev, Unk_8012C9A8* self) {
    GolNameTable* names = &effectNames58;

    if (names->entries != NULL) {
        Unk_8012D934* e = (Unk_8012D934*)names->findByName(ev->name);

        while (1) {
            if (e == NULL) {
                break;
            }
            e->func_8012D750(self);
            e = e->next;
        }
    }
}

void Unk_801299F0::vfunc8(Unk_80142D84_Movie* movie, Unk_8012C960* ev, Unk_8012CB30* self) {
    GolNameTable* names = &effectNames57;

    if (names->entries != NULL) {
        Unk_8012D934* e = (Unk_8012D934*)names->findByName(ev->name);

        while (1) {
            if (e == NULL) {
                break;
            }
            e->func_8012D7A0(self);
            e = e->next;
        }
    }
}

void Unk_801299F0::vfunc7(Unk_80142D84_Movie* movie, Unk_8012C960* ev, Unk_8012CB30* self) {
    GolNameTable* names = &effectNames56;

    if (names->entries != NULL) {
        Unk_8012D934* e = (Unk_8012D934*)names->findByName(ev->name);

        while (1) {
            if (e == NULL) {
                break;
            }
            e->func_8012D7A0(self);
            e = e->next;
        }
    }
}

void Unk_801299F0::vfunc6(Unk_80142D84_Movie* movie, Unk_8012C960* ev, Unk_8012C830* self) {
    GolNameTable* names = &effectNames55;

    if (names->entries != NULL) {
        Unk_8012D934* e = (Unk_8012D934*)names->findByName(ev->name);

        while (1) {
            if (e == NULL) {
                break;
            }
            e->func_8012D630(self);
            e = e->next;
        }
    }
}

void Unk_801299F0::vfunc5(Unk_80142D84_Movie* movie, Unk_8012C960* ev, Unk_8012C830* self) {
    GolNameTable* names = &effectNames54;

    if (names->entries != NULL) {
        Unk_8012D934* e = (Unk_8012D934*)names->findByName(ev->name);

        while (1) {
            if (e == NULL) {
                break;
            }
            e->func_8012D630(self);
            e = e->next;
        }
    }
}

void Unk_801299F0::vfunc4(Unk_80142D84_Movie* movie, Unk_8012C960* ev, Unk_8012C898* self) {
    GolNameTable* names = &effectNames53;

    if (names->entries != NULL) {
        Unk_8012D934* e = (Unk_8012D934*)names->findByName(ev->name);

        while (1) {
            if (e == NULL) {
                break;
            }
            e->func_8012D848(self);
            e = e->next;
        }
    }
}

void Unk_801299F0::vfunc3(Unk_80142D84_Movie* movie, Unk_8012C960* ev, Unk_8012C898* self) {
    GolNameTable* names = &effectNames52;

    if (names->entries != NULL) {
        Unk_8012D934* e = (Unk_8012D934*)names->findByName(ev->name);

        while (1) {
            if (e == NULL) {
                break;
            }
            e->func_8012D848(self);
            e = e->next;
        }
    }
}

void Unk_801299F0::vfunc2(Unk_80142D84_Movie* movie, Unk_8012C960* ev, Unk_8012C960* self) {
    GolNameTable* names = &effectNames51;

    if (names->entries != NULL) {
        Unk_8012D934* e = (Unk_8012D934*)names->findByName(ev->name);

        while (1) {
            if (e == NULL) {
                break;
            }
            e->func_8012D8D8();
            e = e->next;
        }
    }
}

void Unk_801299F0::vfunc1(Unk_80142D84_Movie* movie, Unk_8012C960* ev, Unk_8012C960* self) {
    GolNameTable* names = &effectNames50;

    if (names->entries != NULL) {
        Unk_8012D934* e = (Unk_8012D934*)names->findByName(ev->name);

        while (1) {
            if (e == NULL) {
                break;
            }
            e->func_8012D8D8();
            e = e->next;
        }
    }
}

void Unk_801299F0::func_80130F34() {
    u32 i;

    for (i = 0; i < count4D; i++) {
        elems4D[i].func_80131CCC(device);
    }
}

void Unk_801299F0::func_80130F98() {
    u32 i;

    for (i = 0; i < count3F; i++) {
        elems3F[i].func_801334D0(this, device);
    }
}

// Makes and loads the image sets.
void Unk_801299F0::func_80131000(s32 binary) {
    u32 i;

    if (imageNames != NULL) {
        for (i = 0; i < imageCount; i++) {
            images[i] = platform->vfunc13();
            images[i]->vfunc8(device, imageNames[i], binary);
        }
        delete[] imageNames;
        imageNames = NULL;
    }
}

// Makes and loads the fonts.
void Unk_801299F0::func_801310D8(s32 binary) {
    u32 i;

    if (fontNames != NULL) {
        for (i = 0; i < fontCount; i++) {
            fonts[i] = platform->vfunc14();
            fonts[i]->vfunc9(device, fontNames[i], binary);
        }
        delete[] fontNames;
        fontNames = NULL;
    }
}

// Loads the sound banks.
void Unk_801299F0::func_801311B0() {
    u32 i;

    if (soundBankNames != NULL) {
        for (i = 0; i < soundBankCount; i++) {
            soundBanks[i]->vfunc1(soundBankNames[i]);
        }
        delete[] soundBankNames;
        soundBankNames = NULL;
    }
}

// Loads the `.emb` sets and their resources.
void Unk_801299F0::func_80131254(s32 binary) {
    u32 i;

    if (embNames != NULL) {
        for (i = 0; i < embCount; i++) {
            mafs[i].vfunc2(device, embNames[i], binary);
            embs[i].func_80134D70(3, platform, device, &mafs[i], embNames[i], binary);
        }
        delete[] embNames;
        embNames = NULL;
    }
}

s32 Unk_801299F0::func_80131354(const char* name, const char* ext) {
    return fileExists(name, ext);
}
