#include <nitro/types.h>
#include <w29/obj378.h>

#pragma thumb on

void DWCUtilObj_GetPosition(u32 h, s32 a, s32 *y, s32 *x);
void DWCUtilMessageBox_SetY(s32 x);
void DWCUtilTask_SetFunction(void *task, void (*fn)(void *));
void DWCUtilMessageBox_UndimTask(void *task);
void DWCUtilMessageBox_DestroyTask(void *task);

void DWCUtilMessageBox_SlideOutTask(void *task) {
    s32 y;
    s32 x;
    DWCUtilObj_GetPosition(sWork_util_message_box->f0, 0, &y, &x);
    x += 12;
    DWCUtilMessageBox_SetY(x);
    if (x >= 0xc0) {
        if (sWork_util_message_box->f1e) {
            DWCUtilTask_SetFunction(task, DWCUtilMessageBox_UndimTask);
        } else {
            DWCUtilTask_SetFunction(task, DWCUtilMessageBox_DestroyTask);
        }
    }
}

#pragma thumb reset
