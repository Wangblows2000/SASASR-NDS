#include <nitro/types.h>
#include "libs/DWC/util/util_setting_list.h"
#include "libs/DWC/bm/dwc_backup.h"
#include "libs/DWC/util/util_bg.h"
#include "libs/DWC/util/util_config.h"
#include "libs/DWC/util/util_cursor.h"
#include "libs/DWC/util/util_main.h"
#include "libs/DWC/util/util_message_box.h"
#include "libs/DWC/util/util_scroll_bar.h"
#include "libs/DWC/util/util_sound.h"
#include "libs/DWC/util/util_task.h"
#include "libs/NitroSDK/fx/fx_cp.h"

typedef struct UnkObj_0212030c_DWCUtilSettingList_ScrollDownTask UnkObj_0212030c_DWCUtilSettingList_ScrollDownTask;
typedef struct UnkStruct_0208897c_DWCUtilSettingList_MoveCursor UnkStruct_0208897c_DWCUtilSettingList_MoveCursor;
typedef struct UnkStruct_0208897c_DWCUtilSettingList_UpdateCursorItem UnkStruct_0208897c_DWCUtilSettingList_UpdateCursorItem;
typedef struct UnkTimers_02085428 UnkTimers_02085428;

struct UnkStruct_0208897c_DWCUtilSettingList_MoveCursor {
    u8 pad0[0xf5];
    u8 xf5;
};

struct UnkObj_0212030c_DWCUtilSettingList_ScrollDownTask {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    u16 f4;             /* 0x04 scroll position */
    u8 pad6[2];
    UnkSub_0212030c *f8; /* 0x08 */
};

struct UnkTimers_02085428 {
    u8 pad0[4];
    u8 timer[4];    /* 0x04 */
};

struct UnkStruct_0208897c_DWCUtilSettingList_UpdateCursorItem {
    u8 pad0[0xf5];
    u8 ff5;
    u8 ff6;
};

/* menu/name-entry context at sState_util_setting_list (0x02084xxx-0x02085xxx) */

#pragma thumb on

void DWCUtilSettingList_ScrollDownTask(void *cb) {
    s32 r;
    DWCUtilScrollBar_Disable();
    DWCUtilCursor_Hide();
    (*(UnkObj_0212030c_DWCUtilSettingList_ScrollDownTask *)&sState_util_setting_list).f4 += 6;
    r = FX_ModS32(*(vu16 *)&(*(UnkObj_0212030c_DWCUtilSettingList_ScrollDownTask *)&sState_util_setting_list).f4, 0x1d);
    if (r >= 6) {
        DWCUtilSettingList_SetSpritePositions();
        return;
    }
    (*(UnkObj_0212030c_DWCUtilSettingList_ScrollDownTask *)&sState_util_setting_list).f4 -= (u16)r;
    DWCUtilSettingList_DrawList();
    ((void (*)(s32))DWCUtilScrollBar_SetPosition)((*(UnkObj_0212030c_DWCUtilSettingList_ScrollDownTask *)&sState_util_setting_list).f4 * 0x37 / 0x91);
    DWCUtilScrollBar_Enable();
    DWCUtilSettingList_UpdateCursorItem();
    (*(UnkObj_0212030c_DWCUtilSettingList_ScrollDownTask *)&sState_util_setting_list).f8->f38 = 0;
    DWCUtilTask_DeleteLater((s32)NULL, (s32)cb);
}

#pragma thumb reset

/* menu/name-entry context at sState_util_setting_list (0x02084xxx-0x02085xxx) */

#pragma thumb on

#define REG_BG0OFS (*(vu32 *)0x04000010)
#define REG_BG2OFS (*(vu32 *)0x04000018)

void DWCUtilSettingList_VBlankTask(void) {
    s32 q;
    s32 r;
    if (sState_util_setting_list.work->needsBgUpdate != 0) {
        q = FX_DivS32(sState_util_setting_list.scrollY, 0x1d);
        r = FX_ModS32(sState_util_setting_list.scrollY, 0x1d) - 0x33;
        REG_BG0OFS = (r << 16) & 0x1ff0000;
        REG_BG2OFS = ((r + kRowBgOffset_util_setting_list[q]) << 16) & 0x1ff0000;
        sState_util_setting_list.work->needsBgUpdate = 0;
    }
}

#pragma thumb reset

/* menu/name-entry context at sState_util_setting_list (0x02084xxx-0x02085xxx) */

#pragma thumb on

void DWCUtilSettingList_DrawCursor(void) {
    UnkTab_020fdb34 tab = kItemCursorShape_util_setting_list;
    UnkRec_020fdb00 r;
    s32 v = tab.v[sState_util_setting_list.cursorItem];
    if (v >= 3) {
        DWCUtilCursor_ShowPair(3, kCursorRects_util_setting_list[v].a, kCursorRects_util_setting_list[v].c, kCursorRects_util_setting_list[v].b);
        return;
    }
    r = kCursorRects_util_setting_list[v];
    r.b += (u16)(sState_util_setting_list.cursorRow * 0x1d);
    DWCUtilCursor_ShowPair(1, r.a, r.c, r.b);
}

