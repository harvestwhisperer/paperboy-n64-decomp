#include "common.h"
#ifdef NON_MATCHING
// Emits the vtable and the implicit destructor here, after the TU's functions.
#pragma implementation "obb_parser.h"
#endif
#include "src/seg2/obb_loader.h"
#include "types/compiled_script.h"
#include "types/object_behavior.h"
#include "types/gol_bin_parser.h"
#include "types/region.h"
#include "types/path.h"
#include "types/group_def.h"
#include "types/round_clock.h"
#include "types/behavior_state.h"
#include "types/route.h"
#include "types/effect_database.h"
#include "src/seg2/effect_database.h"
#include "src/main/name_utils.h"

INCLUDE_RODATA("src/seg2/obb_loader", D_800B27C0);

INCLUDE_RODATA("src/seg2/obb_loader", D_800B27C8);

INCLUDE_RODATA("src/seg2/obb_loader", D_800B2808);

INCLUDE_RODATA("src/seg2/obb_loader", D_800B3ED8);

#ifdef NON_MATCHING
// Reads the next token as a string (a virtual call: the parser is reached through a pointer).
static inline u8* nextString(GolFileParser* parser) {
    parser->nextToken();
    return parser->stringValue;
}

// Obb_FindKeywordName, inlined.
static inline const char* findKeywordName(s32 value, const char* name) {
    for (u32 i = 0; i < 0x21C; i++) {
        if (gObbKeywords[i].value == value) {
            s32 len = strlen(name);
            if (strncmp(name, gObbKeywords[i].name, len) == 0) {
                return gObbKeywords[i].name;
            }
        }
    }
    return NULL;
}

