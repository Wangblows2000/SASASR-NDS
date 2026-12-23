#ifndef ENGINE_GRAPHICS_DISPLAY_H
#define ENGINE_GRAPHICS_DISPLAY_H

#include <nitro/types.h>
#include "base.h"
#include "game/Camera/Camera.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef struct Display Display;
typedef struct DisplayState DisplayState;
typedef union MtxFx44 MtxFx44;
typedef struct TextureSetupQueue TextureSetupQueue;
typedef struct UnkStruct_027e011c_Display_UpdateProjection UnkStruct_027e011c_Display_UpdateProjection;

struct Display {
    /* 000 */ u32 unk_00;
    /* 004 */ s32 polygonId;  /* counter: 14 at the start of a frame, +1 for each translucent object, used modulo 3f */
    /* 008 */ fx32 fovy;  /* angle in radians; its sine and cosine go straight to the projection function, so it is half of the full angle */
    /* 00c */ u8 pad_c[0x8];
    /* 014 */ u8 unk_14;  /* read by Display_EndFrame in dual screen mode only */
    /* 015 */ u8 pad_15[0x3];
    /* 018 */ s32 vblankCount;  /* set to -1 by Display_EndFrame when unk_14 was set */
    /* 01c */ s64 frameTick;
    /* 024 */ fx32 nearClip;
    /* 028 */ fx32 farClip;
    /* 02c */ s32 polygonCount;  /* of the last frame */
    /* 030 */ s32 vertexCount;
};

struct DisplayState {
    /* 000 */ u8 dualScreen;  /* also the "UI active" flag of ScreenManager */
    /* 001 */ u8 isSwapped;  /* which screen shows the 3D engine */
    /* 002 */ u8 swapPending;
    /* 003 */ u8 pad_3[0x1];
    /* 004 */ u32 texVramUsed;  /* Display_AllocTexVram, limit 80000 */
};

struct UnkStruct_027e011c_Display_UpdateProjection { u8 unk0[0x68]; u32 flags; };

#ifdef __cplusplus
extern "C" {
#endif

extern s32 kProjectionScaleW;
extern void (*NNS_GfdDefaultFuncFreeTexVram)(u32);
extern DisplayState gDisplayState;
extern u16 sToonTable[];
extern u8 sShininessTable[];
extern TextureSetupQueue *gTextureSetupQueue;
extern u8 OS_IRQTable[];
extern MtxFx44 data_027e00a4;
extern UnkStruct_027e011c_Display_UpdateProjection data_027e011c;

u32 Display_AllocTexVram(u32 size);
s32 Display_FreeTexVram(void);
void Display_ctor(u8 *p0);
void Display_OnVBlank(void);
void Display_Init(s32 p0);
void Display_Reset(Display *o);
void Display_SetClearColor(s32 p0, s32 p1);
void Display_SetFog(void *self, void *p, u32 color, s32 unused, s32 n);
void Display_ResetVramManagers(void);
void Display_EnableDualScreen(void);
void Display_OnVBlankDualScreen(void);
void Display_UpdateProjection(Display *self);
void Display_BeginFrame(u8 *p0);
void Display_EndFrame(Display *self);
void Display_unk_02039328(void);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_GRAPHICS_DISPLAY_H */
