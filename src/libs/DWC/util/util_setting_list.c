#include <nitro/types.h>
#include "libs/DWC/util/util_setting_list.h"
#include "libs/DWC/util/util_bg.h"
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
#include "libs/DWC/util/util_scroll_bar.h"
#include "libs/DWC/util/util_sound.h"
#include "libs/DWC/util/util_task.h"
#include "libs/DWC/util/util_text.h"
#include "libs/NitroSDK/fx/fx_cp.h"
#include "libs/NitroSDK/gx/gx_load2d.h"
#include "libs/NitroSystem/g2d/types.h"

typedef struct UnkCtx_02083ea8 UnkCtx_02083ea8;
typedef struct UnkObj_02083ea8 UnkObj_02083ea8;
typedef struct UnkObj_0212030c_DWCUtilSettingList_InitCursor UnkObj_0212030c_DWCUtilSettingList_InitCursor;
typedef struct UnkStruct_0208897c_DWCUtilSettingList_SetAutoIp UnkStruct_0208897c_DWCUtilSettingList_SetAutoIp;
typedef struct UnkSub_02083ea8 UnkSub_02083ea8;

struct UnkSub_02083ea8 {
    void *f0;
    u8 pad4[0x14 - 0x4];
    void *f14;
    GXOamAttr *f18[7];
    GXOamAttr *f34;
    u8 pad38[0x3c - 0x38];
    void *f3c;
    u8 pad40[0x42 - 0x40];
    u8 f42;
    u8 f43;
};

struct UnkObj_02083ea8 {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    u16 f4;
    u8 pad6[2];
    UnkSub_02083ea8 *f8;
};

struct UnkCtx_02083ea8 {
    u8 pad0[0xe7];
    u8 fe7;
    u8 pade8[0xf4 - 0xe8];
    u8 ff4;
    u8 pad_f5;
    u8 ff6;
};

struct UnkObj_0212030c_DWCUtilSettingList_InitCursor {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    u16 f4;
};

struct UnkStruct_0208897c_DWCUtilSettingList_SetAutoIp {
    u8 pad0[0xf5];
    u8 ff5;
    u8 ff6;
};

#pragma thumb on

void DWCUtilSettingList_Init(void) {
    UnkCtx_02083ea8 *p = (UnkCtx_02083ea8 *)DWCUtilConfig_GetEdited();
    s32 i;

    (*(UnkObj_02083ea8 *)&sState_util_setting_list).f8 = ((void * (*)(u32, s32))DWCUtilHeap_Alloc)(0x48, 4);
    (*(UnkObj_02083ea8 *)&sState_util_setting_list).f8->f43 = p->ff6;
    (*(UnkObj_02083ea8 *)&sState_util_setting_list).f8->f42 = 0xc;
    DWCUtilSettingList_InitCursor();
    DWCUtilSettingList_LoadGraphics();
    if ((*(UnkObj_02083ea8 *)&sState_util_setting_list).f1 == 0) {
        DWCUtil_DrawTopMessage((void *)0x30, (void *)kTitleDigitPositions_util_setting_list[DWCUtil_GetLanguage()], (void *)(p->ff4 + 1));
    } else {
        DWCUtil_DrawTopMessage((void *)0x45, (void *)-1, 0);
    }
    DWCUtil_ShowStepBar((void *)1);
    DWCUtilHeadline_ShowSettingList();
    DWCUtilScrollBar_Create(2, 0x55, (void *)0xf1, 0x41, (*(UnkObj_02083ea8 *)&sState_util_setting_list).f4 * 0x37 / 0x91);
    (*(UnkObj_02083ea8 *)&sState_util_setting_list).f8->f14 = DWCUtilText_CreateBgCanvas(0, 1);
    for (i = 0; i < 7; i++) {
        (*(UnkObj_02083ea8 *)&sState_util_setting_list).f8->f18[i] = (GXOamAttr *)DWCUtilCell_CreateOam(0, 0x29);
    }
    switch (p->fe7) {
    case 1:
        (*(UnkObj_02083ea8 *)&sState_util_setting_list).f8->f34 = (GXOamAttr *)DWCUtilCell_CreateOam(0, 0x50);
        (*(UnkObj_02083ea8 *)&sState_util_setting_list).f8->f34->attr2 = ((*(UnkObj_02083ea8 *)&sState_util_setting_list).f8->f34->attr2 & ~0xc00) | 0xc00;
        break;
    case 2:
        (*(UnkObj_02083ea8 *)&sState_util_setting_list).f8->f34 = (GXOamAttr *)DWCUtilCell_CreateOam(0, 0x51);
        (*(UnkObj_02083ea8 *)&sState_util_setting_list).f8->f34->attr2 = ((*(UnkObj_02083ea8 *)&sState_util_setting_list).f8->f34->attr2 & ~0xc00) | 0xc00;
        break;
    }
    (*(UnkObj_02083ea8 *)&sState_util_setting_list).f8->f3c = ((void * (*)(s32, void (*)(void), s32, s32))DWCUtilTask_Add)(1, DWCUtilSettingList_VBlankTask, 0, 0x6e);
    (*(UnkObj_02083ea8 *)&sState_util_setting_list).f8->f0 = ((void * (*)(s32, void (*)(void), s32, s32))DWCUtilTask_Add)(0, DWCUtilSettingList_PressTimerTask, 0, 0x78);
    DWCUtilSettingList_DrawList();
    DWCUtilSettingList_DrawCursor();
    DWCUtil_SetState((s32)DWCUtilSettingList_StartFadeIn);
}