// Loads `<name>.OBB` into obj: variables (0x27: keyword token and initial value each), expressions
// (0x28) and trigger scripts (0x33) compiled by Obb_CompileScript, regions (0x29), effects to keep
// loaded (0x2A), timers (0x2B), groups (0x2C), paths (0x2D), behaviour states (0x2F) and motion
// state tokens (0x31). An object without variables gets VAR_ATTITUDE (0x2C) = 0x32 and
// VAR_SUBSCRIBING (0x31) = 0.
void Obb_Load(ObjectBehavior* obj, const char* name) {  // differs: register allocation, loop layout
    char path[0x18];
    u32 token;

    obj->setName(name);
    obj->makeVariableSet();
    GolBinParser parser;
    Name8_MakeFileName(path, name, "OBB");
    parser.selectDriver(path);
    GolFileParser* p = &parser;
    while ((token = parser.nextToken()) != 0) {
        switch (token) {
            case 0x29: {
                parser.expectToken(7);
                u32 count = p->readInt();
                p->expectToken(8);
                p->expectToken(5);
                Region* region = NULL;
                obj->count14 = count;
                if (count != 0) {
                    obj->allocRegions(count);
                    region = obj->unk14;
                }
                for (u32 i = 0; i < count; i++) {
                    parser.expectToken(5);
                    while ((token = parser.nextToken()) != 6) {
                        switch (token) {
                            case 0x38:
                                nextString(&parser);
                                break;
                            case 0x42:
                                region->radius = parser.readFloat();
                                break;
                            case 0x43: {
                                Vec3f pos;
                                pos.x = parser.readFloat();
                                pos.y = parser.readFloat();
                                pos.z = parser.readFloat();
                                region->setWorldPos(&pos);
                                break;
                            }
                            case 0x3D:
                                region->setAttached(0);
                                break;
                            case 0x3E:
                                region->setAttached(1);
                                break;
                        }
                    }
                    region++;
                }
                break;
            }
            case 0x2A: {
                parser.expectToken(7);
                u32 count = p->readInt();
                p->expectToken(8);
                p->expectToken(5);
                obj->unk50 = count;
                obj->unk54 = (char(*)[8]) new char[count * 8];
                EffectDatabase* db = gEffectDatabase;
                for (u32 i = 0; i < count; i++) {
                    parser.expectToken(5);
                    while ((token = p->nextToken()) != 6) {
                        if (token == 0x38) {
                            Name8_Copy(obj->unk54[i], (char*)nextString(p));
                            db->findByName(obj->unk54[i])->unk4 = 1;
                        }
                    }
                }
                break;
            }
            case 0x2B: {
                parser.expectToken(7);
                u32 count = p->readInt();
                obj->allocTimers(count);
                p->expectToken(8);
                p->expectToken(5);
                for (u32 i = 0; i < count; i++) {
                    parser.expectToken(5);
                    while ((token = parser.nextToken()) != 6) {
                        switch (token) {
                            case 0x62:
                                obj->unk28[i].time = parser.readInt() * 0x21;
                                break;
                            case 0x66:
                                obj->unk28[i].kind = parser.nextToken();
                                break;
                            case 0x63:
                                obj->unk28[i].period = parser.readInt() * 0x21;
                                break;
                            case 0x64:
                                obj->unk28[i].repeat = parser.readInt();
                                break;
                        }
                    }
                }
                break;
            }
            case 0x2C: {
                parser.expectToken(7);
                u32 count = p->readInt();
                obj->allocGroups(count);
                p->expectToken(8);
                p->expectToken(5);
                for (u32 i = 0; i < count; i++) {
                    parser.expectToken(5);
                    while ((token = parser.nextToken()) != 6) {
                        switch (token) {
                            case 0x44:
                                obj->unkC[i].unk10 = parser.readInt();
                                break;
                            case 0x38:
                                nextString(&parser);
                                break;
                            case 0x37: {
                                char groupName[8];
                                Name8_Copy(groupName, (char*)nextString(&parser));
                                obj->unkC[i].setName(groupName);
                                break;
                            }
                            case 0x36: {
                                parser.expectToken(7);
                                u32 n = parser.readInt();
                                parser.expectToken(8);
                                obj->unkC[i].alloc(n);
                                for (u32 j = 0; j < n; j++) {
                                    obj->unkC[i].data[j] = parser.readInt();
                                }
                                break;
                            }
                        }
                    }
                }
                break;
            }
            case 0x2D: {
                parser.expectToken(7);
                u32 count = p->readInt();
                p->expectToken(8);
                p->expectToken(5);
                obj->allocPaths(count);
                Path* path = obj->unk10;
                for (u32 i = 0; i < count; i++) {
                    parser.expectToken(5);
                    while ((token = parser.nextToken()) != 6) {
                        switch (token) {
                            case 0x38:
                                nextString(&parser);
                                break;
                            case 0x3D:
                                path->unk10 = 1;
                                break;
                            case 0x3E:
                                path->unk10 = 0;
                                break;
                            case 0x3F:
                                path->type = 1;
                                break;
                            case 0x40:
                                path->type = 2;
                                break;
                            case 0x41:
                                path->type = 3;
                                break;
                        }
                    }
                    path++;
                }
                break;
            }
            case 0x27: {
                parser.expectToken(7);
                u32 count = p->readInt();
                obj->allocVariables(count);
                p->expectToken(8);
                if (obj->count1C == 0) {
                    obj->unk1C = NULL;
                } else {
                    obj->unk18->alloc(count);
                }
                parser.expectToken(5);
                for (u32 i = 0; i < count; i++) {
                    token = parser.nextToken();
                    obj->unk20[i] = (s32)findKeywordName(token, "VAR_");
                    obj->unk18->setAt(token, i);
                    obj->unk1C[i] = parser.readInt();
                }
                break;
            }
            case 0x31: {
                parser.expectToken(7);
                u32 count = p->readInt();
                p->expectToken(8);
                obj->allocMotionStates(count);
                u8* states = obj->unk2C;
                p->expectToken(5);
                for (u32 i = 0; i < count; i++) {
                    *states++ = parser.nextToken();
                }
                break;
            }
            case 0x2F: {
                parser.expectToken(7);
                u32 count = p->readInt();
                obj->allocBehaviorStates(count);
                p->expectToken(8);
                p->expectToken(5);
                for (u32 i = 0; i < count; i++) {
                    p->expectToken(5);
                    p->expectToken(0x30);
                    s32 id = p->readInt();
                    p->expectToken(0x32);
                    obj->unk8[i].set(id, p->nextToken());
                    p->expectToken(6);
                }
                break;
            }
            case 0x28: {
                parser.expectToken(7);
                u32 count = p->readInt();
                obj->allocExpressions(count);
                p->expectToken(8);
                p->expectToken(5);
                for (u32 i = 0; i < count; i++) {
                    Obb_CompileScript(&obj->scriptsB[i], &parser);
                }
                break;
            }
            case 0x33: {
                parser.expectToken(7);
                u32 count = p->readInt();
                p->expectToken(8);
                obj->allocTriggerScripts(count);
                if (count == 0) {
                    obj->scriptsA = NULL;
                }
                p->expectToken(5);
                for (u32 i = 0; i < count; i++) {
                    Obb_CompileScript(&obj->scriptsA[i], &parser);
                }
                break;
            }
            case 0x2E:
            case 0x30:
            case 0x32:
                continue;
            default:
                continue;
        }
        parser.expectToken(6);
    }
    parser.close();
    if (obj->count1C == 0) {
        obj->allocVariables(2);
        obj->unk18->alloc(2);
        obj->unk20[0] = (s32) "VAR_ATTITUDE";
        obj->unk18->setAt(0x2C, 0);
        obj->unk1C[0] = 0x32;
        obj->unk20[1] = (s32) "VAR_SUBSCRIBING";
        obj->unk18->setAt(0x31, 1);
        obj->unk1C[1] = 0;
    }
}
#else
INCLUDE_ASM("src/seg2/obb_loader", Obb_Load);
#endif

