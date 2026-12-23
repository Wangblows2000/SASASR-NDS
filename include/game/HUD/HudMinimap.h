#ifndef GAME_HUD_HUDMINIMAP_H
#define GAME_HUD_HUDMINIMAP_H

#include <nitro/types.h>
#include "base.h"
#include "engine/Model/ModelAnim.h"
#include "game/HUD/MinimapItem.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef struct HudMinimap HudMinimap;
typedef struct Item_0200c870 Item_0200c870;
typedef struct MapItemTransform MapItemTransform;
typedef struct Minimap Minimap;
typedef struct MinimapBackground MinimapBackground;
typedef struct MinimapItem MinimapItem;
typedef struct Obj_0200c870 Obj_0200c870;
typedef struct Racer Racer;
typedef struct Rect_0200ccec Rect_0200ccec;
typedef struct Self_0200c870 Self_0200c870;
typedef struct Self_0200ccec Self_0200ccec;
typedef struct Sprite Sprite;
typedef struct UnkAnim_0200d004 UnkAnim_0200d004;
typedef struct UnkStruct_0200c834 UnkStruct_0200c834;
typedef struct UnkStruct_0200cb44 UnkStruct_0200cb44;
typedef struct UnkStruct_0200cb44_Ctx UnkStruct_0200cb44_Ctx;
typedef struct UnkStruct_0200cb44_Sub UnkStruct_0200cb44_Sub;
typedef struct UnkStruct_0200cf84 UnkStruct_0200cf84;
typedef struct UnkStruct_0200cfc4 UnkStruct_0200cfc4;
typedef struct UnkStruct_0200d004 UnkStruct_0200d004;
typedef struct Vec_0200c870 Vec_0200c870;

struct HudMinimap {
    /* 000 */ void *unk_0;
    /* 004 */ u8 pad_4[0x3];
    /* 007 */ u8 isFixedView;  /* whole map; otherwise the map scrolls with the racer */
    /* 008 */ MapItemTransform transform;
    /* 01c */ s32 unk_1c[4];
    /* 02c */ MinimapItem *localItem;
    /* 030 */ MinimapBackground *background;  /* size 28, MinimapBackground_ctor, seg01 */
    /* 034 */ s32 unk_34;
    /* 038 */ MinimapItem allStarItem;  /* type 7, "Char_superstar" */
    /* 04c */ Racer *allStarRacer;  /* racer now in all-star mode, or 0 */
};

struct Minimap {
    /* 000 */ MinimapItem *localItem;  /* the item of the local racer */
    /* 004 */ fx32 scaleX;  /* world units per pixel (divisor) */
    /* 008 */ fx32 scaleY;
    /* 00c */ fx32 offsetX;
    /* 010 */ fx32 offsetY;
    /* 014 */ s32 angle;  /* degrees */
    /* 018 */ s32 unk_18;  /* cleared by the constructor only */
    /* 01c */ s32 count;
    /* 020 */ s32 capacity;  /* 24 */
    /* 024 */ MinimapItem **items;
};

struct UnkAnim_0200d004 {
    u8 pad0[0x20];
    s32 f20;
};

struct UnkStruct_0200d004 {
    u8 pad0[7];
    u8 f7;
    fx32 f8;
    fx32 fc;
    s32 f10;
    s32 f14;
    s32 f18;
    u8 pad1c[0x2c - 0x1c];
    MinimapItem *f2c;
    MinimapBackground *f30;
    u8 pad34[4];
    u8 f38;
    u8 pad39[0x48 - 0x39];
    UnkAnim_0200d004 *f48;
    Racer *f4c;
};

struct Rect_0200ccec {
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    s32 e;
};

struct Self_0200ccec {
    void *vtbl;
    u8 pad4[3];
    u8 f7;
    Rect_0200ccec r;
    u8 pad1c[0x14];
    void *f30;
    u8 pad34[4];
    MinimapItem sub;
    s32 f4c;
};

struct UnkStruct_0200cb44_Sub {
    u8 unk0[0x114];
    u32 unk114;
};

struct UnkStruct_0200cb44_Ctx {
    u8 unk0[0x764];
    UnkStruct_0200cb44_Sub *sub;
    u8 unk768[0x3f0];
    s32 dist;
};

struct UnkStruct_0200cb44 {
    u32 unk0;
    s32 state;
    u32 unk8;
    UnkStruct_0200cb44_Ctx *ctx;
};

struct Vec_0200c870 {
    fx32 x;
    fx32 y;
    fx32 z;
};

struct Obj_0200c870 {
    u8 pad0[4];
    Vec_0200c870 pos;
    u8 pad10[0x20 - 0x10];
    Vec_0200c870 *f20;
};

struct Item_0200c870 {
    u8 active;
    u8 pad1[3];
    s32 type;
    u8 pad8[4];
    Obj_0200c870 *c;
    Sprite *n;
};

struct Self_0200c870 {
    MinimapItem *head;
    fx32 f4;
    fx32 f8;
    fx32 fc;
    fx32 f10;
    s32 f14;
    u8 pad18[4];
    s32 count;
    u8 pad20[4];
    Item_0200c870 **items;
};

struct UnkStruct_0200c834 {
    u32 f0[6];
    u32 f18;
    s32 count;
    s32 cap;
    void **items;
};

#ifdef __cplusplus
extern "C" {
#endif

extern s32 kMinimapScrollViewOffsetY;
extern u8 HudMinimap_vtable[];
extern char data_02103a64[];
extern char data_02103a7c[];
extern char data_02103a84[];
extern char data_02103a98[];

UnkStruct_0200c834 *Minimap_ctor(UnkStruct_0200c834 *p);
s32 Minimap_dtor(u8 *p0);
void Minimap_PlaceIcons(Self_0200c870 *self, fx32 scale, fx32 tx, fx32 ty, BOOL flag);
s32 Minimap_CompareItems(UnkStruct_0200cb44 **pa, UnkStruct_0200cb44 **pb);
void Minimap_Draw(Minimap *p);
void Minimap_AddItem(u8 *p0, u8 *p1);
void Minimap_RemoveItem(Minimap *list, MinimapItem *item);
Self_0200ccec *HudMinimap_ctor(Self_0200ccec *self, s32 a, u8 b);
HudMinimap *HudMinimap_dtor(HudMinimap *p);
HudMinimap *HudMinimap_deletingDtor(HudMinimap *p);
void HudMinimap_Enter(UnkStruct_0200cf84 *p);
void HudMinimap_Exit(UnkStruct_0200cfc4 *p);
void HudMinimap_unk_0200cfdc(void);
void HudMinimap_unk_0200cfe0(void);
void HudMinimap_Show(u8 *p0);
void HudMinimap_Hide(u8 *p0);
void HudMinimap_Update(UnkStruct_0200d004 *self);
void HudMinimap_Draw(void);

#ifdef __cplusplus
}
#endif

#endif /* GAME_HUD_HUDMINIMAP_H */
