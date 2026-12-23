#ifndef GAME_HUD_HUDRAINBOW_H
#define GAME_HUD_HUDRAINBOW_H

#include <nitro/types.h>
#include "base.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef struct HudPos HudPos;
typedef struct HudRainbow HudRainbow;
typedef struct Self_0200b1ec_HudRainbow_Update Self_0200b1ec_HudRainbow_Update;
typedef struct Sprite Sprite;
typedef struct UnkObj_0200b39c UnkObj_0200b39c;
typedef struct UnkObj_0200b3c4 UnkObj_0200b3c4;
typedef struct UnkStruct_0200b39c UnkStruct_0200b39c;
typedef struct UnkStruct_0200b3c4 UnkStruct_0200b3c4;

#define HUD_TIME_MAX 0x57030        /* 99 minutes in frames */
#define UI_KEY_TIME_LIMIT        0xc60fe87a
#define UI_KEY_TIME_LIMIT_TEXT   0x522b6cb5
#define UI_LABEL_ANIMDOWN_START  0x76dbcf18      /* hash of the label name, see glossary (seg01) */

typedef enum HudStarAnim {
    STAR_ANIM_NONE = 0,
    STAR_ANIM_RUNNING = 1,
    STAR_ANIM_SLOW = 2
} HudStarAnim;

typedef enum HudStarCell {
    STAR_CELL_GREY = 0,
    STAR_CELL_GOLD = 1,
    STAR_CELL_SAVED = 2
} HudStarCell;

typedef enum HudGlyph {
    HUD_GLYPH_0 = 0,
    HUD_GLYPH_9 = 9,
    HUD_GLYPH_SLASH = 10,
    HUD_GLYPH_COLON = 11
} HudGlyph;

struct HudPos {
    /* 000 */ fx32 x;
    /* 004 */ fx32 y;
};

struct HudRainbow {
    /* 000 */ const void *vtable;
    /* 004 */ u16 mask;  /* 1 << HudElementType */
    /* 006 */ u8 screen;  /* HudScreen */
    /* 007 */ u8 isShown;  /* sprites are in VRAM; Draw does nothing when 0 */
    /* 008 */ u8 isActive;
    /* 009 */ u8 pad_9[3];
    /* 00c */ HudPos pos[4];  /* scrolls + 0.5 px per frame, wraps at 256 px by - 384 px */
    /* 02c */ Sprite *sprites[4];  /* HUD_Rainbow_T, scale 2 */
    /* 03c */ fx32 opacity;  /* fades in to 0xc000, out in the last 12 frames */
};

struct UnkObj_0200b3c4 {
    void (**vt)(struct UnkObj_0200b3c4 *);
};

struct UnkStruct_0200b3c4 {
    u8 pad0[7];
    u8 active;
    u8 enabled;
    u8 pad9[0x23];
    UnkObj_0200b3c4 *items[4];
};

struct UnkObj_0200b39c {
    void (**vt)(struct UnkObj_0200b39c *);
};

struct UnkStruct_0200b39c {
    u8 pad0[7];
    u8 active;
    u8 enabled;
    u8 pad9[0x23];
    UnkObj_0200b39c *items[4];
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 HudRainbow_vtable[];
extern char data_02103794[];

HudRainbow *HudRainbow_ctor(HudRainbow *s, s32 a1);
HudRainbow *HudRainbow_dtor(HudRainbow *s);
HudRainbow *HudRainbow_deletingDtor(HudRainbow *p);
void HudRainbow_Enter(u8 *p0);
void HudRainbow_Exit(u8 *p0);
void HudRainbow_unk_0200b1e4(void);
void HudRainbow_unk_0200b1e8(void);
void HudRainbow_Update(Self_0200b1ec_HudRainbow_Update *self, u8 *player);
void HudRainbow_Draw(HudRainbow *p);
void HudRainbow_Show(UnkStruct_0200b39c *p);
void HudRainbow_Hide(UnkStruct_0200b3c4 *p);
void HudRainbow_ApplyBlend(u8 *p0);

#ifdef __cplusplus
}
#endif

#endif /* GAME_HUD_HUDRAINBOW_H */
