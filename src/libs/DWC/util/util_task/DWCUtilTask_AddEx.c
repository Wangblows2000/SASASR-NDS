#include <nitro/types.h>
#include <w31/lay.h>

#pragma thumb on

UnkNode_0208e2fc *DWCUtilStack_Pop(u32);
s32 OS_DisableIrqMask(s32);
void OS_EnableIrqMask(s32);
void DWCUtilList_InsertBefore(UnkNode_0208e2fc *, UnkNode_0208e2fc *);
extern UnkStruct_02120404 *sLists_util_task;

UnkNode_0208e2fc *DWCUtilTask_AddEx(s32 idx, void *fn, u32 arg, u8 prio, u8 flag) {
    UnkNode_0208e2fc *p;
    s32 s;
    UnkNode_0208e2fc *n;
    p = DWCUtilStack_Pop(sLists_util_task[idx].unk0);
    p->fn = fn;
    p->arg = arg;
    p->prio = prio;
    p->unk11 = flag;
    s = OS_DisableIrqMask(1);
    n = sLists_util_task[idx].head;
    for (;;) {
        if (prio < n->prio) {
            DWCUtilList_InsertBefore(n, p);
            break;
        }
        n = n->next;
    }
    OS_EnableIrqMask(s);
    return p;
}

#pragma thumb reset
