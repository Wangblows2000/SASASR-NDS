#include <nitro/types.h>
#include "libs/DWC/util/util_move_confirm.h"
#include "libs/DWC/util/util_child_sender.h"
#include "libs/DWC/util/util_common.h"
#include "libs/DWC/util/util_fade.h"
#include "libs/DWC/util/util_gx.h"
#include "libs/DWC/util/util_main.h"
#include "libs/DWC/util/util_message_box.h"
#include "libs/DWC/util/util_move_failed.h"
#include "libs/DWC/util/util_move_send.h"
#include "libs/DWC/util/util_opt_menu.h"
#include "libs/DWC/util/util_sound.h"
#include "libs/DWC/util/util_text.h"
#include "libs/NitroSDK/gx/gx_load2d.h"
#include "libs/NitroSDK/mi/mi_memory.h"

typedef struct UnkName_020812f8 UnkName_020812f8;

struct UnkName_020812f8 {
    u8 f0;
    u8 len;
    u16 text[1];
};

#pragma thumb on

void DWCUtilMoveConfirm_Init(void) {
    u16 buf[11];
    UnkName_020812f8 *name = (UnkName_020812f8 *)DWCUtilChildSender_GetChildUser();
    void *win = DWCUtilText_CreateBgCanvas(0, 0);
    sWork_util_move_confirm.isAccepted = 0;
    sWork_util_move_confirm.hasEvent = 0;
    DWCUtilMoveConfirm_LoadGraphics();
    MIi_CpuClear16(0, buf, sizeof(buf));
    MIi_CpuCopy16(name->text, buf, name->len * 2);
    DWCUtilText_DrawTextRect(win, 8, 0x35, 0xf0, 0x1c, 2, 0x480, (s32)buf);
    DWCUtilText_RequestUpload((s32)win);
    DWCUtilChildSender_SetCallback((s32)DWCUtilMoveConfirm_OnMultibootEvent);
    DWCUtilMessageBox_Open(0x1d, 4, 0, -1, 0);
    DWCUtil_SetState((s32)DWCUtilMoveConfirm_StartFadeIn);
}

void DWCUtilMoveConfirm_LoadGraphics(void) {
    DWCUtil_LoadGraphic(data_0210dd74, (u32)GX_LoadBG2Scr);
    *(volatile u16 *)0x4001008 = ((*(volatile u16 *)0x4001008 & ~3) | 3);
    *(volatile u16 *)0x400100a = ((*(volatile u16 *)0x400100a & ~3) | 3);
    *(volatile u16 *)0x4000008 = ((*(volatile u16 *)0x4000008 & ~3) | 3);
    *(volatile u16 *)0x400000a = ((*(volatile u16 *)0x400000a & ~3) | 3);
    *(volatile u16 *)0x400000c = ((*(volatile u16 *)0x400000c & ~3) | 3);
}

void DWCUtilMoveConfirm_StartFadeIn(void) {
    DWCUtilFade_Start(2, 0, 0x15, 8);
    DWCUtilGx_ShowPlanes(0, 0x15);
    DWCUtil_SetState((u32)DWCUtilMoveConfirm_WaitFadeIn);
}

void DWCUtilMoveConfirm_WaitFadeIn(void) {
    s32 t0 = DWCUtilFade_IsActive(0);
    if (t0 == 0) {
        DWCUtil_SetState((u32)DWCUtilMoveConfirm_WaitMessageBoxOpen);
    }
}

void DWCUtilMoveConfirm_WaitMessageBoxOpen(void) {
    s32 t0 = DWCUtilMessageBox_GetResult();
    if (t0 != -2) {
        ((s32 (*)())DWCUtil_SetState)((u32)DWCUtilMoveConfirm_Main, -2);
    }
}

void DWCUtilMoveConfirm_Main(void) {
    s32 n;
    DWCUtilMoveConfirm_unk_0208146c();
    DWCUtilMoveConfirm_unk_02081470();
    switch (DWCUtilMessageBox_GetResult()) {
    case 0:
        sWork_util_move_confirm.isAccepted = 0;
        n = 7;
        break;
    case 1:
        sWork_util_move_confirm.isAccepted = 1;
        n = 0xe;
        break;
    default:
        return;
    }
    DWCUtilSound_PlaySe(n);
    DWCUtilChildSender_SetCallback(0);
    DWCUtilMessageBox_Close();
    DWCUtil_SetState((s32)DWCUtilMoveConfirm_StartFadeOut);
}

void DWCUtilMoveConfirm_unk_0208146c(void) {
}

void DWCUtilMoveConfirm_unk_02081470(void) {
}

void DWCUtilMoveConfirm_StartFadeOut(void) {
    s32 t0 = DWCUtilMessageBox_IsOpen();
    if (t0 == 0) {
        if (*(u8 *)((u8 *)((u8 *)&sWork_util_move_confirm) + 0x1) == 0) {
            DWCUtilFade_Start(3, 1, 1, 8);
        }
        DWCUtilFade_Start(3, 0, 0x15, 8);
        DWCUtil_SetState((u32)DWCUtilMoveConfirm_WaitFadeOut);
    }
}

void DWCUtilMoveConfirm_WaitFadeOut(void) {
    if (DWCUtilFade_IsActive(1)) {
        return;
    }
    if (DWCUtilFade_IsActive(0)) {
        return;
    }
    if (sWork_util_move_confirm.hasEvent == 0 && sWork_util_move_confirm.isAccepted == 1) {
        DWCUtilChildSender_AcceptChild();
    } else {
        DWCUtilChildSender_RequestStop();
    }
    DWCUtil_SetState((s32)DWCUtilMoveConfirm_Exit);
}

void DWCUtilMoveConfirm_Exit(void) {
    if ((sWork_util_move_confirm.hasEvent != 0 || sWork_util_move_confirm.isAccepted == 0) && !DWCUtilChildSender_IsStopped()) {
        return;
    }
    DWCUtilText_DestroyBgCanvasOfScreen(0);
    DWCUtilGx_HidePlanes(0, 0x15);
    if (sWork_util_move_confirm.isAccepted == 0) {
        DWCUtil_ClearTopMessage();
        DWCUtilGx_HidePlanes(1, 1);
    }
    DWCUtil_SetTransition(0, 1);
    if (sWork_util_move_confirm.hasEvent != 0) {
        DWCUtil_SetState((s32)DWCUtilMoveFailed_Init);
    } else if (sWork_util_move_confirm.isAccepted == 0) {
        DWCUtilGx_HidePlanes(1, 1);
        DWCUtil_SetState((s32)DWCUtilOptMenu_Init);
    } else {
        DWCUtil_SetState((s32)DWCUtilMoveSend_Init);
    }
}

void DWCUtilMoveConfirm_OnMultibootEvent(void) {
    *(u8 *)((u8 *)&sWork_util_move_confirm) = 1;
}

#pragma thumb reset

