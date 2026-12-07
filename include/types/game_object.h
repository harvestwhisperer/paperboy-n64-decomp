#ifndef GAME_OBJECT_H
#define GAME_OBJECT_H

// game_object emits the vtable and the inline members (#pragma implementation); other TUs inline
// the accessors and call the rest.
#pragma interface

#include "common.h"
#include "types/dispatch_entity.h"
#include "types/collision_grid_link.h"
#include "types/sfx.h"
#include "types/surface/color.h"

class WorldObject;
class Effect;
class Path;
class Region;
class GroupDef;
class ObjectRecord;
struct ObjectDesc;
struct ObjectRecord_Props;

// GameObject::flags
#define GAMEOBJ_ACTIVE 0x1         // updated and drawn
#define GAMEOBJ_REMOVED 0x2        // taken out of the world (func_800FA504)
#define GAMEOBJ_SOUND_4 0x4        // with 0x8: sounds play while unk_D0 is clear
#define GAMEOBJ_SOUND_8 0x8
#define GAMEOBJ_10 0x10
#define GAMEOBJ_INSTANCED 0x20     // made from a record (ObjectRecord) of the object list
#define GAMEOBJ_NO_Z 0x40          // collides without the depth test (testCollision)
#define GAMEOBJ_LISTED 0x80        // in the moving-object list (gCollisionManager)
#define GAMEOBJ_100 0x100
#define GAMEOBJ_200 0x200          // its sounds keep their volume (sfx_voice)
#define GAMEOBJ_400 0x400
#define GAMEOBJ_COIN 0x800         // drops a coin ("GIcoin") once (dropCoin)
#define GAMEOBJ_COIN_DROPPED 0x1000
#define GAMEOBJ_2000 0x2000
#define GAMEOBJ_HIDDEN 0x8000      // func_800FA484
#define GAMEOBJ_10000 0x10000
#define GAMEOBJ_20000 0x20000

// game_object: the game object nearly all of seg2 works with (paperboy-n64's game objects): a
// world entity that shows a world object (`obj`, WorldObject) made from an object
// description (`desc`), with effects (`effects`), collision spheres, named data blocks and a
// sound handle (`sounds`). The object list (object_record) builds them from its records; children
// (`children`) follow their parent's position and orientation. Every kind of game object
// (scripted_object, player, the collectable.. effect objects, seg3's) derives from it.
class GameObject : public DispatchEntity {
  public:
    /* 0x38 */ CollisionGridLink link;
    /* 0x5C */ WorldObject* obj;        // the world object it shows
    /* 0x60 */ Effect* effects;    // its effects, a list through Effect::next
    /* 0x64 */ u8 unk64;                 // the record's unk9
    /* 0x65 */ u8 unk65;                 // the record's properties type
    /* 0x66 */ u8 numItems;
    /* 0x67 */ u8 numSpheres;
    /* 0x68 */ u8 numBlobs;
    /* 0x69 */ u8 numValues;
    /* 0x6C */ ObjectRecord_Props* props; // a copy of the record's properties block
    /* 0x70 */ ObjectDesc* desc;       // the object description it was made from
    /* 0x74 */ Path* items;
    /* 0x78 */ Region* spheres;    // collision spheres
    /* 0x7C */ GroupDef* blobs;      // named data blocks
    /* 0x80 */ s32* values;
    /* 0x84 */ GameObject** children;  // follow this object (followParent)
    /* 0x88 */ GameObject* next;   // the next instance of its description (object_record)
    /* 0x8C */ GameObject* parent;
    /* 0x90 */ u32 numChildren;
    /* 0x94 */ u32 flags;                // GAMEOBJ_*
    /* 0x98 */ SfxHandle sounds;      // the sound bank of its description
    /* 0xA4 */ Vec3f offset;             // its place in the parent's frame
    /* 0xB0 */ Vec3f dir;                // its orientation in the parent's frame
    /* 0xBC */ Vec3f up;
    /* 0xC8 */ s32 unkC8;
    /* 0xCC */ u16 unkCC;                // the record's unk48
    /* 0xCE */ u8 unkCE;                 // the record's unk4A
    /* 0xD0 */ s32 unkD0;                // set by vfunc40; mutes the sounds of GAMEOBJ_SOUND_*

