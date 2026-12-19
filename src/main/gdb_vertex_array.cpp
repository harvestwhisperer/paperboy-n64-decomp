#include "common.h"
#include "types/gdb_vertex_array.h"
#include "types/gol_file_parser.h"
#include "src/main/gdb_vertex_array.h"
#include "src/main/heap_pool_global.h"
#include "src/main/pak_note_name.h"

s32 gVertexArrayHeapId = -1;

void GdbVertexArray::read(GolFileParser* parser) {
    if (numVertices != 0) {
        free();
    }
    numVertices = parser->beginArray();
    Heap_PushId(gVertexArrayHeapId);
    positions = new Vec3f[numVertices];
    Heap_PopId();
    if (positions == NULL) {
        __assert("", NULL, 0, NULL);
    }
    memset(positions, 0, numVertices * sizeof(Vec3f));
    for (u32 i = 0; i < numVertices; i++) {
        positions[i].x = parser->readFloat();
        positions[i].y = parser->readFloat();
        positions[i].z = parser->readFloat();
    }
    parser->expectToken(TOKEN_CLOSE_BRACE);
}

Vec3f* GdbVertexArray::getPositions() {
    return positions;
}

s32 GdbVertexArray::hasVertices() {
    return numVertices != 0;
}

u16 GdbVertexArray::getCount() {
    return numVertices;
}

u16 GdbVertexArray::getType() {
    return type;
}

GdbVertexArray::GdbVertexArray() {
    numVertices = 0;
    type = 5;
    positions = NULL;
}

GdbVertexArray::~GdbVertexArray() {
    free();
}

void GdbVertexArray::allocate(s32 newCount) {
    if (numVertices != 0) {
        free();
    }
    numVertices = newCount;
    positions = new Vec3f[numVertices];
    if (positions == NULL) {
        __assert("", NULL, 0, NULL);
    }
}

void GdbVertexArray::free(void) {
    if (positions != NULL) {
        delete[] positions;
        positions = NULL;
    }
}

void GdbVertexArray::getPosition(s32 index, Vec3f* out) {
    out->x = positions[index].x;
    out->y = positions[index].y;
    out->z = positions[index].z;
}

void GdbVertexArray::getTexCoord(s32, Vec3f* out) {
    out->x = 0;
    out->y = 0;
}

void GdbVertexArray::getNormal(s32, Vec3f* out) {
    out->x = 0;
    out->y = 0;
    out->z = 0;
}

void GdbVertexArray::getColor(s32, u8* out) {
    out[0] = 0;
    out[1] = 0;
    out[2] = 0;
    out[3] = 0;
}

void GdbVertexArray::setPosition(s32 index, Vec3f* src) {
    positions[index].x = src->x;
    positions[index].y = src->y;
    positions[index].z = src->z;
}

void GdbVertexArray::setTexCoord(s32, Vec3f*) {
}

void GdbVertexArray::setNormal(s32, Vec3f*) {
}

void GdbVertexArray::setColor(s32, u8*) {
}

void GdbVertexArray::adjustColors(VertexColorAdjust* op) {
}

void GdbVertexArray::restoreColors(void) {
}

void GdbVertexArray::freeNormals(void) {
}

void GdbVertexArray::setHeapId(s32 arg0) {
    gVertexArrayHeapId = arg0;
}
