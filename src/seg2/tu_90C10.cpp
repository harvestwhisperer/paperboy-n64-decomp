#include "common.h"
#include "types/unk_800B46D8.h"
#include "types/unk_800C87D8.h"
#include "types/unk_80119048.h"
#include "types/unk_8012480C.h"
#include "types/gol_model_entity.h"
#include "types/unk_800034F8.h"
#include "types/unk_80002BC8.h"
#include "types/unk_80002C58.h"
#include "types/unk_800BCC90.h"
#include "types/unk_80001820.h"
#include "types/unk_80000FA0.h"
#include "types/scene/unk_80003140.h"
#include "types/scene/gol_billboard.h"
#include "types/gol_bounded_entity.h"
#include "types/gol_bounding_volume.h"
#include "types/gol_model_material_table.h"
#include "types/gol_stream.h"
#include "types/render/gol_render_device.h"
#include "types/game.h"
#include "types/app.h"
#include "src/main/tu_7FE0.h"
#include "src/main/tu_DD50.h"
#include "src/main/tu_43DD0.h"
#include "src/seg2/tu_90C10.h"
#include "src/seg2/tu_93B60.h"
#include "src/seg2/tu_94AA0.h"
#include "src/seg2/tu_8AB10.h"
#include "src/seg2/tu_BCAA0.h"

INCLUDE_RODATA("src/seg2/tu_90C10", D_800B4620);

// The index of the resource file `path` in refs/items (by its first 12 characters), added
// with no users when it is new.
inline s32 Unk_800B46D8::index(const char* path) {
    char key[16];
    s32 v;
    s32 i;

    key[0] = '\0';
    func_8000D620(key, path, 12);
    v = func_800CE004(key);
    i = v - 1;
    if (v == 0) {
        i = count;
        refs[i] = 0;
        items[i] = NULL;
        count++;
        func_800CE10C(key, (void*)(i + 1));
    }
    return i;
}

// The three functions stay asm together in the matching build: the first two are drafts, and
// the house set names are the first one's literals.
#ifdef NON_MATCHING
// Loads the house texture and material sets and makes their material tables.
void Unk_800B46D8::func_800C8830() {  // differs: i = 0 is scheduled before the device load
    ColorRGBA color;
    u32 i;

    binary = D_8006AB04->unk10;
    factory = D_8006AB04->unk48->unk6C;
    i = 0;
    device = (GolRenderDevice*)D_8006AB04->unk48->unk78;
    color.r = 0x38;
    color.g = 0x48;
    color.b = 0x72;
    color.a = 0;
    func_800CAAAC(color);
    vfunc2(TRACKOBJ_MAX_RESOURCES);
    char nons[8];
    char subs[8];
    char delv[8];
    char generic[8];
    Unk_800CB930* tags;
    func_8000D270(nons, "ssnons");
    func_8000D270(subs, "sssubs");
    func_8000D270(delv, "ssdelv");
    func_8000D270(generic, "generic");
    tags = D_801272F0;
    tags->func_800CB804("TrackObj");
    tags->func_800CB804("S");
    houseTextures[0] = func_800C8D94(nons);
    houseTextures[1] = func_800C8D94(subs);
    houseTextures[2] = func_800C8D94(delv);
    genericTextures = func_800C8D94(generic);
    houseMaterials[0] = func_800C8FF8(nons);
    houseMaterials[1] = func_800C8FF8(subs);
    houseMaterials[2] = func_800C8FF8(delv);
    genericMaterials = func_800C8FF8(generic);
    tags->func_800CB780();
    tags->func_800CB780();
    houseTables[0] = new GolModelMaterialTable;
    houseTables[1] = new GolModelMaterialTable;
    houseTables[2] = new GolModelMaterialTable;
    houseTables[0]->func_80021808(device, 1);
    houseTables[1]->func_80021808(device, 1);
    houseTables[2]->func_80021808(device, 1);
    for (; i < 3; i++) {
        u32 j;
        for (j = 0; j < houseMaterials[i]->count; j++) {
            GolMaterial* material = houseMaterials[i]->vfunc11(j);
            houseTables[i]->func_80021528(j, material);
        }
    }
}

