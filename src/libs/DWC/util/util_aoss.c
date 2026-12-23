#include <nitro/types.h>
#include "libs/DWC/util/util_aoss.h"
#include "libs/DWC/util/util_aoss_client.h"
#include "libs/DWC/util/util_aoss_done.h"
#include "libs/DWC/util/util_button_bar.h"
#include "libs/DWC/util/util_common.h"
#include "libs/DWC/util/util_fade.h"
#include "libs/DWC/util/util_gx.h"
#include "libs/DWC/util/util_headline.h"
#include "libs/DWC/util/util_icon.h"
#include "libs/DWC/util/util_input.h"
#include "libs/DWC/util/util_main.h"
#include "libs/DWC/util/util_message_box.h"
#include "libs/DWC/util/util_select_method.h"
#include "libs/DWC/util/util_sound.h"
#include "libs/DWC/util/util_task.h"
#include "libs/DWC/util/util_text.h"
#include "libs/NitroSDK/gx/gx_load2d.h"

typedef struct UnkStruct_021202ec UnkStruct_021202ec;

struct UnkStruct_021202ec {
    u16 f0;
    u16 f2;
};

#pragma thumb on

s32 DWCUtilAoss_IsLidClosed(void) {
    if (((s32)(0x8000 & *(u16 *)0x2ffffa8) >> 0xf) != 0) {
        return 1;
    }
    return 0;
}

void DWCUtilAoss_Init(void) {
    (*(UnkStruct_021202ec *)sWork_util_aoss).f2 = 0;
    DWCUtilAoss_LoadGraphics();
    DWCUtilHeadline_ShowConnectionSettings();
    DWCUtil_DrawTopMessage((void *)0x36, (void *)-1, 0);
    DWCUtil_ShowStepBar((void *)2);
    DWCUtil_DrawMessage(0x22);
    DWCUtilIcon_Create(0);
    DWCUtilAossClient_Start();
    DWCUtilSound_PlaySe(0xb);
    DWCUtil_SetState((s32)DWCUtilAoss_StartFadeIn);
}

void DWCUtilAoss_LoadGraphics(void) {
    DWCUtil_LoadGraphic(data_0210dd9c, (u32)GX_LoadBG2Char);
    DWCUtil_LoadGraphic(data_0210ddb4, (u32)GX_LoadBGPltt);
    DWCUtil_LoadGraphic(data_0210ddcc, (u32)GX_LoadBG2Scr);
    *(volatile u16 *)0x4001008 = ((*(volatile u16 *)0x4001008 & ~3) | 3);
    *(volatile u16 *)0x400100a = ((*(volatile u16 *)0x400100a & ~3) | 3);
    *(volatile u16 *)0x4000008 = ((*(volatile u16 *)0x4000008 & ~3) | 3);
    *(volatile u16 *)0x400000a = ((*(volatile u16 *)0x400000a & ~3) | 3);
    *(volatile u16 *)0x400000c = ((*(volatile u16 *)0x400000c & ~3) | 3);
}

void DWCUtilAoss_StartFadeIn(void) {
    DWCUtilFade_Start(2, 1, 1, 8);
    DWCUtilFade_Start(2, 0, 0x15, 8);
    DWCUtilGx_ShowPlanes(1, 1);
    DWCUtilGx_ShowPlanes(0, 0x15);
    DWCUtil_SetState((u32)DWCUtilAoss_WaitFadeIn);
}

void DWCUtilAoss_WaitFadeIn(void) {
    s32 t0 = DWCUtilFade_IsActive(1);
    if (t0 == 0) {
        s32 t1 = DWCUtilFade_IsActive(0);
        if (t1 == 0) {
            DWCUtil_ShowButtonBar((void *)1);
            DWCUtil_SetState((u32)DWCUtilAoss_WaitButtonsOpen);
        }
    }
}

void DWCUtilAoss_WaitButtonsOpen(void) {
    s32 t0 = DWCUtilButtonBar_GetPressed();
    if (t0 != -2) {
        s32 t1 = ((s32 (*)())DWCUtilTask_Add)(1, (u32)DWCUtilAoss_VBlankTask, 0, 0x78);
        *(u32 *)((u8 *)sWork_util_aoss + 0x4) = t1;
        ((s32 (*)())DWCUtil_SetState)((u32)DWCUtilAoss_Main, sWork_util_aoss);
    }
}

