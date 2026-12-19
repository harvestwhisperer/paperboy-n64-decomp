#include "common.h"
#include "types/gdb_model_index_array_base.h"

s32 GdbModelIndexArrayBase::isLoaded() {
    return this->unk0 != 0;
}

u32 GdbModelIndexArrayBase::getCount() {
    return this->unk0;
}

GdbModelIndexArrayBase::GdbModelIndexArrayBase() {
    this->unk0 = 0;
}

GdbModelIndexArrayBase::~GdbModelIndexArrayBase() {
    this->free();
}

void GdbModelIndexArrayBase::free() {
    this->unk0 = 0;
}
