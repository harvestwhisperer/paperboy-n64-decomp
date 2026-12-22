#include "common.h"
#include "types/n64_lit_vertex_array.h"
#include "types/gol_file_parser.h"
#include "src/main/n64_lit_vertex_array.h"
#include "src/main/heap_pool_global.h"
#include "src/main/pak_note_name.h"

s32 gN64VertexArrayHeapId = -1;

void N64LitVertexArray::read(GolFileParser* parser) {
    if (numVertices != 0) {
        free();
    }
    parser->expectToken(TOKEN_OPEN_BRACKET);
    numVertices = parser->readInt();
    if (numVertices == 0) {
        parser->parseError(PARSEERR_EXPECTED_INT);
    }
    parser->expectToken(TOKEN_CLOSE_BRACKET);
    parser->expectToken(TOKEN_OPEN_BRACE);
    Heap_PushId(gN64VertexArrayHeapId);
    vertices = new N64VertexArray_Vertex[numVertices];
    Heap_PopId();
    if (vertices == NULL) {
        __assert("", 0, 0, 0);
    }
    memset(vertices, 0, numVertices * sizeof(N64VertexArray_Vertex));
    for (u32 i = 0; i < numVertices; i++) {
        vertices[i].x = (s16)parser->readFloat();
        vertices[i].y = (s16)parser->readFloat();
        vertices[i].z = (s16)parser->readFloat();
        vertices[i].flag = 0;
        vertices[i].s = (s16)(parser->readFloat() * 127.0f * 32.0f);
        vertices[i].t = (s16)(parser->readFloat() * 127.0f * 32.0f);
        vertices[i].r = (s8)(parser->readFloat() * 127.0f);
        vertices[i].g = (s8)(parser->readFloat() * 127.0f);
        vertices[i].b = (s8)(parser->readFloat() * 127.0f);
        vertices[i].a = 0xFF;
    }
    parser->expectToken(TOKEN_CLOSE_BRACE);
}

inline N64LitVertexArray::N64LitVertexArray() {
    vertices = NULL;
    type = 2;
}

inline void N64LitVertexArray::allocate(s32 count) {
    if (numVertices != 0) {
        free();
    }
    numVertices = count;
    Heap_PushId(gN64VertexArrayHeapId);
    vertices = new N64VertexArray_Vertex[numVertices];
    Heap_PopId();
    if (vertices == NULL) {
        __assert("", 0, 0, 0);
    }
    memset(vertices, 0, numVertices * sizeof(N64VertexArray_Vertex));
}

inline void N64LitVertexArray::free(void) {
    if (vertices != NULL) {
        delete[] vertices;
        vertices = NULL;
    }
}

inline void N64LitVertexArray::getPosition(s32 index, Vec3f* out) {
    out->x = (f32)vertices[index].x;
    out->y = (f32)vertices[index].y;
    out->z = (f32)vertices[index].z;
}

inline void N64LitVertexArray::getTexCoord(s32 index, Vec3f* out) {
    out->x = (f32)vertices[index].s * 0.03125f / 127.0f;
    out->y = (f32)vertices[index].t * 0.03125f / 127.0f;
}

inline void N64LitVertexArray::getNormal(s32 index, Vec3f* out) {
    out->x = (f32)(s8)vertices[index].r / 127.0f;
    out->y = (f32)(s8)vertices[index].g / 127.0f;
    out->z = (f32)(s8)vertices[index].b / 127.0f;
}

inline void N64LitVertexArray::getColor(s32, u8*) {
}

inline void N64LitVertexArray::setPosition(s32 index, Vec3f* src) {
    vertices[index].x = (s16)src->x;
    vertices[index].y = (s16)src->y;
    vertices[index].z = (s16)src->z;
}

inline void N64LitVertexArray::setTexCoord(s32 index, Vec3f* src) {
    vertices[index].s = (s16)(src->x * 127.0f * 32.0f);
    vertices[index].t = (s16)(src->y * 127.0f * 32.0f);
}

inline void N64LitVertexArray::setNormal(s32 index, Vec3f* src) {
    vertices[index].r = (s8)(src->x * 127.0f);
    vertices[index].g = (s8)(src->y * 127.0f);
    vertices[index].b = (s8)(src->z * 127.0f);
    vertices[index].a = 0xFF;
}

inline void N64LitVertexArray::setColor(s32, u8*) {
}