#define REG16(a) (*(vu16 *)(a))

void DWCUtilSettingList_LoadGraphics(void) {
    UnkName_020fdb74 n1 = data_020fdb74;
    UnkName_020fdb44 n2 = data_020fdb44;
    UnkName_020fdb5c n3 = data_020fdb5c;

    REG16(0x0400000c) = (REG16(0x0400000c) & 0x43) | 0xe18;
    ((void (*)(void *, void (*)(void)))DWCUtil_LoadGraphic)(data_0210df3c, ((void (*)(void))GX_LoadOBJPltt));
    ((void (*)(void *, void (*)(void)))DWCUtil_LoadGraphic)(data_0210df50, ((void (*)(void))GX_LoadBG3Char));
    ((void (*)(void *, void (*)(void)))DWCUtil_LoadGraphic)(data_0210df68, ((void (*)(void))GX_LoadBG2Char));
    ((void (*)(void *, void (*)(void)))DWCUtil_LoadGraphic)(&n2, ((void (*)(void))GX_LoadBGPltt));
    ((void (*)(void *, void (*)(void)))DWCUtil_LoadGraphic)(data_0210df80, ((void (*)(void))GX_LoadBG3Scr));
    sState_util_setting_list.work->backScreen = DWCUtilFile_Load((const char *)DWCUtil_LocalizePath((u8 *)&n1), 0, 4);
    DWCUtilBg_CreateScreenBuffer((s32)sState_util_setting_list.work->backScreen);
    DWCUtilBg_RequestScreenUpload();
    sState_util_setting_list.work->palette = DWCUtilFile_Load((const char *)DWCUtil_LocalizePath((u8 *)&n2), 0, 4);
    sState_util_setting_list.work->highlightPalette = DWCUtilFile_Load((const char *)DWCUtil_LocalizePath((u8 *)&n3), 0, 4);
    REG16(0x04001008) = (REG16(0x04001008) & ~3) | 3;
    REG16(0x0400100a) = (REG16(0x0400100a) & ~3) | 3;
    REG16(0x04000008) = (REG16(0x04000008) & ~3) | 3;
    REG16(0x0400000a) = (REG16(0x0400000a) & ~3) | 2;
    REG16(0x0400000c) = (REG16(0x0400000c) & ~3) | 3;
    REG16(0x0400000e) = (REG16(0x0400000e) & ~3) | 2;
}

