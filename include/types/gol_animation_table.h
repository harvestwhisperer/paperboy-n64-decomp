#ifndef GOL_ANIMATION_TABLE_H
#define GOL_ANIMATION_TABLE_H

#pragma interface

#include "common.h"
#include "types/gol_name_table.h"
#include "types/cmb_model_part_data.h"
#include "types/cmb_model_part_track_data.h"
#include "types/vector.h"

class GolFileParser;

// A model's animation database (`.adb`, or text): named parts (CmbModelPartData, found by name
// through the GolNameTable), part tracks and the keyframe data they index (gol_animation_table).
class GolAnimationTable : public GolNameTable {
  public:
    /* 0x0C */ CmbModelPartTrackData trackData;
    /* 0x20 */ CmbModelPartTrack* tracks;
    /* 0x24 */ s32 numTracks;
    /* 0x28 */ CmbModelPartData* parts;
    /* 0x2C */ s32 numParts;

    GolAnimationTable();
    virtual ~GolAnimationTable();
    virtual void clear();
    virtual void readTracks(GolFileParser* file);
    virtual void readAnims(GolFileParser* file);
    virtual void load(const char* name, s32 useBinaryParser);

    void mirrorY();
    s32 isLoaded();
    s32 getAnimCount();
    CmbModelPartData* getAnim(s32 idx);
    CmbModelPartData* findAnim(const char* name);
    s32 findAnimIndex(const char* name);
    CmbModelPartTrack* getTrack(s32 idx);
    s32 getTrackCount();
    CmbModelPartTrackData* getTrackData();
    s32 getLastFrame(s32 idx);
    u16 getFrameCount(s32 idx);
    u16 getNumFrames(s32 idx);
    u16 getWrapFrames(s32 idx);
    void getVelocity(s32 idx, Vec3f* out);
    f32 getSpeed(s32 idx);
    void getBounds(s32 idx, Vec3f* center, f32* radius);
    void getAnimPos(s32 idx, f32* out);
};
SIZE_ASSERT(GolAnimationTable, 0x30);

inline s32 GolAnimationTable::isLoaded() {
    return this->parts != NULL;
}

inline s32 GolAnimationTable::getAnimCount() {
    return this->numParts;
}

inline CmbModelPartData* GolAnimationTable::getAnim(s32 idx) {
    return &this->parts[idx];
}

inline CmbModelPartData* GolAnimationTable::findAnim(const char* name) {
    return (CmbModelPartData*)this->findByName(name);
}

inline s32 GolAnimationTable::findAnimIndex(const char* name) {
    CmbModelPartData* part = (CmbModelPartData*)this->findByName(name);
    if (part == NULL) {
        return -1;
    }
    return part - this->parts;
}

inline CmbModelPartTrack* GolAnimationTable::getTrack(s32 idx) {
    return &this->tracks[idx];
}

inline s32 GolAnimationTable::getTrackCount() {
    return this->numTracks;
}

inline CmbModelPartTrackData* GolAnimationTable::getTrackData() {
    return &this->trackData;
}

inline s32 GolAnimationTable::getLastFrame(s32 idx) {
    return this->parts[idx].field24 - 1;
}

inline u16 GolAnimationTable::getFrameCount(s32 idx) {
    return this->parts[idx].field24;
}

inline u16 GolAnimationTable::getNumFrames(s32 idx) {
    return this->parts[idx].field24;
}

inline u16 GolAnimationTable::getWrapFrames(s32 idx) {
    return this->parts[idx].field26;
}

inline void GolAnimationTable::getVelocity(s32 idx, Vec3f* out) {
    *out = this->parts[idx].vel;
}

inline f32 GolAnimationTable::getSpeed(s32 idx) {
    return this->parts[idx].speed;
}

inline void GolAnimationTable::getBounds(s32 idx, Vec3f* center, f32* radius) {
    CmbModelPartData* p = this->parts;
    *center = p[idx].bounds.center;
    *radius = p[idx].bounds.radius;
}

inline void GolAnimationTable::getAnimPos(s32 idx, f32* out) {
    this->parts[idx].getPos(out);
}

#endif
