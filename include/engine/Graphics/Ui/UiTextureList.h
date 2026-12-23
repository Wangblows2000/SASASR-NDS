#ifndef ENGINE_GRAPHICS_UI_UITEXTURELIST_H
#define ENGINE_GRAPHICS_UI_UITEXTURELIST_H

#include <nitro/types.h>
#include "base.h"

typedef struct UiBlock UiBlock;
typedef struct UiReloc UiReloc;
typedef struct UiRelocBlockData UiRelocBlockData;
typedef struct UiSharedTexture UiSharedTexture;
typedef struct UiTextureBlock UiTextureBlock;
typedef struct UiTextureEntry UiTextureEntry;
typedef struct UiTextureList UiTextureList;
typedef struct UiVramQueue UiVramQueue;
typedef struct UiVramUpload UiVramUpload;
typedef struct UnkCache_020674bc UnkCache_020674bc;
typedef struct UnkList_020672ec UnkList_020672ec;
typedef struct UnkNode_020672ec UnkNode_020672ec;
typedef struct UnkNode_020674bc UnkNode_020674bc;
typedef struct UnkQueue_02067848 UnkQueue_02067848;
typedef struct UnkSlotB_func_02067600 UnkSlotB_func_02067600;
typedef struct UnkSlotB_func_02067660 UnkSlotB_func_02067660;
typedef struct UnkSlotW_func_02067600 UnkSlotW_func_02067600;
typedef struct UnkSlotW_func_02067660 UnkSlotW_func_02067660;
typedef struct UnkStruct_020675b8 UnkStruct_020675b8;

#define UI_KEY_EMPTY   0x10601bec    /* StringKey of "", used in the files for "no key" */
#define UI_UPLOAD_CHUNK 0x800        /* bytes per GX_LoadTex step in VBlank */

typedef enum UiQuadMode {
    UI_QUAD_COLORED = 0,
    UI_QUAD_TEXTURED = 1,
    UI_QUAD_TEXTURED2 = 2
} UiQuadMode;

struct UiBlock {
    /* 000 */ u32 tag;  /* UiBlockTag */
    /* 004 */ u32 size;  /* distance to the next block */
    /* 008 */ u32 dataSize;
    /* 00c */ u32 magic;  /* UI_BLOCK_MAGIC, any other value ends the walk */
    /* 010 */ u8 data[];
};

struct UiRelocBlockData {
    /* 000 */ u32 tag;  /* tag of the .dat block; not read */
    /* 004 */ struct UiReloc { u16 type; u16 pad; u32 offset; } relocs[];
};

struct UiSharedTexture {
    /* 000 */ u8 pad_0[0x4];
    /* 004 */ u32 key;  /* 00 */
    /* 008 */ s32 refCount;
    /* 00c */ UiTextureEntry *entry;
};

struct UiTextureEntry {
    /* 000 */ u32 key;  /* StringKey of the picture file name */
    /* 004 */ u8 format;  /* UiTexFormat, << 26 */
    /* 005 */ u8 isColor0Transparent;  /* == 1 sets bit 29; with 0 and format 1 or 6 palette colour 0 is made black */
    /* 006 */ u8 sizeS;  /* << 20, 8 << n pixels */
    /* 007 */ u8 sizeT;  /* << 23 */
    /* 008 */ u16 width;  /* used part, texture coordinates */
    /* 00a */ u16 height;
    /* 00c */ void *paletteData;
    /* 010 */ u32 paletteSize;
    /* 014 */ u32 paletteVramKey;  /* NNSGfdPlttKey, 0 = not in VRAM */
    /* 018 */ u32 textureVramKey;  /* NNSGfdTexKey, 0 = not in VRAM */
    /* 01c */ void *textureData;
    /* 020 */ u32 textureSize;
    /* 024 */ u32 isPreloaded;  /* 0 = VRAM is only allocated by UiTexture_SwapTexture */
    /* 028 */ u32 paletteAddr;  /* (key & ffff) << 3 */
    /* 02c */ u32 textureAddr;  /* (key & ffff) << 3 */
};

struct UiTextureBlock {
    /* 000 */ u8 pad_0[0x4];
    /* 004 */ UiTextureBlock *next;  /* 00 */
    /* 008 */ UiTextureBlock *prev;
    /* 00c */ s32 count;
    /* 010 */ UiTextureEntry entries[];
};

struct UiTextureList {
    /* 000 */ UiTextureBlock *head;  /* 04 */
    /* 004 */ UiTextureBlock *tail;
};

struct UiVramUpload {
    /* 000 */ void *buffer;  /* start of the memory block, freed when freeAfter is set */
    /* 004 */ u8 *src;  /* moves on for partly loaded textures */
    /* 008 */ u32 addr;
    /* 00c */ u32 size;  /* bytes left */
    /* 010 */ u32 vramKey;
    /* 014 */ u8 freeAfter;
};

