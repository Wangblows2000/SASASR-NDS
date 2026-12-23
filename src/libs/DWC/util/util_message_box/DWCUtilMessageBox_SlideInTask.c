#include <nitro/types.h>
#include <w29/obj378.h>

#pragma thumb on

typedef struct {
    u16 a;
    u16 b;
} UnkPair2_w29;

extern UnkPair2_w29 data_020fde6c[];
void DWCUtilObj_GetPosition(u32 h, s32 a, s32 *y, s32 *x);
void DWCUtilMessageBox_SetY(s32 x);
u32 DWCUtilTask_Add(s32 a, void (*cb)(void *), s32 b, s32 c);
void DWCUtilTask_DeleteLater(s32 a, void *task);
void DWCUtilMessageBox_AutoCloseTask(void *task);
void DWCUtilMessageBox_InputTask(void *task);

void DWCUtilMessageBox_SlideInTask(void *task) {
    s32 y;
    s32 x;
    u16 lim;
    DWCUtilObj_GetPosition(sWork_util_message_box->f0, 0, &y, &x);
    x -= 12;
    lim = data_020fde6c[sWork_util_message_box->f1c].a;
    if (x > lim) {
        DWCUtilMessageBox_SetY(x);
        return;
    }
    DWCUtilMessageBox_SetY(lim);
    if (sWork_util_message_box->f1c == 5) {
        sWork_util_message_box->f14 = DWCUtilTask_Add(0, DWCUtilMessageBox_AutoCloseTask, 0, 0x78);
    } else {
        sWork_util_message_box->f14 = DWCUtilTask_Add(0, DWCUtilMessageBox_InputTask, 0, 0x78);
    }
    DWCUtilTask_DeleteLater(1, task);
}

#pragma thumb reset
