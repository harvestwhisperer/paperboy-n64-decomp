#include "common.h"
#include "types/sfx.h"
#include "src/main/tu_4E790.h"
#include "src/main/tu_4E9C0.h"
#include "src/main/tu_DD50.h"

Unk_8004DDA0* D_80076D80 = NULL;

void Unk_8004DDA0::func_8004DB90(const char* name) {
    func_8004DDC0(name);
}

Unk_8004DB70* Unk_8004DDA0::func_8004DBAC(const char*, const char* name) {
    Unk_8004DB70* s;

    for (s = this->head; s != NULL; s = s->next) {
        if (func_8000D374(name, s->name) == 0) {
            return s;
        }
    }
    return NULL;
}

Unk_8004DB70* Unk_8004DDA0::func_8004DC00(const char* name) {
    Unk_8004DB70* s;

    for (s = this->head; s != NULL; s = s->next) {
        if (func_8000D374(name, s->name) == 0) {
            return s;
        }
    }
    return NULL;
}

// Adds a sound named `name`; a second sound of a name becomes a variant of the first.
Unk_8004DB70* Unk_8004DDA0::func_8004DC54(const char* name) {
    Unk_8004DB70* s = new Unk_8004DB70;
    Unk_8004DB70* first;

    func_8000D2FC(s->name, name);
    first = this->func_8004DC00(name);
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

void Unk_8004DDA0::func_8004DCF4() {
    this->active = 0;
    while (this->head != NULL) {
        Unk_8004DB70* next;

        while (this->head->variant != NULL) {
            Unk_8004DB70* v = this->head->variant;
            this->head->variant = v->variant;
            delete v;
        }
        next = this->head->next;
        delete this->head;
        this->head = next;
    }
}

void Unk_8004DDA0::func_8004DD68() {
    this->active = 1;
}


Unk_8004DDA0::~Unk_8004DDA0() {
    D_80076D80 = NULL;
}

Unk_8004DDA0::Unk_8004DDA0() {
    this->active = 0;
    this->head = NULL;
    D_80076D80 = this;
}
