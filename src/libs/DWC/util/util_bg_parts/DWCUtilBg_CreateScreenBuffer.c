#include <nitro/types.h>
#include "libs/DWC/util/util_bg.h"
#include "libs/DWC/util/util_heap.h"
#include "libs/DWC/util/util_task.h"
#include "libs/NitroSDK/mi/mi_memory.h"

/* templates.py: lifted from the ROM instruction stream, verified by match.py. */

#pragma thumb on

void DWCUtilBg_CreateScreenBuffer(s32 p0) {
    s32 t0 = ((s32 (*)())DWCUtilHeap_Alloc)(0x608, 4);
    *(u32 *)((u8 *)&sWork_util_bg) = t0;
    MIi_CpuCopyFast((const void *)p0, (void *)(t0 + 0x4), 0x600);
    s32 t1 = ((s32 (*)())DWCUtilTask_Add)(1, (u32)DWCUtilBg_UploadScreen, 0, 0x78);
    *(u32 *)*(u32 *)((u8 *)&sWork_util_bg) = t1;
}

#pragma thumb reset
