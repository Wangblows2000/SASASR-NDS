#include <nitro/types.h>
#include "libs/DWC/util/util_select_method.h"
#include "libs/DWC/util/util_aoss.h"
#include "libs/DWC/util/util_ap_search.h"
#include "libs/DWC/util/util_bg.h"
#include "libs/DWC/util/util_button_bar.h"
#include "libs/DWC/util/util_common.h"
#include "libs/DWC/util/util_connection.h"
#include "libs/DWC/util/util_cursor.h"
#include "libs/DWC/util/util_fade.h"
#include "libs/DWC/util/util_file.h"
#include "libs/DWC/util/util_gx.h"
#include "libs/DWC/util/util_main.h"
#include "libs/DWC/util/util_rakuraku_start.h"
#include "libs/DWC/util/util_setting_list.h"
#include "libs/DWC/util/util_sound.h"

#pragma thumb on

void DWCUtilSelectMethod_unk_02087018(void) {
}

void DWCUtilSelectMethod_CheckResult(void) {
    switch (DWCUtilButtonBar_GetPressed()) {
    case 0:
        DWCUtilSound_PlaySe(7);
        break;
    case 1:
        DWCUtilSound_PlaySe(6);
        DWCUtilSelectMethod_HighlightSelection();
        sWork_util_select_method.isDecided = 1;
        break;
    default:
        return;
    }
    DWCUtil_SetState((s32)DWCUtilSelectMethod_BeginClose);
}

void DWCUtilSelectMethod_BeginClose(void) {
    DWCUtilButtonBar_DisableInput();
    DWCUtilFade_StartTimer(8);
    DWCUtil_SetState((u32)DWCUtilSelectMethod_StartFadeOut);
}

void DWCUtilSelectMethod_StartFadeOut(void) {
    s32 t0 = DWCUtilFade_IsActive(1);
    if (t0 == 0) {
        s32 t1 = *(u8 *)((u8 *)((u8 *)&sWork_util_select_method) + 0x2);
        if (t1 != 0) {
            ((s32 (*)())DWCUtilButtonBar_Close)(t1);
        }
        DWCUtilFade_Start(3, 1, 1, 8);
        DWCUtilFade_Start(3, 0, 0x14, 8);
        DWCUtil_SetState((u32)DWCUtilSelectMethod_WaitFadeOut);
    }
}

void DWCUtilSelectMethod_WaitFadeOut(void) {
    if (DWCUtilFade_IsActive(1)) {
        return;
    }
    if (DWCUtilFade_IsActive(0)) {
        return;
    }
    if (!DWCUtilButtonBar_IsClosed()) {
        return;
    }
    DWCUtilCursor_Hide();
    DWCUtil_ClearTopMessage();
    ((void (*)(void *))DWCUtilFile_Unload)(sWork_util_select_method.highlightPalette);
    DWCUtilGx_HidePlanes(1, 1);
    DWCUtilGx_HidePlanes(0, 0x14);
    if (sWork_util_select_method.isDecided == 0) {
        DWCUtil_SetTransition(2, 0);
        DWCUtil_SetState((s32)DWCUtilConnection_Init);
        return;
    }
    switch (sWork_util_select_method.item) {
    case 0:
        DWCUtil_SetTransition(2, 1);
        DWCUtil_SetState((s32)DWCUtilApSearch_Init);
        return;
    case 1:
        DWCUtil_SetTransition(2, 1);
        DWCUtil_SetState((s32)DWCUtilAoss_Init);
        return;
    case 2:
        DWCUtil_SetTransition(2, 1);
        DWCUtil_SetState((s32)DWCUtilRakuRakuStart_Init);
        return;
    case 3:
        DWCUtil_SetTransition(2, 0);
        DWCUtil_SetSceneArgs(0, 0);
        DWCUtilSettingList_SetIsFromMethodMenu(1);
        DWCUtil_SetState((s32)DWCUtilSettingList_Init);
        return;
    }
}

void DWCUtilSelectMethod_MoveCursor(s32 col) {
    s32 cur = sWork_util_select_method.item;
    s32 v = kCursorMoves_util_select_method[DWCUtil_HasOption(1)][cur][col];
    if (v == -1) {
        return;
    }
    if (v == 0) {
        sWork_util_select_method.lowerItem = cur;
    }
    if (v == -2) {
        sWork_util_select_method.item = sWork_util_select_method.lowerItem;
    } else {
        sWork_util_select_method.item = v;
    }
    DWCUtilSound_PlaySe(8);
    DWCUtilCursor_ShowBox(kItemCursorRects_util_select_method[DWCUtil_HasOption(1)][sWork_util_select_method.item].v[0], data_020fdcc8[DWCUtil_HasOption(1)][sWork_util_select_method.item].v[0],
                  data_020fdcc6[DWCUtil_HasOption(1)][sWork_util_select_method.item].v[0], data_020fdcca[DWCUtil_HasOption(1)][sWork_util_select_method.item].v[0]);
}

void DWCUtilSelectMethod_HighlightSelection(void) {
    UnkTab4_020fdc40 tab = kPaletteRow_util_select_method;
    DWCUtilBg_TransferPaletteRow((s32)sWork_util_select_method.highlightPalette, tab.v[sWork_util_select_method.item], tab.v[sWork_util_select_method.item]);
}

#pragma thumb reset

