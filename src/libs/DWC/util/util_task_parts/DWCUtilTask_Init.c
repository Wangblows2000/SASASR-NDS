#include <nitro/types.h>
#include "libs/DWC/util/util_task.h"
#include "libs/DWC/util/util_heap.h"
#include "libs/DWC/util/util_list.h"
#include "libs/DWC/util/util_stack.h"

#pragma thumb on

void DWCUtilTask_Init(void) {
    s32 i;
    sLists_util_task = ((void * (*)(u32, u32))DWCUtilHeap_Alloc)(0x80, 4);
    for (i = 0; i < 2; i++) {
        s32 n = kTaskCounts_util_task[i];
        sLists_util_task[i].capacity = n;
        sLists_util_task[i].tasks = ((void * (*)(u32, u32))DWCUtilHeap_Alloc)(n * 0x14, 4);
        sLists_util_task[i].freeTasks = (DWCUtilStack *)DWCUtilStack_CreateFilled(n, (u32)sLists_util_task[i].tasks, 0x14);
        sLists_util_task[i].deletedTasks = (DWCUtilStack *)((u32 (*)(s32))DWCUtilStack_Create)(n);
        sLists_util_task[i].list = (DWCUtilList *)((u32 (*)(void))DWCUtilList_Create)();
        sLists_util_task[i].first.priority = 0;
        sLists_util_task[i].last.priority = 0xff;
        ((void (*)(u32, void *))DWCUtilList_Prepend)((u32)sLists_util_task[i].list, &sLists_util_task[i].first.prev);
        ((void (*)(u32, void *))DWCUtilList_Append)((u32)sLists_util_task[i].list, &sLists_util_task[i].last.prev);
        sLists_util_task[i].isEnabled = 1;
    }
}

#pragma thumb reset
