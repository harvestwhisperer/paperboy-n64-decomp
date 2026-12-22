#ifndef GAME_OBJECT_H
#define GAME_OBJECT_H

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
#define GAMEOBJ_REMOVED 0x2        // taken out of the world (GameObject::remove)
#define GAMEOBJ_AWAKE 0x4          // near the player (ScriptedObject::activate, deactivate)
#define GAMEOBJ_ALWAYS_ACTIVE 0x8  // runs although not awake (VAR_ALWAYSACTIVE)
#define GAMEOBJ_FROZEN 0x10        // slowed down (freeze)
#define GAMEOBJ_INSTANCED 0x20     // made from a record (ObjectRecord) of the object list
#define GAMEOBJ_INSTANCED_SHIFT 5  // where the code shifts the flag down instead of masking it
#define GAMEOBJ_MOVABLE 0x40       // pushed out of what it hits (ObjectDesc::movable)
#define GAMEOBJ_PASS_THROUGH 0x80  // out of the collision grid (setPassThrough)
#define GAMEOBJ_COLLIDE 0x100      // a CollideObject
#define GAMEOBJ_PLAYER 0x200       // the player
#define GAMEOBJ_HOUSE 0x400        // a HouseObject
#define GAMEOBJ_COIN 0x800         // drops a coin ("GIcoin") once (dropCoin)
#define GAMEOBJ_COIN_DROPPED 0x1000
#define GAMEOBJ_2000 0x2000
#define GAMEOBJ_VARIANT_SET 0x4000 // of a record: its variant is set (ObjectRecord::setVariantOnce)
#define GAMEOBJ_HIDDEN 0x8000      // GameObject::hide
#define GAMEOBJ_PAPER 0x10000      // a thrown paper ("gopapr")
#define GAMEOBJ_SCORED 0x20000     // has given its points (addScore)

// GameObject::flags by bit (the accessors read these).
struct GameObjectFlags {
    u32 pad18 : 14;
    u32 scored : 1;
    u32 paper : 1;
    u32 hidden : 1;
    u32 variantSet : 1;
    u32 bit13 : 1;
    u32 coinDropped : 1;
    u32 coin : 1;
    u32 houseObject : 1;
    u32 player : 1;
    u32 collideObject : 1;
    u32 passThrough : 1;
    u32 movable : 1;
    u32 instanced : 1;
    u32 frozen : 1;
    u32 alwaysActive : 1;
    u32 awake : 1;
    u32 removed : 1;
    u32 active : 1;
};
SIZE_ASSERT(GameObjectFlags, 0x4);
#define GAMEOBJ_BITS(obj) ((GameObjectFlags*)&(obj)->flags)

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
    /* 0x64 */ u8 recordId;                 // the record's unk9
    /* 0x65 */ u8 propsType;                 // the record's properties type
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
    /* 0xCC */ u16 useFlags;                // the record's useFlags
    /* 0xCE */ u8 useSubscribers;                 // the record's useSubscribers
    /* 0xD0 */ s32 retired;                // set by retire: stops the object (isRunning)

    GameObject();

    // Slots 22-56, after MessageEntity's onMessage and destructor; the inline ones are defined
    // after the class, the others in game_object.
    virtual void openSounds();                     // opens the sound bank
    virtual void setWorldObject(WorldObject* obj);    // sets the world object
    virtual void release();                     // releases everything
    virtual void init();
    GameObject* getParent();
    void setParent(GameObject* p);
    void GameObject_SetNext(GameObject* obj);
    GameObject* GameObject_GetNext();
    WorldObject* getWorldObject();
    u32 isInstanced();
    u32 isPlayerObject();
    u32 isCollideObject();
    u32 isHouseObject();
    u32 isPaper();
    void setPaper();
    u32 isScored();
    void setScored();
    void setCoin(s32 on);
    u32 hasCoin();
    void setCoinDropped(s32 on);
    u32 isCoinDropped();
    void func_800FA910(s32 on);
    u32 func_800FA900();
    Path* getPaths();
    Region* getRegions();
    GroupDef* getGroupDefs();
    s32* getValues();
    ObjectRecord_Props* getProps();
    s32 hasProps();
    ObjectDesc* getDesc();
    CollisionGridLink* getLink();
    void copyPosition(Vec3f* out);
    virtual void advance(s32 steps);            // advances the effects
    virtual s32 render();                      // draws
    virtual void startObject();                     // starts: coin check, sounds
    virtual s32 getMass();                      // the description's mass
    virtual void getOrientation(Vec3f* dir, Vec3f* up); // orientation
    virtual void turnTo(Vec3f* dir, Vec3f* up); // sets the orientation
    virtual void moveTo(Vec3f* pos, s32 arg);  // sets the position
    virtual void getMotion(Vec3f* v, f32* f);
    virtual void setMotion(Vec3f* v, f32 f);
    virtual void shoot(Vec3f* axes, Vec3f* local, const char* name); // attaches a new object
    virtual void nextAnim();
    virtual void prevAnim();
    u32 isPassThrough();
    u32 GameObject_IsActive();
    u32 isRemoved();
    u32 isHidden();
    s32 isRetired();
    s32 isRunning();
    u32 isAlwaysActive();
    void setAlwaysActive();
    void clearAlwaysActive();
    u32 isFrozen();
    virtual void remove();                     // removes it from the world
    virtual void hide();                     // hides it
    virtual void retire();
    virtual void freeze(s32 arg, f32 value);
    virtual void unfreeze();
    u32 isMovable();
    void setMovable();
    void clearMovable();
    u8 getRecordId();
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
    u32 tiltsToGround();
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
    void func_800F9EE4(ObjectRecord* rec) asm("func_800F9EE4");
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

