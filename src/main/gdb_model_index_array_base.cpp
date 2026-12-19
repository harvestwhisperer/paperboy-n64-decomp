#include "common.h"
#include "types/gdb_model_index_array_base.h"

s32 GdbModelIndexArrayBase::isLoaded() {
    return this->count != 0;
}

u32 GdbModelIndexArrayBase::getCount() {
    return this->count;
}

GdbModelIndexArrayBase::GdbModelIndexArrayBase() {
    this->count = 0;
}

GdbModelIndexArrayBase::~GdbModelIndexArrayBase() {
    this->free();
}

void GdbModelIndexArrayBase::free() {
    this->count = 0;
}
