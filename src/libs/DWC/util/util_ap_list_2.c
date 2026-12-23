#include <nitro/types.h>
#include "libs/DWC/util/util_ap_list.h"
#include "libs/DWC/util/util_ap_scan.h"
#include "libs/DWC/util/util_bg.h"
#include "libs/DWC/util/util_button_bar.h"
#include "libs/DWC/util/util_cursor.h"
#include "libs/DWC/util/util_main.h"
#include "libs/DWC/util/util_message_box.h"
#include "libs/DWC/util/util_scroll_bar.h"
#include "libs/DWC/util/util_sound.h"
#include "libs/DWC/util/util_task.h"
#include "libs/NitroSDK/fx/fx_cp.h"
#include "libs/NitroSystem/g2d/types.h"

#pragma thumb on

void DWCUtilApList_SetRowIcons(s32 idx, s32 slot) {
    GXOamAttr *oam;
    if (idx < sState_util_ap_list.work->apCount) {
        oam = sState_util_ap_list.work->securityOam[slot];
        oam->attr2 = (oam->attr2 & ~0x3ff) | sState_util_ap_list.work->securityTiles[sState_util_ap_list.work->entries[idx].security];
        oam = sState_util_ap_list.work->signalOam[slot];
        oam->attr2 = (oam->attr2 & ~0x3ff) | sState_util_ap_list.work->signalTiles[sState_util_ap_list.work->entries[idx].linkLevel];
    }
}

void DWCUtilApList_SetIconPositions(void) {
    GXOamAttr *oam;
    s32 y;
    s32 n;
    s32 i;
    y = 0x36 - FX_ModS32(sState_util_ap_list.scrollY, 0x1c);
    n = sState_util_ap_list.work->apCount;
    if (n > 5) {
        n = 5;
    }
    for (i = 0; i < n; i++) {
        oam = sState_util_ap_list.work->securityOam[i];
        oam->attr01 = (oam->attr01 & 0xfe00ff00) | (u8)(y - 2) | 0xb30000;
        oam = sState_util_ap_list.work->signalOam[i];
        oam->attr01 = (oam->attr01 & 0xfe00ff00) | (u8)(y + 1) | 0xd20000;
        y += 0x1c;
    }
    sState_util_ap_list.work->needsBgUpdate = 1;
}

static inline void finish(void *task) {
    ((void (*)(s32))DWCUtilScrollBar_SetPosition)(FX_DivS32(sState_util_ap_list.scrollY * sState_util_ap_list.work->scrollBarRange, sState_util_ap_list.work->maxScrollY));
    DWCUtilScrollBar_Enable();
    DWCUtilApList_DrawCursor();
    sState_util_ap_list.work->scrollTask = NULL;
    DWCUtilTask_DeleteLater(0, (s32)task);
}

void DWCUtilApList_ScrollUpTask(void *task) {
    s32 rem;
    s32 step;
    DWCUtilScrollBar_Disable();
    DWCUtilCursor_Hide();
    if (sState_util_ap_list.scrollY > 4) {
        sState_util_ap_list.scrollY -= 4;
    } else {
        sState_util_ap_list.scrollY = 0;
    }
    step = 0x1c;
    rem = FX_ModS32(sState_util_ap_list.scrollY, step);
    if (rem == 0x18) {
        DWCUtilApList_DrawList();
        return;
    }
    if (rem > 0x18) {
        sState_util_ap_list.scrollY += (u16)(step - rem);
        rem = 0;
    }
    DWCUtilApList_SetIconPositions();
    if (rem == 0) {
        finish(task);
    }
}

void DWCUtilApList_ScrollDownTask(void *task) {
    s32 rem;
    DWCUtilScrollBar_Disable();
    DWCUtilCursor_Hide();
    sState_util_ap_list.scrollY += 4;
    rem = FX_ModS32(*(vu16 *)&sState_util_ap_list.scrollY, 0x1c);
    if (rem >= 4) {
        DWCUtilApList_SetIconPositions();
        return;
    }
    sState_util_ap_list.scrollY -= (u16)rem;
    DWCUtilApList_DrawList();
    finish(task);
}

void DWCUtilApList_VBlankTask(void) {
    if (*(u8 *)(*(u32 *)((u8 *)((u8 *)&sState_util_ap_list) + 0x4) + 0x56) != 0) {
        s32 t0 = FX_ModS32(*(u16 *)((u8 *)((u8 *)&sState_util_ap_list) + 0x2), 0x1c);
        *(volatile u32 *)0x4000010 = (((t0 - 0x32) << 0x10) & 0x1ff0000);
        *(volatile u32 *)0x4000018 = (((t0 - 0x32) << 0x10) & 0x1ff0000);
        *(u8 *)(*(u32 *)((u8 *)((u8 *)&sState_util_ap_list) + 0x4) + 0x56) = 0;
    }
}

