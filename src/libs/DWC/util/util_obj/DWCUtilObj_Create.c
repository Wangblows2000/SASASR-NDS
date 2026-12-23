#include <nitro/types.h>
#include "w63/blk.h"

#pragma thumb on

UnkNode_02120390 *DWCUtilStack_Pop(void *h);
s32 OS_DisableIrqMask(s32 v);
void OS_EnableIrqMask(s32 v);
void DWCUtilList_InsertBefore(UnkNode_02120390 *at, UnkNode_02120390 *n);
void OS_Terminate(void);

#define EX(i) (*(UnkEntry_02120390 *)((u8 *)sAllocators_util_obj + (i) * sizeof(UnkEntry_02120390)))

void DWCUtilObj_Create(s32 idx, u32 n, BOOL fromHead) {
    UnkNode_02120390 *node;
    UnkNode_02120390 *p;
    UnkNode_02120390 *q;
    u32 addr;
    s32 irq;

    node = DWCUtilStack_Pop(EX(idx).f224);
    irq = OS_DisableIrqMask(1);
    if (fromHead) {
        for (p = &EX(idx).head; p != &EX(idx).tail; p = q) {
            q = p->next;
            addr = p->addr + p->n * 8;
            if (addr + n * 8 <= q->addr) {
                node->addr = addr;
                DWCUtilList_InsertBefore(q, node);
                break;
            }
        }
        if (p == &EX(idx).tail) {
            OS_Terminate();
        }
    } else {
        for (p = &EX(idx).tail; p != &EX(idx).head; p = q) {
            q = p->prev;
            addr = p->addr - n * 8;
            if (addr >= q->addr + q->n * 8) {
                node->addr = addr;
                DWCUtilList_InsertBefore(p, node);
                break;
            }
        }
        if (p == &EX(idx).head) {
            OS_Terminate();
        }
    }
    OS_EnableIrqMask(irq);
    node->n = n;
}

#pragma thumb reset
