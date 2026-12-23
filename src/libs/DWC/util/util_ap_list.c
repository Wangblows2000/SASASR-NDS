#include <nitro/types.h>
#include "libs/DWC/util/util_ap_list.h"
#include "libs/DWC/util/util_ap_scan.h"
#include "libs/DWC/util/util_ap_search.h"
#include "libs/DWC/util/util_bg.h"
#include "libs/DWC/util/util_button_bar.h"
#include "libs/DWC/util/util_cell.h"
#include "libs/DWC/util/util_common.h"
#include "libs/DWC/util/util_config.h"
#include "libs/DWC/util/util_cursor.h"
#include "libs/DWC/util/util_edit_text.h"
#include "libs/DWC/util/util_fade.h"
#include "libs/DWC/util/util_file.h"
#include "libs/DWC/util/util_gx.h"
#include "libs/DWC/util/util_headline.h"
#include "libs/DWC/util/util_heap.h"
#include "libs/DWC/util/util_input.h"
#include "libs/DWC/util/util_main.h"
#include "libs/DWC/util/util_message_box.h"
#include "libs/DWC/util/util_oam.h"
#include "libs/DWC/util/util_scroll_bar.h"
#include "libs/DWC/util/util_select_method.h"
#include "libs/DWC/util/util_sound.h"
#include "libs/DWC/util/util_start_test.h"
#include "libs/DWC/util/util_task.h"
#include "libs/DWC/util/util_text.h"
#include "libs/NitroSDK/fx/fx_cp.h"
#include "libs/NitroSDK/gx/gx_load2d.h"
#include "libs/NitroSystem/g2d/types.h"

typedef struct UnkBgCnt_02081e14 UnkBgCnt_02081e14;
typedef struct UnkStruct_0208897c_DWCUtilApList_WaitFadeOut UnkStruct_0208897c_DWCUtilApList_WaitFadeOut;

struct UnkBgCnt_02081e14 {
    u16 priority : 2;
    u16 rest : 14;
};

struct UnkStruct_0208897c_DWCUtilApList_WaitFadeOut {
    u8 pad0[0xf4];
    u8 xf4;
};

#pragma thumb on

void DWCUtilApList_Init(void) {
    u32 val;
    sState_util_ap_list.work = ((void * (*)(u32, u32))DWCUtilHeap_Alloc)(sizeof(DWCUtilApListWork), 4);
    DWCUtil_GetSceneArgs((u8 *)&val, 0);
    if (val == 0) {
        sState_util_ap_list.cursorItem = 0;
        sState_util_ap_list.scrollY = 0;
    }
    sState_util_ap_list.work->apCount = DWCUtilApScan_GetResults((DWCUtilApEntry **)sState_util_ap_list.work);
    DWCUtilApList_LoadGraphics();
    DWCUtilHeadline_ShowConnectionSettings();
    DWCUtil_DrawTopMessage((void *)0x34, (void *)-1, 0);
    DWCUtil_ShowStepBar((void *)2);
    DWCUtilApList_InitScrollBar();
    DWCUtilApList_InitSprites();
    sState_util_ap_list.work->canvas = DWCUtilText_CreateBgCanvas(0, 0);
    sState_util_ap_list.work->vblankTask = ((void * (*)(s32, void (*)(void), s32, s32))DWCUtilTask_Add)(1, DWCUtilApList_VBlankTask, 0, 0x6e);
    DWCUtilApList_DrawList();
    DWCUtilApList_DrawCursor();
    DWCUtil_SetState((s32)DWCUtilApList_StartFadeIn);
}

void DWCUtilApList_LoadGraphics(void) {
    UnkName_020fd9f8 name1 = data_020fd9f8;
    UnkName_020fd9e0 name2 = data_020fd9e0;
    ((void (*)(void *, void (*)(void)))DWCUtil_LoadGraphic)(data_0210ddf4, ((void (*)(void))GX_LoadBG3Scr));
    sState_util_ap_list.work->backScreen = DWCUtilFile_Load((const char *)DWCUtil_LocalizePath(name1.name), 0, 4);
    DWCUtilBg_CreateScreenBuffer((s32)sState_util_ap_list.work->backScreen);
    DWCUtilBg_RequestScreenUpload();
    sState_util_ap_list.work->palette = DWCUtilFile_Load((const char *)DWCUtil_LocalizePath(name2.name), 0, 4);
    ((UnkBgCnt_02081e14 *)0x04001008)[0].priority = 3;
    ((UnkBgCnt_02081e14 *)0x04001008)[1].priority = 3;
    ((UnkBgCnt_02081e14 *)0x04000008)[0].priority = 3;
    ((UnkBgCnt_02081e14 *)0x04000008)[1].priority = 2;
    ((UnkBgCnt_02081e14 *)0x04000008)[2].priority = 3;
    ((UnkBgCnt_02081e14 *)0x04000008)[3].priority = 2;
}

