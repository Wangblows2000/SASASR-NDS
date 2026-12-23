#include <nitro/types.h>
#include "libs/DWC/util/util_icon.h"
#include "libs/DWC/util/util_cell.h"
#include "libs/DWC/util/util_heap.h"
#include "libs/DWC/util/util_task.h"
#include "libs/NitroSystem/g2d/types.h"

#pragma thumb on

static inline void setpal(GXOamAttr *o, int pal) {
    o->attr01 &= ~0xc00;
    o->attr2 = (o->attr2 & ~0xf000) | (pal << 12);
}

void DWCUtilIcon_Create(int idx) {
    sWork_util_icon = ((void * (*)(u32, int))DWCUtilHeap_Alloc)(0xc, 4);
    sWork_util_icon->palette = idx;
    sWork_util_icon->oam = (GXOamAttr *)DWCUtilCell_CreateOam(0, 0x47);
    sWork_util_icon->oam->attr2 = (sWork_util_icon->oam->attr2 & ~0xc00) | (1 << 10);
    setpal(sWork_util_icon->oam, kDWCUtilIconPalettes[idx]);
    sWork_util_icon->oam->attr01 = (sWork_util_icon->oam->attr01 & 0xfe00ff00) | 0x00e6008b;
    sWork_util_icon->task = ((void * (*)(int, void (*)(void *), int, int))DWCUtilTask_Add)(1, DWCUtilIcon_Task, 0, 0x78);
}

#pragma thumb reset
