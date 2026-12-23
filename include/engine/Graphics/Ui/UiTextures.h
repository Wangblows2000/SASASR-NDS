#ifndef ENGINE_GRAPHICS_UI_UITEXTURES_H
#define ENGINE_GRAPHICS_UI_UITEXTURES_H

#include <nitro/types.h>
#include "base.h"

typedef enum UiTexFormat {
    UI_TEX_A3I5 = 1,
    UI_TEX_PAL4 = 2,
    UI_TEX_PAL16 = 3,
    UI_TEX_PAL256 = 4,
    UI_TEX_A5I3 = 6
} UiTexFormat;

typedef enum UiTextAlign {
    UI_ALIGN_LEFT = 0,
    UI_ALIGN_CENTER = 1,
    UI_ALIGN_RIGHT = 2
} UiTextAlign;

#ifdef __cplusplus
extern "C" {
#endif

extern u8 sUiTexturesDtorNode[];

void __sinit_UiTextures_cpp(void);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_GRAPHICS_UI_UITEXTURES_H */
