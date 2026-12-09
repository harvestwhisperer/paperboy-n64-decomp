#include "common.h"
#include "types/script_cache.h"
#include "src/main/name_utils.h"
#include "src/seg2/script_cache.h"

// Walks the byte code's entries ([?][count][?][size][size bytes]) until `index` falls inside
// one; returns the entry's third byte and its size in `out`.
u8* CompiledScript::findEntry(s32 index, s32* out) {
    u8* p = code;
    u8 n = p[1];
    u8 len;
    while (index >= n) {
        p += 3;
        len = *p;
        p++;
        p += len;
        n += p[1];
    }
    p += 2;
    *out = p[1];
    return p;
}

u8* CompiledScript::getCode(s32* out) {
    *out = code[1];
    return code;
}

CompiledScript::~CompiledScript() {
}

CompiledScript::CompiledScript() {
    event = 0;
    group = 0xFF;
    region = 0xFF;
    code = NULL;
    size = 0;
}

void CompiledScript::freeCode() {
    event = 0;
    if (size != 0) {
        if (code != NULL) {
            delete[] code;
        }
        code = NULL;
        size = 0;
    }
}

void CompiledScript::allocCode(u32 size) {
    if (code != NULL) {
        delete[] code;
        code = NULL;
    }
    event = 0x27;
    this->size = size;
    if (size != 0) {
        code = new u8[size];
    }
}

#ifdef NON_MATCHING
void ScriptCache::freeAll() {  // differs: head loaded into a0 first; calls _._14CompiledScript (_._14CompiledScript)
    ScriptCache_Node* node;
    while ((node = head) != NULL) {
        head = node->next;
        if (node->scriptsA != NULL) {
            for (u32 i = 0; i < node->countA; i++) {
                node->scriptsA[i].freeCode();
            }
            delete[] node->scriptsA;
        }
        if (node->scriptsB != NULL) {
            for (u32 i = 0; i < node->countB; i++) {
                node->scriptsB[i].freeCode();
            }
            delete[] node->scriptsB;
        }
        delete node;
    }
}
#else
INCLUDE_ASM("src/seg2/script_cache", freeAll__11ScriptCache);
#endif

static inline ScriptCache_Node* findOrAdd(ScriptCache* lib, const char* name) {
    ScriptCache_Node* node;
    for (node = lib->head; node != NULL; node = node->next) {
        if (Name8_ICompare(node->name, name) == 0) {
            break;
        }
    }
    if (node == NULL) {
        node = new ScriptCache_Node;
        memset(node, 0, sizeof(ScriptCache_Node));
        Name8_ToBaseName(node->name, name);
        node->next = lib->head;
        lib->head = node;
    }
    return node;
}

CompiledScript* ScriptCache::getExpressions(const char* name, u32 count) {
    ScriptCache_Node* node = findOrAdd(this, name);
    if (node->countB == 0) {
        node->countB = count;
        node->scriptsB = new CompiledScript[count];
    }
    return node->scriptsB;
}

CompiledScript* ScriptCache::getTriggerScripts(const char* name, u32 count) {
    ScriptCache_Node* node = findOrAdd(this, name);
    if (node->countA == 0) {
        node->countA = count;
        node->scriptsA = new CompiledScript[count];
    }
    return node->scriptsA;
}

ScriptCache_Node* ScriptCache::findOrAddNode(const char* name) {
    return findOrAdd(this, name);
}

void ScriptCache::init() {
}

ScriptCache::~ScriptCache() {
    gScriptCache = NULL;
}

ScriptCache::ScriptCache() {
    head = NULL;
    gScriptCache = this;
}
