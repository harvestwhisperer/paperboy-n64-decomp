#include "common.h"
#include "types/n64_color_normal_vertex_array.h"
#include "types/gol_file_parser.h"
#include "src/main/n64_lit_vertex_array.h"
#include "src/main/heap_pool_global.h"
#include "src/main/pak_note_name.h"

void N64ColorNormalVertexArray::read(GolFileParser* parser) {
    if (numVertices != 0) {
        free();
    }
    type = 3;
    parser->expectToken(TOKEN_OPEN_BRACKET);
    s32 count = parser->readInt();
    if (count == 0) {
        parser->parseError(PARSEERR_EXPECTED_INT);
    }
    parser->expectToken(TOKEN_CLOSE_BRACKET);
    parser->expectToken(TOKEN_OPEN_BRACE);
    allocate(count);
    for (u32 i = 0; i < numVertices; i++) {
        vertices[i].x = (s16)parser->readFloat();
        vertices[i].y = (s16)parser->readFloat();
        vertices[i].z = (s16)parser->readFloat();
        vertices[i].flag = 0;
        vertices[i].s = (s16)(parser->readFloat() * 127.0f * 32.0f);
        vertices[i].t = (s16)(parser->readFloat() * 127.0f * 32.0f);
        vertices[i].r = 0xFF;
        vertices[i].g = 0xFF;
        vertices[i].b = 0xFF;
        vertices[i].a = 0xFF;
        normals[i].x = parser->readFloat();
        normals[i].y = parser->readFloat();
        normals[i].z = parser->readFloat();
    }
    parser->expectToken(TOKEN_CLOSE_BRACE);
}

N64ColorNormalVertexArray::N64ColorNormalVertexArray() {
    vertices = NULL;
    normals = NULL;
    type = 1;
}

void N64ColorNormalVertexArray::allocate(s32 newCount) {
    if (numVertices != 0) {
        free();
    }
    type = 3;
    numVertices = newCount;
    Heap_PushId(gN64VertexArrayHeapId);
    vertices = new N64VertexArray_Vertex[numVertices];
    normals = new Vec3f[numVertices];
    Heap_PopId();
    if (!vertices || !normals) {
        __assert("", NULL, 0, NULL);
    }
    memset(vertices, 0, 4);
    memset(normals, 0, 4);
}

void N64ColorNormalVertexArray::free(void) {
    if (vertices != NULL) {
        delete[] vertices;
        vertices = NULL;
    }
    if (normals != NULL) {
        delete[] normals;
        normals = NULL;
    }
    type = 1;
}

void N64ColorNormalVertexArray::getNormal(s32 index, Vec3f* out) {
    *out = normals[index];
}

void N64ColorNormalVertexArray::setNormal(s32 index, Vec3f* src) {
    normals[index] = *src;
}

void N64ColorNormalVertexArray::freeNormals(void) {
    if (normals != NULL) {
        delete[] normals;
        normals = NULL;
    }
    type = 1;
}