#pragma thumb reset

/* menu/name-entry context at sState_util_setting_list (0x02084xxx-0x02085xxx) */

#pragma thumb on

void DWCUtilSettingList_UpdateCursorItem(void) {
    UnkStruct_0208897c_DWCUtilSettingList_UpdateCursorItem *s;
    s32 i;
    if ((u8)(sState_util_setting_list.cursorItem + 0xf5) <= 2) {
        DWCUtilSettingList_DrawCursor();
        return;
    }
    s = (UnkStruct_0208897c_DWCUtilSettingList_UpdateCursorItem *)DWCUtilConfig_GetEdited();
    i = sState_util_setting_list.cursorRow + FX_DivS32(sState_util_setting_list.scrollY, 0x1d);
    switch (i) {
    case 2:
        if (s->ff5 != 0) {
            sState_util_setting_list.cursorItem = 2;
        } else {
            sState_util_setting_list.cursorItem = 3;
        }
        break;
    case 6:
        if (s->ff6 != 0) {
            sState_util_setting_list.cursorItem = 7;
        } else {
            sState_util_setting_list.cursorItem = 8;
        }
        break;
    default:
        sState_util_setting_list.cursorItem = kRowToItem_util_setting_list[i];
        break;
    }
    DWCUtilSettingList_DrawCursor();
}

void DWCUtilSettingList_SetCursorItem(s32 p0) {
    *(u8 *)((u8 *)&sState_util_setting_list) = p0;
    s32 t0 = ((s32 (*)())DWCUtilSettingList_FindVisibleRow)(*(u8 *)((u8 *)kItemToRow_util_setting_list + (s32)p0), kItemToRow_util_setting_list);
    *(u8 *)((u8 *)((u8 *)&sState_util_setting_list) + 0x2) = t0;
    DWCUtilSettingList_DrawCursor();
}

void DWCUtilSettingList_MoveCursor(s32 dir) {
    UnkStruct_0208897c_DWCUtilSettingList_MoveCursor *p = (UnkStruct_0208897c_DWCUtilSettingList_MoveCursor *)DWCUtilConfig_GetEdited();
    s32 ret = 0;
    u8 s = sState_util_setting_list.cursorItem;

    if (s == 8 && p->xf5 == 0 && (dir == 0 || dir == 2)) {
        return;
    }
    switch (s) {
    case 0:
        if (dir == 1) {
            sState_util_setting_list.cursorItem = 0xb;
        } else if (dir == 3) {
            sState_util_setting_list.cursorRow++;
        } else {
            ret = 2;
        }
        break;
    case 10:
        if (dir == 1) {
            sState_util_setting_list.cursorRow--;
        } else if (dir == 3) {
            sState_util_setting_list.cursorItem = sState_util_setting_list.work->lastFixedItem;
        } else {
            ret = 2;
        }
        break;
    case 11:
        if (dir == 1) {
            if (sState_util_setting_list.work->isKeyLimitReported == 0) {
                DWCUtilSound_PlaySe(9);
                sState_util_setting_list.work->isKeyLimitReported = 1;
            }
            return;
        } else if (dir == 3) {
            sState_util_setting_list.cursorItem = 0;
            sState_util_setting_list.cursorRow = 0;
            sState_util_setting_list.scrollY = 0;
            DWCUtilSettingList_DrawList();
            ((void (*)(s32))DWCUtilScrollBar_SetPosition)(0);
        } else {
            ret = 2;
        }
        break;
    case 12:
    case 13:
        sState_util_setting_list.work->lastFixedItem = s;
        if (dir == 1) {
            sState_util_setting_list.cursorItem = 0xa;
            sState_util_setting_list.cursorRow = 3;
            sState_util_setting_list.scrollY = 0x91;
            DWCUtilSettingList_DrawList();
            ((void (*)(s32))DWCUtilScrollBar_SetPosition)(0x37);
        } else if (dir == 3) {
            if (sState_util_setting_list.work->isKeyLimitReported == 0) {
                DWCUtilSound_PlaySe(9);
                sState_util_setting_list.work->isKeyLimitReported = 1;
            }
            return;
        } else if (s == 0xc) {
            sState_util_setting_list.cursorItem = 0xd;
        } else {
            sState_util_setting_list.cursorItem = 0xc;
        }
        break;
    default:
        if (dir == 1) {
            if (sState_util_setting_list.cursorRow != 0) {
                sState_util_setting_list.cursorRow--;
            } else {
                DWCUtilSound_PlaySe(0x13);
                sState_util_setting_list.work->scrollTask = ((void * (*)(s32, void (*)(void), s32, s32))DWCUtilTask_Add)(0, ((void (*)(void))DWCUtilSettingList_ScrollUpTask), 0, 0x78);
                return;
            }
        } else if (dir == 3) {
            if (sState_util_setting_list.cursorRow < 3) {
                sState_util_setting_list.cursorRow++;
            } else {
                DWCUtilSound_PlaySe(0x13);
                sState_util_setting_list.work->scrollTask = ((void * (*)(s32, void (*)(void), s32, s32))DWCUtilTask_Add)(0, ((void (*)(void))DWCUtilSettingList_ScrollDownTask), 0, 0x78);
                return;
            }
        } else {
            ret = 2;
            if (s == 2) {
                sState_util_setting_list.cursorItem = 3;
            } else if (s == 3) {
                sState_util_setting_list.cursorItem = 2;
            } else if (s == 7) {
                sState_util_setting_list.cursorItem = 8;
            } else if (s == 8) {
                sState_util_setting_list.cursorItem = 7;
            } else {
                break;
            }
            DWCUtilSound_PlaySe(8);
            DWCUtilSettingList_DrawCursor();
        }
        break;
    }
    if (ret != 2) {
        DWCUtilSound_PlaySe(8);
        if (ret == 0) {
            DWCUtilSettingList_UpdateCursorItem();
        }
    }
}

