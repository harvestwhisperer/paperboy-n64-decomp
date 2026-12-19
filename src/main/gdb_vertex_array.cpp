#include "common.h"
#include "types/gdb_vertex_array.h"
#include "types/gol_file_parser.h"
#include "src/main/gdb_vertex_array.h"
#include "src/main/heap_pool_global.h"
#include "src/main/pak_note_name.h"

s32 gVertexArrayHeapId = -1;

void GdbVertexArray::read(GolFileParser* parser) {
    if (unk0 != 0) {
        free();
    }
    unk0 = parser->beginArray();
    Heap_PushId(gVertexArrayHeapId);
    unk4 = new Vec3f[unk0];
    Heap_PopId();
    if (unk4 == NULL) {
        __assert("", NULL, 0, NULL);
    }
    memset(unk4, 0, unk0 * sizeof(Vec3f));
    for (u32 i = 0; i < unk0; i++) {
        unk4[i].x = parser->readFloat();
        unk4[i].y = parser->readFloat();
        unk4[i].z = parser->readFloat();
    }
    parser->expectToken(TOKEN_CLOSE_BRACE);
}

Vec3f* GdbVertexArray::getPositions() {
    return unk4;
}

s32 GdbVertexArray::hasVertices() {
    return unk0 != 0;
}

u16 GdbVertexArray::getCount() {
    return unk0;
}

u16 GdbVertexArray::getType() {
    return unk2;
}

GdbVertexArray::GdbVertexArray() {
    unk0 = 0;
    unk2 = 5;
    unk4 = NULL;
}

GdbVertexArray::~GdbVertexArray() {
    free();
}

void GdbVertexArray::allocate(s32 newCount) {
    if (unk0 != 0) {
        free();
    }
    unk0 = newCount;
    unk4 = new Vec3f[unk0];
    if (unk4 == NULL) {
        __assert("", NULL, 0, NULL);
    }
}

void GdbVertexArray::free(void) {
    if (unk4 != NULL) {
        delete[] unk4;
        unk4 = NULL;
    }
}

void GdbVertexArray::getPosition(s32 index, Vec3f* out) {
    out->x = unk4[index].x;
    out->y = unk4[index].y;
    out->z = unk4[index].z;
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
    unk4[index].x = src->x;
    unk4[index].y = src->y;
    unk4[index].z = src->z;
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
