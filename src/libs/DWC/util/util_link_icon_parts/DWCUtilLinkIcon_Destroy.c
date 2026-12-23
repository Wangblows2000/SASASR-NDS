// bss: 0x02120278-0x0212027c
#include <nitro/types.h>
#include "libs/DWC/util/util_link_icon.h"
#include "libs/DWC/util/util_heap.h"
#include "libs/DWC/util/util_oam.h"
#include "libs/DWC/util/util_task.h"

#pragma thumb on

DWCUtilLinkIcon *sWork_util_link_icon = 0;

void DWCUtilLinkIcon_Destroy(void) {
    if (sWork_util_link_icon != NULL) {
        ((void (*)(int, void *))DWCUtilTask_Delete)(0, sWork_util_link_icon->task);
        DWCUtilOam_Free((u32 *)sWork_util_link_icon->oam);
        DWCUtilHeap_FreeAndClear((u8 *)&sWork_util_link_icon);
    }
}

#pragma thumb reset