    GameObject();

    // Slots 22-56, after MessageEntity's vfunc20 and destructor; the inline ones are in-class,
    // the others are defined in game_object.
    virtual void openSounds();                     // opens the sound bank
    virtual void setWorldObject(WorldObject* obj);    // sets the world object
    virtual void release();                     // releases everything
    virtual void init() {
    }
    GameObject* getParent() {
        return parent;
    }
    void setParent(GameObject* p) {
        parent = p;
    }
    void GameObject_SetNext(GameObject* obj) {
        next = obj;
    }
    GameObject* GameObject_GetNext() {
        return next;
    }
    WorldObject* getWorldObject() {
        return obj;
    }
    u32 isInstanced() {
        return (flags >> 5) & 1;
    }
    u32 keepsSoundVolume() {
        return (flags >> 9) & 1;
    }
    u32 func_800FA9FC() {
        return (flags >> 8) & 1;
    }
    u32 func_800FA9EC() {
        return (flags >> 10) & 1;
    }
    u32 func_800FA9E0() {
        return (flags >> 16) & 1;
    }
    void func_800FA9CC() {
        flags |= GAMEOBJ_10000;
    }
    u32 func_800FA9BC() {
        return (flags >> 17) & 1;
    }
    void func_800FA9A8() {
        flags |= GAMEOBJ_20000;
    }
    void setCoin(s32 on) {
        if (on) {
            flags |= GAMEOBJ_COIN;
        } else {
            flags &= ~GAMEOBJ_COIN;
        }
    }
    u32 hasCoin() {
        return (flags >> 11) & 1;
    }
    void setCoinDropped(s32 on) {
        if (on) {
            flags |= GAMEOBJ_COIN_DROPPED;
        } else {
            flags &= ~GAMEOBJ_COIN_DROPPED;
        }
    }
    u32 isCoinDropped() {
        return (flags >> 12) & 1;
    }
    void func_800FA910(s32 on) {
        if (on) {
            flags |= GAMEOBJ_2000;
        } else {
            flags &= ~GAMEOBJ_2000;
        }
    }
    u32 func_800FA900() {
        return (flags >> 13) & 1;
    }
    Path* getPaths() {
        return items;
    }
    Region* getRegions() {
        return spheres;
    }
    GroupDef* getGroupDefs() {
        return blobs;
    }
    s32* getValues() {
        return values;
    }
    ObjectRecord_Props* getProps() {
        return props;
    }
    s32 hasProps() {
        return props != NULL;
    }
    ObjectDesc* getDesc() {
        return desc;
    }
    CollisionGridLink* getLink() {
        return &link;
    }
    void copyPosition(Vec3f* out) {
        *out = pos;
    }
    virtual void advance(s32 steps);            // advances the effects
    virtual s32 render();                      // draws
    virtual void startObject();                     // starts: coin check, sounds
    virtual s32 getMass();                      // the description's unk70
    virtual void getOrientation(Vec3f* dir, Vec3f* up); // orientation
    virtual void turnTo(Vec3f* dir, Vec3f* up); // sets the orientation
    virtual void moveTo(Vec3f* pos, s32 arg);  // sets the position
    virtual void getMotion(Vec3f* v, f32* f);
    virtual void setMotion(Vec3f* v, f32 f);
    virtual void shoot(Vec3f* axes, Vec3f* local, const char* name); // attaches a new object
    virtual void nextAnim() {
    }
    virtual void prevAnim() {
    }
    u32 isPassThrough() {
        return (flags >> 7) & 1;
    }
    u32 GameObject_IsActive() {
        return flags & GAMEOBJ_ACTIVE;
    }
    u32 isRemoved() {
        return (flags >> 1) & 1;
    }
    u32 isHidden() {
        return (flags >> 15) & 1;
    }
    s32 isRetired() {
        return unkD0;
    }
    s32 canPlaySounds() {
        s32 on;

        if (flags & (GAMEOBJ_SOUND_4 | GAMEOBJ_SOUND_8)) {
            on = unkD0 == 0;
        } else {
            on = 0;
        }
        return on;
    }
    u32 soundsEnabled() {
        return (flags >> 3) & 1;
    }
    void enableSounds() {
        flags |= GAMEOBJ_SOUND_8;
    }
    void disableSounds() {
        flags &= ~GAMEOBJ_SOUND_8;
    }
    u32 isFrozen() {
        return (flags >> 4) & 1;
    }
    virtual void remove();                     // removes it from the world
    virtual void hide();                     // hides it
    virtual void retire();
    virtual void freeze(s32 arg, f32 value) {
        flags |= GAMEOBJ_10;
    }
    virtual void unfreeze() {
        flags &= ~GAMEOBJ_10;
    }
    u32 isOnGround() {
        return (flags >> 6) & 1;
    }
    void setOnGround() {
        flags |= GAMEOBJ_NO_Z;
    }
    void clearOnGround() {
        flags &= ~GAMEOBJ_NO_Z;
    }
    u8 getRecordId() {
        return unk64;
    }
    virtual void playBankSound(s32 id);               // plays a sound of the bank
    virtual void playSound(s32 id);               // the same, by game sound id
    virtual void stopSound();
    virtual void stopLoops();
    virtual s32 isBankSoundPlaying(s32 id);
    virtual s32 isSoundPlaying(s32 id);
    virtual s32 hasBankSound(s32 id);                // whether the sound plays
    virtual s32 hasSound(s32 id);
    virtual void setBankSoundVolume(s32 id, f32 volume);
    virtual void setSoundVolume(s32 id, f32 volume);
    virtual void bump(GameObject* other);  // hit sounds
    virtual void crash(GameObject* other);
    virtual void addScore(s32 kind);             // adds its score
    virtual void scaleParts(f32 speed);
    virtual ~GameObject();

