#include <nitro/types.h>
#include "libs/DWC/util/util_edit_addr.h"
#include "libs/DWC/bm/dwc_backup.h"
#include "libs/DWC/util/util_config.h"
#include "libs/DWC/util/util_edit_text.h"
#include "libs/DWC/util/util_main.h"
#include "libs/DWC/util/util_message_box.h"
#include "libs/DWC/util/util_sound.h"

typedef struct UnkObj_02120304_DWCUtilEditAddr_StripLeadingZeros UnkObj_02120304_DWCUtilEditAddr_StripLeadingZeros;
typedef struct UnkObj_02120304_DWCUtilEditAddr_WaitConfirmClosed UnkObj_02120304_DWCUtilEditAddr_WaitConfirmClosed;

struct UnkObj_02120304_DWCUtilEditAddr_StripLeadingZeros {
    u8 pad0[0x8];
    u8 ent[4][3];   /* 0x08 */
    u8 f14;         /* 0x14 */
};

struct UnkObj_02120304_DWCUtilEditAddr_WaitConfirmClosed {
    void *win;      /* 0x00 */
    u32 *oam;       /* 0x04 */
    u8 text[0xd];   /* 0x08 */
    u8 f15;         /* 0x15 */
};

#pragma thumb on

void DWCUtilEditAddr_SetCursorPosition(void) {
    DWCUtilEditTextWork *o = sWork_util_edit_addr;
    s32 n = o->text[12];
    u32 *oam;
    s32 idx;
    if (n > 3) {
        n = 3;
    }
    idx = n * 3 + 2;
    oam = (u32 *)o->cursorOam;
    *oam = ((u32)kDigitX_util_edit_addr[(u32)idx] << 23 >> 7) | (0x28 | (*oam & 0xfe00ff00));
}

void DWCUtilEditAddr_WaitConfirmResult(void) {
    s32 a;
    sWork_util_edit_addr->text[13] = DWCUtilMessageBox_GetResult();
    switch (sWork_util_edit_addr->text[13]) {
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
    DWCUtil_SetState((s32)DWCUtilEditAddr_WaitConfirmClosed);
}

void DWCUtilEditAddr_WaitConfirmClosed(void) {
    UnkTab_0210de98 tab = kSetters_util_edit_addr;
    s32 idx;
    if (DWCUtilMessageBox_IsOpen() == 0) {
        if ((*(UnkObj_02120304_DWCUtilEditAddr_WaitConfirmClosed * *)&sWork_util_edit_addr)->f15 == 0) {
            *(*(UnkObj_02120304_DWCUtilEditAddr_WaitConfirmClosed * *)&sWork_util_edit_addr)->oam &= 0xc1fffcff;
            DWCUtil_SetState((s32)DWCUtilEditAddr_OpenKeypad);
            return;
        }
        DWCUtil_GetSceneArgs((u8 *)&idx, 0);
        tab.fn[idx]((*(UnkObj_02120304_DWCUtilEditAddr_WaitConfirmClosed * *)&sWork_util_edit_addr)->text);
        DWCUtil_SetState((s32)DWCUtilEditAddr_Exit);
    }
}

void DWCUtilEditAddr_StripLeadingZeros(void) {
    u8 *e;
    s32 i;
    s32 j;
    for (i = 0; i < 4; i++) {
        e = (*(UnkObj_02120304_DWCUtilEditAddr_StripLeadingZeros * *)&sWork_util_edit_addr)->ent[i];
        for (j = 0; j < 3; j++) {
            if (e[j] != '0' && e[j] != ' ' && e[j] != 0) {
                break;
            }
            e[j] = (j == 2) ? '0' : ' ';
        }
    }
    DWCUtilEditAddr_DrawDigits();
}

BOOL DWCUtilEditAddr_IsAddressValid(void) {
    UnkBytes4_020fda38 max = data_020fda38;
    s32 mode;
    u8 ip[4];
    DWCUtilEditTextWork *p;
    u8 *row;
    s32 i;
    s32 j;
    u8 *s;
    s32 b;
    BOOL ret;
    s32 k;

    p = sWork_util_edit_addr;
    for (i = 0; i < 4; i++) {
        s = ((u8 *)&p->text);
        row = &s[i * 3];
        if (*row == ' ') {
            continue;
        }
        for (j = 0; j < 3; j++) {
            if (row[j] > max.b[j]) {
                return FALSE;
            }
            if (row[j] < max.b[j]) {
                break;
            }
        }
    }
    DWCUtilConfig_ParseIpAddr(((u8 *)&p->text), ip);
    ret = FALSE;
    DWCUtil_GetSceneArgs((u8 *)&mode, NULL);
    if (mode == 1) {
        for (k = 0; k < 4; k++) {
            for (b = 0; b < 8; b++) {
                if (ret) {
                    if (ip[k] & (1 << (7 - b))) {
                        return FALSE;
                    }
                } else if (!(ip[k] & (1 << (7 - b)))) {
                    ret = TRUE;
                }
            }
        }
        return TRUE;
    }
    if (DWC_BACKUPlCheckAddress(ip)) {
        ret = TRUE;
    }
    return ret;
}

void DWCUtilEditAddr_WaitMessageResult(void) {
    s32 t0 = DWCUtilMessageBox_GetResult();
    if (t0 == 0) {
        DWCUtilSound_PlaySe(6);
        DWCUtilMessageBox_Close();
        DWCUtil_SetState((u32)DWCUtilEditAddr_WaitMessageClosed);
    }
}

void DWCUtilEditAddr_WaitMessageClosed(void) {
    s32 t0 = DWCUtilMessageBox_IsOpen();
    if (t0 == 0) {
        s32 t1 = *(u32 *)((u8 *)*(u32 *)((u8 *)&sWork_util_edit_addr) + 0x4);
        s32 t2 = *(u32 *)*(u32 *)((u8 *)*(u32 *)((u8 *)&sWork_util_edit_addr) + 0x4);
        *(u32 *)t1 = (0xc1fffcff & *(u32 *)*(u32 *)((u8 *)*(u32 *)((u8 *)&sWork_util_edit_addr) + 0x4));
        ((s32 (*)())DWCUtil_SetState)((u32)DWCUtilEditAddr_OpenKeypad, t2, t1);
    }
}

#pragma thumb reset

