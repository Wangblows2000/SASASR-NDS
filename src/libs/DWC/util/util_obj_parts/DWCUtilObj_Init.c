#include <nitro/types.h>
#include "libs/DWC/util/util_obj.h"
#include "libs/DWC/util/util_heap.h"
#include "libs/DWC/util/util_list.h"
#include "libs/DWC/util/util_oam.h"
#include "libs/DWC/util/util_stack.h"
#include "libs/NitroSystem/g2d/types.h"

/* block allocator pair at sAllocators_util_obj (2 x 0x228) */

#pragma thumb on

void DWCUtilObj_Init(void) {
    s32 i;
    sAllocators_util_obj = ((void * (*)(u32, u32))DWCUtilHeap_Alloc)(0x450, 4);
    for (i = 0; i < 2; i++) {
        sAllocators_util_obj[i].freeNodes = DWCUtilStack_CreateFilled(0x20, (u32)((u8 *)&sAllocators_util_obj[i].nodes), 0x10);
        sAllocators_util_obj[i].list = ((void * (*)(void))DWCUtilList_Create)();
        sAllocators_util_obj[i].first.oam = (GXOamAttr *)DWCUtilOam_GetEntry(i, 0x40);
        sAllocators_util_obj[i].last.oam = (GXOamAttr *)(DWCUtilOam_GetEntry(i, 0x7f) + 8);
        ((void (*)(void *, DWCUtilObj *))DWCUtilList_Prepend)(sAllocators_util_obj[i].list, &sAllocators_util_obj[i].first);
        ((void (*)(void *, DWCUtilObj *))DWCUtilList_Append)(sAllocators_util_obj[i].list, &sAllocators_util_obj[i].last);
    }
}

#pragma thumb reset
