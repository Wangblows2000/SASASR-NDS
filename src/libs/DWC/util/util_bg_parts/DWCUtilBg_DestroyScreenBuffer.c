// bss: 0x02120350-0x02120354
#include <nitro/types.h>
#include "libs/DWC/util/util_bg.h"
#include "libs/DWC/util/util_heap.h"
#include "libs/DWC/util/util_task.h"

#pragma thumb on

u32 *sWork_util_bg = 0;

void DWCUtilBg_DestroyScreenBuffer(void) {
    ((void (*)(s32, u32))DWCUtilTask_Delete)(1, *sWork_util_bg);
    DWCUtilHeap_FreeAndClear((u8 *)&sWork_util_bg);
}

#pragma thumb reset
