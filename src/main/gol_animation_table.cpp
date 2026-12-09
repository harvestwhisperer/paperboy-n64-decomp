#include "common.h"
#include "types/gol_bin_parser.h"
#pragma implementation "gol_animation_table.h"
#include "types/gol_animation_table.h"
#include "types/gol_text_parser.h"
#include "src/main/gol_animation_table.h"
#include "src/main/heap_pool_global.h"
#include "src/main/pak_note_name.h"
#include "ids/tokens/adb.h"

s32 gAnimationTableHeap = -1;

void GolAnimationTable::load(const char* name, s32 useBinaryParser) {
    if (this->parts) {
        this->clear();
    }

    GolFileParser* file;
    if (useBinaryParser) {
        file = new GolBinParser();
        if (!file)
            __assert("", NULL, 0, NULL);
        file->setExtension(".adb");
    } else {
        file = new GolAnimationTextParser();
        if (!file)
            __assert("", NULL, 0, NULL);
    }

    file->selectDriver(name);

    u32 token;
    while ((token = file->nextToken()) != 0) {
        switch (token) {
            case ADB_TrackData:
                this->trackData.read(file);
                break;
            case ADB_Tracks:
                this->readTracks(file);
                break;
            case ADB_Anim:
                this->readAnims(file);
                break;
            default:
                file->parseError(0);
                break;
        }
    }

    file->close();
    delete file;
}

void GolAnimationTable::readTracks(GolFileParser* file) {
    this->numTracks = file->beginArray();
    Heap_PushId(gAnimationTableHeap);
    this->tracks = new CmbModelPartTrack[this->numTracks];
    if (!this->tracks)
        __assert("", NULL, 0, NULL);
    Heap_PopId();

    for (u32 i = 0; i < this->numTracks; i++) {
        this->tracks[i].rotStart = file->readInt();
        this->tracks[i].rotTimeBase = file->readInt();
        this->tracks[i].rotCount = file->readInt();
        this->tracks[i].offsetStart = file->readInt();
        this->tracks[i].offsetTimeBase = file->readInt();
        this->tracks[i].offsetCount = file->readInt();
    }
    file->expectToken(TOKEN_CLOSE_BRACE);
}

void GolAnimationTable::readAnims(GolFileParser* file) {
    this->numParts = file->beginArray();
    Heap_PushId(gAnimationTableHeap);
    this->parts = new CmbModelPartData[this->numParts];
    if (!this->parts)
        __assert("", NULL, 0, NULL);
    Heap_PopId();

    this->GolNameTable::init(this->numParts);
    for (u32 i = 0; i < this->numParts; i++) {
        char name[8];

        if (file->nextToken() != ADB_Anim) {
            file->parseError(0x13);
        }
        file->nextToken();
        strncpy(name, (char*)file->stringValue, sizeof(name));
        this->addName(name, &this->parts[i]);
        this->parts[i].read(file);
    }
    file->expectToken(TOKEN_CLOSE_BRACE);
}

// Stores a part's bounding sphere.
static inline void setPartBounds(CmbModelPartData* part, Vec3f* v, f32 w) {
    part->bounds.center = *v;
    part->bounds.radius = w;
}

void GolAnimationTable::mirrorY() {
    for (u32 i = 0; i < this->numParts; i++) {
        Vec3f u;
        Vec3f v;
        f32 w;

        this->getBounds(i, &v, &w);
        v.y = -v.y;
        setPartBounds(&this->parts[i], &v, w);

        this->getVelocity(i, &u);
        u.y = -u.y;
        this->parts[i].vel = u;

        this->parts[i].getPos(&v.x);
        v.y = -v.y;
        this->parts[i].setPos(&v.x);
    }
    this->trackData.mirrorY();
}

void AnimationTable_SetHeap(s32 heap) {
    gAnimationTableHeap = heap;
}

void GolAnimationTable::clear() {
    this->trackData.free();
    if (this->tracks) {
        delete[] this->tracks;
        this->tracks = NULL;
    }
    if (this->parts) {
        delete[] this->parts;
        this->parts = NULL;
    }
    this->GolNameTable::clear();
    this->numTracks = 0;
    this->numParts = 0;
}

GolAnimationTable::~GolAnimationTable() {
    this->clear();
}

GolAnimationTable::GolAnimationTable() {
    this->tracks = NULL;
    this->numTracks = 0;
    this->parts = NULL;
    this->numParts = 0;
}