void DWCUtilSettingList_InitCursor(void) {
    s32 v;
    DWCUtilConfig_GetEdited();
    DWCUtil_GetSceneArgs(NULL, (u8 *)&v);
    if (v == 0) {
        (*(UnkObj_0212030c_DWCUtilSettingList_InitCursor *)&sState_util_setting_list).f4 = 0;
        (*(UnkObj_0212030c_DWCUtilSettingList_InitCursor *)&sState_util_setting_list).f0 = 0;
        (*(UnkObj_0212030c_DWCUtilSettingList_InitCursor *)&sState_util_setting_list).f2 = 0;
    }
}

void DWCUtilSettingList_StartFadeIn(void) {
    DWCUtilFade_Start(2, 1, 1, 8);
    DWCUtilFade_Start(2, 0, 0x1d, 8);
    DWCUtilGx_ShowPlanes(1, 1);
    DWCUtilGx_ShowPlanes(0, 0x1d);
    DWCUtil_SetState((u32)DWCUtilSettingList_WaitFadeIn);
}

void DWCUtilSettingList_WaitFadeIn(void) {
    s32 t0 = DWCUtilFade_IsActive(1);
    if (t0 == 0) {
        s32 t1 = DWCUtilFade_IsActive(0);
        if (t1 == 0) {
            DWCUtil_SetState((u32)DWCUtilSettingList_Main);
        }
    }
}

void DWCUtilSettingList_Main(void) {
    DWCUtilSettingList_HandleInput();
    DWCUtilSettingList_HandleScrollBar();
}

void DWCUtilSettingList_HandleInput(void) {
    if (sState_util_setting_list.work->scrollTask != NULL || sState_util_setting_list.work->isScrollBarHeld != 0 || DWCUtilSettingList_HandleTouch()) {
    } else if (DWCUtilInput_IsKeyPressed(1)) {
        DWCUtilSettingList_SelectItem(sState_util_setting_list.cursorItem);
    } else if (DWCUtilInput_IsKeyPressed(2)) {
        DWCUtilSound_PlaySe(7);
        sState_util_setting_list.work->selectedItem = 0xd;
        DWCUtil_SetState((s32)DWCUtilSettingList_BeginClose);
    } else if (DWCUtilInput_IsKeyRepeated(0x200)) {
        if (sState_util_setting_list.scrollY == 0x91) {
            if (sState_util_setting_list.work->isKeyLimitReported == 0) {
                DWCUtilSound_PlaySe(9);
                sState_util_setting_list.work->isKeyLimitReported = 1;
            }
        } else {
            DWCUtilSound_PlaySe(0x13);
            sState_util_setting_list.work->scrollTask = ((void * (*)(s32, void (*)(void), s32, s32))DWCUtilTask_Add)(0, ((void (*)(void))DWCUtilSettingList_ScrollDownTask), 0, 0x78);
        }
    } else if (DWCUtilInput_IsKeyReleased(0x200)) {
        sState_util_setting_list.work->isKeyLimitReported = 0;
    } else if (DWCUtilInput_IsKeyRepeated(0x100)) {
        if (sState_util_setting_list.scrollY == 0) {
            if (sState_util_setting_list.work->isKeyLimitReported == 0) {
                DWCUtilSound_PlaySe(9);
                sState_util_setting_list.work->isKeyLimitReported = 1;
            }
        } else {
            DWCUtilSound_PlaySe(0x13);
            sState_util_setting_list.work->scrollTask = ((void * (*)(s32, void (*)(void), s32, s32))DWCUtilTask_Add)(0, ((void (*)(void))DWCUtilSettingList_ScrollUpTask), 0, 0x78);
        }
    } else if (DWCUtilInput_IsKeyReleased(0x100)) {
        sState_util_setting_list.work->isKeyLimitReported = 0;
    } else if (DWCUtilInput_IsKeyRepeated(0x40)) {
        DWCUtilSettingList_MoveCursor(1);
    } else if (DWCUtilInput_IsKeyReleased(0x40)) {
        sState_util_setting_list.work->isKeyLimitReported = 0;
    } else if (DWCUtilInput_IsKeyRepeated(0x80)) {
        DWCUtilSettingList_MoveCursor(3);
    } else if (DWCUtilInput_IsKeyReleased(0x80)) {
        sState_util_setting_list.work->isKeyLimitReported = 0;
    } else if (DWCUtilInput_IsKeyRepeated(0x20)) {
        DWCUtilSettingList_MoveCursor(0);
    } else if (DWCUtilInput_IsKeyRepeated(0x10)) {
        DWCUtilSettingList_MoveCursor(2);
    }
}

