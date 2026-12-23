#include <nitro/types.h>
#include "libs/DWC/util/util_connect_done.h"
#include "libs/DWC/util/util_common.h"
#include "libs/DWC/util/util_fade.h"
#include "libs/DWC/util/util_gx.h"
#include "libs/DWC/util/util_main.h"
#include "libs/DWC/util/util_setting_list.h"
#include "libs/DWC/util/util_step_bar.h"
#include "libs/DWC/util/util_text.h"
#include "libs/DWC/util/util_top_menu.h"
#include "libs/NitroSDK/gx/gx_load2d.h"

#pragma thumb on

void DWCUtilConnectDone_Init(void) {
    *(u8 *)sTimer_util_connect_done = 0;
    ((s32 (*)())DWCUtilConnectDone_LoadGraphics)(sTimer_util_connect_done, 0);
    DWCUtil_DrawMessage(0x2d);
    DWCUtil_SetState((u32)DWCUtilConnectDone_StartFadeIn);
}

void DWCUtilConnectDone_LoadGraphics(void) {
    DWCUtil_LoadGraphic(data_0210e1bc, (u32)GX_LoadBG2Scr);
    *(volatile u16 *)0x4001008 = ((*(volatile u16 *)0x4001008 & ~3) | 3);
    *(volatile u16 *)0x400100a = ((*(volatile u16 *)0x400100a & ~3) | 3);
    *(volatile u16 *)0x400000a = ((*(volatile u16 *)0x400000a & ~3) | 3);
    *(volatile u16 *)0x400000c = ((*(volatile u16 *)0x400000c & ~3) | 3);
}

void DWCUtilConnectDone_StartFadeIn(void) {
    DWCUtilFade_Start(2, 0, 0x15, 8);
    DWCUtilGx_ShowPlanes(0, 0x15);
    DWCUtil_SetState((u32)DWCUtilConnectDone_WaitFadeIn);
}

void DWCUtilConnectDone_WaitFadeIn(void) {
    s32 t0 = DWCUtilFade_IsActive(0);
    if (t0 == 0) {
        DWCUtil_SetState((u32)DWCUtilConnectDone_Main);
    }
}

void DWCUtilConnectDone_Main(void) {
    DWCUtilConnectDone_CheckTimer();
    DWCUtilConnectDone_unk_020875f0();
}

void DWCUtilConnectDone_unk_020875f0(void) {
}

void DWCUtilConnectDone_StartFadeOut(void) {
    s32 v;
    DWCUtil_GetSceneArgs(NULL, (u8 *)&v);
    if (v != 0) {
        DWCUtilStepBar_Close();
    }
    DWCUtilFade_Start(3, 1, 1, 8);
    DWCUtilFade_Start(3, 0, 0x15, 8);
    DWCUtil_SetState((s32)DWCUtilConnectDone_WaitFadeOut);
}

void DWCUtilConnectDone_WaitFadeOut(void) {
    s32 v;
    if (DWCUtilFade_IsActive(1)) {
        return;
    }
    if (DWCUtilFade_IsActive(0)) {
        return;
    }
    if (!DWCUtilStepBar_IsClosed()) {
        return;
    }
    DWCUtilText_DestroyBgCanvasOfScreen(0);
    DWCUtil_ClearTopMessage();
    DWCUtilGx_HidePlanes(1, 1);
    DWCUtilGx_HidePlanes(0, 0x15);
    DWCUtil_SetTransition(2, 1);
    DWCUtil_GetSceneArgs(NULL, (u8 *)&v);
    if (v == 0) {
        DWCUtil_SetSceneArgs(0, 0);
        DWCUtil_SetState((s32)DWCUtilSettingList_Init);
        return;
    }
    DWCUtil_SetState((s32)DWCUtilTopMenu_Init);
}

#pragma thumb reset

