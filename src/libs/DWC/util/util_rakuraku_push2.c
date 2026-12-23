#include <nitro/types.h>
#include "libs/DWC/util/util_rakuraku_push2.h"
#include "libs/DWC/util/util_button_bar.h"
#include "libs/DWC/util/util_common.h"
#include "libs/DWC/util/util_fade.h"
#include "libs/DWC/util/util_gx.h"
#include "libs/DWC/util/util_headline.h"
#include "libs/DWC/util/util_icon.h"
#include "libs/DWC/util/util_input.h"
#include "libs/DWC/util/util_main.h"
#include "libs/DWC/util/util_message_box.h"
#include "libs/DWC/util/util_rakuraku_client.h"
#include "libs/DWC/util/util_rakuraku_done.h"
#include "libs/DWC/util/util_select_method.h"
#include "libs/DWC/util/util_sound.h"
#include "libs/DWC/util/util_text.h"
#include "libs/NitroSDK/gx/gx_load2d.h"
#include "libs/NitroSDK/os/os_thread.h"

#pragma thumb on

s32 DWCUtilRakuRakuPush2_IsLidClosed(void) {
    if (((s32)(0x8000 & *(u16 *)0x2ffffa8) >> 0xf) != 0) {
        return 1;
    }
    return 0;
}

void DWCUtilRakuRakuPush2_Init(void) {
    *(u8 *)sGoNext_util_rakuraku_push2 = 0;
    ((s32 (*)())DWCUtilRakuRakuPush2_LoadGraphics)(sGoNext_util_rakuraku_push2, 0);
    DWCUtilHeadline_ShowConnectionSettings();
    DWCUtil_DrawMessage(0x2a);
    DWCUtilIcon_Create(2);
    DWCUtil_SetState((u32)DWCUtilRakuRakuPush2_StartFadeIn);
}

void DWCUtilRakuRakuPush2_LoadGraphics(void) {
    DWCUtil_LoadGraphic(data_0210e014, (u32)GX_LoadBG2Scr);
    *(volatile u16 *)0x4001008 = ((*(volatile u16 *)0x4001008 & ~3) | 3);
    *(volatile u16 *)0x400100a = ((*(volatile u16 *)0x400100a & ~3) | 3);
    *(volatile u16 *)0x4000008 = ((*(volatile u16 *)0x4000008 & ~3) | 3);
    *(volatile u16 *)0x400000a = ((*(volatile u16 *)0x400000a & ~3) | 3);
    *(volatile u16 *)0x400000c = ((*(volatile u16 *)0x400000c & ~3) | 3);
}

void DWCUtilRakuRakuPush2_StartFadeIn(void) {
    DWCUtilFade_Start(2, 0, 0x15, 8);
    DWCUtilGx_ShowPlanes(0, 0x15);
    DWCUtil_SetState((u32)DWCUtilRakuRakuPush2_WaitFadeIn);
}

void DWCUtilRakuRakuPush2_WaitFadeIn(void) {
    s32 t0 = DWCUtilFade_IsActive(0);
    if (t0 == 0) {
        DWCUtil_ShowButtonBar((void *)1);
        DWCUtil_SetState((u32)DWCUtilRakuRakuPush2_WaitButtonsOpen);
    }
}

void DWCUtilRakuRakuPush2_WaitButtonsOpen(void) {
    s32 t0 = DWCUtilButtonBar_GetPressed();
    if (t0 != -2) {
        ((s32 (*)())DWCUtilButtonBar_EnableInput)(t0, -2);
        DWCUtil_SetState((u32)DWCUtilRakuRakuPush2_Main);
    }
}

void DWCUtilRakuRakuPush2_Main(void) {
    OS_Sleep(0xa);
    DWCUtilRakuRakuPush2_CheckProgress();
    DWCUtilRakuRakuPush2_HandleInput();
    DWCUtilRakuRakuPush2_unk_02085b00();
    DWCUtilRakuRakuPush2_CheckResult();
}

void DWCUtilRakuRakuPush2_HandleInput(void) {
    s32 t0 = DWCUtilInput_IsKeyPressed(2);
    if (t0 != 0) {
        DWCUtilButtonBar_Press(0);
        return;
    }
    s32 t1 = DWCUtilRakuRakuPush2_IsLidClosed();
    if (t1 != 0) {
        DWCUtilButtonBar_Press(0);
    }
}

