#ifndef N64_TEXTURE_SET_H
#define N64_TEXTURE_SET_H

#include "common.h"
#include "types/gol_texture_set.h"
#include "types/n64_texture.h"

// The texture table with its own textures (N64Texture: a GolTexture with a palette). n64_texture_set.
class N64TextureSet : public GolTextureSet {
  public:
    /* 0x1C */ N64Texture* textures;

    N64TextureSet();
    virtual ~N64TextureSet();
    virtual void clear();
    virtual void release();
    virtual void restore();
    virtual void allocTextures();
    virtual void createTexture(s32 idx, GolSurfaceFormat* format, s32 width, s32 height);
    virtual GolTexture* getTexture(s32 idx);
};
SIZE_ASSERT(N64TextureSet, 0x20);

#endif
