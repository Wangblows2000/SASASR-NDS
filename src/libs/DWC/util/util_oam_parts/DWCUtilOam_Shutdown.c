// bss: 0x021203c8-0x021203cc
#include <nitro/types.h>
#include "libs/DWC/util/util_oam.h"
#include "libs/DWC/util/util_heap.h"
#include "libs/DWC/util/util_task.h"

#pragma thumb on

DWCUtilOamWork *sWork_util_oam = 0;

void DWCUtilOam_Shutdown(void) {
    ((void (*)(s32, void *))DWCUtilTask_Delete)(1, sWork_util_oam->uploadTask);
    DWCUtilHeap_FreeAndClear((u8 *)&sWork_util_oam);
}

#pragma thumb reset
