#include <nitro/types.h>
#include "libs/DWC/util/util_rakuraku_start.h"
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
#include "libs/DWC/util/util_rakuraku_push1.h"
#include "libs/DWC/util/util_select_method.h"
#include "libs/DWC/util/util_sound.h"
#include "libs/DWC/util/util_text.h"
#include "libs/NitroSDK/gx/gx_load2d.h"
#include "libs/NitroSDK/os/os_thread.h"

#pragma thumb on

s32 DWCUtilRakuRakuStart_IsLidClosed(void) {
    if (((s32)(0x8000 & *(u16 *)0x2ffffa8) >> 0xf) != 0) {
        return 1;
    }
    return 0;
}

void DWCUtilRakuRakuStart_Init(void) {
    sGoNext_util_rakuraku_start = 0;
    DWCUtilRakuRakuStart_LoadGraphics();
    DWCUtilHeadline_ShowConnectionSettings();
    DWCUtil_DrawTopMessage((void *)0x37, (void *)-1, 0);
    DWCUtil_ShowStepBar((void *)2);
    DWCUtil_DrawMessage(0x24);
    DWCUtilIcon_Create(0);
    DWCUtilSound_PlaySe(0xb);
    DWCUtil_SetState((s32)DWCUtilRakuRakuStart_StartFadeIn);
}

void DWCUtilRakuRakuStart_LoadGraphics(void) {
    DWCUtil_LoadGraphic(data_0210e03c, (u32)GX_LoadBG2Char);
    DWCUtil_LoadGraphic(data_0210e054, (u32)GX_LoadBGPltt);
    DWCUtil_LoadGraphic(data_0210e06c, (u32)GX_LoadBG2Scr);
    *(volatile u16 *)0x4001008 = ((*(volatile u16 *)0x4001008 & ~3) | 3);
    *(volatile u16 *)0x400100a = ((*(volatile u16 *)0x400100a & ~3) | 3);
    *(volatile u16 *)0x4000008 = ((*(volatile u16 *)0x4000008 & ~3) | 3);
    *(volatile u16 *)0x400000a = ((*(volatile u16 *)0x400000a & ~3) | 3);
    *(volatile u16 *)0x400000c = ((*(volatile u16 *)0x400000c & ~3) | 3);
}

void DWCUtilRakuRakuStart_StartFadeIn(void) {
    DWCUtilFade_Start(2, 1, 1, 8);
    DWCUtilFade_Start(2, 0, 0x15, 8);
    DWCUtilGx_ShowPlanes(1, 1);
    DWCUtilGx_ShowPlanes(0, 0x15);
    DWCUtil_SetState((u32)DWCUtilRakuRakuStart_WaitFadeIn);
}

void DWCUtilRakuRakuStart_WaitFadeIn(void) {
    s32 t0 = DWCUtilFade_IsActive(1);
    if (t0 == 0) {
        s32 t1 = DWCUtilFade_IsActive(0);
        if (t1 == 0) {
            DWCUtilRakuRakuClient_Start();
            DWCUtil_ShowButtonBar((void *)1);
            DWCUtil_SetState((u32)DWCUtilRakuRakuStart_WaitButtonsOpen);
        }
    }
}

void DWCUtilRakuRakuStart_WaitButtonsOpen(void) {
    s32 t0 = DWCUtilButtonBar_GetPressed();
    if (t0 != -2) {
        ((s32 (*)())DWCUtilButtonBar_EnableInput)(t0, -2);
        DWCUtil_SetState((u32)DWCUtilRakuRakuStart_Main);
    }
}

void DWCUtilRakuRakuStart_Main(void) {
    OS_Sleep(0xa);
    DWCUtilRakuRakuStart_CheckProgress();
    DWCUtilRakuRakuStart_HandleInput();
    DWCUtilRakuRakuStart_unk_02085fc0();
    DWCUtilRakuRakuStart_CheckResult();
}

void DWCUtilRakuRakuStart_HandleInput(void) {
    s32 t0 = DWCUtilInput_IsKeyPressed(2);
    if (t0 != 0) {
        DWCUtilButtonBar_Press(0);
        return;
    }
    s32 t1 = DWCUtilRakuRakuStart_IsLidClosed();
    if (t1 != 0) {
        DWCUtilButtonBar_Press(0);
    }
}