BOOL DWCUtilSettingList_HandleTouch(void) {
    s32 r;
    DWCUtilConfig_GetEdited();
    r = DWCUtilSettingList_GetTouchedItem();
    if (r == 0xe) {
        return FALSE;
    }
    if (!((BOOL (*)(void))DWCUtilSettingList_IsItemEnabled)()) {
        DWCUtilSound_PlaySe(9);
        return TRUE;
    }
    DWCUtilSettingList_SetCursorItem(r);
    switch (r) {
    case 0:
    case 1:
    case 4:
    case 5:
    case 6:
        break;
    case 2:
    case 3:
    case 7:
    case 8:
        DWCUtilSettingList_StartPressTimer();
        break;
    }
    DWCUtilSettingList_SelectItem(r);
    return TRUE;
}

void DWCUtilSettingList_SelectItem(s32 a) {
    if (DWCUtilSettingList_IsItemEnabled(a) == 0) {
        DWCUtilSound_PlaySe(9);
        return;
    }
    switch (a) {
    case 2:
    case 3:
        DWCUtilSound_PlaySe(6);
        ((void (*)(s32))DWCUtilSettingList_SetAutoIp)(((a - 2) ^ 1) != 0);
        return;
    case 7:
    case 8:
        DWCUtilSound_PlaySe(6);
        DWCUtilSettingList_SetAutoDns(((a - 7) ^ 1) != 0);
        return;
    }
    sState_util_setting_list.work->selectedItem = a;
    if ((u32)(a - 0xb) <= 1) {
        DWCUtilSettingList_HighlightButton();
        if (DWCUtilSettingList_AreSettingsValid() == 0) {
            DWCUtilSound_PlaySe(9);
            DWCUtilMessageBox_Open(6, 1, 1, -1, 0);
            DWCUtil_SetState((s32)DWCUtilSettingList_WaitMessageResult);
            return;
        }
        if (a == 0xb) {
            DWCUtilSound_PlaySe(6);
        } else {
            DWCUtilSound_PlaySe(0xe);
        }
    } else if (a == 0xd) {
        DWCUtilSettingList_HighlightButton();
        DWCUtilSound_PlaySe(7);
    } else {
        DWCUtilSound_PlaySe(6);
        DWCUtilSettingList_SetButtonSprite(0, 1, DWCUtilSettingList_FindVisibleRow(kItemToRow_util_setting_list[a]));
        DWCUtilSettingList_SetSpritePositions();
    }
    DWCUtilScrollBar_Disable();
    DWCUtil_SetState((s32)DWCUtilSettingList_BeginClose);
}

void DWCUtilSettingList_SetAutoIp(u8 a) {
    s32 b;
    UnkStruct_0208897c_DWCUtilSettingList_SetAutoIp *s = (UnkStruct_0208897c_DWCUtilSettingList_SetAutoIp *)DWCUtilConfig_GetEdited();
    if (s->ff5 == a) {
        return;
    }
    if (a != 0) {
        b = sState_util_setting_list.work->wantsAutoDns != 0;
    } else {
        sState_util_setting_list.work->wantsAutoDns = s->ff6;
        b = 0;
    }
    DWCUtilConfig_SetAutoIp(a);
    DWCUtilConfig_SetAutoDns(b);
    DWCUtilSettingList_DrawList();
}

void DWCUtilSettingList_SetAutoDns(s32 p0) {
    s32 t0 = DWCUtilConfig_GetEdited();
    if (*(u8 *)(t0 + 0xf6) != (s32)p0) {
        *(u8 *)(*(u32 *)((u8 *)((u8 *)&sState_util_setting_list) + 0x8) + 0x43) = p0;
        DWCUtilConfig_SetAutoDns(p0);
        DWCUtilSettingList_DrawList();
    }
}

