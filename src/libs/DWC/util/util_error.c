#include <nitro/types.h>
#include "libs/DWC/util/util_error.h"
#include "libs/DWC/util/util_boot.h"
#include "libs/DWC/util/util_button_bar.h"
#include "libs/DWC/util/util_common.h"
#include "libs/DWC/util/util_connection.h"
#include "libs/DWC/util/util_fade.h"
#include "libs/DWC/util/util_gx.h"
#include "libs/DWC/util/util_input.h"
#include "libs/DWC/util/util_main.h"
#include "libs/DWC/util/util_message.h"
#include "libs/DWC/util/util_setting_list.h"
#include "libs/DWC/util/util_sound.h"
#include "libs/DWC/util/util_string.h"
#include "libs/DWC/util/util_text.h"
#include "libs/NitroSDK/gx/gx_load2d.h"
#include "libs/NitroSDK/os/os_printf.h"

#pragma thumb on

void DWCUtilError_Init(void) {
    DWCUtilError_LoadGraphics();
    DWCUtilError_DrawError();
    DWCUtil_SetState((u32)DWCUtilError_StartFadeIn);
}

void DWCUtilError_LoadGraphics(void) {
    DWCUtil_LoadGraphic(data_0210df24, (u32)GX_LoadBG2Scr);
    *(volatile u16 *)0x4001008 = ((*(volatile u16 *)0x4001008 & ~3) | 3);
    *(volatile u16 *)0x400100a = ((*(volatile u16 *)0x400100a & ~3) | 3);
    *(volatile u16 *)0x4000008 = ((*(volatile u16 *)0x4000008 & ~3) | 3);
    *(volatile u16 *)0x400000a = ((*(volatile u16 *)0x400000a & ~3) | 3);
    *(volatile u16 *)0x400000c = ((*(volatile u16 *)0x400000c & ~3) | 3);
}

void DWCUtilError_DrawError(void) {
    u16 wbuf[8];
    s32 mode;
    char buf[8];
    s32 icon = 0;
    s32 v;
    void *win;
    void *text;
    s32 y;
    s32 x;

    DWCUtil_GetSceneArgs(NULL, (u8 *)&mode);
    v = sErrorCode_util_error;
    if (v >= -20099) {
    } else if (v >= -20100) {
        icon = 0x2;
    } else if (v >= -20101) {
        icon = 0x13;
    } else if (v >= -20107) {
        icon = 0x2;
    } else if (v >= -20108) {
        icon = 0x12;
    } else if (v >= -20109) {
        icon = 0x2;
    } else if (v >= -20110) {
        icon = 0x3;
    } else if (v >= -20999) {
        icon = 0x2;
    } else if (v >= -22999) {
    } else if (v >= -23999) {
        icon = 0x13;
    } else if (v >= -49999) {
    } else if (v >= -50002) {
        icon = 0x7;
    } else if (v >= -50003) {
        icon = 0x5;
    } else if (v >= -50098) {
    } else if (v >= -50099) {
        if (mode == 2) {
            icon = 5;
        } else {
            icon = 7;
        }
    } else if (v >= -51098) {
    } else if (v >= -51099) {
        if (mode == 2) {
            icon = 5;
        } else {
            icon = 8;
        }
    } else if (v >= -51102) {
        icon = 0x9;
    } else if (v >= -51103) {
        icon = 0x5;
    } else if (v >= -51199) {
    } else if (v >= -51299) {
        icon = 0x14;
    } else if (v >= -51302) {
        icon = 0x15;
    } else if (v >= -51303) {
        icon = 0x4;
    } else if (v >= -51999) {
    } else if (v >= -52002) {
        icon = 0xa;
    } else if (v >= -52003) {
        icon = 0x16;
    } else if (v >= -52099) {
    } else if (v >= -52103) {
        icon = 0xb;
    } else if (v >= -52199) {
    } else if (v >= -52203) {
        icon = 0xb;
    } else if (v >= -52299) {
    } else if (v >= -52399) {
        icon = 0x2;
    } else if (v >= -52999) {
    } else if (v >= -53299) {
        icon = 0x2;
    }
    win = DWCUtilText_CreateBgCanvas(0, kFontByLanguage_util_error[DWCUtil_GetLanguage()]);
    text = (void *)DWCUtil_GetMessage((u8 *)gDWCUtilMessages, icon);
    OS_SNPrintf(buf, 8, data_0210df38, -sErrorCode_util_error);
    DWCUtilString_ToUtf16(wbuf, buf, 8);
    y = data_020fda6e[DWCUtil_GetLanguage() * 2];
    x = kCodePositions_util_error[DWCUtil_GetLanguage() * 2];
    DWCUtilText_DrawFixedPitch(win, x, y, 2, 10, wbuf, 0);
    DWCUtilText_DrawTextRect(win, 0xd, 0x3c, 0xe6, 0x5e, 2, DWCUtil_GetMessageTextFlags(), (s32)text);
    DWCUtilText_RequestUpload((s32)win);
}

