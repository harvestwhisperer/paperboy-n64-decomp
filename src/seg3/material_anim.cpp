#include "common.h"
#include "types/material_anim.h"
#include "types/material_anim_track.h"
#include "types/material_key.h"
#include "src/main/operator_new.h"
#include "src/main/game_main.h"
#include "src/seg3/material_anim.h"

// The heap id the keys and tracks are allocated with.
s32 gMaterialAnimHeapId = -1;

s32 MaterialAnim::isLoaded() {
    return tracks != NULL;
}

u32 MaterialAnim::getTrackCount() {
    return trackCount;
}

MaterialAnimTrack* MaterialAnim::getTrack(u32 i) {
    return &tracks[i];
}

MaterialKey* MaterialAnim::getKeys() {
    return keys;
}

u32 MaterialAnim::getKeyCount() {
    return keyCount;
}

#include "types/gol_bin_parser.h"
#include "types/gol_text_parser.h"

MaterialAnim::MaterialAnim() {
    keys = NULL;
    keyCount = 0;
    tracks = NULL;
    trackCount = 0;
}

MaterialAnim::~MaterialAnim() {
    release();
}

void MaterialAnim::release() {
    if (keys != NULL) {
        delete[] keys;
        keys = NULL;
    }
    if (tracks != NULL) {
        delete[] tracks;
        tracks = NULL;
    }
    keyCount = 0;
    trackCount = 0;
}

// Loads `name` (`.mab`; text when not `binary`): the keys, then the tracks.
void MaterialAnim::load(GolRenderDevice* device, const char* name, s32 binary) {
    GolFileParser* p;

    if (isLoaded()) {
        release();
    }
    if (binary) {
        p = new GolBinParser;
        if (p == NULL) {
            __assert("", 0, 0, 0);
        }
        p->setExtension(".mab");
    } else {
        p = new GolMaterialAnimTextParser;
        if (p == NULL) {
            __assert("", 0, 0, 0);
        }
    }
    p->selectDriver(name);
    readKeys(device, p);
    readTracks(p);
    p->close();
    delete p;
}

// Reads the keys: `[ material frame ... ]` (materials by name in the device's sets).
void MaterialAnim::readKeys(GolRenderDevice* device, GolFileParser* p) {
    char name[8];
    u32 i;

    p->nextToken();
    keyCount = p->beginArray();
    Heap_PushId(gMaterialAnimHeapId);
    keys = new MaterialKey[keyCount];
    Heap_PopId();
    if (keys == NULL) {
        __assert("", 0, 0, 0);
    }
    for (i = 0; i < keyCount; i++) {
        p->nextToken();
        strncpy(name, (char*)p->stringValue, 8);
        s32 v = p->readInt();
        keys[i].setByName(device, name, v);
    }
    if (p->nextToken() != 6) {
        p->parseError(PARSEERR_EXPECTED_CLOSE_BRACE);
    }
}

// Reads the tracks: `[ 0x28 { 0x27 first count 0x29 length 0x2A fps } ... ]`.
void MaterialAnim::readTracks(GolFileParser* p) {
    u32 i;
    s32 first, count, length, fps;
    u32 token;

    p->nextToken();
    trackCount = p->beginArray();
    Heap_PushId(gMaterialAnimHeapId);
    tracks = new MaterialAnimTrack[trackCount];
    Heap_PopId();
    if (tracks == NULL) {
        __assert("", 0, 0, 0);
    }
    for (i = 0; i < trackCount; i++) {
        first = 0;
        count = 1;
        length = 1;
        fps = 30;

        if (p->nextToken() != 0x28) {
            p->parseError(PARSEERR_EXPECTED_OPEN_BRACE);
        }
        if (p->nextToken() != 5) {
            p->parseError(PARSEERR_EXPECTED_OPEN_BRACE);
        }
        while ((token = p->nextToken()) != 6) {
            switch (token) {
                case 0x27:
                    first = p->readInt();
                    count = p->readInt();
                    break;
                case 0x29:
                    length = p->readInt();
                    break;
                case 0x2A:
                    fps = p->readInt();
                    break;
                default:
                    p->parseError(PARSEERR_SYNTAX);
                    break;
            }
        }
        tracks[i].setTiming(first, count, length, fps);
    }
    if (p->nextToken() != 6) {
        p->parseError(PARSEERR_EXPECTED_CLOSE_BRACE);
    }
}

// Advances the playing tracks by `dt`.
void MaterialAnim::update(s32 dt) {
    u32 i;

    for (i = 0; i < trackCount; i++) {
        MaterialAnimTrack* t = (MaterialAnimTrack*)(i * sizeof(MaterialAnimTrack) + (u32)tracks);
        if (t->flags & MATTRACK_PLAYING) {
            t->update(dt, keys, keyCount);
        }
    }
}

void MaterialAnim_SetHeapId(s32 heap) {
    gMaterialAnimHeapId = heap;
}
