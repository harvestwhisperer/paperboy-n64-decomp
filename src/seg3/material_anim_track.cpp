#include "common.h"
#include "types/material_anim_track.h"
#include "types/gol_model_material_table.h"

MaterialAnimTrack::MaterialAnimTrack() {
    target = NULL;
    index = 0;
    first = 0;
    count = 0;
    length = 0;
    rate = 0;
    time = 0;
    flags = 0;
}

// Sets the key range, the length and the rate (frames per second).
void MaterialAnimTrack::setTiming(s32 first, s32 count, s32 length, s32 fps) {
    if (flags & 1) {
        clear();
    }
    this->first = first;
    this->count = count;
    this->length = length;
    time = 0;
    flags = 1;
    rate = (f32)fps / 1000.0f;
}

// Copies the key range and rate of `src`.
void MaterialAnimTrack::copyTiming(MaterialAnimTrack* src) {
    if (flags & 1) {
        clear();
    }
    first = src->first;
    count = src->count;
    length = src->length;
    rate = src->rate;
    time = 0;
    flags = 1;
}

void MaterialAnimTrack::clear() {
    target = NULL;
    index = 0;
    first = 0;
    count = 0;
    length = 0;
    rate = 0;
    time = 0;
    flags = 0;
}

// Starts playing onto entry `index` of `target`.
void MaterialAnimTrack::start(GolModelMaterialTable* target, s32 index, s32 loop) {
    this->target = target;
    this->index = index;
    if (loop) {
        flags |= 4;
    } else {
        flags &= ~4;
    }
    flags |= 2;
}

// Stops.
void MaterialAnimTrack::stop() {
    flags &= ~6;
}

// Seeks to the first frame.
void MaterialAnimTrack::seekStart() {
    time = 0;
}

// Seeks to the last frame.
void MaterialAnimTrack::seekEnd() {
    if (length != 0) {
        time = length - 1;
    } else {
        time = 0;
    }
}

// Advances the track by `dt` and sets the current key's material.
void MaterialAnimTrack::update(s32 dt, MaterialKey* keys, s32) {
    if (flags & 2) {
        s32 last = first + count - 1;
        u32 frame;
        s32 i;
        MaterialKey* k;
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
        k = (MaterialKey*)(last * sizeof(MaterialKey) + (u32)keys);
        frame %= length;
        lo = first;
        while (i >= lo) {
            u32 t = k->value;
            if (frame >= t) {
                break;
            }
            k--;
            i--;
        }
        if (i < lo) {
            i = last;
        }
        target->setMaterial(index, keys[i].material);
    }
}

// The material of the key at time `t`.
GolMaterial* MaterialAnimTrack::getMaterialAt(s32 t, MaterialKey* keys) {
    s32 last = first + count - 1;
    s32 i = last;
    s32 lo = first;
    MaterialKey* k = (MaterialKey*)(last * sizeof(MaterialKey) + (u32)keys);
    s32 frame = (s32)(rate * (f32)t) % length;

    while (i >= lo) {
        u32 time = k->value;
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
