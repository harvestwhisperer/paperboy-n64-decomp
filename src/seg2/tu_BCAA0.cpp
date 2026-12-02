#include "common.h"
#include "types/unk_800C6CA0.h"
#include "types/unk_800C87D8.h"
#include "types/unk_800B8BC8.h"
#include "src/seg2/tu_BCAA0.h"
#include "src/seg2/tu_BCFA0.h"
#include "src/seg2/tu_CA860.h"
#include "src/main/tu_DD50.h"
#include "src/main/tu_4BF90.h"

INCLUDE_RODATA("src/seg2/tu_BCAA0", D_800B8770);

void Unk_800C6CA0::func_800F46C0(const char* name) {
    func_8000D2FC(this->name, name);
}

void Unk_800C6CA0::func_800F46DC() {
    unk8 = ((Unk_800EB46C*)__builtin_new(8))->func_800EB3C8();
}

void Unk_800C6CA0::func_800F4710(u32 count) {
    this->count = count;
    if (count != 0) {
        records = new Unk_800C6CA0_Record[count];
    }
}

#ifdef NON_MATCHING
void Unk_800C6CA0::func_800F474C() {  // differs: matches; needs the atlas name of func_800EB3A4 (_._12Unk_800EB46C)
    if (unk8 != NULL) {
        unk8->func_800EB3D8();
        delete unk8;
        unk8 = NULL;
    }
    if (records != NULL) {
        delete[] records;
        records = NULL;
    }
    count = 0;
}
#else
INCLUDE_ASM("src/seg2/tu_BCAA0", func_800F474C);
#endif

Unk_800C6CA0::Unk_800C6CA0() {
    unk8 = NULL;
    records = NULL;
    count = 0;
    name[0] = '\0';
}

// Marks this description and, recursively, the ones it uses.
void Unk_800C79C0::func_800F47CC() {
    u32 i = 0;
    if (marked == 0) {
        Unk_800F537C* db = (Unk_800F537C*)D_80128710;
        marked = 1;
        for (; i < partCount; i++) {
            Unk_800C79C0* d = db->func_800F5120(parts[i]);
            d->func_800F47CC();
        }
    }
}

// The next object of the list, in turn.
Unk_800B8BC8* Unk_800C79C0::func_800F4854() {
    Unk_800B8BC8* obj = NULL;
    if (cur != NULL) {
        obj = cur;
        if (obj->next != NULL) {
            cur = obj->next;
        } else {
            cur = head;
        }
    }
    return obj;
}

void Unk_800C79C0::func_800F4880(Unk_800B8BC8* obj) {
    Unk_800B8BC8* prev = NULL;
    if (head != obj) {
        Unk_800B8BC8* p = head;
        do {
            prev = p;
            p = prev->next;
        } while (p != obj);
        prev->next = obj->next;
    } else {
        head = obj->next;
    }
    if (tail == obj) {
        tail = prev;
    }
    count--;
}

void Unk_800C79C0::func_800F48CC(Unk_800B8BC8* obj) {
    if (head == NULL) {
        head = obj;
        tail = obj;
        if (unk64 == 0xE) {
            cur = obj;
        }
    } else {
        tail->next = obj;
        tail = obj;
    }
    obj->next = NULL;
    count++;
    made++;
}

void Unk_800C79C0::func_800F491C(u8 count) {
    if (count != 0) {
        unk1C = count;
        unk18 = new s32[count];
    }
}

void Unk_800C79C0::func_800F4954(s32 count) {
    if (partCount != 0) {
        delete[] parts;
        parts = NULL;
    }
    partCount = count;
    if (count != 0) {
        parts = new char[count][0x30];
    }
}

void Unk_800C79C0::func_800F49BC(const char* s) {
    func_8000D270(unk9E, s);
}

void Unk_800C79C0::func_800F49D8(const char* s) {
    func_8000D270(unk10, s);
}

void Unk_800C79C0::func_800F49F4(const char* s) {
    func_8000D270(unk8, s);
}

// Names the description; resource names not given yet take the name.
#ifdef NON_MATCHING
void Unk_800C79C0::func_800F4A10(const char* name) {  // differs: the loop is rotated and its index strength-reduced; the ROM keeps the test at the top
    if (this->name[0] == '\0') {
        func_8000D270(this->name, name);
        for (s32 i = 0; i < 3; i++) {
            if (names[i][0][0] == '\0') {
                func_8000D2FC(names[i][0], this->name);
            }
        }
    }
}
#else
INCLUDE_ASM("src/seg2/tu_BCAA0", func_800F4A10);
#endif

void Unk_800C79C0::func_800F4A8C() {
    if (unk18 != NULL) {
        delete[] unk18;
        unk1C = 0;
    }
}

void Unk_800C79C0::func_800F4AC4() {
}

asm(".globl func_800F4ACC\n.set func_800F4ACC, _._12Unk_800C79C0\n");
Unk_800C79C0::~Unk_800C79C0() {
}

#ifdef NON_MATCHING
Unk_800C79C0::Unk_800C79C0() {  // differs: the names[] clearing loop: the ROM walks the rows up with a down-counter and each row down
    unk18 = NULL;
    unk1C = 0;
    unk20 = 0;
    unk24 = 0;
    marked = 0;
    for (s32 i = 0; i < 3; i++) {
        for (s32 j = 1; j >= 0; j--) {
            names[i][j][0] = '\0';
        }
    }
    unk80 = 1;
    unk8C = 1;
    kind = 0;
    unk60 = 0;
    unk64 = 0;
    unk68 = 0;
    unk6C = 0;
    unk70 = 0;
    unk74 = 0;
    unk78 = 0;
    unk7C = 0;
    unk7D = 0;
    unk84 = 0;
    unk88 = 0;
    unk90 = 0;
    unk94 = 0;
    count = 0;
    made = 0;
    partCount = 0;
    flags = 0;
    unk9A = 0;
    points = 0;
    head = NULL;
    tail = NULL;
    cur = NULL;
    parts = NULL;
    name[0] = '\0';
    unk8[0] = '\0';
    unk10[0] = '\0';
    unk9E[0] = '\0';
}
#else
INCLUDE_ASM("src/seg2/tu_BCAA0", func_800F4AF0);
#endif
