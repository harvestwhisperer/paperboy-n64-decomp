#include "common.h"
#include "types/material_anim.h"
#include "types/material_anim_track.h"
#include "types/material_key.h"
#include "types/gol_bin_parser.h"
#include "types/gol_text_parser.h"
#include "src/main/operator_new.h"
#include "src/main/game_main.h"
#include "src/seg3/material_anim.h"

// Loads `name` (`.mab`; text when not `binary`): the keys, then the tracks.
#ifdef NON_MATCHING
// differs: matches; the text parser's local vtable copy and implicit destructor need their atlas names (_vt.12Unk_8012D020 for D_8012D020, _._12Unk_8012D020 for func_80147DC4)
void MaterialAnim::load(GolRenderDevice* device, const char* name, s32 binary) {
    GolFileParser* p;

    if (tracks != NULL) {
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
#else
INCLUDE_RODATA("src/seg3/material_anim", D_8012D010);
INCLUDE_ASM("src/seg3/material_anim", load__12MaterialAnimP15GolRenderDevicePCcl);
INCLUDE_RODATA("src/seg3/material_anim", D_8012D020);
#endif

// Reads the keys: `[ material frame ... ]` (materials by name in the device's sets).
#ifdef NON_MATCHING
// differs: s4/s5 swapped, the assert's zero arguments; its "" literal is func_80147710's (asm)
void MaterialAnim::readKeys(GolRenderDevice* device, GolFileParser* p) {
    char name[8];
    u32 i;

    p->nextToken();
    keyCount = p->beginArray();
    Heap_PushId(gMaterialAnimHeapId);
    keys = new MaterialKey[keyCount];
    Heap_PopId();
    i = 0;
    if (keys == NULL) {
        __assert("", 0, 0, 0);
    }
    for (; i < keyCount; i++) {
        p->nextToken();
        strncpy(name, (char*)p->stringValue, 8);
        keys[i].setByName(device, name, p->readInt());
    }
    if (p->nextToken() != 6) {
        p->parseError(6);
    }
}
#else
INCLUDE_ASM("src/seg3/material_anim", readKeys__12MaterialAnimP15GolRenderDeviceP13GolFileParser);
#endif

// Reads the tracks: `[ 0x28 { 0x27 first count 0x29 length 0x2A fps } ... ]`.
#ifdef NON_MATCHING
// differs: draft: the token checks and the loop are laid out differently; its "" literal is func_80147710's (asm)
void MaterialAnim::readTracks(GolFileParser* p) {
    u32 i;

    p->nextToken();
    trackCount = p->beginArray();
    Heap_PushId(gMaterialAnimHeapId);
    tracks = new MaterialAnimTrack[trackCount];
    Heap_PopId();
    if (tracks == NULL) {
        __assert("", 0, 0, 0);
    }
    for (i = 0; i < trackCount; i++) {
        s32 first = 0;
        s32 count = 1;
        s32 length = 1;
        s32 fps = 30;
        u32 token;

        if (p->nextToken() != 0x28) {
            p->parseError(5);
        }
        if (p->nextToken() != 5) {
            p->parseError(5);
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
                    p->parseError(0);
                    break;
            }
        }
        tracks[i].setTiming(first, count, length, fps);
    }
    if (p->nextToken() != 6) {
        p->parseError(6);
    }
}
#else
INCLUDE_ASM("src/seg3/material_anim", readTracks__12MaterialAnimP13GolFileParser);
#endif

void MaterialAnim_SetHeapId(s32 heap) {
    gMaterialAnimHeapId = heap;
}

// Advances the playing tracks by `dt`.
void MaterialAnim::update(s32 dt) {
    u32 i;

    for (i = 0; i < trackCount; i++) {
        MaterialAnimTrack* t = (MaterialAnimTrack*)(i * sizeof(MaterialAnimTrack) + (u32)tracks);
        if (t->flags & 2) {
            t->update(dt, keys, keyCount);
        }
    }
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

#ifdef NON_MATCHING
// differs: matches; needs its atlas name (_._12MaterialAnim)
MaterialAnim::~MaterialAnim() {
    release();
}
#else
INCLUDE_RODATA("src/seg3/material_anim", _vt.12MaterialAnim);
INCLUDE_ASM("src/seg3/material_anim", _._12MaterialAnim);
#endif

MaterialAnim::MaterialAnim() {
    keys = NULL;
    keyCount = 0;
    tracks = NULL;
    trackCount = 0;
}

#ifndef NON_MATCHING
INCLUDE_ASM("src/seg3/material_anim", func_80147DC4);
#endif

u32 MaterialAnim::getKeyCount() {
    return keyCount;
}

MaterialKey* MaterialAnim::getKeys() {
    return keys;
}

MaterialAnimTrack* MaterialAnim::getTrack(u32 i) {
    return &tracks[i];
}

u32 MaterialAnim::getTrackCount() {
    return trackCount;
}

s32 MaterialAnim::isLoaded() {
    return tracks != NULL;
}
