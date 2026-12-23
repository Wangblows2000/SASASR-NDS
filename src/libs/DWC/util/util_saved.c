#include <nitro/types.h>
#include "libs/DWC/util/util_saved.h"
#include "libs/DWC/util/util_common.h"
#include "libs/DWC/util/util_config.h"
#include "libs/DWC/util/util_connection.h"
#include "libs/DWC/util/util_fade.h"
#include "libs/DWC/util/util_gx.h"
#include "libs/DWC/util/util_headline.h"
#include "libs/DWC/util/util_main.h"
#include "libs/DWC/util/util_message_box.h"
#include "libs/NitroSDK/gx/gx_load2d.h"

#pragma thumb on

void DWCUtilSaved_Init(void) {
    DWCUtilSaved_LoadGraphics();
    DWCUtilHeadline_ShowConnectionSettings();
    DWCUtilConfig_Save();
    DWCUtil_SetState((u32)DWCUtilSaved_StartFadeIn);
}

void DWCUtilSaved_LoadGraphics(void) {
    DWCUtil_LoadGraphic(data_0210dfbc, (u32)GX_LoadBG2Char);
    DWCUtil_LoadGraphic(data_0210dfd4, (u32)GX_LoadBGPltt);
    DWCUtil_LoadGraphic(data_0210dfec, (u32)GX_LoadBG2Scr);
    *(volatile u16 *)0x4001008 = ((*(volatile u16 *)0x4001008 & ~3) | 3);
    *(volatile u16 *)0x400100a = ((*(volatile u16 *)0x400100a & ~3) | 3);
    *(volatile u16 *)0x400000a = ((*(volatile u16 *)0x400000a & ~3) | 3);
    *(volatile u16 *)0x400000c = ((*(volatile u16 *)0x400000c & ~3) | 3);
}

void DWCUtilSaved_StartFadeIn(void) {
    DWCUtilFade_Start(2, 1, 1, 8);
    DWCUtilFade_Start(2, 0, 0x14, 8);
    DWCUtilGx_ShowPlanes(1, 1);
    DWCUtilGx_ShowPlanes(0, 0x14);
    DWCUtil_SetState((u32)DWCUtilSaved_WaitFadeIn);
}

void DWCUtilSaved_WaitFadeIn(void) {
    s32 t0 = DWCUtilFade_IsActive(1);
    if (t0 == 0) {
        s32 t1 = DWCUtilFade_IsActive(0);
        if (t1 == 0) {
            DWCUtilMessageBox_Open(0x44, 5, 1, -1, 0);
            DWCUtil_SetState((u32)DWCUtilSaved_Main);
        }
    }
}

void DWCUtilSaved_Main(void) {
    DWCUtilSaved_unk_02085674();
    DWCUtilSaved_unk_02085678();
    s32 t0 = DWCUtilMessageBox_IsOpen();
    if (t0 == 0) {
        DWCUtil_SetState((u32)DWCUtilSaved_StartFadeOut);
    }
}

void DWCUtilSaved_unk_02085674(void) {
}

void DWCUtilSaved_unk_02085678(void) {
}

void DWCUtilSaved_StartFadeOut(void) {
    DWCUtilFade_Start(3, 1, 1, 8);
    DWCUtilFade_Start(3, 0, 0x14, 8);
    DWCUtil_SetState((u32)DWCUtilSaved_WaitFadeOut);
}

void DWCUtilSaved_WaitFadeOut(void) {
    s32 t0 = DWCUtilFade_IsActive(1);
    if (t0 == 0) {
        s32 t1 = DWCUtilFade_IsActive(0);
        if (t1 == 0) {
            DWCUtil_ClearTopMessage();
            DWCUtilGx_HidePlanes(1, 1);
            DWCUtilGx_HidePlanes(0, 0x14);
            DWCUtil_SetTransition(2, 1);
            DWCUtil_SetState((u32)DWCUtilConnection_Init);
        }
    }
}

#pragma thumb reset

