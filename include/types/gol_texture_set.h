#ifndef GOL_TEXTURE_SET_H
#define GOL_TEXTURE_SET_H

#pragma interface

#include "common.h"
#include "types/gol_name_table.h"
#include "types/gol_texture.h"
#include "types/gol_texture_source.h"

class GolRenderDevice;

// A named table of textures (`.tdb`, or text), on GolRenderDevice's textureSets list. The textures
// themselves come from the subclass (vfunc6 allocates them, vfunc11 returns one). gol_texture_set.
class GolTextureSet : public GolNameTable {
  public:
    /* 0x0C */ GolRenderDevice* device;
    /* 0x10 */ GolTextureSet* next;
    /* 0x14 */ GolTextureSource* source;
    /* 0x18 */ u32 count;

    GolTextureSet();
    virtual ~GolTextureSet();
    virtual void clear();
    virtual void release();
    virtual void restore();
    virtual void allocTextures() = 0;
    virtual void createTexture(s32 idx, GolSurfaceFormat* format, s32 width, s32 height) = 0;
    virtual void load(GolRenderDevice* device, const char* name, s32 useBinaryParser);
    virtual void loadFromSource(GolRenderDevice* device, GolTextureSource* source, u32 count);
    virtual void setup(GolRenderDevice* device, u32 count);
    virtual GolTexture* getTexture(s32 idx) = 0;

    void loadImages();
    void setNext(GolTextureSet* node);
    GolTextureSet* getNext();
    u32 getCount();
    GolTexture* findTexture(const char* name);
    s32 hasDevice();
};
SIZE_ASSERT(GolTextureSet, 0x1C);

inline void GolTextureSet::setNext(GolTextureSet* node) {
    this->next = node;
}

inline GolTextureSet* GolTextureSet::getNext() {
    return this->next;
}

inline u32 GolTextureSet::getCount() {
    return this->count;
}

inline GolTexture* GolTextureSet::findTexture(const char* name) {
    if (this->entries != NULL) {
        return (GolTexture*)this->findByName(name);
    }
    return NULL;
}

inline s32 GolTextureSet::hasDevice() {
    return this->device != NULL;
}

#endif
