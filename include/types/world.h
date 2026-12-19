#ifndef WORLD_H
#define WORLD_H

#include "common.h"
#include "types/gol_texture.h"
#include "types/gol_name_table.h"
#include "types/gol_bsp_model_entity.h"
#include "types/vector.h"

class GolFileParser;
class GolRenderDevice;
class GolCameraBase;
class N64TextureSet;
class N64MaterialSet;
class GolAnimationTable;
class N64Model;
class N64Skeleton;
class BspTree;
class MaterialAnim;
class PackedColor;
class DirectionalLight;
class N64Camera;
struct GolModelMaterialTable;
struct GolBoundingVolume;
struct GolBoundedEntity;
struct GolAnimatedEntity;
struct N64Billboard;

// A .maf animation track bound to a placed object's material table (token 0x3E): track `track`
// of .maf resource `maf` drives model slot `slot`, starting at frame `frame`.
struct World_Binding {
    /* 0x0 */ u32 maf;
    /* 0x4 */ s32 track;
    /* 0x8 */ s32 frame;
    /* 0xC */ s32 slot;
};
SIZE_ASSERT(World_Binding, 0x10);

// A placed object of the world description (0x64 bytes): the entities (token 0x2E), animated
// entities (0x2F), GolBspModelEntity items (0x30) and bounded entities (0x41) all use it. The per-slot
// arrays hold one entry per model slot (N_ANIM_SLOTS); each refers to a resource by its index.
struct World_Object {
    /* 0x00 */ char name[8];                     // its key in the scene's name table ("" = none)
    /* 0x08 */ s32 model[N_ANIM_SLOTS];          // .gdf model; -1: none
    /* 0x0C */ s32 resource[N_ANIM_SLOTS];       // .sdf skeleton / .bdf tree / bounding volume
    /* 0x10 */ s32 animSet[N_ANIM_SLOTS];        // .adf animation set (animated entities)
    /* 0x14 */ s32 materialTable[N_ANIM_SLOTS];  // replacement material table; -1: the model's
    /* 0x18 */ f32 lodDist[N_ANIM_SLOTS];        // the slot's distance (< 0 in the file: unlimited)
    /* 0x1C */ s32 anim;                         // first animation by index (-1: by `animName`)
    /* 0x20 */ char animName[8];                 // first animation by name
    /* 0x28 */ Vec3f pos;
    /* 0x34 */ Vec3f dir;
    /* 0x40 */ Vec3f up;
    /* 0x4C */ f32 scale;
    /* 0x50 */ World_Binding* bindings;
    /* 0x54 */ u32 bindingCount;
    /* 0x58 */ f32 scrollSpeedS;                    // flags & 8 (GolModelEntity::setScrollSpeedS)
    /* 0x5C */ f32 scrollSpeedT;                      // flags & 8 (GolModelEntity::setScrollSpeedT)
    /* 0x60 */ u32 flags;                        // 2, 4: copied to the entity's flags; 8: the scroll speeds given
};
SIZE_ASSERT(World_Object, 0x64);

// A billboard of the world description (0x38 bytes, token 0x37).
struct World_Billboard {
    /* 0x00 */ GolResourceName material; // the sprite material's name (when not animated)
    /* 0x08 */ Vec3f pos;
    /* 0x14 */ Vec3f axis;                // GolBillboard::axis, when flags & 2
    /* 0x20 */ f32 width;
    /* 0x24 */ f32 height;
    /* 0x28 */ f32 radius;
    /* 0x2C */ u16 flags;                 // 2: axis given; 4: animated
    /* 0x2E */ u16 maf;                   // hasTrack: the .maf resource that animates it
    /* 0x30 */ u16 track;                 // hasTrack: the track in it
    /* 0x32 */ u16 hasTrack;
    /* 0x34 */ u16 frameTable;            // animated: material table of the frames
    /* 0x36 */ u16 frame;                 // animated: the first frame
};
SIZE_ASSERT(World_Billboard, 0x38);

