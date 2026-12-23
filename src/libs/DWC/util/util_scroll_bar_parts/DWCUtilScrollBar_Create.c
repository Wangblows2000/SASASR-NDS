#include <nitro/types.h>
#include "libs/DWC/util/util_scroll_bar.h"
#include "libs/DWC/util/util_cell.h"
#include "libs/DWC/util/util_heap.h"
#include "libs/DWC/util/util_obj.h"
#include "libs/DWC/util/util_rect.h"
#include "libs/DWC/util/util_task.h"

#pragma thumb on

void DWCUtilScrollBar_Create(u8 a, u8 b, void *c, s32 d, s32 e) {
    sScrollBar_util_scroll_bar = ((void * (*)(u32, u32))DWCUtilHeap_Alloc)(0x20, 4);
    sScrollBar_util_scroll_bar->kind = a;
    sScrollBar_util_scroll_bar->length = b;
    sScrollBar_util_scroll_bar->position = e;
    DWCUtilRect_SetPoint((s32)c, d, (u8 *)&sScrollBar_util_scroll_bar->x);
    sScrollBar_util_scroll_bar->knob = (void *)DWCUtilCell_CreateObj(0, kKnobCells_util_scroll_bar[a], 1);
    DWCUtilObj_SetPosition((DWCUtilObj *)(u32)sScrollBar_util_scroll_bar->knob, -1, (s32)c, d + e);
    DWCUtilObj_SetPriority((DWCUtilObj *)(u32)sScrollBar_util_scroll_bar->knob, -1, 1);
    sScrollBar_util_scroll_bar->task = (void *)((u32 (*)(s32, void (*)(void), s32, s32))DWCUtilTask_Add)(0, DWCUtilScrollBar_Update, 0, 0x80);
}

#pragma thumb reset
