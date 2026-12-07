#include "common.h"
#include "types/n64_material_set.h"
#include "src/main/n64_material_set.h"
#include "src/main/heap_pool_global.h"
#include "src/main/pak_note_name.h"

s32 gMaterialSetHeapId = -1;

void N64MaterialSet::loadMaterial(u32 index) {
    materials[index].func_8002EB08();
}

GolMaterial* N64MaterialSet::getMaterial(u32 index) {
    return &materials[index];
}

// Sets the heap the material arrays are allocated from.
void N64MaterialSet_SetHeapId(s32 heapId) {
    gMaterialSetHeapId = heapId;
}

void N64MaterialSet::clear() {
    if (materials != NULL) {
        delete[] materials;
        materials = NULL;
    }
    GolMaterialDatabase::clear();
}

void N64MaterialSet::reloadMaterials() {
    loadMaterials();
}

void N64MaterialSet::unloadMaterials() {
    for (u32 i = 0; i < count; i++) {
        materials[i].func_8002EB00();
    }
}

void N64MaterialSet::allocMaterials() {
    Heap_PushId(gMaterialSetHeapId);
    materials = new N64Material[count];
    if (materials == NULL) {
        __assert("", NULL, 0, NULL);
    }
    Heap_PopId();
}

// The vtable _vt.14N64MaterialSet is the compiler's _vt.12Unk_80002BC8.
N64MaterialSet::~N64MaterialSet() {
    N64MaterialSet::clear();
}

N64MaterialSet::N64MaterialSet() {
    materials = NULL;
}
