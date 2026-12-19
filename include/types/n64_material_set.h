#ifndef N64_MATERIAL_SET_H
#define N64_MATERIAL_SET_H

#include "common.h"
#include "types/gol_material.h"
#include "types/gol_name_table.h"

class GolRenderDevice;

// A material of a material set: GolMaterial with a loaded flag (flags bit 0). Known only from
// the local vtable copy D_80002C28 (n64_material_set); its methods are in n64_material.
struct N64Material : GolMaterial {
    void func_8002EB00() asm("func_8002EB00"); // unloads (empty)
    void func_8002EB08() asm("func_8002EB08"); // loads: unloads first if loaded
};
SIZE_ASSERT(N64Material, 0x24);

// What a material set copies its materials' settings from (GolMaterialDatabase::createFromSource): known only
// through that pointer; slot 1 fills in material `index`'s settings.
class MaterialSource {
  public:
    virtual void getSettings(u32 index, GolMaterialSettings* out) = 0;
};

// seg2 (gol_material_database): the base of a material set, a resource on the render device's list 0
// (device at 0xC, next at 0x10). vfunc8 reads a material database
// (".mdb", text or binary), vfunc9 copies the settings from a source, vfunc10 makes `count`
// default materials; loadMaterials loads every material not loaded yet.
struct GolMaterialDatabase : GolNameTable {
    /* 0x0C */ GolRenderDevice* device;
    /* 0x10 */ GolMaterialDatabase* next;
    /* 0x14 */ MaterialSource* source;
    /* 0x18 */ u32 count;

    GolMaterialDatabase();
    virtual ~GolMaterialDatabase();                                // _._19GolMaterialDatabase
    void clear();                     // unregisters from the device
    virtual void unloadMaterials();
    virtual void reloadMaterials();
    virtual void allocMaterials() = 0;                              // allocates the items
    virtual void loadMaterial(u32 index) = 0;                     // loads item i
    virtual void load(GolRenderDevice* dev, const char* path, s32 binary);
    virtual void createFromSource(GolRenderDevice* dev, MaterialSource* source, u32 count);
    virtual void createDefault(GolRenderDevice* dev, u32 count);
    virtual GolMaterial* getMaterial(u32 index) = 0;            // item i

    void loadMaterials();
    s32 hasDevice();
    GolMaterial* findMaterial(const char* name);
    u32 getCount();
    GolMaterialDatabase* getNext();
    void setNext(GolMaterialDatabase* next);
};
SIZE_ASSERT(GolMaterialDatabase, 0x1C);

inline void GolMaterialDatabase::setNext(GolMaterialDatabase* n) {
    next = n;
}

inline GolMaterialDatabase* GolMaterialDatabase::getNext() {
    return next;
}

inline u32 GolMaterialDatabase::getCount() {
    return count;
}

inline GolMaterial* GolMaterialDatabase::findMaterial(const char* name) {
    if (entries == NULL) {
        return NULL;
    }
    return (GolMaterial*)findByName(name);
}

inline s32 GolMaterialDatabase::hasDevice() {
    return device != NULL;
}

// A set of `count` materials.
struct N64MaterialSet : GolMaterialDatabase {
    /* 0x1C */ N64Material* materials;

    N64MaterialSet();
    void clear();               // releases the materials (key function)
    ~N64MaterialSet();
    void unloadMaterials();               // unloads every material
    void reloadMaterials();
    void allocMaterials();
    void loadMaterial(u32 index);
    GolMaterial* getMaterial(u32 index);
};
SIZE_ASSERT(N64MaterialSet, 0x20);

#endif
