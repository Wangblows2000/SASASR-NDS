#include <nitro/types.h>
#include "libs/DWC/util/util_headline.h"
#include "libs/DWC/util/util_common.h"
#include "libs/DWC/util/util_config.h"
#include "libs/DWC/util/util_file.h"
#include "libs/DWC/util/util_heap.h"
#include "libs/DWC/util/util_main.h"
#include "libs/DWC/util/util_task.h"
#include "libs/NitroSDK/gx/gx_load2d.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSDK/os/os_cache.h"

#pragma thumb on

void DWCUtilHeadline_Init(void) {
    (*(void * *)sBuffer_util_headline) = ((void * (*)(u32, int))DWCUtilHeap_Alloc)(0xc0, 4);
    DWCUtil_LoadGraphic(data_0210d810, ((void (*)(void *, int, u32))GX_LoadBG1Char));
    switch (DWCUtil_GetStartMenu()) {
    case 0:
        DWCUtil_LoadGraphic(((void * *)kFiles_util_headline)[0], ((void (*)(void *, int, u32))GX_LoadBG1Scr));
        break;
    case 1:
        DWCUtil_LoadGraphic(((void * *)kFiles_util_headline)[1], ((void (*)(void *, int, u32))GX_LoadBG1Scr));
        break;
    }
}

void DWCUtilHeadline_Shutdown(void) {
    DWCUtilHeap_FreeAndClear(sBuffer_util_headline);
}

void DWCUtilHeadline_Show(s32 p0) {
    s32 t0 = ((s32 (*)())DWCUtil_LocalizePath)(*(u32 *)((u8 *)kFiles_util_headline + ((s32)p0 << 2)), ((s32)p0 << 2));
    s32 t1 = (s32)DWCUtilFile_Load((const char *)t0, 0, 4);
    MIi_CpuCopyFast((const void *)t1, (void *)(*(u32 *)sBuffer_util_headline), 0xc0);
    ((s32 (*)())DWCUtilFile_Unload)(t1);
    DWCUtilTask_Add(1, (u32)DWCUtilHeadline_UploadTask, 0, 0x78);
}

void DWCUtilHeadline_ShowConnectionSettings(void) {
    s32 t0 = DWCUtilConfig_GetEdited();
    DWCUtilHeadline_Show((*(u8 *)(t0 + 0xf4) + 0x5));
}

void DWCUtilHeadline_ShowSettingList(void) {
    s32 t0 = DWCUtilConfig_GetEdited();
    DWCUtilHeadline_Show((*(u8 *)(t0 + 0xf4) + 0x2));
}

void DWCUtilHeadline_UploadTask(s32 p0) {
    DC_FlushRange((void *)(*(u32 *)sBuffer_util_headline), 0xc0);
    GX_LoadBG1Scr(*(u32 *)sBuffer_util_headline, 0, 0xc0);
    DWCUtilTask_DeleteLater(1, p0);
}

#pragma thumb reset

