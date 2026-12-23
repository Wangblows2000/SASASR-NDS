#include <nitro/types.h>
#include "libs/DWC/util/util_edit_text.h"
#include "libs/DWC/util/util_cell.h"
#include "libs/DWC/util/util_common.h"
#include "libs/DWC/util/util_config.h"
#include "libs/DWC/util/util_fade.h"
#include "libs/DWC/util/util_gx.h"
#include "libs/DWC/util/util_headline.h"
#include "libs/DWC/util/util_heap.h"
#include "libs/DWC/util/util_keyboard.h"
#include "libs/DWC/util/util_main.h"
#include "libs/DWC/util/util_message_box.h"
#include "libs/DWC/util/util_sound.h"
#include "libs/DWC/util/util_string.h"
#include "libs/DWC/util/util_text.h"
#include "libs/NitroSDK/gx/gx_load2d.h"
#include "libs/NitroSystem/g2d/types.h"

typedef struct UnkStruct_02120300 UnkStruct_02120300;

struct UnkStruct_02120300 {
    u32 x0;
    u32 *x4;
    u8 x8[0x21];
    u8 x29;
    u8 x2a;
};

#pragma thumb on

void DWCUtilEditText_Init(void) {
    s32 idx;
    s32 mode;
    UnkTab_020fda14 tab = kTitles_util_edit_text;
    sWork_util_edit_text = ((void * (*)(u32, u32))DWCUtilHeap_Alloc)(sizeof(DWCUtilEditTextWork), 4);
    DWCUtil_GetSceneArgs((u8 *)&idx, (u8 *)&mode);
    if (idx == 0) {
        DWCUtilConfig_GetSsid((s32)sWork_util_edit_text->text);
        sWork_util_edit_text->length = DWCUtilString_GetLength(sWork_util_edit_text->text, 0x20);
    }
    DWCUtilEditText_LoadGraphics();
    DWCUtilHeadline_Show(idx + 9);
    if (mode == 1) {
        DWCUtil_DrawTopMessage((void *)0x35, (void *)-1, 0);
    } else {
        DWCUtil_DrawTopMessage((void *)tab.v[idx], (void *)-1, 0);
    }
    DWCUtil_ShowStepBar((void *)2);
    sWork_util_edit_text->canvas = DWCUtilText_CreateBgCanvas(0, 0);
    sWork_util_edit_text->cursorOam = (GXOamAttr *)DWCUtilCell_CreateOam(0, 0x3e);
    sWork_util_edit_text->cursorOam->attr2 = (sWork_util_edit_text->cursorOam->attr2 & ~0xc00) | (3 << 10);
    DWCUtilEditText_SetCursorPosition();
    DWCUtilEditText_DrawText();
    DWCUtil_SetState((s32)DWCUtilEditText_StartFadeIn);
}

void DWCUtilEditText_LoadGraphics(void) {
    DWCUtil_LoadGraphic(data_0210de14, (u32)GX_LoadOBJPltt);
    DWCUtil_LoadGraphic(data_0210de28, (u32)GX_LoadBG2Char);
    DWCUtil_LoadGraphic(data_0210de40, (u32)GX_LoadBGPltt);
    DWCUtil_LoadGraphic(data_0210de58, (u32)GX_LoadBG2Scr);
    *(volatile u16 *)0x4001008 = ((*(volatile u16 *)0x4001008 & ~3) | 3);
    *(volatile u16 *)0x400100a = ((*(volatile u16 *)0x400100a & ~3) | 3);
    *(volatile u16 *)0x4000008 = (2 | (*(volatile u16 *)0x4000008 & ~3));
    *(volatile u16 *)0x400000a = ((*(volatile u16 *)0x400000a & ~3) | 3);
    *(volatile u16 *)0x400000c = ((*(volatile u16 *)0x400000c & ~3) | 3);
}

void DWCUtilEditText_StartFadeIn(void) {
    DWCUtilFade_Start(2, 1, 1, 8);
    DWCUtilFade_Start(2, 0, 0x15, 8);
    DWCUtilGx_ShowPlanes(1, 1);
    DWCUtilGx_ShowPlanes(0, 0x15);
    DWCUtil_SetState((u32)DWCUtilEditText_OpenKeyboard);
}

void DWCUtilEditText_OpenKeyboard(void) {
    if (DWCUtilFade_IsActive(1)) {
        return;
    }
    if (DWCUtilFade_IsActive(0)) {
        return;
    }
    DWCUtilKeyboard_Open();
    DWCUtilSound_PlaySe(0x14);
    if (sWork_util_edit_text->length == 0) {
        DWCUtilKeyboard_SetEraseEnabled(0);
    }
    if (sWork_util_edit_text->length == 0x20) {
        DWCUtilKeyboard_SetTypeEnabled(0);
    }
    DWCUtil_SetState((s32)DWCUtilEditText_WaitKeyboardOpen);
}

