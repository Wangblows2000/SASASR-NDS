#include <nitro/types.h>
#include "base.h"

typedef struct CellInfo CellInfo;
typedef struct CharInfo CharInfo;
typedef struct HudWinStars HudWinStars;
typedef struct NNSG2dCellData NNSG2dCellData;
typedef struct NNSG2dCellDataBank NNSG2dCellDataBank;
typedef struct NNSG2dCellOAMAttrData NNSG2dCellOAMAttrData;
typedef struct NNSG2dCellVramTransferData NNSG2dCellVramTransferData;
typedef struct NNSG2dCharacterData NNSG2dCharacterData;
typedef struct NNSG2dImageAttr NNSG2dImageAttr;
typedef struct NNSG2dImagePaletteProxy NNSG2dImagePaletteProxy;
typedef struct NNSG2dImageProxy NNSG2dImageProxy;
typedef struct NNSG2dPaletteCompressInfo NNSG2dPaletteCompressInfo;
typedef struct NNSG2dPaletteData NNSG2dPaletteData;
typedef struct NNSG2dPaletteSwapTable NNSG2dPaletteSwapTable;
typedef struct NNSG2dVRamLocation NNSG2dVRamLocation;
typedef struct NNSG2dVramTransferData NNSG2dVramTransferData;
typedef struct NameHash NameHash;
typedef struct PaletteInfo PaletteInfo;
typedef struct Sprite Sprite;
typedef struct UnkVec_0200c314 UnkVec_0200c314;
typedef struct WinStar WinStar;

typedef enum GXTexFmt {
    GX_TEXFMT_NONE = 0,
    GX_TEXFMT_A3I5 = 1,
    GX_TEXFMT_PLTT4 = 2,
    GX_TEXFMT_PLTT16 = 3,
    GX_TEXFMT_PLTT256 = 4,
    GX_TEXFMT_COMP4x4 = 5,
    GX_TEXFMT_A5I3 = 6,
    GX_TEXFMT_DIRECT = 7
} GXTexFmt;

typedef enum PaletteUse {
    PALETTE_USE_OBJ = 1,
    PALETTE_USE_BG = 2
} PaletteUse;

typedef int GXOBJVRamModeChar;

struct NameHash {
    /* 000 */ u32 hash;
};

typedef s32 fx32;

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

typedef u32 ScreenMask;

struct CellInfo {
    /* 000 */ u8 pad_0[0x10];
    /* 010 */ const NNSG2dCellDataBank *cellBank;  /* u16 cell count at +0 */
    /* 014 */ NameHash key;  /* hash of the package */
};

struct NNSG2dVRamLocation {
    /* 000 */ u32 baseAddrOfVram[3];
};

struct NNSG2dImageAttr {
    /* 000 */ u32 sizeS;  /* GXTexSizeS: log2(W) for 2D mapping, else W as stored */
    /* 004 */ u32 sizeT;
    /* 008 */ GXTexFmt fmt;
    /* 00c */ BOOL bExtendedPlt;  /* set to 0 */
    /* 010 */ u32 plttUse;  /* GXTexPlttColor0, set to 1 = colour 0 transparent */
    /* 014 */ GXOBJVRamModeChar mappingType;
};

struct NNSG2dImageProxy {
    /* 000 */ NNSG2dVRamLocation vramLocation;
    /* 00c */ NNSG2dImageAttr attr;
};

struct CharInfo {
    /* 000 */ u8 pad_0[0x10];
    /* 010 */ NNSG2dCharacterData *charData;  /* {u16 H, u16 W, pixelFmt, mapping, characterFmt, size, data} */
    /* 014 */ NNSG2dImageProxy imageProxy;  /* size 24; [1] main and [2] sub address at this +18 and +1c */
    /* 038 */ u32 vram[2];  /* main, sub: OBJ byte offset for a sprite, character base for a background */
    /* 040 */ ScreenMask screens;  /* fixed when the object is first loaded */
    /* 044 */ u8 isLoaded[2];  /* main, sub */
    /* 046 */ u8 pad_46[0x2];
    /* 048 */ NameHash key;
    /* 04c */ s32 useCount;  /* users of the video memory */
};

struct WinStar {
    /* 000 */ s32 progress;  /* starts at 0x300, the star is done at 0x8000 */
    /* 004 */ s32 speed;
    /* 008 */ s32 spin;
    /* 00c */ fx32 startX;
    /* 010 */ fx32 startY;
    /* 014 */ fx32 targetX;  /* place of the star Racer+7e0 on the panel, with a random offset */
    /* 018 */ fx32 sway;  /* sideways size of the path */
    /* 01c */ s32 arcHeight;
    /* 020 */ Sprite *sprite;
};

struct HudWinStars {
    /* 000 */ void *unk_0;
    /* 004 */ u8 pad_4[0x3];
    /* 007 */ u8 isShown;  /* first member after the HudElement base (0..6) */
    /* 008 */ WinStar stars[16];
    /* 248 */ WinStar *active[16];
    /* 288 */ s32 activeCount;
    /* 28c */ s32 cooldown;
    /* 290 */ s32 requested;  /* HudWinStars_RequestStars, stars to start this frame */
    /* 294 */ s32 streamFrames;  /* HudWinStars_StartStream; a new group starts every second frame */
    /* 298 */ s32 streamStars;  /* stars per group */
    /* 29c */ s32 bigBurst;  /* HudWinStars_StartBigBurst: double scale, cell 1 */
};

