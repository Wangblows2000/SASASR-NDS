#include <nitro/types.h>
#include "engine/Graphics/Display.h"
#include "engine/Graphics/ScreenFade.h"
#include "engine/Graphics/Ui/UiTextureList.h"
#include "engine/Movie/Movie.h"
#include "engine/Sprite/BgVram.h"
#include "engine/Sprite/ObjVram.h"
#include "engine/Sprite/PaletteInfo.h"
#include "engine/Sprite/SpriteRenderer.h"
#include "game/Menu/ScriptNetwork.h"
#include "game/Menu/TextureSetupQueue.h"
#include "game/Network/NetManager.h"
#include "game/Racer/Racer.h"
#include "libs/NitroSDK/fx/fx_mtx44.h"
#include "libs/NitroSDK/gx/gx.h"
#include "libs/NitroSDK/gx/gx_g3x.h"
#include "libs/NitroSDK/gx/gx_vramcnt.h"
#include "libs/NitroSDK/os/os_interrupt.h"
#include "libs/NitroSDK/os/os_system.h"
#include "libs/NitroSDK/os/os_tick.h"
#include "libs/NitroSDK/os/os_valarm.h"
#include "libs/NitroSystem/g3d/gecom.h"
#ifdef PLATFORM_DC
#include "local_session.h"
#endif

typedef struct UnkStruct_02114fcc_Display_EndFrame UnkStruct_02114fcc_Display_EndFrame;
typedef struct UnkStruct_02114fcc_Display_OnVBlankDualScreen UnkStruct_02114fcc_Display_OnVBlankDualScreen;

struct UnkStruct_02114fcc_Display_EndFrame {
    u8 unk0;
    u8 unk1;
    u8 unk2;
};

struct UnkStruct_02114fcc_Display_OnVBlankDualScreen {
    u8 f0;
    u8 swapped; /* 0x01 */
    u8 pending; /* 0x02 */
};

#pragma thumb on

void Display_SetClearColor(s32 p0, s32 p1) {
    G3X_SetClearColor(p1, 1, 0x7fff, 0x3f, 0);
}

void Display_SetFog(void *self, void *p, u32 color, s32 offset, s32 n) {
    if (n < 0) n = 0;
    if (n > 10) n = 10;
    G3X_SetFog((s32)p, 0, n, offset);
    *(vu32 *)DSREG(0x04000358) = color | 0x1f0000;
}

void Display_ResetVramManagers(void) {
    s32 t0 = ((s32 (*)())GX_GetSizeOfBG)();
    BgVram_Init(1, t0);
    s32 t1 = ((s32 (*)())GX_GetSizeOfSubBG)();
    BgVram_Init(2, t1);
    s32 t2 = ((s32 (*)())GX_GetSizeOfOBJ)();
    ObjVram_Init(1, t2);
    s32 t3 = ((s32 (*)())GX_GetSizeOfSubOBJ)();
    ObjVram_Init(2, t3);
    PaletteSlots_Init(1, 1);
    PaletteSlots_Init(2, 1);
    SpriteRenderer_Init();
}

void Display_EnableDualScreen(void) {
    u16 old;
    OS_EnableIrqMask(1);
    old = *(vu16 *)DSREG(0x04000208);
    *(vu16 *)DSREG(0x04000208) = 1;
    *(vu32 *)DSREG(0x04000000) = (*(vu32 *)DSREG(0x04000000) & ~0x1f00) | 0x1100;
    *(vu32 *)DSREG(0x04001000) = (*(vu32 *)DSREG(0x04001000) & ~0x1f00) | 0x1100;
    (*(u8 *)&gDisplayState) = 1;
    OS_SetIrqFunction(1, Display_OnVBlankDualScreen);
}

#pragma thumb reset

#define REG_VCOUNT     (*(vu16 *)DSREG(0x04000006))
#define REG_DISP3DCNT  (*(vu32 *)DSREG(0x04000600))
#define REG_POWCNT     (*(vu16 *)DSREG(0x04000304))
#define REG_DISPCAPCNT (*(vu32 *)DSREG(0x04000064))
#define REG_DB_DISPCNT (*(vu32 *)DSREG(0x04001000))
#define REG_DB_BG2CNT  (*(vu16 *)DSREG(0x0400100c))

#pragma thumb on

static inline s32 GetVCount_020390d4(void)
{
    return REG_VCOUNT;
}

