#include <nitro/types.h>
#include "libs/DWC/util/util_edit_addr.h"
#include "libs/DWC/util/util_cell.h"
#include "libs/DWC/util/util_common.h"
#include "libs/DWC/util/util_edit_text.h"
#include "libs/DWC/util/util_fade.h"
#include "libs/DWC/util/util_gx.h"
#include "libs/DWC/util/util_headline.h"
#include "libs/DWC/util/util_heap.h"
#include "libs/DWC/util/util_keypad.h"
#include "libs/DWC/util/util_main.h"
#include "libs/DWC/util/util_message_box.h"
#include "libs/DWC/util/util_sound.h"
#include "libs/DWC/util/util_text.h"
#include "libs/MSL/common/mem.h"
#include "libs/MSL/common/strtoul.h"
#include "libs/NitroSDK/gx/gx_load2d.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSystem/g2d/types.h"

typedef struct UnkObj_02120304_DWCUtilEditAddr_HandleKey UnkObj_02120304_DWCUtilEditAddr_HandleKey;
typedef struct UnkObj_02120304_DWCUtilEditAddr_IsOctetFull UnkObj_02120304_DWCUtilEditAddr_IsOctetFull;

struct UnkObj_02120304_DWCUtilEditAddr_HandleKey {
    void *f0;
    u32 *f4;
    u8 ent[12];   /* 0x08 */
    u8 f14;         /* 0x14 */
    u8 f15;         /* 0x15 */
};

struct UnkObj_02120304_DWCUtilEditAddr_IsOctetFull {
    u8 pad0[0x8];
    u8 ent[4][3];   /* 0x08 */
    u8 f14;         /* 0x14 */
};

#pragma thumb on

void DWCUtilEditAddr_Init(void) {
    UnkFns_0210de84 fns = kGetters_util_edit_addr;
    UnkBytes5_020fda4c tbl = kTitles_util_edit_addr;
    s32 idx;
    DWCUtilEditTextWork *p;

    sWork_util_edit_addr = ((void * (*)(u32, int))DWCUtilHeap_Alloc)(0x18, 4);
    DWCUtil_GetSceneArgs((u8 *)&idx, NULL);
    fns.fn[idx](((u8 *)&sWork_util_edit_addr->text));
    p = sWork_util_edit_addr;
    if (memcmp(((u8 *)&p->text), data_0210deac, 3) != 0) {
        p->text[12] = 3;
    } else {
        MI_CpuFill8(((u8 *)&p->text), 0, 0xc);
        sWork_util_edit_addr->text[12] = 0;
    }
    DWCUtilEditAddr_LoadGraphics();
    DWCUtilHeadline_Show(idx + 0xb);
    DWCUtil_DrawTopMessage((void *)tbl.b[idx], (void *)-1, 0);
    DWCUtil_ShowStepBar((void *)2);
    sWork_util_edit_addr->canvas = DWCUtilText_CreateBgCanvas(0, 0);
    sWork_util_edit_addr->cursorOam = (GXOamAttr *)DWCUtilCell_CreateOam(0, 0x3f);
    sWork_util_edit_addr->cursorOam->attr2 = (sWork_util_edit_addr->cursorOam->attr2 & ~0xc00) | 0xc00;
    DWCUtilEditAddr_SetCursorPosition();
    DWCUtilEditAddr_DrawDigits();
    DWCUtil_SetState((s32)DWCUtilEditAddr_StartFadeIn);
}

void DWCUtilEditAddr_LoadGraphics(void) {
    DWCUtil_LoadGraphic(data_0210deb0, (u32)GX_LoadOBJPltt);
    DWCUtil_LoadGraphic(data_0210dec4, (u32)GX_LoadBG2Char);
    DWCUtil_LoadGraphic(data_0210dedc, (u32)GX_LoadBGPltt);
    DWCUtil_LoadGraphic(data_0210def4, (u32)GX_LoadBG2Scr);
    *(volatile u16 *)0x4001008 = ((*(volatile u16 *)0x4001008 & ~3) | 3);
    *(volatile u16 *)0x400100a = ((*(volatile u16 *)0x400100a & ~3) | 3);
    *(volatile u16 *)0x4000008 = (2 | (*(volatile u16 *)0x4000008 & ~3));
    *(volatile u16 *)0x400000a = ((*(volatile u16 *)0x400000a & ~3) | 3);
    *(volatile u16 *)0x400000c = ((*(volatile u16 *)0x400000c & ~3) | 3);
}

void DWCUtilEditAddr_StartFadeIn(void) {
    DWCUtilFade_Start(2, 1, 1, 8);
    DWCUtilFade_Start(2, 0, 0x15, 8);
    DWCUtilGx_ShowPlanes(1, 1);
    DWCUtilGx_ShowPlanes(0, 0x15);
    DWCUtil_SetState((u32)DWCUtilEditAddr_OpenKeypad);
}

