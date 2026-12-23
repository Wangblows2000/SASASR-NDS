#include <nitro/types.h>
#include "libs/DWC/util/util_connection.h"
#include "libs/DWC/util/util_bg.h"
#include "libs/DWC/util/util_boot.h"
#include "libs/DWC/util/util_button_bar.h"
#include "libs/DWC/util/util_cell.h"
#include "libs/DWC/util/util_common.h"
#include "libs/DWC/util/util_config.h"
#include "libs/DWC/util/util_cursor.h"
#include "libs/DWC/util/util_fade.h"
#include "libs/DWC/util/util_file.h"
#include "libs/DWC/util/util_gx.h"
#include "libs/DWC/util/util_headline.h"
#include "libs/DWC/util/util_heap.h"
#include "libs/DWC/util/util_input.h"
#include "libs/DWC/util/util_main.h"
#include "libs/DWC/util/util_message_box.h"
#include "libs/DWC/util/util_obj.h"
#include "libs/DWC/util/util_select_method.h"
#include "libs/DWC/util/util_setting_list.h"
#include "libs/DWC/util/util_sound.h"
#include "libs/DWC/util/util_step_bar.h"
#include "libs/DWC/util/util_top_menu.h"
#include "libs/DWC/util/util_usb_guide.h"
#include "libs/NitroSDK/gx/gx_load2d.h"

typedef struct UnkCtx_020868f0 UnkCtx_020868f0;
typedef struct UnkStruct_0208897c_DWCUtilConnection_StartFadeOut UnkStruct_0208897c_DWCUtilConnection_StartFadeOut;
typedef struct UnkStruct_0212032c UnkStruct_0212032c;

struct UnkStruct_0212032c {
    u8 f0;
};

struct UnkStruct_0208897c_DWCUtilConnection_StartFadeOut {
    u8 pad0[0xe7];
    u8 fe7;
};

struct UnkCtx_020868f0 {
    u8 pad0[0xe7];
    u8 fe7;
};

#pragma thumb on

void DWCUtilConnection_Init(void) {
    ConnectionWork *w = ((ConnectionWork * (*)(s32, s32))DWCUtilHeap_Alloc)(0x20, 4);
    sState_util_connection.work = w;
    w->exitReason = 0;
    DWCUtilConnection_LoadGraphics();
    DWCUtilHeadline_Show(1);
    DWCUtil_DrawTopMessage((void *)0x2f, (void *)-1, 0);
    DWCUtil_ShowStepBar(0);
    DWCUtilConnection_CreateIcons();
    DWCUtilConnection_UpdateCursor();
    DWCUtil_SetState((s32)DWCUtilConnection_StartFadeIn);
}

#define REG_BG1CNT (*(vu16 *)0x0400000a)
#define REG_BG2CNT (*(vu16 *)0x0400000c)
#define REG_DB_BG0CNT (*(vu16 *)0x04001008)
#define REG_DB_BG1CNT (*(vu16 *)0x0400100a)

void DWCUtilConnection_LoadGraphics(void) {
    UnkName_020fdc28 name = data_020fdc28;
    ((void (*)(void *, void (*)(void)))DWCUtil_LoadGraphic)(data_0210e0c4, ((void (*)(void))GX_LoadOBJPltt));
    ((void (*)(void *, void (*)(void)))DWCUtil_LoadGraphic)(data_0210e0d8, ((void (*)(void))GX_LoadBG2Char));
    ((void (*)(void *, void (*)(void)))DWCUtil_LoadGraphic)(data_0210e0f0, ((void (*)(void))GX_LoadBGPltt));
    ((void (*)(void *, void (*)(void)))DWCUtil_LoadGraphic)(data_0210e108, ((void (*)(void))GX_LoadBG2Scr));
    sState_util_connection.work->highlightPalette = DWCUtilFile_Load((const char *)DWCUtil_LocalizePath((u8 *)&name), 0, 4);
    DWCUtilGx_ShowPlanes(1, 0x10);
    REG_DB_BG0CNT = (REG_DB_BG0CNT & ~3) | 3;
    REG_DB_BG1CNT = (REG_DB_BG1CNT & ~3) | 3;
    REG_BG1CNT = (REG_BG1CNT & ~3) | 3;
    REG_BG2CNT = (REG_BG2CNT & ~3) | 3;
}

