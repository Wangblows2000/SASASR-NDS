#include <nitro/types.h>
#include "libs/DWC/util/util_info.h"
#include "libs/DWC/bm/dwc_backup.h"
#include "libs/DWC/bm/dwc_util_wifiidtool.h"
#include "libs/DWC/util/util_button_bar.h"
#include "libs/DWC/util/util_common.h"
#include "libs/DWC/util/util_fade.h"
#include "libs/DWC/util/util_gx.h"
#include "libs/DWC/util/util_headline.h"
#include "libs/DWC/util/util_input.h"
#include "libs/DWC/util/util_main.h"
#include "libs/DWC/util/util_opt_menu.h"
#include "libs/DWC/util/util_sound.h"
#include "libs/DWC/util/util_string.h"
#include "libs/DWC/util/util_text.h"
#include "libs/NitroSDK/gx/gx_load2d.h"
#include "libs/NitroSDK/os/os_ownerInfo.h"
#include "libs/NitroSDK/os/os_printf.h"

#pragma thumb on

void DWCUtilInfo_Init(void) {
    DWCUtilInfo_LoadGraphics();
    DWCUtilHeadline_Show(0x11);
    DWCUtil_DrawTopMessage((void *)0x3a, (void *)-1, 0);
    DWCUtilInfo_DrawSystemInfo();
    DWCUtil_SetState((u32)DWCUtilInfo_StartFadeIn);
}

void DWCUtilInfo_LoadGraphics(void) {
    DWCUtil_LoadGraphic(data_0210dc98, (u32)GX_LoadBG2Scr);
    *(volatile u16 *)0x4001008 = ((*(volatile u16 *)0x4001008 & ~3) | 3);
    *(volatile u16 *)0x400100a = ((*(volatile u16 *)0x400100a & ~3) | 3);
    *(volatile u16 *)0x4000008 = ((*(volatile u16 *)0x4000008 & ~3) | 3);
    *(volatile u16 *)0x400000a = ((*(volatile u16 *)0x400000a & ~3) | 3);
    *(volatile u16 *)0x400000c = ((*(volatile u16 *)0x400000c & ~3) | 3);
}

void DWCUtilInfo_DrawSystemInfo(void)
{
    DWCWiFiInfo info;
    u32 d[4];
    u16 wbuf[21];
    char buf[20];
    u8 mac[6];
    void *win;
    u64 id;
    int i;

    win = DWCUtilText_CreateBgCanvas(0, 0);
    OS_GetMacAddress((s32)mac);
    OS_SNPrintf(buf, 0x14, data_0210dcac, mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]);
    DWCUtilString_ToUtf16(wbuf, buf, 0x14);
    DWCUtilText_DrawTextRect(win, 8, 0x40, 0xf0, 0x1c, 2, 0x480, (s32)wbuf);
    DWCi_BM_GetWiFiInfo((UnkStruct_02073dec *)&info);
    id = info.userId;
    if (id != 0) {
        d[3] = (u32)(id % 10 * 1000);
        id /= 10;
        for (i = 0; i < 3; i++) {
            d[2 - i] = (u32)(id % 10000);
            id /= 10000;
        }
        OS_SNPrintf(buf, 0x14, data_0210dccc, d[0], d[1], d[2], d[3]);
        DWCUtilString_ToUtf16(wbuf, buf, 0x14);
    } else {
        OS_SNPrintf(buf, 0x14, data_0210dce0);
        DWCUtilString_ToUtf16(wbuf, buf, 0x14);
    }
    DWCUtilText_DrawTextRect(win, 8, 0x78, 0xf0, 0x1c, 2, 0x480, (s32)wbuf);
    DWCUtilText_RequestUpload((s32)win);
}

void DWCUtilInfo_StartFadeIn(void) {
    DWCUtilFade_Start(2, 1, 1, 8);
    DWCUtilFade_Start(2, 0, 0x15, 8);
    DWCUtilGx_ShowPlanes(1, 1);
    DWCUtilGx_ShowPlanes(0, 0x15);
    DWCUtil_SetState((u32)DWCUtilInfo_WaitFadeIn);
}

void DWCUtilInfo_WaitFadeIn(void) {
    s32 t0 = DWCUtilFade_IsActive(1);
    if (t0 == 0) {
        s32 t1 = DWCUtilFade_IsActive(0);
        if (t1 == 0) {
            DWCUtil_ShowButtonBar((void *)2);
            DWCUtil_SetState((u32)DWCUtilInfo_WaitButtonsOpen);
        }
    }
}

void DWCUtilInfo_WaitButtonsOpen(void) {
    s32 t0 = DWCUtilButtonBar_GetPressed();
    if (t0 != -2) {
        ((s32 (*)())DWCUtilButtonBar_EnableInput)(t0, -2);
        DWCUtil_SetState((u32)DWCUtilInfo_Main);
    }
}

void DWCUtilInfo_Main(void) {
    DWCUtilInfo_HandleInput();
    DWCUtilInfo_unk_020802fc();
    DWCUtilInfo_CheckResult();
}

void DWCUtilInfo_HandleInput(void) {
    s32 t0 = DWCUtilInput_IsKeyPressed(2);
    if (t0 != 0) {
        DWCUtilButtonBar_Press(0);
    }
}

void DWCUtilInfo_unk_020802fc(void) {
}

void DWCUtilInfo_CheckResult(void) {
    s32 t0 = DWCUtilButtonBar_GetPressed();
    if (t0 == 0) {
        DWCUtilSound_PlaySe(7);
        DWCUtil_SetState((u32)DWCUtilInfo_BeginClose);
    }
}

void DWCUtilInfo_BeginClose(void) {
    DWCUtilButtonBar_DisableInput();
    DWCUtilFade_StartTimer(8);
    DWCUtil_SetState((u32)DWCUtilInfo_StartFadeOut);
}

void DWCUtilInfo_StartFadeOut(void) {
    s32 t0 = DWCUtilFade_IsActive(1);
    if (t0 == 0) {
        DWCUtilButtonBar_Close();
        DWCUtilFade_Start(3, 1, 1, 8);
        DWCUtilFade_Start(3, 0, 0x15, 8);
        DWCUtil_SetState((u32)DWCUtilInfo_WaitFadeOut);
    }
}

void DWCUtilInfo_WaitFadeOut(void) {
    s32 t0 = DWCUtilFade_IsActive(1);
    if (t0 == 0) {
        s32 t1 = DWCUtilFade_IsActive(0);
        if (t1 == 0) {
            s32 t2 = DWCUtilButtonBar_IsClosed();
            if (t2 != 0) {
                DWCUtilText_DestroyBgCanvasOfScreen(0);
                DWCUtil_ClearTopMessage();
                DWCUtilGx_HidePlanes(1, 1);
                DWCUtilGx_HidePlanes(0, 0x15);
                DWCUtil_SetTransition(0, 1);
                DWCUtil_SetState((u32)DWCUtilOptMenu_Init);
            }
        }
    }
}

#pragma thumb reset

