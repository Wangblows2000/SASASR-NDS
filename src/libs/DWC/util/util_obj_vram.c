#include <nitro/types.h>
#include "libs/DWC/util/util_obj_vram.h"
#include "libs/DWC/util/util_heap.h"
#include "libs/DWC/util/util_list.h"
#include "libs/DWC/util/util_stack.h"
#include "libs/NitroSDK/os/os_interrupt.h"
#include "libs/NitroSDK/os/os_terminate_proc.h"

/* block allocator pair at sAllocators_util_obj_vram (2 x 0x1a0) */

#pragma thumb on

void DWCUtilObjVram_Init(void) {
    s32 i;
    sAllocators_util_obj_vram = ((void * (*)(u32, u32))DWCUtilHeap_Alloc)(0x340, 4);
    for (i = 0; i < 2; i++) {
        sAllocators_util_obj_vram[i].freeNodes = DWCUtilStack_CreateFilled(0x20, (u32)((u8 *)&sAllocators_util_obj_vram[i].nodes), 0xc);
        sAllocators_util_obj_vram[i].list = ((void * (*)(void))DWCUtilList_Create)();
        sAllocators_util_obj_vram[i].first.position = 0x300;
        sAllocators_util_obj_vram[i].last.position = 0x400;
        ((void (*)(void *, DWCUtilObjVramNode *))DWCUtilList_Prepend)(sAllocators_util_obj_vram[i].list, &sAllocators_util_obj_vram[i].first);
        ((void (*)(void *, DWCUtilObjVramNode *))DWCUtilList_Append)(sAllocators_util_obj_vram[i].list, &sAllocators_util_obj_vram[i].last);
    }
}

#pragma thumb reset

/* block allocator pair at sAllocators_util_obj_vram (2 x 0x1a0) */

#pragma thumb on

#define EX(i) (*(DWCUtilObjVramAllocator *)((u8 *)sAllocators_util_obj_vram + (i) * sizeof(DWCUtilObjVramAllocator)))

DWCUtilObjVramNode *DWCUtilObjVram_Alloc(s32 idx, s32 size, u8 fromHead, u32 *out) {
    DWCUtilObjVramNode *node;
    DWCUtilObjVramNode *p;
    DWCUtilObjVramNode *q;
    s32 pos;
    s32 n;
    s32 irq;

    node = (DWCUtilObjVramNode *)DWCUtilStack_Pop(EX(idx).freeNodes);
    n = (s32)((size + 3) & ~3) >> 2;
    node->length = n;
    irq = OS_DisableIrqMask(1);
    if (fromHead) {
        for (p = &EX(idx).first; p != &EX(idx).last; p = q) {
            q = p->next;
            pos = p->position + p->length;
            if (pos + n <= q->position) {
                node->position = pos;
                DWCUtilList_InsertBefore((u8 *)q, (u8 *)node);
                break;
            }
        }
        if (p == &EX(idx).last) {
            OS_Terminate();
        }
    } else {
        for (p = &EX(idx).last; p != &EX(idx).first; p = q) {
            q = p->prev;
            pos = p->position - n;
            if (pos >= q->position + q->length) {
                node->position = pos;
                DWCUtilList_InsertBefore((u8 *)p, (u8 *)node);
                break;
            }
        }
        if (p == &EX(idx).first) {
            OS_Terminate();
        }
    }
    *out = node->position;
    OS_EnableIrqMask(irq);
    return node;
}

void DWCUtilObjVram_Free(void *o) {
    s32 idx = 0;
    DWCUtilList_Remove(o);
    if ((u8 *)o >= (u8 *)&sAllocators_util_obj_vram[1]) {
        idx = 1;
    }
    DWCUtilStack_Push((u8 *)sAllocators_util_obj_vram[idx].freeNodes, (s32)o);
}

#pragma thumb reset

