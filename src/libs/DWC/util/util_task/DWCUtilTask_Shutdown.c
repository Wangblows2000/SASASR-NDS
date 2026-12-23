// bss: 0x02120404-0x02120408
#include <nitro/types.h>
#include <w31/lay.h>

#pragma thumb on

void DWCUtilList_Destroy(u32);
void DWCUtilStack_Destroy(u32);
void DWCUtilHeap_FreeAndClear(void *);
UnkStruct_02120404 *sLists_util_task = 0;

void DWCUtilTask_Shutdown(void) {
    s32 i;
    for (i = 0; i < 2; i++) {
        DWCUtilList_Destroy(sLists_util_task[i].unk8);
        DWCUtilStack_Destroy(sLists_util_task[i].unk0);
    }
    DWCUtilHeap_FreeAndClear(&sLists_util_task);
}

#pragma thumb reset
