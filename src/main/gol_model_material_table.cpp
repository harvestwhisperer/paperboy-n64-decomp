#include "common.h"
#include "types/render/gol_render_device.h"
#include "types/gol_bin_parser.h"
#include "types/gol_model_material_table.h"
#include "types/gol_material.h"
#include "types/gol_text_parser.h"
#include "src/main/gol_model_material_table.h"
#include "src/main/heap_pool_global.h"
#include "src/main/pak_note_name.h"
#include "ids/tokens/gdb.h"

s32 gMaterialTableHeap = -1;

void GolModelMaterialTable::read(GolRenderDevice* ctx, GolFileParser* file) {
    u32 i;
    char nameBuf[8];
    char msgBuf[0x40];

    if (this->context) {
        this->free();
    }
    this->context = ctx;
    this->count = file->beginArray();
    Heap_PushId(gMaterialTableHeap);
    this->entries = new GolMaterial*[this->count];
    if (this->entries == NULL) {
        __assert("", 0, 0, 0);
    }
    Heap_PopId();
    for (i = 0; i < this->count; i++) {
        GolMaterial* entry;
        file->nextToken();
        strncpy(nameBuf, (char*)file->stringValue, 8);
        entry = this->context->findMaterial(nameBuf);
        this->entries[i] = entry;
        if (this->entries[i] != NULL) {
            continue;
        }
        memset(msgBuf, 0, 9);
        strncpy(msgBuf, nameBuf, 8);
        strcat(msgBuf, sMaterialAssignFailed);
        __assert("", 0, 0, 0);
    }

    if (file->nextToken() != TOKEN_CLOSE_BRACE) {
        file->parseError(TOKEN_CLOSE_BRACE);
    }
}

void GolModelMaterialTable::setHeap(s32 value) {
    gMaterialTableHeap = value;
}

void GolModelMaterialTable::setMaterial(s32 index, GolMaterial* value) {
    this->entries[index] = value;
}

void GolModelMaterialTable::setMaterialByName(s32 index, const char* name) {
    char buf[0x40];

    this->entries[index] = this->context->findMaterial(name);
    if (this->entries[index] == NULL) {
        strncpy(buf, name, 8);
        buf[7] = '\0';
        strcat(buf, sMaterialAssignFailed);
        __assert("", 0, 0, 0);
    }
}

s32 GolModelMaterialTable::findMaterial(const char* name) {
    char buf[8];

    for (u32 i = 0; i < this->count; i++) {
        GolMaterial* entry = this->entries[i];
        if (entry == NULL) {
            continue;
        }
        const char* materialName = entry->name;
        memcpy(buf, materialName, 8);
        if (strncmp(name, buf, 8) == 0) {
            return i;
        }
    }
    return -1;
}

void GolModelMaterialTable::free() {
    if (this->entries) {
        delete[] this->entries;
        this->entries = NULL;
    }
    this->context = NULL;
    this->count = 0;
}

void GolModelMaterialTable::load(GolRenderDevice* ctx, const char* path, s32 useBinaryParser) {
    GolFileParser* file;

    if (this->context) {
        this->free();
    }

    if (useBinaryParser) {
        file = new GolBinParser();
        if (file == NULL) {
            __assert("", 0, 0, 0);
        }
        file->setExtension(".gdb");
    } else {
        file = new GolMaterialTextParser();
        if (file == NULL) {
            __assert("", 0, 0, 0);
        }
    }

    file->selectDriver(path);
    file->expectToken(GDB_Material);
    this->read(ctx, file);
    file->close();

    if (file != NULL) {
        delete file;
    }
}

INCLUDE_RODATA("src/main/gol_model_material_table", sMaterialAssignFailed);

void GolModelMaterialTable::alloc(GolRenderDevice* ctx, u32 count) {
    if (this->context) {
        this->free();
    }
    this->context = ctx;
    this->count = count;
    Heap_PushId(gMaterialTableHeap);
    this->entries = new GolMaterial*[this->count];
    if (this->entries == NULL) {
        __assert("", 0, 0, 0);
    }
    Heap_PopId();
    memset(this->entries, 0, this->count * 4);
}

GolModelMaterialTable::~GolModelMaterialTable() {
    this->free();
}

GolModelMaterialTable::GolModelMaterialTable() {
    context = NULL;
    count = 0;
    entries = NULL;
}
