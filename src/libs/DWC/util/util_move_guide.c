#include <nitro/types.h>
#include "libs/DWC/util/util_move_guide.h"
#include "libs/DWC/util/util_button_bar.h"
#include "libs/DWC/util/util_common.h"
#include "libs/DWC/util/util_fade.h"
#include "libs/DWC/util/util_gx.h"
#include "libs/DWC/util/util_input.h"
#include "libs/DWC/util/util_main.h"
#include "libs/DWC/util/util_move_wait.h"
#include "libs/DWC/util/util_sound.h"
#include "libs/DWC/util/util_text.h"

#pragma thumb on

void DWCUtilMoveGuide_Init(void) {
    DWCUtilMoveGuide_SetBgPriorities();
    DWCUtil_DrawMessage(0x1a);
    DWCUtil_SetState((u32)DWCUtilMoveGuide_StartFadeIn);
}

void DWCUtilMoveGuide_SetBgPriorities(void) {
    *(volatile u16 *)0x4001008 = ((*(volatile u16 *)0x4001008 & ~3) | 3);
    *(volatile u16 *)0x400100a = ((*(volatile u16 *)0x400100a & ~3) | 3);
    *(volatile u16 *)0x4000008 = ((*(volatile u16 *)0x4000008 & ~3) | 3);
    *(volatile u16 *)0x400000a = ((*(volatile u16 *)0x400000a & ~3) | 3);
    *(volatile u16 *)0x400000c = ((*(volatile u16 *)0x400000c & ~3) | 3);
}

void DWCUtilMoveGuide_StartFadeIn(void) {
    DWCUtilFade_Start(2, 0, 0x15, 8);
    DWCUtilGx_ShowPlanes(0, 0x15);
    DWCUtil_SetState((u32)DWCUtilMoveGuide_WaitFadeIn);
}

void DWCUtilMoveGuide_WaitFadeIn(void) {
    s32 t0 = DWCUtilFade_IsActive(1);
    if (t0 == 0) {
        s32 t1 = DWCUtilFade_IsActive(0);
        if (t1 == 0) {
            DWCUtil_ShowButtonBar((void *)4);
            DWCUtil_SetState((u32)DWCUtilMoveGuide_WaitButtonsOpen);
        }
    }
}

void DWCUtilMoveGuide_WaitButtonsOpen(void) {
    s32 t0 = DWCUtilButtonBar_GetPressed();
    if (t0 != -2) {
        ((s32 (*)())DWCUtilButtonBar_EnableInput)(t0, -2);
        DWCUtil_SetState((u32)DWCUtilMoveGuide_Main);
    }
}

void DWCUtilMoveGuide_Main(void) {
    DWCUtilMoveGuide_HandleInput();
    DWCUtilMoveGuide_unk_02080c6c();
    DWCUtilMoveGuide_CheckResult();
}

void DWCUtilMoveGuide_HandleInput(void) {
    s32 t0 = DWCUtilInput_IsKeyPressed(1);
    if (t0 != 0) {
        DWCUtilButtonBar_Press(0);
    }
}

void DWCUtilMoveGuide_unk_02080c6c(void) {
}

void DWCUtilMoveGuide_CheckResult(void) {
    s32 t0 = DWCUtilButtonBar_GetPressed();
    if (t0 == 0) {
        DWCUtilSound_PlaySe(6);
        DWCUtil_SetState((u32)DWCUtilMoveGuide_BeginClose);
    }
}

void DWCUtilMoveGuide_BeginClose(void) {
    DWCUtilButtonBar_DisableInput();
    DWCUtilFade_StartTimer(8);
    DWCUtil_SetState((u32)DWCUtilMoveGuide_StartFadeOut);
}

void DWCUtilMoveGuide_StartFadeOut(void) {
    s32 t0 = DWCUtilFade_IsActive(1);
    if (t0 == 0) {
        DWCUtilButtonBar_Close();
        DWCUtilFade_Start(3, 0, 0x15, 8);
        DWCUtil_SetState((u32)DWCUtilMoveGuide_WaitFadeOut);
    }
}

void DWCUtilMoveGuide_WaitFadeOut(void) {
    s32 t0 = DWCUtilFade_IsActive(0);
    if (t0 == 0) {
        s32 t1 = DWCUtilButtonBar_IsClosed();
        if (t1 != 0) {
            DWCUtilText_DestroyBgCanvasOfScreen(0);
            DWCUtilGx_HidePlanes(0, 0x15);
            DWCUtil_SetTransition(0, 1);
            DWCUtil_SetState((u32)DWCUtilMoveWait_Init);
        }
    }
}

#pragma thumb reset

