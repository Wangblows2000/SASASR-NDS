// bss: 0x02120390-0x02120394
#include <nitro/types.h>
#include "libs/DWC/util/util_obj.h"
#include "libs/DWC/util/util_heap.h"
#include "libs/DWC/util/util_list.h"
#include "libs/DWC/util/util_stack.h"

#pragma thumb on

DWCUtilObjAllocator *sAllocators_util_obj = 0;

void DWCUtilObj_Shutdown(void) {
    s32 i;
    for (i = 0; i < 2; i++) {
        DWCUtilList_Destroy((void *)(u32)sAllocators_util_obj[i].list);
        DWCUtilStack_Destroy((void *)(u32)sAllocators_util_obj[i].freeNodes);
    }
    DWCUtilHeap_FreeAndClear((u8 *)&sAllocators_util_obj);
}

#pragma thumb reset
