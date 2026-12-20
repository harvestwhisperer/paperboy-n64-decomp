#include "common.h"
#include "types/n64_tex_vertex_array.h"
#include "types/gol_file_parser.h"
#include "src/main/n64_lit_vertex_array.h"
#include "src/main/heap_pool_global.h"
#include "src/main/pak_note_name.h"

void N64TexVertexArray::read(GolFileParser* parser) {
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
        vertices[i].s = (s16)(parser->readFloat() * 127.0f * 32.0f);
        vertices[i].t = (s16)(parser->readFloat() * 127.0f * 32.0f);
        vertices[i].flag = 0;
        vertices[i].r = 0xFF;
        vertices[i].g = 0xFF;
        vertices[i].b = 0xFF;
        vertices[i].a = 0xFF;
    }
    parser->expectToken(TOKEN_CLOSE_BRACE);
}

inline N64TexVertexArray::N64TexVertexArray() {
    vertices = NULL;
    type = 1;
}

inline void N64TexVertexArray::free(void) {
    if (vertices != NULL) {
        delete[] vertices;
        vertices = NULL;
    }
}

inline void N64TexVertexArray::allocate(s32 count) {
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

inline void N64TexVertexArray::getPosition(s32 index, Vec3f* out) {
    out->x = (f32)vertices[index].x;
    out->y = (f32)vertices[index].y;
    out->z = (f32)vertices[index].z;
}

inline void N64TexVertexArray::getTexCoord(s32 index, Vec3f* out) {
    out->x = (f32)vertices[index].s * 0.03125f / 127.0f;
    out->y = (f32)vertices[index].t * 0.03125f / 127.0f;
}

inline void N64TexVertexArray::getNormal(s32 index, Vec3f* out) {
    out->x = 0;
    out->y = 0;
    out->z = 0;
}

inline void N64TexVertexArray::getColor(s32 index, u8* out) {
    out[0] = vertices[index].r;
    out[1] = vertices[index].g;
    out[2] = vertices[index].b;
    out[3] = vertices[index].a;
}

inline void N64TexVertexArray::setPosition(s32 index, Vec3f* src) {
    vertices[index].x = (s16)src->x;
    vertices[index].y = (s16)src->y;
    vertices[index].z = (s16)src->z;
}

inline void N64TexVertexArray::setTexCoord(s32 index, Vec3f* src) {
    vertices[index].s = (s16)(src->x * 127.0f * 32.0f);
    vertices[index].t = (s16)(src->y * 127.0f * 32.0f);
}

inline void N64TexVertexArray::setNormal(s32 index, Vec3f* src) {
}

inline void N64TexVertexArray::setColor(s32 index, u8* src) {
    vertices[index].r = src[0];
    vertices[index].g = src[1];
    vertices[index].b = src[2];
    vertices[index].a = src[3];
}