void DWCUtilConnection_CreateIcons(void) {
    s32 i;
    s32 sel;
    s32 j;
    for (i = 0; i < 3; i++) {
        sel = DWCUtilConfig_GetStatus(i);
        if (sel == 0xff) {
            sel = 3;
        } else {
            sState_util_connection.work->eraseButtons[i] = DWCUtilCell_CreateObj(0, 0x11, 1);
            j = i + 3;
            DWCUtilObj_SetPosition((DWCUtilObj *)sState_util_connection.work->eraseButtons[i], -1, kIconPos_util_connection[j].x, kIconPos_util_connection[j].y);
            DWCUtilObj_SetPriority((DWCUtilObj *)sState_util_connection.work->eraseButtons[i], -1, 3);
        }
        sState_util_connection.work->icons[i] = DWCUtilCell_CreateObj(0, kIconCells_util_connection[sel], 1);
        DWCUtilObj_SetPosition((DWCUtilObj *)sState_util_connection.work->icons[i], -1, kIconPos_util_connection[i].x, kIconPos_util_connection[i].y);
        DWCUtilObj_SetPriority((DWCUtilObj *)sState_util_connection.work->icons[i], -1, 3);
    }
}

void DWCUtilConnection_StartFadeIn(void) {
    DWCUtilFade_Start(2, 1, 1, 8);
    DWCUtilFade_Start(2, 0, 0x14, 8);
    DWCUtilGx_ShowPlanes(1, 1);
    DWCUtilGx_ShowPlanes(0, 0x14);
    DWCUtil_SetState((u32)DWCUtilConnection_WaitFadeIn);
}

void DWCUtilConnection_WaitFadeIn(void) {
    s32 t0 = DWCUtilFade_IsActive(1);
    if (t0 == 0) {
        s32 t1 = DWCUtilFade_IsActive(0);
        if (t1 == 0) {
            DWCUtil_ShowButtonBar(0);
            DWCUtil_SetState((u32)DWCUtilConnection_WaitButtonsOpen);
        }
    }
}

void DWCUtilConnection_WaitButtonsOpen(void) {
    s32 t0 = DWCUtilButtonBar_GetPressed();
    if (t0 != -2) {
        s32 t1 = ((s32 (*)())DWCUtilStepBar_IsMoving)(t0, -2);
        if (t1 != 1) {
            DWCUtilButtonBar_EnableInput();
            DWCUtil_SetState((u32)DWCUtilConnection_Main);
        }
    }
}

void DWCUtilConnection_Main(void) {
    DWCUtilConnection_HandleInput();
    DWCUtilConnection_unk_020867a8();
    DWCUtilConnection_CheckResult();
}

void DWCUtilConnection_HandleInput(void) {
    u32 i;
    for (i = 0; i < 7; i++) {
        if (DWCUtilInput_IsTouchPressed((u8 *)&kItemRects_util_connection[i])) {
            DWCUtilButtonBar_Press(1);
            (*(UnkStruct_0212032c *)&sState_util_connection).f0 = i;
            DWCUtilConnection_UpdateCursor();
            return;
        }
    }
    if (DWCUtilInput_IsKeyPressed(1)) {
        DWCUtilButtonBar_Press(1);
        return;
    }
    if (DWCUtilInput_IsKeyPressed(2)) {
        DWCUtilButtonBar_Press(0);
        return;
    }
    if (DWCUtilInput_IsKeyRepeated(0x40)) {
        DWCUtilConnection_MoveCursor(1);
        return;
    }
    if (DWCUtilInput_IsKeyRepeated(0x80)) {
        DWCUtilConnection_MoveCursor(3);
        return;
    }
    if (DWCUtilInput_IsKeyRepeated(0x20)) {
        DWCUtilConnection_MoveCursor(0);
        return;
    }
    if (DWCUtilInput_IsKeyRepeated(0x10)) {
        DWCUtilConnection_MoveCursor(2);
    }
}

