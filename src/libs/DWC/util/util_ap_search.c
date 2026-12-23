#include <nitro/types.h>
#include "libs/DWC/util/util_ap_search.h"
#include "libs/DWC/util/util_ap_list.h"
#include "libs/DWC/util/util_ap_scan.h"
#include "libs/DWC/util/util_button_bar.h"
#include "libs/DWC/util/util_common.h"
#include "libs/DWC/util/util_config.h"
#include "libs/DWC/util/util_fade.h"
#include "libs/DWC/util/util_gx.h"
#include "libs/DWC/util/util_headline.h"
#include "libs/DWC/util/util_icon.h"
#include "libs/DWC/util/util_input.h"
#include "libs/DWC/util/util_main.h"
#include "libs/DWC/util/util_message_box.h"
#include "libs/DWC/util/util_select_method.h"
#include "libs/DWC/util/util_sound.h"
#include "libs/DWC/util/util_text.h"
#include "libs/NitroSDK/gx/gx_load2d.h"

typedef struct UnkStruct_0208897c_DWCUtilApSearch_WaitFadeOut UnkStruct_0208897c_DWCUtilApSearch_WaitFadeOut;

struct UnkStruct_0208897c_DWCUtilApSearch_WaitFadeOut {
    u8 pad0[0xf4];
    u8 ff4;
};

#pragma thumb on

void DWCUtilApSearch_Init(void) {
    sState_util_ap_search.timer = 0;
    sState_util_ap_search.result = 0;
    DWCUtilApSearch_LoadGraphics();
    DWCUtil_DrawTopMessage((void *)0x33, (void *)-1, 0);
    DWCUtilHeadline_ShowConnectionSettings();
    DWCUtil_ShowStepBar((void *)2);
    DWCUtil_DrawMessage(0x33);
    DWCUtilIcon_Create(0);
    DWCUtilApScan_Alloc();
    DWCUtilApScan_Start();
    DWCUtilSound_PlaySe(0xa);
    DWCUtil_SetState((s32)DWCUtilApSearch_StartFadeIn);
}

void DWCUtilApSearch_LoadGraphics(void) {
    DWCUtil_LoadGraphic(data_0210e080, (u32)GX_LoadBG2Char);
    DWCUtil_LoadGraphic(data_0210e098, (u32)GX_LoadBGPltt);
    DWCUtil_LoadGraphic(data_0210e0b0, (u32)GX_LoadBG2Scr);
    *(volatile u16 *)0x4001008 = ((*(volatile u16 *)0x4001008 & ~3) | 3);
    *(volatile u16 *)0x400100a = ((*(volatile u16 *)0x400100a & ~3) | 3);
    *(volatile u16 *)0x4000008 = ((*(volatile u16 *)0x4000008 & ~3) | 3);
    *(volatile u16 *)0x400000a = ((*(volatile u16 *)0x400000a & ~3) | 3);
    *(volatile u16 *)0x400000c = ((*(volatile u16 *)0x400000c & ~3) | 3);
}

void DWCUtilApSearch_StartFadeIn(void) {
    DWCUtilFade_Start(2, 1, 1, 8);
    DWCUtilFade_Start(2, 0, 0x15, 8);
    DWCUtilGx_ShowPlanes(1, 1);
    DWCUtilGx_ShowPlanes(0, 0x15);
    DWCUtil_SetState((u32)DWCUtilApSearch_WaitFadeIn);
}

void DWCUtilApSearch_WaitFadeIn(void) {
    s32 t0 = DWCUtilFade_IsActive(1);
    if (t0 == 0) {
        s32 t1 = DWCUtilFade_IsActive(0);
        if (t1 == 0) {
            DWCUtil_ShowButtonBar((void *)1);
            DWCUtil_SetState((u32)DWCUtilApSearch_WaitButtonsOpen);
        }
    }
}

void DWCUtilApSearch_WaitButtonsOpen(void) {
    s32 t0 = DWCUtilButtonBar_GetPressed();
    if (t0 != -2) {
        ((s32 (*)())DWCUtilButtonBar_EnableInput)(t0, -2);
        DWCUtil_SetState((u32)DWCUtilApSearch_Main);
    }
}

void DWCUtilApSearch_Main(void) {
    DWCUtilApSearch_HandleInput();
    DWCUtilApSearch_unk_0208638c();
    DWCUtilApSearch_CheckResult();
    DWCUtilApSearch_CheckScan();
}

