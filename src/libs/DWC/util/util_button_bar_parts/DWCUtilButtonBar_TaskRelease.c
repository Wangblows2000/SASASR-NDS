#include <nitro/types.h>
#include "libs/DWC/util/util_button_bar.h"
#include "libs/DWC/util/util_cell.h"
#include "libs/DWC/util/util_obj.h"
#include "libs/DWC/util/util_task.h"

#pragma thumb on

void DWCUtilButtonBar_TaskRelease(void *task) {
    sWork_util_button_bar->timer++;
    if (sWork_util_button_bar->timer >= 0x10) {
        int n = kDWCUtilButtonCounts[sWork_util_button_bar->kind];
        int i;
        for (i = 0; i < n; i++) {
            int c = kDWCUtilButtonCells[sWork_util_button_bar->kind][i];
            DWCUtilCell_CopyToOam(0, c, (u8 *)DWCUtilObj_GetOam(sWork_util_button_bar->buttons[i], 0));
            DWCUtilObj_SetPriority(sWork_util_button_bar->buttons[i], -1, 1);
        }
        DWCUtilButtonBar_SetY(0xa8);
        sWork_util_button_bar->timer = 0;
        sWork_util_button_bar->pressed = -1;
        if (sWork_util_button_bar->releaseTask != NULL) {
            sWork_util_button_bar->releaseTask = NULL;
            DWCUtilTask_DeleteLater(0, (s32)task);
        }
    }
}

#pragma thumb reset
