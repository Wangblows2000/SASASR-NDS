#include <nitro/types.h>
#include "libs/DWC/util/util_usb_guide.h"
#include "libs/DWC/util/util_button_bar.h"
#include "libs/DWC/util/util_common.h"
#include "libs/DWC/util/util_connection.h"
#include "libs/DWC/util/util_fade.h"
#include "libs/DWC/util/util_gx.h"
#include "libs/DWC/util/util_headline.h"
#include "libs/DWC/util/util_input.h"
#include "libs/DWC/util/util_main.h"
#include "libs/DWC/util/util_sound.h"
#include "libs/DWC/util/util_text.h"
#include "libs/DWC/util/util_usb_connect.h"
#include "libs/NitroSDK/gx/gx_load2d.h"

#pragma thumb on

void DWCUtilUsbGuide_Init(void) {
    sIsAccepted_util_usb_guide = 0;
    DWCUtilUsbGuide_LoadGraphics();
    DWCUtilHeadline_Show(8);
    DWCUtil_DrawTopMessage((void *)0x38, (void *)-1, 0);
    DWCUtil_ShowStepBar((void *)1);
    DWCUtil_DrawMessage(0x27);
    DWCUtil_SetState((u32)DWCUtilUsbGuide_StartFadeIn);
}

void DWCUtilUsbGuide_LoadGraphics(void) {
    DWCUtil_LoadGraphic(data_0210e1f8, (u32)GX_LoadBG2Char);
    DWCUtil_LoadGraphic(data_0210e210, (u32)GX_LoadBGPltt);
    DWCUtil_LoadGraphic(data_0210e228, (u32)GX_LoadBG2Scr);
    *(volatile u16 *)0x4001008 = ((*(volatile u16 *)0x4001008 & ~3) | 3);
    *(volatile u16 *)0x400100a = ((*(volatile u16 *)0x400100a & ~3) | 3);
    *(volatile u16 *)0x4000008 = ((*(volatile u16 *)0x4000008 & ~3) | 3);
    *(volatile u16 *)0x400000a = ((*(volatile u16 *)0x400000a & ~3) | 3);
    *(volatile u16 *)0x400000c = ((*(volatile u16 *)0x400000c & ~3) | 3);
}

void DWCUtilUsbGuide_StartFadeIn(void) {
    DWCUtilFade_Start(2, 1, 1, 8);
    DWCUtilFade_Start(2, 0, 0x15, 8);
    DWCUtilGx_ShowPlanes(1, 1);
    DWCUtilGx_ShowPlanes(0, 0x15);
    DWCUtil_SetState((u32)DWCUtilUsbGuide_WaitFadeIn);
}

void DWCUtilUsbGuide_WaitFadeIn(void) {
    s32 t0 = DWCUtilFade_IsActive(1);
    if (t0 == 0) {
        s32 t1 = DWCUtilFade_IsActive(0);
        if (t1 == 0) {
            DWCUtil_ShowButtonBar((void *)6);
            DWCUtil_SetState((u32)DWCUtilUsbGuide_WaitButtonsOpen);
        }
    }
}

void DWCUtilUsbGuide_WaitButtonsOpen(void) {
    s32 t0 = DWCUtilButtonBar_GetPressed();
    if (t0 != -2) {
        ((s32 (*)())DWCUtilButtonBar_EnableInput)(t0, -2);
        DWCUtil_SetState((u32)DWCUtilUsbGuide_Main);
    }
}

void DWCUtilUsbGuide_Main(void) {
    DWCUtilUsbGuide_HandleInput();
    DWCUtilUsbGuide_unk_02087b50();
    DWCUtilUsbGuide_CheckResult();
}

void DWCUtilUsbGuide_HandleInput(void) {
    s32 t0 = DWCUtilInput_IsKeyPressed(1);
    if (t0 != 0) {
        DWCUtilButtonBar_Press(1);
    }
    s32 t1 = DWCUtilInput_IsKeyPressed(2);
    if (t1 != 0) {
        DWCUtilButtonBar_Press(0);
    }
}

void DWCUtilUsbGuide_unk_02087b50(void) {
}

void DWCUtilUsbGuide_CheckResult(void) {
    switch (DWCUtilButtonBar_GetPressed()) {
    case 0:
        DWCUtilSound_PlaySe(7);
        break;
    case 1:
        DWCUtilSound_PlaySe(6);
        sIsAccepted_util_usb_guide = 1;
        break;
    default:
        return;
    }
    DWCUtil_SetState((u32)DWCUtilUsbGuide_BeginClose);
}

void DWCUtilUsbGuide_BeginClose(void) {
    DWCUtilButtonBar_DisableInput();
    DWCUtilFade_StartTimer(8);
    DWCUtil_SetState((u32)DWCUtilUsbGuide_StartFadeOut);
}

void DWCUtilUsbGuide_StartFadeOut(void) {
    s32 t0 = DWCUtilFade_IsActive(1);
    if (t0 == 0) {
        DWCUtilButtonBar_Close();
        if (*(u8 *)((u8 *)&sIsAccepted_util_usb_guide) == 0) {
            DWCUtilFade_Start(3, 1, 1, 8);
        }
        DWCUtilFade_Start(3, 0, 0x15, 8);
        DWCUtil_SetState((u32)DWCUtilUsbGuide_WaitFadeOut);
    }
}

void DWCUtilUsbGuide_WaitFadeOut(void) {
    if (DWCUtilFade_IsActive(0) == 0) {
        if (sIsAccepted_util_usb_guide == 0 && DWCUtilFade_IsActive(1) != 0) {
            return;
        }
        if (DWCUtilButtonBar_IsClosed()) {
            DWCUtilText_DestroyBgCanvasOfScreen(0);
            if (sIsAccepted_util_usb_guide == 0) {
                DWCUtil_ClearTopMessage();
                DWCUtilGx_HidePlanes(1, 1);
            }
            DWCUtilGx_HidePlanes(0, 0x15);
            if (sIsAccepted_util_usb_guide == 0) {
                DWCUtil_SetTransition(2, 1);
                DWCUtil_SetState((u32)DWCUtilConnection_Init);
            } else {
                DWCUtil_SetTransition(2, 1);
                DWCUtil_SetState((u32)DWCUtilUsbConnect_Init);
            }
        }
    }
}

#pragma thumb reset

