// bss: 0x02120228-0x0212022c
#include <nitro/types.h>
#include "libs/DWC/util/util_button_bar.h"
#include "libs/DWC/util/util_heap.h"
#include "libs/DWC/util/util_obj.h"
#include "libs/DWC/util/util_task.h"

#pragma thumb on

DWCUtilButtonBar *sWork_util_button_bar = 0;

void DWCUtilButtonBar_TaskDestroy(void *task) {
    int i;
    DWCUtilTask_DeleteLater(0, (s32)task);
    if (sWork_util_button_bar->releaseTask != NULL) {
        DWCUtilTask_DeleteLater(0, (s32)sWork_util_button_bar->releaseTask);
    }
    for (i = 0; i < 2; i++) {
        if (sWork_util_button_bar->buttons[i] != NULL) {
            DWCUtilObj_Destroy(sWork_util_button_bar->buttons[i]);
        }
    }
    DWCUtilObj_Destroy(sWork_util_button_bar->background);
    DWCUtilHeap_FreeAndClear((u8 *)&sWork_util_button_bar);
}

#pragma thumb reset