void DWCUtilConnection_unk_020867a8(void) {
}

void DWCUtilConnection_CheckResult(void) {
    s32 idx;
    s32 k;

    switch (DWCUtilButtonBar_GetPressed()) {
    case 0:
        switch (DWCUtil_GetStartMenu()) {
        case 0:
            DWCUtilSound_PlaySe(7);
            sState_util_connection.work->exitReason = 2;
            break;
        case 1:
            DWCUtilButtonBar_DisableInput();
            DWCUtil_SetState((s32)DWCUtilExit_StartFadeOut);
            return;
        }
        break;
    case 1:
        sState_util_connection.work->exitReason = 1;
        if (sState_util_connection.item >= 4) {
            idx = sState_util_connection.item - 4;
            if (DWCUtilConfig_GetStatus(idx) == 0xff) {
                DWCUtilSound_PlaySe(9);
                DWCUtilButtonBar_SetPressed(-1);
                return;
            }
            DWCUtilSound_PlaySe(6);
            k = DWCUtil_GetLanguage();
            DWCUtilMessageBox_Open(0x46, 0, 1, kEraseDigitPos_util_connection[k], idx + 1);
            DWCUtilConnection_ShowErasePressed();
            DWCUtilButtonBar_DisableInput();
            DWCUtil_SetState((s32)DWCUtilConnection_WaitEraseResult);
            return;
        }
        if (sState_util_connection.item <= 2) {
            ((void (*)(void))DWCUtilConfig_BeginEdit)();
        }
        DWCUtilSound_PlaySe(6);
        DWCUtilConnection_HighlightSelection();
        break;
    default:
        return;
    }
    DWCUtil_SetState((s32)DWCUtilConnection_BeginClose);
}

void DWCUtilConnection_BeginClose(void) {
    s32 t0 = *(u8 *)((u8 *)*(u32 *)((u8 *)((u8 *)&sState_util_connection) + 0x4) + 0x1d);
    if (t0 == 2) {
        ((s32 (*)())DWCUtilStepBar_Close)(t0);
    }
    DWCUtilButtonBar_DisableInput();
    DWCUtilFade_StartTimer(8);
    DWCUtil_SetState((u32)DWCUtilConnection_StartFadeOut);
}

void DWCUtilConnection_StartFadeOut(void) {
    if (DWCUtilFade_IsActive(1)) {
        return;
    }
    if (sState_util_connection.work->exitReason == 1) {
        if (sState_util_connection.item == 3 || ((UnkStruct_0208897c_DWCUtilConnection_StartFadeOut * (*)(void))DWCUtilConfig_GetEdited)()->fe7 != 0xff) {
            DWCUtilButtonBar_Close();
        }
    }
    DWCUtilFade_Start(3, 1, 1, 8);
    DWCUtilFade_Start(3, 0, 0x14, 8);
    DWCUtil_SetState((s32)DWCUtilConnection_WaitFadeOut);
}

