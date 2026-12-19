#ifndef N64_SCENE_H
#define N64_SCENE_H

#include "common.h"
#include "types/gol_model_entity.h"
#include "types/gol_model_material_table.h"
#include "types/gol_animated_entity.h"
#include "types/n64_material_set.h"
#include "types/n64_model.h"
#include "types/gol_texture.h"
#include "types/vector.h"
#include "types/world.h"

class GolRenderDevice;
class N64TextureSet;
class N64Skeleton;
class BspTree;
class MaterialAnim;
class N64Camera;
struct N64Billboard;

// The game's scene: the resources each kind of name refers to (.tdf texture sets, .mdf
// material sets, .adf animation sets, .gdf models, .sdf/.bdf/.maf ...), built by allocResources/loadResources.
struct N64Scene : World {
    /* 0x0F0 */ N64TextureSet* textures;
    /* 0x0F4 */ N64MaterialSet* materialSets;
    /* 0x0F8 */ GolAnimationTable* animSets;
    /* 0x0FC */ N64Model* models;
    /* 0x100 */ GolModelMaterialTable* materialTables;
    /* 0x104 */ N64Skeleton* skeletons;
    /* 0x108 */ BspTree* bspTrees;
    /* 0x10C */ N64Billboard* billboards;
    /* 0x110 */ MaterialAnim* mafs;
    /* 0x114 */ N64Camera* cameras;

    N64Scene();
    void allocResources();
    void loadResources();
    ~N64Scene();
    void release();
    void drawBspModels(GolRenderDevice* dev);
    void drawEntities(GolRenderDevice* r);
    void drawAnimEntities(GolRenderDevice* r);
    void drawBillboards(GolRenderDevice* dev);
    N64TextureSet* getTextureSet(u32 i);
    N64MaterialSet* getMaterialSet(u32 i);
    GolAnimationTable* getAnimSet(u32 i);
    N64Model* getModel(u32 i);
    GolModelMaterialTable* getMaterialTable(u32 i);
    N64Skeleton* getSkeleton(u32 i);
    BspTree* getBspTree(u32 i);
    N64Billboard* getBillboard(u32 i);
    MaterialAnim* getMaf(u32 i);
    N64Camera* getCamera(u32 i);
};
SIZE_ASSERT(N64Scene, 0x118);

#endif
