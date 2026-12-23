#include <nitro/types.h>
#include "libs/DWC/util/util_move_wait.h"
#include "libs/DWC/util/util_button_bar.h"
#include "libs/DWC/util/util_child_sender.h"
#include "libs/DWC/util/util_common.h"
#include "libs/DWC/util/util_fade.h"
#include "libs/DWC/util/util_gx.h"
#include "libs/DWC/util/util_icon.h"
#include "libs/DWC/util/util_input.h"
#include "libs/DWC/util/util_main.h"
#include "libs/DWC/util/util_move_confirm.h"
#include "libs/DWC/util/util_move_failed.h"
#include "libs/DWC/util/util_opt_menu.h"
#include "libs/DWC/util/util_sound.h"
#include "libs/DWC/util/util_text.h"
#include "libs/NitroSDK/gx/gx_load2d.h"

#pragma thumb on

void DWCUtilMoveWait_LoadGraphics(void) {
    DWCUtil_LoadGraphic(data_0210dd88, (u32)GX_LoadBG2Scr);
    *(volatile u16 *)0x4001008 = ((*(volatile u16 *)0x4001008 & ~3) | 3);
    *(volatile u16 *)0x400100a = ((*(volatile u16 *)0x400100a & ~3) | 3);
    *(volatile u16 *)0x4000008 = ((*(volatile u16 *)0x4000008 & ~3) | 3);
    *(volatile u16 *)0x400000a = ((*(volatile u16 *)0x400000a & ~3) | 3);
    *(volatile u16 *)0x400000c = ((*(volatile u16 *)0x400000c & ~3) | 3);
}

void DWCUtilMoveWait_StartFadeIn(void) {
    DWCUtilFade_Start(2, 0, 0x15, 8);
    DWCUtilGx_ShowPlanes(0, 0x15);
    DWCUtil_SetState((u32)DWCUtilMoveWait_WaitFadeIn);
}

void DWCUtilMoveWait_WaitFadeIn(void) {
    s32 t0 = DWCUtilFade_IsActive(0);
    if (t0 == 0) {
        DWCUtil_ShowButtonBar((void *)1);
        DWCUtil_SetState((u32)DWCUtilMoveWait_WaitButtonsOpen);
    }
}

void DWCUtilMoveWait_WaitButtonsOpen(void) {
    s32 t0 = DWCUtilButtonBar_GetPressed();
    if (t0 != -2) {
        ((s32 (*)())DWCUtil_SetState)((u32)DWCUtilMoveWait_Main, -2);
    }
}

void DWCUtilMoveWait_Main(void) {
    DWCUtilMoveWait_HandleInput();
    DWCUtilMoveWait_unk_020816b8();
    DWCUtilMoveWait_CheckResult();
}

void DWCUtilMoveWait_HandleInput(void) {
    s32 t0 = DWCUtilInput_IsKeyPressed(2);
    if (t0 != 0) {
        DWCUtilButtonBar_Press(0);
        return;
    }
    s32 t1 = DWCUtilMoveWait_IsLidClosed();
    if (t1 != 0) {
        DWCUtilButtonBar_Press(0);
    }
}

void DWCUtilMoveWait_unk_020816b8(void) {
}

void DWCUtilMoveWait_CheckResult(void) {
    s32 t0 = DWCUtilButtonBar_GetPressed();
    if (t0 == 0) {
        DWCUtilSound_StopSe();
        DWCUtilSound_PlaySe(7);
        DWCUtil_SetState((u32)DWCUtilMoveWait_BeginClose);
    }
}

void DWCUtilMoveWait_BeginClose(void) {
    s32 t0 = *(u8 *)sResult_util_move_wait;
    if (t0 == 0) {
        ((s32 (*)())DWCUtilChildSender_RequestStop)(t0);
    }
    DWCUtilButtonBar_DisableInput();
    DWCUtilFade_StartTimer(8);
    DWCUtil_SetState((u32)DWCUtilMoveWait_StartFadeOut);
}

void DWCUtilMoveWait_StartFadeOut(void) {
    if (DWCUtilFade_IsActive(1)) {
        return;
    }
    if ((*(u8 *)sResult_util_move_wait) == 0 && !DWCUtilChildSender_IsStopped()) {
        return;
    }
    DWCUtilButtonBar_Close();
    if ((*(u8 *)sResult_util_move_wait) == 0) {
        DWCUtilFade_Start(3, 1, 1, 8);
    }
    DWCUtilFade_Start(3, 0, 0x15, 8);
    DWCUtil_SetState((s32)DWCUtilMoveWait_WaitFadeOut);
}

void DWCUtilMoveWait_WaitFadeOut(void) {
    if (DWCUtilFade_IsActive(0)) {
        return;
    }
    if ((*(u8 *)sResult_util_move_wait) == 0 && DWCUtilFade_IsActive(1)) {
        return;
    }
    if (!DWCUtilButtonBar_IsClosed()) {
        return;
    }
    if ((*(u8 *)sResult_util_move_wait) == 0 && !DWCUtilChildSender_IsStopped()) {
        return;
    }
    DWCUtilIcon_Destroy();
    DWCUtilText_DestroyBgCanvasOfScreen(0);
    if ((*(u8 *)sResult_util_move_wait) == 0) {
        DWCUtil_ClearTopMessage();
        DWCUtilGx_HidePlanes(1, 1);
    }
    DWCUtilGx_HidePlanes(0, 0x15);
    if ((*(u8 *)sResult_util_move_wait) == 0) {
        DWCUtil_SetTransition(0, 1);
        DWCUtil_SetState((s32)DWCUtilOptMenu_Init);
    } else if ((*(u8 *)sResult_util_move_wait) == 2) {
        DWCUtil_SetTransition(0, 1);
        DWCUtil_SetState((s32)DWCUtilMoveFailed_Init);
    } else {
        DWCUtil_SetTransition(0, 1);
        DWCUtil_SetState((s32)DWCUtilMoveConfirm_Init);
    }
}

void DWCUtilMoveWait_OnMultibootEvent(s32 p0) {
    DWCUtilSound_StopSe();
    s32 v0;
    s32 v1;
    if ((s32)p0 == 0) {
        *(u8 *)sResult_util_move_wait = 1;
        v0 = 0x10;
        v1 = 1;
    } else {
        *(u8 *)sResult_util_move_wait = 2;
        v0 = 0x12;
        v1 = 2;
    }
    ((s32 (*)())DWCUtilSound_PlaySe)(v0, v1);
    DWCUtilChildSender_SetCallback(0);
    DWCUtil_SetState((u32)DWCUtilMoveWait_BeginClose);
}

#pragma thumb reset

