#include <nitro/types.h>
#include "libs/DWC/util/util_start_test.h"
#include "libs/DWC/util/util_ap_scan.h"
#include "libs/DWC/util/util_common.h"
#include "libs/DWC/util/util_config.h"
#include "libs/DWC/util/util_connect_test.h"
#include "libs/DWC/util/util_fade.h"
#include "libs/DWC/util/util_gx.h"
#include "libs/DWC/util/util_headline.h"
#include "libs/DWC/util/util_main.h"
#include "libs/DWC/util/util_message_box.h"
#include "libs/DWC/util/util_sound.h"
#include "libs/NitroSDK/gx/gx_load2d.h"

#pragma thumb on

void DWCUtilStartTest_Init(void) {
    u32 v;
    DWCUtilApScan_Free();
    DWCUtil_GetSceneArgs(NULL, (u8 *)&v);
    DWCUtilStartTest_LoadGraphics();
    DWCUtil_DrawTopMessage((void *)0x31, (void *)-1, 0);
    if (v != 2) {
        DWCUtilHeadline_ShowConnectionSettings();
    }
    if (v == 1) {
        DWCUtilConfig_Save();
    }
    DWCUtil_SetState((u32)DWCUtilStartTest_StartFadeIn);
}

void DWCUtilStartTest_LoadGraphics(void) {
    DWCUtil_LoadGraphic(data_0210e1d0, (u32)GX_LoadBG2Scr);
    *(volatile u16 *)0x4001008 = ((*(volatile u16 *)0x4001008 & ~3) | 3);
    *(volatile u16 *)0x400100a = ((*(volatile u16 *)0x400100a & ~3) | 3);
    *(volatile u16 *)0x400000a = ((*(volatile u16 *)0x400000a & ~3) | 3);
    *(volatile u16 *)0x400000c = ((*(volatile u16 *)0x400000c & ~3) | 3);
}

void DWCUtilStartTest_StartFadeIn(void) {
    DWCUtilFade_Start(2, 1, 1, 8);
    DWCUtilFade_Start(2, 0, 0x14, 8);
    DWCUtilGx_ShowPlanes(1, 1);
    DWCUtilGx_ShowPlanes(0, 0x14);
    DWCUtil_SetState((u32)DWCUtilStartTest_WaitFadeIn);
}

void DWCUtilStartTest_WaitFadeIn(void) {
    UnkStruct_020fdd18 tab = kMessageIds_util_start_test;
    u32 v;
    if (DWCUtilFade_IsActive(1) == 0 && DWCUtilFade_IsActive(0) == 0) {
        DWCUtil_GetSceneArgs(NULL, (u8 *)&v);
        DWCUtilMessageBox_Open(tab.v[v], 1, 1, -1, 0);
        DWCUtil_SetState((u32)DWCUtilStartTest_Main);
    }
}

void DWCUtilStartTest_Main(void) {
    DWCUtilStartTest_unk_02087830();
    DWCUtilStartTest_unk_02087834();
    s32 t0 = DWCUtilMessageBox_GetResult();
    if (t0 == 0) {
        DWCUtilSound_PlaySe(6);
        DWCUtilMessageBox_Close();
        DWCUtilSound_PlaySe(6);
        DWCUtil_SetState((u32)DWCUtilStartTest_WaitMessageClosed);
    }
}

void DWCUtilStartTest_unk_02087830(void) {
}

void DWCUtilStartTest_unk_02087834(void) {
}

void DWCUtilStartTest_WaitMessageClosed(void) {
    s32 t0 = DWCUtilMessageBox_IsOpen();
    if (t0 == 0) {
        DWCUtilFade_Start(3, 0, 0x14, 8);
        DWCUtil_SetState((u32)DWCUtilStartTest_WaitFadeOut);
    }
}

void DWCUtilStartTest_WaitFadeOut(void) {
    s32 t0 = DWCUtilFade_IsActive(0);
    if (t0 == 0) {
        DWCUtilGx_HidePlanes(0, 0x14);
        DWCUtil_SetTransition(0, 1);
        DWCUtil_SetState((u32)DWCUtilConnectTest_Init);
    }
}

#pragma thumb reset