void DWCUtilApList_InitScrollBar(void) {
    s32 mode;
    s32 val = 0;
    sState_util_ap_list.work->maxScrollY = (sState_util_ap_list.work->apCount - 4) * 0x1c;
    if (sState_util_ap_list.work->apCount <= 4) {
        mode = 0;
        sState_util_ap_list.work->scrollBarRange = 0;
    } else if (sState_util_ap_list.work->apCount <= 8) {
        mode = 1;
        sState_util_ap_list.work->scrollBarRange = 0x1f;
    } else {
        mode = 2;
        sState_util_ap_list.work->scrollBarRange = 0x37;
    }
    if (mode != 0) {
        val = FX_DivS32(sState_util_ap_list.scrollY * sState_util_ap_list.work->scrollBarRange, sState_util_ap_list.work->maxScrollY);
    }
    ((void (*)(s32, s32, s32, s32, s32))DWCUtilScrollBar_Create)(mode, 0x55, 0xec, 0x3f, val);
}

void DWCUtilApList_InitSprites(void) {
    s32 n = sState_util_ap_list.work->apCount;
    s32 i;
    u32 j;
    u32 k;

    if (n > 5) {
        n = 5;
    }
    for (i = 0; i < n; i++) {
        sState_util_ap_list.work->securityOam[i] = (GXOamAttr *)DWCUtilCell_CreateOam(0, 0x2e);
        sState_util_ap_list.work->signalOam[i] = (GXOamAttr *)DWCUtilCell_CreateOam(0, 0x18);
    }
    for (j = 0; j < 3; j++) {
        DWCUtilCell_CopyToOam(0, kSecurityImages_util_ap_list[j], (u8 *)sState_util_ap_list.work->securityOam[0]);
        sState_util_ap_list.work->securityTiles[j] = sState_util_ap_list.work->securityOam[0]->attr2 & 0x3ff;
    }
    for (k = 0; k < 4; k++) {
        DWCUtilCell_CopyToOam(0, kSignalImages_util_ap_list[k], (u8 *)sState_util_ap_list.work->signalOam[0]);
        sState_util_ap_list.work->signalTiles[k] = sState_util_ap_list.work->signalOam[0]->attr2 & 0x3ff;
    }
    for (i = 0; i < n; i++) {
        sState_util_ap_list.work->securityOam[i]->attr2 = (sState_util_ap_list.work->securityOam[i]->attr2 & ~0xc00) | 0xc00;
        sState_util_ap_list.work->signalOam[i]->attr2 = (sState_util_ap_list.work->signalOam[i]->attr2 & ~0xc00) | 0xc00;
    }
}

void DWCUtilApList_StartFadeIn(void) {
    DWCUtilFade_Start(2, 1, 1, 8);
    DWCUtilFade_Start(2, 0, 0x1d, 8);
    DWCUtilGx_ShowPlanes(1, 1);
    DWCUtilGx_ShowPlanes(0, 0x1d);
    DWCUtil_SetState((u32)DWCUtilApList_WaitFadeIn);
}

void DWCUtilApList_WaitFadeIn(void) {
    s32 t0 = DWCUtilFade_IsActive(1);
    if (t0 == 0) {
        s32 t1 = DWCUtilFade_IsActive(0);
        if (t1 == 0) {
            DWCUtil_ShowButtonBar(0);
            DWCUtil_SetState((u32)DWCUtilApList_WaitButtonsOpen);
        }
    }
}

void DWCUtilApList_WaitButtonsOpen(void) {
    s32 t0 = DWCUtilButtonBar_GetPressed();
    if (t0 != -2) {
        ((s32 (*)())DWCUtilButtonBar_EnableInput)(t0, -2);
        DWCUtil_SetState((u32)DWCUtilApList_Main);
    }
}

