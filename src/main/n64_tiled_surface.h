#ifndef SRC_MAIN_N64_TILED_SURFACE_H
#define SRC_MAIN_N64_TILED_SURFACE_H

#include "common.h"
#include "types/render/gol_render_device.h"

extern "C" {
extern char D_80002A60[];
extern s32 gTiledSurfaceHeapId;
void N64TiledSurface_SetHeapId(s32);
void N64TiledSurface_DrawRegion(void* src, N64RenderContext* ctx, N64DisplayList* dl, f32 a3, GolRect* a4, GolRect* a5, GolRect* a6);
void N64TiledSurface_Draw(void* src, N64RenderContext* ctx, N64DisplayList* dl, f32 a3, GolRect* a4, GolRect* a5);
}

#endif
