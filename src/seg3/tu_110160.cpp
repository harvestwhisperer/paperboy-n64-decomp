#include "common.h"
#include "types/unk_80148174.h"
#include "types/gol_model_material_table.h"

// The material of the key at time `t`.
GolMaterial* Unk_80148174::func_80147E30(s32 t, Unk_80148174_Key* keys) {
    s32 last = first + count - 1;
    s32 i = last;
    s32 lo = first;
    Unk_80148174_Key* k = (Unk_80148174_Key*)(last * sizeof(Unk_80148174_Key) + (u32)keys);
    s32 frame = (s32)(rate * (f32)t) % length;

    while (i >= lo) {
        u32 time = k->time;
        if (frame >= time) {
            break;
        }
        k--;
        i--;
    }
    if (i < lo) {
        i = last;
    }
    return keys[i].material;
}

// Advances the track by `dt` and sets the current key's material.
void Unk_80148174::func_80147EE0(s32 dt, Unk_80148174_Key* keys, s32) {
    if (flags & 2) {
        s32 last = first + count - 1;
        u32 frame;
        s32 i;
        Unk_80148174_Key* k;
        s32 lo;

        time += rate * (f32)dt;
        frame = (s32)time;
        if (!(flags & 4)) {
            if (frame >= length) {
                flags &= ~6;
                time = 0;
                return;
            }
        }
        i = last;
        k = (Unk_80148174_Key*)(last * sizeof(Unk_80148174_Key) + (u32)keys);
        frame %= length;
        lo = first;
        while (i >= lo) {
            u32 t = k->time;
            if (frame >= t) {
                break;
            }
            k--;
            i--;
        }
        if (i < lo) {
            i = last;
        }
        target->func_80021528(index, keys[i].material);
    }
}

// Seeks to the last frame.
void Unk_80148174::func_80147FE4() {
    if (length != 0) {
        time = length - 1;
    } else {
        time = 0;
    }
}

// Seeks to the first frame.
void Unk_80148174::func_80148008() {
    time = 0;
}

// Stops.
void Unk_80148174::func_80148010() {
    flags &= ~6;
}

// Starts playing onto entry `index` of `target`.
void Unk_80148174::func_80148024(GolModelMaterialTable* target, s32 index, s32 loop) {
    this->target = target;
    this->index = index;
    if (loop) {
        flags |= 4;
    } else {
        flags &= ~4;
    }
    flags |= 2;
}

void Unk_80148174::func_8014805C() {
    target = NULL;
    index = 0;
    first = 0;
    count = 0;
    length = 0;
    rate = 0;
    time = 0;
    flags = 0;
}

// Copies the key range and rate of `src`.
void Unk_80148174::func_80148080(Unk_80148174* src) {
    if (flags & 1) {
        func_8014805C();
    }
    first = src->first;
    count = src->count;
    length = src->length;
    rate = src->rate;
    time = 0;
    flags = 1;
}

// Sets the key range, the length and the rate (frames per second).
void Unk_80148174::func_801480EC(s32 first, s32 count, s32 length, s32 fps) {
    if (flags & 1) {
        func_8014805C();
    }
    this->first = first;
    this->count = count;
    this->length = length;
    time = 0;
    flags = 1;
    rate = (f32)fps / 1000.0f;
}

Unk_80148174::Unk_80148174() {
    target = NULL;
    index = 0;
    first = 0;
    count = 0;
    length = 0;
    rate = 0;
    time = 0;
    flags = 0;
}
