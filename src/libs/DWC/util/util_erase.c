#include <nitro/types.h>
#include "libs/DWC/util/util_erase.h"
#include "libs/DWC/util/util_button_bar.h"
#include "libs/DWC/util/util_common.h"
#include "libs/DWC/util/util_erase_done.h"
#include "libs/DWC/util/util_fade.h"
#include "libs/DWC/util/util_gx.h"
#include "libs/DWC/util/util_headline.h"
#include "libs/DWC/util/util_input.h"
#include "libs/DWC/util/util_main.h"
#include "libs/DWC/util/util_message_box.h"
#include "libs/DWC/util/util_opt_menu.h"
#include "libs/DWC/util/util_sound.h"
#include "libs/DWC/util/util_text.h"
#include "libs/NitroSDK/gx/gx_load2d.h"

#pragma thumb on

void DWCUtilErase_Init(void) {
    sIsConfirmed_util_erase = 0;
    DWCUtilErase_LoadGraphics();
    DWCUtilHeadline_Show(0x12);
    DWCUtil_DrawTopMessage((void *)0x3b, (void *)-1, 0);
    DWCUtil_DrawMessage(0x17);
    DWCUtil_SetState((s32)DWCUtilErase_StartFadeIn);
}

void DWCUtilErase_LoadGraphics(void) {
    DWCUtil_LoadGraphic(data_0210dc70, (u32)GX_LoadBG2Scr);
    *(volatile u16 *)0x4001008 = ((*(volatile u16 *)0x4001008 & ~3) | 3);
    *(volatile u16 *)0x400100a = ((*(volatile u16 *)0x400100a & ~3) | 3);
    *(volatile u16 *)0x4000008 = ((*(volatile u16 *)0x4000008 & ~3) | 3);
    *(volatile u16 *)0x400000a = ((*(volatile u16 *)0x400000a & ~3) | 3);
    *(volatile u16 *)0x400000c = ((*(volatile u16 *)0x400000c & ~3) | 3);
}

void DWCUtilErase_StartFadeIn(void) {
    DWCUtilFade_Start(2, 1, 1, 8);
    DWCUtilFade_Start(2, 0, 0x15, 8);
    DWCUtilGx_ShowPlanes(1, 1);
    DWCUtilGx_ShowPlanes(0, 0x15);
    DWCUtil_SetState((u32)DWCUtilErase_WaitFadeIn);
}

void DWCUtilErase_WaitFadeIn(void) {
    s32 t0 = DWCUtilFade_IsActive(1);
    if (t0 == 0) {
        s32 t1 = DWCUtilFade_IsActive(0);
        if (t1 == 0) {
            DWCUtil_ShowButtonBar((void *)3);
            DWCUtil_SetState((u32)DWCUtilErase_WaitButtonsOpen);
        }
    }
}

void DWCUtilErase_WaitButtonsOpen(void) {
    s32 t0 = DWCUtilButtonBar_GetPressed();
    if (t0 != -2) {
        ((s32 (*)())DWCUtilButtonBar_EnableInput)(t0, -2);
        DWCUtil_SetState((u32)DWCUtilErase_Main);
    }
}

void DWCUtilErase_Main(void) {
    DWCUtilErase_HandleInput();
    DWCUtilErase_unk_0207fd98();
    DWCUtilErase_CheckResult();
}

void DWCUtilErase_HandleInput(void) {
    s32 t0 = DWCUtilInput_IsKeyPressed(1);
    if (t0 != 0) {
        DWCUtilButtonBar_Press(1);
    }
    s32 t1 = DWCUtilInput_IsKeyPressed(2);
    if (t1 != 0) {
        DWCUtilButtonBar_Press(0);
    }
}

void DWCUtilErase_unk_0207fd98(void) {
}

void DWCUtilErase_CheckResult(void) {
    switch (DWCUtilButtonBar_GetPressed()) {
    case 0:
        DWCUtilSound_PlaySe(7);
        DWCUtil_SetState((s32)DWCUtilErase_BeginClose);
        break;
    case 1:
        DWCUtilSound_PlaySe(6);
        DWCUtilMessageBox_Open(0x18, 0, 1, -1, 0);
        DWCUtilButtonBar_DisableInput();
        DWCUtil_SetState((s32)DWCUtilErase_WaitMessageResult);
        break;
    }
}

void DWCUtilErase_BeginClose(void) {
    DWCUtilButtonBar_DisableInput();
    DWCUtilFade_StartTimer(8);
    DWCUtil_SetState((u32)DWCUtilErase_StartFadeOut);
}

void DWCUtilErase_StartFadeOut(void) {
    s32 t0 = DWCUtilFade_IsActive(1);
    if (t0 == 0) {
        DWCUtilButtonBar_Close();
        if (*(u8 *)((u8 *)&sIsConfirmed_util_erase) == 0) {
            DWCUtilFade_Start(3, 1, 1, 8);
        }
        DWCUtilFade_Start(3, 0, 0x15, 8);
        DWCUtil_SetState((u32)DWCUtilErase_WaitFadeOut);
    }
}

void DWCUtilErase_WaitFadeOut(void) {
    if (DWCUtilFade_IsActive(0)) {
        return;
    }
    if (sIsConfirmed_util_erase == 0 && DWCUtilFade_IsActive(1)) {
        return;
    }
    if (!DWCUtilButtonBar_IsClosed()) {
        return;
    }
    DWCUtilText_DestroyBgCanvasOfScreen(0);
    if (sIsConfirmed_util_erase == 0) {
        DWCUtil_ClearTopMessage();
        DWCUtilGx_HidePlanes(1, 1);
    }
    DWCUtilGx_HidePlanes(0, 0x15);
    if (sIsConfirmed_util_erase == 0) {
        DWCUtil_SetTransition(0, 1);
        DWCUtil_SetState((s32)DWCUtilOptMenu_Init);
    } else {
        DWCUtil_SetTransition(0, 1);
        DWCUtil_SetState((s32)DWCUtilEraseDone_Init);
    }
}

void DWCUtilErase_WaitMessageResult(void) {
    switch (DWCUtilMessageBox_GetResult()) {
    case 1:
        DWCUtilSound_PlaySe(0xe);
        sIsConfirmed_util_erase = 1;
        break;
    case 0:
        DWCUtilSound_PlaySe(7);
        break;
    default:
        return;
    }
    DWCUtilMessageBox_Close();
    DWCUtil_SetState((s32)DWCUtilErase_WaitMessageClosed);
}

void DWCUtilErase_WaitMessageClosed(void) {
    s32 t0 = DWCUtilMessageBox_IsOpen();
    if (t0 == 0) {
        DWCUtil_SetState((u32)DWCUtilErase_BeginClose);
    }
}

#pragma thumb reset

