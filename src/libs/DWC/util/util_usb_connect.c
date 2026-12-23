#include <nitro/types.h>
#include "libs/DWC/util/util_usb_connect.h"
#include "libs/DWC/util/util_button_bar.h"
#include "libs/DWC/util/util_common.h"
#include "libs/DWC/util/util_connection.h"
#include "libs/DWC/util/util_fade.h"
#include "libs/DWC/util/util_gx.h"
#include "libs/DWC/util/util_headline.h"
#include "libs/DWC/util/util_icon.h"
#include "libs/DWC/util/util_input.h"
#include "libs/DWC/util/util_main.h"
#include "libs/DWC/util/util_message_box.h"
#include "libs/DWC/util/util_sound.h"
#include "libs/DWC/util/util_text.h"
#include "libs/DWC/util/util_usb_done.h"
#include "libs/DWC/util/util_usb_guide.h"
#include "libs/DWC/util/util_usb_search.h"
#include "libs/NitroSDK/gx/gx_load2d.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSDK/os/os_ownerInfo.h"

#pragma thumb on

s32 PAD_DetectFold_util_usb_connect(void) {
    if (((s32)(0x8000 & *(u16 *)0x2ffffa8) >> 0xf) != 0) {
        return 1;
    }
    return 0;
}

void DWCUtilUsbConnect_Init(void) {
    OSOwnerInfo info;
    u16 name[11];
    sResult_util_usb_connect = 0;
    DWCUtilUsbConnect_LoadGraphics();
    DWCUtilHeadline_Show(8);
    DWCUtil_ShowStepBar((void *)2);
    OS_GetOwnerInfo(&info);
    MIi_CpuClear16(0, name, sizeof(name));
    MIi_CpuCopy16(info.nickName, name, info.nickNameLength * 2);
    DWCUtil_DrawMessageWithName(name, (void *)0x28);
    DWCUtilIcon_Create(0);
    DWCUtilUsbSearch_Start((u32)DWCUtilUsbConnect_OnUsbResult);
    DWCUtilSound_PlaySe(0xb);
    DWCUtil_SetState((u32)DWCUtilUsbConnect_StartFadeIn);
}

void DWCUtilUsbConnect_LoadGraphics(void) {
    DWCUtil_LoadGraphic(data_0210e23c, (u32)GX_LoadBG2Char);
    DWCUtil_LoadGraphic(data_0210e254, (u32)GX_LoadBGPltt);
    DWCUtil_LoadGraphic(data_0210e26c, (u32)GX_LoadBG2Scr);
    *(volatile u16 *)0x4001008 = ((*(volatile u16 *)0x4001008 & ~3) | 3);
    *(volatile u16 *)0x400100a = ((*(volatile u16 *)0x400100a & ~3) | 3);
    *(volatile u16 *)0x4000008 = ((*(volatile u16 *)0x4000008 & ~3) | 3);
    *(volatile u16 *)0x400000a = ((*(volatile u16 *)0x400000a & ~3) | 3);
    *(volatile u16 *)0x400000c = ((*(volatile u16 *)0x400000c & ~3) | 3);
}

void DWCUtilUsbConnect_StartFadeIn(void) {
    DWCUtilFade_Start(2, 0, 0x15, 8);
    DWCUtilGx_ShowPlanes(0, 0x15);
    DWCUtil_SetState((u32)DWCUtilUsbConnect_WaitFadeIn);
}

void DWCUtilUsbConnect_WaitFadeIn(void) {
    s32 t0 = DWCUtilFade_IsActive(0);
    if (t0 == 0) {
        DWCUtil_ShowButtonBar((void *)2);
        DWCUtil_SetState((u32)DWCUtilUsbConnect_WaitButtonsOpen);
    }
}

void DWCUtilUsbConnect_WaitButtonsOpen(void) {
    s32 t0 = DWCUtilButtonBar_GetPressed();
    if (t0 != -2) {
        ((s32 (*)())DWCUtilButtonBar_EnableInput)(t0, -2);
        DWCUtil_SetState((u32)DWCUtilUsbConnect_Main);
    }
}

void DWCUtilUsbConnect_Main(void) {
    DWCUtilUsbConnect_HandleInput();
    DWCUtilUsbConnect_unk_02087df4();
    DWCUtilUsbConnect_CheckResult();
}

void DWCUtilUsbConnect_HandleInput(void) {
    s32 t0 = DWCUtilInput_IsKeyPressed(2);
    if (t0 != 0) {
        DWCUtilButtonBar_Press(0);
        return;
    }
    s32 t1 = PAD_DetectFold_util_usb_connect();
    if (t1 != 0) {
        DWCUtilButtonBar_Press(0);
    }
}

void DWCUtilUsbConnect_unk_02087df4(void) {
}

void DWCUtilUsbConnect_CheckResult(void) {
    s32 t0 = *(u8 *)((u8 *)&sResult_util_usb_connect);
    if (t0 == 0) {
        s32 t1 = ((s32 (*)())DWCUtilButtonBar_GetPressed)(t0);
        if (t1 == 0) {
            *(u8 *)((u8 *)&sResult_util_usb_connect) = 2;
            ((s32 (*)())DWCUtilSound_StopSe)(2);
            DWCUtilSound_PlaySe(7);
            DWCUtil_SetState((u32)DWCUtilUsbConnect_BeginClose);
        }
    }
}

