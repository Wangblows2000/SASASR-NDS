#include <nitro/types.h>
#include "w63/blk2.h"

#pragma thumb on

void *DWCUtilHeap_Alloc(u32 size, u32 align);
void *DWCUtilStack_CreateFilled(u32 a, void *p, u32 b);
void *DWCUtilList_Create(void);
void DWCUtilList_Prepend(void *l, UnkNode_021203cc *n);
void DWCUtilList_Append(void *l, UnkNode_021203cc *n);

void DWCUtilObjVram_Init(void) {
    s32 i;
    sAllocators_util_obj_vram = DWCUtilHeap_Alloc(0x340, 4);
    for (i = 0; i < 2; i++) {
        sAllocators_util_obj_vram[i].f19c = DWCUtilStack_CreateFilled(0x20, sAllocators_util_obj_vram[i].heap, 0xc);
        sAllocators_util_obj_vram[i].f198 = DWCUtilList_Create();
        sAllocators_util_obj_vram[i].head.pos = 0x300;
        sAllocators_util_obj_vram[i].tail.pos = 0x400;
        DWCUtilList_Prepend(sAllocators_util_obj_vram[i].f198, &sAllocators_util_obj_vram[i].head);
        DWCUtilList_Append(sAllocators_util_obj_vram[i].f198, &sAllocators_util_obj_vram[i].tail);
    }
}

#pragma thumb reset
