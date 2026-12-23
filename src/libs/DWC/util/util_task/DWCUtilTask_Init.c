#include <nitro/types.h>
#include <w31/lay.h>

#pragma thumb on

void *DWCUtilHeap_Alloc(u32 size, u32 align);
u32 DWCUtilStack_CreateFilled(s32 n, void *buf, u32 size);
u32 DWCUtilStack_Create(s32 n);
u32 DWCUtilList_Create(void);
void DWCUtilList_Prepend(u32, void *);
void DWCUtilList_Append(u32, void *);
extern UnkStruct_02120404 *sLists_util_task;
extern u8 kTaskCounts_util_task[];

void DWCUtilTask_Init(void) {
    s32 i;
    sLists_util_task = DWCUtilHeap_Alloc(0x80, 4);
    for (i = 0; i < 2; i++) {
        s32 n = kTaskCounts_util_task[i];
        sLists_util_task[i].unk34 = n;
        sLists_util_task[i].unk3C = DWCUtilHeap_Alloc(n * 0x14, 4);
        sLists_util_task[i].unk0 = DWCUtilStack_CreateFilled(n, sLists_util_task[i].unk3C, 0x14);
        sLists_util_task[i].unk4 = DWCUtilStack_Create(n);
        sLists_util_task[i].unk8 = DWCUtilList_Create();
        sLists_util_task[i].unk1C = 0;
        sLists_util_task[i].unk30 = 0xff;
        DWCUtilList_Prepend(sLists_util_task[i].unk8, &sLists_util_task[i].unkC);
        DWCUtilList_Append(sLists_util_task[i].unk8, &sLists_util_task[i].unk20);
        sLists_util_task[i].unk38 = 1;
    }
}

#pragma thumb reset
