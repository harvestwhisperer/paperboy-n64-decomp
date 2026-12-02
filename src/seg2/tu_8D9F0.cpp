#include "common.h"
#include "src/seg2/tu_8D9F0.h"
#include "types/unk_800EAEE4.h"

INCLUDE_RODATA("src/seg2/tu_8D9F0", D_800B27C0);

INCLUDE_RODATA("src/seg2/tu_8D9F0", D_800B27C8);

INCLUDE_RODATA("src/seg2/tu_8D9F0", D_800B2808);

INCLUDE_RODATA("src/seg2/tu_8D9F0", D_800B3ED8);

INCLUDE_ASM("src/seg2/tu_8D9F0", func_800C5610);

// Compiles a script block `{ 0x35 size ... }` into obj's byte code: tokens 0x44/0x46 set its two
// bytes, 0x66 its token; 0x34 an opcode and an int; 0x28 an opcode, `[n]` and n operand bytes
// (0x41 an inline string, 0x66 a token, 0x3D..0x46 an int).
void func_800C6058(Unk_800EAEE4* obj, GolFileParser* parser) {
    u8* code = NULL;
    u32 pos = 0;
    parser->expectToken(5);
    parser->expectToken(0x35);
    u32 size = parser->readInt();
    obj->func_800EAEE4(size);
    u8* str = parser->stringValue;
    if (size != 0) {
        code = obj->code;
    }
    u32 token;
    while (pos < size) {
        token = parser->nextToken();
        switch (token) {
            case 0x46:
                obj->unk5 = parser->readInt();
                break;
            case 0x44:
                obj->unk4 = parser->readInt();
                break;
            case 0x66:
                obj->unk0 = (u8)parser->nextToken();
                break;
            case 0x34:
                code[pos++] = token;
                code[pos++] = parser->readInt();
                break;
            case 0x28: {
                code[pos++] = token;
                parser->expectToken(7);
                s32 v = parser->readInt();
                u32 n = (u8)v;
                code[pos++] = v;
                parser->expectToken(8);
                parser->expectToken(5);
                for (u32 i = 0; i < n; i++) {
                    token = parser->nextToken();
                    code[pos++] = token;
                    switch (token) {
                        case 0x3D:
                        case 0x3E:
                        case 0x3F:
                        case 0x40:
                        case 0x42:
                        case 0x43:
                        case 0x44:
                        case 0x45:
                        case 0x46:
                            code[pos++] = parser->readInt();
                            i++;
                            break;
                        case 0x66:
                            i++;
                            code[pos++] = parser->nextToken();
                            break;
                        case 0x41: {
                            parser->nextToken();
                            u32 len = strlen((char*)str);
                            memcpy(&code[pos], str, len + 1);
                            pos += len + 1;
                            i += len + 1;
                            break;
                        }
                    }
                }
                parser->expectToken(6);
                break;
            }
        }
    }
    parser->expectToken(6);
}

void* func_800C6318(void* p) {
    return p;
}

void* func_800C6320(void* p) {
    return p;
}

void* func_800C6328(void* p) {
    return p;
}

void* func_800C6330(void* p) {
    return p;
}

void* func_800C6338(void* p) {
    return p;
}

INCLUDE_RODATA("src/seg2/tu_8D9F0", D_800B4028);

// The compiler's name for the vtable until the atlas has it.
asm(".globl _vt.12Unk_800B4028\n.set _vt.12Unk_800B4028, D_800B4028");

Unk_800B4028::Unk_800B4028() {
    alphaIndex = D_80127244;
    entries = D_801258F4;
    count = 0x21C;
    readyFlag = &D_801258F0;
    prepare();
}

char* Unk_800B4028::getExtension() {
    return D_800B3ED8;
}

// The name of the keyword with value `value` that starts with `name`, NULL if none.
const char* func_800C63B4(s32 value, const char* name) {
    for (u32 i = 0; i < 0x21C; i++) {
        if (D_801258F4[i].value == value) {
            s32 len = strlen(name);
            if (strncmp(name, D_801258F4[i].name, len) == 0) {
                return D_801258F4[i].name;
            }
        }
    }
    return NULL;
}

// The class's implicit destructor (emitted with the vtable, which stays asm).
INCLUDE_ASM("src/seg2/tu_8D9F0", func_800C6448);
