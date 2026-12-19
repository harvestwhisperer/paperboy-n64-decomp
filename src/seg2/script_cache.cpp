#include "common.h"
#include "types/script_cache.h"
#include "src/main/name_utils.h"
#include "src/seg2/script_cache.h"

ScriptCache* gScriptCache = NULL;

ScriptCache::ScriptCache() {
    head = NULL;
    gScriptCache = this;
}

ScriptCache::~ScriptCache() {
    gScriptCache = NULL;
}

void ScriptCache::init() {
}

// The node of `name`, added if it is new.
ScriptCache_Node* ScriptCache::findOrAddNode(const char* name) {
    ScriptCache_Node* node;
    for (node = head; node != NULL; node = node->next) {
        if (Name8_ICompare(node->name, name) == 0) {
            break;
        }
    }
    if (node == NULL) {
        node = new ScriptCache_Node;
        memset(node, 0, sizeof(ScriptCache_Node));
        Name8_ToBaseName(node->name, name);
        node->next = head;
        head = node;
    }
    return node;
}

CompiledScript* ScriptCache::getTriggerScripts(const char* name, u32 count) {
    ScriptCache_Node* node = findOrAddNode(name);
    if (node->countA == 0) {
        node->countA = count;
        node->scriptsA = new CompiledScript[count];
    }
    return node->scriptsA;
}

CompiledScript* ScriptCache::getExpressions(const char* name, u32 count) {
    ScriptCache_Node* node = findOrAddNode(name);
    if (node->countB == 0) {
        node->countB = count;
        node->scriptsB = new CompiledScript[count];
    }
    return node->scriptsB;
}

void ScriptCache::freeAll() {
    while (head != NULL) {
        ScriptCache_Node* node = head;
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
