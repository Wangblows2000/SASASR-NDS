#include <nitro/types.h>
#include "w63/blk2.h"

#pragma thumb on

UnkNode_021203cc *DWCUtilStack_Pop(void *h);
s32 OS_DisableIrqMask(s32 v);
void OS_EnableIrqMask(s32 v);
void DWCUtilList_InsertBefore(UnkNode_021203cc *at, UnkNode_021203cc *n);
void OS_Terminate(void);

#define EX(i) (*(UnkEntry_021203cc *)((u8 *)sAllocators_util_obj_vram + (i) * sizeof(UnkEntry_021203cc)))

UnkNode_021203cc *DWCUtilObjVram_Alloc(s32 idx, s32 size, u8 fromHead, u32 *out) {
    UnkNode_021203cc *node;
    UnkNode_021203cc *p;
    UnkNode_021203cc *q;
    s32 pos;
    s32 n;
    s32 irq;

    node = DWCUtilStack_Pop(EX(idx).f19c);
    n = (s32)((size + 3) & ~3) >> 2;
    node->len = n;
    irq = OS_DisableIrqMask(1);
    if (fromHead) {
        for (p = &EX(idx).head; p != &EX(idx).tail; p = q) {
            q = p->next;
            pos = p->pos + p->len;
            if (pos + n <= q->pos) {
                node->pos = pos;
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
            pos = p->pos - n;
            if (pos >= q->pos + q->len) {
                node->pos = pos;
                DWCUtilList_InsertBefore(p, node);
                break;
            }
        }
        if (p == &EX(idx).head) {
            OS_Terminate();
        }
    }
    *out = node->pos;
    OS_EnableIrqMask(irq);
    return node;
}

#pragma thumb reset