void DWCUtilConnection_WaitFadeOut(void) {
    u32 i;

    if (DWCUtilFade_IsActive(1)) {
        return;
    }
    i = 0;
    if (DWCUtilFade_IsActive(0)) {
        return;
    }
    if (!DWCUtilStepBar_IsClosed()) {
        return;
    }
    if (!DWCUtilButtonBar_IsClosed()) {
        return;
    }
    for (; i < 3; i++) {
        if (sState_util_connection.work->icons[i]) {
            DWCUtilObj_Destroy((DWCUtilObj *)sState_util_connection.work->icons[i]);
        }
    }
    for (i = 0; i < 3; i++) {
        if (sState_util_connection.work->eraseButtons[i]) {
            DWCUtilObj_Destroy((DWCUtilObj *)sState_util_connection.work->eraseButtons[i]);
        }
    }
    DWCUtilCursor_Hide();
    DWCUtil_ClearTopMessage();
    ((void (*)(void *))DWCUtilFile_Unload)(sState_util_connection.work->highlightPalette);
    ((void (*)(void *, void (*)(void)))DWCUtil_LoadGraphic)(data_0210e11c, ((void (*)(void))GX_LoadOBJPltt));
    DWCUtilGx_HidePlanes(1, 1);
    DWCUtilGx_HidePlanes(0, 0x14);
    if (sState_util_connection.work->exitReason == 2) {
        DWCUtil_SetTransition(0, 0);
        DWCUtil_SetState((s32)DWCUtilTopMenu_Init);
    } else {
        switch (sState_util_connection.item) {
        case 0:
        case 1:
        case 2:
            DWCUtil_SetTransition(2, 0);
            if (((UnkCtx_020868f0 * (*)(void))DWCUtilConfig_GetEdited)()->fe7 == 0xff) {
                DWCUtil_SetState((s32)DWCUtilSelectMethod_Init);
            } else {
                DWCUtil_SetSceneArgs(0, 0);
                DWCUtilSettingList_SetIsFromMethodMenu(0);
                DWCUtil_SetState((s32)DWCUtilSettingList_Init);
            }
            break;
        case 3:
            DWCUtil_SetTransition(2, 1);
            DWCUtil_SetState((s32)DWCUtilUsbGuide_Init);
            break;
        }
    }
    DWCUtilHeap_FreeAndClear((u8 *)&data_02120330);
}

void DWCUtilConnection_UpdateCursor(void) {
    s32 t0 = *(u8 *)((u8 *)&sState_util_connection);
    if ((u32)t0 < (u32)4) {
        DWCUtilCursor_ShowBox(*(u16 *)((u8 *)kCursorRects_util_connection + (t0 << 3)), *(u16 *)((u8 *)data_020fdbec + (t0 << 3)), *(u16 *)((u8 *)data_020fdbea + (t0 << 3)), *(u16 *)((u8 *)data_020fdbee + (t0 << 3)));
        return;
    }
    DWCUtilCursor_ShowPair(0, *(u16 *)((u8 *)kCursorRects_util_connection + (t0 << 3)), *(u16 *)((u8 *)data_020fdbec + (t0 << 3)), *(u16 *)((u8 *)data_020fdbea + (t0 << 3)));
}

void DWCUtilConnection_MoveCursor(s32 dir) {
    BOOL snd = TRUE;
    u8 col;
    s32 t;

    switch (sState_util_connection.item) {
    case 0:
        sState_util_connection.work->column = 0;
        if (dir == 0) {
            sState_util_connection.item = 2;
        } else if (dir == 2) {
            sState_util_connection.item = 1;
        } else if (dir == 1) {
            sState_util_connection.item = 3;
        } else {
            sState_util_connection.item = 4;
        }
        break;
    case 1:
        sState_util_connection.work->column = 1;
        if (dir == 0) {
            sState_util_connection.item = 0;
        } else if (dir == 2) {
            sState_util_connection.item = 2;
        } else if (dir == 1) {
            sState_util_connection.item = 3;
        } else {
            sState_util_connection.item = 5;
        }
        break;
    case 2:
        sState_util_connection.work->column = 2;
        if (dir == 0) {
            sState_util_connection.item = 1;
        } else if (dir == 2) {
            sState_util_connection.item = 0;
        } else if (dir == 1) {
            sState_util_connection.item = 3;
        } else {
            sState_util_connection.item = 6;
        }
        break;
    case 3:
        col = sState_util_connection.work->column;
        t = col + 4;
        if (dir == 1) {
            sState_util_connection.item = t;
        } else if (dir == 3) {
            sState_util_connection.item = col;
        } else {
            snd = FALSE;
        }
        break;
    case 4:
        col = 0;
        sState_util_connection.work->column = col;
        if (dir == 0) {
            sState_util_connection.item = 6;
        } else if (dir == 2) {
            sState_util_connection.item = 5;
        } else if (dir == 1) {
            sState_util_connection.item = col;
        } else {
            sState_util_connection.item = 3;
        }
        break;
    case 5:
        col = 1;
        sState_util_connection.work->column = col;
        if (dir == 0) {
            sState_util_connection.item = 4;
        } else if (dir == 2) {
            sState_util_connection.item = 6;
        } else if (dir == 1) {
            sState_util_connection.item = col;
        } else {
            sState_util_connection.item = 3;
        }
        break;
    case 6:
        col = 2;
        sState_util_connection.work->column = col;
        if (dir == 0) {
            sState_util_connection.item = 5;
        } else if (dir == 2) {
            sState_util_connection.item = 4;
        } else if (dir == 1) {
            sState_util_connection.item = col;
        } else {
            sState_util_connection.item = 3;
        }
        break;
    }
    if (snd) {
        DWCUtilSound_PlaySe(8);
        DWCUtilConnection_UpdateCursor();
    }
}

