#include "common.h"
#include "types/gdb_model_index_array.h"
#include "types/gol_file_parser.h"
#include "src/main/gdb_model_index_array.h"
#include "src/main/heap_pool_global.h"
#include "src/main/pak_note_name.h"

s32 gModelIndexArrayHeapId = -1;

void GdbModelIndexArray::read(GolFileParser* parser) {
    if (this->count != 0) {
        this->free();
    }
    this->count = parser->beginArray();
    Heap_PushId(gModelIndexArrayHeapId);
    this->triangles = new GdbModelIndexArray::Indices[this->count];
    Heap_PopId();
    if (this->triangles == NULL) {
        __assert("", 0, 0, 0);
    }
    memset(this->triangles, 0, this->count * sizeof(GdbModelIndexArray::Indices));
    for (u32 i = 0; i < this->count; i++) {
        this->triangles[i].a = parser->readInt();
        this->triangles[i].b = parser->readInt();
        this->triangles[i].c = parser->readInt();
        this->triangles[i].opcode = 0;
    }
    if (parser->nextToken() != TOKEN_CLOSE_BRACE) {
        parser->parseError(PARSEERR_EXPECTED_CLOSE_BRACE);
    }
}

GdbModelIndexArray::Indices* GdbModelIndexArray::getTriangle(s32 idx) {
    return &this->triangles[idx];
}

void GdbModelIndexArray::setTriangle(s32 idx, const GdbModelIndexArray::Indices* src) {
    this->triangles[idx].a = src->a;
    this->triangles[idx].b = src->b;
    this->triangles[idx].c = src->c;
}

GdbModelIndexArray::Indices* GdbModelIndexArray::getTriangles() {
    return this->triangles;
}

GdbModelIndexArray::GdbModelIndexArray() {
    this->triangles = NULL;
}

GdbModelIndexArray::~GdbModelIndexArray() {
    this->free();
}

void GdbModelIndexArray::allocate(s32 count) {
    if (this->count != 0) {
        this->free();
    }
    Heap_PushId(gModelIndexArrayHeapId);
    this->count = count;
    this->triangles = new GdbModelIndexArray::Indices[count];
    Heap_PopId();
    if (this->triangles == NULL) {
        __assert("", 0, 0, 0);
    }
    memset(this->triangles, 0, this->count * sizeof(GdbModelIndexArray::Indices));
}

void GdbModelIndexArray::free() {
    if (this->triangles != NULL) {
        delete[] this->triangles;
        this->triangles = NULL;
    }
}

void GdbModelIndexArray_SetHeapId(s32 arg) {
    gModelIndexArrayHeapId = arg;
}
