#include <nitro/types.h>
#include "libs/DWC/util/util_message_box.h"
#include "libs/DWC/util/util_cell.h"
#include "libs/DWC/util/util_gx.h"
#include "libs/DWC/util/util_input.h"
#include "libs/DWC/util/util_obj.h"
#include "libs/DWC/util/util_rect.h"
#include "libs/DWC/util/util_scroll_bar.h"
#include "libs/DWC/util/util_task.h"
#include "libs/NitroSDK/gx/gx_g2.h"

typedef struct UnkRect_0208a254 UnkRect_0208a254;

struct UnkRect_0208a254 {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
};

#pragma thumb on

void DWCUtilMessageBox_Close(void) {
    DWCUtilTask_DeleteLater(0, *(u32 *)((u8 *)*(u32 *)((u8 *)&sWork_util_message_box) + 0x14));
    s32 t0 = ((s32 (*)())DWCUtilTask_Add)(1, (u32)DWCUtilMessageBox_CloseDelayTask, 0, 0x78);
    *(u32 *)((u8 *)*(u32 *)((u8 *)&sWork_util_message_box) + 0x14) = t0;
}

s32 DWCUtilMessageBox_GetResult(void) {
    return *(s8 *)((u8 *)*(u32 *)((u8 *)&sWork_util_message_box) + 0x1b);
}

s32 DWCUtilMessageBox_IsOpen(void) {
    if (*(u32 *)((u8 *)&sWork_util_message_box) != 0) {
        return 1;
    }
    return 0;
}

void DWCUtilMessageBox_DimTask(s32 p0) {
    *(u8 *)((u8 *)*(u32 *)((u8 *)&sWork_util_message_box) + 0x1a) = (*(s8 *)((u8 *)*(u32 *)((u8 *)&sWork_util_message_box) + 0x1a) - 0x1);
    G2x_ChangeBlendBrightness_((u8 *)0x4000050, *(s8 *)((u8 *)*(u32 *)((u8 *)&sWork_util_message_box) + 0x1a));
    if (*(s8 *)((u8 *)*(u32 *)((u8 *)&sWork_util_message_box) + 0x1a) <= -12) {
        DWCUtilTask_SetFunction((u8 *)p0, (u32)DWCUtilMessageBox_SlideInTask);
    }
}

void DWCUtilMessageBox_SlideInTask(void *task) {
    s32 y;
    s32 x;
    u16 lim;
    DWCUtilObj_GetPosition((u8 *)sWork_util_message_box->f0, 0, (u8 *)&y, (u8 *)&x);
    x -= 12;
    lim = data_020fde6c[sWork_util_message_box->f1c].a;
    if (x > lim) {
        DWCUtilMessageBox_SetY(x);
        return;
    }
    DWCUtilMessageBox_SetY(lim);
    if (sWork_util_message_box->f1c == 5) {
        sWork_util_message_box->f14 = ((u32 (*)(s32, void (*)(void *), s32, s32))DWCUtilTask_Add)(0, DWCUtilMessageBox_AutoCloseTask, 0, 0x78);
    } else {
        sWork_util_message_box->f14 = ((u32 (*)(s32, void (*)(void *), s32, s32))DWCUtilTask_Add)(0, ((void (*)(void *))DWCUtilMessageBox_InputTask), 0, 0x78);
    }
    DWCUtilTask_DeleteLater(1, (s32)task);
}

void DWCUtilMessageBox_InputTask(void) {
    s32 k;
    s32 i;
    Rect16 r;

    for (k = 0; k < kButtonCounts_util_message_box[sWork_util_message_box->f1c]; k++) {
        DWCUtilRect_SetPosSize((u8 *)&kButtonPositions_util_message_box[sWork_util_message_box->f1c][kButtonSlots_util_message_box[sWork_util_message_box->f1c][k]],
                      (u8 *)&kButtonSizes_util_message_box[sWork_util_message_box->f1c], (u8 *)&r);
        if (DWCUtilInput_IsTouchPressed((u8 *)&r)) {
            sWork_util_message_box->f1b = k;
            break;
        }
    }
    if (DWCUtilInput_IsKeyPressed(1)) {
        sWork_util_message_box->f1b = kKeyResults_util_message_box[sWork_util_message_box->f1c][0];
    }
    if (DWCUtilInput_IsKeyPressed(2)) {
        sWork_util_message_box->f1b = data_020fde2b[sWork_util_message_box->f1c][0];
    }
    for (i = 0; i < kButtonCounts_util_message_box[sWork_util_message_box->f1c]; i++) {
        if (i == sWork_util_message_box->f1b) {
            ((void (*)(void))DWCUtilMessageBox_HighlightButton)();
            return;
        }
    }
    sWork_util_message_box->f1b = -1;
}

void DWCUtilMessageBox_AutoCloseTask(void *task) {
    sWork_util_message_box->f1b = -1;
    sWork_util_message_box->f18++;
    if (sWork_util_message_box->f18 >= 0x78) {
        DWCUtilTask_DeleteLater(0, (s32)task);
        sWork_util_message_box->f14 = ((u32 (*)(s32, void (*)(void *), s32, s32))DWCUtilTask_Add)(1, ((void (*)(void *))DWCUtilMessageBox_CloseDelayTask), 0, 0x78);
    }
}