// A camera of the world description (0x4C bytes, token 0x43).
struct World_Camera {
    /* 0x00 */ char name[8];
    /* 0x08 */ s32 target;                // animated entity it follows; -1: none
    /* 0x0C */ s32 targetNode;
    /* 0x10 */ s32 anim;                  // the target's animation by index (-1: by `animName`)
    /* 0x14 */ char animName[8];
    /* 0x1C */ Vec3f pos;
    /* 0x28 */ Vec3f dir;                 // a look-at point in the file (token 0x44) becomes a direction
    /* 0x34 */ Vec3f up;                  // negated from the file
    /* 0x40 */ f32 nearClip;
    /* 0x44 */ f32 farClip;
    /* 0x48 */ f32 fov;
};
SIZE_ASSERT(World_Camera, 0x4C);

// A light of the world description (0x10 bytes): ambient lights (token 0x48) use the colour,
// directional ones (0x49) the direction too.
struct World_Light {
    /* 0x0 */ u8 r;
    /* 0x1 */ u8 g;
    /* 0x2 */ u8 b;
    /* 0x3 */ u8 a;
    /* 0x4 */ Vec3f dir;
};
SIZE_ASSERT(World_Light, 0x10);

// seg3 (world): a world read from a .wdb description: per kind of resource a count and a
// table of names (0x08..0x44, 0x70), the placed objects, billboards, cameras and lights
// (0x48..0x8C), and the objects built from them (0x94..0xAC), with name tables for lookups.
// load loads the file; a subclass (N64Scene) owns the resources (allocResources/loadResources).
class World {
  public:
    /* 0x00 */ GolRenderDevice* device;
    /* 0x04 */ s32 useBinaryParser;       // load the resources from binary files
    /* 0x08 */ u32 textureCount;
    /* 0x0C */ GolResourceName* textureNames;
    /* 0x10 */ u32 materialSetCount;
    /* 0x14 */ GolResourceName* materialSetNames;
    /* 0x18 */ u32 animSetCount;
    /* 0x1C */ GolResourceName* animSetNames;
    /* 0x20 */ u32 modelCount;
    /* 0x24 */ GolResourceName* modelNames;
    /* 0x28 */ u32 materialTableCount;
    /* 0x2C */ GolResourceName* materialTableNames;
    /* 0x30 */ u32 skeletonCount;                  // .sdf resources
    /* 0x34 */ GolResourceName* skeletonNames;
    /* 0x38 */ u32 bspTreeCount;                  // .bdf resources
    /* 0x3C */ GolResourceName* bspTreeNames;
    /* 0x40 */ u32 boundsCount;            // bounding volumes (loaded here)
    /* 0x44 */ GolResourceName* boundsNames;
    /* 0x48 */ u32 entityCount;
    /* 0x4C */ World_Object* entityDescs;
    /* 0x50 */ u32 animEntityCount;
    /* 0x54 */ World_Object* animEntityDescs;
    /* 0x58 */ u32 bspModelCount;
    /* 0x5C */ World_Object* bspModelDescs;
    /* 0x60 */ u32 boundedCount;
    /* 0x64 */ World_Object* boundedDescs;
    /* 0x68 */ u32 billboardCount;
    /* 0x6C */ World_Billboard* billboardDescs;
    /* 0x70 */ u32 mafCount;                  // .maf resources
    /* 0x74 */ GolResourceName* mafNames;
    /* 0x78 */ u32 cameraCount;
    /* 0x7C */ World_Camera* cameraDescs;
    /* 0x80 */ u32 ambientCount;
    /* 0x84 */ World_Light* ambientDescs;
    /* 0x88 */ u32 lightCount;
    /* 0x8C */ World_Light* lightDescs;
    /* 0x90 */ f32 unk90;                  // load's last argument
    /* 0x94 */ GolBoundingVolume* bounds;
    /* 0x98 */ GolModelEntity* entities;
    /* 0x9C */ GolAnimatedEntity* animEntities;
    /* 0xA0 */ GolBspModelEntity* bspModels;        // bspModelCount entities
    /* 0xA4 */ GolBoundedEntity* boundedEntities;
    /* 0xA8 */ PackedColor* ambients;
    /* 0xAC */ DirectionalLight* lights;
    /* 0xB0 */ GolNameTable entityNames;
    /* 0xBC */ GolNameTable animEntityNames;
    /* 0xC8 */ GolNameTable bspModelNames;
    /* 0xD4 */ GolNameTable boundedNames;
    /* 0xE0 */ GolNameTable cameraNames;
    /* 0xEC */ // vptr