void DWCUtilEditAddr_OpenKeypad(void) {
    s32 z;
    if (DWCUtilFade_IsActive(1)) {
        return;
    }
    z = 0;
    if (DWCUtilFade_IsActive(0)) {
        return;
    }
    DWCUtilKeypad_Open();
    DWCUtilSound_PlaySe(0x14);
    if (sWork_util_edit_addr->text[12] == 0) {
        DWCUtilKeypad_SetEraseEnabled(z);
        DWCUtilKeypad_SetNextEnabled(z);
    } else {
        if (DWCUtilEditAddr_IsOctetFull(0x1a)) {
            DWCUtilKeypad_SetTypeEnabled(z);
        }
        DWCUtilKeypad_SetNextEnabled(0);
    }
    DWCUtil_SetState((s32)DWCUtilEditAddr_WaitKeypadOpen);
}

void DWCUtilEditAddr_WaitKeypadOpen(void) {
    s32 t0 = DWCUtilKeypad_GetPressedCode();
    if (t0 != 0x1f) {
        DWCUtil_SetState((u32)DWCUtilEditAddr_Main);
    }
}

void DWCUtilEditAddr_Main(void) {
    DWCUtilEditAddr_HandleKey();
    DWCUtilEditAddr_unk_020836c8();
}

void DWCUtilEditAddr_HandleKey(void) {
    s32 key = DWCUtilKeypad_GetPressedCode();

    switch (key) {
    case 0:
        return;
    case 0x10:
        if ((*(UnkObj_02120304_DWCUtilEditAddr_HandleKey * *)&sWork_util_edit_addr)->f14 == 0 && (*(UnkObj_02120304_DWCUtilEditAddr_HandleKey * *)&sWork_util_edit_addr)->ent[2] == 0) {
            break;
        }
        DWCUtilSound_PlaySe(3);
        if ((*(UnkObj_02120304_DWCUtilEditAddr_HandleKey * *)&sWork_util_edit_addr)->ent[(*(UnkObj_02120304_DWCUtilEditAddr_HandleKey * *)&sWork_util_edit_addr)->f14 * 3 + 2] == 0) {
            (*(UnkObj_02120304_DWCUtilEditAddr_HandleKey * *)&sWork_util_edit_addr)->f14--;
        }
        MI_CpuFill8(&(*(UnkObj_02120304_DWCUtilEditAddr_HandleKey * *)&sWork_util_edit_addr)->ent[(*(UnkObj_02120304_DWCUtilEditAddr_HandleKey * *)&sWork_util_edit_addr)->f14 * 3], 0, 3);
        if ((*(UnkObj_02120304_DWCUtilEditAddr_HandleKey * *)&sWork_util_edit_addr)->f14 == 0 && (*(UnkObj_02120304_DWCUtilEditAddr_HandleKey * *)&sWork_util_edit_addr)->ent[2] == 0) {
            DWCUtilKeypad_SetEraseEnabled(0);
        }
        DWCUtilKeypad_SetTypeEnabled(1);
        DWCUtilKeypad_SetNextEnabled(0);
        break;
    case 0x11:
        if ((*(UnkObj_02120304_DWCUtilEditAddr_HandleKey * *)&sWork_util_edit_addr)->f14 < 3 && (*(UnkObj_02120304_DWCUtilEditAddr_HandleKey * *)&sWork_util_edit_addr)->ent[(*(UnkObj_02120304_DWCUtilEditAddr_HandleKey * *)&sWork_util_edit_addr)->f14 * 3 + 2] != 0) {
            DWCUtilSound_PlaySe(1);
            (*(UnkObj_02120304_DWCUtilEditAddr_HandleKey * *)&sWork_util_edit_addr)->f14++;
            DWCUtilKeypad_SetNextEnabled(0);
        }
        break;
    case 0x12:
        (*(UnkObj_02120304_DWCUtilEditAddr_HandleKey * *)&sWork_util_edit_addr)->f15 = 0;
        DWCUtilSound_PlaySe(7);
        DWCUtil_SetState((s32)DWCUtilEditAddr_BeginClose);
        return;
    case 0x13:
        if (DWCUtilEditAddr_IsAddressValid()) {
            DWCUtilSound_PlaySe(6);
            (*(UnkObj_02120304_DWCUtilEditAddr_HandleKey * *)&sWork_util_edit_addr)->f15 = 1;
        } else {
            (*(UnkObj_02120304_DWCUtilEditAddr_HandleKey * *)&sWork_util_edit_addr)->f15 = 2;
            DWCUtilSound_PlaySe(9);
        }
        (*(UnkObj_02120304_DWCUtilEditAddr_HandleKey * *)&sWork_util_edit_addr)->f14 = 3;
        *(*(UnkObj_02120304_DWCUtilEditAddr_HandleKey * *)&sWork_util_edit_addr)->f4 = (*(*(UnkObj_02120304_DWCUtilEditAddr_HandleKey * *)&sWork_util_edit_addr)->f4 & 0xc1fffcff) | 0x200;
        DWCUtilEditAddr_SetCursorPosition();
        DWCUtilEditAddr_StripLeadingZeros();
        DWCUtil_SetState((s32)DWCUtilEditAddr_BeginClose);
        return;
    default:
        if ((*(UnkObj_02120304_DWCUtilEditAddr_HandleKey * *)&sWork_util_edit_addr)->f14 == 3 && DWCUtilEditAddr_IsOctetFull(0x1a)) {
            break;
        }
        DWCUtilSound_PlaySe(1);
        {
            u8 *e = (*(UnkObj_02120304_DWCUtilEditAddr_HandleKey * *)&sWork_util_edit_addr)->ent;
            s32 n = (*(UnkObj_02120304_DWCUtilEditAddr_HandleKey * *)&sWork_util_edit_addr)->f14 * 3;
            if (e[(u32)(n + 2)] == 0) {
                e[(u32)(n + 2)] = key;
            } else if (e[(u32)(n + 1)] == 0) {
                e[(u32)(n + 1)] = e[(u32)(n + 2)];
                e[(u32)(n + 2)] = key;
                if (DWCUtilEditAddr_IsOctetFull(0x1a) && (*(UnkObj_02120304_DWCUtilEditAddr_HandleKey * *)&sWork_util_edit_addr)->f14 < 3) {
                    (*(UnkObj_02120304_DWCUtilEditAddr_HandleKey * *)&sWork_util_edit_addr)->f14++;
                }
            } else {
                e[n] = e[(u32)(n + 1)];
                e[(u32)(n + 1)] = e[(u32)(n + 2)];
                e[(u32)(n + 2)] = key;
                if ((*(UnkObj_02120304_DWCUtilEditAddr_HandleKey * *)&sWork_util_edit_addr)->f14 < 3) {
                    (*(UnkObj_02120304_DWCUtilEditAddr_HandleKey * *)&sWork_util_edit_addr)->f14++;
                }
            }
        }
        DWCUtilKeypad_SetEraseEnabled(1);
        if ((*(UnkObj_02120304_DWCUtilEditAddr_HandleKey * *)&sWork_util_edit_addr)->f14 < 3) {
            DWCUtilKeypad_SetNextEnabled(1);
        } else {
            DWCUtilKeypad_SetNextEnabled(0);
        }
        if ((*(UnkObj_02120304_DWCUtilEditAddr_HandleKey * *)&sWork_util_edit_addr)->f14 == 3 && DWCUtilEditAddr_IsOctetFull(0x1a)) {
            DWCUtilKeypad_SetTypeEnabled(0);
        }
        break;
    }
    DWCUtilEditAddr_DrawDigits();
    DWCUtilEditAddr_SetCursorPosition();
}

