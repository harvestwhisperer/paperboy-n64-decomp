#ifndef SRC_MAIN_TU_2DC10_H
#define SRC_MAIN_TU_2DC10_H

#include "common.h"
#include "types/render/gol_render_device.h"

extern "C" {
extern char D_80002A60[];
extern s32 D_80072BE0;
void func_8002DBBC(s32);
void func_8002D010(void* src, N64RenderContext* ctx, Unk_8002BD80* dl, f32 a3, Rect16970* a4, Rect16970* a5, Rect16970* a6);
void func_8002DBF8(void* src, N64RenderContext* ctx, Unk_8002BD80* dl, f32 a3, Rect16970* a4, Rect16970* a5);
}

#endif
