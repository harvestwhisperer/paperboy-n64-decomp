#include "common.h"
#include "types/n64_lit_vertex_array.h"
#include "types/gol_file_parser.h"
#include "src/main/n64_lit_vertex_array.h"
#include "src/main/heap_pool_global.h"
#include "src/main/pak_note_name.h"

s32 gN64VertexArrayHeapId = -1;

void N64LitVertexArray::read(GolFileParser* parser) {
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
        unkC[i].x = (s16)parser->readFloat();
        unkC[i].y = (s16)parser->readFloat();
        unkC[i].z = (s16)parser->readFloat();
        unkC[i].flag = 0;
        unkC[i].s = (s16)(parser->readFloat() * 127.0f * 32.0f);
        unkC[i].t = (s16)(parser->readFloat() * 127.0f * 32.0f);
        unkC[i].r = (s8)(parser->readFloat() * 127.0f);
        unkC[i].g = (s8)(parser->readFloat() * 127.0f);
        unkC[i].b = (s8)(parser->readFloat() * 127.0f);
        unkC[i].a = 0xFF;
    }
    parser->expectToken(TOKEN_CLOSE_BRACE);
}

inline N64LitVertexArray::N64LitVertexArray() {
    unkC = NULL;
    unk2 = 2;
}

inline void N64LitVertexArray::allocate(s32 count) {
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

inline void N64LitVertexArray::free(void) {
    if (unkC != NULL) {
        delete[] unkC;
        unkC = NULL;
    }
}

inline void N64LitVertexArray::getPosition(s32 index, Vec3f* out) {
    out->x = (f32)unkC[index].x;
    out->y = (f32)unkC[index].y;
    out->z = (f32)unkC[index].z;
}

inline void N64LitVertexArray::getTexCoord(s32 index, Vec3f* out) {
    out->x = (f32)unkC[index].s * 0.03125f / 127.0f;
    out->y = (f32)unkC[index].t * 0.03125f / 127.0f;
}

inline void N64LitVertexArray::getNormal(s32 index, Vec3f* out) {
    out->x = (f32)(s8)unkC[index].r / 127.0f;
    out->y = (f32)(s8)unkC[index].g / 127.0f;
    out->z = (f32)(s8)unkC[index].b / 127.0f;
}

inline void N64LitVertexArray::getColor(s32, u8*) {
}

inline void N64LitVertexArray::setPosition(s32 index, Vec3f* src) {
    unkC[index].x = (s16)src->x;
    unkC[index].y = (s16)src->y;
    unkC[index].z = (s16)src->z;
}

inline void N64LitVertexArray::setTexCoord(s32 index, Vec3f* src) {
    unkC[index].s = (s16)(src->x * 127.0f * 32.0f);
    unkC[index].t = (s16)(src->y * 127.0f * 32.0f);
}

inline void N64LitVertexArray::setNormal(s32 index, Vec3f* src) {
    unkC[index].r = (s8)(src->x * 127.0f);
    unkC[index].g = (s8)(src->y * 127.0f);
    unkC[index].b = (s8)(src->z * 127.0f);
    unkC[index].a = 0xFF;
}

inline void N64LitVertexArray::setColor(s32, u8*) {
}
