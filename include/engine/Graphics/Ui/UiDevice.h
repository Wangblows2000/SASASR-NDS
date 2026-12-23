#ifndef ENGINE_GRAPHICS_UI_UIDEVICE_H
#define ENGINE_GRAPHICS_UI_UIDEVICE_H

#include <nitro/types.h>
#include "base.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef struct UiDevice UiDevice;
typedef struct UnkMat_02069850 UnkMat_02069850;
typedef struct UnkOam_02068fc8 UnkOam_02068fc8;
typedef struct UnkStruct_020691d8 UnkStruct_020691d8;

struct UiDevice {
    /* 000 */ fx32 depth;  /* z translation: -90.0 in the front end, -5.0 over the race */
    /* 004 */ void *paletteManagerWork;  /* NNS_GfdInitLnkPlttVramManager */
    /* 008 */ void *textureManagerWork;  /* NNS_GfdInitLnkTexVramManager */
    /* 00c */ u32 polygonId;  /* 0..63, next id after each object; own symbol 0211bb40 */
    /* 010 */ u32 unk_10;  /* cleared by UiDevice_Begin, no reader found */
};

struct UnkMat_02069850 {
    u8 pad0[4];
    u8 f4;
    u8 f5;
    u8 f6;
    u8 f7;
    u8 pad8[8];
    u32 f10;
    u8 pad14[0xc];
    u32 f20;
    u8 pad24[4];
    s32 f28;
    s32 f2c;
};

struct UnkStruct_020691d8 {
    u16 x, y, z, pad;
    u32 tex;
    u16 col, pad2;
};

struct UnkOam_02068fc8 {
    u32 attr01;
    u16 attr2;
    u16 attr3;
};

#ifdef __cplusplus
extern "C" {
#endif

extern u32 sBoundTexture;
extern u8 GXi_DmaId[];
extern UiDevice gUiDevice;
extern UnkOam_02068fc8 sSubScreenOam[128];

void UiTextureHandler_Register(void);
void UiTextureHandler_Unregister(void);
void UiTextureHandler_dtor(void);
s32 UiTextureHandler_deletingDtor(s32 p0);
void UiDevice_Init(s32 p0, s32 p1, s32 p2, s32 p3, s32 p4);
void UiDevice_Shutdown(void);
void UiDevice_Begin(void);
void UiDevice_End(void);
void UiDevice_BeginObject(void);
void UiDevice_DrawQuad(UnkStruct_020691d8 *v, u32 alpha, int mode, u32 arg, u32 *buf, u16 *cnt);
void UiDevice_CallDisplayList(s32 p0, s32 p1, s32 p2);
void UiDevice_BindTexture(const UnkMat_02069850 *m, u32 *buf, u16 *n);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_GRAPHICS_UI_UIDEVICE_H */
