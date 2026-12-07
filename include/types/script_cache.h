#ifndef SCRIPT_CACHE_H
#define SCRIPT_CACHE_H

#include "common.h"
#include "types/compiled_script.h"

// One named entry of ScriptCache: two script arrays, made once per name and shared by every
// `.OBB` holder (ObjectBehavior) of that name.
struct ScriptCache_Node {
    /* 0x00 */ ScriptCache_Node* next;
    /* 0x04 */ char name[8];
    /* 0x0C */ CompiledScript* scriptsA;
    /* 0x10 */ CompiledScript* scriptsB;
    /* 0x14 */ u16 countA;
    /* 0x16 */ u16 countB;
};
SIZE_ASSERT(ScriptCache_Node, 0x18);

// script_cache: the script cache, a list of named nodes; its one instance is gScriptCache (made by
// the game session, GameSession::create).
class ScriptCache {
  public:
    /* 0x0 */ ScriptCache_Node* head;

    ScriptCache();
    ~ScriptCache();

    void freeAll();
    CompiledScript* getExpressions(const char* name, u32 count);
    CompiledScript* getTriggerScripts(const char* name, u32 count);
    ScriptCache_Node* findOrAddNode(const char* name);
    void init();
};

#endif
