#include "common.h"
#include "src/seg2/tu_93D30.h"

s32 D_80127300 = 0;
Unk_800CBF94* D_80127304 = NULL;

// Hands msg to msg.a, then to the listeners of msg.a's slot and of its type that wait for key
// msg.c.
static inline void Unk_800CBF94_send(Unk_800CBF94* self, Unk_800CB950& msg) {
    msg.a->vfunc20(msg);
    s32 slot = msg.a->unk34;
    s32 type;
    if (slot == -1) {
        type = -1;
    } else {
        type = self->slots[slot].type;
    }
    if (slot != -1) {
        for (Unk_800CBF94_Node* n = self->slots[slot].listeners; n != NULL; n = n->next) {
            if (n->key == msg.c) {
                n->obj->vfunc20(msg);
            }
        }
    }
    if (type != -1) {
        for (Unk_800CBF94_Node* n = self->typeListeners[type]; n != NULL; n = n->next) {
            if (n->key == msg.c) {
                n->obj->vfunc20(msg);
            }
        }
    }
}

// Sends msg to its first object's side (flags & 1), then, from the other's point of view (a and
// b swapped), to the second's (flags & 2).
void Unk_800CBF94::func_800CB950(Unk_800CB950 msg, s32 flags) {
    if (msg.a != NULL && (flags & 1)) {
        Unk_800CBF94_send(this, msg);
    }
    Unk_800B4700* tmp = msg.b;
    msg.b = msg.a;
    msg.a = tmp;
    if (msg.a != NULL && (flags & 2)) {
        Unk_800CBF94_send(this, msg);
    }
}

void Unk_800CBF94::func_800CBC8C(Unk_800B4700* obj, s32 type, s32 key) {
    Unk_800CBF94_Node* n = new Unk_800CBF94_Node;
    n->obj = obj;
    n->key = key;
    n->next = typeListeners[type];
    typeListeners[type] = n;
}

void Unk_800CBF94::func_800CBD00(Unk_800B4700* obj, s32 slot, s32 key) {
    Unk_800CBF94_Node* n = new Unk_800CBF94_Node;
    n->obj = obj;
    n->key = key;
    n->next = slots[slot].listeners;
    slots[slot].listeners = n;
}

void Unk_800CBF94::func_800CBD7C(Unk_800B4700* obj, s32 type) {
    s32 i = D_80127300;
    slots[i].obj = obj;
    D_80127300 = i + 1;
    slots[i].type = type;
    obj->unk34 = i;
}

void Unk_800CBF94::func_800CBDB8() {
    s32 i;
    Unk_800CBF94_Node* n;
    Unk_800CBF94_Node* dead;
    for (i = 0; i < typeCount; i++) {
        n = typeListeners[i];
        while (n != NULL) {
            dead = n;
            n = n->next;
            delete dead;
        }
    }
    delete[] typeListeners;
    for (i = 0; i < slotCount; i++) {
        n = slots[i].listeners;
        while (n != NULL) {
            dead = n;
            n = n->next;
            delete dead;
        }
    }
    delete[] slots;
}

void Unk_800CBF94::func_800CBEB0(s32 typeCount, s32 slotCount) {
    this->typeCount = typeCount;
    this->slotCount = slotCount;
    typeListeners = new Unk_800CBF94_Node*[this->typeCount];
    slots = new Unk_800CBF94_Slot[this->slotCount];
    s32 i;
    for (i = 0; i < typeCount; i++) {
        typeListeners[i] = NULL;
    }
    for (i = 0; i < slotCount; i++) {
        slots[i].listeners = NULL;
    }
}

Unk_800CBF94::~Unk_800CBF94() {
    D_80127304 = NULL;
}

Unk_800CBF94::Unk_800CBF94() {
    D_80127304 = this;
}

// The atlas name of the destructor until the atlas has the compiler's.
asm(".globl func_800CBF68\n.set func_800CBF68, _._12Unk_800CBF94");
