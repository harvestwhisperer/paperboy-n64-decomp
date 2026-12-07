#include "common.h"
#include "types/n64_tex_vertex_array.h"
#include "types/gol_file_parser.h"
#include "src/main/n64_lit_vertex_array.h"
#include "src/main/heap_pool_global.h"
#include "src/main/pak_note_name.h"

void N64TexVertexArray::read(GolFileParser* parser) {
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
    if (unkC == NULL) {
        __assert("", 0, 0, 0);
    }
    memset(unkC, 0, unk0 * sizeof(N64VertexArray_Vertex));
    for (u32 i = 0; i < unk0; i++) {
        unkC[i].unk0 = (s16)parser->readFloat();
        unkC[i].unk2 = (s16)parser->readFloat();
        unkC[i].unk4 = (s16)parser->readFloat();
        unkC[i].unk8 = (s16)(parser->readFloat() * 127.0f * 32.0f);
        unkC[i].unkA = (s16)(parser->readFloat() * 127.0f * 32.0f);
        unkC[i].unk6 = 0;
        unkC[i].unkC = 0xFF;
        unkC[i].unkD = 0xFF;
        unkC[i].unkE = 0xFF;
        unkC[i].unkF = 0xFF;
    }
    parser->expectToken(TOKEN_CLOSE_BRACE);
}

inline N64TexVertexArray::N64TexVertexArray() {
    unkC = NULL;
    unk2 = 1;
}

inline void N64TexVertexArray::free(void) {
    if (unkC != NULL) {
        delete[] unkC;
        unkC = NULL;
    }
}

inline void N64TexVertexArray::allocate(s32 count) {
    if (unk0 != 0) {
        free();
    }
    unk0 = count;
    Heap_PushId(gN64VertexArrayHeapId);
    unkC = new N64VertexArray_Vertex[unk0];
    Heap_PopId();
    if (unkC == NULL) {
        __assert("", 0, 0, 0);
    }
    memset(unkC, 0, unk0 * sizeof(N64VertexArray_Vertex));
}

inline void N64TexVertexArray::getPosition(s32 index, Vec3f* out) {
    out->x = (f32)unkC[index].unk0;
    out->y = (f32)unkC[index].unk2;
    out->z = (f32)unkC[index].unk4;
}

inline void N64TexVertexArray::getTexCoord(s32 index, Vec3f* out) {
    out->x = (f32)unkC[index].unk8 * 0.03125f / 127.0f;
    out->y = (f32)unkC[index].unkA * 0.03125f / 127.0f;
}

inline void N64TexVertexArray::getNormal(s32 index, Vec3f* out) {
    out->x = 0;
    out->y = 0;
    out->z = 0;
}

inline void N64TexVertexArray::getColor(s32 index, u8* out) {
    out[0] = unkC[index].unkC;
    out[1] = unkC[index].unkD;
    out[2] = unkC[index].unkE;
    out[3] = unkC[index].unkF;
}

inline void N64TexVertexArray::setPosition(s32 index, Vec3f* src) {
    unkC[index].unk0 = (s16)src->x;
    unkC[index].unk2 = (s16)src->y;
    unkC[index].unk4 = (s16)src->z;
}

inline void N64TexVertexArray::setTexCoord(s32 index, Vec3f* src) {
    unkC[index].unk8 = (s16)(src->x * 127.0f * 32.0f);
    unkC[index].unkA = (s16)(src->y * 127.0f * 32.0f);
}

inline void N64TexVertexArray::setNormal(s32 index, Vec3f* src) {
}

inline void N64TexVertexArray::setColor(s32 index, u8* src) {
    unkC[index].unkC = src[0];
    unkC[index].unkD = src[1];
    unkC[index].unkE = src[2];
    unkC[index].unkF = src[3];
}
