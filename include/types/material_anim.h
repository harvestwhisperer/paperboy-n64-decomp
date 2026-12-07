#ifndef MATERIAL_ANIM_H
#define MATERIAL_ANIM_H

// The vtable stays asm (D_8012D0D0) while the destructor keeps its placeholder.
#pragma interface

#include "common.h"

class GolRenderDevice;
class GolFileParser;
class MaterialKey;
class MaterialAnimTrack;

// A `.mab` resource of a world (material_anim; vtable D_8012D0D0; the scene's .maf resources,
// N64Scene): material animation keys (materials by name, with the frame they start on)
// and the tracks (material_anim_track) that play ranges of them.
class MaterialAnim {
  public:
    /* 0x00 */ MaterialKey* keys;
    /* 0x04 */ u32 keyCount;
    /* 0x08 */ MaterialAnimTrack* tracks;
    /* 0x0C */ u32 trackCount;
    /* 0x10 */ // vtable

    MaterialAnim();
    virtual ~MaterialAnim();                                                              // func_80147D50
    virtual void load(GolRenderDevice* device, const char* name, s32 useBinaryParser); // loads `name`
    virtual void release();                                           // frees

    void readKeys(GolRenderDevice* device, GolFileParser* p);
    void readTracks(GolFileParser* p);
    void update(s32 dt);  // advances every track by `dt`
    u32 getKeyCount();
    MaterialKey* getKeys();
    MaterialAnimTrack* getTrack(u32 i);
    u32 getTrackCount();
    s32 isLoaded();
};
SIZE_ASSERT(MaterialAnim, 0x14);

#endif
