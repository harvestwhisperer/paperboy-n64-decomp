#ifndef UNK_80000FA0_H
#define UNK_80000FA0_H

#pragma interface

#include "common.h"
#include "types/gol_name_table.h"
#include "types/cmb_model_part_data.h"
#include "types/cmb_model_part_track_data.h"
#include "types/vector.h"

class GolFileParser;

// A model's animation database (`.adb`, or text): named parts (CmbModelPartData, found by name
// through the GolNameTable), part tracks and the keyframe data they index (tu_11B40).
class Unk_80000FA0 : public GolNameTable {
  public:
    /* 0x0C */ CmbModelPartTrackData trackData;
    /* 0x20 */ CmbModelPartTrack* tracks;
    /* 0x24 */ s32 numTracks;
    /* 0x28 */ CmbModelPartData* parts;
    /* 0x2C */ s32 numParts;

    Unk_80000FA0();
    virtual ~Unk_80000FA0();
    virtual void vfunc3() asm("func_8001150C");
    virtual void vfunc4(GolFileParser* file) asm("func_80011118");
    virtual void vfunc5(GolFileParser* file) asm("func_8001124C");
    virtual void vfunc6(const char* name, s32 useBinaryParser) asm("func_80010F40");

    void func_800113CC() asm("func_800113CC");
    s32 func_80011870() asm("func_80011870");
    s32 func_80011864() asm("func_80011864");
    CmbModelPartData* func_80011844(s32 idx) asm("func_80011844");
    CmbModelPartData* func_80011828(const char* name) asm("func_80011828");
    s32 func_800117D8(const char* name) asm("func_800117D8");
    CmbModelPartTrack* func_800117C0(s32 idx) asm("func_800117C0");
    s32 func_800117B4() asm("func_800117B4");
    CmbModelPartTrackData* func_800117AC() asm("func_800117AC");
    s32 func_80011784(s32 idx) asm("func_80011784");
    u16 func_8001175C(s32 idx) asm("func_8001175C");
    u16 func_80011734(s32 idx) asm("func_80011734");
    u16 func_8001170C(s32 idx) asm("func_8001170C");
    void func_800116D0(s32 idx, Vec3f* out) asm("func_800116D0");
    f32 func_800116A8(s32 idx) asm("func_800116A8");
    void func_80011668(s32 idx, Vec3f* center, f32* radius) asm("func_80011668");
    void func_80011630(s32 idx, f32* out) asm("func_80011630");
};
SIZE_ASSERT(Unk_80000FA0, 0x30);

inline s32 Unk_80000FA0::func_80011870() {
    return this->parts != NULL;
}

inline s32 Unk_80000FA0::func_80011864() {
    return this->numParts;
}

inline CmbModelPartData* Unk_80000FA0::func_80011844(s32 idx) {
    return &this->parts[idx];
}

inline CmbModelPartData* Unk_80000FA0::func_80011828(const char* name) {
    return (CmbModelPartData*)this->findByName(name);
}

inline s32 Unk_80000FA0::func_800117D8(const char* name) {
    CmbModelPartData* part = (CmbModelPartData*)this->findByName(name);
    if (part == NULL) {
        return -1;
    }
    return part - this->parts;
}

inline CmbModelPartTrack* Unk_80000FA0::func_800117C0(s32 idx) {
    return &this->tracks[idx];
}

inline s32 Unk_80000FA0::func_800117B4() {
    return this->numTracks;
}

inline CmbModelPartTrackData* Unk_80000FA0::func_800117AC() {
    return &this->trackData;
}

inline s32 Unk_80000FA0::func_80011784(s32 idx) {
    return this->parts[idx].field24 - 1;
}

inline u16 Unk_80000FA0::func_8001175C(s32 idx) {
    return this->parts[idx].field24;
}

inline u16 Unk_80000FA0::func_80011734(s32 idx) {
    return this->parts[idx].field24;
}

inline u16 Unk_80000FA0::func_8001170C(s32 idx) {
    return this->parts[idx].field26;
}

inline void Unk_80000FA0::func_800116D0(s32 idx, Vec3f* out) {
    *out = this->parts[idx].vel;
}

inline f32 Unk_80000FA0::func_800116A8(s32 idx) {
    return this->parts[idx].speed;
}

inline void Unk_80000FA0::func_80011668(s32 idx, Vec3f* center, f32* radius) {
    CmbModelPartData* p = this->parts;
    *center = p[idx].bounds.center;
    *radius = p[idx].bounds.radius;
}

inline void Unk_80000FA0::func_80011630(s32 idx, f32* out) {
    this->parts[idx].getPos(out);
}

#endif
