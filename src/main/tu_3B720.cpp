#include "common.h"
#include "types/unk_800038F0.h"
#include "types/gol_file_parser.h"
#include "src/main/tu_3B130.h"
#include "src/main/tu_4BF70.h"
#include "src/main/tu_7FE0.h"

void Unk_800038F0::vfunc2(GolFileParser* parser) {
    if (unk0 != 0) {
        vfunc4();
    }
    unk2 = 3;
    parser->expectToken(TOKEN_OPEN_BRACKET);
    s32 count = parser->readInt();
    if (count == 0) {
        parser->parseError(4);
    }
    parser->expectToken(TOKEN_CLOSE_BRACKET);
    parser->expectToken(TOKEN_OPEN_BRACE);
    vfunc3(count);
    for (u32 i = 0; i < unk0; i++) {
        unkC[i].unk0 = (s16)parser->readFloat();
        unkC[i].unk2 = (s16)parser->readFloat();
        unkC[i].unk4 = (s16)parser->readFloat();
        unkC[i].unk6 = 0;
        unkC[i].unk8 = (s16)(parser->readFloat() * 127.0f * 32.0f);
        unkC[i].unkA = (s16)(parser->readFloat() * 127.0f * 32.0f);
        unkC[i].unkC = 0xFF;
        unkC[i].unkD = 0xFF;
        unkC[i].unkE = 0xFF;
        unkC[i].unkF = 0xFF;
        unk18[i].x = parser->readFloat();
        unk18[i].y = parser->readFloat();
        unk18[i].z = parser->readFloat();
    }
    parser->expectToken(TOKEN_CLOSE_BRACE);
}

void Unk_800038F0::vfunc5(void) {
    if (unk18 != NULL) {
        delete[] unk18;
        unk18 = NULL;
    }
    unk2 = 1;
}

void Unk_800038F0::vfunc12(s32 index, Vec3f* src) {
    unk18[index] = *src;
}

void Unk_800038F0::vfunc8(s32 index, Vec3f* out) {
    *out = unk18[index];
}

void Unk_800038F0::vfunc4(void) {
    if (unkC != NULL) {
        delete[] unkC;
        unkC = NULL;
    }
    if (unk18 != NULL) {
        delete[] unk18;
        unk18 = NULL;
    }
    unk2 = 1;
}

void Unk_800038F0::vfunc3(s32 newCount) {
    if (unk0 != 0) {
        vfunc4();
    }
    unk2 = 3;
    unk0 = newCount;
    func_8004B3BC(D_800740B0);
    unkC = new Unk_80003978_Vertex[unk0];
    unk18 = new Vec3f[unk0];
    func_8004B390();
    if (!unkC || !unk18) {
        func_800079A8("", NULL, 0, NULL);
    }
    memset(unkC, 0, 4);
    memset(unk18, 0, 4);
}

Unk_800038F0::Unk_800038F0() {
    unkC = NULL;
    unk18 = NULL;
    unk2 = 1;
}