// Makes the track's directory (GAMEDATA\TRACKS\<track>) the current one, then GAMEDATA.
void Unk_800B46D8::func_800C8AEC() {  // differs: &track is kept in s1 instead of rebuilt; registers
    char file[0x50];
    char dir[0x50];
    char track[8];
    char name[8];
    char unused[8];
    Unk_800CDEF0* entry = D_80127330->levels[D_8006AB10->unkE4];

    strcpy(dir, "GAMEDATA\\TRACKS\\");
    func_8000D2FC(track, entry->unkC);
    func_8000D2C0(name, track);
    strcat(dir, name);
    GolStream::setCurrentDir(dir);
    strcpy(file, name);
    strcat(file, ".WDF");
    GolStream::setCurrentDir("GAMEDATA");
}

// Releases the house sets.
void Unk_800B46D8::func_800C8BFC() {  // matches; kept with the two above
    char nons[8];
    char subs[8];
    char delv[8];
    char generic[8];

    func_8000D270(nons, "ssnons");
    func_8000D270(subs, "sssubs");
    func_8000D270(delv, "ssdelv");
    func_8000D270(generic, "generic");
    houseTables[2]->func_80021680();
    houseTables[1]->func_80021680();
    houseTables[0]->func_80021680();
    delete houseTables[2];
    delete houseTables[1];
    delete houseTables[0];
    func_800CA83C(delv, houseMaterials[2]);
    func_800CA83C(subs, houseMaterials[1]);
    func_800CA83C(nons, houseMaterials[0]);
    func_800CA83C(generic, genericMaterials);
    func_800C8EE8(delv, houseTextures[2]);
    func_800C8EE8(subs, houseTextures[1]);
    func_800C8EE8(nons, houseTextures[0]);
    func_800C8EE8(generic, genericTextures);
    device->vfunc61();
    vfunc3();
    factory = NULL;
    device = NULL;
}
#else
INCLUDE_RODATA("src/seg2/tu_90C10", D_800B4628);

INCLUDE_RODATA("src/seg2/tu_90C10", D_800B4630);

INCLUDE_RODATA("src/seg2/tu_90C10", D_800B4638);

INCLUDE_RODATA("src/seg2/tu_90C10", D_800B4640);

INCLUDE_ASM("src/seg2/tu_90C10", func_800C8830);

INCLUDE_ASM("src/seg2/tu_90C10", func_800C8AEC);

INCLUDE_ASM("src/seg2/tu_90C10", func_800C8BFC);
#endif

// The texture table `name`.TDB (.TDF), loaded by its first user; NULL without the file.
Unk_800034F8* Unk_800B46D8::func_800C8D94(const char* name) {
    char path[16];
    s32 i;

    if (binary) {
        func_8000D5CC(path, name, "TDB");
    } else {
        func_8000D5CC(path, name, "TDF");
    }
    if (GolStream::findFile(path) == 8) {
        return NULL;
    }
    i = index(path);
    if (refs[i] == 0) {
        Unk_800034F8* textures = factory->vfunc3();
        textures->vfunc8(device, path, binary);
        items[i] = textures;
    }
    refs[i]++;
    return (Unk_800034F8*)items[i];
}

void Unk_800B46D8::func_800C8EE8(const char* name, Unk_800034F8* textures) {
    char path[16];
    s32 i;

    if (textures != NULL) {
        if (binary) {
            func_8000D5CC(path, name, "TDB");
        } else {
            func_8000D5CC(path, name, "TDF");
        }
        i = index(path);
        if (--refs[i] == 0) {
            textures->vfunc3();
            factory->vfunc16(textures);
        }
    }
}

// The material set `name`.MDB (.MDF), loaded by its first user.
Unk_80002BC8* Unk_800B46D8::func_800C8FF8(const char* name) {
    char path[16];
    s32 i;

    if (binary) {
        func_8000D5CC(path, name, "MDB");
    } else {
        func_8000D5CC(path, name, "MDF");
    }
    i = index(path);
    if (refs[i] == 0) {
        Unk_80002BC8* materials = factory->vfunc4();
        materials->vfunc8(device, path, binary);
        items[i] = materials;
    }
    refs[i]++;
    return (Unk_80002BC8*)items[i];
}

