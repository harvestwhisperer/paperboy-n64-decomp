#ifndef OBJECT_RECORD_H
#define OBJECT_RECORD_H

#include "common.h"
#include "types/vector.h"

class GameObject;
class Path;
class Region;
class GroupDef;
struct ObjectDesc;
struct ObjectRecord_Props;

// ObjectRecord::useFlags (GameObject::useFlags) bits: when the object takes part in the round.
#define USE_SUBSCRIBER_1 0x1        // at a subscriber's house (House::isShownOnDay)
#define USE_SUBSCRIBER_2 0x2
#define USE_SUBSCRIBER_4 0x4
#define USE_OTHER_10 0x10           // at another house
#define USE_OTHER_20 0x20
#define USE_DIFFICULTY_0 0x100
#define USE_DIFFICULTY_1 0x200
#define USE_DIFFICULTY_2 0x400
#define USE_MORE_SUBSCRIBERS 0x1000  // with more than useSubscribers subscribers
#define USE_FEWER_SUBSCRIBERS 0x2000 // with fewer
#define USE_4000 0x4000              // never tested alone
#define USE_ALWAYS 0x777             // the default: every house and difficulty

// object_record: a record of the object list, what a game object (GameObject) is made from
// (GameObject::initFromRecord): its description and variant, its place, flags, the arrays it
// copies and a properties block of a type-dependent size. Once the object exists (`instanced`),
// the arrays and the place are the object's.
class ObjectRecord {
  public:
    /* 0x00 */ GameObject* obj;
    /* 0x04 */ ObjectDesc* desc;
    /* 0x08 */ u8 variant;
    /* 0x09 */ u8 id;
    /* 0x0A */ u16 unkA;
    /* 0x0C */ u16 unkC;
    /* 0x0E */ u16 unkE;
    /* 0x10 */ char name[12];
    /* 0x1C */ Vec3f pos;
    /* 0x28 */ Vec3f dir;
    /* 0x34 */ Vec3f up;
    /* 0x40 */ f32 scale;
    /* 0x44 */ s32 unk44;
    /* 0x48 */ u16 useFlags;
    /* 0x4A */ u8 useSubscribers;
    /* 0x4B */ u8 unk4B;
    /* 0x4C */ u8 poseAnim;
    /* 0x4D */ u8 poseTime;
    /* 0x4E */ char script[10];
    /* 0x58 */ u32 flags;          // GAMEOBJ_* for the object
    /* 0x5C */ u8 numItems;
    /* 0x5D */ u8 numSpheres;
    /* 0x5E */ u8 numBlobs;
    /* 0x5F */ u8 numValues;
    /* 0x60 */ Path* items;
    /* 0x64 */ Region* spheres;
    /* 0x68 */ GroupDef* blobs;
    /* 0x6C */ s32* values;
    /* 0x70 */ s32 masks[4];
    /* 0x80 */ s32 type;           // the properties block's type (1-7)
    /* 0x84 */ ObjectRecord_Props* props;
    /* 0x88 */ u16 propsSize;
    /* 0x8A */ u16 index;          // its slot in ObjectRecordList (gObjectRecordList)
    /* 0x8C */ s32 instanced;      // obj exists

    s32* getValues();
    GroupDef* getGroupDefs();
    Region* getSpheres();
    Path* getItems();
    void getPos(Vec3f* out);
    void setPos(Vec3f* v);
    void setDir(Vec3f* v);
    void setUp(Vec3f* v);
    void getOrientation(Vec3f* dir, Vec3f* up);
    void setOrientation(Vec3f* dir, Vec3f* up);
    u32 func_800F153C() asm("func_800F153C");
    void func_800F1548(s32 on) asm("func_800F1548");
    u32 isCoinDropped();
    void setCoinDropped(s32 on);
    u32 hasCoin();
    void setCoin(s32 on);
    u8 getValueCount();
    void allocValues(u8 count);
    u8 getGroupDefCount();
    void allocGroupDefs(u8 count);
    u8 getSphereCount();
    void allocSpheres(u8 count);
    u8 getItemCount();
    void allocItems(u8 count);
    void setScript(const char* s);
    void setId(s32 v);
    void setVariantOnce(u8 v);
    void setName(const char* s);
    void setValue(s32 i, s8 v);
    s32 getValue(s32 i);
    s32 isCommandItem();
    void freeArrays();
    void makeProps(s32 type);
    ~ObjectRecord();
    ObjectRecord();
};
SIZE_ASSERT(ObjectRecord, 0x90);

// Raised while the level reader sets an object's up vector or direction.
extern s32 gObjectAxisDepth;

#endif