void DWCUtilApList_Main(void) {
    DWCUtilApList_HandleInput();
    DWCUtilApList_HandleScrollBar();
    DWCUtilApList_CheckResult();
}

void DWCUtilApList_HandleInput(void) {
    s32 i;

    if (sState_util_ap_list.work->scrollTask != NULL || sState_util_ap_list.work->isScrollBarHeld != 0) {
        return;
    }
    if (DWCUtilInput_IsTouchPressed(kDWCUtilScreenRect)) {
        sState_util_ap_list.work->touchedItem = -1;
        for (i = 0; i < sizeof(kTouchRects_util_ap_list) / sizeof(kTouchRects_util_ap_list[0]); i++) {
            if (DWCUtilInput_IsTouchPressed(kTouchRects_util_ap_list[i])) {
                if (i < 4) {
                    sState_util_ap_list.work->touchedItem = i;
                    break;
                }
                DWCUtilButtonBar_Press(1);
                sState_util_ap_list.cursorItem = i;
                DWCUtilApList_DrawCursor();
                return;
            }
        }
    }
    if (DWCUtilInput_IsTouchReleased(kDWCUtilScreenRect)) {
        for (i = 0; i < 4; i++) {
            if (DWCUtilInput_IsTouchReleased(kTouchRects_util_ap_list[i])) {
                if (sState_util_ap_list.work->touchedItem != i) {
                    break;
                }
                if (i >= sState_util_ap_list.work->apCount) {
                    DWCUtilSound_PlaySe(9);
                    break;
                }
                DWCUtilButtonBar_Press(1);
                sState_util_ap_list.cursorItem = i;
                DWCUtilApList_DrawCursor();
                return;
            }
        }
    }
    if (DWCUtilInput_IsKeyPressed(1)) {
        DWCUtilButtonBar_Press(1);
        DWCUtilScrollBar_Disable();
    } else if (DWCUtilInput_IsKeyPressed(2)) {
        DWCUtilButtonBar_Press(0);
    } else if (DWCUtilInput_IsKeyRepeated(0x200)) {
        DWCUtilApList_StartScrollDown();
    } else if (DWCUtilInput_IsKeyReleased(0x200)) {
        sState_util_ap_list.work->isKeyLimitReported = 0;
    } else if (DWCUtilInput_IsKeyRepeated(0x100)) {
        DWCUtilApList_StartScrollUp();
    } else if (DWCUtilInput_IsKeyReleased(0x100)) {
        sState_util_ap_list.work->isKeyLimitReported = 0;
    } else if (DWCUtilInput_IsKeyRepeated(0x40)) {
        DWCUtilApList_MoveCursor(1);
    } else if (DWCUtilInput_IsKeyReleased(0x40)) {
        sState_util_ap_list.work->isKeyLimitReported = 0;
    } else if (DWCUtilInput_IsKeyRepeated(0x80)) {
        DWCUtilApList_MoveCursor(3);
    } else if (DWCUtilInput_IsKeyReleased(0x80)) {
        sState_util_ap_list.work->isKeyLimitReported = 0;
    }
}

