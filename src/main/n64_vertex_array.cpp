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

    if (savedColors == NULL) {
        Heap_PushId(gN64VertexArrayHeapId);
        savedColors = new u8[numVertices * 4];
        Heap_PopId();
        if (savedColors == NULL) {
            __assert("", NULL, 0, NULL);
        }
        vertex = vertices;
        color = savedColors;
        end = color + numVertices * 4;
        while (color < end) {
            color[0] = vertex->r;
            color[1] = vertex->g;
            color[2] = vertex->b;
            color[3] = vertex->a;
            vertex++;
            color += 4;
        }
    }

    vertex = vertices;
    color = savedColors;
    end = color + numVertices * 4;
    while (color < end) {
        c0 = color[0];
        c1 = color[1];
        c2 = color[2];
        c3 = color[3];

        c0 = (c0 >> adj->shiftR) + adj->addR;
        if (c0 >= 256)
            c0 = 255;

        c1 = (c1 >> adj->shiftG) + adj->addG;
        if (c1 >= 256)
            c1 = 255;

        c2 = (c2 >> adj->shiftB) + adj->addB;
        if (c2 >= 256)
            c2 = 255;

        c3 = (c3 >> adj->shiftA) + adj->addA;
        if (c3 >= 256)
            c3 = 255;

        vertex->r = c0;
        vertex->g = c1;
        vertex->b = c2;
        vertex->a = c3;
        vertex++;
        color += 4;
    }
    colorsAdjusted = 1;
}

s32 N64VertexArray::isAllocated() {
    return numVertices != 0;
}

u16 N64VertexArray::getNumVertices() {
    return numVertices;
}

N64VertexArray_Vertex* N64VertexArray::getVertex(s32 index) {
    return &vertices[index];
}

N64VertexArray::N64VertexArray() {
    numVertices = 0;
    savedColors = NULL;
    colorsAdjusted = 0;
}

N64VertexArray::~N64VertexArray() {
    free();
}

void N64VertexArray::free(void) {
    numVertices = 0;
    if (savedColors != NULL) {
        delete[] savedColors;
        savedColors = NULL;
    }
    colorsAdjusted = 0;
}

void N64VertexArray::setVertexHeapId(s32 arg0) {
    gN64VertexArrayHeapId = arg0;
}

void N64VertexArray::restoreColors(void) {
    if (colorsAdjusted == 0) {
        return;
    }
    u8* src = savedColors;
    N64VertexArray_Vertex* dst = vertices;
    u8* end = src + numVertices * 4;
    while (src < end) {
        dst->r = src[0];
        dst->g = src[1];
        dst->b = src[2];
        dst->a = src[3];
        dst++;
        src += 4;
    }
    colorsAdjusted = 0;
}
