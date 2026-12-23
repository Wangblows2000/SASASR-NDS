#include <nitro/types.h>
#include <w29/obj378.h>

#pragma thumb on

void DWCUtilTask_DeleteLater(s32 a, void *task);
u32 DWCUtilTask_Add(s32 a, void (*cb)(void *), s32 b, s32 c);
void DWCUtilMessageBox_CloseDelayTask(void *task);

void DWCUtilMessageBox_AutoCloseTask(void *task) {
    sWork_util_message_box->f1b = -1;
    sWork_util_message_box->f18++;
    if (sWork_util_message_box->f18 >= 0x78) {
        DWCUtilTask_DeleteLater(0, task);
        sWork_util_message_box->f14 = DWCUtilTask_Add(1, DWCUtilMessageBox_CloseDelayTask, 0, 0x78);
    }
}

#pragma thumb reset
