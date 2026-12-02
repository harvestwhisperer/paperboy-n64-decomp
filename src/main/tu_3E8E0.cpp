#include "common.h"
#include "types/audio.h"
#include "types/gol_stream.h"
#include "src/main/tu_3DE40.h"
#include "src/main/tu_3E8E0.h"
#include "src/main/tu_3EE50.h"
#include "src/main/tu_4BF70.h"
#include "src/main/tu_7FE0.h"

inline Unk_80003EC0* Unk_80003EC0::getNext() {
    return this->next;
}

inline void Unk_80003EC0::setNext(Unk_80003EC0* arg) {
    this->next = arg;
}

inline void Unk_80003EC0::setOwner(Unk_80003E38* arg) {
    this->owner = arg;
}

inline Unk_80003E38* Unk_80003EC0::getOwner() {
    return this->owner;
}

inline Unk_80003EC0::Unk_80003EC0() {
    this->owner = NULL;
    this->next = NULL;
    this->unk10 = 0;
    this->unk14 = 0;
}

inline Unk_80003EC0::~Unk_80003EC0() {
    this->vfunc2();
}

inline void Unk_80003EC0::vfunc1(const char* arg1) {
    Unk_80000AE0 sp10;
    char sp40[0x40];

    if (this->vfunc3()) {
        this->vfunc2();
    }
    strcpy(sp40, arg1);
    strcat(sp40, ".mbk");
    if (sp10.open(sp40, 0xA, 0x1000)) {
        func_800079A8("", 0, 0, 0);
    }
    this->func_8003DCE0(&sp10);
    sp10.close();
}

inline void Unk_80003EC0::vfunc2() {
    Unk_80004028* p = this->unk14;
    while (p != NULL) {
        Unk_80004028* next = p->next;
        delete p;
        p = next;
    }
    this->unk14 = NULL;
    if (this->unk10 != NULL) {
        delete[] this->unk10;
        this->unk10 = NULL;
    }
    this->unk0 = 0;
}

inline Unk_80004028* Unk_80003EC0::vfunc4(s32 arg) {
    Unk_80004028* node;
    func_8004B3BC(D_80074120);
    node = new Unk_80004028();
    func_8004B390();
    if (node == NULL) {
        func_800079A8("", 0, 0, 0);
    }
    node->owner = this;
    node->next = this->unk14;
    this->unk14 = node;
    func_8003E250(node, this->unk10 + arg * 8);
    return node;
}

inline void Unk_80003EC0::vfunc5(Unk_80004028* arg) {
    Unk_80004028* prev;
    Unk_80004028* cur;
    if (arg != NULL) {
        prev = NULL;
        cur = this->unk14;
        while (TRUE) {
            if (cur == NULL) {
                break;
            }
            if (cur == arg) {
                if (prev == NULL) {
                    this->unk14 = cur->next;
                } else {
                    prev->next = cur->next;
                }
                func_8003E830(cur);
                delete cur;
                return;
            }
            prev = cur;
            cur = cur->next;
        }
    }
}

inline s32 Unk_80003EC0::vfunc3() {
    return this->unk10 != NULL;
}

inline void Unk_80003EC0::func_8003DE90() {
    Unk_80004028* node = this->unk14;
    if (node != NULL) {
        do {
            node->vfunc3();
            node = node->next;
        } while (node != NULL);
    }
}

inline void Unk_80003EC0::func_8003DE48() {
    Unk_80004028* node = this->unk14;
    if (node != NULL) {
        do {
            node->vfunc4();
            node = node->next;
        } while (node != NULL);
    }
}

void Unk_80003EC0::func_8003DCE0(RomFile* arg1) {
    u8 sp10[0x10];
    u32 i;

    if (arg1->read(sp10, 0x10) != 0) {
        func_800079A8("", 0, 0, 0);
    }
    this->unk0 = atoi((char*)sp10);
    if (this->unk0 == 0) {
        func_800079A8("", 0, 0, 0);
    }

    func_8004B3BC(D_80074120);
    this->unk10 = new u8[this->unk0 * 8];
    func_8004B390();
    if (this->unk10 == NULL) {
        func_800079A8("", 0, 0, 0);
    }
    i = 0;
    while (i < this->unk0) {
        if (arg1->read(sp10, 0x10) != 0) {
            func_800079A8("", 0, 0, 0);
        }
        strncpy((char*)this->unk10 + i * 8, (char*)sp10, 8);
        i += 1;
    }
}

Unk_80003E38* Unk_80003EC0::vfunc6() {
    return this->owner;
}

void func_8003DE3C(s32 arg0) {
    D_80074120 = arg0;
}
