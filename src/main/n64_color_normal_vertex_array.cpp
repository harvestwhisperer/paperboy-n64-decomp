#include "common.h"
#include "types/n64_color_normal_vertex_array.h"
#include "types/gol_file_parser.h"
#include "src/main/n64_lit_vertex_array.h"
#include "src/main/heap_pool_global.h"
#include "src/main/pak_note_name.h"

void N64ColorNormalVertexArray::read(GolFileParser* parser) {
    if (unk0 != 0) {
        free();
    }
    unk2 = 3;
    parser->expectToken(TOKEN_OPEN_BRACKET);
    s32 count = parser->readInt();
    if (count == 0) {
        parser->parseError(4);
    }
    parser->expectToken(TOKEN_CLOSE_BRACKET);
    parser->expectToken(TOKEN_OPEN_BRACE);
    allocate(count);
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

void N64ColorNormalVertexArray::freeNormals(void) {
    if (unk18 != NULL) {
        delete[] unk18;
        unk18 = NULL;
    }
    unk2 = 1;
}

void N64ColorNormalVertexArray::setNormal(s32 index, Vec3f* src) {
    unk18[index] = *src;
}

void N64ColorNormalVertexArray::getNormal(s32 index, Vec3f* out) {
    *out = unk18[index];
}

void N64ColorNormalVertexArray::free(void) {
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

void N64ColorNormalVertexArray::allocate(s32 newCount) {
    if (unk0 != 0) {
        free();
    }
    unk2 = 3;
    unk0 = newCount;
    Heap_PushId(gN64VertexArrayHeapId);
    unkC = new N64VertexArray_Vertex[unk0];
    unk18 = new Vec3f[unk0];
    Heap_PopId();
    if (!unkC || !unk18) {
        __assert("", NULL, 0, NULL);
    }
    memset(unkC, 0, 4);
    memset(unk18, 0, 4);
}

N64ColorNormalVertexArray::N64ColorNormalVertexArray() {
    unkC = NULL;
    unk18 = NULL;
    unk2 = 1;
}