BOOL DWCUtilEditAddr_IsOctetFull(s32 n) {
    u8 *e = (*(UnkObj_02120304_DWCUtilEditAddr_IsOctetFull * *)&sWork_util_edit_addr)->ent[(*(UnkObj_02120304_DWCUtilEditAddr_IsOctetFull * *)&sWork_util_edit_addr)->f14];
    u8 buf[4];
    s32 i;
    if (e[0] != 0 && e[0] != 0x20) {
        return TRUE;
    }
    MI_CpuCopy8(e, buf, 3);
    buf[3] = 0;
    for (i = 0; i < 3; i++) {
        if (buf[i] != 0) {
            break;
        }
        buf[i] = 0x20;
    }
    if (((s32 (*)(const u8 *))atoi)(buf) >= n) {
        return TRUE;
    }
    return FALSE;
}

void DWCUtilEditAddr_unk_020836c8(void) {
}

void DWCUtilEditAddr_BeginClose(void) {
    DWCUtilFade_StartTimer(8);
    DWCUtil_SetState((u32)DWCUtilEditAddr_CloseKeypad);
}

void DWCUtilEditAddr_CloseKeypad(void) {
    s32 t0 = DWCUtilFade_IsActive(1);
    if (t0 == 0) {
        DWCUtilKeypad_Close();
        DWCUtilSound_PlaySe(0x15);
        DWCUtil_SetState((u32)DWCUtilEditAddr_WaitKeypadClosed);
    }
}

void DWCUtilEditAddr_WaitKeypadClosed(void) {
    s32 t0 = DWCUtilKeypad_IsOpen();
    if (t0 == 0) {
        s32 t1 = *(u8 *)((u8 *)*(u32 *)((u8 *)&sWork_util_edit_addr) + 0x15);
        if (t1 == 0) {
            DWCUtil_SetState((u32)DWCUtilEditAddr_Exit);
            return;
        }
        if (t1 == 2) {
            DWCUtilMessageBox_Open(6, 3, 1, -1, 0);
            DWCUtil_SetState((u32)DWCUtilEditAddr_WaitMessageResult);
            return;
        }
        DWCUtilMessageBox_Open(0x47, 2, 1, -1, 0);
        DWCUtil_SetState((u32)DWCUtilEditAddr_WaitConfirmResult);
    }
}

#pragma thumb reset

