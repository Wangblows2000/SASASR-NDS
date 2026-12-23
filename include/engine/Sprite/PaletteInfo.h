#ifndef ENGINE_SPRITE_PALETTEINFO_H
#define ENGINE_SPRITE_PALETTEINFO_H

#include <nitro/types.h>
#include "base.h"
#include "engine/Core/NameHash.h"
#include "engine/Sprite/BgScreen.h"
#include "libs/NitroSystem/g2d/g2d_Image.h"
#include "libs/NitroSystem/g2d/g2d_Renderer.h"

typedef struct FreePaletteMasks FreePaletteMasks;
typedef struct NNSG2dImagePaletteProxy NNSG2dImagePaletteProxy;
typedef struct NNSG2dPaletteCompressInfo NNSG2dPaletteCompressInfo;
typedef struct NNSG2dPaletteData NNSG2dPaletteData;
typedef struct NNSG2dPaletteSwapTable NNSG2dPaletteSwapTable;
typedef struct NameHash NameHash;
typedef struct PaletteInfo PaletteInfo;
typedef struct UiObject UiObject;
typedef struct UnkNode_0203f5e0 UnkNode_0203f5e0;
typedef struct UnkStruct_0203f61c UnkStruct_0203f61c;
typedef struct UnkStruct_0203fa28 UnkStruct_0203fa28;
typedef struct UnkStruct_0203fae4 UnkStruct_0203fae4;
typedef struct UnkTree_0203f61c UnkTree_0203f61c;
typedef struct UnkTree_02117600 UnkTree_02117600;
typedef struct W10AvlNode W10AvlNode;
typedef struct W10AvlTree W10AvlTree;

#define OBJ_VRAM_NONE 0x1000000         /* no video memory */

typedef enum PaletteUse {
    PALETTE_USE_OBJ = 1,
    PALETTE_USE_BG = 2
} PaletteUse;

struct FreePaletteMasks {
    /* 000 */ u8 pad_0[0x4];
    /* 004 */ u32 bgMain;  /* 0 */
    /* 008 */ u32 objSub;
    /* 00c */ u32 objMain;
    /* 010 */ u32 bgSub;
};

struct NNSG2dPaletteCompressInfo {
    /* 000 */ u16 numPalette;
    /* 002 */ u16 pad_2;
    /* 004 */ u16 *pPlttIdxTbl;  /* original palette number of each stored palette */
};

struct PaletteInfo {
    /* 000 */ u8 pad_0[0x10];
    /* 010 */ NNSG2dPaletteData *paletteData;  /* {fmt 3 = 16 colours / 4 = 256, extended, size, data} */
    /* 014 */ NNSG2dPaletteCompressInfo *compressInfo;  /* {u16 count, u16 *palette index list} or null */
    /* 018 */ NNSG2dPaletteSwapTable swapTable;  /* u16[16]: palette in the file -> slot in use */
    /* 038 */ NNSG2dImagePaletteProxy paletteProxy;  /* size 14 */
    /* 04c */ u8 needsSwap;  /* some slot differs, so Sprite_Draw sets the swap table */
    /* 04d */ u8 pad_4d[0x3];
    /* 050 */ ScreenMask screens;
    /* 054 */ PaletteUse use;  /* 1 from Sprite_Load / AnimatedSprite_Load, 2 from BgScreen_Load */
    /* 058 */ u32 slots;  /* bits of the reserved palettes on the first screen of the mask */
    /* 05c */ u32 slotsSub;  /* bits on the sub screen when the mask is both screens */
    /* 060 */ u8 isLoaded;
    /* 061 */ u8 pad_61[0x3];
    /* 064 */ NameHash key;
    /* 068 */ s32 useCount;
};

struct UnkTree_02117600 {
    UiObject *root;
};

struct UnkNode_0203f5e0 {
    u8 pad0[4];
    struct UnkNode_0203f5e0 *left;
    struct UnkNode_0203f5e0 *right;
    u8 padc[0x58];
    u32 key;
};

struct UnkStruct_0203f61c {
    s32 height;
    struct UnkStruct_0203f61c *left;
    struct UnkStruct_0203f61c *right;
    struct UnkStruct_0203f61c *parent;
    u8 pad10[0x54];
    u32 key;
};

struct UnkTree_0203f61c {
    UnkStruct_0203f61c *root;
};

struct UnkStruct_0203fae4 {
    u8 pad0[0x10];
    NNSG2dPaletteData *f10;
    NNSG2dPaletteCompressInfo *f14;
    u8 f18[0x34];
    u8 f4c;
    u8 pad4d[3];
    u32 f50;
    u32 f54;
    u32 f58;
    u32 f5c;
};

struct UnkStruct_0203fa28 {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fc;
    NNSG2dPaletteData *f10;
    s32 f14;
    u8 f18[0x20];
    s32 f38;
    s32 f3c;
    u8 pad40[0xc];
    u8 f4c;
    u8 pad4d[3];
    s32 f50;
    s32 f54;
    u8 pad58[8];
    u8 f60;
    u8 pad61[3];
    s32 f64;
    s32 f68;
};

#ifdef __cplusplus
extern "C" {
#endif

extern UnkTree_02117600 sPaletteInfoTree;
extern u32 sFreeBgPalettesMain;
extern u32 sFreeObjPalettesSub;
extern u32 sFreeObjPalettesMain;
extern u32 sFreeBgPalettesSub;

void PaletteInfoCache_Add(u8 *p0);
void PaletteInfoCache_Delete(NameHash k);
UnkNode_0203f5e0 *PaletteInfoCache_Find(NameHash k);
BOOL PaletteInfoTree_Insert(UnkTree_0203f61c *t, UnkStruct_0203f61c *node);
BOOL PaletteInfoTree_Remove(W10AvlTree *t, W10AvlNode *n);
void PaletteInfoTree_Rebalance(W10AvlTree *t, W10AvlNode *n);
W10AvlNode *PaletteInfoTree_RotateLeftRight(W10AvlTree *t, W10AvlNode **pp);
W10AvlNode *PaletteInfoTree_RotateRightLeft(W10AvlTree *t, W10AvlNode **pp);
UnkStruct_0203fa28 *PaletteInfo_ctor(UnkStruct_0203fa28 *p, void *b, s32 c, s32 d, NameHash e);
void PaletteInfo_LoadVram(u8 *p0);
void PaletteInfo_UnloadVram(u8 *p0);
void PaletteInfo_AllocAndLoad(UnkStruct_0203fae4 *p);
void PaletteInfo_FreeSlots(PaletteInfo *p);
u32 PaletteSlots_Alloc(u8 *p0, s32 p1);
u32 PaletteSlots_AllocWithin(u32 *mask, u32 n, u32 allow);
void PaletteSlots_Free(u8 *p0, s32 p1);
void PaletteSlots_Init(s32 p0, s32 p1);
void __sinit_PaletteInfo_cpp(void);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_SPRITE_PALETTEINFO_H */
