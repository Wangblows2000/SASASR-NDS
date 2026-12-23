#include <nitro/types.h>
#include "libs/DWC/util/util_erase_done.h"
#include "libs/DWC/util/util_button_bar.h"
#include "libs/DWC/util/util_common.h"
#include "libs/DWC/util/util_config.h"
#include "libs/DWC/util/util_fade.h"
#include "libs/DWC/util/util_gx.h"
#include "libs/DWC/util/util_input.h"
#include "libs/DWC/util/util_main.h"
#include "libs/DWC/util/util_sound.h"
#include "libs/NitroSDK/gx/gx_load2d.h"
#include "libs/NitroSDK/os/os_system.h"
#include "libs/NitroSDK/spi/pm.h"

#pragma thumb on

void DWCUtilEraseDone_Init(void) {
    DWCUtilEraseDone_LoadGraphics();
    DWCUtil_DrawMessage(0x19);
    DWCUtilConfig_EraseAll();
    DWCUtil_SetState((u32)DWCUtilEraseDone_StartFadeIn);
}

void DWCUtilEraseDone_LoadGraphics(void) {
    DWCUtil_LoadGraphic(data_0210dc84, (u32)GX_LoadBG2Scr);
    *(volatile u16 *)0x4001008 = ((*(volatile u16 *)0x4001008 & ~3) | 3);
    *(volatile u16 *)0x400100a = ((*(volatile u16 *)0x400100a & ~3) | 3);
    *(volatile u16 *)0x4000008 = ((*(volatile u16 *)0x4000008 & ~3) | 3);
    *(volatile u16 *)0x400000a = ((*(volatile u16 *)0x400000a & ~3) | 3);
    *(volatile u16 *)0x400000c = ((*(volatile u16 *)0x400000c & ~3) | 3);
}

void DWCUtilEraseDone_StartFadeIn(void) {
    DWCUtilFade_Start(2, 0, 0x15, 8);
    DWCUtilGx_ShowPlanes(0, 0x15);
    DWCUtil_SetState((u32)DWCUtilEraseDone_WaitFadeIn);
}

void DWCUtilEraseDone_WaitFadeIn(void) {
    s32 t0 = DWCUtilFade_IsActive(0);
    if (t0 == 0) {
        DWCUtil_ShowButtonBar((void *)5);
        DWCUtil_SetState((u32)DWCUtilEraseDone_WaitButtonsOpen);
    }
}

void DWCUtilEraseDone_WaitButtonsOpen(void) {
    s32 t0 = DWCUtilButtonBar_GetPressed();
    if (t0 != -2) {
        ((s32 (*)())DWCUtilButtonBar_EnableInput)(t0, -2);
        DWCUtil_SetState((u32)DWCUtilEraseDone_Main);
    }
}

void DWCUtilEraseDone_Main(void) {
    DWCUtilEraseDone_HandleInput();
    DWCUtilEraseDone_unk_02080004();
    DWCUtilEraseDone_CheckResult();
}

void DWCUtilEraseDone_HandleInput(void) {
    s32 t0 = DWCUtilInput_IsKeyPressed(1);
    if (t0 != 0) {
        DWCUtilButtonBar_Press(0);
    }
}

void DWCUtilEraseDone_unk_02080004(void) {
}

void DWCUtilEraseDone_CheckResult(void) {
    s32 t0 = DWCUtilButtonBar_GetPressed();
    if (t0 == 0) {
        DWCUtilSound_PlaySe(6);
        DWCUtil_SetState((u32)DWCUtilEraseDone_BeginClose);
    }
}

void DWCUtilEraseDone_BeginClose(void) {
    DWCUtilButtonBar_DisableInput();
    DWCUtilFade_StartTimer(8);
    DWCUtil_SetState((u32)DWCUtilEraseDone_StartFadeOut);
}

void DWCUtilEraseDone_StartFadeOut(void) {
    s32 t0 = DWCUtilFade_IsActive(1);
    if (t0 == 0) {
        DWCUtilFade_Start(3, 1, 0x3f, 0x40);
        DWCUtilFade_Start(3, 0, 0x3f, 0x40);
        DWCUtil_SetState((u32)DWCUtilEraseDone_PowerOff);
    }
}

void DWCUtilEraseDone_PowerOff(void) {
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

