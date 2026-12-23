#include <nitro/types.h>
#include "w63/blk.h"

#pragma thumb on

void *DWCUtilHeap_Alloc(u32 size, u32 align);
void *DWCUtilStack_CreateFilled(u32 a, void *p, u32 b);
void *DWCUtilList_Create(void);
u32 DWCUtilOam_GetEntry(s32 i, u32 v);
void DWCUtilList_Prepend(void *l, UnkNode_02120390 *n);
void DWCUtilList_Append(void *l, UnkNode_02120390 *n);

void DWCUtilObj_Init(void) {
    s32 i;
    sAllocators_util_obj = DWCUtilHeap_Alloc(0x450, 4);
    for (i = 0; i < 2; i++) {
        sAllocators_util_obj[i].f224 = DWCUtilStack_CreateFilled(0x20, sAllocators_util_obj[i].heap, 0x10);
        sAllocators_util_obj[i].f220 = DWCUtilList_Create();
        sAllocators_util_obj[i].head.addr = DWCUtilOam_GetEntry(i, 0x40);
        sAllocators_util_obj[i].tail.addr = DWCUtilOam_GetEntry(i, 0x7f) + 8;
        DWCUtilList_Prepend(sAllocators_util_obj[i].f220, &sAllocators_util_obj[i].head);
        DWCUtilList_Append(sAllocators_util_obj[i].f220, &sAllocators_util_obj[i].tail);
    }
}

#pragma thumb reset
