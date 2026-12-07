#ifndef WORLD_OBJECT_FACTORY_H
#define WORLD_OBJECT_FACTORY_H

#include "common.h"
#include "types/gol_name_table.h"

class GolRenderDevice;
class N64Platform;
class WorldObject;
struct ObjectDesc;

// The world-object factory (gWorldObjectFactory): makes the WorldObject subclass of each kind of
// object and loads it from its description.
class WorldObjectFactory : public GolNameTable {
  public:
    /* 0x0C */ GolRenderDevice* device;
    /* 0x10 */ N64Platform* factory;
    /* 0x14 */ s32 binary;

    WorldObjectFactory();
    virtual ~WorldObjectFactory();

    void destroy(WorldObject* obj); // deletes obj
    WorldObject* createCollision(ObjectDesc* desc, u8 variant); // CollisionWorldObject
    WorldObject* createPlayer(ObjectDesc* desc, u8 variant); // PlayerWorldObject
    WorldObject* createBsp(ObjectDesc* desc, u8 variant); // BspWorldObject
    WorldObject* createAnim(ObjectDesc* desc, u8 variant); // AnimWorldObject
    WorldObject* createStatic(ObjectDesc* desc, u8 variant); // StaticWorldObject
    void detachDevice();
    void attachDevice();
    static WorldObjectFactory* getInstance();
};
SIZE_ASSERT(WorldObjectFactory, 0x18);

#endif
