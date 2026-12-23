#ifndef ENGINE_SPRITE_SPRITE_H
#define ENGINE_SPRITE_SPRITE_H

#include <nitro/types.h>
#include "base.h"
#include "engine/Core/NameHash.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef struct CellInfo CellInfo;
typedef struct CharInfo CharInfo;
typedef struct NameHash NameHash;
typedef struct Obj_0203d2ec Obj_0203d2ec;
typedef struct PaletteInfo PaletteInfo;
typedef struct Sprite Sprite;

struct Sprite {
    /* 000 */ void **vtable;
    /* 004 */ CellInfo *cellInfo;  /* shared */
    /* 008 */ PaletteInfo *paletteInfo;  /* shared */
    /* 00c */ CharInfo *charInfo;  /* shared */
    /* 010 */ fx32 x;  /* pixels; y + 192.0 for the sub screen surface */
    /* 014 */ fx32 y;
    /* 018 */ fx32 scaleX;  /* 1.0; with scale 0 nothing is drawn */
    /* 01c */ fx32 scaleY;
    /* 020 */ s32 rotation;  /* 0..ffff = full turn */
    /* 024 */ s32 priority;  /* 1; written to the OBJ priority override, 0 = keep that of the cell */
    /* 028 */ u8 isVisible;
    /* 029 */ u8 flipH;  /* only used without rotation and scale */
    /* 02a */ u8 flipV;
    /* 02b */ u8 isTranslucent;  /* forces OBJ mode 1 (blend) */
    /* 02c */ u8 unk_2c;  /* 0, no reader found */
    /* 02d */ u8 pad_2d[0x3];
    /* 030 */ s32 cellIndex;  /* for AnimatedSprite: the last sequence index */
    /* 034 */ NameHash package;  /* package it was loaded from, also the key of cellInfo */
    /* 038 */ NameHash paletteKey;
    /* 03c */ NameHash charKey;
    /* 040 */ NameHash paletteKey2;  /* second copy of paletteKey, only written by Sprite_Load; not in AnimatedSprite */
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 Sprite_vtable[];
extern u8 gSpriteRenderer[];

Sprite *Sprite_ctorBase(Sprite *p, s32 a, s32 b, s32 c);
Sprite *Sprite_ctor(Sprite *p, s32 a, s32 b, s32 c);
void Sprite_dtor(void);
s32 Sprite_deletingDtor(s32 p0);
void Sprite_dtorBase(void);
void Sprite_SetCell(u8 *p0, s32 p1);
void Sprite_Draw(Obj_0203d2ec *p);
void Sprite_LoadVram(u8 *p0);
void Sprite_UnloadVram(u8 *p0);
void Sprite_DrawCell(u8 *p0);
void Sprite_SetAnimation(void);
void Sprite_unk_0203d4a4(void);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_SPRITE_SPRITE_H */