void DWCUtilRakuRakuStart_unk_02085fc0(void) {
}

void DWCUtilRakuRakuStart_CheckResult(void) {
    s32 t0 = DWCUtilButtonBar_GetPressed();
    if (t0 == 0) {
        DWCUtilSound_StopSe();
        DWCUtilSound_PlaySe(7);
        DWCUtil_SetState((u32)DWCUtilRakuRakuStart_BeginClose);
    }
}

void DWCUtilRakuRakuStart_BeginClose(void) {
    DWCUtilButtonBar_DisableInput();
    DWCUtilFade_StartTimer(8);
    DWCUtil_SetState((u32)DWCUtilRakuRakuStart_StartFadeOut);
}

void DWCUtilRakuRakuStart_StartFadeOut(void) {
    s32 t0 = DWCUtilFade_IsActive(1);
    if (t0 == 0) {
        s32 t1 = *(u8 *)((u8 *)&sGoNext_util_rakuraku_start);
        if (t1 == 0) {
            ((s32 (*)())DWCUtilButtonBar_Close)(t1);
        }
        if (*(u8 *)((u8 *)&sGoNext_util_rakuraku_start) == 0) {
            DWCUtilFade_Start(3, 1, 1, 8);
        }
        DWCUtilFade_Start(3, 0, 0x14, 8);
        DWCUtil_SetState((u32)DWCUtilRakuRakuStart_WaitFadeOut);
    }
}

void DWCUtilRakuRakuStart_WaitFadeOut(void) {
    s32 z;
    if (DWCUtilFade_IsActive(0)) {
        return;
    }
    if (sGoNext_util_rakuraku_start == 0 && DWCUtilFade_IsActive(1)) {
        return;
    }
    if (!DWCUtilButtonBar_IsClosed()) {
        return;
    }
    DWCUtilIcon_Destroy();
    DWCUtilText_DestroyBgCanvasOfScreen(0);
    if (sGoNext_util_rakuraku_start == 0) {
        DWCUtil_ClearTopMessage();
        DWCUtilGx_HidePlanes(1, 1);
    }
    z = 0;
    DWCUtilGx_HidePlanes(0, 0x15);
    if (sGoNext_util_rakuraku_start == 0) {
        DWCUtilRakuRakuClient_Stop();
        DWCUtil_SetTransition(2, 1);
        DWCUtil_SetState((s32)DWCUtilSelectMethod_Init);
        return;
    }
    DWCUtil_SetTransition(z, z);
    DWCUtil_SetState((s32)DWCUtilRakuRakuPush1_Init);
}

void DWCUtilRakuRakuStart_CheckProgress(void) {
    switch (DWCUtilRakuRakuClient_GetResult()) {
    case 1:
        sGoNext_util_rakuraku_start = 1;
        DWCUtil_SetState((s32)DWCUtilRakuRakuStart_BeginClose);
        break;
    case 4:
        sGoNext_util_rakuraku_start = 0;
        DWCUtilSound_StopSe();
        DWCUtilSound_PlaySe(9);
        DWCUtilMessageBox_Open(0xd, 1, 1, -1, 0);
        DWCUtilButtonBar_DisableInput();
        DWCUtil_SetState((s32)DWCUtilRakuRakuStart_WaitMessageResult);
        break;
    }
}

void DWCUtilRakuRakuStart_WaitMessageResult(void) {
    s32 t0 = DWCUtilMessageBox_GetResult();
    if (t0 == 0) {
        DWCUtilSound_PlaySe(6);
        DWCUtilMessageBox_Close();
        DWCUtil_SetState((u32)DWCUtilRakuRakuStart_WaitMessageClosed);
    }
}

void DWCUtilRakuRakuStart_WaitMessageClosed(void) {
    s32 t0 = DWCUtilMessageBox_IsOpen();
    if (t0 == 0) {
        DWCUtil_SetState((u32)DWCUtilRakuRakuStart_BeginClose);
    }
}

#pragma thumb reset

