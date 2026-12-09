#include "common.h"
// Emits the vtable and the implicit destructor here, after the TU's functions.
#pragma implementation "obb_parser.h"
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
#include "ids/tokens/obb.h"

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

// Loads `<name>.OBB` into obj: Variables (keyword token and initial value each), Expressions and
// TriggerScripts compiled by Obb_CompileScript, Regions, Effects to keep loaded, Timers, Groups,
// Paths, BehaviorStates and MotionStates (motion state tokens). An object without variables gets
// VAR_ATTITUDE = 50 and VAR_SUBSCRIBING = 0.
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
            case OBB_Regions: {
                parser.expectToken(TOKEN_OPEN_BRACKET);
                u32 count = p->readInt();
                p->expectToken(TOKEN_CLOSE_BRACKET);
                p->expectToken(TOKEN_OPEN_BRACE);
                Region* region = NULL;
                obj->regionCount = count;
                if (count != 0) {
                    obj->allocRegions(count);
                    region = obj->regions;
                }
                for (u32 i = 0; i < count; i++) {
                    parser.expectToken(TOKEN_OPEN_BRACE);
                    while ((token = parser.nextToken()) != TOKEN_CLOSE_BRACE) {
                        switch (token) {
                            case OBB_Name:
                                nextString(&parser);
                                break;
                            case OBB_Radius:
                                region->radius = parser.readFloat();
                                break;
                            case OBB_Position: {
                                Vec3f pos;
                                pos.x = parser.readFloat();
                                pos.y = parser.readFloat();
                                pos.z = parser.readFloat();
                                region->setWorldPos(&pos);
                                break;
                            }
                            case OBB_Global:
                                region->setAttached(0);
                                break;
                            case OBB_Local:
                                region->setAttached(1);
                                break;
                        }
                    }
                    region++;
                }
                break;
            }
            case OBB_Effects: {
                parser.expectToken(TOKEN_OPEN_BRACKET);
                u32 count = p->readInt();
                p->expectToken(TOKEN_CLOSE_BRACKET);
                p->expectToken(TOKEN_OPEN_BRACE);
                obj->effectCount = count;
                obj->effectNames = (char(*)[8]) new char[count * 8];
                EffectDatabase* db = gEffectDatabase;
                for (u32 i = 0; i < count; i++) {
                    parser.expectToken(TOKEN_OPEN_BRACE);
                    while ((token = p->nextToken()) != TOKEN_CLOSE_BRACE) {
                        if (token == OBB_Name) {
                            Name8_Copy(obj->effectNames[i], (char*)nextString(p));
                            db->findByName(obj->effectNames[i])->unk4 = 1;
                        }
                    }
                }
                break;
            }
            case OBB_Timers: {
                parser.expectToken(TOKEN_OPEN_BRACKET);
                u32 count = p->readInt();
                obj->allocTimers(count);
                p->expectToken(TOKEN_CLOSE_BRACKET);
                p->expectToken(TOKEN_OPEN_BRACE);
                for (u32 i = 0; i < count; i++) {
                    parser.expectToken(TOKEN_OPEN_BRACE);
                    while ((token = parser.nextToken()) != TOKEN_CLOSE_BRACE) {
                        switch (token) {
                            case OBB_Time:
                                obj->timers[i].time = parser.readInt() * 0x21;
                                break;
                            case OBB_EVENT:
                                obj->timers[i].kind = parser.nextToken();
                                break;
                            case OBB_LoopTime:
                                obj->timers[i].period = parser.readInt() * 0x21;
                                break;
                            case OBB_LoopCount:
                                obj->timers[i].repeat = parser.readInt();
                                break;
                        }
                    }
                }
                break;
            }
            case OBB_Groups: {
                parser.expectToken(TOKEN_OPEN_BRACKET);
                u32 count = p->readInt();
                obj->allocGroups(count);
                p->expectToken(TOKEN_CLOSE_BRACKET);
                p->expectToken(TOKEN_OPEN_BRACE);
                for (u32 i = 0; i < count; i++) {
                    parser.expectToken(TOKEN_OPEN_BRACE);
                    while ((token = parser.nextToken()) != TOKEN_CLOSE_BRACE) {
                        switch (token) {
                            case OBB_G:
                                obj->groups[i].index = parser.readInt();
                                break;
                            case OBB_Name:
                                nextString(&parser);
                                break;
                            case OBB_Class: {
                                char groupName[8];
                                Name8_Copy(groupName, (char*)nextString(&parser));
                                obj->groups[i].setName(groupName);
                                break;
                            }
                            case OBB_IDs: {
                                parser.expectToken(TOKEN_OPEN_BRACKET);
                                u32 n = parser.readInt();
                                parser.expectToken(TOKEN_CLOSE_BRACKET);
                                obj->groups[i].alloc(n);
                                for (u32 j = 0; j < n; j++) {
                                    obj->groups[i].data[j] = parser.readInt();
                                }
                                break;
                            }
                        }
                    }
                }
                break;
            }
            case OBB_Paths: {
                parser.expectToken(TOKEN_OPEN_BRACKET);
                u32 count = p->readInt();
                p->expectToken(TOKEN_CLOSE_BRACKET);
                p->expectToken(TOKEN_OPEN_BRACE);
                obj->allocPaths(count);
                Path* path = obj->paths;
                for (u32 i = 0; i < count; i++) {
                    parser.expectToken(TOKEN_OPEN_BRACE);
                    while ((token = parser.nextToken()) != TOKEN_CLOSE_BRACE) {
                        switch (token) {
                            case OBB_Name:
                                nextString(&parser);
                                break;
                            case OBB_Global:
                                path->global = 1;
                                break;
                            case OBB_Local:
                                path->global = 0;
                                break;
                            case OBB_Fixed:
                                path->type = 1;
                                break;
                            case OBB_Spline:
                                path->type = 2;
                                break;
                            case OBB_Loose:
                                path->type = 3;
                                break;
                        }
                    }
                    path++;
                }
                break;
            }
            case OBB_Variables: {
                parser.expectToken(TOKEN_OPEN_BRACKET);
                u32 count = p->readInt();
                obj->allocVariables(count);
                p->expectToken(TOKEN_CLOSE_BRACKET);
                if (obj->varCount == 0) {
                    obj->varValues = NULL;
                } else {
                    obj->varIds->alloc(count);
                }
                parser.expectToken(TOKEN_OPEN_BRACE);
                for (u32 i = 0; i < count; i++) {
                    token = parser.nextToken();
                    obj->varNames[i] = (s32)findKeywordName(token, "VAR_");
                    obj->varIds->setAt(token, i);
                    obj->varValues[i] = parser.readInt();
                }
                break;
            }
            case OBB_MotionStates: {
                parser.expectToken(TOKEN_OPEN_BRACKET);
                u32 count = p->readInt();
                p->expectToken(TOKEN_CLOSE_BRACKET);
                obj->allocMotionStates(count);
                u8* states = obj->motionStates;
                p->expectToken(TOKEN_OPEN_BRACE);
                for (u32 i = 0; i < count; i++) {
                    *states++ = parser.nextToken();
                }
                break;
            }
            case OBB_BehaviorStates: {
                parser.expectToken(TOKEN_OPEN_BRACKET);
                u32 count = p->readInt();
                obj->allocBehaviorStates(count);
                p->expectToken(TOKEN_CLOSE_BRACKET);
                p->expectToken(TOKEN_OPEN_BRACE);
                for (u32 i = 0; i < count; i++) {
                    p->expectToken(TOKEN_OPEN_BRACE);
                    p->expectToken(OBB_MotionState);
                    s32 id = p->readInt();
                    p->expectToken(OBB_AnimationState);
                    obj->behaviors[i].set(id, p->nextToken());
                    p->expectToken(TOKEN_CLOSE_BRACE);
                }
                break;
            }
            case OBB_Expressions: {
                parser.expectToken(TOKEN_OPEN_BRACKET);
                u32 count = p->readInt();
                obj->allocExpressions(count);
                p->expectToken(TOKEN_CLOSE_BRACKET);
                p->expectToken(TOKEN_OPEN_BRACE);
                for (u32 i = 0; i < count; i++) {
                    Obb_CompileScript(&obj->scriptsB[i], &parser);
                }
                break;
            }
            case OBB_TriggerScripts: {
                parser.expectToken(TOKEN_OPEN_BRACKET);
                u32 count = p->readInt();
                p->expectToken(TOKEN_CLOSE_BRACKET);
                obj->allocTriggerScripts(count);
                if (count == 0) {
                    obj->scriptsA = NULL;
                }
                p->expectToken(TOKEN_OPEN_BRACE);
                for (u32 i = 0; i < count; i++) {
                    Obb_CompileScript(&obj->scriptsA[i], &parser);
                }
                break;
            }
            case 0x2E:
            case OBB_MotionState:
            case OBB_AnimationState:
                continue;
            default:
                continue;
        }
        parser.expectToken(TOKEN_CLOSE_BRACE);
    }
    parser.close();
    if (obj->varCount == 0) {
        obj->allocVariables(2);
        obj->varIds->alloc(2);
        obj->varNames[0] = (s32) "VAR_ATTITUDE";
        obj->varIds->setAt(OBB_VAR_ATTITUDE, 0);
        obj->varValues[0] = 0x32;
        obj->varNames[1] = (s32) "VAR_SUBSCRIBING";
        obj->varIds->setAt(OBB_VAR_SUBSCRIBING, 1);
        obj->varValues[1] = 0;
    }
}
#else
INCLUDE_ASM("src/seg2/obb_loader", Obb_Load);
#endif

