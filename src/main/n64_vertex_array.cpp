#include "common.h"
#include "types/n64_vertex_array.h"
#include "src/main/n64_lit_vertex_array.h"
#include "src/main/heap_pool_global.h"
#include "src/main/pak_note_name.h"

void N64VertexArray::adjustColors(VertexColorAdjust* adj) {
    s32 c0, c1, c2, c3;
    N64VertexArray_Vertex* vertex;
    u8* color;
    u8* end;

    if (unk14 == NULL) {
        Heap_PushId(gN64VertexArrayHeapId);
        unk14 = new u8[unk0 * 4];
        Heap_PopId();
        if (unk14 == NULL) {
            __assert("", NULL, 0, NULL);
        }
        vertex = unkC;
        color = unk14;
        end = color + unk0 * 4;
        while (color < end) {
            color[0] = vertex->r;
            color[1] = vertex->g;
            color[2] = vertex->b;
            color[3] = vertex->a;
            vertex++;
            color += 4;
        }
    }

    vertex = unkC;
    color = unk14;
    end = color + unk0 * 4;
    while (color < end) {
        c0 = color[0];
        c1 = color[1];
        c2 = color[2];
        c3 = color[3];

        c0 = (c0 >> adj->unk0) + adj->unk10;
        if (c0 >= 256)
            c0 = 255;

        c1 = (c1 >> adj->unk4) + adj->unk14;
        if (c1 >= 256)
            c1 = 255;

        c2 = (c2 >> adj->unk8) + adj->unk18;
        if (c2 >= 256)
            c2 = 255;

        c3 = (c3 >> adj->unkC) + adj->unk1C;
        if (c3 >= 256)
            c3 = 255;

        vertex->r = c0;
        vertex->g = c1;
        vertex->b = c2;
        vertex->a = c3;
        vertex++;
        color += 4;
    }
    unk10 = 1;
}

s32 N64VertexArray::isAllocated() {
    return unk0 != 0;
}

u16 N64VertexArray::getNumVertices() {
    return unk0;
}

N64VertexArray_Vertex* N64VertexArray::getVertex(s32 index) {
    return &unkC[index];
}

N64VertexArray::N64VertexArray() {
    unk0 = 0;
    unk14 = NULL;
    unk10 = 0;
}

N64VertexArray::~N64VertexArray() {
    free();
}

void N64VertexArray::free(void) {
    unk0 = 0;
    if (unk14 != NULL) {
        delete[] unk14;
        unk14 = NULL;
    }
    unk10 = 0;
}

void N64VertexArray::setVertexHeapId(s32 arg0) {
    gN64VertexArrayHeapId = arg0;
}

void N64VertexArray::restoreColors(void) {
    if (unk10 == 0) {
        return;
    }
    u8* src = unk14;
    N64VertexArray_Vertex* dst = unkC;
    u8* end = src + unk0 * 4;
    while (src < end) {
        dst->r = src[0];
        dst->g = src[1];
        dst->b = src[2];
        dst->a = src[3];
        dst++;
        src += 4;
    }
    unk10 = 0;
}
