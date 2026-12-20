#include "common.h"
#include "types/gol_bin_parser.h"
#include "types/cmb_model_part_track_data.h"
#include "types/gol_text_parser.h"
#include "src/main/cmb_model_part_track_data.h"
#include "src/main/heap_pool_global.h"
#include "src/main/pak_note_name.h"
#include "src/main/math.h"
#include "ids/tokens/adb.h"

s32 gTrackDataHeap = -1;

// Whether a file is loaded.
static inline s32 isLoaded(CmbModelPartTrackData* data) {
    return data->rotations != NULL;
}

void CmbModelPartTrackData::load(const char* name, s32 useBinaryParser) {
    if (isLoaded(this)) {
        this->free();
    }

    GolFileParser* file;
    if (useBinaryParser) {
        file = new GolBinParser();
        if (!file)
            __assert("", NULL, 0, NULL);
        file->setExtension(".adb");
    } else {
        file = new GolTrackTextParser();
        if (!file)
            __assert("", NULL, 0, NULL);
    }

    file->selectDriver(name);
    file->expectToken(ADB_TrackData);
    this->read(file);
    file->close();
    delete file;
}

void CmbModelPartTrackData::read(GolFileParser* file) {
    u32 i;
    s32 count;

    file->expectToken(TOKEN_OPEN_BRACE);

    while (1) {
        u32 token = file->nextToken();

        if (token == TOKEN_CLOSE_BRACE) {
            return;
        }

        switch (token) {
            case ADB_Offsets: {
                // offsets (OFFSET)
                count = file->beginArray();
                Heap_PushId(gTrackDataHeap);
                this->offsets = new Vec3f[count];
                Heap_PopId();
                if (!this->offsets)
                    __assert("", NULL, 0, NULL);
                this->numOffsets = count;
                for (i = 0; i < count; i++) {
                    this->offsets[i].x = file->readFloat();
                    this->offsets[i].y = file->readFloat();
                    this->offsets[i].z = file->readFloat();
                }
                file->expectToken(TOKEN_CLOSE_BRACE);
                break;
            }

            case ADB_Rotations: {
                // rotations (ROTATION)
                count = file->beginArray();
                Heap_PushId(gTrackDataHeap);
                this->rotations = new Quat4b[count];
                Heap_PopId();
                if (!this->rotations)
                    __assert("", NULL, 0, NULL);
                this->numRotations = count;
                for (i = 0; i < count; i++) {
                    this->rotations[i].x = (s32)(file->readFloat() * 127.0f);
                    this->rotations[i].y = (s32)(file->readFloat() * 127.0f);
                    this->rotations[i].z = (s32)(file->readFloat() * 127.0f);
                    this->rotations[i].w = (s32)(file->readFloat() * 127.0f);
                }
                file->expectToken(TOKEN_CLOSE_BRACE);
                break;
            }

            case ADB_Times: {
                // times (TIME)
                count = file->beginArray();
                Heap_PushId(gTrackDataHeap);
                this->times = new u16[count];
                Heap_PopId();
                if (!this->times)
                    __assert("", NULL, 0, NULL);
                this->numTimes = count;
                for (i = 0; i < count; i++) {
                    this->times[i] = file->readInt();
                }
                file->expectToken(TOKEN_CLOSE_BRACE);
                break;
            }

            default:
                file->parseError(PARSEERR_SYNTAX);
                break;
        }
    }
}

s32 CmbModelPartTrackData::sampleOffset(Vec3f* out, CmbModelPartTrack* track, f32 time, s32 totalFrames) {
    if (track->offsetCount == 0) {
        return 0;
    }

    if (track->offsetCount == 1) {
        *out = this->offsets[track->offsetStart];
    } else {
        u32 j;
        for (j = 0; j < track->offsetCount; j++) {
            if (time < (f32)this->times[track->offsetTimeBase + j]) {
                break;
            }
        }

        Vec3f* prev;
        Vec3f* next;
        s32 gap;
        f32 fracNum;
        s32 idx;

        if (j == 0) {
            u32 cnt = track->offsetCount;
            s32 timeBase = track->offsetTimeBase;
            s32 start = track->offsetStart;
            idx = timeBase + cnt - 1;
            u16 lastKeyTime = this->times[idx];
            u16 firstKeyTime = this->times[timeBase];
            gap = totalFrames - (lastKeyTime - firstKeyTime);
            fracNum = (f32)(gap - firstKeyTime) + time;
            prev = &this->offsets[start + cnt - 1];
            next = &this->offsets[start];
        } else if (j == track->offsetCount) {
            s32 timeBase = track->offsetTimeBase;
            s32 start = track->offsetStart;
            idx = timeBase + j - 1;
            u16 lastKeyTime = this->times[idx];
            u16 firstKeyTime = this->times[timeBase];
            gap = totalFrames - (lastKeyTime - firstKeyTime);
            fracNum = time - (f32)lastKeyTime;
            prev = &this->offsets[start + j - 1];
            next = &this->offsets[start];
        } else {
            idx = track->offsetTimeBase + j;
            u16 nextKeyTime = this->times[idx];
            u16 prevKeyTime = this->times[idx - 1];
            gap = nextKeyTime - prevKeyTime;
            fracNum = time - (f32)prevKeyTime;
            idx = track->offsetStart + j;
            prev = &this->offsets[idx - 1];
            next = &this->offsets[idx];
        }

        if (gap == 0) {
            fracNum = 0.0f;
        } else {
            fracNum = fracNum / (f32)gap;
        }

        f32 temp[3];
        out->x = next->x - prev->x;
        out->y = next->y - prev->y;
        out->z = next->z - prev->z;
        temp[0] = out->x * fracNum;
        temp[1] = out->y * fracNum;
        temp[2] = out->z * fracNum;
        out->x = prev->x + temp[0];
        out->y = prev->y + temp[1];
        out->z = prev->z + temp[2];
    }

    return 1;
}

