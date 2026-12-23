#ifndef ENGINE_GRAPHICS_UI_UITEXTURE_H
#define ENGINE_GRAPHICS_UI_UITEXTURE_H

#include <nitro/types.h>
#include "base.h"
#include "engine/Graphics/Ui/types.h"

typedef struct UiObject UiObject;
typedef struct UiTexture UiTexture;
typedef struct UiTextureDef UiTextureDef;
typedef struct UnkArg_020668f4 UnkArg_020668f4;
typedef struct UnkObj_020668f4 UnkObj_020668f4;
typedef struct UnkObj_02066a2c UnkObj_02066a2c;
typedef struct UnkObj_02066b20 UnkObj_02066b20;
typedef struct UnkObj_02066ca4 UnkObj_02066ca4;
typedef struct UnkObj_02066d74 UnkObj_02066d74;
typedef struct UnkOut_02066b20 UnkOut_02066b20;

struct UiTexture {
    /* 000 */ UiObject base;
    /* 11c */ UiTextureDef *textureDef;
    /* 120 */ u8 hasNewTexture;  /* set by SwapTexture and LoadTextureFile, never read here */
    /* 121 */ u8 isUploadPending;
    /* 122 */ u16 displayListLength;  /* words */
    /* 124 */ u32 displayList[28];
};

struct UnkOut_02066b20 {
    s32 v[8];
    u8 f20;
    u8 pad21;
    s16 f22;
};

struct UnkArg_020668f4 {
    u8 pad0[8];
    UiTextureDef *f8;
    u8 *fc;
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 UiTexture_vtable[];
extern char data_0210ae58[];
extern char data_0210ae60[];
extern u32 (*NNS_GfdDefaultFuncAllocTexVram)(u32, BOOL, BOOL);
extern u32 (*NNS_GfdDefaultFuncAllocPlttVram)(u32, BOOL, BOOL);
extern u8 gHeapUseTemp;

UnkObj_020668f4 *UiTexture_ctor(UnkObj_020668f4 *o, UnkArg_020668f4 *a);
s32 UiTexture_dtor(u8 *p0);
s32 UiTexture_deletingDtor(u8 *p0);
void UiTexture_ResolveLinks(UiTexture *o);
BOOL UiTexture_Draw(UnkObj_02066a2c *o);
s32 UiTexture_GetLayer(s32 p0);
s32 UiTexture_GetSize(void);
s32 UiTexture_SetTexture(s32 p0, s32 p1);
void UiTexture_UpdateTransform(void);
void UiTexture_GetBounds(UnkObj_02066b20 *o, UnkOut_02066b20 *out);
s32 UiTexture_GetDef(s32 p0);
void UiTexture_SwapTexture(UnkObj_02066ca4 *o, u32 id, BOOL flag);
void UiTexture_LoadTextureFile(UnkObj_02066d74 *o, const char *name, BOOL flag);
void UiTexture_FreeVram(s32 p0);
u8 UiTexture_IsUploadPending(UiTexture *o);
s32 UiTexture_GetHeight(s32 p0);
s32 UiTexture_GetWidth(s32 p0);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_GRAPHICS_UI_UITEXTURE_H */
