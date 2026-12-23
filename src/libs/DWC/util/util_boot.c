#include <nitro/types.h>
#include "libs/DWC/util/util_boot.h"
#include "libs/DWC/util/util_cell.h"
#include "libs/DWC/util/util_common.h"
#include "libs/DWC/util/util_config.h"
#include "libs/DWC/util/util_connection.h"
#include "libs/DWC/util/util_cursor.h"
#include "libs/DWC/util/util_fade.h"
#include "libs/DWC/util/util_gx.h"
#include "libs/DWC/util/util_headline.h"
#include "libs/DWC/util/util_main.h"
#include "libs/DWC/util/util_message.h"
#include "libs/DWC/util/util_task.h"
#include "libs/DWC/util/util_top_menu.h"
#include "libs/NitroSDK/gx/gx_load2d.h"

#pragma thumb on

void DWCUtilExit_StartFadeOut(void) {
    DWCUtilFade_Start(3, 1, 0x3f, 0x14);
    DWCUtilFade_Start(3, 0, 0x3f, 0x14);
    DWCUtil_SetState((u32)DWCUtilExit_WaitFadeOut);
}

void DWCUtilExit_WaitFadeOut(void) {
    if (DWCUtilFade_IsActive(1)) {
        return;
    }
    if (DWCUtilFade_IsActive(0)) {
        return;
    }
    DWCUtilTask_SetEnabled(0, 0);
    DWCUtilTask_SetEnabled(1, 0);
    DWCUtilCell_UnloadBank(1);
    DWCUtilCell_UnloadBank(0);
    DWCUtilHeadline_Shutdown();
    DWCUtilCursor_Shutdown();
    DWCUtilMessage_Unload((u8 *)gDWCUtilMessages);
    DWCUtilMessage_Shutdown();
    DWCUtilConfig_Destroy();
    DWCUtil_RequestExit();
}

#define REG_BG1CNT (*(vu16 *)0x0400000a)
#define REG_DB_BG1CNT (*(vu16 *)0x0400100a)

void DWCUtilBoot_Init(void) {
    char *name;

    DWCUtilConfig_Create();
    DWCUtilMessage_Init();
    DWCUtilCursor_Init();
    DWCUtilHeadline_Init();
    DWCUtil_InitTopMessage();
    if (DWCUtil_GetLanguage() == 1 && DWCUtil_HasOption(2)) {
        name = data_0210db14;
    } else {
        name = kMessageFiles_util_boot[DWCUtil_GetLanguage()];
    }
    (*(void * *)&gDWCUtilMessages) = DWCUtilMessage_Load(name);
    DWCUtilCell_LoadBank(1, (const char *)DWCUtil_LocalizePath(data_0210db24));
    DWCUtilCell_LoadBank(0, (const char *)DWCUtil_LocalizePath(data_0210db38));
    ((void (*)(char *, void (*)(void)))DWCUtil_LoadGraphic)(data_0210db4c, ((void (*)(void))GXS_LoadBG1Char));
    ((void (*)(char *, void (*)(void)))DWCUtil_LoadGraphic)(data_0210db60, ((void (*)(void))GXS_LoadBGPltt));
    ((void (*)(char *, void (*)(void)))DWCUtil_LoadGraphic)(data_0210db74, ((void (*)(void))GXS_LoadOBJ));
    ((void (*)(char *, void (*)(void)))DWCUtil_LoadGraphic)(data_0210db8c, ((void (*)(void))GXS_LoadOBJPltt));
    ((void (*)(char *, void (*)(void)))DWCUtil_LoadGraphic)(data_0210dba4, ((void (*)(void))GX_LoadBG2Char));
    ((void (*)(char *, void (*)(void)))DWCUtil_LoadGraphic)(data_0210dbbc, ((void (*)(void))GX_LoadBGPltt));
    ((void (*)(char *, void (*)(void)))DWCUtil_LoadGraphic)(data_0210dbd4, ((void (*)(void))GX_LoadOBJ));
    ((void (*)(char *, void (*)(void)))DWCUtil_LoadGraphic)(data_0210dbec, ((void (*)(void))GX_LoadOBJPltt));
    switch (DWCUtil_GetStartMenu()) {
    case 0:
        ((void (*)(char *, void (*)(void)))DWCUtil_LoadGraphic)(data_0210dc04, ((void (*)(void))GXS_LoadBG1Scr));
        break;
    case 1:
        ((void (*)(char *, void (*)(void)))DWCUtil_LoadGraphic)(data_0210dc18, ((void (*)(void))GXS_LoadBG1Scr));
        break;
    }
    REG_DB_BG1CNT = (u16)((REG_DB_BG1CNT & ~3) | 3);
    REG_BG1CNT = (u16)((REG_BG1CNT & ~3) | 3);
    REG_BG1CNT = (u16)((REG_BG1CNT & ~3) | 3);
    DWCUtilGx_ShowPlanes(1, 2);
    DWCUtilGx_ShowPlanes(0, 2);
    DWCUtil_SetState((s32)DWCUtilBoot_StartFadeIn);
}

void DWCUtilBoot_StartFadeIn(void) {
    DWCUtilFade_Start(2, 1, 2, 0x14);
    DWCUtilFade_Start(2, 0, 2, 0x14);
    DWCUtil_SetState((u32)DWCUtilBoot_WaitFadeIn);
}

void DWCUtilBoot_WaitFadeIn(void) {
    if (DWCUtilFade_IsActive(1)) {
        return;
    }
    if (DWCUtilFade_IsActive(0)) {
        return;
    }
    switch (DWCUtil_GetStartMenu()) {
    case 0:
        DWCUtil_SetTransition(0, 1);
        DWCUtil_SetState((s32)DWCUtilTopMenu_Init);
        break;
    case 1:
        DWCUtil_SetTransition(1, 1);
        DWCUtil_SetState((s32)DWCUtilConnection_Init);
        break;
    }
}

#pragma thumb reset