// The inline members, in declaration order: game_object holds their out-of-line copies, with the vtable.
inline void GameObject::init() {

}

inline GameObject* GameObject::getParent() {
    return parent;
}

inline void GameObject::setParent(GameObject* p) {
    parent = p;
}

inline void GameObject::GameObject_SetNext(GameObject* obj) {
    next = obj;
}

inline GameObject* GameObject::GameObject_GetNext() {
    return next;
}

inline WorldObject* GameObject::getWorldObject() {
    return obj;
}

inline u32 GameObject::isInstanced() {
    return GAMEOBJ_BITS(this)->instanced;
}

inline u32 GameObject::isPlayerObject() {
    return GAMEOBJ_BITS(this)->player;
}

inline u32 GameObject::isCollideObject() {
    return GAMEOBJ_BITS(this)->collideObject;
}

inline u32 GameObject::isHouseObject() {
    return GAMEOBJ_BITS(this)->houseObject;
}

inline u32 GameObject::isPaper() {
    return GAMEOBJ_BITS(this)->paper;
}

inline void GameObject::setPaper() {
    flags |= GAMEOBJ_PAPER;
}

inline u32 GameObject::isScored() {
    return GAMEOBJ_BITS(this)->scored;
}

inline void GameObject::setScored() {
    flags |= GAMEOBJ_SCORED;
}

inline void GameObject::setCoin(s32 on) {
    if (on) {
        flags |= GAMEOBJ_COIN;
    } else {
        flags &= ~GAMEOBJ_COIN;
    }
}

inline u32 GameObject::hasCoin() {
    return GAMEOBJ_BITS(this)->coin;
}

inline void GameObject::setCoinDropped(s32 on) {
    if (on) {
        flags |= GAMEOBJ_COIN_DROPPED;
    } else {
        flags &= ~GAMEOBJ_COIN_DROPPED;
    }
}

inline u32 GameObject::isCoinDropped() {
    return GAMEOBJ_BITS(this)->coinDropped;
}

inline void GameObject::func_800FA910(s32 on) {
    if (on) {
        flags |= GAMEOBJ_2000;
    } else {
        flags &= ~GAMEOBJ_2000;
    }
}

inline u32 GameObject::func_800FA900() {
    return GAMEOBJ_BITS(this)->bit13;
}

inline Path* GameObject::getPaths() {
    return items;
}

inline Region* GameObject::getRegions() {
    return spheres;
}

inline GroupDef* GameObject::getGroupDefs() {
    return blobs;
}

inline s32* GameObject::getValues() {
    return values;
}

inline ObjectRecord_Props* GameObject::getProps() {
    return props;
}

inline s32 GameObject::hasProps() {
    return props != NULL;
}

inline ObjectDesc* GameObject::getDesc() {
    return desc;
}

inline CollisionGridLink* GameObject::getLink() {
    return &link;
}

inline void GameObject::copyPosition(Vec3f* out) {
    *out = pos;
}

inline void GameObject::nextAnim() {

}

inline void GameObject::prevAnim() {

}

inline u32 GameObject::isPassThrough() {
    return GAMEOBJ_BITS(this)->passThrough;
}

inline u32 GameObject::GameObject_IsActive() {
    return flags & GAMEOBJ_ACTIVE;
}

inline u32 GameObject::isRemoved() {
    return GAMEOBJ_BITS(this)->removed;
}

inline u32 GameObject::isHidden() {
    return GAMEOBJ_BITS(this)->hidden;
}

inline s32 GameObject::isRetired() {
    return retired;
}

inline s32 GameObject::isRunning() {
    s32 on;

    if (flags & (GAMEOBJ_AWAKE | GAMEOBJ_ALWAYS_ACTIVE)) {
        on = retired == 0;
    } else {
        on = 0;
    }
    return on;
}

inline u32 GameObject::isAlwaysActive() {
    return GAMEOBJ_BITS(this)->alwaysActive;
}

inline void GameObject::setAlwaysActive() {
    flags |= GAMEOBJ_ALWAYS_ACTIVE;
}

inline void GameObject::clearAlwaysActive() {
    flags &= ~GAMEOBJ_ALWAYS_ACTIVE;
}

inline u32 GameObject::isFrozen() {
    return GAMEOBJ_BITS(this)->frozen;
}

inline void GameObject::freeze(s32 arg, f32 value) {
    flags |= GAMEOBJ_FROZEN;
}

inline void GameObject::unfreeze() {
    flags &= ~GAMEOBJ_FROZEN;
}

inline u32 GameObject::isMovable() {
    return GAMEOBJ_BITS(this)->movable;
}

inline void GameObject::setMovable() {
    flags |= GAMEOBJ_MOVABLE;
}

inline void GameObject::clearMovable() {
    flags &= ~GAMEOBJ_MOVABLE;
}

inline u8 GameObject::getRecordId() {
    return recordId;
}

#endif