void DWCUtilRakuRakuPush2_unk_02085b00(void) {
}

void DWCUtilRakuRakuPush2_CheckResult(void) {
    s32 t0 = DWCUtilButtonBar_GetPressed();
    if (t0 == 0) {
        DWCUtilSound_StopSe();
        DWCUtilSound_PlaySe(7);
        DWCUtil_SetState((u32)DWCUtilRakuRakuPush2_BeginClose);
    }
}

void DWCUtilRakuRakuPush2_BeginClose(void) {
    DWCUtilButtonBar_DisableInput();
    DWCUtilFade_StartTimer(8);
    DWCUtil_SetState((u32)DWCUtilRakuRakuPush2_StartFadeOut);
}

void DWCUtilRakuRakuPush2_StartFadeOut(void) {
    s32 t0 = DWCUtilFade_IsActive(1);
    if (t0 == 0) {
        DWCUtilButtonBar_Close();
        if (*(u8 *)sGoNext_util_rakuraku_push2 == 0) {
            DWCUtilFade_Start(3, 1, 1, 8);
        }
        DWCUtilFade_Start(3, 0, 0x15, 8);
        DWCUtil_SetState((u32)DWCUtilRakuRakuPush2_WaitFadeOut);
    }
}

void DWCUtilRakuRakuPush2_WaitFadeOut(void) {
    if (DWCUtilFade_IsActive(0)) {
        return;
    }
    if ((*(u8 *)sGoNext_util_rakuraku_push2) == 0 && DWCUtilFade_IsActive(1)) {
        return;
    }
    if (!DWCUtilButtonBar_IsClosed()) {
        return;
    }
    DWCUtilIcon_Destroy();
    DWCUtilText_DestroyBgCanvasOfScreen(0);
    if ((*(u8 *)sGoNext_util_rakuraku_push2) == 0) {
        DWCUtil_ClearTopMessage();
        DWCUtilGx_HidePlanes(1, 1);
    }
    DWCUtilRakuRakuClient_Stop();
    if ((*(u8 *)sGoNext_util_rakuraku_push2) == 0) {
        DWCUtil_SetTransition(2, 1);
        DWCUtil_SetState((s32)DWCUtilSelectMethod_Init);
        return;
    }
    DWCUtil_SetTransition(0, 0);
    DWCUtil_SetState((s32)DWCUtilRakuRakuDone_Init);
}

void DWCUtilRakuRakuPush2_CheckProgress(void) {
    switch (DWCUtilRakuRakuClient_GetResult()) {
    case 3:
        (*(u8 *)sGoNext_util_rakuraku_push2) = 1;
        DWCUtilSound_StopSe();
        DWCUtilRakuRakuClient_SaveSettings();
        DWCUtil_SetState((s32)DWCUtilRakuRakuPush2_BeginClose);
        break;
    case 4:
        (*(u8 *)sGoNext_util_rakuraku_push2) = 0;
        DWCUtilSound_StopSe();
        DWCUtilSound_PlaySe(9);
        DWCUtilMessageBox_Open(0xd, 1, 1, -1, 0);
        DWCUtilButtonBar_DisableInput();
        DWCUtil_SetState((s32)DWCUtilRakuRakuPush2_WaitMessageResult);
        break;
    case 5:
        (*(u8 *)sGoNext_util_rakuraku_push2) = 0;
        DWCUtilSound_StopSe();
        DWCUtilSound_PlaySe(0x12);
        DWCUtilMessageBox_Open(0xe, 1, 1, -1, 0);
        DWCUtilButtonBar_DisableInput();
        DWCUtil_SetState((s32)DWCUtilRakuRakuPush2_WaitMessageResult);
        break;
    }
}

void DWCUtilRakuRakuPush2_WaitMessageResult(void) {
    s32 t0 = DWCUtilMessageBox_GetResult();
    if (t0 == 0) {
        DWCUtilSound_PlaySe(6);
        DWCUtilMessageBox_Close();
        DWCUtil_SetState((u32)DWCUtilRakuRakuPush2_WaitMessageClosed);
    }
}

void DWCUtilRakuRakuPush2_WaitMessageClosed(void) {
    s32 t0 = DWCUtilMessageBox_IsOpen();
    if (t0 == 0) {
        DWCUtil_SetState((u32)DWCUtilRakuRakuPush2_BeginClose);
    }
}

#pragma thumb reset