void DWCUtilApList_HandleScrollBar(void) {
    s32 r;

    if (sState_util_ap_list.work->scrollTask != NULL) {
        return;
    }
    if (sState_util_ap_list.work->redrawTimer != 0) {
        sState_util_ap_list.work->redrawTimer--;
    }
    switch (DWCUtilScrollBar_GetEvent()) {
    case 0:
        break;
    case 1:
        sState_util_ap_list.work->isScrollBarHeld = 1;
        DWCUtilButtonBar_DisableInput();
        break;
    case 2:
        if (sState_util_ap_list.work->redrawTimer == 0) {
            DWCUtilCursor_Hide();
            sState_util_ap_list.scrollY = FX_DivS32(DWCUtilScrollBar_GetPosition() * sState_util_ap_list.work->maxScrollY, sState_util_ap_list.work->scrollBarRange);
            DWCUtilApList_DrawList();
            sState_util_ap_list.work->redrawTimer = 4;
        }
        break;
    case 3:
        sState_util_ap_list.work->isScrollBarHeld = 0;
        DWCUtilButtonBar_EnableInput();
        sState_util_ap_list.scrollY = FX_DivS32(DWCUtilScrollBar_GetPosition() * sState_util_ap_list.work->maxScrollY, sState_util_ap_list.work->scrollBarRange);
        DWCUtilSound_PlaySe(0x13);
        DWCUtilApList_DrawList();
        r = FX_ModS32(sState_util_ap_list.scrollY, 0x1c);
        if (r == 0) {
            DWCUtilApList_DrawCursor();
        } else if (r < 0xe) {
            sState_util_ap_list.work->scrollTask = ((void * (*)(s32, void (*)(void), s32, s32))DWCUtilTask_Add)(0, ((void (*)(void))DWCUtilApList_ScrollUpTask), 0, 0x78);
        } else {
            sState_util_ap_list.work->scrollTask = ((void * (*)(s32, void (*)(void), s32, s32))DWCUtilTask_Add)(0, ((void (*)(void))DWCUtilApList_ScrollDownTask), 0, 0x78);
        }
        break;
    case 4:
        if (sState_util_ap_list.scrollY == 0) {
            if (sState_util_ap_list.work->isScrollBarLimitReported == 0) {
                DWCUtilSound_PlaySe(9);
                sState_util_ap_list.work->isScrollBarLimitReported = 1;
            }
        } else {
            DWCUtilSound_PlaySe(0x13);
            sState_util_ap_list.work->scrollTask = ((void * (*)(s32, void (*)(void), s32, s32))DWCUtilTask_Add)(0, ((void (*)(void))DWCUtilApList_ScrollUpTask), 0, 0x78);
        }
        break;
    case 6:
        if (sState_util_ap_list.work->apCount <= 4 || sState_util_ap_list.scrollY == sState_util_ap_list.work->maxScrollY) {
            if (sState_util_ap_list.work->isScrollBarLimitReported == 0) {
                DWCUtilSound_PlaySe(9);
                sState_util_ap_list.work->isScrollBarLimitReported = 1;
            }
        } else {
            DWCUtilSound_PlaySe(0x13);
            sState_util_ap_list.work->scrollTask = ((void * (*)(s32, void (*)(void), s32, s32))DWCUtilTask_Add)(0, ((void (*)(void))DWCUtilApList_ScrollDownTask), 0, 0x78);
        }
        break;
    case 5:
    case 7:
        sState_util_ap_list.work->isScrollBarLimitReported = 0;
        break;
    }
}

void DWCUtilApList_CheckResult(void) {
    s32 idx;
    if (sState_util_ap_list.work->scrollTask != NULL || sState_util_ap_list.work->isScrollBarHeld != 0) {
        return;
    }
    switch (DWCUtilButtonBar_GetPressed()) {
    case 0:
        DWCUtilSound_PlaySe(7);
        break;
    case 1:
        if (sState_util_ap_list.cursorItem == 4) {
            sState_util_ap_list.work->isAccepted = 1;
            DWCUtilSound_PlaySe(6);
            DWCUtilApList_HighlightSearchButton();
            break;
        }
        idx = sState_util_ap_list.cursorItem + FX_DivS32(sState_util_ap_list.scrollY, 0x1c);
        if (sState_util_ap_list.work->entries[idx].security == 2) {
            DWCUtilSound_PlaySe(9);
            DWCUtilScrollBar_Disable();
            DWCUtilButtonBar_DisableInput();
            DWCUtilMessageBox_Open(0xe, 1, 1, -1, 0);
            DWCUtil_SetState((s32)DWCUtilApList_WaitMessageResult);
            return;
        }
        sState_util_ap_list.work->isAccepted = 1;
        sState_util_ap_list.work->selectedAp = idx;
        DWCUtilSound_PlaySe(6);
        break;
    default:
        return;
    }
    DWCUtil_SetState((s32)DWCUtilApList_BeginClose);
}

void DWCUtilApList_BeginClose(void) {
    DWCUtilButtonBar_DisableInput();
    DWCUtilFade_StartTimer(8);
    DWCUtil_SetState((u32)DWCUtilApList_StartFadeOut);
}

