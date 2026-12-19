#include "common.h"
#include "types/gdb_model_index_array.h"
#include "types/gol_file_parser.h"
#include "src/main/gdb_model_index_array.h"
#include "src/main/heap_pool_global.h"
#include "src/main/pak_note_name.h"

s32 gModelIndexArrayHeapId = -1;

void GdbModelIndexArray::read(GolFileParser* parser) {
    if (this->unk0 != 0) {
        this->free();
    }
    this->unk0 = parser->beginArray();
    Heap_PushId(gModelIndexArrayHeapId);
    this->unk8 = new GdbModelIndexArray::Indices[this->unk0];
    Heap_PopId();
    if (this->unk8 == NULL) {
        __assert("", 0, 0, 0);
    }
    memset(this->unk8, 0, this->unk0 * sizeof(GdbModelIndexArray::Indices));
    for (u32 i = 0; i < this->unk0; i++) {
        this->unk8[i].a = parser->readInt();
        this->unk8[i].b = parser->readInt();
        this->unk8[i].c = parser->readInt();
        this->unk8[i].unk0 = 0;
    }
    if (parser->nextToken() != TOKEN_CLOSE_BRACE) {
        parser->parseError(TOKEN_CLOSE_BRACE);
    }
}

GdbModelIndexArray::Indices* GdbModelIndexArray::getTriangle(s32 idx) {
    return &this->unk8[idx];
}

void GdbModelIndexArray::setTriangle(s32 idx, const GdbModelIndexArray::Indices* src) {
    this->unk8[idx].a = src->a;
    this->unk8[idx].b = src->b;
    this->unk8[idx].c = src->c;
}

GdbModelIndexArray::Indices* GdbModelIndexArray::getTriangles() {
    return this->unk8;
}

GdbModelIndexArray::GdbModelIndexArray() {
    this->unk8 = NULL;
}

GdbModelIndexArray::~GdbModelIndexArray() {
    this->free();
}

void GdbModelIndexArray::allocate(s32 count) {
    if (this->unk0 != 0) {
        this->free();
    }
    Heap_PushId(gModelIndexArrayHeapId);
    this->unk0 = count;
    this->unk8 = new GdbModelIndexArray::Indices[count];
    Heap_PopId();
    if (this->unk8 == NULL) {
        __assert("", 0, 0, 0);
    }
    memset(this->unk8, 0, this->unk0 * sizeof(GdbModelIndexArray::Indices));
}

void GdbModelIndexArray::free() {
    if (this->unk8 != NULL) {
        delete[] this->unk8;
        this->unk8 = NULL;
    }
}

void GdbModelIndexArray_SetHeapId(s32 arg) {
    gModelIndexArrayHeapId = arg;
}
