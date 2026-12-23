// bss: 0x0212035c-0x02120360
#include <nitro/types.h>
#include "libs/DWC/util/util_scroll_bar.h"
#include "libs/DWC/util/util_heap.h"
#include "libs/DWC/util/util_obj.h"
#include "libs/DWC/util/util_task.h"

#define sScrollBar_util_scroll_bar data_0212035c_ext

#undef sScrollBar_util_scroll_bar

#pragma thumb on

DWCUtilScrollBar *sScrollBar_util_scroll_bar = 0;

void DWCUtilScrollBar_Destroy(void) {
    ((void (*)(s32, u32))DWCUtilTask_Delete)(0, (u32)sScrollBar_util_scroll_bar->task);
    DWCUtilObj_Destroy((DWCUtilObj *)(u32)sScrollBar_util_scroll_bar->knob);
    DWCUtilHeap_FreeAndClear((u8 *)&sScrollBar_util_scroll_bar);
}

#pragma thumb reset
