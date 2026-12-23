#include <nitro/types.h>
#include "libs/DWC/util/util_oam.h"
#include "libs/DWC/util/util_heap.h"
#include "libs/DWC/util/util_stack.h"
#include "libs/DWC/util/util_task.h"
#include "libs/NitroSDK/gx/gx_load2d.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSDK/os/os_cache.h"

#pragma thumb on

void DWCUtilOam_Init(void) {
    s32 i;
    (*(UnkStruct_021203c8 * *)&sWork_util_oam) = ((void * (*)(u32, s32))DWCUtilHeap_Alloc)(sizeof(UnkStruct_021203c8), 4);
    MIi_CpuClearFast(0x200, (*(UnkStruct_021203c8 * *)&sWork_util_oam), 0x800);
    for (i = 0; i < 2; i++) {
        (*(UnkStruct_021203c8 * *)&sWork_util_oam)->queues[i] = DWCUtilStack_CreateFilled(0x40, (u32)(*(UnkStruct_021203c8 * *)&sWork_util_oam)->pools[i], 8);
    }
    (*(UnkStruct_021203c8 * *)&sWork_util_oam)->task = ((void * (*)(s32, void (*)(void *, void *), void *, s32))DWCUtilTask_Add)(1, ((void (*)(void *, void *))DWCUtilOam_UploadTask), 0, 0xc8);
}

void DWCUtilOam_UploadTask(void) {
    DC_FlushRange((void *)*(u32 *)((u8 *)&sWork_util_oam), 0x800);
    GX_LoadOAM(*(u32 *)((u8 *)&sWork_util_oam), 0, ((u32)0x800 >> 1));
    GXS_LoadOAM((*(u32 *)((u8 *)&sWork_util_oam) + ((u32)0x800 >> 1)), 0, ((u32)0x800 >> 1));
}

#pragma thumb reset