void DWCUtilMessageBox_SetY(s32 y) {
    s32 k;
    UnkPos_0208a254 *pos;
    s32 v;
    s32 a;
    UnkRect_0208a254 r;

    DWCUtilObj_SetPosition((DWCUtilObj *)sWork_util_message_box->f0, -1, kBoxPositions_util_message_box[sWork_util_message_box->f1c].x, y);
    DWCUtilObj_SetPosition((DWCUtilObj *)sWork_util_message_box->f4, -1, kBoxPositions_util_message_box[sWork_util_message_box->f1c].x + 8, y + 8);
    DWCUtilMessageBox_ClipObject(sWork_util_message_box->f0, y);
    DWCUtilMessageBox_ClipObject(sWork_util_message_box->f4, y);
    for (k = 0; k < kButtonCounts_util_message_box[sWork_util_message_box->f1c]; k++) {
        pos = (UnkPos_0208a254 *)&kButtonPositions_util_message_box[sWork_util_message_box->f1c][kButtonSlots_util_message_box[sWork_util_message_box->f1c][k]];
        DWCUtilObj_SetPosition((DWCUtilObj *)sWork_util_message_box->f8[k], -1, pos->x, y + pos->y - kBoxPositions_util_message_box[sWork_util_message_box->f1c].y);
        DWCUtilMessageBox_ClipObject(sWork_util_message_box->f8[k], y);
    }
    v = (u8)y;
    if (v >= 0xc0) {
        a = 0;
        v = 0;
    } else {
        a = v + data_020fde84[sWork_util_message_box->f1c].v;
    }
    if (a > 0xc0) {
        a = 0xc0;
    }
    ((void (*)(s32, s32, s32, s32, UnkRect_0208a254 *))DWCUtilRect_Set)(kBoxPositions_util_message_box[sWork_util_message_box->f1c].x, v,
                  kBoxPositions_util_message_box[sWork_util_message_box->f1c].x + kBoxSizes_util_message_box[sWork_util_message_box->f1c].v, a, &r);
    DWCUtilGx_SetWindowRect(0, 0, (u16 *)&r);
}

void DWCUtilMessageBox_ClipObject(u32 h, s32 lim) {
    s32 y;
    s32 x;
    s32 n = DWCUtilObj_GetOamCount((u8 *)h);
    s32 i;
    s32 v;
    for (i = 0; i < n; i++) {
        DWCUtilObj_GetPosition((u8 *)h, i, (u8 *)&y, (u8 *)&x);
        if (x >= lim && x < 0xc0) {
            v = 0;
        } else {
            v = 0x200;
        }
        DWCUtilObj_SetEffect((DWCUtilObj *)h, i, v, 0);
    }
}

void DWCUtilMessageBox_HighlightButton(s32 i) {
    s32 k;
    DWCUtilCell_CopyToOam(0, kButtonCells_util_message_box[sWork_util_message_box->f1c][i] + 1, (u8 *)DWCUtilObj_GetOam((u8 *)sWork_util_message_box->f8[i], 0));
    k = kButtonSlots_util_message_box[sWork_util_message_box->f1c][i];
    DWCUtilObj_SetPosition((DWCUtilObj *)sWork_util_message_box->f8[i], -1, kButtonPositions_util_message_box[sWork_util_message_box->f1c][k].v,
                  data_020fde9c[sWork_util_message_box->f1c][k].v);
    DWCUtilObj_SetPriority((DWCUtilObj *)sWork_util_message_box->f8[i], -1, 0);
}

void DWCUtilMessageBox_CloseDelayTask(s32 p0) {
    s32 t0 = *(u32 *)((u8 *)&sWork_util_message_box);
    s32 t1 = (*(u8 *)((u8 *)*(u32 *)((u8 *)&sWork_util_message_box) + 0x1d) + 0x1);
    *(u8 *)((u8 *)t0 + 0x1d) = t1;
    if ((u32)*(u8 *)((u8 *)*(u32 *)((u8 *)&sWork_util_message_box) + 0x1d) >= (u32)8) {
        ((s32 (*)())DWCUtilTask_SetFunction)(p0, (u32)DWCUtilMessageBox_SlideOutTask, t1, t0);
    }
}

void DWCUtilMessageBox_SlideOutTask(void *task) {
    s32 y;
    s32 x;
    DWCUtilObj_GetPosition((u8 *)sWork_util_message_box->f0, 0, (u8 *)&y, (u8 *)&x);
    x += 12;
    DWCUtilMessageBox_SetY(x);
    if (x >= 0xc0) {
        if (sWork_util_message_box->f1e) {
            DWCUtilTask_SetFunction(task, (s32)DWCUtilMessageBox_UndimTask);
        } else {
            DWCUtilTask_SetFunction(task, (s32)DWCUtilMessageBox_DestroyTask);
        }
    }
}

void DWCUtilMessageBox_UndimTask(s32 p0) {
    *(u8 *)((u8 *)*(u32 *)((u8 *)&sWork_util_message_box) + 0x1a) = (*(s8 *)((u8 *)*(u32 *)((u8 *)&sWork_util_message_box) + 0x1a) + 0x1);
    G2x_ChangeBlendBrightness_((u8 *)0x4000050, *(s8 *)((u8 *)*(u32 *)((u8 *)&sWork_util_message_box) + 0x1a));
    if (*(s8 *)((u8 *)*(u32 *)((u8 *)&sWork_util_message_box) + 0x1a) >= 0) {
        DWCUtilTask_SetFunction((u8 *)p0, (u32)DWCUtilMessageBox_DestroyTask);
    }
}

#pragma thumb reset

