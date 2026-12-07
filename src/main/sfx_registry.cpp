#include "common.h"
#include "types/sfx.h"
#include "src/main/sfx_registry.h"
#include "src/main/spb_reader.h"
#include "src/main/name_utils.h"

SfxRegistry* gSfxRegistry = NULL;

void SfxRegistry::loadTable(const char* name) {
    SfxRegistry_ReadSpb(name);
}

SfxSound* SfxRegistry::findInSet(const char*, const char* name) {
    SfxSound* s;

    for (s = this->head; s != NULL; s = s->next) {
        if (Name8_ICompare(name, s->name) == 0) {
            return s;
        }
    }
    return NULL;
}

SfxSound* SfxRegistry::find(const char* name) {
    SfxSound* s;

    for (s = this->head; s != NULL; s = s->next) {
        if (Name8_ICompare(name, s->name) == 0) {
            return s;
        }
    }
    return NULL;
}

// Adds a sound named `name`; a second sound of a name becomes a variant of the first.
SfxSound* SfxRegistry::add(const char* name) {
    SfxSound* s = new SfxSound;
    SfxSound* first;

    Name8_ToBaseName(s->name, name);
    first = this->find(name);
    if (first != NULL) {
        s->variantCount = first->variantCount;
        first->variantCount++;
        s->variant = first->variant;
        first->variant = s;
    } else {
        s->next = this->head;
        this->head = s;
    }
    return s;
}

void SfxRegistry::releaseAll() {
    this->active = 0;
    while (this->head != NULL) {
        SfxSound* next;

        while (this->head->variant != NULL) {
            SfxSound* v = this->head->variant;
            this->head->variant = v->variant;
            delete v;
        }
        next = this->head->next;
        delete this->head;
        this->head = next;
    }
}

void SfxRegistry::activate() {
    this->active = 1;
}


SfxRegistry::~SfxRegistry() {
    gSfxRegistry = NULL;
}

SfxRegistry::SfxRegistry() {
    this->active = 0;
    this->head = NULL;
    gSfxRegistry = this;
}