void DWCUtilSettingList_HandleScrollBar(void) {
    s32 r;

    if (sState_util_setting_list.work->scrollTask != NULL) {
        return;
    }
    if (sState_util_setting_list.work->redrawTimer != 0) {
        sState_util_setting_list.work->redrawTimer--;
    }
    switch (DWCUtilScrollBar_GetEvent()) {
    case 0:
        break;
    case 1:
        sState_util_setting_list.work->isScrollBarHeld = 1;
        break;
    case 2:
        if (sState_util_setting_list.work->redrawTimer == 0) {
            DWCUtilCursor_Hide();
            sState_util_setting_list.scrollY = DWCUtilScrollBar_GetPosition() * 0x91 / 0x37;
            DWCUtilSettingList_DrawList();
            sState_util_setting_list.work->redrawTimer = 4;
        }
        break;
    case 3:
        sState_util_setting_list.work->isScrollBarHeld = 0;
        sState_util_setting_list.scrollY = DWCUtilScrollBar_GetPosition() * 0x91 / 0x37;
        DWCUtilSound_PlaySe(0x13);
        DWCUtilSettingList_DrawList();
        r = FX_ModS32(sState_util_setting_list.scrollY, 0x1d);
        if (r == 0) {
            DWCUtilSettingList_UpdateCursorItem();
        } else if (r < 0x10) {
            sState_util_setting_list.work->scrollTask = ((void * (*)(s32, void (*)(void), s32, s32))DWCUtilTask_Add)(0, ((void (*)(void))DWCUtilSettingList_ScrollUpTask), 0, 0x78);
        } else {
            sState_util_setting_list.work->scrollTask = ((void * (*)(s32, void (*)(void), s32, s32))DWCUtilTask_Add)(0, ((void (*)(void))DWCUtilSettingList_ScrollDownTask), 0, 0x78);
        }
        break;
    case 4:
        if (sState_util_setting_list.scrollY == 0) {
            if (sState_util_setting_list.work->isScrollBarLimitReported == 0) {
                DWCUtilSound_PlaySe(9);
                sState_util_setting_list.work->isScrollBarLimitReported = 1;
            }
        } else {
            DWCUtilSound_PlaySe(0x13);
            sState_util_setting_list.work->scrollTask = ((void * (*)(s32, void (*)(void), s32, s32))DWCUtilTask_Add)(0, ((void (*)(void))DWCUtilSettingList_ScrollUpTask), 0, 0x78);
        }
        break;
    case 6:
        if (sState_util_setting_list.scrollY == 0x91) {
            if (sState_util_setting_list.work->isScrollBarLimitReported == 0) {
                DWCUtilSound_PlaySe(9);
                sState_util_setting_list.work->isScrollBarLimitReported = 1;
            }
        } else {
            DWCUtilSound_PlaySe(0x13);
            sState_util_setting_list.work->scrollTask = ((void * (*)(s32, void (*)(void), s32, s32))DWCUtilTask_Add)(0, ((void (*)(void))DWCUtilSettingList_ScrollDownTask), 0, 0x78);
        }
        break;
    case 5:
    case 7:
        sState_util_setting_list.work->isScrollBarLimitReported = 0;
        break;
    }
}

void DWCUtilSettingList_BeginClose(void) {
    DWCUtilScrollBar_Disable();
    DWCUtilFade_StartTimer(8);
    DWCUtil_SetState((u32)DWCUtilSettingList_StartFadeOut);
}

void DWCUtilSettingList_StartFadeOut(void) {
    s32 t0 = DWCUtilFade_IsActive(1);
    if (t0 == 0) {
        DWCUtilFade_Start(3, 1, 1, 8);
        DWCUtilFade_Start(3, 0, 0x1d, 8);
        DWCUtil_SetState((u32)DWCUtilSettingList_WaitFadeOut);
    }
}

#pragma thumb reset

