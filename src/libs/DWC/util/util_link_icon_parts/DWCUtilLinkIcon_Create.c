#include <nitro/types.h>
#include "libs/DWC/util/util_link_icon.h"
#include "libs/DWC/util/util_cell.h"
#include "libs/DWC/util/util_heap.h"
#include "libs/DWC/util/util_task.h"
#include "libs/NitroSystem/g2d/types.h"

#pragma thumb on

void DWCUtilLinkIcon_Create(int idx) {
    if (sWork_util_link_icon == NULL) {
        sWork_util_link_icon = ((void * (*)(u32, int))DWCUtilHeap_Alloc)(0xc, 4);
        sWork_util_link_icon->kind = idx;
        sWork_util_link_icon->oam = (GXOamAttr *)DWCUtilCell_CreateOam(0, kCells_util_link_icon[idx].x0);
        sWork_util_link_icon->oam->attr01 = (sWork_util_link_icon->oam->attr01 & 0xfe00ff00) | 0x00e50026;
        sWork_util_link_icon->oam->attr2 = (sWork_util_link_icon->oam->attr2 & ~0xc00) | (2 << 10);
        sWork_util_link_icon->task = ((void * (*)(int, void (*)(void *), int, int))DWCUtilTask_Add)(0, DWCUtilLinkIcon_UpdateTask, 0, 0x78);
    }
}

#pragma thumb reset
