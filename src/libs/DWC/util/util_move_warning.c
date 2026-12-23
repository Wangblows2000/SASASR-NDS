#include <nitro/types.h>
#include "libs/DWC/util/util_move_warning.h"
#include "libs/DWC/util/util_button_bar.h"
#include "libs/DWC/util/util_common.h"
#include "libs/DWC/util/util_fade.h"
#include "libs/DWC/util/util_gx.h"
#include "libs/DWC/util/util_headline.h"
#include "libs/DWC/util/util_input.h"
#include "libs/DWC/util/util_main.h"
#include "libs/DWC/util/util_move_guide.h"
#include "libs/DWC/util/util_opt_menu.h"
#include "libs/DWC/util/util_sound.h"
#include "libs/DWC/util/util_text.h"
#include "libs/NitroSDK/gx/gx_load2d.h"

#pragma thumb on

void DWCUtilMoveWarning_Init(void) {
    sIsAccepted_util_move_warning = 0;
    DWCUtilMoveWarning_LoadGraphics();
    DWCUtilHeadline_Show(0x13);
    DWCUtil_DrawTopMessage((void *)0x3c, (void *)-1, 0);
    DWCUtil_DrawMessage(0x1b);
    DWCUtil_SetState((s32)DWCUtilMoveWarning_StartFadeIn);
}

void DWCUtilMoveWarning_LoadGraphics(void) {
    DWCUtil_LoadGraphic(data_0210dd38, (u32)GX_LoadBG2Scr);
    *(volatile u16 *)0x4001008 = ((*(volatile u16 *)0x4001008 & ~3) | 3);
    *(volatile u16 *)0x400100a = ((*(volatile u16 *)0x400100a & ~3) | 3);
    *(volatile u16 *)0x4000008 = ((*(volatile u16 *)0x4000008 & ~3) | 3);
    *(volatile u16 *)0x400000a = ((*(volatile u16 *)0x400000a & ~3) | 3);
    *(volatile u16 *)0x400000c = ((*(volatile u16 *)0x400000c & ~3) | 3);
}

void DWCUtilMoveWarning_StartFadeIn(void) {
    DWCUtilFade_Start(2, 1, 1, 8);
    DWCUtilFade_Start(2, 0, 0x15, 8);
    DWCUtilGx_ShowPlanes(1, 1);
    DWCUtilGx_ShowPlanes(0, 0x15);
    DWCUtil_SetState((u32)DWCUtilMoveWarning_WaitFadeIn);
}

void DWCUtilMoveWarning_WaitFadeIn(void) {
    s32 t0 = DWCUtilFade_IsActive(0);
    if (t0 == 0) {
        DWCUtil_ShowButtonBar((void *)3);
        DWCUtil_SetState((u32)DWCUtilMoveWarning_WaitButtonsOpen);
    }
}

void DWCUtilMoveWarning_WaitButtonsOpen(void) {
    s32 t0 = DWCUtilButtonBar_GetPressed();
    if (t0 != -2) {
        ((s32 (*)())DWCUtilButtonBar_EnableInput)(t0, -2);
        DWCUtil_SetState((u32)DWCUtilMoveWarning_Main);
    }
}

void DWCUtilMoveWarning_Main(void) {
    DWCUtilMoveWarning_HandleInput();
    DWCUtilMoveWarning_unk_02080e38();
    DWCUtilMoveWarning_CheckResult();
}

void DWCUtilMoveWarning_HandleInput(void) {
    s32 t0 = DWCUtilInput_IsKeyPressed(1);
    if (t0 != 0) {
        DWCUtilButtonBar_Press(1);
    }
    s32 t1 = DWCUtilInput_IsKeyPressed(2);
    if (t1 != 0) {
        DWCUtilButtonBar_Press(0);
    }
}

void DWCUtilMoveWarning_unk_02080e38(void) {
}

void DWCUtilMoveWarning_CheckResult(void) {
    switch (DWCUtilButtonBar_GetPressed()) {
    case 0:
        DWCUtilSound_PlaySe(7);
        break;
    case 1:
        DWCUtilSound_PlaySe(6);
        sIsAccepted_util_move_warning = 1;
        break;
    default:
        return;
    }
    DWCUtil_SetState((s32)DWCUtilMoveWarning_BeginClose);
}

void DWCUtilMoveWarning_BeginClose(void) {
    DWCUtilButtonBar_DisableInput();
    DWCUtilFade_StartTimer(8);
    DWCUtil_SetState((u32)DWCUtilMoveWarning_StartFadeOut);
}

void DWCUtilMoveWarning_StartFadeOut(void) {
    s32 t0 = DWCUtilFade_IsActive(1);
    if (t0 == 0) {
        DWCUtilButtonBar_Close();
        if (*(u8 *)((u8 *)&sIsAccepted_util_move_warning) == 0) {
            DWCUtilFade_Start(3, 1, 1, 8);
        }
        DWCUtilFade_Start(3, 0, 0x15, 8);
        DWCUtil_SetState((u32)DWCUtilMoveWarning_WaitFadeOut);
    }
}

void DWCUtilMoveWarning_WaitFadeOut(void) {
    if (DWCUtilFade_IsActive(0)) {
        return;
    }
    if (sIsAccepted_util_move_warning == 0 && DWCUtilFade_IsActive(1)) {
        return;
    }
    if (!DWCUtilButtonBar_IsClosed()) {
        return;
    }
    DWCUtilText_DestroyBgCanvasOfScreen(0);
    if (sIsAccepted_util_move_warning == 0) {
        DWCUtil_ClearTopMessage();
        DWCUtilGx_HidePlanes(1, 1);
    }
    DWCUtilGx_HidePlanes(0, 0x15);
    if (sIsAccepted_util_move_warning == 0) {
        DWCUtil_SetTransition(0, 1);
        DWCUtil_SetState((s32)DWCUtilOptMenu_Init);
    } else {
        DWCUtil_SetTransition(0, 1);
        DWCUtil_SetState((s32)DWCUtilMoveGuide_Init);
    }
}

#pragma thumb reset