// Compiles a script block `{ Length size ... }` into obj's byte code: G and R set its group and
// region, EVENT its event token; Repeat emits an opcode and an int; BYTE an opcode, `[n]` and n
// operand bytes (S an inline string, EVENT a token, the tags B E V I T F G P R an int).
void Obb_CompileScript(CompiledScript* obj, GolFileParser* parser) {
    u8* code = NULL;
    u32 pos = 0;
    parser->expectToken(TOKEN_OPEN_BRACE);
    parser->expectToken(OBB_Length);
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
            case OBB_R:
                obj->region = parser->readInt();
                break;
            case OBB_G:
                obj->group = parser->readInt();
                break;
            case OBB_EVENT:
                obj->event = (u8)parser->nextToken();
                break;
            case OBB_Repeat:
                code[pos++] = token;
                code[pos++] = parser->readInt();
                break;
            case OBB_BYTE: {
                code[pos++] = token;
                parser->expectToken(TOKEN_OPEN_BRACKET);
                s32 v = parser->readInt();
                u32 n = (u8)v;
                code[pos++] = v;
                parser->expectToken(TOKEN_CLOSE_BRACKET);
                parser->expectToken(TOKEN_OPEN_BRACE);
                for (u32 i = 0; i < n; i++) {
                    token = parser->nextToken();
                    code[pos++] = token;
                    switch (token) {
                        case OBB_B:
                        case OBB_E:
                        case OBB_V:
                        case OBB_I:
                        case OBB_T:
                        case OBB_F:
                        case OBB_G:
                        case OBB_P:
                        case OBB_R:
                            code[pos++] = parser->readInt();
                            i++;
                            break;
                        case OBB_EVENT:
                            i++;
                            code[pos++] = parser->nextToken();
                            break;
                        case OBB_S: {
                            parser->nextToken();
                            u32 len = strlen((char*)str);
                            memcpy(&code[pos], str, len + 1);
                            pos += len + 1;
                            i += len + 1;
                            break;
                        }
                    }
                }
                parser->expectToken(TOKEN_CLOSE_BRACE);
                break;
            }
        }
    }
    parser->expectToken(TOKEN_CLOSE_BRACE);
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

// The class's implicit destructor `_._9ObbParser` and the vtable follow (`#pragma implementation`).
