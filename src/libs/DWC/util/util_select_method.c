#include <nitro/types.h>
#include "libs/DWC/util/util_select_method.h"
#include "libs/DWC/util/util_button_bar.h"
#include "libs/DWC/util/util_common.h"
#include "libs/DWC/util/util_fade.h"
#include "libs/DWC/util/util_file.h"
#include "libs/DWC/util/util_gx.h"
#include "libs/DWC/util/util_main.h"
#include "libs/NitroSDK/gx/gx_load2d.h"

#pragma thumb on

#define REG_BG1CNT (*(vu16 *)0x0400000a)
#define REG_BG2CNT (*(vu16 *)0x0400000c)
#define REG_DB_BG0CNT (*(vu16 *)0x04001008)
#define REG_DB_BG1CNT (*(vu16 *)0x0400100a)

void DWCUtilSelectMethod_LoadGraphics(void) {
    UnkName_020fdc6c name = data_020fdc6c;
    ((void (*)(void *, void (*)(void)))DWCUtil_LoadGraphic)(data_0210e134, ((void (*)(void))GX_LoadBG2Char));
    ((void (*)(void *, void (*)(void)))DWCUtil_LoadGraphic)(data_0210e14c, ((void (*)(void))GX_LoadBGPltt));
    ((void (*)(void *, void (*)(void)))DWCUtil_LoadGraphic)(data_0210e164, ((void (*)(void))GX_LoadBG2Scr));
    sWork_util_select_method.highlightPalette = DWCUtilFile_Load((const char *)DWCUtil_LocalizePath((u8 *)&name), 0, 4);
    REG_DB_BG0CNT = (REG_DB_BG0CNT & ~3) | 3;
    REG_DB_BG1CNT = (REG_DB_BG1CNT & ~3) | 3;
    REG_BG1CNT = (REG_BG1CNT & ~3) | 3;
    REG_BG2CNT = (REG_BG2CNT & ~3) | 3;
}

void DWCUtilSelectMethod_StartFadeIn(void) {
    DWCUtilFade_Start(2, 1, 1, 8);
    DWCUtilFade_Start(2, 0, 0x14, 8);
    DWCUtilGx_ShowPlanes(1, 1);
    DWCUtilGx_ShowPlanes(0, 0x14);
    DWCUtil_SetState((u32)DWCUtilSelectMethod_WaitFadeIn);
}

void DWCUtilSelectMethod_WaitFadeIn(void) {
    s32 t0 = DWCUtilFade_IsActive(1);
    if (t0 == 0) {
        s32 t1 = DWCUtilFade_IsActive(0);
        if (t1 == 0) {
            DWCUtil_ShowButtonBar(0);
            DWCUtil_SetState((u32)DWCUtilSelectMethod_WaitButtonsOpen);
        }
    }
}

void DWCUtilSelectMethod_WaitButtonsOpen(void) {
    s32 t0 = DWCUtilButtonBar_GetPressed();
    if (t0 != -2) {
        ((s32 (*)())DWCUtilButtonBar_EnableInput)(t0, -2);
        DWCUtil_SetState((u32)DWCUtilSelectMethod_Main);
    }
}

void DWCUtilSelectMethod_Main(void) {
    DWCUtilSelectMethod_HandleInput();
    DWCUtilSelectMethod_unk_02087018();
    DWCUtilSelectMethod_CheckResult();
}

#pragma thumb reset