void DWCUtilError_StartFadeIn(void) {
    DWCUtilFade_Start(2, 0, 0x15, 8);
    DWCUtilGx_ShowPlanes(0, 0x15);
    DWCUtil_SetState((u32)DWCUtilError_WaitFadeIn);
}

void DWCUtilError_WaitFadeIn(void) {
    s32 t0 = DWCUtilFade_IsActive(1);
    if (t0 == 0) {
        s32 t1 = DWCUtilFade_IsActive(0);
        if (t1 == 0) {
            DWCUtil_ShowButtonBar((void *)4);
            DWCUtil_SetState((u32)DWCUtilError_WaitButtonsOpen);
        }
    }
}

void DWCUtilError_WaitButtonsOpen(void) {
    s32 t0 = DWCUtilButtonBar_GetPressed();
    if (t0 != -2) {
        ((s32 (*)())DWCUtilButtonBar_EnableInput)(t0, -2);
        DWCUtil_SetState((u32)DWCUtilError_Main);
    }
}

void DWCUtilError_Main(void) {
    DWCUtilError_HandleInput();
    DWCUtilError_unk_02083dac();
    DWCUtilError_CheckResult();
}

void DWCUtilError_HandleInput(void) {
    s32 t0 = DWCUtilInput_IsKeyPressed(1);
    if (t0 != 0) {
        DWCUtilButtonBar_Press(0);
    }
}

void DWCUtilError_unk_02083dac(void) {
}

void DWCUtilError_CheckResult(void) {
    s32 t0 = DWCUtilButtonBar_GetPressed();
    if (t0 == 0) {
        DWCUtilSound_PlaySe(6);
        DWCUtil_SetState((u32)DWCUtilError_BeginClose);
    }
}

void DWCUtilError_BeginClose(void) {
    DWCUtilButtonBar_DisableInput();
    DWCUtilFade_StartTimer(8);
    DWCUtil_SetState((u32)DWCUtilError_StartFadeOut);
}

void DWCUtilError_StartFadeOut(void) {
    s32 t0 = DWCUtilFade_IsActive(1);
    if (t0 == 0) {
        DWCUtilButtonBar_Close();
        DWCUtilFade_Start(3, 1, 1, 8);
        DWCUtilFade_Start(3, 0, 0x15, 8);
        DWCUtil_SetState((u32)DWCUtilError_WaitFadeOut);
    }
}

void DWCUtilError_WaitFadeOut(void) {
    s32 v;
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
    DWCUtil_ClearTopMessage();
    DWCUtilGx_HidePlanes(1, 1);
    DWCUtilGx_HidePlanes(0, 0x15);
    DWCUtil_GetSceneArgs(NULL, (u8 *)&v);
    if (v != 0) {
        DWCUtil_SetTransition(2, 1);
        DWCUtil_SetState((s32)DWCUtilConnection_Init);
        return;
    }
    DWCUtil_SetTransition(2, 0);
    DWCUtil_SetSceneArgs(0, 0);
    DWCUtilSettingList_SetIsFromMethodMenu(0);
    DWCUtil_SetState((s32)DWCUtilSettingList_Init);
}

void DWCUtilError_SetCode(s32 p0) {
    *(u32 *)((u8 *)&sErrorCode_util_error) = p0;
}

#pragma thumb reset

