#ifndef GAME_HUD_MINIMAPITEM_H
#define GAME_HUD_MINIMAPITEM_H

#include <nitro/types.h>
#include "base.h"

typedef struct MinimapItem MinimapItem;
typedef struct Sprite Sprite;
typedef struct UnkStr23 UnkStr23;

typedef enum MinimapItemType {
    MINIMAP_ITEM_LOCAL_RACER = 1,
    MINIMAP_ITEM_RACER = 2,
    MINIMAP_ITEM_PROJECTILE = 4,
    MINIMAP_ITEM_TARGET = 5,
    MINIMAP_ITEM_GHOST = 6,
    MINIMAP_ITEM_ALL_STAR = 7
} MinimapItemType;

struct MinimapItem {
    /* 000 */ u8 isActive;
    /* 001 */ u8 pad_1[0x3];
    /* 004 */ s32 type;  /* MinimapItemType */
    /* 008 */ const char *spriteName;  /* loaded from "Sprites/MapIcons/%s" */
    /* 00c */ void *owner;  /* object that gives the position */
    /* 010 */ Sprite *sprite;
};

struct UnkStr23 { char s[23]; };

#ifdef __cplusplus
extern "C" {
#endif

extern char data_02103aa8[];
extern char data_02103abc[];
extern UnkStr23 data_02103ac4;

u8 *MinimapItem_ctor(u8 *p0);
s32 MinimapItem_dtor(u8 *p0);
void MinimapItem_Init(MinimapItem *p, s32 a, s32 c, s32 b);
void MinimapItem_Show(u8 *p0);
void MinimapItem_SetCell(u8 *p0, s32 cell);
void MinimapItem_SetOwner(u8 *p0, s32 p1);

#ifdef __cplusplus
}
#endif

#endif /* GAME_HUD_MINIMAPITEM_H */