s32 CmbModelPartTrackData::sampleRotation(f32* out, CmbModelPartTrack* track, f32 time, s32 totalFrames) {
    u32 count = track->rotCount;

    if (count == 0) {
        return 0;
    }

    if (count == 1) {
        this->getRotation(track->rotStart, out);
        return 1;
    }

    u32 j = 0;
    if (count != 0) {
        s32 timeBase = track->rotTimeBase;
        while (1) {
            if (time < (f32)this->times[timeBase + j]) {
                break;
            }
            j++;
            if (j >= count) {
                break;
            }
        }
    }

    f32 q0[4];
    f32 q1[4];
    s32 gap;
    f32 fracNum;
    s32 idx;

    if (j == 0) {
        u32 cnt = track->rotCount;
        s32 timeBase = track->rotTimeBase;
        s32 start = track->rotStart;
        idx = timeBase + cnt - 1;
        u16 lastKeyTime = this->times[idx];
        u16 firstKeyTime = this->times[timeBase];
        gap = totalFrames - (lastKeyTime - firstKeyTime);
        fracNum = (f32)(gap - firstKeyTime) + time;
        this->getRotation(start + cnt - 1, q0);
        this->getRotation(track->rotStart, q1);
    } else if (j == track->rotCount) {
        s32 timeBase = track->rotTimeBase;
        s32 start = track->rotStart;
        idx = timeBase + j - 1;
        u16 lastKeyTime = this->times[idx];
        u16 firstKeyTime = this->times[timeBase];
        gap = totalFrames - (lastKeyTime - firstKeyTime);
        fracNum = time - (f32)lastKeyTime;
        this->getRotation(start + j - 1, q0);
        this->getRotation(track->rotStart, q1);
    } else {
        idx = track->rotTimeBase + j;
        u16 nextKeyTime = this->times[idx];
        u16 prevKeyTime = this->times[idx - 1];
        gap = nextKeyTime - prevKeyTime;
        fracNum = time - (f32)prevKeyTime;
        idx = track->rotStart + j;
        this->getRotation(idx - 1, q0);
        this->getRotation(idx, q1);
    }

    if (gap == 0) {
        fracNum = 0.0f;
    } else {
        fracNum = fracNum / (f32)gap;
    }

    quat_nlerp(q0, q1, fracNum, out);
    return 1;
}

CmbModelPartTrackData::CmbModelPartTrackData() {
    numOffsets = 0;
    offsets = NULL;
    numRotations = 0;
    rotations = NULL;
    numTimes = 0;
    times = NULL;
}

CmbModelPartTrackData::~CmbModelPartTrackData() {
    this->free();
}

void CmbModelPartTrackData::free() {
    if (this->offsets) {
        delete[] this->offsets;
        this->offsets = NULL;
    }
    if (this->rotations) {
        delete[] this->rotations;
        this->rotations = NULL;
    }
    if (this->times) {
        delete[] this->times;
        this->times = NULL;
    }
    this->numOffsets = 0;
    this->numRotations = 0;
    this->numTimes = 0;
}

void CmbModelPartTrackData::mirrorY() {
    u32 i;

    for (i = 0; i < this->numOffsets; i++) {
        this->offsets[i].y = -this->offsets[i].y;
    }

    for (i = 0; i < this->numRotations; i++) {
        this->rotations[i].y = -this->rotations[i].y;
        this->rotations[i].w = -this->rotations[i].w;
    }
}

void CmbModelPartTrackData::setHeap(s32 value) {
    gTrackDataHeap = value;
}

void CmbModelPartTrackData::getRotation(s32 index, f32* out) {
    f32 scale = 1.0f / 127.0f;
    out[0] = this->rotations[index].x * scale;
    out[1] = this->rotations[index].y * scale;
    out[2] = this->rotations[index].z * scale;
    out[3] = this->rotations[index].w * scale;
}
