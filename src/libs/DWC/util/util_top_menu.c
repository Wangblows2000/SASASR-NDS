#include <nitro/types.h>
#include "libs/DWC/util/util_top_menu.h"
#include "libs/DWC/util/util_bg.h"
#include "libs/DWC/util/util_boot.h"
#include "libs/DWC/util/util_button_bar.h"
#include "libs/DWC/util/util_common.h"
#include "libs/DWC/util/util_connection.h"
#include "libs/DWC/util/util_cursor.h"
#include "libs/DWC/util/util_fade.h"
#include "libs/DWC/util/util_file.h"
#include "libs/DWC/util/util_gx.h"
#include "libs/DWC/util/util_headline.h"
#include "libs/DWC/util/util_input.h"
#include "libs/DWC/util/util_main.h"
#include "libs/DWC/util/util_opt_menu.h"
#include "libs/DWC/util/util_sound.h"
#include "libs/DWC/util/util_step_bar.h"
#include "libs/NitroSDK/gx/gx_load2d.h"

typedef struct UnkBgCnt_0207f900 UnkBgCnt_0207f900;
typedef struct UnkEntry_020fd8f4 UnkEntry_020fd8f4;
typedef struct UnkTab_0207fa2c UnkTab_0207fa2c;

struct UnkTab_0207fa2c {
    u16 v;
    u16 pad[3];
};

struct UnkEntry_020fd8f4 {
    u16 v;
    u16 pad[3];
};

struct UnkBgCnt_0207f900 {
    u16 priority : 2;
    u16 rest : 14;
};

#pragma thumb on

void DWCUtilTopMenu_Init(void) {
    DWCUtilTopMenu_LoadGraphics();
    DWCUtilHeadline_Show(0);
    DWCUtil_DrawTopMessage((void *)0x2e, (void *)-1, 0);
    DWCUtilStepBar_LoadPicture(4);
    DWCUtilCursor_ShowBox(((UnkEntry_020fd8f4 *)kItemCursorRects_util_top_menu)[(*(u8 *)&sWork_util_top_menu)].v, ((UnkEntry_020fd8f4 *)data_020fd8f8)[(*(u8 *)&sWork_util_top_menu)].v,
                  ((UnkEntry_020fd8f4 *)data_020fd8f6)[(*(u8 *)&sWork_util_top_menu)].v, ((UnkEntry_020fd8f4 *)data_020fd8fa)[(*(u8 *)&sWork_util_top_menu)].v);
    DWCUtil_SetState((s32)DWCUtilTopMenu_StartFadeIn);
}

void DWCUtilTopMenu_LoadGraphics(void) {
    UnkName_020fd904 name = data_020fd904;
    ((void (*)(void *, void (*)(void)))DWCUtil_LoadGraphic)(data_0210dc2c, ((void (*)(void))GX_LoadBG2Char));
    ((void (*)(void *, void (*)(void)))DWCUtil_LoadGraphic)(data_0210dc44, ((void (*)(void))GX_LoadBGPltt));
    ((void (*)(void *, void (*)(void)))DWCUtil_LoadGraphic)(data_0210dc5c, ((void (*)(void))GX_LoadBG2Scr));
    sWork_util_top_menu.highlightPalette = DWCUtilFile_Load((const char *)DWCUtil_LocalizePath(name.name), 0, 4);
    ((UnkBgCnt_0207f900 *)0x04001008)[0].priority = 3;
    ((UnkBgCnt_0207f900 *)0x04001008)[1].priority = 3;
    ((UnkBgCnt_0207f900 *)0x0400000a)[0].priority = 3;
    ((UnkBgCnt_0207f900 *)0x0400000a)[1].priority = 3;
}

void DWCUtilTopMenu_StartFadeIn(void) {
    DWCUtilFade_Start(2, 1, 1, 8);
    DWCUtilFade_Start(2, 0, 0x14, 8);
    DWCUtilGx_ShowPlanes(1, 1);
    DWCUtilGx_ShowPlanes(0, 0x14);
    DWCUtil_SetState((u32)DWCUtilTopMenu_WaitFadeIn);
}

void DWCUtilTopMenu_WaitFadeIn(void) {
    s32 t0 = DWCUtilFade_IsActive(1);
    if (t0 == 0) {
        s32 t1 = DWCUtilFade_IsActive(0);
        if (t1 == 0) {
            DWCUtil_ShowButtonBar(0);
            DWCUtil_SetState((u32)DWCUtilTopMenu_WaitButtonsOpen);
        }
    }
}

void DWCUtilTopMenu_WaitButtonsOpen(void) {
    s32 t0 = DWCUtilButtonBar_GetPressed();
    if (t0 != -2) {
        ((s32 (*)())DWCUtilButtonBar_EnableInput)(t0, -2);
        DWCUtil_SetState((u32)DWCUtilTopMenu_Main);
    }
}

void DWCUtilTopMenu_Main(void) {
    DWCUtilTopMenu_HandleInput();
    DWCUtilTopMenu_unk_0207faf0();
    DWCUtilTopMenu_CheckResult();
}

