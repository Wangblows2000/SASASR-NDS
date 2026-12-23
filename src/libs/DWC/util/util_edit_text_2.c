#include <nitro/types.h>
#include "libs/DWC/util/util_edit_text.h"
#include "libs/DWC/util/util_common.h"
#include "libs/DWC/util/util_main.h"
#include "libs/DWC/util/util_message_box.h"
#include "libs/DWC/util/util_sound.h"
#include "libs/DWC/util/util_string.h"

typedef struct UnkObj_02120300_DWCUtilEditText_WaitConfirmClosed UnkObj_02120300_DWCUtilEditText_WaitConfirmClosed;

struct UnkObj_02120300_DWCUtilEditText_WaitConfirmClosed {
    void *win;      /* 0x00 */
    u32 *oam;       /* 0x04 */
    u8 text[0x21];  /* 0x08 */
    u8 f29;         /* 0x29 */
    u8 f2a;         /* 0x2a */
};

#pragma thumb on

void DWCUtilEditText_SetCursorPosition(void) {
    DWCUtilEditTextWork *o = sWork_util_edit_text;
    u8 v = o->length;
    s32 lo = v & 0xf;
    s32 hi = v >> 4;
    u32 *oam;
    if (v >= 0x20) {
        lo = 0xf;
        hi = 1;
    }
    oam = (u32 *)o->cursorOam;
    *oam = (*oam & 0xfe00ff00) | kCursorRowY_util_edit_text[hi] | ((u32)kColumnX_util_edit_text[lo] << 23 >> 7);
}

void DWCUtilEditText_WaitConfirmResult(void) {
    s32 a;
    sWork_util_edit_text->result = DWCUtilMessageBox_GetResult();
    switch (sWork_util_edit_text->result) {
    case 0:
        a = 7;
        break;
    case 1:
        a = 0xe;
        break;
    default:
        return;
    }
    DWCUtilSound_PlaySe(a);
    DWCUtilMessageBox_Close();
    DWCUtil_SetState((s32)DWCUtilEditText_WaitConfirmClosed);
}

void DWCUtilEditText_WaitConfirmClosed(void) {
    UnkTab_0210de0c tab = kSetters_util_edit_text;
    s32 idx;
    if (DWCUtilMessageBox_IsOpen() == 0) {
        if ((*(UnkObj_02120300_DWCUtilEditText_WaitConfirmClosed * *)&sWork_util_edit_text)->f2a == 0) {
            *(*(UnkObj_02120300_DWCUtilEditText_WaitConfirmClosed * *)&sWork_util_edit_text)->oam &= 0xc1fffcff;
            DWCUtil_SetState((s32)DWCUtilEditText_OpenKeyboard);
            return;
        }
        DWCUtil_GetSceneArgs((u8 *)&idx, 0);
        tab.fn[idx]((*(UnkObj_02120300_DWCUtilEditText_WaitConfirmClosed * *)&sWork_util_edit_text)->text);
        DWCUtil_SetState((s32)DWCUtilEditText_Exit);
    }
}

BOOL DWCUtilEditText_IsTextValid(void) {
    s32 a;
    s32 b;
    s32 len;
    s32 i;
    u8 c;

    DWCUtil_GetSceneArgs((u8 *)&a, (u8 *)&b);
    if (b == 1) {
        DWCUtil_DrawTopMessage((void *)0x35, (void *)-1, 0);
    }
    DWCUtil_GetSceneArgs((u8 *)&a, (u8 *)&b);
    if (a == 0) {
        if (sWork_util_edit_text->text[0] != 0) {
            return TRUE;
        }
        return FALSE;
    }
    if (b == 1 && sWork_util_edit_text->text[0] == 0) {
        return FALSE;
    }
    len = DWCUtilString_GetLength(sWork_util_edit_text->text, 0x20);
    switch (len) {
    case 0:
    case 5:
    case 13:
    case 16:
        return TRUE;
    case 10:
    case 26:
    case 32:
        for (i = 0; i < len; i++) {
            c = sWork_util_edit_text->text[i];
            if ((c >= '0' && c <= '9') || (c >= 'A' && c <= 'F') || (c >= 'a' && c <= 'f')) {
                continue;
            }
            return FALSE;
        }
        return TRUE;
    }
    return FALSE;
}

void DWCUtilEditText_WaitMessageResult(void) {
    s32 t0 = DWCUtilMessageBox_GetResult();
    if (t0 == 0) {
        DWCUtilSound_PlaySe(6);
        DWCUtilMessageBox_Close();
        DWCUtil_SetState((u32)DWCUtilEditText_WaitMessageClosed);
    }
}

void DWCUtilEditText_WaitMessageClosed(void) {
    s32 t0 = DWCUtilMessageBox_IsOpen();
    if (t0 == 0) {
        s32 t1 = *(u32 *)((u8 *)*(u32 *)((u8 *)&sWork_util_edit_text) + 0x4);
        s32 t2 = *(u32 *)*(u32 *)((u8 *)*(u32 *)((u8 *)&sWork_util_edit_text) + 0x4);
        *(u32 *)t1 = (0xc1fffcff & *(u32 *)*(u32 *)((u8 *)*(u32 *)((u8 *)&sWork_util_edit_text) + 0x4));
        ((s32 (*)())DWCUtil_SetState)((u32)DWCUtilEditText_OpenKeyboard, t2, t1);
    }
}

#pragma thumb reset

