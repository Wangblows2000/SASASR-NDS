#include <nitro/types.h>
#include "libs/DWC/util/util_move_failed.h"
#include "libs/DWC/util/util_button_bar.h"
#include "libs/DWC/util/util_child_sender.h"
#include "libs/DWC/util/util_common.h"
#include "libs/DWC/util/util_fade.h"
#include "libs/DWC/util/util_gx.h"
#include "libs/DWC/util/util_input.h"
#include "libs/DWC/util/util_main.h"
#include "libs/DWC/util/util_move_wait.h"
#include "libs/DWC/util/util_opt_menu.h"
#include "libs/DWC/util/util_sound.h"
#include "libs/DWC/util/util_text.h"
#include "libs/NitroSDK/gx/gx_load2d.h"

typedef struct UnkStruct_021202e0 UnkStruct_021202e0;

struct UnkStruct_021202e0 {
    u8 f0;
    u8 f1;
};

#pragma thumb on

void DWCUtilMoveFailed_Init(void) {
    DWCUtilMoveFailed_LoadGraphics();
    DWCUtil_DrawMessage(0x20);
    s32 t0 = DWCUtil_DrawTopMessage((void *)0x3c, (void *)-1, 0);
    *(u8 *)sWork_util_move_failed = t0;
    ((s32 (*)())DWCUtil_SetState)((u32)DWCUtilMoveFailed_StartFadeIn, sWork_util_move_failed);
}

void DWCUtilMoveFailed_LoadGraphics(void) {
    DWCUtil_LoadGraphic(data_0210dd60, (u32)GX_LoadBG2Scr);
    *(volatile u16 *)0x4001008 = ((*(volatile u16 *)0x4001008 & ~3) | 3);
    *(volatile u16 *)0x400100a = ((*(volatile u16 *)0x400100a & ~3) | 3);
    *(volatile u16 *)0x4000008 = ((*(volatile u16 *)0x4000008 & ~3) | 3);
    *(volatile u16 *)0x400000a = ((*(volatile u16 *)0x400000a & ~3) | 3);
    *(volatile u16 *)0x400000c = ((*(volatile u16 *)0x400000c & ~3) | 3);
}

void DWCUtilMoveFailed_StartFadeIn(void) {
    DWCUtilFade_Start(2, 0, 0x15, 8);
    DWCUtilGx_ShowPlanes(0, 0x15);
    if (*(u8 *)sWork_util_move_failed != 0) {
        DWCUtilFade_Start(2, 1, 1, 8);
        DWCUtilGx_ShowPlanes(1, 1);
    }
    DWCUtil_SetState((u32)DWCUtilMoveFailed_WaitFadeIn);
}

void DWCUtilMoveFailed_WaitFadeIn(void) {
    s32 t0 = DWCUtilFade_IsActive(1);
    if (t0 == 0) {
        s32 t1 = DWCUtilFade_IsActive(0);
        if (t1 == 0) {
            DWCUtil_ShowButtonBar((void *)3);
            DWCUtil_SetState((u32)DWCUtilMoveFailed_WaitButtonsOpen);
        }
    }
}

void DWCUtilMoveFailed_WaitButtonsOpen(void) {
    s32 t0 = DWCUtilButtonBar_GetPressed();
    if (t0 != -2) {
        s32 t1 = ((s32 (*)())DWCUtilChildSender_IsStopped)(t0, -2);
        if (t1 != 0) {
            DWCUtilButtonBar_EnableInput();
            DWCUtil_SetState((u32)DWCUtilMoveFailed_Main);
        }
    }
}

void DWCUtilMoveFailed_Main(void) {
    DWCUtilMoveFailed_HandleInput();
    DWCUtilMoveFailed_unk_020811e8();
    DWCUtilMoveFailed_CheckResult();
}

void DWCUtilMoveFailed_HandleInput(void) {
    s32 t0 = DWCUtilInput_IsKeyPressed(1);
    if (t0 != 0) {
        DWCUtilButtonBar_Press(1);
    }
    s32 t1 = DWCUtilInput_IsKeyPressed(2);
    if (t1 != 0) {
        DWCUtilButtonBar_Press(0);
    }
}

void DWCUtilMoveFailed_unk_020811e8(void) {
}

void DWCUtilMoveFailed_CheckResult(void) {
    s32 n;
    switch (DWCUtilButtonBar_GetPressed()) {
    case 1:
        (*(UnkStruct_021202e0 *)sWork_util_move_failed).f1 = 1;
        n = 6;
        break;
    case 0:
        (*(UnkStruct_021202e0 *)sWork_util_move_failed).f1 = 0;
        n = 7;
        break;
    default:
        return;
    }
    DWCUtilSound_PlaySe(n);
    DWCUtil_SetState((s32)DWCUtilMoveFailed_BeginClose);
}

void DWCUtilMoveFailed_BeginClose(void) {
    DWCUtilButtonBar_DisableInput();
    DWCUtilFade_StartTimer(8);
    DWCUtil_SetState((u32)DWCUtilMoveFailed_StartFadeOut);
}

void DWCUtilMoveFailed_StartFadeOut(void) {
    s32 t0 = DWCUtilFade_IsActive(1);
    if (t0 == 0) {
        DWCUtilButtonBar_Close();
        if (*(u8 *)((u8 *)sWork_util_move_failed + 0x1) == 0) {
            DWCUtilFade_Start(3, 1, 1, 8);
        }
        DWCUtilFade_Start(3, 0, 0x15, 8);
        DWCUtil_SetState((u32)DWCUtilMoveFailed_WaitFadeOut);
    }
}

void DWCUtilMoveFailed_WaitFadeOut(void) {
    if (DWCUtilFade_IsActive(1)) {
        return;
    }
    if (DWCUtilFade_IsActive(0)) {
        return;
    }
    if (!DWCUtilButtonBar_IsClosed()) {
        return;
    }
    DWCUtilText_DestroyBgCanvasOfScreen(0);
    if ((*(UnkStruct_021202e0 *)sWork_util_move_failed).f1 == 0) {
        DWCUtil_ClearTopMessage();
        DWCUtilGx_HidePlanes(1, 1);
    }
    DWCUtilGx_HidePlanes(0, 0x15);
    if ((*(UnkStruct_021202e0 *)sWork_util_move_failed).f1 == 0) {
        DWCUtil_SetTransition(0, 1);
        DWCUtil_SetState((s32)DWCUtilOptMenu_Init);
    } else {
        DWCUtil_SetTransition(0, 1);
        DWCUtil_SetState((s32)DWCUtilMoveWait_Init);
    }
}

#pragma thumb reset