void DWCUtilTopMenu_HandleInput(void) {
    u32 i;

    for (i = 0; i < 2; i++) {
        if (DWCUtilInput_IsTouchPressed(kItemTouchRects_util_top_menu[i])) {
            DWCUtilButtonBar_Press(1);
            (*(u8 *)&sWork_util_top_menu) = i;
            DWCUtilCursor_ShowBox(((UnkTab_0207fa2c *)kItemCursorRects_util_top_menu)[(*(u8 *)&sWork_util_top_menu)].v, ((UnkTab_0207fa2c *)data_020fd8f8)[(*(u8 *)&sWork_util_top_menu)].v,
                          ((UnkTab_0207fa2c *)data_020fd8f6)[(*(u8 *)&sWork_util_top_menu)].v, ((UnkTab_0207fa2c *)data_020fd8fa)[(*(u8 *)&sWork_util_top_menu)].v);
            return;
        }
    }
    if (DWCUtilInput_IsKeyPressed(1)) {
        DWCUtilButtonBar_Press(1);
    } else if (DWCUtilInput_IsKeyPressed(2)) {
        DWCUtilButtonBar_Press(0);
    } else if (DWCUtilInput_IsKeyRepeated(0x40)) {
        DWCUtilTopMenu_MoveSelection(1);
    } else if (DWCUtilInput_IsKeyRepeated(0x80)) {
        DWCUtilTopMenu_MoveSelection(3);
    } else if (DWCUtilInput_IsKeyRepeated(0x20)) {
        DWCUtilTopMenu_MoveSelection(0);
    } else if (DWCUtilInput_IsKeyRepeated(0x10)) {
        DWCUtilTopMenu_MoveSelection(2);
    }
}

void DWCUtilTopMenu_unk_0207faf0(void) {
}

void DWCUtilTopMenu_CheckResult(void) {
    switch (DWCUtilButtonBar_GetPressed()) {
    case 0:
        DWCUtilSound_PlaySe(7);
        DWCUtil_SetState((s32)DWCUtilExit_StartFadeOut);
        break;
    case 1:
        DWCUtilSound_PlaySe(6);
        DWCUtilTopMenu_HighlightSelectedItem();
        DWCUtil_SetState((s32)DWCUtilTopMenu_BeginClose);
        break;
    }
}

void DWCUtilTopMenu_BeginClose(void) {
    DWCUtilButtonBar_DisableInput();
    DWCUtilFade_StartTimer(8);
    DWCUtil_SetState((u32)DWCUtilTopMenu_StartFadeOut);
}

void DWCUtilTopMenu_StartFadeOut(void) {
    s32 t0 = DWCUtilFade_IsActive(1);
    if (t0 == 0) {
        DWCUtilFade_Start(3, 1, 1, 8);
        DWCUtilFade_Start(3, 0, 0x16, 8);
        DWCUtil_SetState((u32)DWCUtilTopMenu_WaitFadeOut);
    }
}

void DWCUtilTopMenu_WaitFadeOut(void) {
    if (DWCUtilFade_IsActive(1)) {
        return;
    }
    if (DWCUtilFade_IsActive(0)) {
        return;
    }
    DWCUtilCursor_Hide();
    DWCUtil_ClearTopMessage();
    ((void (*)(void *))DWCUtilFile_Unload)(sWork_util_top_menu.highlightPalette);
    DWCUtilGx_HidePlanes(1, 1);
    DWCUtilGx_HidePlanes(0, 0x14);
    switch (sWork_util_top_menu.selection) {
    case 0:
        DWCUtil_SetTransition(1, 0);
        DWCUtil_SetState((s32)DWCUtilConnection_Init);
        break;
    case 1:
        DWCUtil_SetTransition(0, 0);
        DWCUtil_SetState((s32)DWCUtilOptMenu_Init);
        break;
    }
}

void DWCUtilTopMenu_MoveSelection(s32 p0) {
    if ((s32)p0 != 1) {
        if ((s32)p0 != 3) {
            s32 t0 = *(u8 *)((u8 *)&sWork_util_top_menu);
            *(u8 *)((u8 *)&sWork_util_top_menu) = (1 ^ *(u8 *)((u8 *)&sWork_util_top_menu));
            ((s32 (*)())DWCUtilSound_PlaySe)(8, t0);
            DWCUtilCursor_ShowBox(*(u16 *)((u8 *)kItemCursorRects_util_top_menu + (*(u8 *)((u8 *)&sWork_util_top_menu) << 3)), *(u16 *)((u8 *)data_020fd8f8 + (*(u8 *)((u8 *)&sWork_util_top_menu) << 3)), *(u16 *)((u8 *)data_020fd8f6 + (*(u8 *)((u8 *)&sWork_util_top_menu) << 3)), *(u16 *)((u8 *)data_020fd8fa + (*(u8 *)((u8 *)&sWork_util_top_menu) << 3)));
        }
    }
}

void DWCUtilTopMenu_HighlightSelectedItem(void) {
    UnkPair_020fd8e0 tab = kItemPaletteRow_util_top_menu;
    DWCUtilBg_TransferPaletteRow((s32)sWork_util_top_menu.highlightPalette, tab.v[sWork_util_top_menu.selection], tab.v[sWork_util_top_menu.selection]);
}

#pragma thumb reset