void Display_OnVBlankDualScreen(void)
{
    if (gScreenFade != NULL) {
        ScreenFade_ApplyBlend(gScreenFade);
    }
    while (GetVCount_020390d4() <= 0xc1) {
        OS_SpinWaitSysCycles(0x188);
    }
    UiVramQueue_Upload();
    if (gTextureSetupQueue != NULL) {
        TextureSetupQueue_Update((UnkStruct_0204a04c *)gTextureSetupQueue);
    }
    if (!(REG_DISP3DCNT & 0x08000000) && (*(UnkStruct_02114fcc_Display_OnVBlankDualScreen *)&gDisplayState).pending) {
        if ((*(UnkStruct_02114fcc_Display_OnVBlankDualScreen *)&gDisplayState).swapped) {
            REG_POWCNT = (u16)(REG_POWCNT & ~0x8000);
            GX_ResetBankForSubBG();
            GX_SetBankForSubOBJ(8);
            GX_SetBankForLCDC(4);
            REG_DISPCAPCNT = 0x81320010;
            GX_SetGraphicsMode(0xa, 0, 1);
            GXS_SetGraphicsMode(5);
            REG_DB_DISPCNT = (REG_DB_DISPCNT & ~0x1f00) | 0x1000;
        } else {
            REG_POWCNT = (u16)(REG_POWCNT | 0x8000);
            GX_ResetBankForSubOBJ();
            GX_SetBankForSubBG(4);
            GX_SetBankForLCDC(8);
            REG_DISPCAPCNT = 0x81330010;
            GX_SetGraphicsMode(0xe, 0, 1);
            GXS_SetGraphicsMode(5);
            REG_DB_DISPCNT = (REG_DB_DISPCNT & ~0x1f00) | 0x400;
            REG_DB_BG2CNT = (u16)((REG_DB_BG2CNT & 0x43) | 0x4084);
            REG_DB_BG2CNT = (u16)(REG_DB_BG2CNT & ~3);
            REG_DB_BG2CNT = (u16)(REG_DB_BG2CNT & 0xffbf);
        }
        (*(UnkStruct_02114fcc_Display_OnVBlankDualScreen *)&gDisplayState).swapped = !(*(UnkStruct_02114fcc_Display_OnVBlankDualScreen *)&gDisplayState).swapped;
        (*(UnkStruct_02114fcc_Display_OnVBlankDualScreen *)&gDisplayState).pending = 0;
    }
    *(vu32 *)((u32)OS_IRQTable + 0x3ff8) |= 1;
}

void Display_UpdateProjection(Display *self) {
    u16 idx = (u16)(((s64)self->fovy * 0x28be60db9391ULL + 0x80000000000ULL) >> 44);
#ifdef PLATFORM_DC
    s32 sine = FX_SinCosTable_[(idx >> 4) * 2], cosine = FX_SinCosTable_[(idx >> 4) * 2 + 1], aspect = 0x1555;
    LocalSplit_Projection(&sine, &cosine, &aspect);
    MTX_PerspectiveW(sine, cosine, aspect, self->nearClip, self->farClip, kProjectionScaleW, (Mtx44_020cd588 *)((u8 *)&data_027e00a4));
#else
    MTX_PerspectiveW(FX_SinCosTable_[(idx >> 4) * 2], FX_SinCosTable_[(idx >> 4) * 2 + 1], 0x1555, self->nearClip, self->farClip, kProjectionScaleW, (Mtx44_020cd588 *)((u8 *)&data_027e00a4));
#endif
    data_027e011c.flags |= 1;
}

void Display_BeginFrame(u8 *p0) {
    G3X_Reset();
    *(u32 *)((u8 *)p0 + 0x4) = 0x14;
}

void Display_EndFrame(Display *self) {
    ((void (*)(Display *))NNS_G3dGeWaitSendDL)(self);
    if ((*(UnkStruct_02114fcc_Display_EndFrame *)&gDisplayState).unk0 == 0) {
        self->polygonCount = *(vu16 *)DSREG(0x04000604);
        self->vertexCount = *(vu16 *)DSREG(0x04000606);
        *(vu32 *)DSREG(0x04000540) = 3;
        OS_WaitVBlankIntr();
        self->frameTick = OS_GetTick();
        NetManager_Update((*(void * *)data_027e018c));
        return;
    }
    if (self->unk_14) {
        self->unk_14 = 0;
        if (self->vblankCount == 0) OS_WaitVBlankIntr();
        self->vblankCount = -1;
    }
    self->polygonCount = *(vu16 *)DSREG(0x04000604);
    self->vertexCount = *(vu16 *)DSREG(0x04000606);
    *(vu32 *)DSREG(0x04000540) = 3;
    (*(UnkStruct_02114fcc_Display_EndFrame *)&gDisplayState).unk2 = 1;
    OS_WaitVBlankIntr();
    self->frameTick = OS_GetTick();
    NetManager_Update((*(void * *)data_027e018c));
}

void Display_unk_02039328(void) {
}

#pragma thumb reset

