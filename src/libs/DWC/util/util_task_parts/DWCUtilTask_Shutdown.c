// bss: 0x02120404-0x02120408
#include <nitro/types.h>
#include "libs/DWC/util/util_task.h"
#include "libs/DWC/util/util_heap.h"
#include "libs/DWC/util/util_list.h"
#include "libs/DWC/util/util_stack.h"

#pragma thumb on

DWCUtilTaskList *sLists_util_task = 0;

void DWCUtilTask_Shutdown(void) {
    s32 i;
    for (i = 0; i < 2; i++) {
        DWCUtilList_Destroy((void *)(u32)sLists_util_task[i].list);
        DWCUtilStack_Destroy((void *)(u32)sLists_util_task[i].freeTasks);
    }
    DWCUtilHeap_FreeAndClear((u8 *)&sLists_util_task);
}

#pragma thumb reset
