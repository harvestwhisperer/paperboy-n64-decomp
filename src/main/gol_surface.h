#ifndef SRC_MAIN_GOL_SURFACE_H
#define SRC_MAIN_GOL_SURFACE_H

#include "common.h"
#include "types/gol_surface.h"

extern "C" {
s32 GolSurface_PackColor(GolSurface* self, const u8* rgba);
u16 GolSurface_GetPaletteMask(GolSurface* self);
s32 GolSurface_GetIntensityMask(GolSurface* self);
s32 GolSurface_GetAlphaMask(GolSurface* self);
s32 GolSurface_GetBlueMask(GolSurface* self);
s32 GolSurface_GetGreenMask(GolSurface* self);
s32 GolSurface_GetRedMask(GolSurface* self);
s32 GolSurface_GetPaletteShift(GolSurface* self);
s32 GolSurface_GetIntensityShift(GolSurface* self);
s32 GolSurface_GetAlphaShift(GolSurface* self);
s32 GolSurface_GetBlueShift(GolSurface* self);
s32 GolSurface_GetGreenShift(GolSurface* self);
s32 GolSurface_GetRedShift(GolSurface* self);
s32 GolSurface_GetPaletteBits(GolSurface* self);
s32 GolSurface_GetIntensityBits(GolSurface* self);
s32 GolSurface_GetAlphaBits(GolSurface* self);
s32 GolSurface_GetBlueBits(GolSurface* self);
s32 GolSurface_GetGreenBits(GolSurface* self);
s32 GolSurface_GetRedBits(GolSurface* self);
s32 GolSurface_HasIntensity(GolSurface* self);
s32 GolSurface_HasAlpha(GolSurface* self);
s32 GolSurface_IsPaletted(GolSurface* self);
s32 func_8001679C(GolSurface* self);
s32 GolSurface_IsBackLocked(GolSurface* self);
s32 GolSurface_IsLocked(GolSurface* self);
s32 GolSurface_IsAllocated(GolSurface* self);
void GolSurface_CopyFormat(GolSurface* self, GolSurface* dst);
u16 GolSurface_GetBitDepth(GolSurface* self);
u16 GolSurface_GetHeight(GolSurface* self);
u16 GolSurface_GetNumRows(GolSurface* self);
u16 GolSurface_GetWidth(GolSurface* self);
u16 GolSurface_GetNumColumns(GolSurface* self);
}

#endif
