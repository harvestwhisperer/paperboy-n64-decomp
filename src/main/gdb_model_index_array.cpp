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
        this->unk8[i].unk1 = parser->readInt();
        this->unk8[i].unk2 = parser->readInt();
        this->unk8[i].unk3 = parser->readInt();
        this->unk8[i].unk0 = 0;
    }
    if (parser->nextToken() != TOKEN_CLOSE_BRACE) {
        parser->parseError(TOKEN_CLOSE_BRACE);
    }
}

void GdbModelIndexArray_SetHeapId(s32 arg) {
    gModelIndexArrayHeapId = arg;
}

void GdbModelIndexArray::free() {
    if (this->unk8 != NULL) {
        delete[] this->unk8;
        this->unk8 = NULL;
    }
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

GdbModelIndexArray::~GdbModelIndexArray() {
    this->free();
}

GdbModelIndexArray::GdbModelIndexArray() {
    this->unk8 = NULL;
}

GdbModelIndexArray::Indices* GdbModelIndexArray::getTriangles() {
    return this->unk8;
}

void GdbModelIndexArray::setTriangle(s32 idx, const GdbModelIndexArray::Indices* src) {
    this->unk8[idx].unk1 = src->unk1;
    this->unk8[idx].unk2 = src->unk2;
    this->unk8[idx].unk3 = src->unk3;
}

GdbModelIndexArray::Indices* GdbModelIndexArray::getTriangle(s32 idx) {
    return &this->unk8[idx];
}