void DWCUtilAoss_Main(void) {
    DWCUtilAoss_HandleInput();
    DWCUtilAoss_unk_02081a4c();
    DWCUtilAoss_CheckResult();
    switch (DWCUtilAossClient_Poll()) {
    case 0:
        break;
    case 1:
        if ((*(DWCUtilAossWork *)sWork_util_aoss).vblankTask != NULL) {
            (*(DWCUtilAossWork *)sWork_util_aoss).isSuccess = 1;
            ((void (*)(s32, void *))DWCUtilTask_Delete)(1, (*(DWCUtilAossWork *)sWork_util_aoss).vblankTask);
            (*(DWCUtilAossWork *)sWork_util_aoss).vblankTask = NULL;
            DWCUtil_SetState((s32)DWCUtilAoss_WaitAfterSuccess);
        }
        break;
    case 2:
        if ((*(DWCUtilAossWork *)sWork_util_aoss).vblankTask != NULL) {
            DWCUtilSound_StopSe();
            DWCUtilMessageBox_Open(0xc, 1, 1, -1, 0);
            DWCUtilSound_PlaySe(9);
            DWCUtilButtonBar_DisableInput();
            ((void (*)(s32, void *))DWCUtilTask_Delete)(1, (*(DWCUtilAossWork *)sWork_util_aoss).vblankTask);
            (*(DWCUtilAossWork *)sWork_util_aoss).vblankTask = NULL;
            DWCUtil_SetState((s32)DWCUtilAoss_WaitMessageResult);
        }
        break;
    }
}

void DWCUtilAoss_HandleInput(void) {
    s32 t0 = DWCUtilInput_IsKeyPressed(2);
    if (t0 != 0) {
        DWCUtilButtonBar_Press(0);
        return;
    }
    s32 t1 = DWCUtilAoss_IsLidClosed();
    if (t1 != 0) {
        DWCUtilButtonBar_Press(0);
    }
}

void DWCUtilAoss_unk_02081a4c(void) {
}

void DWCUtilAoss_CheckResult(void) {
    s32 t0 = DWCUtilButtonBar_GetPressed();
    if (t0 == 0) {
        s32 t1 = *(u32 *)((u8 *)sWork_util_aoss + 0x4);
        if (t1 != 0) {
            DWCUtilTask_DeleteLater(1, t1);
            *(u32 *)((u8 *)sWork_util_aoss + 0x4) = 0;
            ((s32 (*)())DWCUtilButtonBar_DisableInput)(0);
            DWCUtil_SetState((u32)DWCUtilAoss_Cancel);
        }
    }
}

void DWCUtilAoss_BeginClose(void) {
    DWCUtilButtonBar_DisableInput();
    s32 t0 = *(u32 *)((u8 *)sWork_util_aoss + 0x4);
    if (t0 != 0) {
        ((s32 (*)())DWCUtilTask_Delete)(1, t0);
    }
    DWCUtilFade_StartTimer(8);
    DWCUtil_SetState((u32)DWCUtilAoss_StartFadeOut);
}

void DWCUtilAoss_StartFadeOut(void) {
    s32 t0 = DWCUtilFade_IsActive(1);
    if (t0 == 0) {
        DWCUtilButtonBar_Close();
        if (*(u8 *)sWork_util_aoss == 0) {
            DWCUtilFade_Start(3, 1, 1, 8);
        }
        DWCUtilFade_Start(3, 0, 0x15, 8);
        DWCUtil_SetState((u32)DWCUtilAoss_WaitFadeOut);
    }
}

void DWCUtilAoss_WaitFadeOut(void) {
    if (DWCUtilFade_IsActive(0)) {
        return;
    }
    if ((*(u8 *)sWork_util_aoss) == 0 && DWCUtilFade_IsActive(1)) {
        return;
    }
    if (!DWCUtilButtonBar_IsClosed()) {
        return;
    }
    DWCUtilAossClient_Finish((*(u8 *)sWork_util_aoss) != 0 ? TRUE : FALSE);
    DWCUtilIcon_Destroy();
    DWCUtilText_DestroyBgCanvasOfScreen(0);
    if ((*(u8 *)sWork_util_aoss) == 0) {
        DWCUtil_ClearTopMessage();
        DWCUtilGx_HidePlanes(1, 1);
    }
    DWCUtilGx_HidePlanes(0, 0x15);
    if ((*(u8 *)sWork_util_aoss) == 0) {
        DWCUtil_SetTransition(2, 1);
        DWCUtil_SetState((s32)DWCUtilSelectMethod_Init);
    } else {
        DWCUtil_SetTransition(0, 0);
        DWCUtil_SetState((s32)DWCUtilAossDone_Init);
    }
}

void DWCUtilAoss_VBlankTask(void) {
    DWCUtilInput_Update();
    DWCUtilTask_Run(0);
    DWCUtilAoss_HandleInput();
    DWCUtilAoss_CheckResult();
}

void DWCUtilAoss_WaitMessageResult(void) {
    s32 t0 = DWCUtilMessageBox_GetResult();
    if (t0 == 0) {
        DWCUtilSound_PlaySe(6);
        DWCUtilMessageBox_Close();
        DWCUtil_SetState((u32)DWCUtilAoss_WaitMessageClosed);
    }
}

void DWCUtilAoss_WaitMessageClosed(void) {
    s32 t0 = DWCUtilMessageBox_IsOpen();
    if (t0 == 0) {
        DWCUtil_SetState((u32)DWCUtilAoss_BeginClose);
    }
}

#pragma thumb reset

