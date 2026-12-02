#include "common.h"
#include "types/unk_80002B30.h"
#include "types/gol_file_parser.h"
#include "src/main/tu_3B130.h"
#include "src/main/tu_4BF70.h"
#include "src/main/tu_7FE0.h"

void Unk_80002B30::vfunc2(GolFileParser* parser) {
    if (unk0 != 0) {
        vfunc4();
    }
    parser->expectToken(TOKEN_OPEN_BRACKET);
    unk0 = parser->readInt();
    if (unk0 == 0) {
        parser->parseError(4);
    }
    parser->expectToken(TOKEN_CLOSE_BRACKET);
    parser->expectToken(TOKEN_OPEN_BRACE);
    func_8004B3BC(D_800740B0);
    unkC = new Unk_80003978_Vertex[unk0];
    func_8004B390();
    if (!unkC) {
        func_800079A8("", NULL, 0, NULL);
    }
    memset(unkC, 0, unk0 * sizeof(Unk_80003978_Vertex));

    for (u32 i = 0; i < unk0; i++) {
        unkC[i].unk0 = (s16)parser->readFloat();
        unkC[i].unk2 = (s16)parser->readFloat();
        unkC[i].unk4 = (s16)parser->readFloat();
        unkC[i].unk8 = (s16)(parser->readFloat() * 127.0f * 32.0f);
        unkC[i].unkA = (s16)(parser->readFloat() * 127.0f * 32.0f);
        unkC[i].unk6 = 0;
        unkC[i].unkC = parser->readInt();
        unkC[i].unkD = parser->readInt();
        unkC[i].unkE = parser->readInt();
        unkC[i].unkF = parser->readInt();
    }
    parser->expectToken(TOKEN_CLOSE_BRACE);
}

inline Unk_80002B30::Unk_80002B30() {
    unkC = NULL;
    unk2 = 1;
}

inline void Unk_80002B30::vfunc3(s32 newCount) {
    if (unk0 != 0) {
        vfunc4();
    }
    unk0 = newCount;
    func_8004B3BC(D_800740B0);
    unkC = new Unk_80003978_Vertex[unk0];
    func_8004B390();
    if (!unkC) {
        func_800079A8("", NULL, 0, NULL);
    }
    memset(unkC, 0, unk0 * sizeof(Unk_80003978_Vertex));
}

inline void Unk_80002B30::vfunc4(void) {
    if (unkC != NULL) {
        delete[] unkC;
        unkC = NULL;
    }
}

inline void Unk_80002B30::vfunc6(s32 index, Vec3f* out) {
    out->x = (f32)unkC[index].unk0;
    out->y = (f32)unkC[index].unk2;
    out->z = (f32)unkC[index].unk4;
}

inline void Unk_80002B30::vfunc7(s32 index, Vec3f* out) {
    out->x = (f32)unkC[index].unk8 * 0.03125f / 127.0f;
    out->y = (f32)unkC[index].unkA * 0.03125f / 127.0f;
}

inline void Unk_80002B30::vfunc8(s32 index, Vec3f* out) {
    out->x = 0.0f;
    out->y = 0.0f;
    out->z = 0.0f;
}

inline void Unk_80002B30::vfunc9(s32 index, u8* out) {
    out[0] = unkC[index].unkC;
    out[1] = unkC[index].unkD;
    out[2] = unkC[index].unkE;
    out[3] = unkC[index].unkF;
}

inline void Unk_80002B30::vfunc10(s32 index, Vec3f* src) {
    unkC[index].unk0 = (s16)src->x;
    unkC[index].unk2 = (s16)src->y;
    unkC[index].unk4 = (s16)src->z;
}

inline void Unk_80002B30::vfunc11(s32 index, Vec3f* src) {
    unkC[index].unk8 = (s16)(src->x * 127.0f * 32.0f);
    unkC[index].unkA = (s16)(src->y * 127.0f * 32.0f);
}

inline void Unk_80002B30::vfunc12(s32 index, Vec3f* src) {
}

inline void Unk_80002B30::vfunc13(s32 index, u8* src) {
    unkC[index].unkC = src[0];
    unkC[index].unkD = src[1];
    unkC[index].unkE = src[2];
    unkC[index].unkF = src[3];
}