struct NNSG2dCellData {
    /* 000 */ u16 numOAMAttrs;
    /* 002 */ u16 cellAttr;
    /* 004 */ NNSG2dCellOAMAttrData *pOamAttrArray;
};

struct NNSG2dCellDataBank {
    /* 000 */ u16 numCells;
    /* 002 */ u16 cellBankAttr;  /* bit 0: cells have a bounding rectangle, 16 bytes each */
    /* 004 */ NNSG2dCellData *pCellDataArrayHead;  /* OAM attributes follow the cell array */
    /* 008 */ u32 mappingMode;  /* NNSG2dCharacterDataMapingType, not read here */
    /* 00c */ NNSG2dVramTransferData *pVramTransferData;  /* or 0 */
    /* 010 */ void *pStringBank;  /* not read here */
    /* 014 */ void *pExtendedData;  /* NNSG2dUserExDataBlock followed by NNSG2dUserExCellAttrBank, or 0 */
};

struct NNSG2dCellOAMAttrData {
    /* 000 */ u16 attr0;
    /* 002 */ u16 attr1;
    /* 004 */ u16 attr2;
};

struct NNSG2dCellVramTransferData {
    /* 000 */ u32 srcDataOffset;
    /* 004 */ u32 szByte;
};

struct NNSG2dCharacterData {
    /* 000 */ u16 H;  /* in characters (1, 2, 4 .. 20) for 2D mapping, else copied to sizeT unchanged */
    /* 002 */ u16 W;
    /* 004 */ GXTexFmt pixelFmt;  /* 3 = 16 colours, 4 = 256 colours */
    /* 008 */ GXOBJVRamModeChar mapingType;  /* ored into DISPCNT bits 4 and 20..21; 0 = 2D */
    /* 00c */ u32 characterFmt;  /* not read here */
    /* 010 */ u32 szByte;
    /* 014 */ void *pRawData;
};

struct NNSG2dImagePaletteProxy {
    /* 000 */ GXTexFmt fmt;
    /* 004 */ BOOL bExtendedPlt;
    /* 008 */ NNSG2dVRamLocation vramLocation;
};

struct NNSG2dPaletteCompressInfo {
    /* 000 */ u16 numPalette;
    /* 002 */ u16 pad_2;
    /* 004 */ u16 *pPlttIdxTbl;  /* original palette number of each stored palette */
};

struct NNSG2dPaletteData {
    /* 000 */ GXTexFmt fmt;
    /* 004 */ BOOL bExtendedPlt;
    /* 008 */ u32 szByte;
    /* 00c */ void *pRawData;
};

struct NNSG2dPaletteSwapTable {
    /* 000 */ u16 paletteIndex[16];
};

struct NNSG2dVramTransferData {
    /* 000 */ u32 szByteMax;
    /* 004 */ NNSG2dCellVramTransferData *pCellTransferDataArray;  /* offset from this struct */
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

struct UnkVec_0200c314 {
    fx32 x;
    fx32 y;
    fx32 z;
};

extern const s16 FX_SinCosTable_[]; /* sin/cos pairs */

void Sprite_Draw(Sprite *m);

static inline fx32 Sin_0200c314(s32 i)
{
    return FX_SinCosTable_[(i >> 4) << 1];
}

static inline fx32 Mul_0200c314(fx32 a, fx32 b)
{
    return (a * b) >> 12;
}

static inline void VecLerp_0200c314(const UnkVec_0200c314 *a, const UnkVec_0200c314 *b, fx32 t, UnkVec_0200c314 *out)
{
    out->x += (fx32)(((u64)(s64)t * (u64)(s64)(b->x - a->x)) >> 12);
    out->y += (fx32)(((u64)(s64)t * (u64)(s64)(b->y - a->y)) >> 12);
    out->z += (fx32)(((u64)(s64)t * (u64)(s64)(b->z - a->z)) >> 12);
}

#pragma thumb on

void HudWinStars_Draw(HudWinStars *o)
{
    s32 i;

    if (!o->isShown) {
        return;
    }
    for (i = 0; i < o->activeCount; i++) {
        UnkVec_0200c314 cur;
        UnkVec_0200c314 dst;
        WinStar *e = o->active[i];
        Sprite *m;

        cur.x = e->startX;
        cur.y = e->startY;
        cur.z = 0;
        dst.x = e->targetX;
        dst.y = 0xb7000;
        dst.z = 0;
        m = e->sprite;
        /* the casts keep both vectors in memory */
        VecLerp_0200c314((UnkVec_0200c314 *)&cur, (UnkVec_0200c314 *)&dst, e->progress >> 3, &cur);
        cur.x += Mul_0200c314(Sin_0200c314(e->progress >> 1), e->sway);
        cur.y -= Sin_0200c314(e->progress) * e->arcHeight;
        m->x = cur.x;
        m->y = cur.y;
        Sprite_Draw(m);
    }
}

#pragma thumb reset
