#include <nitro/types.h>
#include <w31/lay.h>

#pragma thumb on

void *DWCUtilStack_Pop(u32);
void DWCUtilTask_DeleteNow(s32, void *);
extern UnkStruct_02120404 *sLists_util_task;

void DWCUtilTask_Run(s32 idx) {
    UnkNode_0208e2fc *node;
    s32 i;
    if (sLists_util_task[idx].unk38) {
        for (node = sLists_util_task[idx].head; node != (UnkNode_0208e2fc *)&sLists_util_task[idx].unk20; node = node->next) {
            node->fn(node, node->arg);
        }
        for (i = 0; i < sLists_util_task[idx].unk34; i++) {
            void *p = DWCUtilStack_Pop(sLists_util_task[idx].unk4);
            if (p == 0) {
                return;
            }
            DWCUtilTask_DeleteNow(idx, p);
        }
    }
}

#pragma thumb reset