void DWCUtilApSearch_CheckScan(void) {
    DWCUtilApEntry *list;
    s32 n;
    s32 i;
    sState_util_ap_search.timer++;
    if (sState_util_ap_search.timer < 300) {
        return;
    }
    DWCUtilSound_StopSe();
    n = DWCUtilApScan_GetResults(&list);
    if (n == 0) {
        sState_util_ap_search.result = 2;
        DWCUtilMessageBox_Open(0xf, 1, 1, -1, 0);
        DWCUtilSound_PlaySe(0x12);
        DWCUtilButtonBar_DisableInput();
        DWCUtil_SetState((s32)DWCUtilApSearch_WaitMessageResult);
        return;
    }
    for (i = 0; i < n; i++) {
        if (list[i].security != 2) {
            break;
        }
    }
    if (i == n) {
        sState_util_ap_search.result = 3;
        DWCUtilMessageBox_Open(0xe, 1, 1, -1, 0);
        DWCUtilSound_PlaySe(0x12);
        DWCUtilButtonBar_DisableInput();
        DWCUtil_SetState((s32)DWCUtilApSearch_WaitMessageResult);
        return;
    }
    sState_util_ap_search.result = 1;
    DWCUtilSound_PlaySe(0xf);
    DWCUtil_SetState((s32)DWCUtilApSearch_BeginClose);
}

void DWCUtilApSearch_HandleInput(void) {
    s32 t0 = DWCUtilInput_IsKeyPressed(2);
    if (t0 != 0) {
        DWCUtilSound_StopSe();
        DWCUtilButtonBar_Press(0);
    }
}

void DWCUtilApSearch_unk_0208638c(void) {
}

void DWCUtilApSearch_CheckResult(void) {
    s32 t0 = DWCUtilButtonBar_GetPressed();
    if (t0 == 0) {
        DWCUtilSound_StopSe();
        DWCUtilSound_PlaySe(7);
        DWCUtil_SetState((u32)DWCUtilApSearch_BeginClose);
    }
}

void DWCUtilApSearch_BeginClose(void) {
    DWCUtilButtonBar_DisableInput();
    DWCUtilFade_StartTimer(8);
    DWCUtil_SetState((u32)DWCUtilApSearch_StartFadeOut);
}

void DWCUtilApSearch_StartFadeOut(void) {
    s32 t0 = DWCUtilFade_IsActive(1);
    if (t0 == 0) {
        DWCUtilButtonBar_Close();
        DWCUtilFade_Start(3, 1, 1, 8);
        DWCUtilFade_Start(3, 0, 0x15, 8);
        DWCUtil_SetState((u32)DWCUtilApSearch_WaitFadeOut);
    }
}

void DWCUtilApSearch_WaitFadeOut(void) {
    if (DWCUtilFade_IsActive(1)) {
        return;
    }
    if (DWCUtilFade_IsActive(0)) {
        return;
    }
    if (!DWCUtilButtonBar_IsClosed()) {
        return;
    }
    while (!DWCUtilApScan_Stop()) {
    }
    DWCUtilIcon_Destroy();
    DWCUtilText_DestroyBgCanvasOfScreen(0);
    DWCUtil_ClearTopMessage();
    DWCUtilGx_HidePlanes(1, 1);
    DWCUtilGx_HidePlanes(0, 0x15);
    if (sState_util_ap_search.result != 1) {
        DWCUtilApScan_Free();
        DWCUtilConfig_BeginEdit(((UnkStruct_0208897c_DWCUtilApSearch_WaitFadeOut * (*)(void))DWCUtilConfig_GetEdited)()->ff4);
        DWCUtil_SetTransition(2, 1);
        DWCUtil_SetState((s32)DWCUtilSelectMethod_Init);
        return;
    }
    DWCUtil_SetTransition(0, 1);
    DWCUtil_SetSceneArgs(0, 0);
    DWCUtil_SetState((s32)DWCUtilApList_Init);
}

void DWCUtilApSearch_WaitMessageResult(void) {
    s32 t0 = DWCUtilMessageBox_GetResult();
    if (t0 == 0) {
        DWCUtilSound_PlaySe(6);
        DWCUtilMessageBox_Close();
        DWCUtil_SetState((u32)DWCUtilApSearch_WaitMessageClosed);
    }
}

void DWCUtilApSearch_WaitMessageClosed(void) {
    s32 t0 = DWCUtilMessageBox_IsOpen();
    if (t0 == 0) {
        DWCUtil_SetState((u32)DWCUtilApSearch_BeginClose);
    }
}

#pragma thumb reset