void DWCUtilSettingList_HighlightButton(void) {
    DWCUtilBg_TransferPaletteRow(*(u32 *)((u8 *)*(u32 *)((u8 *)((u8 *)&sState_util_setting_list) + 0x8) + 0x10), *(u8 *)((u8 *)kButtonPalettes_util_setting_list + (*(u8 *)((u8 *)&sState_util_setting_list) - 0xb)), *(u8 *)((u8 *)kButtonPalettes_util_setting_list + (*(u8 *)((u8 *)&sState_util_setting_list) - 0xb)));
}

#pragma thumb reset

/* menu/name-entry context at sState_util_setting_list (0x02084xxx-0x02085xxx) */

#pragma thumb on

void DWCUtilSettingList_PressTimerTask(void) {
    s32 i;
    u8 *t;
    for (i = 0; i < 4; i++) {
        t = (u8 *)sState_util_setting_list.work + i;
        if (t[4] != 0) {
            t[4]--;
            t = (u8 *)sState_util_setting_list.work + i;
            if (t[4] == 0) {
                DWCUtilSettingList_DrawList();
            }
        }
    }
}

#pragma thumb reset

/* menu/name-entry context at sState_util_setting_list (0x02084xxx-0x02085xxx) */

#pragma thumb on

void DWCUtilSettingList_StartPressTimer(void) {
    UnkKeys_020fdb30 keys = kPressTimerItems_util_setting_list;
    s32 i;
    for (i = 0; i < 4; i++) {
        if (sState_util_setting_list.cursorItem == keys.v[i]) {
            ((UnkTimers_02085428 *)sState_util_setting_list.work)->timer[(u32)i] = 0x14;
            if (i & 1) {
                ((UnkTimers_02085428 *)sState_util_setting_list.work)->timer[(u32)(i - 1)] = 0;
                return;
            }
            ((UnkTimers_02085428 *)sState_util_setting_list.work)->timer[(u32)(i + 1)] = 0;
            return;
        }
    }
}

s32 DWCUtilSettingList_AreSettingsValid(void) {
    s32 t0 = DWCUtilConfig_GetEdited();
    if (*(u8 *)(t0 + 0x40) == 0) {
        return 0;
    }
    if (*(u8 *)(t0 + 0xf6) == 0) {
        s32 t1 = DWC_BACKUPlCheckAddress((u8 *)(t0 + 0xc8));
        if (t1 == 0) {
            s32 t2 = DWC_BACKUPlCheckAddress((u8 *)(t0 + 0xcc));
            if (t2 == 0) {
                return 0;
            }
        }
    }
    if (*(u8 *)(t0 + 0xf5) == 0) {
        s32 t3 = DWC_BACKUPlCheckAddress((u8 *)(t0 + 0xc0));
        if (t3 == 0) {
            return 0;
        }
        s32 t4 = DWC_BACKUPlCheckAddress((u8 *)(t0 + 0xc4));
        if (t4 == 0) {
            return 0;
        }
        s32 t5 = DWC_BACKUPlCheckIp((const void *)(t0 + 0xc0), (const void *)(t0 + 0xf0));
        if (t5 == 0) {
            return 0;
        }
    }
    return 1;
}

void DWCUtilSettingList_WaitMessageResult(void) {
    s32 t0 = DWCUtilMessageBox_GetResult();
    if (t0 == 0) {
        DWCUtilSound_PlaySe(6);
        DWCUtilMessageBox_Close();
        DWCUtilBg_TransferPalette(*(u32 *)((u8 *)*(u32 *)((u8 *)((u8 *)&sState_util_setting_list) + 0x8) + 0xc));
        DWCUtil_SetState((u32)DWCUtilSettingList_WaitMessageClosed);
    }
}

void DWCUtilSettingList_WaitMessageClosed(void) {
    s32 t0 = DWCUtilMessageBox_IsOpen();
    if (t0 == 0) {
        DWCUtil_SetState((u32)DWCUtilSettingList_Main);
    }
}

void DWCUtilSettingList_SetIsFromMethodMenu(s32 p0) {
    *(u8 *)((u8 *)((u8 *)&sState_util_setting_list) + 0x1) = p0;
}

#pragma thumb reset