// The skeleton `name`.SDB (.SDF); with `bbb`, also the data of `name`.BBB (.BBF).
Unk_800BD420* Unk_800B46D8::func_800C9130(const char* name, void** bbb) {
    char path[16];
    s32 i;

    if (bbb != NULL) {
        if (binary) {
            func_8000D5CC(path, name, "BBB");
        } else {
            func_8000D5CC(path, name, "BBF");
        }
        i = index(path);
        if (refs[i] == 0) {
            items[i] = func_800C2730(name);
        }
        refs[i]++;
        *bbb = items[i];
    }
    if (binary) {
        func_8000D5CC(path, name, "SDB");
    } else {
        func_8000D5CC(path, name, "SDF");
    }
    i = index(path);
    if (refs[i] == 0) {
        Unk_80003140* skeleton = factory->vfunc6();
        skeleton->vfunc5(path, binary);
        items[i] = skeleton;
    }
    refs[i]++;
    return (Unk_800BD420*)items[i];
}

void Unk_800B46D8::func_800C9358(const char* name, Unk_800BD420* skeleton, void** bbb) {
    char path[16];
    s32 i;

    if (binary) {
        func_8000D5CC(path, name, "SDB");
    } else {
        func_8000D5CC(path, name, "SDF");
    }
    i = index(path);
    if (--refs[i] == 0) {
        ((Unk_80003140*)skeleton)->vfunc3();
        factory->vfunc19((Unk_80003140*)skeleton);
    }
    if (*bbb != NULL) {
        if (binary) {
            func_8000D5CC(path, name, "BBB");
        } else {
            func_8000D5CC(path, name, "BBF");
        }
        i = index(path);
        if (--refs[i] == 0) {
            delete[] (u8*)*bbb;
            *bbb = NULL;
        }
    }
}

// The animation set `name`.ADB (.ADF); its parts' positions are scaled by 0.8 unless
// `fullSize`.
Unk_80000FA0* Unk_800B46D8::func_800C9564(const char* name, s32 fullSize) {
    char path[16];
    s32 i;

    if (binary) {
        func_8000D5CC(path, name, "ADB");
    } else {
        func_8000D5CC(path, name, "ADF");
    }
    i = index(path);
    if (refs[i] == 0) {
        Unk_80000FA0* anims = (Unk_80000FA0*)new u8[sizeof(Unk_80000FA0)];
        Unk_80000FA0 tmp;
        memcpy(anims, &tmp, sizeof(Unk_80000FA0));
        u32 n;
        u32 p;

        anims->vfunc6(path, binary);
        n = anims->numParts;
        if (!fullSize) {
            for (p = 0; p < n; p++) {
                Vec3f pos;
                CmbModelPartData* part = &anims->parts[p];
                part->getPos((f32*)&pos);
                pos.x *= 0.8f;
                pos.y *= 0.8f;
                pos.z *= 0.8f;
                part->setPos((f32*)&pos);
            }
        }
        items[i] = anims;
    }
    refs[i]++;
    return (Unk_80000FA0*)items[i];
}

void Unk_800B46D8::func_800C9788(const char* name, Unk_80000FA0* anims) {
    char path[16];
    s32 i;

    if (binary) {
        func_8000D5CC(path, name, "ADB");
    } else {
        func_8000D5CC(path, name, "ADF");
    }
    i = index(path);
    if (--refs[i] == 0) {
        anims->vfunc3();
        anims->~Unk_80000FA0();
        delete[] (u8*)anims;
    }
}

// The BDB (.BDF) file `name`.
Unk_800BCC90* Unk_800B46D8::func_800C98A4(const char* name) {
    char path[16];
    s32 i;

    if (binary) {
        func_8000D5CC(path, name, "BDB");
    } else {
        func_8000D5CC(path, name, "BDF");
    }
    i = index(path);
    if (refs[i] == 0) {
        Unk_800BCC90* obj = factory->vfunc7();
        obj->vfunc2(path, binary);
        items[i] = obj;
    }
    refs[i]++;
    return (Unk_800BCC90*)items[i];
}

