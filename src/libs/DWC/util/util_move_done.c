#include <nitro/types.h>
#include "libs/DWC/util/util_move_done.h"
#include "libs/DWC/util/util_button_bar.h"
#include "libs/DWC/util/util_common.h"
#include "libs/DWC/util/util_fade.h"
#include "libs/DWC/util/util_gx.h"
#include "libs/DWC/util/util_input.h"
#include "libs/DWC/util/util_main.h"
#include "libs/DWC/util/util_sound.h"
#include "libs/NitroSDK/os/os_system.h"
#include "libs/NitroSDK/spi/pm.h"

#pragma thumb on

void DWCUtilMoveDone_Init(void) {
    DWCUtilMoveDone_SetBgPriorities();
    DWCUtil_DrawMessage(0x1f);
    DWCUtil_SetState((u32)DWCUtilMoveDone_StartFadeIn);
}

void DWCUtilMoveDone_SetBgPriorities(void) {
    *(volatile u16 *)0x4001008 = ((*(volatile u16 *)0x4001008 & ~3) | 3);
    *(volatile u16 *)0x400100a = ((*(volatile u16 *)0x400100a & ~3) | 3);
    *(volatile u16 *)0x4000008 = ((*(volatile u16 *)0x4000008 & ~3) | 3);
    *(volatile u16 *)0x400000a = ((*(volatile u16 *)0x400000a & ~3) | 3);
    *(volatile u16 *)0x400000c = ((*(volatile u16 *)0x400000c & ~3) | 3);
}

void DWCUtilMoveDone_StartFadeIn(void) {
    DWCUtilFade_Start(2, 0, 0x15, 8);
    DWCUtilGx_ShowPlanes(0, 0x15);
    DWCUtil_SetState((u32)DWCUtilMoveDone_WaitFadeIn);
}

void DWCUtilMoveDone_WaitFadeIn(void) {
    s32 t0 = DWCUtilFade_IsActive(0);
    if (t0 == 0) {
        DWCUtil_ShowButtonBar((void *)5);
        DWCUtil_SetState((u32)DWCUtilMoveDone_WaitButtonsOpen);
    }
}

void DWCUtilMoveDone_WaitButtonsOpen(void) {
    s32 t0 = DWCUtilButtonBar_GetPressed();
    if (t0 != -2) {
        ((s32 (*)())DWCUtilButtonBar_EnableInput)(t0, -2);
        DWCUtil_SetState((u32)DWCUtilMoveDone_Main);
    }
}

void DWCUtilMoveDone_Main(void) {
    DWCUtilMoveDone_HandleInput();
    DWCUtilMoveDone_unk_02080af8();
    DWCUtilMoveDone_CheckResult();
}

void DWCUtilMoveDone_HandleInput(void) {
    s32 t0 = DWCUtilInput_IsKeyPressed(1);
    if (t0 != 0) {
        DWCUtilButtonBar_Press(0);
    }
}

void DWCUtilMoveDone_unk_02080af8(void) {
}

void DWCUtilMoveDone_CheckResult(void) {
    s32 t0 = DWCUtilButtonBar_GetPressed();
    if (t0 == 0) {
        DWCUtilSound_PlaySe(6);
        DWCUtil_SetState((u32)DWCUtilMoveDone_BeginClose);
    }
}

void DWCUtilMoveDone_BeginClose(void) {
    DWCUtilButtonBar_DisableInput();
    DWCUtilFade_StartTimer(8);
    DWCUtil_SetState((u32)DWCUtilMoveDone_StartFadeOut);
}

void DWCUtilMoveDone_StartFadeOut(void) {
    s32 t0 = DWCUtilFade_IsActive(1);
    if (t0 == 0) {
        DWCUtilFade_Start(3, 1, 0x3f, 0x40);
        DWCUtilFade_Start(3, 0, 0x3f, 0x40);
        DWCUtil_SetState((u32)DWCUtilMoveDone_PowerOff);
    }
}

void DWCUtilMoveDone_PowerOff(void) {
    s32 t0 = DWCUtilFade_IsActive(1);
    if (t0 == 0) {
        s32 t1 = DWCUtilFade_IsActive(0);
        if (t1 == 0) {
            OS_SpinWaitSysCycles(0x800000);
            PM_ForceToPowerOff();
        }
    }
}

#pragma thumb reset