void DWCUtilUsbConnect_BeginClose(void) {
    DWCUtilButtonBar_DisableInput();
    DWCUtilFade_StartTimer(8);
    DWCUtil_SetState((u32)DWCUtilUsbConnect_StartFadeOut);
}

void DWCUtilUsbConnect_StartFadeOut(void) {
    s32 t0 = DWCUtilFade_IsActive(1);
    if (t0 == 0) {
        DWCUtilButtonBar_Close();
        if ((u32)((u32)((*(u8 *)((u8 *)&sResult_util_usb_connect) + 0xfe) << 0x18) >> 0x18) <= (u32)1) {
            DWCUtilFade_Start(3, 1, 1, 8);
        }
        DWCUtilFade_Start(3, 0, 0x15, 8);
        DWCUtil_SetState((u32)DWCUtilUsbConnect_WaitFadeOut);
    }
}

void DWCUtilUsbConnect_WaitFadeOut(void) {
    if (DWCUtilFade_IsActive(0) == 0) {
        if (sResult_util_usb_connect == 2 && DWCUtilFade_IsActive(1) != 0) {
            return;
        }
        if (DWCUtilButtonBar_IsClosed()) {
            DWCUtilUsbSearch_Stop();
            DWCUtilIcon_Destroy();
            DWCUtilText_DestroyBgCanvasOfScreen(0);
            if ((u8)(sResult_util_usb_connect + 0xfe) <= 1) {
                DWCUtil_ClearTopMessage();
                DWCUtilGx_HidePlanes(1, 1);
            }
            DWCUtilGx_HidePlanes(0, 0x15);
            if (sResult_util_usb_connect == 2) {
                DWCUtil_SetTransition(2, 1);
                DWCUtil_SetState((u32)DWCUtilConnection_Init);
            } else if (sResult_util_usb_connect == 3) {
                DWCUtil_SetTransition(2, 1);
                DWCUtil_SetState((u32)DWCUtilUsbGuide_Init);
            } else {
                DWCUtil_SetTransition(0, 0);
                DWCUtil_SetState((u32)DWCUtilUsbDone_Init);
            }
        }
    }
}

void DWCUtilUsbConnect_OnUsbResult(s32 sel) {
    if (sResult_util_usb_connect != 0) {
        return;
    }
    switch (sel) {
    case 0:
        sResult_util_usb_connect = 3;
        DWCUtilSound_StopSe();
        DWCUtilSound_PlaySe(0x12);
        DWCUtilMessageBox_Open(0x10, 1, 1, -1, 0);
        DWCUtilButtonBar_DisableInput();
        DWCUtil_SetState((u32)DWCUtilUsbConnect_WaitMessageResult);
        break;
    case 1:
        sResult_util_usb_connect = 1;
        DWCUtilSound_StopSe();
        DWCUtil_SetState((u32)DWCUtilUsbConnect_BeginClose);
        break;
    case 2:
        DWCUtilSound_StopSe();
        DWCUtilUsbSearch_SetCallback(0);
        DWCUtilMessageBox_Open(0x11, 0, 1, -1, 0);
        DWCUtilButtonBar_DisableInput();
        DWCUtil_SetState((u32)DWCUtilUsbConnect_WaitRetryResult);
        break;
    case 3:
        sResult_util_usb_connect = 2;
        DWCUtilSound_StopSe();
        DWCUtilSound_PlaySe(9);
        DWCUtil_SetState((u32)DWCUtilUsbConnect_BeginClose);
        break;
    }
}

void DWCUtilUsbConnect_WaitMessageResult(void) {
    s32 t0 = DWCUtilMessageBox_GetResult();
    if (t0 == 0) {
        DWCUtilSound_PlaySe(6);
        DWCUtilMessageBox_Close();
        DWCUtil_SetState((u32)DWCUtilUsbConnect_WaitMessageClosed);
    }
}

void DWCUtilUsbConnect_WaitMessageClosed(void) {
    s32 t0 = DWCUtilMessageBox_IsOpen();
    if (t0 == 0) {
        DWCUtil_SetState((u32)DWCUtilUsbConnect_BeginClose);
    }
}

void DWCUtilUsbConnect_WaitRetryResult(void) {
    s32 x;
    switch (DWCUtilMessageBox_GetResult()) {
    case 1:
        sResult_util_usb_connect = 3;
        x = 6;
        break;
    case 0:
        sResult_util_usb_connect = 1;
        x = 7;
        break;
    default:
        return;
    }
    DWCUtilSound_PlaySe(x);
    DWCUtilMessageBox_Close();
    DWCUtil_SetState((u32)DWCUtilUsbConnect_WaitRetryClosed);
}

void DWCUtilUsbConnect_WaitRetryClosed(void) {
    s32 t0 = DWCUtilMessageBox_IsOpen();
    if (t0 == 0) {
        if (*(u8 *)((u8 *)&sResult_util_usb_connect) == 1) {
            DWCUtil_SetState((u32)DWCUtilUsbConnect_BeginClose);
            return;
        }
        DWCUtilSound_PlaySe(0xb);
        DWCUtilButtonBar_EnableInput();
        *(u8 *)((u8 *)&sResult_util_usb_connect) = 0;
        DWCUtilUsbSearch_SetCallback((u32)DWCUtilUsbConnect_OnUsbResult);
        DWCUtil_SetState((u32)DWCUtilUsbConnect_Main);
    }
}

#pragma thumb reset