void DWCUtilApList_DrawCursor(void) {
    s32 t0 = *(u8 *)((u8 *)&sState_util_ap_list);
    s32 v1 = 2;
    if ((u32)t0 >= (u32)4) {
        v1 = 3;
    }
    DWCUtilCursor_ShowPair(v1, *(u16 *)((u8 *)kCursorRects_util_ap_list + (t0 << 3)), *(u16 *)((u8 *)data_020fd9bc + (t0 << 3)), *(u16 *)((u8 *)data_020fd9ba + (t0 << 3)));
}

void DWCUtilApList_MoveCursor(s32 dir) {
    BOOL ok = TRUE;
    s32 sel = sState_util_ap_list.cursorItem;

    switch (sel) {
    case 0:
        if (dir == 1) {
            if (sState_util_ap_list.scrollY == 0) {
                sState_util_ap_list.cursorItem = 4;
                break;
            }
            DWCUtilSound_PlaySe(0x13);
            sState_util_ap_list.work->scrollTask = ((void * (*)(int, void (*)(void *), int, int))DWCUtilTask_Add)(0, DWCUtilApList_ScrollUpTask, 0, 0x78);
            return;
        }
        if (sState_util_ap_list.work->apCount > 1) {
            sState_util_ap_list.cursorItem = sel + 1;
            break;
        }
        ok = FALSE;
        break;
    case 1:
    case 2:
        if (dir == 1) {
            sState_util_ap_list.cursorItem = sel - 1;
            break;
        }
        if (sState_util_ap_list.work->apCount > sel + 1) {
            sState_util_ap_list.cursorItem = sel + 1;
            break;
        }
        ok = FALSE;
        break;
    case 3:
        if (dir == 1) {
            sState_util_ap_list.cursorItem = sel - 1;
            break;
        }
        DWCUtilApList_StartScrollDown();
        return;
    case 4:
        if (dir == 1) {
            ok = FALSE;
            break;
        }
        sState_util_ap_list.scrollY = 0;
        sState_util_ap_list.cursorItem = 0;
        DWCUtilApList_DrawList();
        ((void (*)(s32))DWCUtilScrollBar_SetPosition)(0);
        break;
    }
    if (!ok) {
        if (sState_util_ap_list.work->isKeyLimitReported == 0) {
            DWCUtilSound_PlaySe(9);
            sState_util_ap_list.work->isKeyLimitReported = 1;
        }
        return;
    }
    DWCUtilSound_PlaySe(8);
    DWCUtilApList_DrawCursor();
}

void DWCUtilApList_StartScrollUp(void) {
    if (sState_util_ap_list.scrollY == 0) {
        if (sState_util_ap_list.work->isKeyLimitReported == 0) {
            DWCUtilSound_PlaySe(9);
            sState_util_ap_list.work->isKeyLimitReported = 1;
        }
    } else {
        DWCUtilSound_PlaySe(0x13);
        sState_util_ap_list.work->scrollTask = ((void * (*)(s32, void (*)(void), s32, s32))DWCUtilTask_Add)(0, ((void (*)(void))DWCUtilApList_ScrollUpTask), 0, 0x78);
    }
}

void DWCUtilApList_StartScrollDown(void) {
    if (sState_util_ap_list.scrollY == sState_util_ap_list.work->maxScrollY || sState_util_ap_list.work->apCount <= 4) {
        if (sState_util_ap_list.work->isKeyLimitReported == 0) {
            DWCUtilSound_PlaySe(9);
            sState_util_ap_list.work->isKeyLimitReported = 1;
        }
    } else {
        DWCUtilSound_PlaySe(0x13);
        sState_util_ap_list.work->scrollTask = ((void * (*)(s32, void (*)(void), s32, s32))DWCUtilTask_Add)(0, ((void (*)(void))DWCUtilApList_ScrollDownTask), 0, 0x78);
    }
}

void DWCUtilApList_HighlightSearchButton(void) {
    UnkTab_020fd984 tab = kSearchButtonPalette_util_ap_list;
    DWCUtilBg_TransferPaletteRow((s32)sState_util_ap_list.work->palette, tab.v[0], tab.v[0]);
}

void DWCUtilApList_WaitMessageResult(void) {
    s32 t0 = DWCUtilMessageBox_GetResult();
    if (t0 == 0) {
        DWCUtilSound_PlaySe(6);
        DWCUtilMessageBox_Close();
        DWCUtil_SetState((u32)DWCUtilApList_WaitMessageClosed);
    }
}

void DWCUtilApList_WaitMessageClosed(void) {
    s32 t0 = DWCUtilMessageBox_IsOpen();
    if (t0 == 0) {
        DWCUtilButtonBar_EnableInput();
        DWCUtilScrollBar_Enable();
        DWCUtil_SetState((u32)DWCUtilApList_Main);
    }
}

#pragma thumb reset

