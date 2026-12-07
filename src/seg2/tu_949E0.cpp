#include "common.h"
#include "src/seg2/tu_949E0.h"

IdList* gIdList = NULL;

// The index of id in the list, -1 if it is not there.
s32 IdList::indexOf(s32 id) {
    for (u32 i = 0; i < 3; i++) {
        if (ids[i] == id) {
            return i;
        }
    }
    return -1;
}

void IdList::add(s32 id) {
    ids[idCount] = id;
    idCount++;
}

void IdList::reset() {
    unk0 = -1;
    unk4 = 0;
    unk8 = 0;
    unkC = -1;
    unk10 = 0;
    unk14 = -1;
    unk18 = 0;
    unk1C = 0;
    unk20 = 0;
    unk24 = 0;
    idCount = 0;
}

IdList::~IdList() {
    gIdList = NULL;
}

IdList::IdList() {
    gIdList = this;
}

