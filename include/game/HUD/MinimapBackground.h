#ifndef GAME_HUD_MINIMAPBACKGROUND_H
#define GAME_HUD_MINIMAPBACKGROUND_H

#include <nitro/types.h>
#include "base.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef struct BgScreen BgScreen;
typedef struct MinimapBackground MinimapBackground;
typedef struct MinimapBgScroll MinimapBgScroll;

struct MinimapBackground {
    /* 000 */ s16 centreX;  /* half the map size, centre of the affine transform */
    /* 002 */ s16 centreY;
    /* 004 */ s16 cornerX;  /* centreX - 0x80 */
    /* 006 */ s16 cornerY;  /* centreY - 0x60 */
    /* 008 */ fx32 scale;  /* ctor argument (1.0); read by HudMinimap_Update */
    /* 00c */ fx32 matrix[4];  /* identity; the static copy is the one that is used */
    /* 01c */ fx32 scale2;  /* second copy of the ctor argument */
    /* 020 */ s16 scrollX;
    /* 022 */ s16 scrollY;
    /* 024 */ BgScreen *screen;  /* "BG/%s/MAP_BGMap_%i" from BGMAPPACK, BgScreen_Load */
};

struct MinimapBgScroll {
    /* 000 */ u8 isDirty;
    /* 001 */ u8 pad_1;
    /* 002 */ s16 centreX;
    /* 004 */ s16 centreY;
    /* 006 */ s16 cornerX;
    /* 008 */ s16 cornerY;
};

#ifdef __cplusplus
extern "C" {
#endif

extern u32 sMinimapBgLayer;
extern fx32 sMinimapBgMatrix[];
extern char data_0210319c[];
extern char data_021031b0[];
extern MinimapBgScroll sMinimapBgScroll;

MinimapBackground *MinimapBackground_ctor(MinimapBackground *self, u32 a, u32 b, u32 w, u16 h, u32 c);
MinimapBackground *MinimapBackground_dtor(MinimapBackground *self);
void MinimapBackground_LoadGraphics(MinimapBackground *self);
void MinimapBackground_UnloadGraphics(MinimapBackground *self);
void MinimapBackground_Show(void);
void MinimapBackground_Hide(MinimapBackground *self);
void MinimapBackground_SetScroll(MinimapBackground *self, s16 x, s16 y);
void MinimapBackground_VBlank(void);

#ifdef __cplusplus
}
#endif

#endif /* GAME_HUD_MINIMAPBACKGROUND_H */
