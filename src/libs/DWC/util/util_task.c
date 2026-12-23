#include <nitro/types.h>
#include "libs/DWC/util/util_task.h"
#include "libs/DWC/util/util_heap.h"
#include "libs/DWC/util/util_list.h"
#include "libs/DWC/util/util_stack.h"
#include "libs/NitroSDK/os/os_interrupt.h"

typedef struct UnkNode_0208e2fc UnkNode_0208e2fc;

struct UnkNode_0208e2fc {
    u32 unk0;
    struct UnkNode_0208e2fc *next; /* 0x04 */
    void (*fn)(struct UnkNode_0208e2fc *, u32); /* 0x08 */
    u32 arg; /* 0x0c */
    u8 prio; /* 0x10 */
    u8 unk11; /* 0x11 */
};

#pragma thumb on

void DWCUtilTask_Run(s32 idx) {
    UnkNode_0208e2fc *node;
    s32 i;
    if (sLists_util_task[idx].isEnabled) {
        for (node = (UnkNode_0208e2fc *)sLists_util_task[idx].first.next; node != (UnkNode_0208e2fc *)&sLists_util_task[idx].last.prev; node = node->next) {
            node->fn(node, node->arg);
        }
        for (i = 0; i < sLists_util_task[idx].capacity; i++) {
            void *p = (void *)DWCUtilStack_Pop((DWCUtilStack *)(u32)sLists_util_task[idx].deletedTasks);
            if (p == 0) {
                return;
            }
            DWCUtilTask_DeleteNow(idx, p);
        }
    }
}

void DWCUtilTask_Add(s32 p0, s32 p1, s32 p2, s32 p3) {
    ((s32 (*)())DWCUtilTask_AddEx)(p0, p1, p2, p3, 0);
}

DWCUtilTask *DWCUtilTask_AddEx(s32 idx, void *fn, u32 arg, u8 prio, u8 flag) {
    DWCUtilTask *p;
    s32 s;
    DWCUtilTask *n;
    p = (DWCUtilTask *)DWCUtilStack_Pop((DWCUtilStack *)(u32)sLists_util_task[idx].freeTasks);
    p->func = fn;
    p->arg = (void *)arg;
    p->priority = prio;
    p->isArgOwned = flag;
    s = OS_DisableIrqMask(1);
    n = sLists_util_task[idx].first.next;
    for (;;) {
        if (prio < n->priority) {
            DWCUtilList_InsertBefore((u8 *)n, (u8 *)p);
            break;
        }
        n = n->next;
    }
    OS_EnableIrqMask(s);
    return p;
}

void DWCUtilTask_SetFunction(u8 *p0, s32 p1) {
    *(u32 *)((u8 *)p0 + 0x8) = p1;
}

void DWCUtilTask_DeleteLater(s32 p0, s32 p1) {
    ((s32 (*)())DWCUtilStack_Push)(*(u32 *)((u8 *)(*(u32 *)((u8 *)&sLists_util_task) + ((s32)p0 << 6)) + 0x4), p1, *(u32 *)((u8 *)&sLists_util_task));
}

void DWCUtilTask_Delete(void) {
    ((s32 (*)())DWCUtilTask_DeleteNow)();
}

void DWCUtilTask_DeleteNow(s32 p0, u8 *p1) {
    if (*(u8 *)((u8 *)p1 + 0x11) != 0) {
        DWCUtilHeap_FreeAndClear(((u8 *)p1 + 0xc));
    }
    DWCUtilList_Remove(p1);
    DWCUtilStack_Push((u8 *)*(u32 *)((u8 *)*(u32 *)((u8 *)&sLists_util_task) + ((s32)p0 << 6)), (s32)p1);
}

void DWCUtilTask_SetEnabled(s32 p0, s32 p1) {
    *(u8 *)((*(u32 *)((u8 *)&sLists_util_task) + ((s32)p0 << 6)) + 0x38) = p1;
}

#pragma thumb reset