void DWCUtilApList_StartFadeOut(void) {
    s32 t0 = DWCUtilFade_IsActive(1);
    if (t0 == 0) {
        s32 t1 = *(u8 *)(*(u32 *)((u8 *)((u8 *)&sState_util_ap_list) + 0x4) + 0x54);
        if (t1 != 0) {
            ((s32 (*)())DWCUtilButtonBar_Close)(t1);
        } else {
            DWCUtilButtonBar_DisableInput();
        }
        DWCUtilFade_Start(3, 1, 1, 8);
        DWCUtilFade_Start(3, 0, 0x1d, 8);
        DWCUtil_SetState((u32)DWCUtilApList_WaitFadeOut);
    }
}

void DWCUtilApList_WaitFadeOut(void) {
    s32 i;

    if (DWCUtilFade_IsActive(1) || DWCUtilFade_IsActive(0) || !DWCUtilButtonBar_IsClosed()) {
        return;
    }
    ((void (*)(s32, void *))DWCUtilTask_Delete)(1, sState_util_ap_list.work->vblankTask);
    for (i = 0; i < 5; i++) {
        if (sState_util_ap_list.work->securityOam[i] != NULL) {
            DWCUtilOam_Free((u32 *)sState_util_ap_list.work->securityOam[i]);
        }
        if (sState_util_ap_list.work->signalOam[i] != NULL) {
            DWCUtilOam_Free((u32 *)sState_util_ap_list.work->signalOam[i]);
        }
    }
    DWCUtilText_DestroyBgCanvas((UnkObj_0208d098 *)sState_util_ap_list.work->canvas);
    DWCUtilScrollBar_Destroy();
    DWCUtilCursor_Hide();
    DWCUtil_ClearTopMessage();
    DWCUtilBg_DestroyScreenBuffer();
    ((void (*)(void *))DWCUtilFile_Unload)(sState_util_ap_list.work->backScreen);
    ((void (*)(void *))DWCUtilFile_Unload)(sState_util_ap_list.work->palette);
    DWCUtilGx_HidePlanes(1, 1);
    DWCUtilGx_HidePlanes(0, 0x1d);
    *(vu32 *)0x04000010 = 0;
    *(vu32 *)0x04000018 = 0;
    if (sState_util_ap_list.work->isAccepted == 0) {
        DWCUtilApScan_Free();
        DWCUtilConfig_BeginEdit(((UnkStruct_0208897c_DWCUtilApList_WaitFadeOut * (*)(void))DWCUtilConfig_GetEdited)()->xf4);
        DWCUtil_SetTransition(2, 0);
        ((void (*)(void (*)(void)))DWCUtil_SetState)(DWCUtilSelectMethod_Init);
    } else if (sState_util_ap_list.cursorItem == 4) {
        DWCUtilApScan_Free();
        DWCUtil_SetTransition(0, 1);
        ((void (*)(void (*)(void)))DWCUtil_SetState)(DWCUtilApSearch_Init);
    } else {
        DWCUtilConfig_SetSsid((s32)&sState_util_ap_list.work->entries[sState_util_ap_list.work->selectedAp]);
        DWCUtil_SetTransition(0, 0);
        if (sState_util_ap_list.work->entries[sState_util_ap_list.work->selectedAp].security != 0) {
            DWCUtil_SetTransition(0, 1);
            DWCUtil_SetSceneArgs(1, 1);
            ((void (*)(void (*)(void)))DWCUtil_SetState)(DWCUtilEditText_Init);
        } else {
            DWCUtil_SetTransition(0, 1);
            DWCUtil_SetSceneArgs(0, 1);
            ((void (*)(void (*)(void)))DWCUtil_SetState)(DWCUtilStartTest_Init);
        }
    }
    DWCUtilHeap_FreeAndClear((u8 *)&data_021202fc);
}

void DWCUtilApList_DrawList(void) {
    s32 n;
    s32 i;
    s32 base;
    s32 j;
    base = FX_DivS32(sState_util_ap_list.scrollY, 0x1c);
    n = sState_util_ap_list.work->apCount;
    DWCUtilText_Clear((u8 *)sState_util_ap_list.work->canvas, 0);
    if (n > 5) {
        n = 5;
    }
    for (i = 0, j = base; i < n; i++, j++) {
        DWCUtilApList_DrawName(j, i);
    }
    for (i = 0; i < n; i++, base++) {
        DWCUtilApList_SetRowIcons(base, i);
    }
    DWCUtilText_RequestUpload((s32)sState_util_ap_list.work->canvas);
    DWCUtilApList_SetIconPositions();
}

#pragma thumb reset