struct UiVramQueue {
    /* 000 */ u32 paletteCount;
    /* 004 */ s32 sharedCount;  /* 1 */
    /* 008 */ u32 freeCount;
    /* 00c */ u32 textureCount;
    /* 010 */ UiSharedTexture sharedTextures[1];  /* "Sumopixel_8__Ds_0.bmp", key 77746e56 */
    /* 020 */ u8 pad_20[0x1fc];
    /* 21c */ UiVramUpload textures[128];  /* symbols 021196a8..021196bc are fields of entry 0 */
    /* e1c */ UiVramUpload palettes[128];  /* symbols 0211a2a8..0211a2bc are fields of entry 0 */
};

struct UnkNode_020672ec {
    struct UnkNode_020672ec *next;
    struct UnkNode_020672ec *prev;
    u32 count;
    UiTextureEntry entries[1];
};

struct UnkList_020672ec {
    UnkNode_020672ec *head;
    UnkNode_020672ec *tail;
};

struct UnkStruct_020675b8 {
    struct UnkStruct_020675b8 *next;
    u32 unk4;
    s32 count;
    UiTextureEntry ents[1];
};

struct UnkCache_020674bc {
    u32 key;
    s32 ref;
    u32 f8;
};

struct UnkNode_020674bc {
    struct UnkNode_020674bc *next;
    struct UnkNode_020674bc *prev;
    u32 count;
    UiTextureEntry entries[1];
};

struct UnkSlotW_func_02067600 { u32 v; u8 pad4[0x14]; };

struct UnkSlotB_func_02067600 { u8 v; u8 pad1[0x17]; };

struct UnkSlotW_func_02067660 { u32 v; u8 pad4[0x14]; };

struct UnkSlotB_func_02067660 { u8 v; u8 pad1[0x17]; };

/* One object: a counter store and an array load of the same symbol alias, so each count store stays ahead
 * of the entry address computation (separate globals let the store sink). */
struct UnkQueue_02067848 {
    u32 plttCount;
    u32 f4;
    u32 freeCount;
    u32 texCount;
    u32 f10[3];
    u32 freeKeys[128];         /* 0x1c */
    UiVramUpload tex[128]; /* 0x21c */
    UiVramUpload pltt[1];  /* 0xe1c, real count unknown */
};

#ifdef __cplusplus
extern "C" {
#endif

extern s32 sUploadEndLine;
extern u8 data_0210af18[];
extern u8 NNS_GfdDefaultFuncFreePlttVram[];
extern UnkQueue_02067848 sUiVramQueue;
extern UnkCache_020674bc sUiVramQueue_sharedTextures[];
extern u32 sUiVramQueue_freeBuffers[];
extern UiVramUpload sUiVramQueue_textures[];
extern UnkSlotW_func_02067660 data_021196ac[];
extern UnkSlotW_func_02067660 data_021196b0[];
extern UnkSlotW_func_02067660 data_021196b4[];
extern UnkSlotW_func_02067660 data_021196b8[];
extern UnkSlotB_func_02067660 data_021196bc[];
extern UiVramUpload sUiVramQueue_palettes[];
extern UnkSlotW_func_02067600 data_0211a2ac[];
extern UnkSlotW_func_02067600 data_0211a2b0[];
extern UnkSlotW_func_02067600 data_0211a2b4[];
extern UnkSlotW_func_02067600 data_0211a2b8[];
extern UnkSlotB_func_02067600 data_0211a2bc[];

s32 UiTextureList_ctor(u8 *p0);
void UiTextureList_dtor(void);
void UiTextureList_AddBlock(UnkList_020672ec *l, UnkNode_020672ec *n);
void UiTextureList_RemoveBlock(UiTextureList *l, UnkNode_020674bc *n);
UiTextureEntry *UiTextureList_FindTexture(UnkStruct_020675b8 *h, u32 key);
void UiVramQueue_AddPalette(u32 a0, u32 a1, u32 a2, u32 a3, u8 a4);
void UiVramQueue_AddTexture(u32 a0, u32 a1, u32 a2, u32 a3, u8 a4);
void UiVramQueue_CancelPalette(u32 key);
void UiVramUpload_Assign(UiVramUpload *d, const UiVramUpload *s);
void UiVramQueue_CancelTexture(u32 key);
BOOL UiVramQueue_IsTextureQueued(u32 key);
BOOL UiVramQueue_IsPaletteQueued(u32 key);
s32 UiVramQueue_IsEmpty(void);
BOOL UiVramQueue_Upload(void);
void UiVramQueue_FreeBuffers(void);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_GRAPHICS_UI_UITEXTURELIST_H */