void DWCUtilEditText_WaitKeyboardOpen(void) {
    s32 t0 = DWCUtilKeyboard_GetPressedChar();
    if (t0 != 0xff) {
        DWCUtil_SetState((u32)DWCUtilEditText_Main);
    }
}

void DWCUtilEditText_Main(void) {
    DWCUtilEditText_HandleKey();
    DWCUtilEditText_unk_02082e60();
}

void DWCUtilEditText_HandleKey(void) {
    s32 c = DWCUtilKeyboard_GetPressedChar();

    switch (c) {
    case 0x80:
        if ((*(UnkStruct_02120300 * *)&sWork_util_edit_text)->x29 != 0) {
            DWCUtilSound_PlaySe(3);
            (*(UnkStruct_02120300 * *)&sWork_util_edit_text)->x29--;
            (*(UnkStruct_02120300 * *)&sWork_util_edit_text)->x8[(*(UnkStruct_02120300 * *)&sWork_util_edit_text)->x29] = 0;
            if ((*(UnkStruct_02120300 * *)&sWork_util_edit_text)->x29 == 0) {
                DWCUtilKeyboard_SetEraseEnabled(0);
            }
            DWCUtilKeyboard_SetTypeEnabled(1);
        }
        break;
    case 0x82:
        DWCUtilSound_PlaySe(7);
        (*(UnkStruct_02120300 * *)&sWork_util_edit_text)->x2a = 0;
        DWCUtil_SetState((s32)DWCUtilEditText_BeginClose);
        return;
    case 0x83:
        if (DWCUtilEditText_IsTextValid()) {
            DWCUtilSound_PlaySe(6);
            (*(UnkStruct_02120300 * *)&sWork_util_edit_text)->x2a = 1;
        } else {
            (*(UnkStruct_02120300 * *)&sWork_util_edit_text)->x2a = 2;
            DWCUtilSound_PlaySe(9);
        }
        *(*(UnkStruct_02120300 * *)&sWork_util_edit_text)->x4 = (*(*(UnkStruct_02120300 * *)&sWork_util_edit_text)->x4 & 0xc1fffcff) | 0x200;
        DWCUtil_SetState((s32)DWCUtilEditText_BeginClose);
        return;
    case 0:
        break;
    case 0xe01d:
    default:
        if ((*(UnkStruct_02120300 * *)&sWork_util_edit_text)->x29 != 0x20) {
            DWCUtilSound_PlaySe(1);
            (*(UnkStruct_02120300 * *)&sWork_util_edit_text)->x8[(*(UnkStruct_02120300 * *)&sWork_util_edit_text)->x29] = c;
            (*(UnkStruct_02120300 * *)&sWork_util_edit_text)->x29++;
            DWCUtilKeyboard_SetEraseEnabled(1);
            if ((*(UnkStruct_02120300 * *)&sWork_util_edit_text)->x29 == 0x20) {
                DWCUtilKeyboard_SetTypeEnabled(0);
            }
        }
        break;
    }
    DWCUtilEditText_DrawText();
    DWCUtilEditText_SetCursorPosition();
}

void DWCUtilEditText_unk_02082e60(void) {
}

void DWCUtilEditText_BeginClose(void) {
    DWCUtilFade_StartTimer(8);
    DWCUtil_SetState((u32)DWCUtilEditText_CloseKeyboard);
}

void DWCUtilEditText_CloseKeyboard(void) {
    s32 t0 = DWCUtilFade_IsActive(1);
    if (t0 == 0) {
        DWCUtilKeyboard_Close();
        DWCUtilSound_PlaySe(0x15);
        DWCUtil_SetState((u32)DWCUtilEditText_WaitKeyboardClosed);
    }
}

void DWCUtilEditText_WaitKeyboardClosed(void) {
    UnkTab_020fda30 tab = kConfirmMessages_util_edit_text;
    s32 mode;
    if (DWCUtilKeyboard_IsOpen()) {
        return;
    }
    if (sWork_util_edit_text->result == 0) {
        DWCUtil_SetState((s32)DWCUtilEditText_Exit);
    } else if (sWork_util_edit_text->result == 2) {
        DWCUtilMessageBox_Open(6, 3, 1, -1, 0);
        DWCUtil_SetState((s32)DWCUtilEditText_WaitMessageResult);
    } else {
        DWCUtil_GetSceneArgs(NULL, (u8 *)&mode);
        DWCUtilMessageBox_Open(tab.v[mode], 2, 1, -1, 0);
        DWCUtil_SetState((s32)DWCUtilEditText_WaitConfirmResult);
    }
}

#pragma thumb reset

