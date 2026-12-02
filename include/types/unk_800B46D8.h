#ifndef UNK_800B46D8_H
#define UNK_800B46D8_H

#include "common.h"
#include "types/unk_800B48A8.h"

class GolRenderDevice;
class GolModelBase;
class GolModelEntity;
class GolModelMaterialTable;
class GolBoundingVolume;
class GolBoundedEntity;
class Unk_80001820;
class Unk_80000FA0;
class Unk_800316E4;
class Unk_80003278;
class Unk_800BD150;
class GolBillboard;
class Unk_800C87D8;
struct Unk_800C79C0;
struct Unk_80025E7C_Item;

#define TRACKOBJ_MAX_RESOURCES 1500

// The track-object manager (D_801272D0): loads the resources of track objects by name, each
// once, counting its users (`refs`, `items`, indexed by the name table's value - 1), and
// makes the entities of the track object being loaded (`cur`). The `.xDB` files are binary,
// the `.xDF` ones text (`binary`). The house sets ("ssnons", "sssubs", "ssdelv": non-subscribers,
// subscribers, delivered; "generic") stay loaded for the whole track.
class Unk_800B46D8 : public Unk_800B48A8 {
  public:
    /* 0x000C */ Unk_80003278* factory;
    /* 0x0010 */ GolRenderDevice* device;
    /* 0x0014 */ s32 unk14;
    /* 0x0018 */ s32 binary;
    /* 0x001C */ Unk_800C87D8* cur;
    /* 0x0020 */ s32 count;
    /* 0x0024 */ u16 refs[TRACKOBJ_MAX_RESOURCES];
    /* 0x0BDC */ void* items[TRACKOBJ_MAX_RESOURCES];
    /* 0x234C */ void* houseMaterials[3];       // MDB
    /* 0x2358 */ void* houseTextures[3];        // TDB
    /* 0x2364 */ GolModelMaterialTable* houseTables[3];
    /* 0x2370 */ void* genericMaterials;        // MDB
    /* 0x2374 */ void* genericTextures;         // TDB

    Unk_800B46D8() asm("func_800CAB0C");
    virtual ~Unk_800B46D8();                    // func_800CAAE0

    void func_800C8830() asm("func_800C8830");
    void func_800C8BFC() asm("func_800C8BFC");
    void* func_800C8D94(const char* name) asm("func_800C8D94");
    void func_800C8EE8(const char* name, void* textures) asm("func_800C8EE8");
    Unk_800BD150* func_800C8FF8(const char* name) asm("func_800C8FF8");
    Unk_80025E7C_Item* func_800C9130(const char* name, s32* bbb) asm("func_800C9130");
    void func_800C9358(const char* name, Unk_80025E7C_Item* skeleton, s32* bbb) asm("func_800C9358");
    Unk_80000FA0* func_800C9564(const char* name, s32 fullSize) asm("func_800C9564");
    void func_800C9788(const char* name, Unk_80000FA0* anims) asm("func_800C9788");
    void* func_800C98A4(const char* name) asm("func_800C98A4");
    GolModelBase* func_800C99D8(const char* name, s32 shared) asm("func_800C99D8");
    void func_800C9B64(const char* name, s32 shared, GolModelBase* model) asm("func_800C9B64");
    void func_800C9C7C() asm("func_800C9C7C");
    GolBoundingVolume* func_800C9F54(const char* name) asm("func_800C9F54");
    GolBillboard* func_800CA08C(const char* name) asm("func_800CA08C");
    void func_800CA1B4(void* p) asm("func_800CA1B4");
    void* func_800CA1E0() asm("func_800CA1E0");
    void func_800CA204(void* p) asm("func_800CA204");
    void* func_800CA230() asm("func_800CA230");
    void func_800CA254(GolBillboard* b) asm("func_800CA254");
    void func_800CA278(GolBoundedEntity* e) asm("func_800CA278");
    GolBoundedEntity* func_800CA294() asm("func_800CA294");
    void func_800CA2DC(const char* name, GolBoundingVolume* v) asm("func_800CA2DC");
    void func_800CA3D8() asm("func_800CA3D8");
    void func_800CA3E0() asm("func_800CA3E0");
    void func_800CA40C() asm("func_800CA40C");
    void func_800CA458(GolModelEntity* e) asm("func_800CA458");
    GolModelEntity* func_800CA494(s32 fullSize) asm("func_800CA494");
    void func_800CA560(Unk_800316E4* e) asm("func_800CA560");
    Unk_800316E4* func_800CA59C() asm("func_800CA59C");
    void func_800CA604(Unk_80001820* e) asm("func_800CA604");
    Unk_80001820* func_800CA640() asm("func_800CA640");
    void func_800CA69C(GolModelMaterialTable* t) asm("func_800CA69C");
    GolModelMaterialTable* func_800CA6D4() asm("func_800CA6D4");
    void func_800CA72C(const char* name, void* p) asm("func_800CA72C");
    void func_800CA83C(const char* name, Unk_800BD150* materials) asm("func_800CA83C");
    s32 func_800CA94C(const char* name) asm("func_800CA94C");
    void func_800CA9D4(Unk_800C87D8* obj, Unk_800C79C0* desc, s32 variant, s32 part) asm("func_800CA9D4");
    Unk_800C87D8* func_800CAA20(Unk_800C79C0* desc, s32 variant, s32 part, s32 parts, s32 unk14) asm("func_800CAA20");
    void func_800CAAAC(u32 color) asm("func_800CAAAC");
    void* func_800CAB50(s32 i) asm("func_800CAB50");
    GolRenderDevice* func_800CAB64() asm("func_800CAB64");
    s32 func_800CAB70() asm("func_800CAB70");
};
SIZE_ASSERT(Unk_800B46D8, 0x2378);

#endif
