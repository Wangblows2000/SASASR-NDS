// bss: 0x02120224-0x02120228
#include <nitro/types.h>
#include "libs/DWC/util/util_icon.h"
#include "libs/DWC/util/util_heap.h"
#include "libs/DWC/util/util_oam.h"
#include "libs/DWC/util/util_task.h"

#pragma thumb on

DWCUtilIcon *sWork_util_icon = 0;

void DWCUtilIcon_Destroy(void) {
    ((void (*)(int, void *))DWCUtilTask_Delete)(1, sWork_util_icon->task);
    DWCUtilOam_Free((u32 *)sWork_util_icon->oam);
    DWCUtilHeap_FreeAndClear((u8 *)&sWork_util_icon);
}

#pragma thumb reset