// The model `name`.GDB (.GDF): shared through the cache, or a copy of its own.
Unk_80002C58* Unk_800B46D8::func_800C99D8(const char* name, s32 own) {
    char path[16];
    s32 i;

    if (binary) {
        func_8000D5CC(path, name, "GDB");
    } else {
        func_8000D5CC(path, name, "GDF");
    }
    if (!own) {
        i = index(path);
        if (refs[i] == 0) {
            Unk_80002C58* model = factory->vfunc5();
            model->vfunc8(device, path, binary);
            items[i] = model;
        }
        refs[i]++;
        return (Unk_80002C58*)items[i];
    } else {
        Unk_80002C58* model = factory->vfunc5();
        model->vfunc8(device, path, binary);
        return model;
    }
}

void Unk_800B46D8::func_800C9B64(const char* name, s32 own, Unk_80002C58* model) {
    char path[16];
    s32 i;

    if (binary) {
        func_8000D5CC(path, name, "GDB");
    } else {
        func_8000D5CC(path, name, "GDF");
    }
    if (!own) {
        i = index(path);
        if (--refs[i] != 0) {
            return;
        }
    }
    model->vfunc10();
    factory->vfunc18(model);
}

INCLUDE_ASM("src/seg2/tu_90C10", func_800C9C7C);

// The bounding volume `name`.BVB (.BVF).
GolBoundingVolume* Unk_800B46D8::func_800C9F54(const char* name) {
    char path[16];
    s32 i;

    if (binary) {
        func_8000D5CC(path, name, "BVB");
    } else {
        func_8000D5CC(path, name, "BVF");
    }
    i = index(path);
    if (refs[i] == 0) {
        GolBoundingVolume* volume = new GolBoundingVolume;
        volume->vfunc2(device, name, binary);
        items[i] = volume;
    }
    refs[i]++;
    return (GolBoundingVolume*)items[i];
}

INCLUDE_ASM("src/seg2/tu_90C10", func_800CA08C);

// Deletes the current object's trail (the argument is not used).
void Unk_800B46D8::func_800CA1B4(void* p) {
    delete (Unk_80119048*)cur->unk3C;
}

Unk_80119048* Unk_800B46D8::func_800CA1E0() {
    return new Unk_80119048;
}

void Unk_800B46D8::func_800CA204(void* p) {
    delete (Unk_8012480C*)cur->unk3C;
}

Unk_8012480C* Unk_800B46D8::func_800CA230() {
    return new Unk_8012480C;
}

void Unk_800B46D8::func_800CA254(GolBillboard* b) {
    delete cur->billboard;
}

void Unk_800B46D8::func_800CA278(GolBoundedEntity* e) {
    delete e;
}

GolBoundedEntity* Unk_800B46D8::func_800CA294() {
    GolBoundedEntity* e = new GolBoundedEntity;
    e->func_8011F124(cur->boundingVolume);
    return e;
}

void Unk_800B46D8::func_800CA2DC(const char* name, GolBoundingVolume* volume) {
    char path[16];
    s32 i;

    if (binary) {
        func_8000D5CC(path, name, "BVB");
    } else {
        func_8000D5CC(path, name, "BVF");
    }
    i = index(path);
    if (--refs[i] == 0 && volume != NULL) {
        delete volume;
    }
}

void Unk_800B46D8::func_800CA3D8() {
}

void Unk_800B46D8::func_800CA3E0() {
    device->vfunc60();
}

#ifdef NON_MATCHING
void Unk_800B46D8::func_800CA40C() {  // differs: device and its vtable in swapped registers
    D_8006AB10->func_80008C74();
    device->vfunc23(1);
}
#else
INCLUDE_ASM("src/seg2/tu_90C10", func_800CA40C);
#endif

#ifndef NON_MATCHING
INCLUDE_RODATA("src/seg2/tu_90C10", _vt.12Unk_800B46D8);
#endif

void Unk_800B46D8::func_800CA458(GolModelEntity* e) {
    e->vfunc22();
    delete e;
}

