#include "common.h"
#include "types/n64_color_vertex_array.h"
#include "types/gol_file_parser.h"
#include "src/main/n64_lit_vertex_array.h"
#include "src/main/heap_pool_global.h"
#include "src/main/pak_note_name.h"

void N64ColorVertexArray::read(GolFileParser* parser) {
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
    if (!vertices) {
        __assert("", NULL, 0, NULL);
    }
    memset(vertices, 0, numVertices * sizeof(N64VertexArray_Vertex));

    for (u32 i = 0; i < numVertices; i++) {
        vertices[i].x = (s16)parser->readFloat();
        vertices[i].y = (s16)parser->readFloat();
        vertices[i].z = (s16)parser->readFloat();
        vertices[i].s = (s16)(parser->readFloat() * 127.0f * 32.0f);
        vertices[i].t = (s16)(parser->readFloat() * 127.0f * 32.0f);
        vertices[i].flag = 0;
        vertices[i].r = parser->readInt();
        vertices[i].g = parser->readInt();
        vertices[i].b = parser->readInt();
        vertices[i].a = parser->readInt();
    }
    parser->expectToken(TOKEN_CLOSE_BRACE);
}

inline N64ColorVertexArray::N64ColorVertexArray() {
    vertices = NULL;
    type = 1;
}

inline void N64ColorVertexArray::allocate(s32 newCount) {
    if (numVertices != 0) {
        free();
    }
    numVertices = newCount;
    Heap_PushId(gN64VertexArrayHeapId);
    vertices = new N64VertexArray_Vertex[numVertices];
    Heap_PopId();
    if (!vertices) {
        __assert("", NULL, 0, NULL);
    }
    memset(vertices, 0, numVertices * sizeof(N64VertexArray_Vertex));
}

inline void N64ColorVertexArray::free(void) {
    if (vertices != NULL) {
        delete[] vertices;
        vertices = NULL;
    }
}

inline void N64ColorVertexArray::getPosition(s32 index, Vec3f* out) {
    out->x = (f32)vertices[index].x;
    out->y = (f32)vertices[index].y;
    out->z = (f32)vertices[index].z;
}

inline void N64ColorVertexArray::getTexCoord(s32 index, Vec3f* out) {
    out->x = (f32)vertices[index].s * 0.03125f / 127.0f;
    out->y = (f32)vertices[index].t * 0.03125f / 127.0f;
}

inline void N64ColorVertexArray::getNormal(s32 index, Vec3f* out) {
    out->x = 0.0f;
    out->y = 0.0f;
    out->z = 0.0f;
}

inline void N64ColorVertexArray::getColor(s32 index, u8* out) {
    out[0] = vertices[index].r;
    out[1] = vertices[index].g;
    out[2] = vertices[index].b;
    out[3] = vertices[index].a;
}

inline void N64ColorVertexArray::setPosition(s32 index, Vec3f* src) {
    vertices[index].x = (s16)src->x;
    vertices[index].y = (s16)src->y;
    vertices[index].z = (s16)src->z;
}

inline void N64ColorVertexArray::setTexCoord(s32 index, Vec3f* src) {
    vertices[index].s = (s16)(src->x * 127.0f * 32.0f);
    vertices[index].t = (s16)(src->y * 127.0f * 32.0f);
}

inline void N64ColorVertexArray::setNormal(s32 index, Vec3f* src) {
}

inline void N64ColorVertexArray::setColor(s32 index, u8* src) {
    vertices[index].r = src[0];
    vertices[index].g = src[1];
    vertices[index].b = src[2];
    vertices[index].a = src[3];
}
