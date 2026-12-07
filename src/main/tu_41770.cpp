#include "common.h"
#include "types/util/unk_80004458.h"
#include "src/main/tu_41770.h"
#include "src/main/tu_4BF70.h"
#include "src/main/tu_7FE0.h"

void Unk_80004458::func_80040B70() {
    this->tail = 0;
    this->head = 0;
    this->count = 0;
}

// Appends an entry at the tail; NULL when full.
static inline Unk_80004458_Entry* Unk_80004458_push(Unk_80004458* q, InputDevice* dev, s32 code,
                                                     s32 time) {
    Unk_80004458_Entry* e = &q->entries[q->tail];

    if (q->count == q->capacity) {
        e = NULL;
    } else {
        e->dev = dev;
        e->code = code;
        e->time = time;
        e->repeat = 0;
        e->pressed = 0;
        q->count++;
        q->tail = (q->tail + 1) % q->capacity;
    }
    return e;
}

Unk_80004458_Entry* Unk_80004458::onRepeat(InputDevice* dev, s32 code, s32 time) {
    Unk_80004458_Entry* e = Unk_80004458_push(this, dev, code, time);

    if (e != NULL) {
        e->pressed = 1;
        e->repeat = 1;
    }
    return e;
}

Unk_80004458_Entry* Unk_80004458::onReleased(InputDevice* dev, s32 code, s32 time) {
    return Unk_80004458_push(this, dev, code, time);
}

Unk_80004458_Entry* Unk_80004458::onPressed(InputDevice* dev, s32 code, s32 time) {
    Unk_80004458_Entry* e = Unk_80004458_push(this, dev, code, time);

    if (e != NULL) {
        e->pressed = 1;
    }
    return e;
}

Unk_80004458_Entry* Unk_80004458::func_80040D4C(InputDevice* dev, s32 code, s32 time) {
    Unk_80004458_Entry* e = &this->entries[this->tail];

    if (this->count == this->capacity) {
        return NULL;
    }
    e->dev = dev;
    e->code = code;
    e->time = time;
    e->repeat = 0;
    e->pressed = 0;
    this->count++;
    this->tail = (this->tail + 1) % this->capacity;
    return e;
}

#ifdef NON_MATCHING
// Takes back the newest entry.
Unk_80004458_Entry* Unk_80004458::func_80040DDC() {  // differs: the tail store and index shift swap at the join
    Unk_80004458_Entry* e;
    s32 i = this->tail - 1;

    if (i < 0) {
        i = this->capacity;
    }
    this->tail = i;
    e = &this->entries[i];
    if (this->count == 0) {
        return NULL;
    }
    this->count--;
    return e;
}
#else
INCLUDE_ASM("src/main/tu_41770", func_80040DDC);
#endif

// Takes the oldest entry.
Unk_80004458_Entry* Unk_80004458::func_80040E20() {
    s32 i = this->head;
    Unk_80004458_Entry* e = &this->entries[i];

    if (this->count == 0) {
        return NULL;
    }
    this->head = (i + 1) % this->capacity;
    this->count--;
    return e;
}

s32 Unk_80004458::vfunc6() {
    if (!this->allocated) {
        return 1;
    }
    if (this->entries != NULL) {
        delete[] this->entries;
    }
    this->func_80040B70();
    this->allocated = 0;
    this->entries = NULL;
    this->capacity = 0;
    return 1;
}

s32 Unk_80004458::vfunc5(s32 capacity) {
    this->vfunc6();
    if (D_80076170 == -1) {
        return 0;
    }
    u32 size = capacity * sizeof(Unk_80004458_Entry);
    func_8004B3BC(D_80076170);
    this->entries = (Unk_80004458_Entry*)new u8[size];
    func_8004B390();
    if (this->entries == NULL) {
        __assert("", 0, 0, 0);
    }
    memset(this->entries, 0, size);
    this->capacity = capacity;
    this->allocated = 1;
    return 1;
}

void Unk_80004458::func_80040F9C() {
    this->func_80040B70();
    this->allocated = 0;
    this->entries = NULL;
    this->capacity = 0;
}

Unk_80004458::~Unk_80004458() {
    this->vfunc6();
}

Unk_80004458::Unk_80004458() {
    this->func_80040F9C();
}

s32 Unk_80004458::func_80041050(s32 index) {
    s32 i = index - 1;

    if (i < 0) {
        i = this->capacity;
    }
    return i;
}

void Unk_80004458::func_80041068(s32 heapId) {
    D_80076170 = heapId;
}

s32 Unk_80004458::func_80041074() {
    return this->count == this->capacity;
}

s32 Unk_80004458::func_80041088() {
    return this->count == 0;
}

u8 Unk_80004458::func_80041094() {
    return this->allocated;
}

s32 Unk_80004458::func_800410A0(s32 index) {
    return (index + 1) % this->capacity;
}
