#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pools[2][0x400];     /* 0x000 */
    void *queues[2];        /* 0x800 */
    void *task;             /* 0x808 */
} UnkStruct_021203c8;

extern UnkStruct_021203c8 *sWork_util_oam;
extern void *DWCUtilHeap_Alloc(u32 size, s32 align);
extern void MIi_CpuClearFast(u32 v, void *dst, u32 size);
extern void *DWCUtilStack_CreateFilled(s32 n, void *start, u32 step);
extern void *DWCUtilTask_Add(s32 a, void (*fn)(void *, void *), void *arg, s32 prio);
extern void DWCUtilOam_UploadTask(void *task, void *arg);

void DWCUtilOam_Init(void) {
    s32 i;
    sWork_util_oam = DWCUtilHeap_Alloc(sizeof(UnkStruct_021203c8), 4);
    MIi_CpuClearFast(0x200, sWork_util_oam, 0x800);
    for (i = 0; i < 2; i++) {
        sWork_util_oam->queues[i] = DWCUtilStack_CreateFilled(0x40, sWork_util_oam->pools[i], 8);
    }
    sWork_util_oam->task = DWCUtilTask_Add(1, DWCUtilOam_UploadTask, 0, 0xc8);
}

#pragma thumb reset
