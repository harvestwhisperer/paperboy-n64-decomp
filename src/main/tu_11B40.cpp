#include "common.h"
#include "types/gol_bin_parser.h"
#pragma implementation "unk_80000FA0.h"
#include "types/unk_80000FA0.h"
#include "types/unk_800400C0.h"
#include "src/main/tu_11B40.h"
#include "src/main/tu_4BF70.h"
#include "src/main/tu_7FE0.h"

s32 D_8006F600 = -1;

void Unk_80000FA0::vfunc6(const char* name, s32 useBinaryParser) {
    if (this->parts) {
        this->vfunc3();
    }

    GolFileParser* file;
    if (useBinaryParser) {
        file = new GolBinParser();
        if (!file)
            __assert("", NULL, 0, NULL);
        file->setExtension(".adb");
    } else {
        file = new Unk_80000EF0();
        if (!file)
            __assert("", NULL, 0, NULL);
    }

    file->selectDriver(name);

    u32 token;
    while ((token = file->nextToken()) != 0) {
        switch (token) {
            case 0x27:
                this->trackData.func_80020548(file);
                break;
            case 0x2B:
                this->vfunc4(file);
                break;
            case 0x2C:
                this->vfunc5(file);
                break;
            default:
                file->parseError(0);
                break;
        }
    }

    file->close();
    delete file;
}

void Unk_80000FA0::vfunc4(GolFileParser* file) {
    this->numTracks = file->beginArray();
    func_8004B3BC(D_8006F600);
    this->tracks = new CmbModelPartTrack[this->numTracks];
    if (!this->tracks)
        __assert("", NULL, 0, NULL);
    func_8004B390();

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

void Unk_80000FA0::vfunc5(GolFileParser* file) {
    this->numParts = file->beginArray();
    func_8004B3BC(D_8006F600);
    this->parts = new CmbModelPartData[this->numParts];
    if (!this->parts)
        __assert("", NULL, 0, NULL);
    func_8004B390();

    this->GolNameTable::vfunc2(this->numParts);
    for (u32 i = 0; i < this->numParts; i++) {
        char name[8];

        if (file->nextToken() != 0x2C) {
            file->parseError(0x13);
        }
        file->nextToken();
        strncpy(name, (char*)file->stringValue, sizeof(name));
        this->addName(name, &this->parts[i]);
        this->parts[i].read(file);
    }
    file->expectToken(TOKEN_CLOSE_BRACE);
}

// Stores a part's vec2 (three floats and a fourth).
static inline void setPartVec2(CmbModelPartData* part, Vec3f* v, f32 w) {
    *(Vec3f*)part->vec2 = *v;
    part->vec2[3] = w;
}

void Unk_80000FA0::func_800113CC() {
    for (u32 i = 0; i < this->numParts; i++) {
        Vec3f u;
        Vec3f v;
        f32 w;

        this->func_80011668(i, &v, &w);
        v.y = -v.y;
        setPartVec2(&this->parts[i], &v, w);

        this->func_800116D0(i, &u);
        u.y = -u.y;
        *(Vec3f*)this->parts[i].vec1 = u;

        this->parts[i].getPos(&v.x);
        v.y = -v.y;
        this->parts[i].setPos(&v.x);
    }
    this->trackData.func_80020DB0();
}

void func_80011500(s32 heap) {
    D_8006F600 = heap;
}

void Unk_80000FA0::vfunc3() {
    this->trackData.func_80020E40();
    if (this->tracks) {
        delete[] this->tracks;
        this->tracks = NULL;
    }
    if (this->parts) {
        delete[] this->parts;
        this->parts = NULL;
    }
    this->GolNameTable::vfunc3();
    this->numTracks = 0;
    this->numParts = 0;
}

Unk_80000FA0::~Unk_80000FA0() {
    this->vfunc3();
}

Unk_80000FA0::Unk_80000FA0() {
    this->tracks = NULL;
    this->numTracks = 0;
    this->parts = NULL;
    this->numParts = 0;
}
