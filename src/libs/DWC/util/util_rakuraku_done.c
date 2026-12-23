#include <nitro/types.h>
#include "libs/DWC/util/util_rakuraku_done.h"
#include "libs/DWC/util/util_common.h"
#include "libs/DWC/util/util_fade.h"
#include "libs/DWC/util/util_gx.h"
#include "libs/DWC/util/util_headline.h"
#include "libs/DWC/util/util_main.h"
#include "libs/DWC/util/util_sound.h"
#include "libs/DWC/util/util_start_test.h"
#include "libs/DWC/util/util_text.h"
#include "libs/NitroSDK/gx/gx_load2d.h"

#pragma thumb on

void DWCUtilRakuRakuDone_Init(void) {
    *(u8 *)sTimer_util_rakuraku_done = 0;
    ((s32 (*)())DWCUtilRakuRakuDone_LoadGraphics)(sTimer_util_rakuraku_done, 0);
    DWCUtilHeadline_ShowConnectionSettings();
    DWCUtil_DrawMessage(0x26);
    DWCUtilSound_PlaySe(0x10);
    DWCUtil_SetState((u32)DWCUtilRakuRakuDone_StartFadeIn);
}

void DWCUtilRakuRakuDone_LoadGraphics(void) {
    DWCUtil_LoadGraphic(data_0210e028, (u32)GX_LoadBG2Scr);
    *(volatile u16 *)0x4001008 = ((*(volatile u16 *)0x4001008 & ~3) | 3);
    *(volatile u16 *)0x400100a = ((*(volatile u16 *)0x400100a & ~3) | 3);
    *(volatile u16 *)0x4000008 = ((*(volatile u16 *)0x4000008 & ~3) | 3);
    *(volatile u16 *)0x400000a = ((*(volatile u16 *)0x400000a & ~3) | 3);
    *(volatile u16 *)0x400000c = ((*(volatile u16 *)0x400000c & ~3) | 3);
}

void DWCUtilRakuRakuDone_StartFadeIn(void) {
    DWCUtilFade_Start(2, 0, 0x15, 8);
    DWCUtilGx_ShowPlanes(0, 0x15);
    DWCUtil_SetState((u32)DWCUtilRakuRakuDone_WaitFadeIn);
}

void DWCUtilRakuRakuDone_WaitFadeIn(void) {
    s32 t0 = DWCUtilFade_IsActive(0);
    if (t0 == 0) {
        DWCUtil_SetState((u32)DWCUtilRakuRakuDone_Main);
    }
}

void DWCUtilRakuRakuDone_Main(void) {
    DWCUtilRakuRakuDone_CheckTimer();
    DWCUtilRakuRakuDone_unk_02085d8c();
}

void DWCUtilRakuRakuDone_unk_02085d8c(void) {
}

void DWCUtilRakuRakuDone_StartFadeOut(void) {
    DWCUtilFade_Start(3, 1, 1, 8);
    DWCUtilFade_Start(3, 0, 0x15, 8);
    DWCUtil_SetState((u32)DWCUtilRakuRakuDone_WaitFadeOut);
}

void DWCUtilRakuRakuDone_WaitFadeOut(void) {
    s32 t0 = DWCUtilFade_IsActive(1);
    if (t0 == 0) {
        s32 t1 = DWCUtilFade_IsActive(0);
        if (t1 == 0) {
            DWCUtilText_DestroyBgCanvasOfScreen(0);
            DWCUtil_ClearTopMessage();
            DWCUtilGx_HidePlanes(1, 1);
            DWCUtilGx_HidePlanes(0, 0x15);
            DWCUtil_SetTransition(0, 0);
            DWCUtil_SetSceneArgs(0, 1);
            DWCUtil_SetState((u32)DWCUtilStartTest_Init);
        }
    }
}

void DWCUtilRakuRakuDone_CheckTimer(void) {
    s32 t0 = (*(u8 *)sTimer_util_rakuraku_done + 0x1);
    *(u8 *)sTimer_util_rakuraku_done = t0;
    if ((u32)*(u8 *)sTimer_util_rakuraku_done >= (u32)0x78) {
        ((s32 (*)())DWCUtil_SetState)((u32)DWCUtilRakuRakuDone_StartFadeOut, t0);
    }
}

#pragma thumb reset

