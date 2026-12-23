#include <nitro/types.h>
#include "libs/DWC/util/util_move_send.h"
#include "libs/DWC/util/util_child_sender.h"
#include "libs/DWC/util/util_common.h"
#include "libs/DWC/util/util_fade.h"
#include "libs/DWC/util/util_gx.h"
#include "libs/DWC/util/util_icon.h"
#include "libs/DWC/util/util_link_icon.h"
#include "libs/DWC/util/util_main.h"
#include "libs/DWC/util/util_move_cancelled.h"
#include "libs/DWC/util/util_move_done.h"
#include "libs/DWC/util/util_move_failed.h"
#include "libs/DWC/util/util_sound.h"
#include "libs/DWC/util/util_text.h"
#include "libs/NitroSDK/gx/gx_load2d.h"

#pragma thumb on

void DWCUtilMoveSend_Init(void) {
    DWCUtilMoveSend_LoadGraphics();
    DWCUtil_DrawMessage(0x1e);
    DWCUtilIcon_Create(0);
    DWCUtilLinkIcon_Create(1);
    DWCUtilSound_PlaySe(0xb);
    DWCUtil_SetState((u32)DWCUtilMoveSend_StartFadeIn);
}

void DWCUtilMoveSend_LoadGraphics(void) {
    DWCUtil_LoadGraphic(data_0210dd24, (u32)GX_LoadBG2Scr);
    *(volatile u16 *)0x4001008 = ((*(volatile u16 *)0x4001008 & ~3) | 3);
    *(volatile u16 *)0x400100a = ((*(volatile u16 *)0x400100a & ~3) | 3);
    *(volatile u16 *)0x4000008 = ((*(volatile u16 *)0x4000008 & ~3) | 3);
    *(volatile u16 *)0x400000a = ((*(volatile u16 *)0x400000a & ~3) | 3);
    *(volatile u16 *)0x400000c = ((*(volatile u16 *)0x400000c & ~3) | 3);
}

void DWCUtilMoveSend_StartFadeIn(void) {
    DWCUtilFade_Start(2, 0, 0x15, 8);
    DWCUtilGx_ShowPlanes(0, 0x15);
    DWCUtil_SetState((u32)DWCUtilMoveSend_WaitFadeIn);
}

void DWCUtilMoveSend_WaitFadeIn(void) {
    s32 t0 = DWCUtilFade_IsActive(0);
    if (t0 == 0) {
        DWCUtilChildSender_SetCallback((u32)DWCUtilMoveSend_OnMultibootEvent);
        DWCUtil_SetState((u32)DWCUtilMoveSend_Main);
    }
}

void DWCUtilMoveSend_Main(void) {
    DWCUtilMoveSend_unk_02080944();
    DWCUtilMoveSend_unk_02080948();
}

void DWCUtilMoveSend_unk_02080944(void) {
}

void DWCUtilMoveSend_unk_02080948(void) {
}

void DWCUtilMoveSend_StartFadeOut(void) {
    DWCUtilFade_Start(3, 0, 0x15, 8);
    DWCUtil_SetState((u32)DWCUtilMoveSend_WaitFadeOut);
}

void DWCUtilMoveSend_WaitFadeOut(void) {
    if (DWCUtilFade_IsActive(0)) {
        return;
    }
    if (!DWCUtilChildSender_IsStopped()) {
        return;
    }
    DWCUtilLinkIcon_Destroy();
    DWCUtilIcon_Destroy();
    DWCUtilText_DestroyBgCanvasOfScreen(0);
    DWCUtilGx_HidePlanes(0, 0x15);
    DWCUtil_SetTransition(0, 1);
    if ((*(u8 *)sResult_util_move_send) == 0) {
        DWCUtil_SetState((s32)DWCUtilMoveFailed_Init);
    } else if ((*(u8 *)sResult_util_move_send) == 2) {
        DWCUtil_SetState((s32)DWCUtilMoveCancelled_Init);
    } else {
        DWCUtil_SetState((s32)DWCUtilMoveDone_Init);
    }
}

#pragma thumb reset

