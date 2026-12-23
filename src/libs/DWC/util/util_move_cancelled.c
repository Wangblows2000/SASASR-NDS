#include <nitro/types.h>
#include "libs/DWC/util/util_move_cancelled.h"
#include "libs/DWC/util/util_child_sender.h"
#include "libs/DWC/util/util_common.h"
#include "libs/DWC/util/util_fade.h"
#include "libs/DWC/util/util_gx.h"
#include "libs/DWC/util/util_main.h"
#include "libs/DWC/util/util_opt_menu.h"
#include "libs/DWC/util/util_text.h"
#include "libs/NitroSDK/gx/gx_load2d.h"

#pragma thumb on

void DWCUtilMoveCancelled_Init(void) {
    *(u8 *)sTimer_util_move_cancelled = 0;
    ((s32 (*)())DWCUtilMoveCancelled_LoadGraphics)(sTimer_util_move_cancelled, 0);
    DWCUtil_DrawMessage(0x21);
    DWCUtil_SetState((u32)DWCUtilMoveCancelled_StartFadeIn);
}

void DWCUtilMoveCancelled_LoadGraphics(void) {
    DWCUtil_LoadGraphic(data_0210dd4c, (u32)GX_LoadBG2Scr);
    *(volatile u16 *)0x4001008 = ((*(volatile u16 *)0x4001008 & ~3) | 3);
    *(volatile u16 *)0x400100a = ((*(volatile u16 *)0x400100a & ~3) | 3);
    *(volatile u16 *)0x400000a = ((*(volatile u16 *)0x400000a & ~3) | 3);
    *(volatile u16 *)0x400000c = ((*(volatile u16 *)0x400000c & ~3) | 3);
}

void DWCUtilMoveCancelled_StartFadeIn(void) {
    DWCUtilFade_Start(2, 0, 0x15, 8);
    DWCUtilGx_ShowPlanes(0, 0x15);
    DWCUtil_SetState((u32)DWCUtilMoveCancelled_WaitFadeIn);
}

void DWCUtilMoveCancelled_WaitFadeIn(void) {
    s32 t0 = DWCUtilFade_IsActive(0);
    if (t0 == 0) {
        s32 t1 = DWCUtilChildSender_IsStopped();
        if (t1 != 0) {
            DWCUtil_SetState((u32)DWCUtilMoveCancelled_Main);
        }
    }
}

void DWCUtilMoveCancelled_Main(void) {
    DWCUtilMoveCancelled_UpdateTimer();
    DWCUtilMoveCancelled_unk_02081008();
}

void DWCUtilMoveCancelled_unk_02081008(void) {
}

void DWCUtilMoveCancelled_StartFadeOut(void) {
    DWCUtilFade_Start(3, 1, 1, 8);
    DWCUtilFade_Start(3, 0, 0x15, 8);
    DWCUtil_SetState((u32)DWCUtilMoveCancelled_WaitFadeOut);
}

void DWCUtilMoveCancelled_WaitFadeOut(void) {
    s32 t0 = DWCUtilFade_IsActive(1);
    if (t0 == 0) {
        s32 t1 = DWCUtilFade_IsActive(0);
        if (t1 == 0) {
            DWCUtilText_DestroyBgCanvasOfScreen(0);
            DWCUtil_ClearTopMessage();
            DWCUtilGx_HidePlanes(1, 1);
            DWCUtilGx_HidePlanes(0, 0x15);
            DWCUtil_SetTransition(0, 1);
            DWCUtil_SetState((u32)DWCUtilOptMenu_Init);
        }
    }
}

void DWCUtilMoveCancelled_UpdateTimer(void) {
    s32 t0 = (*(u8 *)sTimer_util_move_cancelled + 0x1);
    *(u8 *)sTimer_util_move_cancelled = t0;
    if ((u32)*(u8 *)sTimer_util_move_cancelled >= (u32)0x78) {
        ((s32 (*)())DWCUtil_SetState)((u32)DWCUtilMoveCancelled_StartFadeOut, t0);
    }
}

#pragma thumb reset