void DWCUtilConnection_ShowErasePressed(void) {
    s32 j = sState_util_connection.item - 4;
    s32 k;
    DWCUtilCell_CopyToOam(0, 0x32, (u8 *)DWCUtilObj_GetOam((u8 *)sState_util_connection.work->eraseButtons[j], 0));
    k = j + 3;
    DWCUtilObj_SetPosition((DWCUtilObj *)sState_util_connection.work->eraseButtons[j], -1, kIconPos_util_connection[k].x, data_020fdb9a[k].x);
    DWCUtilObj_SetPriority((DWCUtilObj *)sState_util_connection.work->eraseButtons[j], -1, 3);
}

void DWCUtilConnection_WaitEraseResult(void) {
    s32 idx = sState_util_connection.item - 4;

    switch (DWCUtilMessageBox_GetResult()) {
    case 1:
        DWCUtilSound_PlaySe(0xe);
        DWCUtilConfig_EraseSlot(idx);
        DWCUtilCell_CopyToOam(0, 0x56, (u8 *)DWCUtilObj_GetOam((u8 *)sState_util_connection.work->icons[idx], 0));
        DWCUtilObj_SetPosition((DWCUtilObj *)sState_util_connection.work->icons[idx], -1, kIconPos_util_connection[idx].x, data_020fdb9a[idx].x);
        DWCUtilObj_SetPriority((DWCUtilObj *)sState_util_connection.work->icons[idx], -1, 3);
        DWCUtilObj_Destroy((DWCUtilObj *)sState_util_connection.work->eraseButtons[idx]);
        sState_util_connection.work->eraseButtons[idx] = NULL;
        break;
    case 0:
        DWCUtilSound_PlaySe(7);
        DWCUtilCell_CopyToOam(0, 0x11, (u8 *)DWCUtilObj_GetOam((u8 *)sState_util_connection.work->eraseButtons[idx], 0));
        DWCUtilObj_SetPosition((DWCUtilObj *)sState_util_connection.work->eraseButtons[idx], -1, kIconPos_util_connection[(u32)(idx + 3)].x, data_020fdb9a[(u32)(idx + 3)].x);
        DWCUtilObj_SetPriority((DWCUtilObj *)sState_util_connection.work->eraseButtons[idx], -1, 3);
        break;
    default:
        return;
    }
    DWCUtilMessageBox_Close();
    DWCUtil_SetState((s32)DWCUtilConnection_WaitMessageClosed);
}

void DWCUtilConnection_WaitMessageClosed(void) {
    s32 t0 = DWCUtilMessageBox_IsOpen();
    if (t0 == 0) {
        DWCUtilButtonBar_EnableInput();
        DWCUtil_SetState((u32)DWCUtilConnection_Main);
    }
}

void DWCUtilConnection_HighlightSelection(void) {
    UnkTab4_02086c9c a = kHighlightRows_util_connection;
    UnkTab4_02086c9c b = kIconPalettes_util_connection;
    s32 s;
    if (sState_util_connection.item <= 3) {
        DWCUtilBg_TransferPaletteRow((s32)sState_util_connection.work->highlightPalette, a.v[sState_util_connection.item], a.v[sState_util_connection.item]);
        if (sState_util_connection.item != 3) {
            s = ((s32 (*)(void))DWCUtilConfig_GetStatus)();
            if (s > 2) {
                s = 3;
            }
            DWCUtilObj_SetModeAndPalette((DWCUtilObj *)sState_util_connection.work->icons[sState_util_connection.item], -1, 0, b.v[s]);
        }
    }
}

#pragma thumb reset