    s32 testCollision(GameObject* other, f32* depth, Vec3f* normal, Vec3f* point);
    void followParent(GameObject* parent);
    void dropCoin();
    void initFromRecord(ObjectRecord* rec);
    void allocPaths(u8 count);
    void showDebugBox(Vec3f extent, Vec3f offset, Vec3f dir, Vec3f up);
    void showDebugBoxes();
    void showDebugSphere();
    void setBrightness(s32 brightness);
    s32 isBoss();
    void setValue(s32 i, s32 v);
    s32 getValue(s32 i);
    GroupDef* getGroupDef(s32 i);
    Region* getRegion(s32 i);
    Path* getPath(s32 i);
    void setVertexColors(ColorRGBA* colors, u32 count);
    void showDebugSphereAt(Vec3f* pos, f32 radius);
    s32 func_800F97B0() asm("func_800F97B0");
    Effect* findEffect(const char* name);
    void addEffect(Effect* effect);
    u32 staysUpright();
    u32 func_800F9838() asm("func_800F9838");
    u32 followsGround();
    void playClassSounds(GameObject* other);
    void closeSounds();
    void allocValues(u8 count);
    void allocGroupDefs(u8 count);
    void allocRegions(u8 count);
    u8 getValueCount();
    u8 getGroupDefCount();
    u8 getRegionCount();
    u8 getPathCount();
    void func_800F9EE4() asm("func_800F9EE4");
    void checkCoin();
    void setScale(f32 scale);
    f32 getScale();
    f32 getTop();
    f32 getBottom();
    f32 getRight();
    f32 getLeft();
    f32 getBoundRadius();
    void getObjectCenter(Vec3f* out);
    s32 collidesWith(GameObject* other, f32* depth, Vec3f* normal, Vec3f* point);
    void clearPassThrough();
    void setPassThrough();
    void unhide();
    void restore();
    void disappear();
    void appear();
    void setChild(s32 i, GameObject* child);
    void allocChildren(u32 count);
};
SIZE_ASSERT(GameObject, 0xD4);

#endif