// A model entity of the current object's model, at 0.8 of its size unless `fullSize`.
GolModelEntity* Unk_800B46D8::func_800CA494(s32 fullSize) {
    GolModelEntity* e = new GolModelEntity;
    Vec3f size;

    e->vfunc21(cur->model, 21904.0f);
    size = cur->model->unk34;
    if (!fullSize) {
        Vec3f* v = &size;
        f32 k = 0.8f;
        v->x *= k;
        v->y *= k;
        v->z *= k;
    }
    e->func_80122314(&size);
    return e;
}

void Unk_800B46D8::func_800CA560(Unk_800316E4* e) {
    e->vfunc22();
    delete e;
}

// An entity of the current object's model with its BSP tree (BDB).
Unk_800316E4* Unk_800B46D8::func_800CA59C() {
    Unk_800316E4* e = new Unk_800316E4;
    e->vfunc25(cur->model, cur->unk30, 1e37f);
    return e;
}

void Unk_800B46D8::func_800CA604(Unk_80001820* e) {
    e->vfunc22();
    delete e;
}

Unk_80001820* Unk_800B46D8::func_800CA640() {
    Unk_80001820* e = new Unk_80001820;
    e->func_80020004(cur->model, (Unk_80003140*)cur->skeleton, cur->anims, 1e37f);
    return e;
}

void Unk_800B46D8::func_800CA69C(GolModelMaterialTable* table) {
    table->func_80021680();
    delete table;
}

GolModelMaterialTable* Unk_800B46D8::func_800CA6D4() {
    GolModelMaterialTable* table = new GolModelMaterialTable;
    table->func_80021808(device, cur->model->materialTable.count);
    return table;
}

void Unk_800B46D8::func_800CA72C(const char* name, Unk_800BCC90* obj) {
    char path[16];
    s32 i;

    if (binary) {
        func_8000D5CC(path, name, "BDB");
    } else {
        func_8000D5CC(path, name, "BDF");
    }
    i = index(path);
    if (--refs[i] == 0) {
        obj->vfunc3();
        factory->vfunc20(obj);
    }
}

void Unk_800B46D8::func_800CA83C(const char* name, Unk_80002BC8* materials) {
    char path[16];
    s32 i;

    if (binary) {
        func_8000D5CC(path, name, "MDB");
    } else {
        func_8000D5CC(path, name, "MDF");
    }
    i = index(path);
    if (--refs[i] == 0) {
        materials->vfunc3();
        factory->vfunc17(materials);
    }
}

s32 Unk_800B46D8::func_800CA94C(const char* path) {
    return index(path);
}

// Unloads a track object and deletes it.
void Unk_800B46D8::func_800CA9D4(Unk_800C87D8* obj, Unk_800C79C0* desc, u8 variant, u8 part) {
    cur = obj;
    obj->unload(desc, variant, part);
    delete obj;
}

// Makes and loads a track object (the parts in `parts`) for part `part` of variant `variant`.
Unk_800C87D8* Unk_800B46D8::func_800CAA20(Unk_800C79C0* desc, u8 variant, u8 part, s32 parts, s32 binary) {
    if (desc != NULL) {
        desc->func_800F47CC();
    }
    cur = new Unk_800C87D8;
    this->binary = binary;
    cur->load(desc, variant, part, parts);
    return cur;
}

void Unk_800B46D8::func_800CAAAC(ColorRGBA color) {
    device->vfunc8(&color);
}

Unk_800B46D8::~Unk_800B46D8() {
    D_801272D0 = NULL;
}

Unk_800B46D8::Unk_800B46D8() {
    unk14 = 0;
    count = 0;
    D_801272D0 = this;
}

GolModelMaterialTable* Unk_800B46D8::func_800CAB50(s32 i) {
    return houseTables[i];
}

GolRenderDevice* Unk_800B46D8::func_800CAB64() {
    return device;
}

s32 Unk_800B46D8::func_800CAB70() {
    return unk14;
}

Unk_800B46D8* Unk_800B46D8::func_800CAB7C() {
    return D_801272D0;
}

// The vtable's compiler name until the atlas has it.
#ifndef NON_MATCHING
#endif
