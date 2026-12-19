#ifndef SRC_SEG2_OBB_LOADER_H
#define SRC_SEG2_OBB_LOADER_H

#include "common.h"
#include "types/obb_parser.h"

extern "C" {
// The keyword parser's tables: first-letter index, ready flag, the 0x21C keywords.
extern u32 gObbKeywordIndex[27];
extern s32 gObbKeywordsReady;
extern GolKeywordParser_Entry gObbKeywords[0x21C];

void* func_800C6318(void* p);
void* func_800C6320(void* p);
void* func_800C6328(void* p);
void* func_800C6330(void* p);
void* func_800C6338(void* p);
const char* Obb_FindKeywordName(s32 value, const char* name);
struct CompiledScript;
void Obb_CompileScript(CompiledScript* obj, GolFileParser* parser);
class ByteSet;
// ByteSet::setAt as Obb_Load calls it: the value is passed on as it is, not narrowed to the s8 of
// the method's declaration.
void ByteSet_SetAt(ByteSet* set, s32 v, s8 i) asm("setAt__7ByteSetScSc");
class ObjectBehavior;
void Obb_Load(ObjectBehavior* obj, const char* name);
}

#endif