    World();
    virtual void freeDescription();                         // frees the description
    virtual void allocObjects();                         // allocates the objects
    virtual void allocResources() = 0;                                          // allocates the resources
    virtual void loadResources() = 0;                                          // loads them from their files
    virtual ~World();                                            // _._5World
    virtual void load(GolRenderDevice* dev, const char* name, s32 useBinaryParser, f32 arg);                                           // loads `name`.wdb
    virtual void release();                         // frees everything
    virtual void drawBspModels(GolRenderDevice* dev) = 0;      // draws the 0x88-byte items
    virtual void drawEntities(GolRenderDevice* r) = 0;        // draws the entities
    virtual void drawAnimEntities(GolRenderDevice* r) = 0;       // draws the animated entities
    virtual void drawBillboards(GolRenderDevice* dev) = 0;     // draws the billboards
    virtual N64TextureSet* getTextureSet(u32 i) = 0;  // texture set i
    virtual N64MaterialSet* getMaterialSet(u32 i) = 0;  // material set i
    virtual GolAnimationTable* getAnimSet(u32 i) = 0;  // animation set i
    virtual N64Model* getModel(u32 i) = 0;  // model i
    virtual GolModelMaterialTable* getMaterialTable(u32 i) = 0;  // material table i
    virtual N64Skeleton* getSkeleton(u32 i) = 0;
    virtual BspTree* getBspTree(u32 i) = 0;
    virtual N64Billboard* getBillboard(u32 i) = 0;  // billboard i
    virtual MaterialAnim* getMaf(u32 i) = 0;
    virtual N64Camera* getCamera(u32 i) = 0;  // camera i
    virtual void setLoadTextureImages(s32 heap);                // sets gol_texture_set's heap id

    void readEntities(GolFileParser* file);
    void readAnimEntities(GolFileParser* file);
    void readBspModels(GolFileParser* file);
    void readBoundedEntities(GolFileParser* file);
    void readBillboards(GolFileParser* file);
    void readCameras(GolFileParser* file);
    void readAmbientLights(GolFileParser* file);
    void readDirectionalLights(GolFileParser* file);
    void build();
    void setUpCamera(u32 i, GolCameraBase* camera);
    void update(s32 dt);
    void mirrorY();
    void setAspect(f32 aspect);
    void draw();
    void bindBillboardTrack(N64Billboard* billboard, World_Billboard* desc);
    void bindEntityTracks(GolModelEntity* entity, World_Object* desc);
    void readBindings(GolFileParser* file, World_Binding** bindings, u32* count);
    void readMafNames(GolFileParser* file);
    void readBoundsNames(GolFileParser* file);
    void readBspTreeNames(GolFileParser* file);
    void readSkeletonNames(GolFileParser* file);
    void readMaterialTableNames(GolFileParser* file);
    void readModelNames(GolFileParser* file);
    void readAnimSetNames(GolFileParser* file);
    void readMaterialSetNames(GolFileParser* file);
    void readTextureNames(GolFileParser* file);
    void clear();

    void getEntityDesc(u32 i, World_Object* out);
    void getMafName(u32 i, char* out);
    DirectionalLight* getLight(u32 i);
    PackedColor* getAmbient(u32 i);
    GolCameraBase* findCamera(const char* name);
    GolBoundedEntity* findBoundedEntity(const char* name);
    GolBspModelEntity* findBspModel(const char* name);
    GolAnimatedEntity* findAnimEntity(const char* name);
    GolModelEntity* findEntity(const char* name);
    GolBoundedEntity* getBoundedEntity(u32 i);
    GolBspModelEntity* getBspModel(u32 i);
    GolAnimatedEntity* getAnimEntity(u32 i);
    GolModelEntity* getEntity(u32 i);
    GolBoundingVolume* getBounds(u32 i);
    u32 getLightCount();
    u32 getAmbientCount();
    u32 getCameraCount();
    u32 getMafCount();
    u32 getBillboardCount();
    u32 getBoundedCount();
    u32 getBspModelCount();
    u32 getAnimEntityCount();
    u32 getEntityCount();
    u32 getBspTreeCount();
    u32 getSkeletonCount();
    u32 getMaterialTableCount();
    u32 getModelCount();
    u32 getAnimSetCount();
    u32 getMaterialSetCount();
    u32 getTextureCount();
    s32 isLoaded();
};
SIZE_ASSERT(World, 0xF0);

#endif