// Compiles a script block `{ 0x35 size ... }` into obj's byte code: tokens 0x44/0x46 set its two
// bytes, 0x66 its token; 0x34 an opcode and an int; 0x28 an opcode, `[n]` and n operand bytes
// (0x41 an inline string, 0x66 a token, 0x3D..0x46 an int).
void Obb_CompileScript(CompiledScript* obj, GolFileParser* parser) {
    u8* code = NULL;
    u32 pos = 0;
    parser->expectToken(5);
    parser->expectToken(0x35);
    u32 size = parser->readInt();
    obj->allocCode(size);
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

#ifndef NON_MATCHING
INCLUDE_RODATA("src/seg2/obb_loader", _vt.9ObbParser);
#endif


ObbParser::ObbParser() {
    alphaIndex = gObbKeywordIndex;
    entries = gObbKeywords;
    count = 0x21C;
    readyFlag = &gObbKeywordsReady;
    prepare();
}

char* ObbParser::getExtension() {
    return D_800B3ED8;
}

// The name of the keyword with value `value` that starts with `name`, NULL if none.
const char* Obb_FindKeywordName(s32 value, const char* name) {
    for (u32 i = 0; i < 0x21C; i++) {
        if (gObbKeywords[i].value == value) {
            s32 len = strlen(name);
            if (strncmp(name, gObbKeywords[i].name, len) == 0) {
                return gObbKeywords[i].name;
            }
        }
    }
    return NULL;
}

#ifdef NON_MATCHING
// The class's implicit destructor `_._9ObbParser`, emitted with the vtable by the `#pragma
// implementation` above. differs: nothing (the vtable and destructor match, with the linker's
// junk after the vtable as a pad/ piece); parked because gen_c --check can't see an implicit
// destructor in a TU that still has stubs.
#else
INCLUDE_ASM("src/seg2/obb_loader", _._9ObbParser);
#endif
