#ifndef SRC_SEG2_OBB_LOADER_H
#define SRC_SEG2_OBB_LOADER_H

#include "common.h"
#include "types/obb_parser.h"

extern "C" {
// The keyword parser's tables: first-letter index, ready flag, the 0x21C keywords.
extern u32 gObbKeywordIndex[];
extern s32 gObbKeywordsReady;
extern GolKeywordParser_Entry gObbKeywords[0x21C];
// ".OBB" (asm: it lies after the TU's string tables).
extern char D_800B3ED8[];

void* func_800C6318(void* p);
void* func_800C6320(void* p);
void* func_800C6328(void* p);
void* func_800C6330(void* p);
void* func_800C6338(void* p);
const char* Obb_FindKeywordName(s32 value, const char* name);
struct CompiledScript;
void Obb_CompileScript(CompiledScript* obj, GolFileParser* parser);
class ObjectBehavior;
void Obb_Load(ObjectBehavior* obj, const char* name);
}

#endif
