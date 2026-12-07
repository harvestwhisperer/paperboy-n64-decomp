#include "common.h"
#include "types/n64_color_vertex_array.h"
#include "types/gol_file_parser.h"
#include "src/main/n64_lit_vertex_array.h"
#include "src/main/heap_pool_global.h"
#include "src/main/pak_note_name.h"

void N64ColorVertexArray::read(GolFileParser* parser) {
    if (unk0 != 0) {
        free();
    }
    parser->expectToken(TOKEN_OPEN_BRACKET);
    unk0 = parser->readInt();
    if (unk0 == 0) {
        parser->parseError(4);
    }
    parser->expectToken(TOKEN_CLOSE_BRACKET);
    parser->expectToken(TOKEN_OPEN_BRACE);
    Heap_PushId(gN64VertexArrayHeapId);
    unkC = new N64VertexArray_Vertex[unk0];
    Heap_PopId();
    if (!unkC) {
        __assert("", NULL, 0, NULL);
    }
    memset(unkC, 0, unk0 * sizeof(N64VertexArray_Vertex));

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

inline N64ColorVertexArray::N64ColorVertexArray() {
    unkC = NULL;
    unk2 = 1;
}

inline void N64ColorVertexArray::allocate(s32 newCount) {
    if (unk0 != 0) {
        free();
    }
    unk0 = newCount;
    Heap_PushId(gN64VertexArrayHeapId);
    unkC = new N64VertexArray_Vertex[unk0];
    Heap_PopId();
    if (!unkC) {
        __assert("", NULL, 0, NULL);
    }
    memset(unkC, 0, unk0 * sizeof(N64VertexArray_Vertex));
}

inline void N64ColorVertexArray::free(void) {
    if (unkC != NULL) {
        delete[] unkC;
        unkC = NULL;
    }
}

inline void N64ColorVertexArray::getPosition(s32 index, Vec3f* out) {
    out->x = (f32)unkC[index].unk0;
    out->y = (f32)unkC[index].unk2;
    out->z = (f32)unkC[index].unk4;
}

inline void N64ColorVertexArray::getTexCoord(s32 index, Vec3f* out) {
    out->x = (f32)unkC[index].unk8 * 0.03125f / 127.0f;
    out->y = (f32)unkC[index].unkA * 0.03125f / 127.0f;
}

inline void N64ColorVertexArray::getNormal(s32 index, Vec3f* out) {
    out->x = 0.0f;
    out->y = 0.0f;
    out->z = 0.0f;
}

inline void N64ColorVertexArray::getColor(s32 index, u8* out) {
    out[0] = unkC[index].unkC;
    out[1] = unkC[index].unkD;
    out[2] = unkC[index].unkE;
    out[3] = unkC[index].unkF;
}

inline void N64ColorVertexArray::setPosition(s32 index, Vec3f* src) {
    unkC[index].unk0 = (s16)src->x;
    unkC[index].unk2 = (s16)src->y;
    unkC[index].unk4 = (s16)src->z;
}

inline void N64ColorVertexArray::setTexCoord(s32 index, Vec3f* src) {
    unkC[index].unk8 = (s16)(src->x * 127.0f * 32.0f);
    unkC[index].unkA = (s16)(src->y * 127.0f * 32.0f);
}

inline void N64ColorVertexArray::setNormal(s32 index, Vec3f* src) {
}

inline void N64ColorVertexArray::setColor(s32 index, u8* src) {
    unkC[index].unkC = src[0];
    unkC[index].unkD = src[1];
    unkC[index].unkE = src[2];
    unkC[index].unkF = src[3];
}
